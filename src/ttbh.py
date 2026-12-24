# 2.4.5: Taskleiste verbirgt sich von selbst (Designs > Leiste verbergen)
from twbase import *
X5, X12 = 0x320000, 0x390000
cpu = boot(); settle()
v12 = lambda n: cpu.rd16(X12 + lbl[n])
def px(x, y):
    b = cpu.mem[0xE12000 + y * 160 + x // 2]
    return b & 15 if x & 1 else b >> 4
def far(name, B):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = B + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 400_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0); settle()
LKF = ADDR + lbl['NPREF'] + 2020
bg = px(100, 150)
def bar(): return [px(x, y) for y in range(186, 200) for x in range(0, 320, 7)]
b0 = bar()
def wait(t=60):
    cpu.icount += 40000 * t
    cpu.events += [(0, cpu.mouse[0], cpu.mouse[1], 0)]; settle(); settle()
cpu.events += [(0, 150, 100, 0)]; settle()
wait(); check(v12('THID') == 0 and bar() == b0, 'ab Werk: Leiste bleibt stehen')
far('xf_ds_open', X5)
wr = ADDR + lbl['wrecs'] + (w('NWIN') - 1) * 298
x, y = cpu.rd16(wr + 2), cpu.rd16(wr + 4)
click(x + 216 + 20, y + 90 + 12 * 5 + 5)
render(cpu, 'ttbh_0.png', 2)
check(cpu.mem[LKF] & 8, 'Designs: Leiste verbergen ein (%d)' % cpu.mem[LKF])
key(27); settle()
cpu.events += [(0, 150, 100, 0)]; settle()
wait()
render(cpu, 'ttbh_1.png', 2)
check(v12('THID') == 1 and set(bar()) == {bg}, 'Maus oben: nach kurzer Zeit ist die Leiste weg')
cpu.events += [(0, 150, 195, 0)]; settle(); settle()
check(v12('THID') == 0 and bar()[5] != bg, 'Maus am unteren Rand: Leiste da')
click(20, 193); settle()
check(cpu.rd16(cpu.D + 0xB2) != 0, 'Start laesst sich anklicken')
cpu.events += [(0, 60, 100, 0)]; settle(); wait()
check(v12('THID') == 0, 'solange das Startmenue offen ist, bleibt sie')
key(27); settle(); cpu.events += [(0, 150, 100, 0)]; settle(); wait()
check(v12('THID') == 1, 'Menue zu, Maus oben: wieder weg')
key(9); settle()
check(cpu.rd16(cpu.D + 0xB2) != 0 and v12('THID') == 0, 'Tab oeffnet das Startmenue, Leiste kommt')
key(27); settle()
