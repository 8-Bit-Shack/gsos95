# 2.1.99: Klick auf ein verdecktes Fenster holt es nach vorn - auch wenn Minesweeper oben ist
from twbase import *
import twbase
X9 = 0x360000
cpu = boot(); settle()
def far(name, bank):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = bank + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 50_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.setP(P0); settle()
far('xf_mu_open', X9)
check(w('WIN') == 57, 'Musik offen (%d)' % w('WIN'))
r0 = lbl['wrecs'] + (w('NWIN') - 1) * 298
mx, my = cpu.rd16(ADDR + r0 + 2), cpu.rd16(ADDR + r0 + 4)
mw, mh = cpu.rd16(ADDR + r0 + 22), cpu.rd16(ADDR + r0 + 24)
key(9); key(0x15)
for i in range(3): key(0x0A)
key(0x15); key(0x0D); idle(3)
check(w('WIN') == 20, 'Minesweeper oben (%d)' % w('WIN'))
r1 = lbl['wrecs'] + (w('NWIN') - 1) * 298
wx, wy = cpu.rd16(ADDR + r1 + 2), cpu.rd16(ADDR + r1 + 4)
ww, wh = cpu.rd16(ADDR + r1 + 22), cpu.rd16(ADDR + r1 + 24)
# Punkt im Musikfenster, der nicht von Minesweeper verdeckt ist
pt = None
for y in range(my + 2, my + mh - 2, 3):
    for x in range(mx + 2, mx + mw - 2, 3):
        if not (wx <= x < wx + ww and wy <= y < wy + wh) and y < 184:
            pt = (x, y); break
    if pt: break
print('Musik', mx, my, mw, mh, 'Mine', wx, wy, ww, wh, 'Klick', pt)
click(*pt); idle(2)
check(w('WIN') == 57, 'Klick aufs Musikfenster holt es nach vorn (%d)' % w('WIN'))
print('ALLES OK' if twbase.ok else 'FEHLER')
