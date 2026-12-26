# 2.4.11: Dauerlauf mit einem grossen Stueck (S3M), gestreamt, mit verspaeteten Meldungen.
# (Kopf wie tmustr.py) 2.3.0: grosse Samples streamen - 2 Pufferseiten je Kanal, Nachfuellen in der Unterbrechung,
# Schleifen in der Quelle, Ende mit Nullen, verlorene Unterbrechung, 9xx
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


import struct, random
X11 = 0x380000
v11 = lambda n, i=0: cpu.rd16(X11 + lbl[n] + 2 * i)
sa = lambda n, i: cpu.rd16(X9 + lbl[n] + 2 * i)
E0 = {'v': 0x80}
o_rd2 = cpu.rd
def rd2(a):
    a &= 0xFFFFFF
    if a == 0xE0C03D and not cur['ctl'] & 0x40:
        return E0['v'] if cur['reg'] == 0xE0 else reg.get(cur['reg'], 1)
    return o_rd2(a)
cpu.rd = rd2
def farabs(a, m16=False):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF
    P0 = cpu.getP(); cpu.setP((P0 & ~0x30) | 4 if m16 else P0 | 0x34)
    run(cpu, 80_000_000, stop_at=ret)
    c = cpu.getP() & 1; s_ok = cpu.S == S
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0)
    return c, s_ok

MOD = os.environ.get('MOD', '/tmp/mega/A2NDREALITY.S3M'); NT = int(os.environ.get('NT', '4000'))
if not os.path.exists(MOD):
    print('(%s fehlt - uebersprungen)' % MOD); print('ALLES OK'); sys.exit(0)
rnd = random.Random(5)
# langsamer Klangchip-Zugriff (wie am echten Rechner): "belegt" bei den meisten Abfragen
SLOW = int(os.environ.get('SLOW', '0')); BZ = {'n': 0}
o_rd3 = cpu.rd
def rd3(a):
    if (a & 0xFFFFFF) == 0xE0C03C and SLOW:
        BZ['n'] += 1
        if BZ['n'] % (SLOW + 1): return 0x80
        return 0
    return o_rd3(a)
cpu.rd = rd3
VEC = 0xE1002C
cpu.mem[VEC:VEC + 4] = bytes([0x38, 0x6B, 0xEA, 0xEA])      # alter Einsprung: SEC RTL = "nicht meiner" (am echten Rechner: Systemhalt)
cpu.wr16(X9 + lbl['MUDTOK'], 1)
F[':SYSTEM.DISK:MUSIK:ZZ.MOD'] = open(MOD, 'rb').read()
FS.setdefault(':SYSTEM.DISK:MUSIK', []).append(('ZZ.MOD', 0x06))
play(':SYSTEM.DISK:MUSIK:ZZ.MOD')
check(v9('MUON') == 1 and v9('MUERR') == 0, 'Stueck laedt (%d Bytes)' % len(F[':SYSTEM.DISK:MUSIK:ZZ.MOD']))
nch = v9('MUNCH'); o0 = v9('MUO0')
print('STMAX', v11('STMAX'), 'gestreamte Samples', v11('MUSTN'))
SM = v11('STMAXC'); SS = v11('STMAXS')
check(v11('MUSTN') <= SS, 'hoechstens STMAXS Samples gestreamt (%d von %d)' % (v11('MUSTN'), SS))
maxc = 0
print('Kanaele', nch, 'o0', o0, 'gestreamt', [v11('SASTR', i) for i in range(31)], 'halbiert', [sa('SAHF', i) for i in range(31)])
def irq(osc):
    E0['v'] = osc << 1 | 0x41
    return farabs(VEC)
unc = 0; bad = 0; nstr = 0
for tk in range(NT):
    c, ok = irq(30)                      # Takt
    if c or not ok: bad += 1
    maxc = max(maxc, sum(1 for ch in range(nch) if v11('MCHST', ch) == 1))
    for ch in range(nch):
        st = v11('MCHST', ch)
        if st == 1:
            nstr += 1
            a, b = 0xA0 + o0 + 2 * ch, 0xA1 + o0 + 2 * ch
            for k in range(rnd.randrange(3)):            # Haelften laufen ab
                if not reg.get(a, 1) & 1: reg[a] |= 1; reg[b] = reg.get(b, 1) & ~1; h = 0
                else: reg[b] = reg.get(b, 1) | 1; reg[a] = reg.get(a, 1) & ~1; h = 1
                c, ok = irq(o0 + 2 * ch + h)
                if c: unc += 1
                if not ok: bad += 1
        if rnd.randrange(8) == 0:                        # verspaetete Meldung irgendeines eigenen Oszillators
            c, ok = irq(o0 + 2 * ch + rnd.randrange(2))
            if c: unc += 1
            if not ok: bad += 1
    if rnd.randrange(50) == 0:
        E0['v'] = 0xFF; c, ok = farabs(VEC)              # nichts gemeldet
        if c: unc += 1
    if v9('MUON') != 1: print('Stueck zu Ende bei Takt', tk); break
print('Takte', tk + 1, 'gestreamte Kanal-Takte', nstr, 'verspaetet erledigt', v11('STSTALE'))
check(nstr > 0 or SM < 8, 'es wurde gestreamt (oder das Budget war klein)')
check(maxc <= SM, 'nie mehr als STMAX Kanaele zugleich (%d von %d)' % (maxc, SM))
check(unc == 0, 'keine Meldung ging an den alten Einsprung (%d)' % unc)
check(bad == 0, 'Stapel stimmt nach jeder Unterbrechung (%d)' % bad)
print('ALLES OK' if twbase.ok else 'FEHLER')
