# 2.1.48: FreeCell (Fensterart 29)
from twbase import *
import twbase
X5 = 0x360000                                   # 2.1.85: Spiele liegen in Bank X9
def w6(n): return cpu.rd16(X5 + lbl[n])
def b6(n, i=0): return cpu.mem[X5 + lbl[n] + i]
def s6(n, v): cpu.wr16(X5 + lbl[n], v)
cpu = boot(); settle()
key(9); key(0x15); key(0x0A); key(0x0A); key(0x0A); key(0x15); key(0x0A); key(0x0A); key(0x0D)   # Spiele > FreeCell
check(w('WIN') == 29, 'Start > Programme > Spiele > FreeCell (WIN %d)' % w('WIN'))
s6('FCGAME', 1); key(ord('r'))
col0 = [b6('FCP', 8 * 24 + i) for i in range(b6('FCN', 8))]
check(col0 == [41, 49, 7, 12, 11, 21, 23], 'Spiel 1 wie bei Windows: %r' % col0)
check(sum(b6('FCN', 8 + i) for i in range(8)) == 52, '52 Karten verteilt')
render(cpu, 'tfc_1.png', 3)
RY = 0
def colxy(i): return (6 + i * 38 + 15, RY + 68 + 20)
def cellxy(i): return (5 + i * 37 + 15, RY + 18 + 20)
click(*colxy(0)); check(w6('FCSEL') == 8, 'Spalte 0 gewaehlt')
click(*cellxy(0)); check(b6('FCN', 0) == 1 and b6('FCP', 0) == 23 and b6('FCN', 8) == 6, '6S in die freie Zelle')
key(ord('u')); check(b6('FCN', 0) == 0 and b6('FCN', 8) == 7, 'U: zurueck')
dclick(*colxy(1)); check(b6('FCN', 0) == 1 and b6('FCN', 9) == 6, 'Doppelklick: in eine freie Zelle')
# fast gewonnen: alles abgelegt bis auf den Pik-Koenig
for i in range(16): cpu.mem[X5 + lbl['FCN'] + i] = 0
for f in range(4): cpu.mem[X5 + lbl['FCN'] + 4 + f] = 13 if f < 3 else 12
for f in range(4):
    for r in range(13): cpu.mem[X5 + lbl['FCP'] + (4 + f) * 24 + r] = r * 4 + f
cpu.mem[X5 + lbl['FCN'] + 8] = 1; cpu.mem[X5 + lbl['FCP'] + 8 * 24] = 51
key(ord('x'))
click(*colxy(0)); click(*cellxy(2))
check(w6('FCWON') == 1, 'Pik-Koenig geht von selbst auf die Ablage: gewonnen')
render(cpu, 'tfc_2.png', 3)
key(0x1B)
check(w('NWIN') == 0, 'Esc schliesst')
print('ALLES OK' if twbase.ok else 'FEHLER')
