#!/usr/bin/env python3
# 2.4.9: Hex-Betrachter (ui12.inc, Fensterart 72): Datei aus dem Explorer, Laufwerksbloecke
from twbase import *
import twbase, t3
cpu = boot(); settle()
X12 = 0x390000
def v(n): return cpu.rd16(X12 + lbl[n])
def v32(n): return cpu.rd16(X12 + lbl[n]) | cpu.rd16(X12 + lbl[n] + 2) << 16
def buf(n=None): return bytes(cpu.mem[X12 + lbl['CHVB']:X12 + lbl['CHVB'] + (v('CHVN') if n is None else n)])
def menu(g, n):
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
t3.FILES[':GSOS95:GSOS95'] = bytes((i * 13 + (i >> 8)) & 255 for i in range(1300))
dclick(30, 16); settle()
dclick(248, 52); settle(); settle()
click(248, 52)
menu(1, 10)
check(w('WIN') == 72, 'Hex-Betrachter offen (WIN %d)' % w('WIN'))
ln = v('CHVP'); path = bytes(cpu.mem[X12 + lbl['CHVP'] + 2:X12 + lbl['CHVP'] + 2 + ln]).decode()
print('Pfad', path, 'Groesse', v32('CHVS'), 'gelesen', v('CHVN'), 'Fehler', v('CHVE'))
render(cpu, 'thex_0.png', 3)
data = None
for k, d in t3.FILES.items():
    if k.upper().replace('/', ':').endswith(path.upper().split(':')[-1]): data = d
check(v('CHVF') == 1 and data is not None and v32('CHVS') == len(data), 'gewaehlte Datei uebernommen, Groesse stimmt')
if data is not None:
    check(buf() == data[:512], 'erster Block gleich der Datei')
    key(0x0A); check(v32('CHVO') == 128 if len(data) > 128 else v32('CHVO') == 0, 'Pfeil runter: naechste Seite (nur wenn es eine gibt)')
    key(0x0B); key(0x0B); check(v32('CHVO') == 0, 'Pfeil hoch: zurueck, nicht vor den Anfang')
    key(ord('e')); check(v32('CHVO') == ((len(data) - 1) & ~127 if data else 0), 'E: letzte Seite (%d)' % v32('CHVO'))
    o = v32('CHVO'); key(0x15); check(v32('CHVO') == o if o + 512 >= len(data) else v32('CHVO') == o + 512, 'Pfeil rechts: nicht hinter das Ende')
    if len(data) > 512:
        key(ord('a')); key(0x15)
        check(v32('CHVO') == 512 and buf() == data[512:1024], 'zweiter Block gleich der Datei')
# Laufwerk
t3.DISKS[1] = bytearray(bytes((i * 7 + (i >> 9)) & 255 for i in range(280 * 512))); t3.DEVINFO[1] = (0x0004, 280, 4)
key(ord('d'))
check(v('CHVM') == 1 and v('CHVD') == 1 and v('CHVE') == 0 and buf() == bytes(t3.DISKS[1][:512]), 'D: Laufwerk 1, Block 0')
key(0x15); key(0x15); key(0x0A)
check(v32('CHVO') == 1024 + 128 and cpu.rd16(X12 + lbl['hx_pdr'] + 12) == 2 and buf() == bytes(t3.DISKS[1][1024:1536]), 'Block 2, zweite Seite')
render(cpu, 'thex_1.png', 3)
key(ord('f')); check(v('CHVM') == 0 and v32('CHVO') == 0, 'F: zurueck zur Datei')
key(0x1B); check(w('WIN') != 72, 'Esc schliesst')
print('ALLES OK' if twbase.ok else 'FEHLER')
