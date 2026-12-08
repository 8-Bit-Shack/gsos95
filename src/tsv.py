# 2.1.67: Schiffe versenken gegen den Computer (Fensterart 46)
from twbase import *
import twbase
X6 = 0x330000
def w6(n, i=0): return cpu.rd16(X6 + lbl[n] + i)
def b6(n, i): return cpu.mem[X6 + lbl[n] + i]
cpu = boot(); settle()
key(9); key(0x15); key(0x0A); key(0x0A); key(0x0A); key(0x15)
for i in range(7): key(0x0A)
key(0x0D)
check(w('WIN') == 46, 'Spiele > Schiffe versenken (WIN %d)' % w('WIN'))
def fleet(n):
    cells = [b6(n, i) & 0x0F for i in range(100)]
    return sorted(cells.count(k) for k in range(1, 6)), sum(1 for c in cells if c)
check(fleet('SVME') == ([2, 3, 3, 4, 5], 17), 'eigene Flotte 5-4-3-3-2 %r' % (fleet('SVME'),))
check(fleet('SVCM') == ([2, 3, 3, 4, 5], 17), 'Computerflotte 5-4-3-3-2')
def straight(n):
    for k in range(1, 6):
        c = [i for i in range(100) if b6(n, i) & 0x0F == k]
        rows = {i // 10 for i in c}; cols = {i % 10 for i in c}
        if not ((len(rows) == 1 and max(cols) - min(cols) == len(c) - 1) or (len(cols) == 1 and max(rows) - min(rows) == len(c) - 1)): return False
    return True
check(straight('SVME') and straight('SVCM'), 'Schiffe liegen gerade und am Stueck')
check(w6('SVST') == 2 and w6('SVNET') == 0, 'Sie beginnen')
render(cpu, 'tsv_a.png', 3)
dx, dy = [(v ^ 0x8000) - 0x8000 for v in (cpu.rd16(cpu.D + 8), cpu.rd16(cpu.D + 10))]; print('DXO', dx, dy)
def shoot(i):
    click(dx + 40 + 136 + (i % 10) * 11 + 5, dy + 16 + 28 + (i // 10) * 9 + 4)
# ein Wasserschuss
water = next(i for i in range(100) if b6('SVCM', i) == 0)
shoot(water)
check(b6('SVEN', water) == 1, 'Wasser markiert')
check(w6('SVST') == 3, 'danach ist der Computer dran')
cpu.tickofs = getattr(cpu, 'tickofs', 0) + 60; settle(); settle()
check(w6('SVHTOT') >= 1 or any(b6('SVME', i) == 0x40 for i in range(100)), 'Computer hat geschossen')
# alle Schiffe abschiessen (der Computer schiesst dazwischen)
n = 0
while w6('SVST') not in (4, 5) and n < 300:
    n += 1
    if w6('SVST') == 2:
        t = next((i for i in range(100) if b6('SVCM', i) & 0x0F and not b6('SVEN', i)), None)
        if t is None: break
        shoot(t)
    else:
        cpu.tickofs += 60; settle()
print('Zuege', n, 'Status', w6('SVST'), 'Treffer Computer', w6('SVHTOT'))
check(w6('SVST') in (4, 5), 'Spiel zu Ende')
if w6('SVST') == 4:
    check(sum(1 for i in range(100) if b6('SVEN', i) == 3) == 17, 'alle 17 Felder versenkt (schwarz)')
check(w6('SVCTOT') == 17 or w6('SVHTOT') == 17, 'Zaehler stimmen')
render(cpu, 'tsv_b.png', 3)
click(dx + 40 + 8 + 20, dy + 16 + 156 - 20 + 5)       # Neues Spiel
check(w6('SVST') == 2 and w6('SVCTOT') == 0 and fleet('SVCM')[1] == 17, 'Neues Spiel')
key(0x1B)
check(w('NWIN') == 0, 'Esc schliesst')
print('ALLES OK' if twbase.ok else 'FEHLER')
