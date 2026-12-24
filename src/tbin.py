# 2.4.5: Papierkorb zeigt, ob etwas darin liegt
from twbase import *
import t3
X12 = 0x390000
cpu = boot(); settle()
def px(x, y): return (cpu.mem[0xE12000 + y*160 + x//2] >> (0 if x & 1 else 4)) & 15
def drag(x0,y0,x1,y1):
    cpu.icount += 40000 * 120
    cpu.events += [(0,x0,y0,0)]; settle()
    ev=[(1,x0,y0,0)]
    for i in range(1,9): ev.append((0,x0+(x1-x0)*i//8,y0+(y1-y0)*i//8,0))
    ev.append((2,x1,y1,0)); cpu.events += ev; settle(); settle()
check(cpu.rd16(X12 + lbl['CBINS']) == 1 and px(27, 42) == px(2, 2), 'leer: Bild wie bisher')
dclick(30, 16); settle()
dclick(248, 52); settle(); settle()
drag(248, 52, 28, 56)
render(cpu, 'tbin_0.png', 2)
print(sorted(k for k in t3.FS if 'RECY' in k.upper()), [t3.FS[k] for k in t3.FS if 'RECY' in k.upper()])
check(cpu.rd16(X12 + lbl['CBINS']) == 2 and px(27, 43) == 15, 'Datei hineingezogen: Papier schaut heraus (%d)' % cpu.rd16(X12 + lbl['CBINS']))
