# 2.4.1: Rollbalken im Explorer - Maustaste auf dem Pfeil gedrueckt halten rollt weiter;
# Musikstuecke haben im Explorer ein eigenes Bild
from twbase import *
import twbase, t3, sys, os
sys.path.insert(0, 'tools')
from pdread import mount
r1 = mount(t3, os.environ.get('MODIMG', '/tmp/modimg') + '/MODULES.po', 4, '.SCSI2')
cpu = boot(); settle()
dclick(30, 16); settle()
dclick(176, 71); settle(); settle()
def px(x, y):
    b = cpu.mem[0xE12000 + y * 160 + x // 2]
    return b & 15 if x & 1 else b >> 4
blue = sum(1 for xx in range(168, 184) for yy in range(34, 52) if px(xx, yy) == 4)
check(blue > 20, 'MOD-Dateien mit eigenem Bild (blaue Noten, %d Punkte)' % blue)
render(cpu, 'tsbhold_0.png', 3)
check(w('PAGE') == 0 and w('MAXPG') > 5, 'Ordner mit vielen Dateien (%d Zeilen zu rollen)' % w('MAXPG'))
ax, ay = 289, 138
click(ax, ay); check(w('PAGE') == 1, 'Klick auf den Pfeil: eine Zeile (%d)' % w('PAGE'))
cpu.events += [(0, ax, ay, 0)]; settle()
cpu.events += [(1, ax, ay, 0)]
run(cpu, 700_000); p1 = w('PAGE')
run(cpu, 8_000_000); p2 = w('PAGE')
cpu.events += [(2, ax, ay, 0)]; settle(); settle(); p3 = w('PAGE')
print('halten', p1, p2, p3)
check(p1 == 2, 'gedrueckt: erst eine Zeile, dann Pause (%d)' % p1)
check(p2 >= 5, 'gehalten: rollt weiter (%d)' % p2)
settle(); check(w('PAGE') == p3, 'losgelassen: steht')
cpu.wr16(cpu.D + 0x1C, w('MAXPG') - 1)
cpu.events += [(1, ax, ay, 0)]; run(cpu, 40_000_000, stop_at=ML)
check(w('PAGE') == w('MAXPG'), 'bis zum Anschlag: Ende, kein Haengen (%d)' % w('PAGE'))
cpu.events += [(2, ax, ay, 0)]; settle(); settle()
print('ALLES OK' if twbase.ok else 'FEHLER')
