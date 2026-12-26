#!/usr/bin/env python3
# 2.4.12: Labyrinth (Art 89, Bank X13)
from twbase import *
import twbase, t3
cpu = boot(); settle()
X13 = 0x3A0000
def v(n, i=0): return cpu.rd16(X13 + lbl[n] + 2 * i)
def wv(n, val, i=0): cpu.wr16(X13 + lbl[n] + 2 * i, val)
def b(n, i=0): return cpu.mem[X13 + lbl[n] + i]
def menu(g, n):
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
def later(t=12):
    cpu.tickofs = getattr(cpu, 'tickofs', 0) + t; settle(); settle()
menu(3, 11); settle()
check(w('WIN') == 89 and v('LYST') == 0 and v('LYP') == 9 * 15 + 7, 'Start > Spiele > Labyrinth, wartet')
n0 = v('LYN'); print('Punkte im Feld', n0)
check(n0 > 60 and v('LYLV') == 3, 'Punkte gezaehlt, drei Leben')
render(cpu, 'tneu5_0.png', 3)
# Verfolger weit weg halten: fuer die Bewegungstests ruhigstellen wir sie nicht, wir pruefen nur die Regeln
p = v('LYP'); key(0x08); check(v('LYST') == 1 and v('LYW') == 0, 'Pfeil links: los')
later(); d = p - v('LYP'); check(d in (1, 2) and v('LYSC') == d and v('LYN') == n0 - d, 'Schritte nach links, je Feld ein Punkt (%d)' % d)
g0 = (v('LYG'), v('LYG', 1))
later(); later(); later()
check((v('LYG'), v('LYG', 1)) != g0, 'die Verfolger ziehen')
check(all(b('LYB', v('LYG', i)) != 1 for i in (0, 1)) and b('LYB', v('LYP')) != 1, 'niemand steht in einer Wand')
render(cpu, 'tneu5_1.png', 3)
# Wand: Figur bleibt stehen, gemerkte Richtung greift spaeter
for i in range(12): later()
check(b('LYB', v('LYP')) != 1, 'laeuft nicht durch Waende')
# lange laufen lassen: Regeln bleiben heil
import random
random.seed(5)
for i in range(120):
    if v('LYST') == 0: key(random.choice([0x08, 0x15, 0x0B, 0x0A]))
    if v('LYST') >= 2: break
    if i % 4 == 0: key(random.choice([0x08, 0x15, 0x0B, 0x0A]))
    later()
    assert b('LYB', v('LYP')) != 1 and all(b('LYB', v('LYG', k)) != 1 for k in (0, 1))
print('Zustand', v('LYST'), 'Leben', v('LYLV'), 'Punkte', v('LYSC'), 'Rest', v('LYN'))
dots = sum(1 for i in range(165) if b('LYB', i) == 2)
check(dots == v('LYN') and v('LYSC') == n0 - v('LYN'), 'Punktestand und Rest stimmen mit dem Feld ueberein')
render(cpu, 'tneu5_2.png', 3)
# Verfolger faengt die Figur: Leben weg, zurueck auf Start
if v('LYST') < 2:
    if v('LYST') == 0: key(0x08)
    lv = v('LYLV'); wv('LYG', v('LYP')); later()
    check(v('LYLV') == lv - 1 and (v('LYST') == 0 or lv == 1), 'gefangen: ein Leben weniger, wartet wieder')
wv('LYLV', 1); key(0x08) if v('LYST') == 0 else None
wv('LYG', v('LYP')); later()
check(v('LYST') == 2, 'letztes Leben: aus')
render(cpu, 'tneu5_3.png', 3)
key(0x0D); check(v('LYST') == 0 and v('LYLV') == 3 and v('LYSC') == 0 and v('LYN') == n0, 'Return: neues Spiel')
# letzter Punkt: geschafft, Return: naechste Runde mit Punkten
for i in range(165):
    if b('LYB', i) == 2: cpu.mem[X13 + lbl['LYB'] + i] = 0
cpu.mem[X13 + lbl['LYB'] + v('LYP') - 1] = 2; wv('LYN', 1)
wv('LYG', 16); wv('LYG', 28, 1)
key(0x08); later()
check(v('LYST') == 3 and v('LYN') == 0, 'letzter Punkt: geschafft')
sc = v('LYSC'); key(0x0D); check(v('LYLVL') == 1 and v('LYN') == n0 and v('LYSC') == sc and v('LYST') == 0, 'Return: naechste Runde, Punkte bleiben')
key(0x1B); settle(); check(w('NWIN') == 0, 'Esc schliesst')
print('ALLES OK' if twbase.ok else 'FEHLER')
