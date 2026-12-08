# 2.1.57: Spider-Solitaer (Fensterart 36)
from twbase import *
import twbase
X5 = 0x360000                                   # 2.1.85: Spiele liegen in Bank X9
def w6(n): return cpu.rd16(X5 + lbl[n])
def b6(n, i=0): return cpu.mem[X5 + lbl[n] + i]
def s6(n, v): cpu.wr16(X5 + lbl[n], v)
def sb(n, i, v): cpu.mem[X5 + lbl[n] + i] = v
cpu = boot(); settle()
key(9); key(0x15); key(0x0A); key(0x0A); key(0x0A); key(0x15)
for i in range(5): key(0x0A)
key(0x0D)
check(w('WIN') == 36, 'Start > Programme > Spiele > Spider (WIN %d)' % w('WIN'))
n = [b6('ZPN', i) for i in range(10)]; v = [b6('ZPV', i) for i in range(10)]
check(n == [6, 6, 6, 6, 5, 5, 5, 5, 5, 5] and v == [x - 1 for x in n] and w6('ZPSN') == 50, 'ausgeteilt: %r' % n)
cards = [b6('ZPP', c * 48 + i) for c in range(10) for i in range(n[c])] + [b6('ZPS', i) for i in range(50)]
check(sorted(cards) == sorted([r * 4 + 3 for r in range(13)] * 8), 'eine Farbe: 8 x 13 Pik')
render(cpu, 'tsp_1.png', 3)
# Stellung: Spalte 0 = Pik K..2, Spalte 1 = Pik A, sonst je eine Karte
for c in range(10): sb('ZPN', c, 1); sb('ZPV', c, 0); sb('ZPP', c * 48, 4 * 4 + 2)
sb('ZPN', 0, 12)
for i in range(12): sb('ZPP', i, (12 - i) * 4 + 3)
sb('ZPP', 48, 3)
s6('ZPSN', 10); s6('ZPF', 0)
def cx(c): return 1 + 4 + c * 31 + 12
click(2, 178)
click(cx(1), 26); check(w6('ZPSEL') == 1, 'Pik-As gewaehlt')
render(cpu, 'tsp_2.png', 3)
click(cx(0), 40)
check(w6('ZPF') == 1 and b6('ZPN', 0) == 0 and b6('ZPN', 1) == 0, 'K..A fertig: abgelegt')
key(ord('u')); check(b6('ZPN', 0) == 12 and b6('ZPN', 1) == 1 and w6('ZPF') == 0, 'U: zurueck')
click(cx(0), 16 + 11 * 11 + 5)   # Pik 2 (oberste von Spalte 0) waehlen ...
check(w6('ZPSEL') == 0 and w6('ZPSI') == 11, 'Pik 2 gewaehlt (SI %d)' % w6('ZPSI'))
click(cx(2), 30); check(b6('ZPN', 0) == 12, 'Pik 2 nicht auf Herz 5')
click(cx(0), 20)                 # Pik K: ganze Folge
check(w6('ZPSEL') == 0 and w6('ZPSI') == 0, 'ganze Folge gewaehlt (%x %d)' % (w6('ZPSEL'), w6('ZPSI')))
key(0x1B + 0) if False else None
click(2, 178)
key(ord(' ')); check(w6('ZPSN') == 0 and b6('ZPN', 0) == 13 and b6('ZPN', 5) == 2, 'Austeilen: zehn Karten')
render(cpu, 'tsp_3.png', 3)
key(ord('2')); check(w6('ZPSUIT') == 2 and w6('ZPSN') == 50, '2: neues Spiel mit zwei Farben')
key(0x1B); check(w('NWIN') == 0, 'Esc schliesst')
print('ALLES OK' if twbase.ok else 'FEHLER')
