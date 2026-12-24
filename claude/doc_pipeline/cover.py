from PIL import Image, ImageDraw, ImageFont, ImageFilter
from font import render

W, H = 1654, 2339   # A4 at 200 dpi
F = '/usr/share/fonts/opentype/inter/'
def fnt(name, size): return ImageFont.truetype(F + name, size)

img = Image.new('RGB', (W, H))
d = ImageDraw.Draw(img)
# vertical gradient deep navy -> GS/OS95 sky blue (splash colours)
top, mid, bot = (0, 0, 40), (34, 102, 170), (85, 187, 255)
for y in range(H):
    t = y / H
    if t < 0.6:
        k = t / 0.6; c = tuple(int(top[i] + (mid[i] - top[i]) * k) for i in range(3))
    else:
        k = (t - 0.6) / 0.4; c = tuple(int(mid[i] + (bot[i] - mid[i]) * k) for i in range(3))
    d.line([(0, y), (W, y)], fill=c)

# subtle pixel grid texture
for y in range(0, H, 8):
    d.line([(0, y), (W, y)], fill=None)

# Apple rainbow diagonal stripes, bottom left
rainbow = [(97, 187, 70), (253, 184, 39), (245, 130, 31), (224, 58, 62), (150, 61, 151), (0, 157, 220)]
sw = 46
for i, col in enumerate(rainbow):
    off = i * sw
    poly = [(-200 + off * 1.0, H), (-200 + off + sw, H), (W + 200, H - 900 - off * 0 + 0), (W + 200, H - 900 - sw)]
    y0 = H - 380 + off
    d.polygon([(0, y0), (0, y0 + sw), (W, y0 + sw - 520), (W, y0 - 520)], fill=col)

# pixel logo "GS/OS 95"
def pixel_text(text, x, y, sc, color, shadow=(0, 0, 0)):
    rows = None
    for i, ch in enumerate(text):
        g = render(ch, True, 1)
        if rows is None:
            rows = [list(r) for r in g]
        else:
            gap = 4 if ch == '9' else 2
            rows = [a + [0] * gap + list(b) for a, b in zip(rows, g)]
    rows = rows[:7]
    for ry, r in enumerate(rows):
        for rx, v in enumerate(r):
            if v:
                d.rectangle([x + rx * sc + sc // 3, y + ry * sc + sc // 3, x + rx * sc + sc - 1 + sc // 3, y + ry * sc + sc - 1 + sc // 3], fill=shadow)
    for ry, r in enumerate(rows):
        for rx, v in enumerate(r):
            if v:
                d.rectangle([x + rx * sc, y + ry * sc, x + rx * sc + sc - 1, y + ry * sc + sc - 1], fill=color)
    return len(rows[0]) * sc

sc = 34
w = len(render('GS/OS95', True)[0]) * sc + 6 * sc
x0 = (W - w) // 2 + 10
pixel_text('GS/OS95', x0, 230, sc, (255, 255, 255))

def ctext(y, s, f, fill):
    tw = d.textlength(s, font=f)
    d.text(((W - tw) / 2, y), s, font=f, fill=fill)

ctext(520, 'Apple IIgs Edition', fnt('Inter-Bold.otf', 54), (255, 255, 0))
ctext(640, 'User System Manual', fnt('Inter-ExtraBold.otf', 120), (255, 255, 255))
ctext(800, 'Version 2.18.0  ·  Build v2.4.10', fnt('Inter-Medium.otf', 50), (200, 225, 255))

# screenshot with frame + shadow
shot = Image.open('out/03_start_menu.png').convert('RGB')
sw_, sh_ = 1080, int(1080 * shot.height / shot.width)
shot = shot.resize((sw_, sh_), Image.NEAREST)
sx, sy = (W - sw_) // 2, 960
shadow = Image.new('RGBA', (sw_ + 120, sh_ + 120), (0, 0, 0, 0))
sd = ImageDraw.Draw(shadow)
sd.rectangle([60, 60, 60 + sw_, 60 + sh_], fill=(0, 0, 30, 170))
shadow = shadow.filter(ImageFilter.GaussianBlur(28))
img.paste(shadow, (sx - 60 + 18, sy - 60 + 28), shadow)
d = ImageDraw.Draw(img)
d.rectangle([sx - 12, sy - 12, sx + sw_ + 11, sy + sh_ + 11], fill=(204, 204, 204))
d.rectangle([sx - 12, sy - 12, sx + sw_ + 11, sy + sh_ + 11], outline=(255, 255, 255), width=4)
img.paste(shot, (sx, sy))

f2 = fnt('Inter-SemiBold.otf', 40)
d.text((90, H - 150), 'Created by Marc Golombeck', font=f2, fill=(255, 255, 255))
f3 = fnt('Inter-Medium.otf', 36)
s = 'December 2026'
d.text((W - 90 - d.textlength(s, font=f3), H - 146), s, font=f3, fill=(255, 255, 255))
img.save('out/cover.png')
print('ok')
