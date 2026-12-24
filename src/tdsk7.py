# 2.4.7: Klick und sofort ziehen ist kein Doppelklick mehr; Menue des Schreibtischs; Laufwerk aus dem Arbeitsplatz auswerfen
from twbase import *
import t3, struct
X12 = 0x390000
cpu = boot(); settle()
SELV = lambda: cpu.rd16(cpu.D + 0xB6)
v12 = lambda n: cpu.rd16(X12 + lbl[n])
def off(i): return (struct.unpack('<h', bytes(cpu.mem[X12+lbl['CIOX']+2*i:X12+lbl['CIOX']+2*i+2]))[0], struct.unpack('<h', bytes(cpu.mem[X12+lbl['CIOY']+2*i:X12+lbl['CIOY']+2*i+2]))[0])
def evs(x0,y0,x1,y1):
    ev=[(1,x0,y0,0)]
    for i in range(1,9): ev.append((0,x0+(x1-x0)*i//8,y0+(y1-y0)*i//8,0))
    ev.append((2,x1,y1,0)); return ev
# anklicken und sofort (innerhalb der Doppelklickzeit) ziehen
click(28, 16)
check(SELV() == 0, 'Arbeitsplatz gewaehlt')
cpu.events += evs(28, 16, 128, 96); settle(); settle()
render(cpu, 'tdsk7_0.png', 2)
check(w('NWIN') == 0 and off(0) == (100, 80), 'sofort danach gezogen: verschoben, nicht geoeffnet (%d Fenster, %s)' % (w('NWIN'), off(0)))
cpu.icount += 40000 * 120
dclick(28, 90); settle()
check(w('NWIN') == 1 and w('WIN') == 70, 'Doppelklick oeffnet weiterhin (Liesmich)')
key(27); settle()
check(w('NWIN') == 0, 'geschlossen')
# Menue des Schreibtischs
cpu.icount += 40000 * 120
cpu.events += [(0, 200, 60, 0), (1, 200, 60, 0, 0x0800), (2, 200, 60, 0, 0x0800), (0, 210, 66, 0)]
while cpu.events: run(cpu, 200_000)
run(cpu, 2_000_000)
render(cpu, 'tdsk7_1.png', 2)
check(v12('CKH') == 0, 'Wahltaste-Klick: Menue, Zeile unter der Maus hervorgehoben (%d)' % v12('CKH'))
cpu.events += [(1, 210, 66, 0), (2, 210, 66, 0)]; settle(); settle()
check(off(0) == (0, 0), 'Symbole aufraeumen: alle wieder am festen Platz %s' % (off(0),))
cpu.icount += 40000 * 120
cpu.events += [(0, 200, 60, 0), (1, 200, 60, 0, 0x0800), (2, 200, 60, 0, 0x0800), (0, 210, 96, 0)]
while cpu.events: run(cpu, 200_000)
run(cpu, 2_000_000)
cpu.events += [(1, 210, 96, 0), (2, 210, 96, 0)]; settle(); settle()
check(w('NWIN') >= 1 and w('WIN') == 70, 'Zeile Liesmich oeffnet das Fenster (Art %d)' % w('WIN'))
key(27); settle()
cpu.icount += 40000 * 120
cpu.events += [(0, 200, 60, 0), (1, 200, 60, 0, 0x0800), (2, 200, 60, 0, 0x0800), (0, 100, 150, 0)]
while cpu.events: run(cpu, 200_000)
run(cpu, 2_000_000)
n0 = w('NWIN')
cpu.events += [(1, 100, 150, 0), (2, 100, 150, 0)]; settle(); settle()
check(w('NWIN') == n0, 'Klick daneben schliesst das Menue ohne Wirkung')
click(200, 60)
check(w('NWIN') == n0, 'Klick ohne Wahltaste: kein Menue')
# Laufwerk aus dem Arbeitsplatz auf den Papierkorb: auswerfen
cpu.icount += 40000 * 120
dclick(28, 16); settle()
check(w('WIN') == 1, 'Arbeitsplatz offen')
cpu.icount += 40000 * 120
cpu.events += [(0, 248, 52, 0)]; settle()
cpu.events += evs(248, 52, 200, 150); settle(); settle()
check(getattr(cpu, 'ejected', None) is None, 'Laufwerk neben den Papierkorb gezogen: nichts')
cpu.icount += 40000 * 120
cpu.events += [(0, 248, 52, 0)]; settle()
cpu.events += evs(248, 52, 28, 56); settle(); settle()
render(cpu, 'tdsk7_2.png', 2)
check(getattr(cpu, 'ejected', None) is not None, 'Laufwerk auf den Papierkorb: Auswerfen an Geraet %s' % getattr(cpu, 'ejected', None))

# 2.4.8: Fenster stapeln
key(27); settle()
n = w('NWIN')
cpu.icount += 40000 * 120
dclick(28, 90); settle()
n = w('NWIN'); print('Fenster', n)
def rec(i): 
    a = ADDR + lbl['wrecs'] + i * 298; return cpu.rd16(a + 2), cpu.rd16(a + 4), cpu.rd16(a + 22), cpu.rd16(a + 24)
# freie Stelle des Schreibtischs suchen (rechts unten ueber der Taskleiste)
fx, fy = 314, 180
cpu.icount += 40000 * 120
cpu.events += [(0, fx, fy, 0), (1, fx, fy, 0, 0x0800), (2, fx, fy, 0, 0x0800)]
while cpu.events: run(cpu, 200_000)
run(cpu, 2_000_000)
kx, ky = v12('CKX'), v12('CKY')
cpu.events += [(0, kx + 20, ky + 2 + 4 * 10 + 5, 0)]
while cpu.events: run(cpu, 200_000)
run(cpu, 2_000_000)
render(cpu, 'tdsk7_3.png', 2)
check(v12('CKH') == 4, 'Menue hat eine fuenfte Zeile (%d)' % v12('CKH'))
cpu.events += [(1, kx + 20, ky + 2 + 4 * 10 + 5, 0), (2, kx + 20, ky + 2 + 4 * 10 + 5, 0)]; settle(); settle()
render(cpu, 'tdsk7_4.png', 2)
r = [rec(i) for i in range(n)]; print(r)
check(all(r[i][0] == min(8 + 14 * i, max(0, 320 - r[i][2])) and r[i][1] == min(2 + 12 * i, max(0, 186 - r[i][3])) for i in range(n)), 'Fenster stapeln: gestaffelt von links oben')
x, y, ww, hh = r[-1]
click(x + ww - 9, y + 7); settle()
check(w('NWIN') == n - 1, 'Schliessfeld des obersten Fensters sitzt am neuen Platz')
