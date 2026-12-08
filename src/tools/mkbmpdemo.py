# Demo-Bilder fuer den HDMI-Betrachter (AppleSqueezer GS Turbo, 256 Farben, 320 x 200)
# python3 mkbmpdemo.py ZIELORDNER
import sys, os, math, struct, random
W, H = 320, 200
def bmp(path, pal, pix):
    assert len(pal) == 256 and len(pix) == W * H
    hdr = b'BM' + struct.pack('<IHHI', 54 + 1024 + W * H, 0, 0, 54 + 1024)
    hdr += struct.pack('<IiiHHIIiiII', 40, W, H, 1, 8, 0, W * H, 2835, 2835, 256, 0)
    p = b''.join(bytes([b, g, r, 0]) for r, g, b in pal)
    rows = b''.join(bytes(pix[y * W:(y + 1) * W]) for y in range(H - 1, -1, -1))
    open(path, 'wb').write(hdr + p + rows)
def lerp(a, b, t): return tuple(int(a[i] + (b[i] - a[i]) * t) for i in range(3))
def ramp(stops):
    out = []
    for i in range(256):
        t = i / 255 * (len(stops) - 1); k = min(int(t), len(stops) - 2)
        out.append(lerp(stops[k], stops[k + 1], t - k))
    return out
d = sys.argv[1]; os.makedirs(d, exist_ok=True)

# 1. Mandelbrot
pal = [(0, 0, 0)] + ramp([(0, 7, 100), (32, 107, 203), (237, 255, 255), (255, 170, 0), (120, 2, 0), (0, 7, 100)])[1:]
pix = []
for y in range(H):
    for x in range(W):
        cr = -2.2 + x * 3.0 / W; ci = -1.2 + y * 2.4 / H
        zr = zi = 0.0; n = 0
        while zr * zr + zi * zi < 16 and n < 254:
            zr, zi = zr * zr - zi * zi + cr, 2 * zr * zi + ci; n += 1
        if n >= 254: pix.append(0)
        else:
            m = n + 1 - math.log(math.log(math.sqrt(zr * zr + zi * zi))) / math.log(2)
            pix.append(1 + int(m * 6) % 255)
bmp(os.path.join(d, 'MANDEL.BMP'), pal, pix)

# 2. Plasma
pal = [(int(128 + 127 * math.sin(math.pi * i / 128)), int(128 + 127 * math.sin(math.pi * i / 128 + 2.1)),
        int(128 + 127 * math.sin(math.pi * i / 128 + 4.2))) for i in range(256)]
pix = []
for y in range(H):
    for x in range(W):
        v = (math.sin(x / 16) + math.sin(y / 11) + math.sin((x + y) / 22) + math.sin(math.hypot(x - 160, y - 100) / 9)) / 4
        pix.append(int((v + 1) * 127.5) & 255)
bmp(os.path.join(d, 'PLASMA.BMP'), pal, pix)

# 3. Sonnenuntergang: Himmel, Sonne, Berge, Wasser
sky = ramp([(20, 10, 60), (120, 30, 110), (240, 90, 60), (255, 200, 90)])    # 0..255 Himmel
pal = [sky[i * 2] for i in range(128)]                                         # 0-127 Himmel
pal += ramp([(255, 255, 210), (255, 140, 40)])[::4]                            # 128-191 Sonne
pal += [lerp((10, 5, 30), (60, 25, 70), i / 31) for i in range(32)]            # 192-223 Berge
pal += [lerp((40, 20, 70), (250, 150, 80), i / 31) for i in range(32)]         # 224-255 Wasser
random.seed(81)
ridge1 = [118 + 18 * math.sin(x / 37) + 9 * math.sin(x / 13 + 1) for x in range(W)]
ridge2 = [132 + 10 * math.sin(x / 23 + 2) + 5 * math.sin(x / 7) for x in range(W)]
pix = []
for y in range(H):
    for x in range(W):
        if y < 140:
            ds = math.hypot(x - 200, (y - 92) * 1.1)
            if ds < 26: c = 128 + int(ds / 26 * 63)
            else: c = min(127, int(y * 127 / 140))
            if y > ridge1[x]: c = 200 + int((y - ridge1[x]) / 4) % 8
            if y > ridge2[x]: c = 192 + int((y - ridge2[x]) / 3) % 6
        else:
            m = 139 - (y - 140)
            ds = math.hypot((x - 200) * 0.8 + 3 * math.sin(y * 1.7), (m - 92) * 0.5)
            glint = ds < 30 and (y + x // 3) % 3 != 0
            c = 250 if glint else 224 + min(31, int((y - 140) / 2))
        pix.append(c)
bmp(os.path.join(d, 'SUNSET.BMP'), pal, pix)

# 4. Testbild: alle 256 Farben in einem 16x16-Raster plus Verlaeufe
pal = []
for i in range(216): pal.append(((i // 36) * 51, (i // 6 % 6) * 51, (i % 6) * 51))   # Websichere Farben
pal += [(i * 255 // 39, i * 255 // 39, i * 255 // 39) for i in range(40)]           # Graustufen
pix = []
for y in range(H):
    for x in range(W):
        if y < 176:
            pix.append((y // 11) * 16 + x // 20)
        else:
            pix.append(216 + x * 40 // W)
bmp(os.path.join(d, 'FARBEN.BMP'), pal, pix)

# 5. Farbrad (HSV)
import colorsys
pal = [(0, 0, 0)] + [tuple(int(c * 255) for c in colorsys.hsv_to_rgb(i / 240, 1, 1)) for i in range(240)]
pal += [(i * 17, i * 17, i * 17) for i in range(15)]
pix = []
for y in range(H):
    for x in range(W):
        dx, dy = x - 160, (y - 100) * 1.0
        r = math.hypot(dx, dy)
        if r < 90:
            a = (math.atan2(dy, dx) / (2 * math.pi)) % 1
            pix.append(1 + int(a * 240) % 240 if r > 25 else 241 + int(r / 25 * 14))
        else:
            pix.append(241 + ((x // 16 + y // 16) & 1) * 3)
bmp(os.path.join(d, 'FARBRAD.BMP'), pal, pix)
print('ok', sorted(os.listdir(d)))
