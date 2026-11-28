#!/usr/bin/env python3
# GS/OS95: Geometrie des Flippertischs -> pbgeom.inc
# Koordinaten in Tischpunkten (0..159 x 0..166), Vektoren 8.8 Festkomma.
import math

# Arten: 0 Wand, 1 Schleuder (Kick, 10 Punkte), 2 Bumper (Kick, 100 Punkte, nicht als Linie gezeichnet)
WALL, SLING, BUMP = 0, 1, 2
C_WALL, C_SLING, C_POST = 11, 9, 14
segs = []
def seg(x0, y0, x1, y1, kind=WALL, col=C_WALL, bump=0):
    segs.append((x0, y0, x1, y1, kind, col, bump))

# Aussenwand mit abgerundeter Kuppel
seg(2, 124, 2, 32)
seg(2, 32, 12, 14)
seg(12, 14, 32, 4)
seg(32, 4, 124, 4)
seg(124, 4, 146, 12)
seg(146, 12, 157, 26)
seg(157, 26, 157, 166)          # Abschussrinne aussen
seg(147, 46, 147, 166)          # Abschussrinne innen / rechte Wand
seg(148, 164, 156, 164, col=C_POST)   # Abzug (Kugel liegt darauf)
# Rueckleitungen zu den Flippern
seg(2, 124, 40, 146)
seg(147, 124, 109, 146)
# Schleudern ueber den Flippern
seg(14, 98, 14, 116, col=C_POST)
seg(14, 116, 32, 128, col=C_POST)
seg(32, 128, 14, 98, SLING, C_SLING)
seg(135, 98, 135, 116, col=C_POST)
seg(135, 116, 117, 128, col=C_POST)
seg(117, 128, 135, 98, SLING, C_SLING)
# Pfosten der drei Rollbahnen oben
for x in (51, 67, 83, 99):
    seg(x, 9, x, 19, col=C_POST)
# Bumper als Achtecke (Radius 9)
BUMPERS = [(52, 50), (96, 50), (74, 76)]
for bi, (cx, cy) in enumerate(BUMPERS):
    pts = [(cx + 9.5 * math.cos(math.pi / 8 + k * math.pi / 4), cy + 9.5 * math.sin(math.pi / 8 + k * math.pi / 4)) for k in range(8)]
    for k in range(8):
        (x0, y0), (x1, y1) = pts[k], pts[(k + 1) % 8]
        seg(x0, y0, x1, y1, BUMP, 0, bi)

def fx(v): return int(round(v * 256)) & 0xFFFF
out = ['; erzeugt von mkpb.py - nicht von Hand aendern', 'PB_NSEG = %d' % len(segs), 'PB_SEGSZ = 32', 'pb_segs:']
for (x0, y0, x1, y1, kind, col, bump) in segs:
    dx, dy = x1 - x0, y1 - y0
    L = math.hypot(dx, dy)
    ux, uy = dx / L, dy / L
    nx, ny = -uy, ux
    bx0, bx1 = max(0, int(min(x0, x1)) - 4), int(max(x0, x1)) + 5
    by0, by1 = max(0, int(min(y0, y1)) - 4), int(max(y0, y1)) + 5
    w = [bx0, by0, bx1, by1, fx(x0), fx(y0), fx(ux), fx(uy), fx(nx), fx(ny), fx(L), kind,
         int(round(x0)), int(round(y0)), int(round(x1)), int(round(y1)) | (col << 8) | (bump << 12)]
    out.append('        .word ' + ', '.join('$%04X' % (v & 0xFFFF) for v in w))
# Flipper: Drehpunkt, Laenge 24, Winkel +28 (unten) .. -28 Grad (oben) in 9 Stellungen
FL = 24
out.append('PB_FLEN = %d' % (FL * 256))
NST = 9
out.append('PB_FST = %d' % (NST - 1))
for name, (px, py), sgn in (('pb_fl', (42, 147), 1), ('pb_fr', (107, 147), -1)):
    out.append('%s:   ; je Stellung: Spitze x, y, ux, uy, nx, ny (nach oben), bbox x0, y0, x1, y1' % name)
    bb = [999, 999, -999, -999]
    for k in range(NST):
        a = math.radians(28 - 56.0 * k / (NST - 1))
        ux, uy = sgn * math.cos(a), math.sin(a)
        tx, ty = px + FL * ux, py + FL * uy
        nx, ny = -uy, ux
        if ny > 0: nx, ny = -nx, -ny
        w = [int(round(tx)), int(round(ty)), fx(ux), fx(uy), fx(nx), fx(ny),
             int(min(px, tx)) - 5, int(min(py, ty)) - 5, int(max(px, tx)) + 6, int(max(py, ty)) + 6]
        bb = [min(bb[0], w[6]), min(bb[1], w[7]), max(bb[2], w[8]), max(bb[3], w[9])]
        out.append('        .word ' + ', '.join('$%04X' % (v & 0xFFFF) for v in w))
    out.append('%s_px = %d' % (name, px))
    out.append('%s_py = %d' % (name, py))
    out.append('%s_box: .word %s' % (name, ', '.join(map(str, bb))))
out.append('pb_bmp:  .word ' + ', '.join('%d, %d' % b for b in BUMPERS))
# Halbbreiten fuer Kreise (Radius 9 und 7)
for r in (9, 7):
    out.append('pb_hw%d:  .byte ' % r + ', '.join(str(int(math.sqrt(max(0, (r + .5) ** 2 - dy * dy)))) for dy in range(-r, r + 1)))
open('pbgeom.inc', 'w').write('\n'.join(out) + '\n')
print(len(segs), 'Segmente')
