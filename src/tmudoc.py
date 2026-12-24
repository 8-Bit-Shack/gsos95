# 2.1.87: Tonhoehe und Schleifen unabhaengig pruefen: Klangchip-Simulation
# (Rechnung wie MAME es5503) des hochgeladenen Klang-RAMs gegen Amiga-Sollwerte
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

import struct
def mkmod(L, ls, ll, period):
    h = bytearray(b'TEST'.ljust(20, b'\0'))
    for i in range(31):
        s = bytearray(30)
        if i == 0:
            s[:5] = b'probe'; struct.pack_into('>HBBHH', s, 22, L // 2, 0, 64, ls // 2, ll // 2)
        else:
            struct.pack_into('>HBBHH', s, 22, 0, 0, 0, 0, 1)
        h += s
    h += bytes([1, 127]) + bytes(128) + b'M.K.'
    pat = bytearray(1024)
    struct.pack_into('>BBBB', pat, 0, (period >> 8) & 0x0F, period & 0xFF, 0x10, 0)
    data = bytes(((i * 37) % 200 - 100) & 0xFF for i in range(L))
    return bytes(h + pat + data), data
RES = [9, 10, 11, 12, 13, 14, 15, 16]
def sim(oscs, n):
    """oscs: Liste [A, B] (Dict ptr, size, res, freq, ctl). Gibt Bytefolge zurueck."""
    st = [dict(o, acc=0) for o in oscs]
    out = []
    for _ in range(n):
        v = 0
        for k, o in enumerate(st):
            if o['ctl'] & 1: continue
            rs = RES[o['res']] - o['size']; ws = 256 << o['size']
            alt = o['acc'] >> rs
            o['acc'] = (o['acc'] + o['freq']) & 0xFFFFFF
            d = RAM[((o['ptr'] << 8) + (alt & (ws - 1))) & 0xFFFF]
            mode = (o['ctl'] >> 1) & 3
            if d == 0 or alt >= ws:
                if mode == 0 and d != 0:
                    o['acc'] -= ws << rs
                    alt -= ws; d = RAM[((o['ptr'] << 8) + alt) & 0xFFFF]
                else:
                    o['ctl'] |= 1
                    if mode == 3:
                        p = st[k ^ 1]; p['ctl'] &= ~1; p['acc'] = 0
                    continue
            v = d
        out.append(v)
    return out
def osc(o):
    s = reg.get(0xC0 + o, 0)
    return dict(ptr=reg.get(0x80 + o, 0), size=(s >> 3) & 7, res=s & 7,
                freq=reg.get(o, 0) | reg.get(0x20 + o, 0) << 8, ctl=reg.get(0xA0 + o, 0))
# (Laenge, Schleifenanfang, Schleifenlaenge, Periode, DOC-Takte)
for L, ls, ll, per, n in ((2000, 700, 1200, 428, 60000), (2000, 0, 0, 428, 9000),
                          (20000, 5000, 12000, 214, 120000), (9000, 3000, 6000, 856, 100000),
                          (600, 2, 598, 113, 40000)):
    mod, data = mkmod(L, ls, ll, per)
    name = 'P%d_%d.MOD' % (L, per)
    F[':SYSTEM.DISK:MUSIK:' + name] = mod
    FS.setdefault(':SYSTEM.DISK:MUSIK', []).append((name, 0x06))
    reg.clear()
    play(':SYSTEM.DISK:MUSIK:' + name)
    far('xf_mu_step')
    o0 = v9('MUO0')
    A, B = osc(o0), osc(o0 + 1)
    out = sim([A, B], n)
    ideal = 3546895.0 / per / (894886.0 / 34)     # Amiga-Bytes je Klangchip-Takt
    hf = v9('SAHF')
    rsA = RES[A['res']] - A['size']
    stA = A['freq'] / 2.0 ** rsA * (1 << hf)      # tatsaechlich (Rohbytes)
    errA = stA / ideal - 1
    check(abs(errA) <= 0.5 / A['freq'] + 1e-4, '%s: Tonhoehe Anschlag %+.3f %% (Grenze %.3f %%)' % (name, 100 * errA, 100 * (0.5 / A['freq'] + 1e-4)))
    if ll >= 3:
        rsB = RES[B['res']] - B['size']
        stB = B['freq'] / 2.0 ** rsB * (ll >> hf) / (256 << B['size']) * (1 << hf)
        errB = stB / ideal - 1
        check(abs(errB) <= 0.5 / B['freq'] + 0.5 / (per * 16) + 2e-4, '%s: Tonhoehe Schleife %+.3f %%' % (name, 100 * errB))
    good = tot = 0; first_bad = None; k0 = None
    for k, v in enumerate(out):
        pos = k * stA
        if ll >= 3 and pos >= ls + ll:
            if k0 is None: k0 = k
            pos = ls + ((k - k0) * stB) % ll
        elif pos >= L:
            tot += 1; good += (v == 0); continue
        cand = set()
        for d in range(-3 - (2 << hf), 4 + (2 << hf)):       # 2.2.9: gemittelt/Zwischenwerte: zwischen den Nachbarn
            q = int(pos) + d
            if ll >= 3 and q >= ls + ll: q = ls + (q - ls) % ll
            if ll >= 3 and q < ls and pos >= ls and k0 is not None: q += ll
            if 0 <= q < L: cand.add((data[q] + 0x80) & 0xFF or 1)
        tot += 1
        if cand and min(cand) <= v <= max(cand): good += 1
        elif first_bad is None: first_bad = (k, pos, v)
    pct = 100.0 * good / tot
    check(pct > 97, '%s: %.1f %% der Ausgabe = richtiges Sample an der Position (A size %d res %d f %d / B size %d f %d, erste Abw. %s)'
          % (name, pct, A['size'], A['res'], A['freq'], B['size'], B['freq'], first_bad))
    far('xf_mu_stopx') if 'xf_mu_stopx' in lbl else None
# 2.1.94: DOC-Seiten 0-7 werden gesichert, mitbenutzt und zurueckgeschrieben
pat = bytes((i * 7 + 3) & 0xFF or 1 for i in range(2048))
far('xf_mu_down')
RAM[0:2048] = pat
F[':SYSTEM.DISK:MUSIK:ZZ.MOD'] = open('demo/mods/PIXELPARTY.MOD', 'rb').read()
play(':SYSTEM.DISK:MUSIK:ZZ.MOD')
check(v9('MUON') == 1 and v9('MUP0') == 1, 'Seiten 0-7 gesichert, Musik spielt')
pg = [cpu.mem[X9 + lbl['MUPG'] + k] for k in range(8)]
check(pg == [0] * 8 or RAM[0:2048] != pat, 'Seiten 0-7 fuer Samples frei (Belegung %s)' % pg)
far('xf_mu_down')
check(v9('MUP0') == 0 and bytes(RAM[0:2048]) == pat, 'nach dem Stopp: Seiten 0-7 wie vorher (%s / %s)' % (bytes(RAM[0:12]).hex(), pat[:12].hex()))
print('ALLES OK' if twbase.ok else 'FEHLER')
