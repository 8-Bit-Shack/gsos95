# ProDOS-Image lesen: Verzeichnisbaum und Dateiinhalte (fuer Tests)
import struct
class PD:
    def __init__(self, fn):
        d = open(fn, 'rb').read()
        if d[:4] == b'2IMG': d = d[struct.unpack_from('<I', d, 0x18)[0]:]
        self.d = d
        vb = self.blk(2); self.vol = vb[5:5 + (vb[4] & 15)].decode()
    def blk(self, n): return self.d[n * 512:(n + 1) * 512]
    def entries(self, key):
        b = key; first = True; out = []
        while b:
            bd = self.blk(b); nxt = struct.unpack_from('<H', bd, 2)[0]
            for i in range(13):
                if first and i == 0: continue
                e = bd[4 + i * 39:4 + (i + 1) * 39]
                st, nl = e[0] >> 4, e[0] & 15
                if st == 0: continue
                out.append(dict(name=e[1:1 + nl].decode('latin1'), st=st, ft=e[16], key=struct.unpack_from('<H', e, 17)[0],
                                eof=e[21] | e[22] << 8 | e[23] << 16))
            first = False; b = nxt
        return out
    def data(self, e):
        st, key, eof = e['st'], e['key'], e['eof']
        def idx(b): bd = self.blk(b); return [bd[i] | bd[256 + i] << 8 for i in range(256)]
        if st == 1: blocks = [key]
        elif st == 2: blocks = idx(key)
        elif st == 3: blocks = [x for m in idx(key) if m for x in idx(m)] if True else []
        else: return b''
        out = b''.join(self.blk(b) if b else bytes(512) for b in blocks[:(eof + 511) // 512])
        return out[:eof]
    def walk(self, key=2, path=''):
        for e in self.entries(key):
            p = path + ':' + e['name']
            yield p, e
            if e['st'] == 0xD: yield from self.walk(e['key'], p)
def mount(t3, fn, dev, devname):
    pd = PD(fn); root = ':' + pd.vol
    t3.DEVS[dev] = (devname, root)
    t3.FS[root] = []
    for p, e in pd.walk():
        parent = root + p[:p.rindex(':')]
        full = root + p
        t3.FS.setdefault(parent, []).append((e['name'], e['ft'] if e['st'] != 0xD else 0x0F))
        if e['st'] == 0xD: t3.FS.setdefault(full, [])
        else: t3.FILES[full] = pd.data(e)
    return root
