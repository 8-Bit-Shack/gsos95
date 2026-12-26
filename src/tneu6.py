#!/usr/bin/env python3
# 2.4.12: Mahjong (Art 90, Bank X13)
from twbase import *
import twbase, t3
cpu = boot(); settle()
X13 = 0x3A0000
def v(n, i=0): return cpu.rd16(X13 + lbl[n] + 2 * i)
def T(): return list(cpu.mem[X13 + lbl['MJT']:X13 + lbl['MJT'] + 84])
def menu(g, n):
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
def free(t, i):
    if not t[i]: return False
    if i < 72:
        r, c = divmod(i, 12)
        if 2 <= r < 4 and 3 <= c < 9 and t[72 + (r - 2) * 6 + c - 3]: return False
        return c == 0 or c == 11 or not t[i - 1] or not t[i + 1]
    c = (i - 72) % 6
    return c == 0 or c == 5 or not t[i - 1] or not t[i + 1]
def pairs(t):
    f = [i for i in range(84) if free(t, i)]
    return [(a, b) for k, a in enumerate(f) for b in f[k + 1:] if t[a] == t[b]]
wr0 = lbl['wrecs']
def pos(i):
    wx = cpu.rd16(ADDR + wr0 + (w('NWIN') - 1) * 298 + 2); wy = cpu.rd16(ADDR + wr0 + (w('NWIN') - 1) * 298 + 4)
    if i < 72: r, c = divmod(i, 12); x, y = 12 + c * 16, 20 + r * 18
    else: r, c = divmod(i - 72, 6); x, y = 12 + (3 + c) * 16 - 3, 20 + (2 + r) * 18 - 3
    return wx + x + 8, wy + y + 9
menu(5, 8); settle()
check(w('WIN') == 90 and v('MJN') == 84, 'Start > Denkspiele > Mahjong')
t = T()
check(sorted(t) == sorted(list(range(1, 22)) * 4), '84 Steine, 21 Sorten zu je vier')
check(t != [i % 21 + 1 for i in range(84)], 'gemischt')
render(cpu, 'tneu6_0.png', 3)
# gesperrter Stein laesst sich nicht waehlen
blocked = [i for i in range(84) if not free(t, i)]
click(*pos(blocked[0])); check(v('MJS') == 0xFFFF, 'gesperrter Stein (%d): nicht waehlbar' % blocked[0])
# H findet ein Paar, wenn es eins gibt
p = pairs(t); print(len(p), 'freie Paare')
key(ord('h'))
if p: check((v('MJH2'), v('MJH')) in p and v('MJS') == 0xFFFF, 'H zeigt ein freies Paar (%d, %d), waehlt aber nichts' % (v('MJH2'), v('MJH')))
else: check(v('MJNM') == 1, 'H: kein Paar frei')
render(cpu, 'tneu6_1.png', 3)
# spielen, bis nichts mehr geht; bei Bedarf mischen
moves = 0; shuf = 0
while v('MJN') and moves < 60 and shuf < 30:
    t = T(); p = pairs(t)
    if not p:
        key(ord('m')); shuf += 1
        check(sorted(x for x in T() if x) == sorted(x for x in t if x) and [bool(x) for x in T()] == [bool(x) for x in t], 'M mischt nur die vorhandenen Steine') if shuf == 1 else None
        continue
    a, b = p[0]
    click(*pos(a))
    if moves == 0:
        check(v('MJS') == a, 'freier Stein gewaehlt')
        wrong = [i for i in range(84) if free(t, i) and t[i] != t[a]]
        if wrong: click(*pos(wrong[0])); check(v('MJS') == wrong[0] and T() == t, 'anderer Stein: Auswahl wechselt, nichts weg'); click(*pos(a))
    click(*pos(b)); moves += 1
    t2 = T()
    if not (t2[a] == 0 and t2[b] == 0 and v('MJN') == 84 - 2 * moves):
        check(False, 'Paar %d/%d nicht entfernt' % (a, b)); break
print('Zuege', moves, 'gemischt', shuf, 'Rest', v('MJN'))
check(v('MJN') == 84 - 2 * moves and moves >= 20, 'Paare verschwinden, Zaehler stimmt')
render(cpu, 'tneu6_2.png', 3)
key(ord('n')); check(v('MJN') == 84 and sorted(T()) == sorted(list(range(1, 22)) * 4), 'N: neu ausgeteilt')
key(0x1B); settle(); check(w('NWIN') == 0, 'Esc schliesst')
print('ALLES OK' if twbase.ok else 'FEHLER')
