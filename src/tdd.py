# 2.4.4: Ziehen im Explorer: Umriss, Zielrahmen, Wahltaste, Programmfenster, Taskleiste
from twbase import *
import twbase, t3, sys, os
X12 = 0x390000
cpu = boot(); settle()
v12 = lambda n: cpu.rd16(X12 + lbl[n])
def px(x, y): return (cpu.mem[0xE12000 + y*160 + x//2] >> (0 if x & 1 else 4)) & 15
def shot(): return bytes(cpu.mem[0xE12000:0xE12000 + 160*186])
dclick(30, 16); settle()
dclick(248, 52); settle(); settle()
render(cpu, 'tdd_0.png', 2)
CNT = lambda: cpu.rd16(cpu.D + 0x1A)
def evs(x0,y0,x1,y1,up=True,mods=0):
    ev=[(1,x0,y0,0)]
    for i in range(1,9): ev.append((0,x0+(x1-x0)*i//8,y0+(y1-y0)*i//8,0))
    if up: ev.append((2,x1,y1,0,mods))
    return ev
def drag(x0,y0,x1,y1,mods=0):
    cpu.icount += 40000 * 120
    cpu.events += [(0,x0,y0,0)]; settle()
    cpu.events += evs(x0,y0,x1,y1,True,mods); settle(); settle()
def hold(x0,y0,x1,y1):
    cpu.icount += 40000 * 120
    cpu.events += [(0,x0,y0,0)]; settle()
    cpu.events += evs(x0,y0,x1,y1,False)
    while cpu.events: run(cpu, 200_000)
    run(cpu, 400_000)
def drop(x,y,mods=0):
    cpu.events += [(2,x,y,0,mods)]; settle(); settle()
check(CNT() == 3, 'GSOS95 offen: 3 Eintraege (%d)' % CNT())
click(248, 52)
s0 = shot()
hold(248, 52, 120, 150)
render(cpu, 'tdd_1.png', 2)
check(shot() != s0 and v12('DTW') == 0, 'Umriss wandert mit, kein Ziel neben dem Fenster')
drop(300, 192)                  # auf die Taskleiste: nichts
cpu.events += [(0, 248, 52, 0)]; settle()
check(shot() == s0, 'auf der Taskleiste losgelassen: nichts geschieht, kein Rest')
s0 = shot()
hold(248, 52, 176, 85)
render(cpu, 'tdd_2.png', 2)
check(v12('DTW') == 72 and v12('DTH') == 27, 'Ordner unter der Maus: Zielrahmen (%d x %d)' % (v12('DTW'), v12('DTH')))
drop(176, 85, 0x0800)
render(cpu, 'tdd_3.png', 2)
check(CNT() == 3, 'mit Wahltaste abgelegt: kopiert, Datei bleibt (%d)' % CNT())
dclick(176, 85); settle()
n1 = CNT(); print('im Ordner', n1)
render(cpu, 'tdd_4.png', 2)

# Verweilen auf dem Knopf der Taskleiste holt das Fenster nach vorn; Ablegen im Editor oeffnet die Datei
dclick(28, 90); settle()
check(w('NWIN') == 2 and w('WIN') == 70, 'Liesmich offen (%d, Art %d)' % (w('NWIN'), w('WIN')))
click(150, 193)
check(w('WIN') == 1, 'Explorer wieder vorn (%d)' % w('WIN'))
render(cpu, 'tdd_5.png', 2)
def edpath(): return bytes(cpu.mem[ADDR + lbl['EDPATH'] + 2:ADDR + lbl['EDPATH'] + 2 + cpu.mem[ADDR + lbl['EDPATH']]]).decode('latin1')
p0 = edpath(); print('Editor', repr(p0))
tbw = w('TBWV'); bx = 135 + w('QLX') + tbw + tbw // 2
hold(176, 85, bx, 193)
check(w('WIN') == 1, 'gerade erst auf dem Knopf: noch nichts')
cpu.icount += 40000 * 60
cpu.events += [(0, bx, 193, 0)]
while cpu.events: run(cpu, 200_000)
run(cpu, 30_000_000)
render(cpu, 'tdd_6.png', 2)
check(w('WIN') == 70, 'nach kurzem Verweilen ist Liesmich vorn (%d)' % w('WIN'))
cpu.events += [(0, 160, 100, 0)]
while cpu.events: run(cpu, 200_000)
run(cpu, 3_000_000)
drop(160, 100)
render(cpu, 'tdd_7.png', 2)
print('Editor', repr(edpath()))
check(edpath().upper().endswith('SPIELE:LIESMICH'), 'im Editor abgelegt: Datei geoeffnet (%s)' % edpath())
