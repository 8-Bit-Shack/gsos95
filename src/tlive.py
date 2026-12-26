#!/usr/bin/env python3
# 2.4.12: Fenster, die hinten liegen, werden weiter aufgefrischt (Uhr hinter einem anderen Fenster)
from twbase import *
import twbase, t3
cpu = boot(); settle()
X12 = 0x390000
def menu(g, n):
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
def later(t=70):
    cpu.tickofs = getattr(cpu, 'tickofs', 0) + t; settle(); settle()
menu(0, 12); settle(); check(w('WIN') == 88, 'Uhr offen')
menu(0, 6); settle(); check(w('WIN') == 73 and w('NWIN') == 2, 'Stoppuhr davor (zwei Fenster)')
wr0 = lbl['wrecs']
x, y, ww, hh = [cpu.rd16(ADDR + wr0 + o) for o in (2, 4, 22, 24)]      # Fenster 0 = Uhr
print('Uhr bei', x, y, ww, hh)
# ein Stueck des Uhrfensters auf dem Schirm verderben, das nicht unter der Stoppuhr liegt
x1, y1 = [cpu.rd16(ADDR + wr0 + 298 + o) for o in (2, 4)]
row = y + hh - 6; a = 0xE12000 + row * 160 + (x + 6) // 2
covered = y1 <= row < y1 + cpu.rd16(ADDR + wr0 + 298 + 24) and x1 <= x + 6 < x1 + cpu.rd16(ADDR + wr0 + 298 + 22)
print('Probe-Zeile', row, 'verdeckt', covered)
before = bytes(cpu.mem[a:a + 4])
for k in range(4): cpu.mem[a + k] = 0x77
dio = getattr(cpu, 'dio', 0)
for i in range(6): later()
after = bytes(cpu.mem[a:a + 4])
check(covered or after == before, 'nach einigen Sekunden ist das hintere Fenster neu gezeichnet (%s -> %s)' % (before.hex(), after.hex()))
check(w('WIN') == 73 and w('NWIN') == 2, 'die Stoppuhr bleibt vorn')
key(0x1B); settle(); key(0x1B); settle(); check(w('NWIN') == 0, 'beide geschlossen')
later(); later(); check(w('NWIN') == 0, 'ohne Fenster passiert nichts')
print('ALLES OK' if twbase.ok else 'FEHLER')
