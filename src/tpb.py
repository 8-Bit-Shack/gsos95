# 2.1.51: Flipper (Fensterart 35)
from twbase import *
import twbase
X5 = 0x320000
def w6(n, i=0):
    v = cpu.rd16(X5 + lbl[n] + i); return v
def s6(n, v, i=0): cpu.wr16(X5 + lbl[n] + i, v & 0xFFFF)
def sgn(v): return v - 0x10000 if v & 0x8000 else v
def score(): return w6('PBSC') | w6('PBSC', 2) << 16
def chunk(n=400_000): run(cpu, n)
cpu = boot(); settle()
key(9); key(0x15); key(0x0A); key(0x0A); key(0x0A); key(0x15)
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
    if not (1 <= x <= 159 and y <= 172): bad += 1; print('raus', x, y)   # 159: Notbremse greift im selben Bild
fr = (w6('PBFRM') - f0) & 0xFFFF
ipf = (cpu.icount - i0) / max(fr, 1)
print('Punkte', score(), 'verloren', lost, 'Bilder', fr, 'Befehle je Bild %.0f' % ipf)
check(bad == 0, 'Kugel bleibt im Tisch (300 Proben)')
check(score() > 500, 'Punkte gesammelt (%d)' % score())
check(ipf < 13000, 'Bild mit 3 Teilschritten unter 13000 Befehlen (2,8 MHz: ~13000 je 1/60 s; %.0f)' % ipf)
render(cpu, 'tpb_3.png', 3)

# Flipper schlaegt die Kugel hoch: Kugel auf den linken Flipper legen
s6('PBTIN', 0x8000)
chunk(400_000)                     # 2.2.7: Flipper erst zur Ruhe kommen lassen (haengt sonst vom Tempo ab)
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

# 2.1.60: Fallziele links (Kugel von rechts gegen das Ziel werfen)
def throw(x, y, vx, vy, n=0):
    s6('PBX', x * 256); s6('PBY', y * 256); s6('PBVX', vx); s6('PBVY', vy)
    if n:
        for k in range(n): chunk(60_000)
        return
    d0, c0 = w6('PBDT'), w6('PBDTC')
    for k in range(20):
        chunk(20_000)
        if w6('PBDT') != d0 or w6('PBDTC') != c0 or w6('PBPX') > 30: break
    s6('PBX', 75 * 256); s6('PBY', 30 * 256); s6('PBVX', 0); s6('PBVY', 0)   # parken
    chunk(100_000)
s6('PBTIN', 0xC000)
cpu.events.append((3, 300, 20, 0x20, 0)); chunk(1_000_000)
check(w6('PBST') == 1, 'laeuft wieder')
sc0 = score()
throw(20, 46, -500, 0)
print('Ziele', w6('PBDT'), score() - sc0)
check(w6('PBDT') == 1 and score() - sc0 >= 750, 'Ziel 1 faellt, 750 Punkte')
render(cpu, 'tpb_7.png', 3)
throw(20, 46, -500, 0)
print('PBDT nach zweitem Wurf', w6('PBDT'), w6('PBX') // 256, w6('PBY') // 256)
check(w6('PBDT') == 1, 'gefallenes Ziel: Kugel trifft die Wand dahinter')
throw(20, 58, -500, 0); throw(20, 70, -500, 0)
check(w6('PBDT') == 0 and w6('PBDTC') == 1, 'alle drei: Bonus, wieder aufgestellt')
s6('PBBALL', 2); b0 = 2
for y in (46, 58, 70):                  # 2.1.85: bis zu 3 Wuerfe je Ziel (Takt nach dem Aufstellen)
    for k in range(3):
        d0 = w6('PBDT'); throw(20, y, -500, 0)
        if w6('PBDT') != d0 or w6('PBDTC') == 2: break
check(w6('PBDTC') == 2 and w6('PBBALL') == b0 + 1 and w6('PBXB') == 1, 'zweites Mal: Extrakugel (%d -> %d)' % (b0, w6('PBBALL')))
render(cpu, 'tpb_8.png', 3)
# Auslauf links neben der Rueckleitung: Kugel geht verloren
b0 = w6('PBBALL')
throw(5, 112, 0, 150, 40)
check(w6('PBBALL') == b0 - 1, 'Auslauf aussen: Kugel verloren')
# im Spiel: Zeiger und Klick (ohne Test-Eingabe, Maus ueber EventAvail)
s6('PBBALL', 3)
s6('PBX', 75 * 256); s6('PBY', 40 * 256); s6('PBVX', 0); s6('PBVY', 0)
s6('PBTIN', 0)
chunk(300_000)
check(w6('PBST') == 1, 'Spiel laeuft mit Hardware-Eingabe')
cpu.mouse = [10, 190]
chunk(400_000)
mx, my = cpu.rd16(cpu.D + 0xAA), cpu.rd16(cpu.D + 0xAC)
print('Zeiger', mx, my)
check(mx == 10 and my == 190, 'Zeiger folgt der Maus ausserhalb des Fensters')
render(cpu, 'tpb_9.png', 3)
cpu.events += [(1, 282, 5, 0), (2, 282, 5, 0)]
for k in range(10):
    chunk(400_000)
settle()
print('nach Klick', w6('PBST'), w('NWIN'), w('WIN'))
check(w('NWIN') == 0, 'Klick aufs X schliesst den Flipper waehrend des Spiels')
print('ALLES OK' if twbase.ok else 'FEHLER')
