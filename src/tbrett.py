#!/usr/bin/env python3
# 2.4.9/2.4.10: neue Programme im Startmenue (ui12.inc, Fensterarten 72..): Stoppuhr/Wecker, Snake
from twbase import *
import twbase, t3
cpu = boot(); settle()
X12 = 0x390000
def v(n): return cpu.rd16(X12 + lbl[n])
# 2.4.12: Reversi und Vier gewinnt (Fensterart 71)
X12 = 0x390000
def v(n, i=0): return cpu.rd16(X12 + lbl[n] + 2 * i)
def menu(g, n):
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
def board(n): return [v('CBB', i) for i in range(n)]
def wxy(): 
    import twbase as t
    return t.wx() if hasattr(t, 'wx') else None
menu(5, 1); settle()
check(w('WIN') == 71 and v('CBG') == 0, 'Start > Spiele > Reversi')
b = board(64)
check(b[27] == 2 and b[36] == 2 and b[28] == 1 and b[35] == 1 and sum(1 for x in b if x) == 4, 'Anfangsstellung')
render(cpu, 'tbrett_1.png', 3)
def win():
    wr0 = lbl['wrecs'] + (w('NWIN') - 1) * 298
    return cpu.rd16(ADDR + wr0 + 2), cpu.rd16(ADDR + wr0 + 4)
wx, wy = win()
def rcl(cx, cy): click(wx + 32 + cx * 14 + 7, wy + 18 + cy * 14 + 7)
m0 = v('CBGM'); rcl(0, 0)
check(v('CBGM') == m0, 'Klick auf ein Feld ohne Zug: nichts')
rcl(2, 3)       # c4 schlaegt d4
b = board(64)
check(b[26] == 1 and v('CBGM') == 2, 'Zug c4: gesetzt, Computer antwortet (Zuege %d)' % v('CBGM'))
check(sum(1 for x in b if x) == 6 and v('CBGA') + v('CBGB') == 6, 'sechs Steine, gezaehlt %d : %d' % (v('CBGA'), v('CBGB')))
render(cpu, 'tbrett_2.png', 3)
# bis zum Ende spielen: immer den ersten erlaubten Zug
def legal(b, p, pl):
    if b[p]: return 0
    op = 3 - pl; tot = 0
    for dx, dy in ((-1,-1),(0,-1),(1,-1),(-1,0),(1,0),(-1,1),(0,1),(1,1)):
        x, y, n = p % 8 + dx, p // 8 + dy, 0
        while 0 <= x < 8 and 0 <= y < 8 and b[y * 8 + x] == op: x += dx; y += dy; n += 1
        if n and 0 <= x < 8 and 0 <= y < 8 and b[y * 8 + x] == pl: tot += n
    return tot
steps = 0
while v('CBGS') == 0 and steps < 70:
    b = board(64); mv = [p for p in range(64) if legal(b, p, 1)]
    if not mv: print('kein Zug fuer den Menschen bei laufendem Spiel', b); break
    before = sum(1 for x in b if x)
    rcl(mv[0] % 8, mv[0] // 8); steps += 1
    b2 = board(64)
    if sum(1 for x in b2 if x) <= before: print('Zug nicht angenommen', mv[0]); break
check(v('CBGS') in (2, 3, 4), 'Spiel laeuft bis zum Ende (%d Zuege des Menschen, Zustand %d, %d : %d)' % (steps, v('CBGS'), v('CBGA'), v('CBGB')))
b = board(64)
check(not any(legal(b, p, 1) for p in range(64)) and not any(legal(b, p, 2) for p in range(64)), 'am Ende kann keiner mehr ziehen')
check(v('CBGA') == b.count(1) and v('CBGB') == b.count(2), 'Zaehlung stimmt')
check((v('CBGS') == 2) == (b.count(1) > b.count(2)), 'Sieger richtig')
render(cpu, 'tbrett_3.png', 3)
key(ord('n')); settle()
check(v('CBGS') == 0 and sum(1 for x in board(64) if x) == 4, 'N: neues Spiel')
key(0x1B); settle()
# Vier gewinnt
menu(5, 2); settle()
check(w('WIN') == 71 and v('CBG') == 1 and not any(board(42)), 'Start > Spiele > Vier gewinnt')
wx, wy = win()
def ccl(c): click(wx + 32 + c * 16 + 8, wy + 18 + 8 + 40)
ccl(3); b = board(42)
check(b[5 * 7 + 3] == 1 and b.count(2) == 1 and v('CBGM') == 2, 'Stein faellt nach unten, Computer antwortet')
render(cpu, 'tbrett_4.png', 3)
def win4(b, pl):
    for r in range(6):
        for c in range(7):
            for dx, dy in ((1,0),(0,1),(1,1),(-1,1)):
                if all(0 <= c + k * dx < 7 and 0 <= r + k * dy < 6 and b[(r + k * dy) * 7 + c + k * dx] == pl for k in range(4)): return True
    return False
# der Computer sperrt: drei in einer Spalte
key(ord('n')); settle()
for i in range(3):
    ccl(0)
b = board(42)
check(b[2 * 7 + 0] == 2 or win4(b, 2) or b[5*7] != 1, 'drei uebereinander: der Computer setzt darauf (Spalte 0: %s)' % [b[r * 7] for r in range(6)])
# 2.4.12: der Computer denkt zwei Zuege voraus - ein Gegner, der Doppeldrohungen sucht, gewinnt nicht mehr
def drop(b, c, pl):
    for r in range(5, -1, -1):
        if b[r * 7 + c] == 0: b2 = list(b); b2[r * 7 + c] = pl; return b2
    return None
def wins(b, pl): return [c for c in range(7) if drop(b, c, pl) and win4(drop(b, c, pl), pl)]
def human(b, rnd):
    w1 = wins(b, 1)
    if w1: return w1[0]
    w2 = wins(b, 2)
    if w2: return w2[0]
    ok_ = []
    for c in (3, 2, 4, 1, 5, 0, 6):
        b2 = drop(b, c, 1)
        if not b2: continue
        if len(wins(b2, 1)) >= 2: return c            # Doppeldrohung
        if wins(b2, 2): continue                      # schenkt dem Computer den Sieg
        ok_.append(c)
    if not ok_: ok_ = [c for c in range(7) if b[c] == 0]
    return ok_[0] if rnd.random() < 0.6 else rnd.choice(ok_)
import random
res = []
for g in range(6):
    key(ord('n')); settle(); rnd = random.Random(10 + g); n = 0
    while v('CBGS') == 0 and n < 25: ccl(human(board(42), rnd)); n += 1
    res.append(v('CBGS'))
print('Spiele gegen den Doppeldroher (2 = Mensch gewinnt, 3 = Computer, 4 = unentschieden):', res)
check(res.count(2) <= 1 and res.count(3) >= 2, 'der Computer gewinnt mehr, als er verliert (%s)' % res)
# zu Ende spielen
import random; rnd = random.Random(4); n = 0
while v('CBGS') == 0 and n < 30:
    b = board(42); free = [c for c in range(7) if b[c] == 0]
    ccl(rnd.choice(free)); n += 1
b = board(42)
check(v('CBGS') in (2, 3, 4), 'Spiel endet (Zustand %d nach %d weiteren Zuegen)' % (v('CBGS'), n))
check((v('CBGS') == 2) == win4(b, 1) and (v('CBGS') == 3) == win4(b, 2), 'Sieger richtig erkannt')
check(all(not (b[r * 7 + c] and r < 5 and not b[(r + 1) * 7 + c]) for r in range(6) for c in range(7)), 'kein Stein schwebt')
render(cpu, 'tbrett_5.png', 3)
key(0x1B); settle()
check(w('NWIN') == 0, 'Esc schliesst')
print('ALLES OK' if twbase.ok else 'FEHLER')
