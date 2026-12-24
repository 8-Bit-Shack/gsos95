# 2.1.96: Test-Module im S3M- und XM-Format erzeugen (fuer cvref.py und den Umsetzer cv.inc)
import struct, math, random

def wave(n, kind, amp=90, per=32):
    out = []
    for i in range(n):
        if kind == 'sin': v = amp * math.sin(2 * math.pi * i / per)
        elif kind == 'saw': v = amp * ((i % per) / per * 2 - 1)
        else: v = amp if (i // (per // 2)) % 2 else -amp
        out.append(int(v))
    return out

def s3m(seed=1, patnum=3, slen=1):
    rnd = random.Random(seed)
    big = patnum != 3
    ordnum, insnum = (patnum + 1 if big else 6), 4
    hdr = bytearray(0x60)
    hdr[0:12] = b'TEST S3M SONG'[:12]; hdr[0x1C] = 0x1A; hdr[0x1D] = 16
    struct.pack_into('<HHH', hdr, 0x20, ordnum, insnum, patnum)
    struct.pack_into('<HH', hdr, 0x28, 0x1320, 2)          # cwt, ffi = 2 (vorzeichenlos)
    hdr[0x2C:0x30] = b'SCRM'; hdr[0x30] = 64; hdr[0x31] = 4; hdr[0x32] = 140; hdr[0x33] = 0xB0
    chs = [0, 8, 1, 255, 9, 2, 10, 3, 11] + [255] * 23      # 8 aktiv (Kanal 3 aus), 9. aktiv -> faellt weg
    chs[12] = 4
    hdr[0x40:0x60] = bytes(chs)
    orders = bytes(list(range(patnum)) + [255]) if big else bytes([0, 1, 254, 2, 0, 255])
    body = bytearray(hdr + orders)
    ptab = len(body); body += bytes(2 * (insnum + patnum))
    while len(body) % 16: body.append(0)
    insp = []; smps = []
    specs = [('sin', 2000, True, 8363, False), ('saw', 1500, False, 16726, False),
             ('sq', 3000, True, 4181, True), ('sin', 800, False, 10000, False)]
    specs = [(k, n * slen, loop, c2, w16) for k, n, loop, c2, w16 in specs]
    for i, (k, n, loop, c2, w16) in enumerate(specs):
        ins = bytearray(0x50); ins[0] = 1
        ins[1:13] = ('SMP%d.RAW' % i).encode().ljust(12, b'\0')
        struct.pack_into('<III', ins, 0x10, n, 200 if loop else 0, n - 100 if loop else 0)
        ins[0x1C] = 40 + i * 5; ins[0x1F] = (1 if loop else 0) | (4 if w16 else 0)
        struct.pack_into('<I', ins, 0x20, c2)
        ins[0x30:0x30 + 28] = ('Instrument %d' % (i + 1)).encode().ljust(28, b'\0')
        ins[0x4C:0x50] = b'SCRS'
        insp.append(len(body)); body += ins
        smps.append((ins, k, n, w16))
    for i, (ins, k, n, w16) in enumerate(smps):
        while len(body) % 16: body.append(0)
        o = len(body); mem = o // 16
        body[insp[i] + 0x0D] = mem >> 16; struct.pack_into('<H', body, insp[i] + 0x0E, mem & 0xFFFF)
        w = wave(n, k, per=24 + 8 * i)
        if w16: body += b''.join(struct.pack('<H', ((v * 256) + 0x8000) & 0xFFFF) for v in w)
        else: body += bytes((v + 0x80) & 0xFF for v in w)
    patp = []
    effs = [(1, 3), (4, 0x30), (4, 0x0F), (4, 0x3F), (4, 0xF2), (4, 0), (5, 0x12), (5, 0xF3), (5, 0xE8), (6, 0x20),
            (6, 0), (7, 0x18), (8, 0x46), (10, 0x37), (11, 0x22), (12, 0x14), (15, 0x10), (17, 0x05), (18, 0x44),
            (19, 0x81), (19, 0xB2), (19, 0xC3), (20, 0x90), (24, 0x40), (3, 0x16), (2, 1), (21, 0x23), (22, 0x40)]
    for p in range(patnum):
        while len(body) % 16: body.append(0)
        patp.append(len(body))
        pd = bytearray()
        for r in range(64):
            for c in (0, 1, 2, 3, 4, 5, 6, 7, 8, 12):
                if rnd.random() < 0.55:
                    b = c; extra = bytearray()
                    if rnd.random() < 0.7:
                        b |= 32
                        o = rnd.randrange(1, 8); s = rnd.randrange(12)
                        note = (o << 4) | s if rnd.random() > 0.05 else 254
                        extra += bytes([note, rnd.randrange(0, 5)])
                    if rnd.random() < 0.3: b |= 64; extra.append(rnd.randrange(0, 65))
                    if rnd.random() < 0.5:
                        b |= 128; e = rnd.choice(effs); extra += bytes(e)
                    if b & 0xE0: pd.append(b); pd += extra
            pd.append(0)
        body += struct.pack('<H', len(pd) + 2) + pd
    for i, o in enumerate(insp): struct.pack_into('<H', body, ptab + 2 * i, o // 16)
    for i, o in enumerate(patp): struct.pack_into('<H', body, ptab + 2 * insnum + 2 * i, o // 16)
    return bytes(body)

def xm(seed=2):
    rnd = random.Random(seed)
    nch, npat, nins = 10, 4, 4
    h = bytearray(b'Extended Module: ' + b'TEST XM SONG'.ljust(20, b'\0') + b'\x1a' + b'GSOS95'.ljust(20, b'\0'))
    h += struct.pack('<H', 0x104)
    orders = bytes([0, 1, 2, 1, 3])
    h += struct.pack('<IHHHHHHHH', 276, len(orders), 0, nch, npat, nins, 1, 5, 150)
    h += orders.ljust(256, b'\0')
    rowsl = [64, 32, 128, 64]
    effs = [(0, 0x37), (1, 0x10), (1, 0), (2, 0x08), (3, 0x20), (4, 0x46), (5, 0x02), (6, 0x30), (7, 0x34),
            (8, 0x80), (9, 0x10), (0xA, 0x0F), (0xA, 0), (0xB, 1), (0xC, 0x20), (0xD, 0x10), (0xE, 0x62),
            (0xE, 0xA3), (0xF, 0x04), (0xF, 0x90), (20, 0), (27, 0x13), (33, 0x18), (33, 0x24), (16, 0x40)]
    for p in range(npat):
        rows = rowsl[p]; pd = bytearray()
        for r in range(rows):
            for c in range(nch):
                note = rnd.randrange(1, 97) if rnd.random() < 0.4 else (97 if rnd.random() < 0.08 else 0)
                ins = rnd.randrange(1, nins + 1) if note and rnd.random() < 0.8 else 0
                vol = rnd.choice([0, 0, 0x10 + rnd.randrange(65), 0x65, 0x72, 0x85, 0x93, 0xF2, 0x60])   # 2.2.9: gleiten, fein, zum Ton
                e, pr = rnd.choice(effs) if rnd.random() < 0.5 else (0, 0)
                if rnd.random() < 0.3:
                    pd += bytes([note, ins, vol, e, pr])
                else:
                    f = 0x80; ex = bytearray()
                    for bit, v in ((1, note), (2, ins), (4, vol), (8, e), (16, pr)):
                        if v: f |= bit; ex.append(v)
                    pd.append(f); pd += ex
        h += struct.pack('<IBHH', 9, 0, rows, len(pd)) + pd
    specs = [('sin', 3000, 1, 0, 0, False), ('saw', 1200, 0, -12, 40, False), ('sq', 2400, 2, 7, -64, True), ('sin', 900, 1, 3, 100, False)]
    for i, (k, n, lt, rel, ft, w16) in enumerate(specs):
        ih = bytearray(263)
        struct.pack_into('<I', ih, 0, 263); ih[4:26] = ('Instr %d' % (i + 1)).encode().ljust(22, b'\0')
        struct.pack_into('<HI', ih, 27, 2 if i == 0 else 1, 40)
        # 2.2.9: Lautstaerkehuellkurven (Punkte, Anzahl, Halten, Schleife von/bis, Art, Ausblenden)
        pts, sus, ls, le, typ, fo = [([(0, 64), (4, 20), (10, 40), (20, 10)], 1, 2, 3, 7, 500),
                                     ([(0, 10), (6, 64), (30, 0)], 0, 1, 1, 5, 2000),
                                     ([(0, 64), (3, 12), (9, 12), (9, 50)], 2, 1, 2, 7, 304),
                                     ([(0, 64), (5, 0)], 0, 0, 0, 0, 100)][i]
        for j, (x, y) in enumerate(pts): struct.pack_into('<HH', ih, 129 + 4 * j, x, y)
        ih[225] = len(pts); ih[227] = sus; ih[228] = ls; ih[229] = le; ih[233] = typ
        struct.pack_into('<H', ih, 239, fo)
        h += ih
        smp = [(k, n, lt, rel, ft, w16)] + ([('saw', 500, 0, 0, 0, False)] if i == 0 else [])
        datas = []
        for (kk, nn, ltt, rr, ff, ww) in smp:
            w = wave(nn, kk, per=20 + 6 * i)
            if ww:
                raw = bytearray(); prev = 0
                for v in w:
                    s = (v * 256) & 0xFFFF; raw += struct.pack('<H', (s - prev) & 0xFFFF); prev = s
                ln = len(raw); lsb, llb = 400, nn * 2 - 800
            else:
                raw = bytearray(); prev = 0
                for v in w: raw.append((v - prev) & 0xFF); prev = v
                ln = len(raw); lsb, llb = 100, nn - 300
            sh = struct.pack('<IIIBbBBbB', ln, lsb, llb if ltt else 0, 48, ff, ltt | (16 if ww else 0), 128, rr, 0) + ('S%d' % i).encode().ljust(22, b'\0')
            h += sh; datas.append(raw)
        for raw in datas: h += raw
    return bytes(h)

if __name__ == '__main__':
    import sys
    open(sys.argv[1], 'wb').write(s3m()); open(sys.argv[2], 'wb').write(xm())
