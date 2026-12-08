# 2.1.81: Task-Manager (Apfel-Entf), Apfel-F oeffnet Suchen
from twbase import *
import twbase, t3
X8 = 0x350000
cpu = boot(); settle()
w8 = lambda n: cpu.rd16(0x370000 + lbl[n])   # 2.1.97: Task-Manager in Bank X10
dclick(28, 14); settle()
check(w('WIN') == 1, 'Arbeitsplatz offen')
key(9); key(0x15); key(0x0A); key(0x15)
for i in range(6): key(0x0A)
key(0x0D)
check(w('WIN') == 51, 'Geraete-Manager offen')
key(0x7F, 0x0100)
check(w('WIN') == 54, 'Apfel-Entf: Task-Manager (WIN %d)' % w('WIN'))
check(w8('QMN') == 2, 'zwei Fenster gelistet (%d)' % w8('QMN'))
render(cpu, 'tqm.png', 3)
key(0x0A)                      # zweiter Eintrag = Geraete-Manager (oberstes nach Arbeitsplatz)
key(0x0D)
check(w('WIN') == 54 and w8('QMN') == 1, 'Fenster beendet, Task-Manager bleibt vorn (%d, %d)' % (w('WIN'), w8('QMN')))
key(0x1B)
check(w('WIN') == 1, 'Esc: zurueck zum Arbeitsplatz (%d)' % w('WIN'))
key(ord('f'), 0x0100)
check(w('WIN') == 52, 'Apfel-F: Suchen (%d)' % w('WIN'))
print('ALLES OK' if twbase.ok else 'FEHLER')
