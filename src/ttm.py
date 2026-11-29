# 2.1.58: Termine und Wecker (Fensterart 39), Erinnerung (40)
from twbase import *
import twbase
from t3 import FILES
X6 = 0x330000
def w7(n): return cpu.rd16(X6 + lbl[n])
def s7(n, v): cpu.wr16(X6 + lbl[n], v)
def tick():
    cpu.wr16(0x800 + 0xCC, 99); cpu.wr16(0x800 + 0xC8, 0x7F)
    from emu import run
    for i in range(40):
        run(cpu, 200_000)
        if cpu.rd16(0x800 + 0xCC) != 99: break
    settle(); settle()
cpu = boot(); settle()
key(9); key(0x15); key(0x15)
for i in range(11): key(0x0A)
key(0x0D)
check(w('WIN') == 39, 'Start > Programme > Werkzeuge > Termine & Wecker (WIN %d)' % w('WIN'))
typ('15.11. 9:42 Zahnarzt'); key(0x0D)
typ('15.11. Geburtstag Oma'); key(0x0D)
typ('16.11. 9:42 morgen')
key(0x17)                       # Strg-W: Wecker an
key(0x15); key(0x15)            # +2 Stunden: 09:00
for i in range(8): key(0x0B)    # +40 Minuten: 09:40
key(0x0B)                       # 09:45
key(0x0A)                       # 09:40
key(0x0A)                       # 09:35 ... zurueck auf 09:42 geht nicht in 5er-Schritten
check(w7('QTMAON') == 1 and w7('QTMAL') == 9 * 60 + 35, 'Wecker an, 09:35 (%d)' % w7('QTMAL'))
render(cpu, 'ttm_1.png', 3)
key(0x1B)
f = FILES.get(':SYSTEM.DISK:SYSTEM:GSOS95.TERMINE')
check(f == b'15.11. 9:42 Zahnarzt\r15.11. Geburtstag Oma\r16.11. 9:42 morgen', 'Termine gespeichert')
check(FILES.get(':SYSTEM.DISK:SYSTEM:GSOS95.WECKER') == bytes([0x3F, 0x02, 1, 0]), 'Wecker gespeichert')
tick()
check(w7('QTMNOW') == 9 * 60 + 42 and w7('QTMDAY') == 11 * 32 + 15, 'Uhr: 15.11. 09:42')
check(w('WIN') == 40 and bytes(cpu.mem[X6 + lbl['QTRTX'] + 1:X6 + lbl['QTRTX'] + 1 + cpu.mem[X6 + lbl['QTRTX']]]) in (b'15.11. 9:42 Zahnarzt', b'15.11. Geburtstag Oma'), 'Erinnerung an heutigen Termin')
render(cpu, 'ttm_2.png', 3)
key(ord(' '))
check(w('NWIN') == 0, 'Taste schliesst die Erinnerung')
tick()
check(w('WIN') == 40 and cpu.mem[X6 + lbl['QTRTX']] == 20, 'zur Uhrzeit: wieder Zahnarzt, ganztaegig nicht nochmal')
key(ord(' '))
s7('QTMAL', 9 * 60 + 42); tick()
print(w('WIN'), w7('QTRN'), bytes(cpu.mem[X6 + lbl['QTRTX']:X6 + lbl['QTRTX'] + 120]))
check(w('WIN') == 40 and w7('QTRN') == 2 and bytes(cpu.mem[X6 + lbl['QTRTX'] + 1:X6 + lbl['QTRTX'] + 13]) == b'Wecker 09:42', 'Wecker klingelt (und der Termin darunter)')
render(cpu, 'ttm_3.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
