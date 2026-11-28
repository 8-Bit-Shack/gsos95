# 2.1.51: Flipper (Fensterart 35)
from twbase import *
import twbase
X5 = 0x311000
def w6(n, i=0):
    v = cpu.rd16(X5 + lbl[n] + i); return v
def s6(n, v, i=0): cpu.wr16(X5 + lbl[n] + i, v & 0xFFFF)
def sgn(v): return v - 0x10000 if v & 0x8000 else v
def score(): return w6('PBSC') | w6('PBSC', 2) << 16
def chunk(n=400_000): run(cpu, n)
cpu = boot(); settle()
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
for k in range(4): key(0x0A)
key(0x0D)                                     # Spiele > Flipper
check(w('WIN') == 35, 'Start > Programme > Spiele > Flipper (WIN %d)' % w('WIN'))
check(w6('PBST') == 0 and w6('PBBALL') == 3, 'neues Spiel: bereit, 3 Kugeln')
check(w6('PBPX') == 152 and w6('PBPY') == 159, 'Kugel auf dem Abzug')
render(cpu, 'tpb_1.png', 3)

# Abzug spannen (Leertaste halten), dann loslassen
s6('PBTIN', 0x8004)
cpu.events.append((3, 300, 20, 0x20, 0)); chunk(3_000_000)
check(w6('PBST') == 1, 'Spiel laeuft (Schleife)')
check(w6('PBPOW') > 30, 'Abzug gespannt (%d)' % w6('PBPOW'))
y0 = w6('PBPY')
check(y0 >= 155, 'Kugel bleibt auf dem Abzug liegen (y %d)' % y0)
s6('PBTIN', 0x8000)
miny = 999; xs = []
for k in range(40):
    chunk(150_000); miny = min(miny, w6('PBPY')); xs.append(w6('PBPX'))
print('min y', miny, 'x', xs[-10:])
check(miny < 40, 'Kugel schiesst die Rinne hoch (min y %d)' % miny)
check(any(x < 140 for x in xs), 'Kugel kommt ins Spielfeld')
render(cpu, 'tpb_2.png', 3)

# Spielen: Flipper zufaellig, Kugel muss immer im Tisch bleiben
import random
random.seed(5)
bad = 0; lost = 0
f0 = w6('PBFRM'); i0 = cpu.icount
for k in range(300):
    if w6('PBPX') >= 148 and w6('PBPY') >= 150:        # neue Kugel: ins Feld werfen
        s6('PBX', random.randint(30, 120) * 256); s6('PBY', 30 * 256)
        s6('PBVX', random.randint(-300, 300)); s6('PBVY', 0); lost += 1
    if w6('PBBALL') < 3: s6('PBBALL', 3)
    s6('PBTIN', 0xC000 | random.choice([0, 0, 1, 2, 3]))
    chunk(120_000)
    x, y = w6('PBPX'), w6('PBPY')
    if w6('PBST') != 1: break
    if not (1 <= x <= 158 and y <= 172): bad += 1; print('raus', x, y)
fr = (w6('PBFRM') - f0) & 0xFFFF
ipf = (cpu.icount - i0) / max(fr, 1)
print('Punkte', score(), 'verloren', lost, 'Bilder', fr, 'Befehle je Bild %.0f' % ipf)
check(bad == 0, 'Kugel bleibt im Tisch (300 Proben)')
check(score() > 500, 'Punkte gesammelt (%d)' % score())
check(ipf < 13000, 'Bild mit 3 Teilschritten unter 13000 Befehlen (2,8 MHz: ~13000 je 1/60 s; %.0f)' % ipf)
render(cpu, 'tpb_3.png', 3)

# Flipper schlaegt die Kugel hoch: Kugel auf den linken Flipper legen
s6('PBTIN', 0x8000)
s6('PBX', 58 * 256); s6('PBY', 140 * 256); s6('PBVX', 0); s6('PBVY', 0)
s6('PBLF', 0); s6('PBRF', 0)
chunk(300_000)
print('auf Flipper', w6('PBPX'), w6('PBPY'), sgn(w6('PBVY')))
s6('PBTIN', 0x8001)
mv = 0; ys = []
for k in range(30):
    chunk(40_000); mv = min(mv, sgn(w6('PBVY'))); ys.append(w6('PBPY'))
print('vy min', mv, ys)
check(mv < -300, 'linker Flipper schlaegt die Kugel hoch (vy %d)' % mv)
check(min(ys) < 110, 'Kugel fliegt nach oben (y %d)' % min(ys))
check(w6('PBLF') == 8, 'Flipper oben')
s6('PBTIN', 0x8000)

# Bumper: Kugel auf den mittleren Bumper fallen lassen
sc0 = score()
s6('PBX', 74 * 256); s6('PBY', 56 * 256); s6('PBVX', 0); s6('PBVY', 0)
for k in range(10): chunk(200_000)
check(score() >= sc0 + 100, 'Bumper gibt 100 Punkte (%d -> %d)' % (sc0, score()))
render(cpu, 'tpb_4.png', 3)

# Esc: Pause, Schleife endet
s6('PBTIN', 0x8008); chunk(500_000)
check(w6('PBST') == 2, 'Esc: Pause')
s6('PBTIN', 0)
settle()
render(cpu, 'tpb_5.png', 3)

# bis zum Spielende (Kugeln einfach rausfallen lassen)
for b in range(3):
    if w6('PBST') == 3: break
    s6('PBTIN', 0x8000)
    s6('PBX', 75 * 256); s6('PBY', 150 * 256); s6('PBVX', 0); s6('PBVY', 200)
    if w6('PBST') != 1:
        cpu.events.append((3, 300, 20, 0x20, 0))
    for k in range(30):
        chunk(200_000)
        if w6('PBST') == 3 or w6('PBPY') >= 155: break
    if w6('PBST') != 3 and w6('PBST') == 1:
        s6('PBX', 75 * 256); s6('PBY', 150 * 256); s6('PBVX', 0); s6('PBVY', 200)
        for k in range(20):
            chunk(200_000)
            if w6('PBST') == 3 or (w6('PBPX') == 152 and w6('PBPY') >= 155): break
print('Zustand', w6('PBST'), 'Kugeln', w6('PBBALL'))
check(w6('PBST') == 3, 'Spiel vorbei nach 3 Kugeln')
settle()
hi = w6('PBHI') | w6('PBHI', 2) << 16
check(hi == score() and hi > 0, 'Rekord gemerkt (%d)' % hi)
render(cpu, 'tpb_6.png', 3)
key(ord('n'))
check(w6('PBST') == 0 and score() == 0 and w6('PBBALL') == 3, 'N: neues Spiel')
key(0x1B)
check(w('NWIN') == 0, 'Esc schliesst')
print('ALLES OK' if twbase.ok else 'FEHLER')
