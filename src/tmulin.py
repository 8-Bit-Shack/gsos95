# 2.2.9: Schleifen werden mit Zwischenwerten (Achtel) in die Tabellen des Klangchips gestreckt,
# kurze Schleifen 2, 4, 8 ... mal - Klang-RAM Byte fuer Byte gegen das Modell, und alle Durchgaenge gleich
from twbase import *
import twbase, t3, sys, os
sys.path.insert(0, 'tools')
from modref import Ref
F, FS = t3.FILES, t3.FS
X9 = 0x360000
v9 = lambda n: cpu.rd16(X9 + lbl[n])
cpu = boot(); settle()
TRACE = os.environ.get('TRACE')
reg = {}; cur = {'reg': 0, 'ctl': 0, 'ad': 0}
RAM = bytearray(65536)
o_wr = cpu.wr
def wr(a, v):
    a &= 0xFFFFFF
    if a == 0xE0C03C: cur['ctl'] = v & 0xFF
    elif a == 0xE0C03E: cur['reg'] = v & 0xFF; cur['ad'] = (cur['ad'] & 0xFF00) | (v & 0xFF)
    elif a == 0xE0C03F: cur['ad'] = (cur['ad'] & 0xFF) | ((v & 0xFF) << 8)
    elif a == 0xE0C03D and cur['ctl'] & 0x40:
        RAM[cur['ad']] = v & 0xFF
        if cur['ctl'] & 0x20: cur['ad'] = (cur['ad'] + 1) & 0xFFFF
    elif a == 0xE0C03D and not cur['ctl'] & 0x40:
        reg[cur['reg']] = v & 0xFF
        if TRACE and cur['reg'] >= 0xA0 and cur['reg'] < 0xC0 and v & 0xFF == 1: print('  halt', hex(cur['reg']), hex((cpu.PBR << 16) | cpu.PC))
    o_wr(a, v)
cpu.wr = wr
o_rd = cpu.rd
def rd(a):
    a &= 0xFFFFFF
    if a == 0xE0C03D and cur['ctl'] & 0x40: return RAM[cur['ad']]   # 2.1.94
    if a in (0xE0C03C, 0xE0C03D): return 0
    return o_rd(a)
cpu.rd = rd
def far(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X9 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 80_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0)
def play(path):
    p = path.encode()
    sp = ADDR + lbl['srcpath']
    cpu.wr16(sp, len(p))
    for i, ch in enumerate(p): cpu.mem[sp + 2 + i] = ch
    far('xf_mu_try')
    cpu.hb = []                 # 2.1.88: Takt hier von Hand (kein Interrupt)


import struct, math, random
rnd = random.Random(5)
def wavef(n, kind):
    if kind == 0: return [int(100 * math.sin(2 * math.pi * i / n)) for i in range(n)]
    if kind == 1: return [100 if i < n // 3 else -100 for i in range(n)]
    return [rnd.randrange(-120, 120) for i in range(n)]
# (Laenge, Schleifenanfang, Schleifenlaenge, Art)
SP = [(28, 0, 28, 1), (14, 0, 14, 0), (200, 100, 100, 2), (112, 0, 112, 0), (32, 0, 32, 1), (900, 300, 600, 2),
      (3000, 1500, 1500, 0), (9000, 4000, 5000, 2), (26, 0, 26, 1), (126, 0, 126, 2), (512, 0, 512, 2),
      (9000, 4000, 5000, 2), (700, 100, 600, 0)]
DUP = {11: 7}                            # Sample 12 = Sample 8 (gleiche Daten)
UNUSED = 12                              # Sample 13 spielt kein Muster
def mkmod():
    h = bytearray(b'TEST'.ljust(20, b'\0')); datas = []
    for i in range(31):
        s = bytearray(30)
        if i < len(SP):
            L, ls, ll, k = SP[i]
            pre = [rnd.randrange(-100, 100) for _ in range(ls)]
            d = pre + wavef(ll, k)
            datas.append(datas[DUP[i]] if i in DUP else bytes(v & 0xFF for v in d))
            struct.pack_into('>HBBHH', s, 22, L // 2, 0, 64, ls // 2, ll // 2)
        else: struct.pack_into('>HBBHH', s, 22, 0, 0, 0, 0, 1)
        h += s
    pat = bytearray(1024)                # jedes Sample kommt einmal vor (sonst wird es nicht geladen)
    for i in range(len(SP)):
        if i == UNUSED: continue
        o = i * 16; n = i + 1
        pat[o] = (n & 0xF0) | 1; pat[o + 1] = 0xAC; pat[o + 2] = (n & 15) << 4
    h += bytes([1, 127]) + bytes(128) + b'M.K.' + pat
    return bytes(h + b''.join(datas)), datas
mod, datas = mkmod()
name = 'LIN.MOD'
F[':SYSTEM.DISK:MUSIK:' + name] = mod
FS.setdefault(':SYSTEM.DISK:MUSIK', []).append((name, 0x06))
play(':SYSTEM.DISK:MUSIK:' + name)
check(v9('MUON') == 1, 'Modul laedt')
s8 = lambda v: v - 256 if v >= 128 else v
def model(data, ls, ll, hf, sc):
    T = 256 << sc; L = ll >> hf; base = ls >> hf
    step = L
    if sc == 0:
        while step <= 128: step *= 2
    out = []; k = 0; fr = 0
    for j in range(T):
        a = s8(data[(base + k) << hf]); b = s8(data[(base + (k + 1 if k + 1 < L else 0)) << hf])
        f = (fr >> (sc + 5)) & 7
        v = a + (((b - a) * f) >> 3)
        out.append(((v + 0x80) & 0xFF) or 1)
        fr += step
        while fr >= T:
            fr -= T; k += 1
            if k >= L: k = 0
    return out, step // L
sa = lambda n, i: cpu.rd16(X9 + lbl[n] + 2 * i)
check(sa('SAA', 11) == sa('SAA', 7) and sa('SALT', 11) == sa('SALT', 7) and sa('SAA', 7) != 0,
      'doppeltes Sample 12 benutzt die Tabellen von Sample 8 (Seiten %02X/%02X)' % (sa('SAA', 11), sa('SALT', 11)))
check(sa('SAA', 12) == 0 and sa('SALT', 12) == 0 and sa('SALEN', 12) == 700, 'nie gespieltes Sample 13 belegt kein Klang-RAM (Laenge bleibt %d)' % sa('SALEN', 12))
for i, (L, ls, ll, kind) in enumerate(SP):
    if i == UNUSED: continue
    hf = cpu.rd16(X9 + lbl['SAHF'] + 2 * i); pg = cpu.rd16(X9 + lbl['SALT'] + 2 * i); sc = cpu.rd16(X9 + lbl['SALTS'] + 2 * i)
    check(pg != 0, 'Sample %d: Schleife hat eine Tabelle (Seite %02X, Groesse %d)' % (i + 1, pg, 256 << sc))
    exp, m = model(datas[i], ls, ll, hf, sc)
    got = list(RAM[pg << 8:(pg << 8) + (256 << sc)])
    bad = [j for j in range(len(exp)) if got[j] != exp[j]]
    check(not bad, 'Sample %d (Schleife %d): Tabelle wie das Modell%s' % (i + 1, ll, '' if not bad else ' - erste Abweichung %s' % [(j, got[j], exp[j]) for j in bad[:3]]))
    if m > 1:
        c = len(got) // m
        same = all(got[j] == got[j % c] for j in range(len(got)))
        check(m & (m - 1) == 0 and same, 'Sample %d (Schleife %d): %d Durchgaenge, alle gleich' % (i + 1, ll, m))
    if (256 << sc) == ll >> hf:
        raw = [((datas[i][ls + j] + 0x80) & 0xFF) or 1 for j in range(ll)]
        check(got == raw, 'Sample %d: Schleife passt genau - unveraendert' % (i + 1))
# zu gross fuer das Klang-RAM: halbierte Samples sind gemittelt (nicht jeder zweite Wert)
SP = [(30000, 0, 0, 2)] * 4; DUP = {}; UNUSED = 99
rnd = random.Random(9)
def mk2():
    h = bytearray(b'GROSS'.ljust(20, b'\0')); datas = []
    for i in range(31):
        s = bytearray(30)
        if i < 4:
            datas.append(bytes(rnd.randrange(-120, 120) & 0xFF for _ in range(30000)))
            struct.pack_into('>HBBHH', s, 22, 15000, 0, 64, 0, 1)
        else: struct.pack_into('>HBBHH', s, 22, 0, 0, 0, 0, 1)
        h += s
    pat = bytearray(1024)
    for i in range(4): pat[i * 16] = 1; pat[i * 16 + 1] = 0xAC; pat[i * 16 + 2] = (i + 1) << 4
    return bytes(h + bytes([1, 127]) + bytes(128) + b'M.K.' + pat + b''.join(datas)), datas
mod, datas = mk2()
F[':SYSTEM.DISK:MUSIK:GROSS.MOD'] = mod
FS[':SYSTEM.DISK:MUSIK'].append(('GROSS.MOD', 0x06))
play(':SYSTEM.DISK:MUSIK:GROSS.MOD')
check(v9('MUON') == 1, 'grosses Modul laedt')
nh = 0
for i in range(4):
    hf = sa('SAHF', i); pg = sa('SAA', i)
    if not hf: continue
    nh += 1; n = 1 << hf
    exp = []
    for k in range(30000 >> hf):
        v = sum(s8(datas[i][k * n + j]) for j in range(n)) >> hf
        exp.append(((v + 0x80) & 0xFF) or 1)
    got = list(RAM[pg << 8:(pg << 8) + len(exp)])
    bad = [j for j in range(len(exp)) if got[j] != exp[j]]
    check(not bad, 'Sample %d auf 1/%d: Mittelwerte%s' % (i + 1, n, '' if not bad else ' - %s' % [(j, got[j], exp[j]) for j in bad[:3]]))
check(nh >= 1, '%d Samples wurden verkleinert' % nh)
print('ALLES OK' if twbase.ok else 'FEHLER')
