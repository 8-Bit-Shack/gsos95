# 2.1.86: MOD-Kern Takt fuer Takt gegen das Referenzmodell (tools/modref.py)
from twbase import *
import twbase, t3, sys, os
sys.path.insert(0, 'tools')
from modref import Ref
F, FS = t3.FILES, t3.FS
X9 = 0x360000
v9 = lambda n: cpu.rd16(X9 + lbl[n])
cpu = boot(); settle()
TRACE = os.environ.get('TRACE')
reg = {}; cur = {'reg': 0, 'ctl': 0}
o_wr = cpu.wr
def wr(a, v):
    a &= 0xFFFFFF
    if a == 0xE0C03C: cur['ctl'] = v & 0xFF
    elif a == 0xE0C03E: cur['reg'] = v & 0xFF
    elif a == 0xE0C03D and not cur['ctl'] & 0x40:
        reg[cur['reg']] = v & 0xFF
        if TRACE and cur['reg'] >= 0xA0 and cur['reg'] < 0xC0 and v & 0xFF == 1: print('  halt', hex(cur['reg']), hex((cpu.PBR << 16) | cpu.PC))
    o_wr(a, v)
cpu.wr = wr
o_rd = cpu.rd
def rd(a):
    a &= 0xFFFFFF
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
import os as _o
ONLY = _o.environ.get('ONLY')
for name, ticks in (('FX4.MOD', 420), ('FX6.MOD', 200), ('FX8.MOD', 200), ('FX15.MOD', 200), ('FXBIG.MOD', 120)):
    if ONLY and ONLY != name: continue
    data = open('demo/fx/' + name, 'rb').read()
    F[':SYSTEM.DISK:MUSIK:' + name] = data
    FS.setdefault(':SYSTEM.DISK:MUSIK', []).append((name, 0x06))
    play(':SYSTEM.DISK:MUSIK:' + name)
    for k in [k for k in reg if k >= 0xE0 or (k & 31) != 30]: del reg[k]      # 2.3.0: der Zeitgeber (Oszillator 30) bleibt
    ref = Ref(data, vol=v9('MUVOL'))
    check(v9('MUON') == 1 and v9('MUERR') == 0, '%s laedt (ON %d ERR %d Kanaele %d, Halbieren %d)' % (name, v9('MUON'), v9('MUERR'), v9('MUNCH'), v9('MUHALF')))
    check(v9('MUNCH') == ref.nch and v9('MUHALF') == ref.half and v9('MUO0') == ref.o0, '%s: Kopf wie Referenz (%d/%d, %d/%d)' % (name, v9('MUNCH'), ref.nch, v9('MUHALF'), ref.half))
    for i in range(31):
        s = ref.S[i]
        if cpu.rd16(X9 + lbl['SAA'] + 2 * i) != s['saa'] or cpu.rd16(X9 + lbl['SALT'] + 2 * i) != s['salt'] or (s['salt'] and cpu.rd16(X9 + lbl['SALQ'] + 2 * i) != s['salq']) or cpu.rd16(X9 + lbl['SAHF'] + 2 * i) != s['hf']:
            check(False, '%s Sample %d: Seiten %d/%d %d/%d' % (name, i, cpu.rd16(X9 + lbl['SAA'] + 2 * i), s['saa'], cpu.rd16(X9 + lbl['SALT'] + 2 * i), s['salt'])); break
    bad = 0
    for t in range(ticks):
        far('xf_mu_step'); ref.tick()
        got = [(reg.get(o, 0) | reg.get(0x20 + o, 0) << 8, reg.get(0x40 + o, 0), reg.get(0x80 + o, 0), reg.get(0xC0 + o, 0), reg.get(0xA0 + o, 0)) for o in range(ref.o0, 32)]
        exp = ref.state()
        if got != exp:
            for k in range(len(exp)):
                if got[k] != exp[k]:
                    c = k // 2
                    print('  Takt %d Pos %d Zeile %d Osz %d (Kanal %d): Kern %s Referenz %s (EF %X EP %02X)' % (t, ref.pos, ref.row, k, c, got[k], exp[k], ref.EF[c], ref.EP[c]))
            bad += 1
            if bad > 4: break
    check(bad == 0, '%s: %d Takte gleich wie die Referenz' % (name, ticks))
    far('xf_mu_stopx') if 'xf_mu_stopx' in lbl else None
print('ALLES OK' if twbase.ok else 'FEHLER')
