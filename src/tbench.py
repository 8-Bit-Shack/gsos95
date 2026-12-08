# 2.1.76: Tempo messen im Systemmonitor (Taste B)
from twbase import *
import twbase
X5 = 0x320000
def w5(n): return cpu.rd16(X5 + lbl[n])
cpu = boot(); settle()
key(9); key(0x15); key(0x0A); key(0x15)
for i in range(2): key(0x0A)
key(0x0D)
check(w('WIN') == 30, 'Systemmonitor offen')
check(w5('MOBMZ') == 0, 'noch nicht gemessen')
key(ord('b'))
for i in range(40):
    if w5('MOBMZ'): break
    settle()
m = w5('MOBMZ')
check(m > 0 and w5('MOBRZ') == 60, 'gemessen: %d,%d MHz (Tickrate %d, Runden %d)' % (m // 10, m % 10, w5('MOBRZ'), w5('MOBNZ')))
# Erwartung im Emulator: 60 Ticks = 2,4 Mio. Befehle, Runde = 32768 Befehle -> etwa 73 Runden
check(60 <= w5('MOBNZ') <= 75, 'Rundenzahl passt zum Emulator-Takt (%d)' % w5('MOBNZ'))
render(cpu, 'tbench.png', 3)
# Knopf "Tempo messen"
cpu.wr16(X5 + lbl['MOBMZ'], 0)
a = ADDR + lbl['wrecs'] + (w('NWIN') - 1) * 298
wx, wy, ww = cpu.rd16(a + 2), cpu.rd16(a + 4), cpu.rd16(a + 22)
dx, dy = [(v ^ 0x8000) - 0x8000 for v in (cpu.rd16(cpu.D + 8), cpu.rd16(cpu.D + 10))]
print('mon', wx, wy, ww, dx, dy)
click(wx + ww - 70 + 30, wy + 37 + 6)
for i in range(40):
    if w5('MOBMZ'): break
    settle()
check(w5('MOBMZ') > 0, 'Knopf misst ebenfalls (%d)' % w5('MOBMZ'))
render(cpu, 'tbench2.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
