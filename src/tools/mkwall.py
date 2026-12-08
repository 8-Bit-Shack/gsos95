# Hintergrundbilder als IIgs-Bilder ($C1, 32 KB) fuer Designs: Wolken, Kacheln
# python3 mkwall.py ZIELORDNER
import sys, os, math, random, struct
def shr(pix, pal):              # pix[y][x] 0..15, pal: 16 x (r, g, b) 0..15
    d = bytearray(32768)
    for y in range(200):
        for x in range(160): d[y * 160 + x] = pix[y][2 * x] << 4 | pix[y][2 * x + 1]
    for i, (r, g, b) in enumerate(pal): d[0x7E00 + 2 * i:0x7E02 + 2 * i] = struct.pack('<H', r << 8 | g << 4 | b)
    return bytes(d)
out = sys.argv[1]; os.makedirs(out, exist_ok=True)
random.seed(95)
# Wolken: Himmel blau nach hell, Wolken weiss (Rauschen ueber mehrere Oktaven)
pal = [(1, 3, 10), (2, 5, 11), (3, 6, 12), (4, 7, 13), (5, 8, 13), (6, 9, 14), (8, 10, 14), (9, 11, 15),
       (10, 12, 15), (11, 13, 15), (12, 13, 15), (13, 14, 15), (14, 14, 15), (15, 15, 15), (15, 15, 15), (15, 15, 15)]
G = [[random.random() for _ in range(41)] for _ in range(26)]
def noise(x, y, s):
    gx, gy = x / s, y / s; ix, iy = int(gx), int(gy); fx, fy = gx - ix, gy - iy
    ix %= 40; iy %= 25
    a = G[iy][ix] * (1 - fx) + G[iy][ix + 1] * fx; b = G[iy + 1][ix] * (1 - fx) + G[iy + 1][ix + 1] * fx
    return a * (1 - fy) + b * fy
pix = []
for y in range(200):
    row = []
    for x in range(320):
        n = noise(x, y, 40) * 0.55 + noise(x * 2, y * 2, 40) * 0.3 + noise(x * 4, y * 4, 40) * 0.15
        sky = y / 200 * 5
        c = sky + max(0, n - 0.45) * 30
        row.append(max(0, min(15, int(c))))
    pix.append(row)
open(os.path.join(out, 'WOLKEN'), 'wb').write(shr(pix, pal))
# Kacheln: Fliesenmuster in Tuerkis und Grau
pal2 = [(0, 6, 6), (0, 8, 8), (2, 10, 10), (12, 12, 12), (8, 8, 8)] + [(0, 0, 0)] * 11
pix = [[(0 if ((x // 20) + (y // 20)) % 2 else 1) if (x % 20 and y % 20) else 3 for x in range(320)] for y in range(200)]
for y in range(200):
    for x in range(320):
        if x % 20 in (1, 2) or y % 20 in (1, 2): pix[y][x] = 2 if pix[y][x] != 3 else 3
open(os.path.join(out, 'KACHELN'), 'wb').write(shr(pix, pal2))
print('ok')

# ---------- 2.1.92: weitere Hintergruende ----------
def grad(c0, c1, n):            # Farbverlauf c0 -> c1 in n Stufen (r, g, b 0..15)
    return [tuple(round(c0[k] + (c1[k] - c0[k]) * i / (n - 1)) for k in range(3)) for i in range(n)]
def save(name, pix, pal):
    pal = (pal + [(0, 0, 0)] * 16)[:16]
    open(os.path.join(out, name), 'wb').write(shr(pix, pal))
def dith(v, x, y):              # 0..1 -> Stufe mit 2x2-Raster (Index 0..15)
    return v + ((0, 2, 3, 1)[(x & 1) + 2 * (y & 1)] - 1.5) / 4 / 15

# Sternenhimmel: Verlauf nachtblau, Sterne in drei Helligkeiten, Mondsichel
pal = grad((0, 0, 1), (2, 3, 7), 10) + [(8, 8, 10), (12, 12, 13), (15, 15, 15), (15, 14, 10)]
pix = [[min(9, max(0, int(dith(y / 200, x, y) * 10))) for x in range(320)] for y in range(200)]
random.seed(7)
for _ in range(420):
    x, y = random.randrange(320), random.randrange(200)
    pix[y][x] = random.choice((10, 10, 10, 11, 11, 12))
for y in range(200):
    for x in range(320):
        d1 = (x - 250) ** 2 + ((y - 45) * 1.0) ** 2; d2 = (x - 262) ** 2 + (y - 38) ** 2
        if d1 < 22 ** 2 and d2 > 20 ** 2: pix[y][x] = 13
save('STERNE', pix, pal)

# Abendrot: Himmel orange -> violett, Sonne, Meer mit Spiegelung
sky = grad((15, 12, 4), (6, 2, 7), 8); sea = grad((5, 2, 6), (1, 1, 4), 6)
pal = sky + sea + [(15, 15, 10), (15, 13, 6)]
pix = []
for y in range(200):
    row = []
    for x in range(320):
        if y < 130:
            c = min(7, max(0, int(dith((130 - y) / 130, x, y) * 8)))
            c = 7 - c
            if (x - 160) ** 2 + (y - 118) ** 2 < 34 ** 2: c = 14
        else:
            c = 8 + min(5, int(dith((y - 130) / 70, x, y) * 6))
            if abs(x - 160) < 40 - (y - 130) * 0.3 and (y // 3) % 2 == 0 and (x + y * 7) % 11 < 7: c = 15
        row.append(c)
    pix.append(row)
save('ABENDROT', pix, pal)

# Berge: drei Bergketten hintereinander, Himmel hell
random.seed(3)
pal = grad((12, 14, 15), (8, 11, 15), 4) + [(10, 10, 12), (7, 7, 10), (4, 5, 7), (2, 3, 4), (15, 15, 15)]
def ridge(base, amp, seed):
    random.seed(seed); h = [0.0] * 321; ph = [random.random() * 6.3 for _ in range(4)]
    for x in range(321):
        h[x] = base - amp * (0.5 * math.sin(x / 47 + ph[0]) + 0.3 * math.sin(x / 19 + ph[1]) + 0.2 * math.sin(x / 7 + ph[2]))
    return h
rs = [ridge(95, 40, 1), ridge(130, 35, 2), ridge(165, 25, 3)]
pix = []
for y in range(200):
    row = []
    for x in range(320):
        c = min(3, int(dith(y / 120, x, y) * 4))
        for i, r in enumerate(rs):
            if y >= r[x]: c = 4 + i
        if y >= rs[0][x] and y < rs[0][x] + 6 and y < rs[1][x]: c = 8   # Schnee
        if y > 188: c = 7
        row.append(c)
    pix.append(row)
save('BERGE', pix, pal)

# Wellen: Streifen aus Sinuswellen in Blau-Tuerkis
pal = grad((0, 3, 8), (3, 12, 14), 8) + grad((4, 13, 15), (14, 15, 15), 4)
pix = [[min(11, max(0, int((y + 14 * math.sin(x / 23 + y / 40) + 6 * math.sin(x / 9)) / 200 * 11.9))) for x in range(320)] for y in range(200)]
save('WELLEN', pix, pal)

# Karo: Schottenmuster rot/gruen/gelb
pal = [(10, 1, 1), (6, 0, 0), (1, 5, 2), (0, 3, 1), (13, 12, 3), (3, 2, 2), (13, 4, 3), (2, 6, 3)]
def band(v):
    v %= 48
    return 0 if v < 20 else (2 if v < 36 else (4 if v < 38 else 5))
pix = []
for y in range(200):
    row = []
    for x in range(320):
        a, b = band(x), band(y)
        row.append(a if (x + y) & 1 else b)
    pix.append(row)
save('KARO', pix, pal)

# Marmor: weiss-grau mit Adern
random.seed(11)
pal = grad((15, 15, 15), (9, 9, 10), 8) + [(6, 6, 8), (4, 4, 6)]
pix = []
for y in range(200):
    row = []
    for x in range(320):
        n = noise(x, y, 40) * 0.6 + noise(x * 2, y * 2, 40) * 0.4
        v = abs(math.sin((x + y * 0.6) / 18 + n * 9))
        c = int((1 - v) ** 3 * 9.9)
        row.append(min(9, max(0, c)))
    pix.append(row)
save('MARMOR', pix, pal)

# Holz: Maserung in Brauntoenen, Bretter
pal = grad((12, 8, 4), (6, 3, 1), 8) + [(3, 2, 1)]
pix = []
for y in range(200):
    row = []
    for x in range(320):
        plank = y // 40
        n = noise(x + plank * 97, y * 3, 40)
        v = math.sin((x + plank * 53) / 3.5 + n * 14 + math.sin(y / 9) * 2)
        c = int((v + 1) / 2 * 7.9)
        if y % 40 == 0: c = 8
        row.append(c)
    pix.append(row)
save('HOLZ', pix, pal)
print('ok2')
