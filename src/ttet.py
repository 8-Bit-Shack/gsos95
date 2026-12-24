#!/usr/bin/env python3
# 2.4.10: Tetris (ui12.inc, Fensterart 76)
from twbase import *
import twbase, t3
cpu = boot(); settle()
X12 = 0x390000
def v(n): return cpu.rd16(X12 + lbl[n])
def sv(n): x = v(n); return x - 65536 if x > 32767 else x
def fld(): return [list(cpu.mem[X12 + lbl['CTTF'] + r * 10:X12 + lbl['CTTF'] + r * 10 + 10]) for r in range(18)]
def later(t): cpu.tickofs = getattr(cpu, 'tickofs', 0) + t; settle(); settle()
SH = [[(cpu.mem[X12 + lbl['tt_sh'] + (p * 4 + o) * 4 + i] & 15, cpu.mem[X12 + lbl['tt_sh'] + (p * 4 + o) * 4 + i] >> 4) for i in range(4)] for p in range(7) for o in range(4)]
def cells(): return sorted((sv('CTTX') + x, v('CTTY') + y) for x, y in SH[v('CTTP') * 4 + v('CTTO')])
def menu(g, n):
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
menu(3, 10)
check(w('WIN') == 76, 'Tetris offen (WIN %d)' % w('WIN'))
check(all(len(set(c)) == 4 and all(0 <= x < 4 and 0 <= y < 4 for x, y in c) for c in SH), 'alle 28 Formen haben vier verschiedene Zellen im 4x4-Feld')
check(v('CTTS') == 0 and not any(any(r) for r in fld()), 'leeres Feld, wartet')
later(100); y0 = v('CTTY'); check(y0 == 0, 'vor dem Start faellt nichts')
key(0x20); check(v('CTTS') == 1, 'Leertaste: los')
later(31); check(v('CTTY') == 1, 'nach einer halben Sekunde eine Zeile tiefer')
c0 = cells(); key(0x08); c1 = cells()
check(c1 == sorted((x - 1, y) for x, y in c0), 'Pfeil links schiebt')
for i in range(12): key(0x08)
check(min(x for x, y in cells()) == 0, 'links an der Wand ist Schluss')
for i in range(14): key(0x15)
check(max(x for x, y in cells()) == 9, 'rechts auch')
o = v('CTTO'); key(0x0B); o2 = v('CTTO')
check(all(0 <= x < 10 for x, y in cells()), 'Drehen bleibt im Feld (Drehung %d -> %d)' % (o, o2))
render(cpu, 'ttet_0.png', 3)
p = v('CTTP'); nx = v('CTTN'); before = cells()
key(0x20)
f = fld()
check(sum(1 for r in f for c in r if c) == 4 and any(f[17]) and v('CTTP') == nx and v('CTTY') == 0, 'Leertaste laesst fallen: vier Zellen liegen unten, der naechste Stein kommt')
# eine Reihe fast voll machen: der Stein I (liegend) fuellt die Luecke von vier Zellen
key(ord('p')); check(v('CTTS') == 2, 'P: Pause')
a = v('CTTY'); later(200); check(v('CTTY') == a, 'in der Pause faellt nichts')
for r in range(18):
    for c in range(10): cpu.mem[X12 + lbl['CTTF'] + r * 10 + c] = 0
for c in range(10):
    if not 3 <= c <= 6: cpu.mem[X12 + lbl['CTTF'] + 17 * 10 + c] = 9
    cpu.mem[X12 + lbl['CTTF'] + 16 * 10 + c] = 5 if c in (0, 9) else 0     # darueber zwei einzelne Zellen
cpu.wr16(X12 + lbl['CTTP'], 0); cpu.wr16(X12 + lbl['CTTO'], 0); cpu.wr16(X12 + lbl['CTTX'], 3); cpu.wr16(X12 + lbl['CTTY'], 0)
key(ord('p')); check(v('CTTS') == 1, 'P: weiter')
key(0x20)
f = fld()
check(v('CTTL') == 1 and v('CTTSC') == 40, 'volle Reihe geraeumt: 1 Reihe, 40 Punkte (%d, %d)' % (v('CTTL'), v('CTTSC')))
check(f[17] == [5] + [0] * 8 + [5] and not any(any(r) for r in f[:17]), 'die Reihe darueber ist nachgerutscht, sonst ist das Feld leer')
render(cpu, 'ttet_1.png', 3)
# Feld bis oben fuellen: Spiel aus
for r in range(0, 18):
    for c in range(3, 7): cpu.mem[X12 + lbl['CTTF'] + r * 10 + c] = 7
cpu.wr16(X12 + lbl['CTTY'], 0)
later(40); later(40)
check(v('CTTS') == 3, 'kein Platz mehr: Spiel aus')
key(0x20); check(v('CTTS') == 1 and v('CTTL') == 0 and not any(any(r) for r in fld()), 'Leertaste: neues Spiel')
key(0x1B); check(w('WIN') != 76, 'Esc schliesst')
print('ALLES OK' if twbase.ok else 'FEHLER')
