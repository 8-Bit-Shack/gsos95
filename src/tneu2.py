#!/usr/bin/env python3
# 2.4.9/2.4.10: neue Programme im Startmenue (ui12.inc, Fensterarten 72..): Stoppuhr/Wecker, Snake
from twbase import *
import twbase, t3
cpu = boot(); settle()
X12 = 0x390000
def v(n): return cpu.rd16(X12 + lbl[n])
# 2.4.12: Sudoku, Breakout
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
def later(t):
    cpu.tickofs = getattr(cpu, 'tickofs', 0) + t; settle(); settle()
menu(5, 5); settle()
check(w('WIN') == 80, 'Start > Denkspiele > Sudoku (WIN %d)' % w('WIN'))
def grids(): return [v('YSV', i) for i in range(81)], [v('YSS', i) for i in range(81)], [v('YSG', i) for i in range(81)]
def valid(s):
    R = set(range(1, 10))
    return all(set(s[r * 9:r * 9 + 9]) == R for r in range(9)) and all(set(s[c::9]) == R for c in range(9)) and all(set(s[(br * 3 + a) * 9 + bc * 3 + b] for a in range(3) for b in range(3)) == R for br in range(3) for bc in range(3))
seen = set(); ok_all = True
for k in range(8):
    p, s, g = grids()
    if not valid(s) or any(p[i] and p[i] != s[i] for i in range(81)) or any((p[i] != 0) != (g[i] == 1) for i in range(81)) or not 26 <= sum(1 for x in p if x) <= 38: ok_all = False; print('schlecht', p, s)
    seen.add(tuple(p)); key(ord('n')); settle()
check(ok_all, 'acht Raetsel: Loesung gueltig, Vorgaben passen dazu (26-38 Vorgaben)')
check(len(seen) >= 7, 'jedes Mal anders verwuerfelt (%d verschiedene)' % len(seen))
import subprocess, json
p, s, g = grids()
sys.path.insert(0, '/tmp'); 
try:
    import sud; n, sol = sud.solve(p); check(n == 1 and sol == s, 'das verwuerfelte Raetsel ist eindeutig und hat diese Loesung')
except Exception as e: print('(Loeser nicht da: %s)' % e)
wx, wy = win()
fr = next(i for i in range(81) if not g[i]); gv = next(i for i in range(81) if g[i])
def scl(i): click(wx + 8 + 1 + (i % 9) * 13 + (i % 9) // 3 + 6, wy + 17 + 1 + (i // 9) * 13 + (i // 9) // 3 + 6)
scl(gv); check(v('YSUSEL') == gv, 'Klick waehlt das Feld')
key(ord('5')); check(v('YSV', gv) == p[gv], 'Vorgabe laesst sich nicht aendern')
scl(fr); wrong = s[fr] % 9 + 1; key(ord('0') + wrong)
check(v('YSV', fr) == wrong and v('YSUD') == 0, 'falsche Ziffer gesetzt (wird rot)'); render(cpu, 'tneu2_1.png', 3)
key(ord('0')); check(v('YSV', fr) == 0, '0 loescht')
for i in range(81):
    if not g[i]: wv('YSUSEL', i); key(ord('0') + s[i])
check(v('YSUD') == 2, 'alles richtig: geloest'); render(cpu, 'tneu2_2.png', 3)
key(0x1B); settle()
# ---- Breakout
menu(3, 10); settle()
check(w('WIN') == 81 and v('BON') == 50 and v('BOL') == 3, 'Start > Spiele > Breakout')
# 2.4.12: vier Muster im Wechsel (bo_wall direkt aufrufen)
def wall(lv):
    wv('BOLV', lv)
    PBR, PC, DBR, S, P0 = cpu.PBR, cpu.PC, cpu.DBR, cpu.S, cpu.getP()
    ret = X12 + lbl['xf_x12_ping']; cpu.push16((ret - 1) & 0xFFFF)
    a = X12 + lbl['bo_wall']; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.setP(P0 & ~0x30)
    run(cpu, 200000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0)
    return [v('BOB', i) for i in range(50)], v('BON')
PT = [[0x3FF] * 5, [0x155, 0x2AA, 0x155, 0x2AA, 0x155], [0x030, 0x078, 0x0FC, 0x1FE, 0x3FF], [0x333] * 5]
okp = True
for lv in (1, 2, 3, 4, 0):
    bb, n = wall(lv); want = [(PT[lv & 3][i // 10] >> (i % 10)) & 1 for i in range(50)]
    if bb != want or n != sum(want): okp = False; print('Muster', lv, bb, n)
check(okp, 'vier Mauer-Muster, Steinzahl passt jeweils')
key(0x20); check(v('BOST') == 1, 'Leertaste: los')
sc = 0; lost = 0; steps = 0; mx = 0
while v('BOST') in (0, 1) and steps < 900:
    if v('BOST') == 0: key(0x20)
    wv('BOP', max(0, min(132, v('BOX') - 12)))        # Schlaeger unter die Kugel
    later(4); steps += 1
    x, y = v('BOX'), v('BOY')
    if not (0 <= x <= 156 and (y < 130)): print('Kugel aus dem Feld', x, y); break
    mx = max(mx, v('BOSC'))
check(v('BOSC') >= 100 and v('BOL') == 3, 'Kugel prallt ab, Steine fallen (%d Punkte in %d Schritten, Steine %d)' % (v('BOSC'), steps, v('BON')))
check(sum(v('BOB', i) for i in range(50)) == v('BON'), 'Steinzahl stimmt')
render(cpu, 'tneu2_3.png', 3)
wv('BOP', 0 if v('BOX') > 80 else 130)
for i in range(200):
    if v('BOL') < 3: break
    wv('BOP', 0 if v('BOX') > 80 else 130); later(4)
check(v('BOL') == 2 and v('BOST') == 0, 'Kugel verfehlt: eine weniger, wartet auf die Leertaste')
wv('BOL', 1); key(0x20)
for i in range(300):
    if v('BOST') == 3: break
    wv('BOP', 0 if v('BOX') > 80 else 130); later(4)
check(v('BOST') == 3, 'letzte Kugel: aus')
later(30); check(v('HSB', 5) == v('BOSC'), 'Bestwert Breakout (%d)' % v('HSB', 5))
key(0x1B); settle()
print('ALLES OK' if twbase.ok else 'FEHLER')
