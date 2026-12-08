# OMF-Lader fuer Pruefstaende (tstart95.py)
def load(cpu, path, base, dib=True):
    d = open(path, 'rb').read()
    i = 0x40; assert d[i] == 0xF2
    ln = int.from_bytes(d[i+1:i+5], 'little'); code = bytearray(d[i+5:i+5+ln]); p = i+5+ln
    while d[p] == 0xF7:
        L = int.from_bytes(d[p+1:p+5], 'little'); typ = d[p+5]; body = d[p+6:p+5+L]
        page = 0; q = 0
        while q < len(body):
            b = body[q]; q += 1
            if b & 0x80: page += b & 0x7F; continue
            for k in range(b + 1):
                o = page * 256 + body[q]; q += 1
                if typ == 0:
                    v = (int.from_bytes(code[o:o+2], 'little') + base) & 0xFFFF; code[o:o+2] = v.to_bytes(2, 'little')
                else:
                    v = (int.from_bytes(code[o:o+3], 'little') + base) & 0xFFFFFF; code[o:o+3] = v.to_bytes(3, 'little')
            page += 1
        p += 5 + L
    while d[p] == 0xF5:
        L, sh = d[p+1], d[p+2]; o = int.from_bytes(d[p+3:p+5], 'little'); ref = int.from_bytes(d[p+5:p+7], 'little')
        assert sh == 0xF0
        v = ((ref + base) >> 16).to_bytes(L, 'little'); code[o:o+L] = v; p += 7
    assert d[p] == 0
    cpu.mem[base:base+len(code)] = code
    if not dib: return None
    return base + int.from_bytes(code[0:2], 'little')

