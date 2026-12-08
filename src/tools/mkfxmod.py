# Testmodule fuer den MOD-Kern: alle Effekte, Feinstimmung, 6/8 Kanaele, 15 Instrumente.
import sys, struct, math, os, random
base = [856, 808, 762, 720, 678, 640, 604, 570, 538, 508, 480, 453]
def per(semi): return base[semi % 12] >> (semi // 12)
def cell(semi, s, e=0, x=0):
    p = per(semi) if semi is not None else 0
    return bytes([(s & 0xF0) | (p >> 8), p & 0xFF, ((s & 0x0F) << 4) | e, x])
E = bytes(4)
def samples():
    out = []
    sq = bytes((60 if i < 32 else -60) & 0xFF for i in range(64))
    saw = bytes(int(-100 + 200 * i / 128) & 0xFF for i in range(128))
    sine = bytes(int(100 * math.sin(2 * math.pi * i / 256)) & 0xFF for i in range(256))
    rnd = random.Random(1); dr = bytes(int(rnd.uniform(-90, 90) * math.exp(-i / 900)) & 0xFF for i in range(3000))
    long_ = bytes(int(90 * math.sin(i * 0.05)) & 0xFF for i in range(6000))
    # (Name, Daten, Feinstimmung, Lautstaerke, Schleife (Anfang, Laenge) oder None)
    return [('SQ', sq, 0, 64, (0, 64)), ('SAW', saw, 3, 48, (0, 128)), ('SINE', sine, 13, 40, (0, 256)),
            ('DRUM', dr, 0, 60, None), ('LONG', long_, 0, 50, (2000, 4000))]
def build(name, nch, rows_fn, nsx=31, sig=b'M.K.', pats=2, big=0):
    S = samples()
    if big:
        for k in range(3): S.append(('BIG%d' % k, bytes(int(80 * math.sin(i * (0.02 + k * 0.01))) & 0xFF for i in range(big)), 0, 64, None))
    hdr = b'FXTEST'.ljust(20, b'\0')
    for i in range(nsx):
        if i < len(S):
            n, d, ft, v, lp = S[i]
            ls, ll = lp if lp else (0, 2)
            if nsx == 15: hdr += n.encode().ljust(22, b'\0') + struct.pack('>HBBHH', len(d) // 2, ft, v, ls, max(1, ll // 2))
            else: hdr += n.encode().ljust(22, b'\0') + struct.pack('>HBBHH', len(d) // 2, ft, v, ls // 2, max(1, ll // 2))
        else: hdr += bytes(22) + struct.pack('>HBBHH', 0, 0, 0, 0, 1)
    order = list(range(pats))
    hdr += bytes([len(order), 127]) + bytes(order + [0] * (128 - len(order)))
    if nsx == 31: hdr += sig
    pd = b''
    for p in range(pats):
        for r in range(64):
            row = rows_fn(p, r)
            row = [c for c in row] + [E] * (nch - len(row))
            pd += b''.join(row[:nch])
    data = b''.join(s[1][:len(s[1]) // 2 * 2] for s in S)
    open(name, 'wb').write(hdr + pd + data)
def fx_rows(p, r):
    # Kanal 0: Effekte nacheinander, Kanal 1: Gleiten/Vibrato, Kanal 2: Lautstaerke, Kanal 3: Spruenge/E
    c0 = E; c1 = E; c2 = E; c3 = E
    if p == 0:
        tab = {0: cell(24, 1, 0xF, 4), 2: cell(24, 1, 0x0, 0x47), 4: cell(26, 2, 0x1, 3), 6: cell(None, 0, 0x2, 5),
               8: cell(28, 2, 0x4, 0x48), 10: cell(None, 0, 0x4, 0x60), 12: cell(None, 0, 0x7, 0x46), 14: cell(29, 3, 0x9, 4),
               16: cell(24, 4, 0x9, 12), 18: cell(24, 1, 0xE, 0x93), 20: cell(24, 1, 0xE, 0xC2), 22: cell(26, 2, 0xE, 0xD2),
               24: cell(24, 1, 0xE, 0x13), 26: cell(None, 0, 0xE, 0x24), 28: cell(24, 2, 0xE, 0x42), 30: cell(None, 0, 0x4, 0x34),
               32: cell(24, 1, 0xE, 0xA5), 34: cell(None, 0, 0xE, 0xB7), 36: cell(24, 3, 0xE, 0x51), 38: cell(24, 1, 0x8, 0x90),
               40: cell(24, 1, 0xE, 0x82), 42: cell(30, 2, 0xF, 0x96), 44: cell(24, 5, 0x0, 0x37), 46: cell(26, 1, 0xF, 3)}
        c0 = tab.get(r, E)
        if r == 0: c1 = cell(12, 2)
        if r == 4: c1 = cell(19, 0, 0x3, 6)
        if r == 8: c1 = cell(None, 0, 0x3, 0)
        if r == 12: c1 = cell(14, 0, 0x5, 0x02)
        if r == 16: c1 = cell(None, 0, 0x6, 0x30)
        if r == 20: c1 = cell(24, 1, 0x4, 0x8F)
        if r == 24: c1 = cell(None, 0, 0xE, 0x72)
        if r == 25: c1 = cell(None, 0, 0x7, 0x88)
        if r == 0: c2 = cell(31, 3, 0xC, 20)
        if r == 2: c2 = cell(None, 0, 0xA, 0x40)
        if r == 6: c2 = cell(None, 0, 0xA, 0x03)
        if r == 10: c2 = cell(None, 0, 0x5, 0x00)
        if r == 30: c3 = cell(None, 0, 0xE, 0x60)
        if r == 33: c3 = cell(None, 0, 0xE, 0x62)
        if r == 48: c3 = cell(36, 1, 0xE, 0xE2)
        if r == 50: c3 = cell(35, 2, 0xD, 0x10)
    else:
        if r == 10: c0 = cell(24, 1, 0xF, 0x50)
        if r == 11: c0 = cell(24, 1, 0xF, 0x02)
        if r == 12: c0 = cell(25, 1)
        if r == 16: c3 = cell(None, 0, 0xB, 0x00)
        if r == 0: c1 = cell(7, 5)
        if r == 2: c2 = cell(24, 6, 0x9, 0x01)
    return [c0, c1, c2, c3]
d = sys.argv[1]; os.makedirs(d, exist_ok=True)
build(os.path.join(d, 'FX4.MOD'), 4, fx_rows)
build(os.path.join(d, 'FX6.MOD'), 6, lambda p, r: fx_rows(p, r) + ([cell(24 + r % 12, 2), cell(12, 1, 0, 0x37)] if r % 8 == 0 else []), sig=b'6CHN')
build(os.path.join(d, 'FX8.MOD'), 8, lambda p, r: fx_rows(p, r) + ([cell(24, 3), cell(28, 2), cell(31, 1, 0x4, 0x44), cell(19, 3, 0xC, 30)] if r % 4 == 0 else []), sig=b'8CHN')
build(os.path.join(d, 'FX15.MOD'), 4, fx_rows, nsx=15)
build(os.path.join(d, 'FXBIG.MOD'), 4, lambda p, r: [cell(24, 6), cell(24, 7), cell(24, 8, 0x9, 0x20)] if r % 16 == 0 else [], big=30000)
print('ok')
