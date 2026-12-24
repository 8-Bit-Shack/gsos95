# 2.4.5: Musikdateien auf das Musikfenster ziehen: auf die Wiedergabeliste; spielt nichts, beginnt das erste
from twbase import *
import twbase, t3, sys, os
sys.path.insert(0, 'tools')
from pdread import mount
X9 = 0x360000; X12 = 0x390000
v9 = lambda n: cpu.rd16(X9 + lbl[n]); v12 = lambda n: cpu.rd16(X12 + lbl[n])
IMG = os.environ.get('MODIMG', '/tmp/modimg')
r1 = mount(t3, IMG + '/MODULES.po', 4, '.SCSI2')
cpu = boot(); settle()
def far(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X9 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 400_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0); settle()
def pl(i):
    a = X12 + lbl['CPL'] + 130 * i
    return bytes(cpu.mem[a + 2:a + 2 + cpu.rd16(a)]).decode('latin1')
dclick(30, 16); settle()
dclick(176, 71); settle(); settle()
check(w('WIN') == 1, 'Explorer auf MODULES')
far('xf_mu_open')
check(w('WIN') == 57 and w('NWIN') == 2, 'Musikfenster offen')
click(150, 193)
check(w('WIN') == 1, 'Explorer vorn')
render(cpu, 'tpld_0.png', 2)
tbw = w('TBWV'); bx = 135 + w('QLX') + tbw + tbw // 2
def dragto(x0, y0):
    cpu.icount += 40000 * 120
    cpu.events += [(0, x0, y0, 0)]; settle()
    ev = [(1, x0, y0, 0)]
    for i in range(1, 9): ev.append((0, x0 + (bx - x0) * i // 8, y0 + (193 - y0) * i // 8, 0))
    cpu.events += ev
    while cpu.events: run(cpu, 200_000)
    run(cpu, 400_000)
    cpu.icount += 40000 * 60
    cpu.events += [(0, bx, 193, 0)]
    while cpu.events: run(cpu, 200_000)
    run(cpu, 30_000_000)
    cpu.events += [(0, 100, 80, 0)]
    while cpu.events: run(cpu, 200_000)
    run(cpu, 3_000_000)
    cpu.events += [(2, 100, 80, 0)]; settle(); settle(); settle()
dragto(175, 52)
print('Liste', v12('CPLN'), pl(0), 'ON', v9('MUON'), 'WIN', w('WIN'))
check(v12('CPLN') == 1 and pl(0).upper().startswith(':MODULES:') and v9('MUON') == 1 and w('WIN') == 57, 'abgelegt: auf der Liste und spielt')
click(150, 193)
dragto(247, 52)
print('Liste', v12('CPLN'), pl(1), 'ON', v9('MUON'), 'BLON', v12('BLON'))
check(v12('CPLN') == 2 and pl(1) != pl(0) and v12('BLON') == 1, 'zweites Stueck: nur auf die Liste, Sprechblase')
render(cpu, 'tpld_1.png', 2)
