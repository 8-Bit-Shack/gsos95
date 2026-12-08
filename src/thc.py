# 2.1.49: Hearts (Fensterart 34)
from twbase import *
import twbase
X5 = 0x360000                                   # 2.1.85: Spiele liegen in Bank X9
def w6(n, i=0): return cpu.rd16(X5 + lbl[n] + i)
def b6(n, i=0): return cpu.mem[X5 + lbl[n] + i]
def hand(p): return [b6('ZHH', p * 13 + i) for i in range(w6('ZHCN', p * 2))]
cpu = boot(); settle()
key(9); key(0x15); key(0x0A); key(0x0A); key(0x0A); key(0x15); key(0x0A); key(0x0A); key(0x0A); key(0x0D)   # Spiele > Hearts
check(w('WIN') == 34, 'Start > Programme > Spiele > Hearts (WIN %d)' % w('WIN'))
check(w6('ZHST') == 0 and w6('ZHPASS') == 0, 'erste Runde: nach links weitergeben')
hs = [hand(p) for p in range(4)]
check(all(len(h) == 13 for h in hs), 'je 13 Karten')
check(sorted(sum(hs, [])) == list(range(52)), 'alle 52 Karten genau einmal')
def key_(c): return ((c & 3) * 16 + ((c >> 2) or 13))
check(all([key_(c) for c in h] == sorted(key_(c) for c in h) for h in hs), 'Haende sortiert')
render(cpu, 'thc_1.png', 3)

def cardxy(i):
    n = w6('ZHCN', 0)
    x0 = 160 - ((n - 1) * 18 + 34) // 2
    return (x0 + i * 18 + 6, 124 + 30)
for i in (0, 1, 2): click(*cardxy(i))
check(w6('ZHSEL') == 7, 'drei Karten gewaehlt (SEL %x)' % w6('ZHSEL'))
click(*cardxy(3)); check(w6('ZHSEL') == 7, 'eine vierte geht nicht')
render(cpu, 'thc_2.png', 3)
mine = hs[0][:3]; east = None
click(232 + 30, 100 + 7)
check(w6('ZHST') == 1, 'nach dem Weitergeben wird gespielt (ST %d)' % w6('ZHST'))
check(all(c in hand(1) or c in [w6('ZHT', p * 2) for p in range(4)] for c in mine), 'meine drei Karten sind bei Westen')

def legal(h, c):
    cnt = w6('ZHCNT'); first = w6('ZHFIRST'); brk = w6('ZHBRK')
    pts = lambda k: 13 if k == 47 else (1 if k & 3 == 2 else 0)
    if cnt == 0:
        if first: return c == 4
        if c & 3 != 2 or brk: return True
        return all(k & 3 == 2 for k in h)
    ls = w6('ZHT', w6('ZHLEAD') * 2) & 3
    if c & 3 == ls: return True
    if any(k & 3 == ls for k in h): return False
    if first and pts(c): return all(pts(k) for k in h)
    return True

tricks = 0; bad = False
while w6('ZHST') == 1 and tricks < 20:
    check(w6('ZHTURN') == 0, 'du bist dran') if tricks == 0 else None
    h = hand(0); n = len(h)
    ill = [i for i, c in enumerate(h) if not legal(h, c)]
    if ill and not bad:
        click(*cardxy(ill[0])); bad = True
        check(len(hand(0)) == n, 'unerlaubte Karte wird abgelehnt')
        if tricks == 0: render(cpu, 'thc_3.png', 3)
    i = [i for i, c in enumerate(h) if legal(h, c)][0]
    click(*cardxy(i))
    check(len(hand(0)) == n - 1, 'Stich %d: Karte gespielt' % (tricks + 1))
    tricks += 1
check(tricks == 13, '13 Stiche gespielt')
check(w6('ZHST') == 2, 'Runde vorbei')
sc = [w6('ZHSC', p * 2) for p in range(4)]
check(sum(sc) in (26, 78), 'Punkte verteilt: %r' % sc)
render(cpu, 'thc_4.png', 3)
key(ord(' '))
check(w6('ZHST') == 0 and w6('ZHPASS') == 1, 'zweite Runde: nach rechts')
check(all(len(hand(p)) == 13 for p in range(4)), 'neu gegeben')
key(ord('x'))
check(w6('ZHST') == 0, 'Taste waehrend Weitergeben aendert nichts')
key(ord('n'))
check(w6('ZHST') == 0 and w6('ZHSC') == 0 and w6('ZHPASS') == 0, 'N: neues Spiel')
key(0x1B)
check(w('NWIN') == 0, 'Esc schliesst')
print('ALLES OK' if twbase.ok else 'FEHLER')
