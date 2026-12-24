# 2.4.5: Symbole auf dem Schreibtisch frei verschieben
from twbase import *
import t3, struct
X12 = 0x390000
cpu = boot(); settle()
SELV = lambda: cpu.rd16(cpu.D + 0xB6)
def px(x, y): return (cpu.mem[0xE12000 + y*160 + x//2] >> (0 if x & 1 else 4)) & 15
def area(x,y,w_,h): return bytes(px(a,b) for b in range(y,y+h) for a in range(x,x+w_))
def off(i): return (struct.unpack('<h', bytes(cpu.mem[X12+lbl['CIOX']+2*i:X12+lbl['CIOX']+2*i+2]))[0], struct.unpack('<h', bytes(cpu.mem[X12+lbl['CIOY']+2*i:X12+lbl['CIOY']+2*i+2]))[0])
def drag(x0,y0,x1,y1):
    cpu.icount += 40000 * 120
    cpu.events += [(0,x0,y0,0)]; settle()
    ev=[(1,x0,y0,0)]
    for i in range(1,9): ev.append((0,x0+(x1-x0)*i//8,y0+(y1-y0)*i//8,0))
    ev.append((2,x1,y1,0)); cpu.events += ev; settle(); settle()
bg = px(100, 150)
ic0 = area(20, 8, 16, 14)
drag(28, 16, 158, 106)
cpu.events += [(0, 300, 150, 0)]; settle()
render(cpu, 'tico_0.png', 2)
check(off(0) == (130, 90), 'Arbeitsplatz verschoben um %s' % (off(0),))
check(area(150, 98, 16, 14) == ic0 and area(4, 6, 48, 30) == bytes([bg]) * 1440, 'Symbol am neuen Platz, alter Platz leer')
cpu.icount += 40000 * 120
click(60, 150); check(SELV() == 0xFFFF, 'Klick daneben waehlt ab')
click(158, 106); check(SELV() == 0, 'Klick am neuen Platz waehlt den Arbeitsplatz')
cpu.icount += 40000 * 120
click(28, 16); check(SELV() == 0xFFFF, 'am alten Platz ist nichts mehr')
drag(28, 56, 228, 126)
check(off(1) == (200, 70), 'Papierkorb verschoben um %s' % (off(1),))
drag(28, 90, 230, 130)
render(cpu, 'tico_1.png', 2)
check(cpu.rd16(X12 + lbl['CDKH']) == 1, 'Liesmich auf den verschobenen Papierkorb: weg')
drag(228, 126, 400 - 90, 20)
check(off(1)[0] == 268 and 0 <= 42 + off(1)[1] < 40, 'an den Rand gezogen: bleibt im Bild %s' % (off(1),))
f = [k for k in t3.FILES if k.endswith('GSOS95.ICO')]
check(len(f) == 1 and len(t3.FILES[f[0]]) == 128 and struct.unpack('<h', t3.FILES[f[0]][0:2])[0] == 130, 'gemerkt in %s' % f)
dclick(158, 106); settle()
check(w('NWIN') == 1 and w('WIN') == 1, 'Doppelklick am neuen Platz oeffnet den Arbeitsplatz')
