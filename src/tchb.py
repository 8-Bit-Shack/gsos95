# 2.4.8: Schach - letzter Zug als gelber Rahmen, der vier Sekunden blinkt und dann verschwindet
from twbase import *
import twbase, t3
from emu import render
X5 = 0x320000
X8 = 0x350000
X6 = 0x330000
import sys
sys.path.insert(0, 'tools')
import chessref
cpu = boot(); settle()
def far(name, bank=X8):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = bank + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 400_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0); settle()
def px(x, y): return cpu.mem[0xE12000 + y * 160 + x // 2] >> (0 if x & 1 else 4) & 15
from emu import render
def r8(n): return cpu.rd16(X8 + lbl[n])
def w8(n, v): cpu.wr16(X8 + lbl[n], v)
def setpos(p):
    b = X8 + lbl['SCB']
    for i in range(128): cpu.mem[b + i] = p.b[i]
    w8('SCSTM', p.stm); w8('SCCAS', p.cas); w8('SCEP', p.ep)
    cpu.wr16(X8 + lbl['SCKP'], p.kp[0]); cpu.wr16(X8 + lbl['SCKP'] + 2, p.kp[1])
def perft(d):
    cpu.A = d
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X8 + lbl['xf_sc_perft']; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30); cpu.A = d
    run(cpu, 400_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0)
    return cpu.rd16(X8 + lbl['SXN']) | cpu.rd16(X8 + lbl['SXN'] + 2) << 16
def idle(n=8):
    for i in range(n): settle()
X12 = 0x390000
v12 = lambda n: cpu.rd16(X12 + lbl[n])
far('xf_sc_open', X8); idle(2)
wr0 = lbl['wrecs'] + (w('NWIN') - 1) * 298
wx, wy = cpu.rd16(ADDR + wr0 + 2), cpu.rd16(ADDR + wr0 + 4)
def sqxy(s):
    f, r = s & 7, s >> 4
    return wx + 6 + f * 18 + 9, wy + 16 + (7 - r) * 18 + 9
def yel(s):                      # gelbe Punkte im Feld
    x, y = sqxy(s); return sum(1 for a in range(x - 9, x + 9) for b in range(y - 9, y + 9) if px(a, b) == 9)
click(*sqxy(chessref.sq('e2'))); click(*sqxy(chessref.sq('e4')))
for k in range(6): idle(2)
lf, lt = r8('SCLF'), r8('SCLT')
print('Computer:', chessref.name(lf), chessref.name(lt), 'CSCA', v12('CSCA'))
cpu.events += [(0, wx + 250, wy + 150, 0)]; settle()
seen = set()
for k in range(40):
    cpu.icount += 40000 * 7
    cpu.events += [(0, wx + 250 + k % 2, wy + 150, 0)]; settle()
    seen.add((yel(lf), yel(lt)))
    if yel(lt) > 0: render(cpu, 'tchb_0.png', 3)
print('gesehen', sorted(seen))
check((0, 0) in seen and any(a > 0 and b > 0 for a, b in seen), 'Rahmen blinkt: mal da, mal weg')
check(all(a <= 136 for a, b in seen), 'nur ein Rahmen, kein gefuelltes Feld (%d Punkte)' % max(a for a, b in seen))
cpu.icount += 40000 * 300
for k in range(4): cpu.events += [(0, wx + 250 + k % 2, wy + 150, 0)]; settle()
render(cpu, 'tchb_1.png', 3)
check(yel(lf) == 0 and yel(lt) == 0 and v12('CSCA') == 0, 'nach vier Sekunden ist er weg und bleibt weg')
