# 2.4.12: Paint - das Fenster bleibt beim Ziehen am Titel stehen. (Kopf wie tpaint.py) v2.18: Paint (Fensterart 26, fuenfte Codebank)
from twbase import *
import twbase
from t3 import FILES, FS
cpu = boot(); settle()
X4 = 0x300000
def pix(px, py):                         # Bildpunkt im Dokument
    d = cpu.rd16(ADDR + lbl['PDOC']) | cpu.mem[ADDR + lbl['PDOC'] + 2] << 16
    b = cpu.mem[d + py * 160 + px // 2]; return (b >> 4) if px % 2 == 0 else b & 15
def spix(x, y):                          # Schirm
    b = cpu.mem[0xE12000 + y * 160 + x // 2]; return (b >> 4) if x % 2 == 0 else b & 15
def drag(pts):
    (h, v) = pts[0]
    cpu.events.append((1, h, v, 0))
    for (h, v) in pts[1:]: cpu.events.append((0, h, v, 0))
    cpu.events.append((2, h, v, 0)); settle(); settle()
CX, CY = 32, 17
key(9); key(0x15); key(0x15); key(0x0A); key(0x0A); key(0x0D)   # Programme > Werkzeuge > Paint
check(w('WIN') == 26, 'Start > Programme > Werkzeuge > Paint (WIN %d)' % w('WIN'))
check(all(pix(x, y) == 15 for x, y in ((0, 0), (100, 50), (319, 199))), 'neues Bild ist weiss')
drag([(CX + 10, CY + 10), (CX + 40, CY + 30)])
before = bytes(cpu.mem[0xE12000:0xE12000 + 160 * 186])
cpu.events.append((1, 100, 6, 0))
for i in range(1, 11): cpu.events.append((0, 100 + 4 * i, 6 + 3 * i, 0))
cpu.events.append((2, 140, 36, 0)); settle(); settle()
cpu.events.append((0, 300, 195, 0)); settle(); settle()
after = bytes(cpu.mem[0xE12000:0xE12000 + 160 * 186])
diff = sum(1 for a, b in zip(before, after) if a != b)
check(w('WIN') == 26 and diff < 200, 'Titel ziehen: Fenster bleibt stehen (%d Bytes anders - nur der Zeiger)' % diff)
drag([(CX + 60, CY + 60), (CX + 90, CY + 60)])
check(all(pix(x, 60) == w('PCOL') for x in range(60, 91)), 'danach laesst sich weiter zeichnen')
key(0x1B); settle()
print('ALLES OK' if twbase.ok else 'FEHLER')
