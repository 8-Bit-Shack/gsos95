#!/usr/bin/env python3
# 2.4.12: Hardwaretest (Art 92, Bank X13)
from twbase import *
import twbase, t3
t3.DEVS[3] = ('.TESTDISK', 'PRUEF'); t3.DEVINFO[3] = (0x0080, 280, 4); t3.FS[':PRUEF'] = []
t3.DISKS[3] = bytearray(280 * 512)
t3.BADREAD = lambda d, b: d == 3 and b == 96      # (der Nachbau prueft nur den ersten Block einer Anfrage)
cpu = boot(); settle()
X13 = 0x3A0000
def v(n, i=0): return cpu.rd16(X13 + lbl[n] + 2 * i)
def wv(n, val, i=0): cpu.wr16(X13 + lbl[n] + 2 * i, val)
def menu(g, n):
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
menu(1, 12); settle()
check(w('WIN') == 92 and v('HWPG') == 0, 'Start > Systemprogramme > Hardwaretest')
render(cpu, 'tneu8_0.png', 3)
# 1 Bildschirm: Farbbalken, Gitter, fuenf Flaechen - jede Taste weiter
desk = bytes(cpu.mem[0xE12000:0xE19D00])
cpu.events.append((3, 300, 20, ord('1'), 0)); run(cpu, 4_000_000)
scr = cpu.mem[0xE12000:0xE19D00]
cols = [scr[100 * 160 + 10 * k + 5] & 15 for k in range(16)]
check(cols == list(range(16)), 'Farbbalken: sechzehn Farben nebeneinander (%s)' % cols)
render(cpu, 'tneu8_1.png', 3)
pal0 = bytes(cpu.mem[0xE19E00:0xE19E20])
cpu.events.append((3, 300, 20, 0x20, 0)); run(cpu, 4_000_000)
gray = [cpu.mem[0xE19E00 + 2 * i] | cpu.mem[0xE19E01 + 2 * i] << 8 for i in range(16)]
check(gray == [i * 0x111 for i in range(16)], 'Graustufen: Palette als Grautreppe')
cpu.events.append((3, 300, 20, 0x20, 0)); run(cpu, 4_000_000)
check(bytes(cpu.mem[0xE19E00:0xE19E20]) == pal0, 'danach die alte Palette')
scr = cpu.mem[0xE12000:0xE19D00]
check(scr[0] >> 4 == 15 and scr[50 * 160 + 5] == 0 and scr[20 * 160 + 5] == 0xFF, 'Gitter: weisse Linien auf Schwarz')
render(cpu, 'tneu8_2.png', 3)
b34 = cpu.mem[0xE0C034]
cpu.events.append((3, 300, 20, 0x20, 0))
for i in range(12):
    run(cpu, 4_000_000)
    if all(b == 0xFF for b in cpu.mem[0xE12000:0xE19D00:97]): break
check(all(b == 0xFF for b in cpu.mem[0xE12000:0xE19D00:97]) and cpu.mem[0xE0C034] == b34, 'Rahmenfarben laufen durch (Rahmen danach wie vorher), dann Weiss')
cpu.events.append((3, 300, 20, 0x1B, 0)); settle(); settle()
check(bytes(cpu.mem[0xE12000:0xE19D00]) == desk and w('WIN') == 92, 'Esc: Schreibtisch wieder da')
# 2 Speicher: (zwei Baenke - der Rest waere im Test zu langsam)
key(ord('2')); wv('HWN', 0)
check(v('HWPG') == 2, 'Taste 2: Speichertest')
for i in range(3):
    settle()
    if v('HWN') >= 2: break
n = v('HWN'); print('Baenke', n, 'Fehler', v('HWERR'), 'Zustand', v('HWRUN'))
check(n >= 1 and v('HWERR') == 0, 'Baenke geprueft, kein Fehler (%d)' % n)
render(cpu, 'tneu8_3.png', 3)
key(0x1B); check(v('HWPG') == 0 and v('HWRUN') == 0 and w('WIN') == 92, 'Esc: zurueck zur Auswahl, Test beendet')
# 3 Eingabe
key(ord('3')); key(ord('x')); check(v('HWPG') == 3 and v('HWKEY') == 0x78, 'Taste 3: Eingabe zeigt den Tastencode')
render(cpu, 'tneu8_4.png', 3)
key(0x1B); check(v('HWPG') == 0, 'Esc: zurueck')
# 5 Chips und ROM
for i in range(0x20000): cpu.mem[0xFE0000 + i] = (i * 7) & 0xFF      # ein "ROM" zum Summieren
cpu.mem[0xFFFB59] = 1
key(ord('5'))
check(v('HWPG') == 5 and v('HWROM') == 1, 'Taste 5: ROM-Version aus $FF:FB59 (%d)' % v('HWROM'))
want = sum(cpu.mem[0xFE0000 + i] | cpu.mem[0xFE0001 + i] << 8 for i in range(0, 0x20000, 2)) & 0xFFFF
check(v('HWSUM') == want, 'Summe ueber beide ROM-Baenke (%d)' % v('HWSUM'))
print('MHz*10', v('HWMHZ'), 'VGC', v('HWVGC'), 'STCB', cpu.rd16(0x380000 + lbl['STCB']))
check(v('HWMHZ') > 0 and v('HWMHZ2') > 0, 'Takt schnell und langsam gemessen (%d, %d)' % (v('HWMHZ'), v('HWMHZ2')))
render(cpu, 'tneu8_6.png', 3)
key(ord('b')); key(ord('t')); check(v('HWTN') >= 1, 'B: Lautsprecher, T: Tonleiter beginnt')
for i in range(20):
    cpu.tickofs = getattr(cpu, 'tickofs', 0) + 13; settle()
    if v('HWTN') == 0: break
check(v('HWTN') == 0, 'Tonleiter laeuft durch und endet')
key(ord('k')); print('Klang-RAM Fehler', v('HWDE'))
check(v('HWDE') not in (0xFFFF, 0xFFFE), 'K: Klang-RAM geprueft (Fehler %d - der Nachbau hat kein Klang-RAM)' % v('HWDE'))
key(0x1B); check(v('HWPG') == 0, 'Esc: zurueck')
# 4 Laufwerk
key(ord('4')); check(v('HWPG') == 4 and v('HWDV') == 1 and (v('HWTOT') or v('HWTOT', 1)), 'Taste 4: Geraet 1 mit Groesse')
key(ord('+')); key(ord('+')); check(v('HWDV') == 3 and v('HWTOT') == 280, 'zweimal +: Geraet 3, 280 Bloecke')
d3 = bytes(t3.DISKS[3])
key(0x0D)
for i in range(40):
    if v('HWRUN') == 2: break
    settle()
check(v('HWRUN') == 2 and v('HWBL') == 280 and v('HWERR') == 1, 'alle 280 Bloecke gelesen, ein Lesefehler gezaehlt (Block %d, Fehler %d)' % (v('HWBL'), v('HWERR')))
check(bytes(t3.DISKS[3]) == d3, 'nichts geschrieben')
render(cpu, 'tneu8_5.png', 3)
key(ord('+')); check(v('HWDV') == 4 and v('HWTOT') == 0, 'Geraet 4 gibt es nicht')
key(0x1B); key(0x1B); settle(); check(w('NWIN') == 0, 'Esc, Esc schliesst')
print('ALLES OK' if twbase.ok else 'FEHLER')
