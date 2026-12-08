# Legt einen leeren Ordner in einem ProDOS-Image an: add_dir.py IMG /DIR/NAME
import sys, struct; sys.path.insert(0, sys.path[0])
from pdtool import Vol
img, path = sys.argv[1], sys.argv[2].strip('/')
v = Vol(bytearray(open(img, 'rb').read()))
if v.lookup(path): print('vorhanden', path); sys.exit(0)
d, name = path.rsplit('/', 1) if '/' in path else ('', path)
name = name.upper()
dkey = v.lookup(d)[2]['key'] if d else 2
k = v.alloc(); v.set_used(k, True)
b = dkey; first = True; slot = None
while b and slot is None:
    bd = v.blk(b)
    for i in range(13):
        if first and i == 0: continue
        if not (bd[4 + i * 39] >> 4): slot = (b, i); break
    first = False
    if slot is None: b = struct.unpack_from('<H', bd, 2)[0]
assert slot, 'Verzeichnis voll'
blk = bytearray(512)
h = bytes([0xE0 | len(name)]) + name.encode().ljust(15, b'\0') + bytes([0x75]) + bytes(7) \
    + bytes(4) + bytes([0, 0, 0xE3, 39, 13]) + struct.pack('<H', 0) + struct.pack('<HBB', slot[0], slot[1] + 1, 39)
blk[4:4 + len(h)] = h
v.setblk(k, bytes(blk))
e = bytes([0xD0 | len(name)]) + name.encode().ljust(15, b'\0') + bytes([0x0F]) \
    + struct.pack('<HH', k, 1) + struct.pack('<I', 512)[:3] + bytes(4) + bytes([0, 0, 0xE3]) \
    + struct.pack('<H', 0) + bytes(4) + struct.pack('<H', dkey)
o = slot[0] * 512 + 4 + slot[1] * 39
v.d[o:o + 39] = e
hb = dkey * 512
struct.pack_into('<H', v.d, hb + 4 + 0x21, struct.unpack_from('<H', v.d, hb + 4 + 0x21)[0] + 1)
open(img, 'r+b').write(v.d)
print('ok', path, 'frei:', v.free_count())
