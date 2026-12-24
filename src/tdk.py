# 2.4.4: Symbole auf dem Schreibtisch ziehen, Verknuepfung durch Ablegen auf dem Schreibtisch
from twbase import *
import twbase, t3, sys, os
sys.path.insert(0, 'tools')
from pdread import mount
r1 = mount(t3, os.environ.get('MODIMG', '/tmp/modimg') + '/MODULES.po', 4, '.SCSI2')
X12 = 0x390000
cpu = boot(); settle()
SELV = lambda: cpu.rd16(cpu.D + 0xB6)
def drag(x0,y0,x1,y1):
    cpu.icount += 40000 * 120
    cpu.events += [(0,x0,y0,0)]; settle()
    ev=[(1,x0,y0,0)]
    for i in range(1,9): ev.append((0,x0+(x1-x0)*i//8,y0+(y1-y0)*i//8,0))
    ev.append((2,x1,y1,0)); cpu.events += ev; settle(); settle()
def px(x, y): return (cpu.mem[0xE12000 + y*160 + x//2] >> (0 if x & 1 else 4)) & 15
def area(x,y,w_,h): return bytes(px(a,b) for b in range(y,y+h) for a in range(x,x+w_))
bg = px(100, 150)
lies0 = area(4,78,48,30)
click(28, 90)
check(SELV() == 2, 'Klick waehlt Liesmich (%d)' % SELV())
drag(28, 90, 150, 120)
check(cpu.rd16(X12 + lbl['CDKH']) == 0 and area(4,78,48,30) == bytes([bg])*1440, '2.4.5: neben den Papierkorb gezogen: Symbol liegt jetzt dort, alter Platz leer')
drag(150, 120, 28, 56)
render(cpu, 'tdk_0.png', 2)
check(cpu.rd16(X12 + lbl['CDKH']) == 1, 'Liesmich auf den Papierkorb: weg')
check(area(4,78,48,30) == bytes([bg])*1440, 'Platz von Liesmich ist leer')
dclick(28, 90)
check(w('NWIN') == 0, 'Doppelklick auf den leeren Platz oeffnet nichts')
drag(28, 16, 28, 56)
check(w('NWIN') == 0 and SELV() == 0, 'Arbeitsplatz laesst sich nicht wegwerfen')
drag(28, 56, 28, 16)
# Verknuepfung: Datei aus dem Explorer auf den freien Schreibtisch
dclick(30, 16); settle()
dclick(176, 71); settle(); settle()
n0 = w('LNKN')
drag(175, 52, 20, 150)
render(cpu, 'tdk_1.png', 2)
check(w('LNKN') == n0 + 1, 'Datei auf den Schreibtisch gelegt: Verknuepfung (%d -> %d)' % (n0, w('LNKN')))
