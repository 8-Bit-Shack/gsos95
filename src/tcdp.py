# 2.1.72: CD-Wiedergabe mit Laufwerken, die PLAY AUDIO MSF ($47) nicht annehmen
# (Ersatz $48 PLAY TRACK/INDEX, $45 PLAY AUDIO(10)) und Fehleranzeige
from twbase import *
import twbase, t3, cdsim
X3 = 0x200000
def x3(n): return cpu.rd16(X3 + lbl[n])
def x3s(n):
    a = X3 + lbl[n]; return bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]]).decode('latin-1')
cd = cdsim.CD('scsi2', 'MATSHITA', 'CD-ROM CR-8004')
cdsim.install(t3, {4: cd})
cpu = boot(); settle()
key(9); key(0x15); key(0x15); key(0x0A); key(0x0D)
check(w('WIN') == 23 and x3('CDOK') == 1, 'CD-Wiedergabe offen, Inhaltsverzeichnis gelesen')
check(x3s('CDNM') == 'MATSHITA CD-ROM CR-8004', 'Name mit Leerzeichen (%r)' % x3s('CDNM'))

ox, oy = 40, 8
def play(t):
    cd.state = 'none'; cd.played = None; cd.log.clear()
    click(ox + 12 + (t - 1) * 27 + 10, oy + 110 + 5)

# 1) $47 wird abgelehnt (beide Wege): $48 spielt
cd.reject = {('*', 0x47)}
play(2)
ops = [(n, c & 0xFF) for n, c, b in cd.log]
check((0x202E, 0x47) in ops and (0x202D, 0x47) in ops, '$47 erst mit DControl, dann DStatus versucht')
check(cd.played == ('48', 2, 4) and cd.state == 'play', 'Ersatz $48: Titel 2 bis 4 (%r)' % (cd.played,))
check(x3('CDST') == 1 and x3('CDPLE') == 0, 'spielt, keine Fehlermeldung')

# 2) $47 und $48 abgelehnt: $45 mit LBA
cd.reject = {('*', 0x47), ('*', 0x48)}
play(3)
lba = cdsim.fr(8, 0, 10) - 150; ln = cdsim.fr(15, 10, 40) - cdsim.fr(8, 0, 10)   # bis vor den Datentitel 5
check(cd.played == ('45', lba, ln), 'Ersatz $45: LBA %d, Laenge %d (%r)' % (lba, ln, cd.played))
check(x3('CDST') == 1, 'spielt')

# 3) $47 nur ueber DControl abgelehnt: DStatus reicht
cd.reject = {(0x202E, 0x47)}
play(1)
check(cd.state == 'play' and cd.played is None, '$47 ueber DStatus gespielt')

# 4) alles abgelehnt: Fehler in Zeile 1
cd.reject = {('*', 0x47), ('*', 0x48), ('*', 0x45)}
cd.sense = (5, 0x24, 0)
key(ord('s'))
play(2)
check(x3('CDST') == 0 and x3('CDPLE') == 0x27, 'nicht gespielt, Fehler $27 gemerkt (%d/%x)' % (x3('CDST'), x3('CDPLE')))
s = x3s('CDPLT')
check(s == 'Error $0027 on $47, Sense 05/24/00' or s == 'Fehler $0027 bei $47, Sense 05/24/00', 'Fehlertext: %r' % s)
check(x3('CDL0P') == lbl['CDPLT'], 'Zeile 1 zeigt den Fehler')
render(cpu, 'tcdp_err.png', 3)

# 5) danach wieder normal: Fehler weg
cd.reject = set()
play(2)
check(cd.state == 'play' and x3('CDPLE') == 0 and x3('CDL0P') != lbl['CDPLT'], 'normales Laufwerk: spielt, Fehler weg')
print('ALLES OK' if twbase.ok else 'FEHLER')
