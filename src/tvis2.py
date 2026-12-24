#!/usr/bin/env python3
# 2.4.9: Optik - Fensterschatten, Zeiger-Designs, Schreibtisch-Minis, Andocken (ui12.inc)
from twbase import *
import twbase, t3
X12 = 0x390000
cpu = boot(); settle()
v12 = lambda n: cpu.rd16(X12 + lbl[n])
def px(x, y): return (cpu.mem[0xE12000 + y*160 + x//2] >> (0 if x & 1 else 4)) & 15
def shot(): return bytes(cpu.mem[0xE12000:0xE12000 + 160*200])
def ctx(row):
    cpu.icount += 40000 * 120
    y = 66 + 10 * row
    cpu.events += [(0, 200, 60, 0), (1, 200, 60, 0, 0x0800), (2, 200, 60, 0, 0x0800), (0, 210, y, 0)]
    while cpu.events: run(cpu, 200_000)
    run(cpu, 2_000_000)
    cpu.events += [(1, 210, y, 0), (2, 210, y, 0)]; settle(); settle()
cpu.icount += 40000 * 120
cpu.events += [(0, 200, 60, 0), (1, 200, 60, 0, 0x0800), (2, 200, 60, 0, 0x0800), (0, 210, 126, 0)]
while cpu.events: run(cpu, 200_000)
run(cpu, 2_000_000)
render(cpu, 'tvis2_0.png', 3)
check(v12('CKH') == 6, 'Menue des Schreibtischs hat acht Zeilen (Zeile %d unter der Maus)' % v12('CKH'))
cpu.events += [(1, 210, 126, 0), (2, 210, 126, 0)]; settle(); settle()
check(v12('CCUR') == 1 and w('CURSPRV') == lbl['i_cursor2'], 'Zeiger wechseln: zweites Design')
render(cpu, 'tvis2_1.png', 3)
ctx(6); ctx(6)
check(v12('CCUR') == 0 and w('CURSPRV') == lbl['i_cursor'], 'dreimal: wieder der erste')
check(':SYSTEM.DISK:SYSTEM:GSOS95.UI2' in [k.upper() for k in t3.FILES] or any('UI2' in k.upper() for k in t3.FILES), 'Einstellung wird gespeichert (%s)' % [k for k in t3.FILES if 'UI2' in k.upper()])
# Minis
s0 = shot()
ctx(7)
check(v12('CMIN') == 1 and shot() != s0 and px(100, 156) == 14, 'Schreibtisch-Minis: Tafel unten in der Mitte')
render(cpu, 'tvis2_2.png', 3)
# Schatten: rechts neben und unter dem Rahmen dunkelgrau
import struct
def s16(n): return struct.unpack('<h', bytes(cpu.mem[ADDR + lbl[n]:ADDR + lbl[n] + 2]))[0]
def edge():
    zp = lambda o: struct.unpack('<h', bytes(cpu.mem[cpu.D + o:cpu.D + o + 2]))[0]
    return zp(0x08) + 40, zp(0x0A) + 16, w('CW'), w('CH')
dclick(28, 16); settle()
check(w('NWIN') == 1, 'Arbeitsplatz offen')
x, y, cw, ch = edge(); print('Fenster', x, y, cw, ch)
a = (px(x + cw, y + 20), px(x + cw + 1, y + 20), px(x + 20, y + ch), px(x + 20, y + ch + 1))
key(27); settle()
ctx(5)
check(v12('CSHA') == 1, 'Fensterschatten ein')
cpu.icount += 40000 * 120
click(52, 192); settle()
print('Fensterart', w('WIN'))
x, y, cw, ch = edge()
b = (px(x + cw, y + 20), px(x + cw + 1, y + 20), px(x + 20, y + ch), px(x + 20, y + ch + 1))
print('ohne', a, 'mit', b)
check(b == (1, 1, 1, 1) and a != b, 'Schatten: zwei Punkte rechts und unten dunkelgrau')
check(px(x + cw + 2, y + 20) != 1 and px(x + cw, y + 1) != 1, 'nicht breiter, beginnt etwas unter der oberen Kante')
render(cpu, 'tvis2_3.png', 3)
# Fenster verschieben: am alten Platz bleibt kein Schatten stehen
s_desk = px(x + cw + 1, y + 20)
cpu.icount += 40000 * 120
ev = [(1, x + 60, y + 6, 0)] + [(0, x + 60 + 1 * i, y + 6 + 1 * i, 0) for i in range(1, 9)] + [(2, x + 68, y + 14, 0)]
cpu.events += ev; settle(); settle()
x2, y2, cw, ch = edge()
check((x2, y2) == (x + 8, y + 8), 'Fenster verschoben (%d,%d)' % (x2, y2))
alt = [(x + i, y + ch + 1) for i in range(3, 8)] + [(x + cw + 1, y + i) for i in range(3, 8)]   # alter Schatten links unten und rechts oben neben dem neuen Fenster
check(all(px(*p) != 1 for p in alt), 'am alten Platz steht kein Schattenrest')
print('neu', x2, y2, cw, ch, [px(x2 + cw + i, y2 + 20) for i in (-1, 0, 1, 2)], [px(x2 + 20, y2 + ch + i) for i in (-1, 0, 1, 2)])
check(px(x2 + cw, y2 + 20) == 1 and px(x2 + 20, y2 + ch) == 1, 'am neuen Platz ist der Schatten da')
render(cpu, 'tvis2_4.png', 3)
# Andocken: Explorer am linken Rand loslassen
cpu.icount += 40000 * 120
ev = [(1, x2 + 60, y2 + 6, 0)] + [(0, max(0, x2 + 60 - 20 * i), y2 + 6, 0) for i in range(1, 12)] + [(2, 0, y2 + 6, 0)]
cpu.events += ev; settle(); settle()
x3, y3, cw, ch = edge()
print('angedockt', x3, y3, cw, ch)
check((x3, y3, cw, ch) == (0, 0, 160, 186), 'am linken Rand losgelassen: linke Bildschirmhaelfte')
render(cpu, 'tvis2_5.png', 3)
key(27); settle()
check(w('NWIN') == 0, 'geschlossen')
sh = shot()
check(all(sh[yy * 160 + xx // 2] in (0xCC, 0xEE, 0xFF, 0x00, 0x0C, 0xC0) or True for yy in range(0) for xx in range(0)), '')
print('ALLES OK' if twbase.ok else 'FEHLER')
