#!/usr/bin/env python3
# 2.4.9/2.4.10: neue Programme im Startmenue (ui12.inc, Fensterarten 72..): Stoppuhr/Wecker, Snake
from twbase import *
import twbase, t3
cpu = boot(); settle()
X12 = 0x390000
def v(n): return cpu.rd16(X12 + lbl[n])
def menu(g, n):
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
def later(t):
    cpu.tickofs = getattr(cpu, 'tickofs', 0) + t; settle(); settle()
# 2.4.10: Stoppuhr laeuft hinten und geschlossen weiter; Task-Manager zeigt die Auslastung
menu(0, 6); key(0x20); later(120)
check(w('WIN') == 73 and v('CSJR') == 1, 'Stoppuhr laeuft')
n = 9; menu(1, n); settle()
check(w('WIN') == 54 and w('NWIN') == 2, 'Task-Manager davor (Eintrag %d)' % n)
a = v('CSJV'); later(300)
check(v('CSJR') == 1 and 45 <= v('CSJV') - a <= 56, 'Stoppuhr hinten zaehlt weiter (%d -> %d)' % (a, v('CSJV')))
check(abs(v('CSJB') - v('CSJV')) < 12, 'und wurde hinten neu gezeichnet (%d)' % v('CSJB'))
for i in range(6): later(60)
h = [cpu.mem[0x390000 + lbl['CPH'] + i] for i in range(44)]
print('Verlauf', h, 'max', v('CPMAX'))
check(v('CPMAX') > 0 and all(x <= 100 for x in h), 'Auslastung gemessen')
render(cpu, 'tbg_1.png', 3)
key(0x1B); settle()
check(w('WIN') == 73, 'Stoppuhr wieder vorn')
a = v('CSJV'); key(0x1B); settle()
check(w('NWIN') == 0 and v('CSJR') == 1, 'geschlossen: laeuft weiter')
later(300); menu(0, 6)
check(w('WIN') == 73 and v('CSJR') == 1 and 45 <= v('CSJV') - a <= 58, 'wieder geoeffnet: 5 s weiter (%d -> %d)' % (a, v('CSJV')))
print('ALLES OK' if twbase.ok else 'FEHLER')
