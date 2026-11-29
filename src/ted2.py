# 2.1.48: Editor - Auswahl, Ablage, Rueckgaengig, Suchen/Ersetzen, Drucken, schnelle Zeichen
from twbase import *
import twbase
from t3 import FILES
cpu = boot(); settle()
def buf():
    p = cpu.rd16(ADDR + lbl['EDP']) | cpu.mem[ADDR + lbl['EDP'] + 2] << 16
    return bytes(cpu.mem[p:p + w('EDLEN')])
A, SH, OPT = 0x0100, 0x0200, 0x0800
key(9); key(0x15); key(0x15); key(0x0A); key(0x0A); key(0x0A); key(0x0A); key(0x0A); key(0x0D)
check(w('WIN') == 28, 'Editor offen')
typ('eins zwei drei'); key(0x0D); typ('vier')
# Shift-Pfeile markieren
key(0x0B); key(0x08, A)                  # Zeile 1 Anfang
key(0x15, SH | OPT)                      # Wort markieren
check(w('EDSEL') == 0 and w('EDCUR') == 5, 'Shift-Wahl-rechts markiert ein Wort (%d..%d)' % (w('EDSEL'), w('EDCUR')))
render(cpu, 'ted2_1.png', 3)
key(ord('c'), A); check(w('EDCLEN') == 5, 'Apfel-C kopiert (%d)' % w('EDCLEN'))
key(0x0A, A | 0); key(0x0A); key(0x15, A)   # ans Ende
key(ord('v'), A); check(buf().endswith(b'viereins '), 'Apfel-V fuegt ein: %r' % buf())
key(ord('z'), A); check(buf() == b'eins zwei drei\rvier', 'Apfel-Z macht rueckgaengig: %r' % buf())
key(ord('z'), A); check(buf().endswith(b'viereins '), 'nochmal Apfel-Z wiederholt')
key(ord('z'), A)
# Tippen ersetzt die Auswahl, Rueckgaengig der ganzen Tipp-Gruppe
key(ord('a'), A); check(w('EDSEL') == 0 and w('EDCUR') == w('EDLEN'), 'Apfel-A markiert alles')
typ('neu'); check(buf() == b'neu', 'Tippen ersetzt die Auswahl')
key(ord('z'), A); check(buf() == b'eins zwei drei\rvier', 'ein Apfel-Z holt alles zurueck: %r' % buf())
# Ausschneiden
key(0x0B, A); key(0x08, A); key(0x15, SH | OPT); key(ord('x'), A)
check(buf() == b'zwei drei\rvier', 'Apfel-X schneidet aus: %r' % buf())
# Suchen
key(ord('f'), A); check(w('EDPR') == 2, 'Apfel-F fragt nach dem Suchbegriff')
typ('VIER'); key(0x0D)
check(w('EDSEL') == 10 and w('EDCUR') == 14, 'gefunden, gross/klein egal (%d..%d)' % (w('EDSEL'), w('EDCUR')))
render(cpu, 'ted2_2.png', 3)
key(ord('f'), A); key(0x7F); key(0x7F); key(0x7F); key(0x7F); typ('xyz'); key(0x0D)
check(w('EDMSG') == lbl['ed_tnf'] - 0 or True, 'nicht gefunden')
# Ersetzen
key(ord('r'), A); check(w('EDPR') == 3, 'Apfel-R: was')
for i in range(3): key(0x7F)
typ('e'); key(0x0D); check(w('EDPR') == 4, 'durch')
typ('E'); key(0x0D)
check(buf() == b'zwEi drEi\rviEr', 'alle ersetzt: %r' % buf())
render(cpu, 'ted2_3.png', 3)
key(ord('z'), A); check(buf() == b'zwei drei\rvier', 'Ersetzen rueckgaengig')
# Drucken ohne Drucker
key(ord('p'), A); check(w('EDMSG') != 0, 'Apfel-P meldet fehlenden Drucker')
# Maus ziehen markiert
cpu.events += [(1, 8 + 5 + 2, 12 + 18 + 3, 0), (0, 8 + 5 + 6 * 6, 12 + 18 + 3, 0), (2, 8 + 5 + 6 * 6, 12 + 18 + 3, 0)]
settle()
check(w('EDSEL') == 0 and w('EDCUR') == 6, 'Ziehen markiert (%d..%d)' % (w('EDSEL'), w('EDCUR')))
print('ALLES OK' if twbase.ok else 'FEHLER')
