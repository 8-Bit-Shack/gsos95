# 2.1.85: Programme > Systemprogramme passt auf den Schirm, Task-Manager per Klick und Tasten
from twbase import *
import twbase
cpu = boot(); settle()
key(9); key(0x15)                       # Startmenue, Programme
render(cpu, 'tmenu0.png', 3)
key(0x0A)                               # Zeile 1: Systemprogramme
key(0x15)                               # aufklappen
check(w('S2G') == 2 and w('S2N') == 13, 'Systemprogramme: 13 (2.4.12: Hardwaretest), vorher 12 Eintraege (S2N %d)' % w('S2N'))
check(w('S2Y') >= 0 and w('S2Y') + w('S2HT') <= 186, 'Gruppe ganz auf dem Schirm (Y %d, H %d)' % (w('S2Y'), w('S2HT')))
render(cpu, 'tmenu1.png', 3)
# Task-Manager (Zeile 9) anklicken
y = w('S2Y') + 2 + 9 * 12 + 6
x = lbl['S2X'] if 'S2X' in lbl else 0
click(300, y)
render(cpu, 'tmenu2.png', 3)
check(w('S2G') == 0 and cpu.rd16(cpu.D + 0xB2) == 0, 'Menue nach dem Klick zu')
check(w('NWIN') >= 1, 'Task-Manager offen (WIN %d)' % w('WIN'))
# Werkzeuge: 7 Eintraege (2.4.10: Stoppuhr)
key(9); key(0x15); key(0x15)
check(w('S2G') == 1 and w('S2N') == 13, 'Werkzeuge: 13 Eintraege (2.4.12: Weltzeit, Adressbuch, Umrechner, Aufgaben, Klavier, Uhr)')
key(0x1B); key(0x1B); key(0x1B)
print('ALLES OK' if twbase.ok else 'FEHLER')
