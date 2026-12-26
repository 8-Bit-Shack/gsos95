#!/usr/bin/env python3
# 2.4.9/2.4.10: neue Programme im Startmenue (ui12.inc, Fensterarten 72..): Stoppuhr/Wecker, Snake
from twbase import *
import twbase, t3
cpu = boot(); settle()
X12 = 0x390000
def v(n): return cpu.rd16(X12 + lbl[n])
# 2.4.12: 2048, Memory, Weltzeit, Bestwerte, zu zweit
X12 = 0x390000
def v(n, i=0): return cpu.rd16(X12 + lbl[n] + 2 * i)
def wv(n, val, i=0): cpu.wr16(X12 + lbl[n] + 2 * i, val)
def menu(g, n):
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
def win():
    wr0 = lbl['wrecs'] + (w('NWIN') - 1) * 298
    return cpu.rd16(ADDR + wr0 + 2), cpu.rd16(ADDR + wr0 + 4)
import random
# ---- 2048: gegen ein Modell
menu(5, 3); settle()
check(w('WIN') == 78, 'Start > Denkspiele > 2048 (WIN %d)' % w('WIN'))
def b16(): return [v('C2B', i) for i in range(16)]
b = b16(); check(sum(1 for x in b if x) == 2 and all(x in (0, 1, 2) for x in b), 'zwei Steine am Anfang')
def model(b, d):
    b = b[:]; sc = 0
    for i in range(4):
        idx = {0: [i * 4 + k for k in range(4)], 1: [i * 4 + 3 - k for k in range(4)], 2: [k * 4 + i for k in range(4)], 3: [(3 - k) * 4 + i for k in range(4)]}[d]
        line = [b[j] for j in idx if b[j]]; out = []; k = 0
        while k < len(line):
            if k + 1 < len(line) and line[k] == line[k + 1]: out.append(line[k] + 1); sc += 1 << (line[k] + 1); k += 2
            else: out.append(line[k]); k += 1
        out += [0] * (4 - len(out))
        for j, val in zip(idx, out): b[j] = val
    return b, sc
KEYS = {0: 0x08, 1: 0x15, 2: 0x0B, 3: 0x0A}; rnd = random.Random(7); bad = 0; n = 0
while v('C2S') == 0 and n < 400:
    b = b16(); p = v('C2P'); d = rnd.randrange(4); mb, sc = model(b, d)
    key(KEYS[d]); n += 1; a = b16()
    if mb == b:
        if a != b: bad += 1; print('unveraenderter Zug aendert', d, b, a)
    else:
        diff = [i for i in range(16) if a[i] != mb[i]]
        if len(diff) != 1 or mb[diff[0]] != 0 or a[diff[0]] not in (1, 2) or v('C2P') != min(p + sc, 65535): bad += 1; print('falsch', d, b, mb, a, p, sc, v('C2P'))
check(bad == 0 and n > 30, '2048: %d Zuege wie das Modell (Schieben, Verschmelzen, Punkte, neuer Stein)' % n)
b = b16()
check(v('C2S') == 3 and all(model(b, d)[0] == b for d in range(4)), 'Ende erst, wenn kein Zug mehr geht (Punkte %d)' % v('C2P'))
render(cpu, 'tneu_1.png', 3)
cpu.tickofs = getattr(cpu, 'tickofs', 0) + 30; settle(); settle()
check(v('HSB', 2) == v('C2P') and any('GSOS95.HSC' in k.upper() for k in t3.FILES), 'Bestwert gemerkt und gespeichert (%d)' % v('HSB', 2))
key(ord('n')); settle(); check(v('C2S') == 0 and v('C2P') == 0, 'N: neues Spiel')
key(0x1B); settle()
# ---- Memory
menu(5, 4); settle()
check(w('WIN') == 79, 'Start > Denkspiele > Memory')
ids = [v('QCMC', i) for i in range(24)]
check(sorted(ids) == sorted(list(range(12)) * 2), '12 Paare, gemischt (%s...)' % ids[:6])
wx, wy = win()
def mcl(i): click(wx + 8 + (i % 6) * 27 + 12, wy + 18 + (i // 6) * 27 + 12)
a0 = 0; b0 = ids.index(ids[0], 1); c0 = next(i for i in range(1, 24) if ids[i] != ids[0])
mcl(a0); check(v('QCMF', a0) == 1 and v('QCM1') == a0, 'erste Karte offen')
mcl(c0); check(v('QCMF', c0) == 1 and v('QCM2') == c0 and v('QCMM') == 1, 'zweite, falsche Karte: beide offen, ein Versuch')
render(cpu, 'tneu_2.png', 3)
cpu.tickofs = getattr(cpu, 'tickofs', 0) + 120; settle(); settle()
check(v('QCMF', a0) == 0 and v('QCMF', c0) == 0 and v('QCM2') == 0xFFFF, 'nach gut einer Sekunde wieder verdeckt')
mcl(a0); mcl(b0)
check(v('QCMF', a0) == 2 and v('QCMF', b0) == 2 and v('QCMPF') == 1, 'Paar gefunden: bleibt offen')
for k in range(12):
    p = [i for i in range(24) if ids[i] == k]
    if v('QCMF', p[0]) != 2: mcl(p[0]); mcl(p[1])
check(v('QCMS') == 2 and v('QCMPF') == 12, 'alle Paare: fertig (%d Versuche)' % v('QCMM'))
cpu.tickofs = getattr(cpu, 'tickofs', 0) + 30; settle(); settle()
check(v('HSB', 3) == v('QCMM'), 'Bestwert Memory = wenigste Versuche (%d)' % v('HSB', 3))
render(cpu, 'tneu_3.png', 3)
key(0x1B); settle()
# ---- Weltzeit
menu(0, 7); settle()
check(w('WIN') == 83 and v('CUW') == 1 and v('HSB', 7) == 13, 'Start > Werkzeuge > Weltzeit, Zone ab Werk UTC+1')
render(cpu, 'tneu_4.png', 3)
key(ord('+')); check(v('HSB', 7) == 14, '+ stellt die eigene Zone')
key(ord('-')); key(ord('-')); check(v('HSB', 7) == 12, '- auch')
key(ord('+')); key(0x1B); settle()
# ---- zu zweit
menu(5, 2); settle()
key(ord('2')); settle(); check(v('CBG2') == 1 and v('CBGT') == 1, 'Vier gewinnt, Taste 2: zu zweit')
wx, wy = win()
def ccl(c): click(wx + 32 + c * 16 + 8, wy + 18 + 8 + 40)
for c in (0, 1, 0, 1, 0, 1):
    ccl(c)
bb = [v('CBB', i) for i in range(42)]
check(bb.count(1) == 3 and bb.count(2) == 3 and v('CBGT') == 1 and v('CBGS') == 0, 'abwechselnd, kein Computer (%d Zuege)' % v('CBGM'))
ccl(0)
check(v('CBGS') == 2 and v('CBGWN') == 1, 'Spieler 1 setzt den vierten: gewonnen')
render(cpu, 'tneu_5.png', 3)
key(ord('2')); settle(); check(v('CBG2') == 0, 'noch einmal 2: wieder gegen den Computer')
key(0x1B); settle()
print('ALLES OK' if twbase.ok else 'FEHLER')
