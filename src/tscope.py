# 2.1.89: Oszilloskop im Player (Taste O): liest Register $60+n des Klangchips
# und zeichnet die Wellenform je Kanal.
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
rds = []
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
    if a == 0xE0C03C: return 0
    if a == 0xE0C03D and cur['ctl'] & 0x40: return 0   # 2.1.94: Klang-RAM (Sicherung)
    if a == 0xE0C03D:                         # Register $60+n: Sinus je Kanal
        r = cur['reg']
        if 0x60 <= r < 0x80:
            import math
            cur['n'] = cur.get('n', 0) + 1
            rds.append(r)
            return int(128 + 100 * math.sin(cur['n'] / 7.0 * (1 + (r & 7))))
        return reg.get(r, 0)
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
check(v9('MUON') == 1 and w('WIN') == 57, 'Player offen, Musik spielt')
key(ord('o')); idle(2)
check(v9('MUOSC') == 1, 'Taste O: Oszilloskop an')
o0 = v9('MUO0'); nch = v9('MUNCH')
osc = sorted(set(rds))
check(len(rds) >= 64 * nch, '%d Lesungen von Register $60+n (%d Kanaele)' % (len(rds), nch))
check(all(0x60 + o0 <= r < 0x60 + o0 + 2 * nch for r in osc), 'nur die eigenen Oszillatoren gelesen: %s' % [hex(r) for r in osc])
render(cpu, '/tmp/scope.png', 3)
# gruene Punkte in jeder Saeule
def px(x, y): return cpu.mem[0xE12000 + y * 160 + x // 2] >> (0 if x & 1 else 4) & 15
wr0 = lbl['wrecs'] + (w('NWIN') - 1) * 298
wx, wy = cpu.rd16(ADDR + wr0 + 2), cpu.rd16(ADDR + wr0 + 4)
g = sum(1 for x in range(wx + 184, wx + 296) for y in range(wy + 30, wy + 94) if px(x, y) == 10)
check(g > 150, 'Wellenform gezeichnet (%d gruene Punkte)' % g)
key(ord('o')); idle(40)
check(v9('MUOSC') == 2, 'Taste O: Spektrum (2.1.92)')
render(cpu, '/tmp/spec.png', 3)
sb = [cpu.rd16(X9 + lbl['MUSB'] + 2 * i) for i in range(16)]
check(sum(1 for v in sb if v) >= 2, 'Spektrum hat Baender: %s' % sb)
blk = sum(1 for x in range(wx + 184, wx + 280) for y in range(wy + 30, wy + 94) if px(x, y) == 0)
col = sum(1 for x in range(wx + 184, wx + 280) for y in range(wy + 30, wy + 94) if px(x, y) in (10, 9, 7))
check(blk > 1000 and col > 40, 'Spektrum gezeichnet (%d schwarz, %d farbig)' % (blk, col))
key(ord('o')); idle(20)
check(v9('MUOSC') == 3, 'Taste O: Punkte (2.4.1)')
dots = sum(1 for x in range(wx + 184, wx + 280) for y in range(wy + 30, wy + 94) if px(x, y) in (10, 9, 7, 15))
check(dots > 20, 'Spektrum in Punkten gezeichnet (%d)' % dots)
key(ord('o')); idle(2)
check(v9('MUOSC') == 0, 'Taste O: wieder Pegel')
key(ord('s')); idle(40)
check(v9('MUSPB') == 1, 'Taste S: Spektrum zusaetzlich (2.1.92)')
render(cpu, '/tmp/spec_both.png', 3)
up = sum(1 for x in range(wx + 184, wx + 280) for y in range(wy + 28, wy + 60) if px(x, y) in (10, 9, 7))
lo = sum(1 for x in range(wx + 184, wx + 280) for y in range(wy + 64, wy + 95) if px(x, y) in (10, 9, 7))
bl = sum(1 for x in range(wx + 184, wx + 280) for y in range(wy + 64, wy + 95) if px(x, y) == 0)
check(up > 100 and lo > 40 and bl > 500, 'oben Pegel (%d), unten Spektrum (%d farbig, %d schwarz)' % (up, lo, bl))
key(ord('s')); idle(2)
check(v9('MUSPB') == 0, 'Taste S: wieder nur Pegel')
# 2.1.92: Knoepfe Ansicht (x+184, b 50) und +Spektrum (x+238, b 58) bei y+129
click(wx + 184 + 25, wy + 129 + 7); idle(4)
check(v9('MUOSC') == 1, 'Knopf Ansicht: Oszilloskop')
click(wx + 184 + 25, wy + 129 + 7); idle(4)
check(v9('MUOSC') == 2, 'Knopf Ansicht: Spektrum')
click(wx + 238 + 29, wy + 129 + 7); idle(20)
check(v9('MUOSC') == 0 and v9('MUSPB') == 1, 'Knopf +Spektrum: Balken mit Spektrum')
render(cpu, '/tmp/spec_btn.png', 3)
click(wx + 238 + 29, wy + 129 + 7); idle(4)
check(v9('MUSPB') == 0, 'Knopf +Spektrum: wieder aus')
# 2.1.94: Ansicht und Lautstaerke in GSOS95.NET (NPREF+2004/2005)
click(wx + 238 + 29, wy + 129 + 7); idle(4)
np = ADDR + lbl['NPREF'] + 2004
check(cpu.mem[np] == 0x84 and cpu.mem[np + 1] == v9('MUVOL'), 'Ansicht gemerkt (%02x %02x)' % (cpu.mem[np], cpu.mem[np + 1]))
cpu.wr16(X9 + lbl['MUOSC'], 0); cpu.wr16(X9 + lbl['MUSPB'], 0)
far('mu_pld') if False else None
print('ALLES OK' if twbase.ok else 'FEHLER')
