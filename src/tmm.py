# 2.1.89: Mini-Player (Fensterart 62) ueber die Note im Infobereich;
# Pause stummt alle Oszillatoren und haelt den Takt an.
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
    elif a == 0xE0C03E: cur['half'] = True; cur['reg'] = v & 0xFF; cur['ad'] = (cur['ad'] & 0xFF00) | (v & 0xFF)
    elif a == 0xE0C03F: cur['ad'] = (cur['ad'] & 0xFF) | ((v & 0xFF) << 8)
    elif a == 0xE0C03D: cur['half'] = False
    if a == 0xE0C03D and cur['ctl'] & 0x40:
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
    if a in (0xE0C03C, 0xE0C03D): return 0
    return o_rd(a)
cpu.rd = rd
def far(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X9 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x34)
    run(cpu, 200_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0)
def play(path):
    p = path.encode()
    sp = ADDR + lbl['srcpath']
    cpu.wr16(sp, len(p))
    for i, ch in enumerate(p): cpu.mem[sp + 2 + i] = ch
    far('xf_mu_try')
from emu import render
name = ':SYSTEM.DISK:MUSIK:PIXELPARTY.MOD'
F[name] = open('demo/mods/PIXELPARTY.MOD', 'rb').read()
play(name)
check(v9('MUON') == 1, 'Musik spielt')
for k in range(3): settle()
click(262, 193); idle(4)
check(w('WIN') == 62, 'Klick auf die Note oeffnet den Mini-Player (WIN %d)' % w('WIN'))
wr0 = lbl['wrecs'] + (w('NWIN') - 1) * 298
wx, wy = cpu.rd16(ADDR + wr0 + 2), cpu.rd16(ADDR + wr0 + 4)
check(wx == 320 - 180 - 2 and wy == 186 - 76 - 1, 'rechts unten ueber der Uhr (%d,%d)' % (wx, wy))
render(cpu, '/tmp/mini.png', 3)
# 2.1.92: grosser Player (war offen, xf_mu_try) ist ausgeblendet
big = [i for i in range(w('NWIN')) if cpu.rd16(ADDR + lbl['wrecs'] + i * 298) == 57]
check(big and cpu.rd16(ADDR + lbl['wrecs'] + big[0] * 298 + 2) >= 600, 'grosser Player minimiert (%s)' % big)
# 2.1.92: Position wird geloescht, bevor sie neu steht (kein Uebermalen)
cpu.wr16(X9 + lbl['MUPOS'], 0); cpu.wr16(X9 + lbl['MMLR'], 0)
far('xf_mu_tick'); run(cpu, 400000); settle()
def px(x, y): return cpu.mem[0xE12000 + y * 160 + x // 2] >> (0 if x & 1 else 4) & 15
a1 = [px(x, y) for x in range(wx + 4, wx + 170) for y in range(wy + 27, wy + 35)]
cpu.wr16(X9 + lbl['MUPOS'], 8)
for k in range(20): far('xf_mu_tick'); run(cpu, 40000); settle()
cpu.wr16(X9 + lbl['MUPOS'], 0)
for k in range(20): far('xf_mu_tick'); run(cpu, 40000); settle()
a2 = [px(x, y) for x in range(wx + 4, wx + 170) for y in range(wy + 27, wy + 35)]
check(sum(1 for i in range(len(a1)) if a1[i] != a2[i]) < 20, 'Position 1 -> 9 -> 1: Text sauber neu (%d Punkte anders)' % sum(1 for i in range(len(a1)) if a1[i] != a2[i]))
render(cpu, '/tmp/mini_pos.png', 3)
o0 = v9('MUO0'); nch = v9('MUNCH')
def vols(): return [reg.get(0x40 + o0 + k, 0) for k in range(2 * nch)]
check(max(vols()) > 0, 'vorher laut: %s' % vols()[:4])
# 2.4.4: Lautstaerkeregler ueber den Knoepfen (ui12.inc): Klick setzt die Stufe
v0 = v9('MUVOL')
click(wx + 78 + 30 + 3, wy + 76 - 17 - 13 + 4); idle(2)
check(v9('MUVOL') == 3, 'Regler: Klick auf die vierte Raste -> Lautstaerke 3 (%d)' % v9('MUVOL'))
click(wx + 78 + 85, wy + 76 - 17 - 13 + 4); idle(2)
check(v9('MUVOL') == 8, 'ganz rechts: 8 (%d)' % v9('MUVOL'))
render(cpu, '/tmp/mini_v.png', 3)
# 2.4.8: Schieber laesst sich ziehen
yy = wy + 76 - 17 - 13 + 4
cpu.events += [(0, wx + 78 + 82, yy, 0), (1, wx + 78 + 82, yy, 0)] + [(0, wx + 78 + 82 - 10 * k, yy, 0) for k in range(1, 6)] + [(2, wx + 78 + 32, yy, 0)]
settle(); idle(2)
check(v9('MUVOL') == 3, 'Schieber von ganz rechts auf die vierte Raste gezogen (%d)' % v9('MUVOL'))
click(wx + 78 + 85, yy); idle(2)
# Knopf Pause: WX+6..50, Zeile WY+76-17
bx, by = wx + 8, wy + 76 - 17 + 4
click(bx, by); idle(2)
check(v9('MUPAU') == 1 and max(vols()) == 0, 'Pause: alle Oszillatoren stumm %s' % vols()[:4])
p0 = (v9('MUPOS'), v9('MUROW'))
for k in range(5): far('xf_mu_tick'); run(cpu, 400000); settle()
check((v9('MUPOS'), v9('MUROW')) == p0, 'Pause: Takt ruht (%s)' % (p0,))
render(cpu, '/tmp/mini_p.png', 3)
click(bx, by); idle(2)
check(v9('MUPAU') == 0 and max(vols()) > 0, 'Spielen: wieder laut')
for k in range(40): far('xf_mu_tick'); run(cpu, 40000); settle()
check((v9('MUPOS'), v9('MUROW')) != p0, 'Takt laeuft wieder')
key(0x1B); idle(2)
print('nach Esc WIN', w('WIN'), 'MUON', v9('MUON'))
check(w('WIN') != 62 and v9('MUON') == 1, 'Esc schliesst, Musik laeuft weiter')
click(262, 193); idle(4)
click(wx + 96, by); idle(2)                     # Stopp
check(v9('MUON') == 0, 'Stopp beendet die Musik')
key(0x1B); idle(2)
click(262, 193); idle(4)
check(w('WIN') == 57, 'ohne Musik oeffnet die Note den grossen Player (WIN %d)' % w('WIN'))
print('ALLES OK' if twbase.ok else 'FEHLER')
