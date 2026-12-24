# 2.4.4: Apfel-Tab - Auswahlleiste der Fenster
from twbase import *
import twbase
X12 = 0x390000
v = lambda n: cpu.rd16(X12 + lbl[n])
cpu = boot(); settle()
def kinds(): return [cpu.rd16(ADDR + lbl['wrecs'] + i * 298) for i in range(w('NWIN'))]
dclick(30, 16); settle(); dclick(30, 52); settle(); dclick(30, 88); settle()
k0 = kinds(); print('Fenster', k0)
check(len(k0) == 3, 'drei Fenster offen')
A = 0x0100
# ohne gehaltene Taste (ein Tastendruck): das unterste Fenster kommt nach vorn - wie bisher
key(0x09, A)
check(kinds() == k0[1:] + k0[:1], 'Apfel-Tab kurz: unterstes Fenster nach vorn (%s)' % kinds())
# gehalten: Leiste steht, zweites Tab waehlt das naechste, Loslassen uebernimmt
k1 = kinds()
cpu.events += [(3, 300, 20, 0x09, A)] + [(0, 300, 20, 0, A)] * 60000
run(cpu, 2_500_000); print('in der Leiste: Ereignisse uebrig', len(cpu.events), hex(cpu.PBR))
render(cpu, 'tswi_0.png', 3)
check(v('SWS') == 0 and v('SWN') == 3, 'Leiste offen, erstes Fenster gewaehlt')
del cpu.events[:]
cpu.events += [(3, 300, 20, 0x09, A), (0, 300, 20, 0, A)]
settle(); settle()
check(kinds() == [k1[0], k1[2], k1[1]], 'zweimal Tab, dann los: das zweite Fenster kommt nach vorn (%s)' % kinds())
k2 = kinds()
cpu.events += [(3, 300, 20, 0x09, A), (0, 300, 20, 0, A), (3, 300, 20, 0x1B, A)]
settle(); settle()
check(kinds() == k2, 'Esc: nichts geaendert')
key(0x1B); key(0x1B); key(0x1B)
check(w('NWIN') == 0, 'alle Fenster zu')
key(0x09, A); check(w('NWIN') == 0, 'ohne Fenster: nichts')
print('ALLES OK' if twbase.ok else 'FEHLER')
