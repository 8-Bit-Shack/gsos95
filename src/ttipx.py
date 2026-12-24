# 2.4.2: Hinweisschild mit dem ganzen Namen ueber abgeschnittenen Dateinamen im Explorer
from twbase import *
import twbase, t3, sys, os
sys.path.insert(0, 'tools')
from pdread import mount
r1 = mount(t3, os.environ.get('MODIMG', '/tmp/modimg') + '/MODULES.po', 4, '.SCSI2')
X11 = 0x380000
v = lambda n: cpu.rd16(X11 + lbl[n])
cpu = boot(); settle()
dclick(30, 16); settle()
def ubt(): return bytes(cpu.mem[X11 + lbl['UBT'] + 1:X11 + lbl['UBT'] + 1 + cpu.mem[X11 + lbl['UBT']]]).decode('latin1')
def rest(xx, yy):
    cpu.events += [(0, xx, yy, 0)]; settle()
    cpu.tickofs = getattr(cpu, 'tickofs', 0) + 60; settle(); settle()
def scr(): return b''.join(bytes(cpu.mem[0xE12000 + yy * 160 + 30:0xE12000 + yy * 160 + 150]) for yy in range(0, 186))
rest(176, 44)
check(v('TPON') == 0, 'kurzer Name (SYSTEM.DISK): kein Schild')
# Auswahlrahmen von einem freien Platz aus
def drag(x0, y0, x1, y1):
    cpu.events += [(0, x0, y0, 0)]; settle()
    cpu.events += [(1, x0, y0, 0)] + [(0, x0 + (x1 - x0) * k // 4, y0 + (y1 - y0) * k // 4, 0) for k in range(1, 5)] + [(2, x1, y1, 0)]; settle(); settle()
def msel(): return [i for i in range(16) if cpu.mem[ADDR + lbl['msel'] + i // 8] >> (i % 8) & 1]
cpu.events += [(0, 250, 150, 0)]; settle(); settle()
before = scr()
drag(262, 125, 150, 60)
print('Rahmen', w('MSELN'), msel())
check(w('MSELN') == 1 and msel() == [2], 'Rahmen ueber die untere Zeile: das Laufwerk dort markiert (%s)' % msel())
render(cpu, 'ttipx_b.png', 3)
drag(262, 125, 150, 20)
check(w('MSELN') == 3 and msel() == [0, 1, 2], 'Rahmen ueber alles: alle drei markiert (%s)' % msel())
click(262, 125)
check(w('MSELN') == 0 and cpu.rd16(cpu.D + 0x1E) == 0xFFFF, 'Klick auf freie Flaeche: Auswahl weg')
cpu.events += [(0, 250, 150, 0)]; settle(); settle()
check(scr() == before, 'keine Reste vom Rahmen')
dclick(176, 71); settle(); settle()
cpu.events += [(0, 250, 150, 0)]; settle(); settle()
base = scr()
rest(176, 44)
print(v('TPON'), hex(v('TPID')), repr(ubt()), v('TPX'), v('TPY'), v('TPW'))
check(v('TPON') == 1 and v('TPID') == 0x100 and ubt() == 'UNIVERSEV19.MOD', 'langer Name: ganzer Name im Schild (%r)' % ubt())
check(v('TPY') == 44 + 18, 'Schild unter dem Zeiger (%d)' % v('TPY'))
render(cpu, 'ttipx_0.png', 3)
rest(250, 44)
check(v('TPON') == 1 and v('TPID') == 0x101 and ubt() == 'STRANGEDAYZ.MOD', 'naechster Eintrag: %r' % ubt())
rest(250, 71)
check(v('TPON') == 0, 'A12TH.MOD passt ganz: kein Schild')
cpu.events += [(0, 250, 150, 0)]; settle(); settle()
check(v('TPON') == 0 and scr() == base, 'weg ohne Reste')
rest(176, 44)
click(176, 44)
check(v('TPON') == 0, 'Klick nimmt das Schild weg')
# Buchstabe springt zum naechsten Eintrag mit diesem Anfang
def sel(): return cpu.rd16(cpu.D + 0x1E)
key(ord('a')); s1 = sel(); key(ord('a')); s2 = sel(); key(ord('A')); s3 = sel()
print('A:', s1, s2, s3)
check(s1 == 2 and s2 == 3 and s3 == 4, 'Taste A: A1GENERAL, A12TH, ADKDJEDILOA der Reihe nach (%d %d %d)' % (s1, s2, s3))
key(ord('u')); check(sel() == 0, 'Taste U: UNIVERSEV19 (%d)' % sel())
key(ord('u')); check(sel() == 0, 'noch einmal U: bleibt (einziger Treffer)')
key(ord('#')); check(sel() == 0, 'kein Treffer: Auswahl bleibt')
z = 0
for ch in 'zyxwvtsrqp':
    key(ord(ch)); z = sel()
    if z: break
print(ch, z, w('PAGE'))
check(z > 20 and w('PAGE') > 0, 'Taste %s: weit hinten, Fenster rollt mit (Eintrag %d, Seite %d)' % (ch.upper(), z, w('PAGE')))
render(cpu, 'ttipx_1.png', 3)
key(0x1B); key(0x1B)
print('ALLES OK' if twbase.ok else 'FEHLER')
