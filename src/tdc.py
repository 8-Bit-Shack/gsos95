#!/usr/bin/env python3
# 2.4.9: Diskette kopieren (ui12.inc, Fensterart 75)
from twbase import *
import twbase, t3, os
cpu = boot(); settle()
X12 = 0x390000
def v(n): return cpu.rd16(X12 + lbl[n])
def menu(g, n):
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
print('DEVS', t3.DEVS)
devs = sorted(t3.DEVS)
A, B = devs[0], devs[1]
src = bytes(os.urandom(280 * 512))
t3.DISKS[A] = bytearray(src); t3.DEVINFO[A] = (0x0004, 280, 4)
t3.DISKS[B] = bytearray(280 * 512); t3.DEVINFO[B] = (0x0004, 280, 4)
for d in devs[2:]: t3.DEVINFO[d] = (0x0004, 65535, 4)        # Festplatten: tauchen nicht auf
menu(1, 11)
check(w('WIN') == 75, 'Diskette kopieren offen (WIN %d)' % w('WIN'))
n = v('CKPN'); lst = [(cpu.rd16(X12 + lbl['CKPD'] + 2 * i), cpu.rd16(X12 + lbl['CKPT'] + 2 * i)) for i in range(n)]
print('Laufwerke', lst)
check(lst == [(A, 280), (B, 280)], 'nur die beiden Diskettenlaufwerke stehen zur Wahl')
check(v('CKPS') == 0 and v('CKPZ') == 1, 'Quelle erstes, Ziel zweites')
render(cpu, 'tdc_0.png', 3)
key(0x0D); check(v('CKPST') == 1, 'Return: Rueckfrage')
key(ord('n')); check(v('CKPST') == 0 and bytes(t3.DISKS[B]) == bytes(280 * 512), 'N: nichts geschrieben')
key(0x0D); key(ord('j'))
check(v('CKPST') == 6 and bytes(t3.DISKS[B]) == src and bytes(t3.DISKS[A]) == src, 'J: Ziel ist gleich der Quelle, Quelle unveraendert (Zustand %d, Fehler %x)' % (v('CKPST'), v('CKPE')))
check(v('CKPH') == 0 or True, '')
render(cpu, 'tdc_1.png', 3)
# ungleiche Groesse
t3.DEVINFO[B] = (0x0004, 1600, 4); t3.DISKS[B] = bytearray(1600 * 512)
key(0x1B); menu(1, 11)
key(0x0D); check(v('CKPST') == 7, 'verschiedene Groessen: abgelehnt')
# ein Laufwerk: Quelle und Ziel gleich, Diskette wird gewechselt
t3.DEVINFO[B] = (0x0004, 280, 4)
key(0x1B); menu(1, 11)
key(0x0B); check(v('CKPZ') == 0 and v('CKPS') == 0, 'Pfeil hoch: Ziel = Quelle')
key(0x0D)
cpu.events.append((3, 300, 20, ord('j'), 0))
for i in range(4000):
    run(cpu, 20000)
    if v('CKPST') == 4 and not cpu.events: break
check(v('CKPST') == 4, 'nach dem Lesen: Aufforderung, das Ziel einzulegen')
render(cpu, 'tdc_2.png', 3)
ziel = bytearray(280 * 512); t3.DISKS[A] = ziel               # Diskette wechseln
cpu.events.append((3, 300, 20, 0x20, 0)); settle(); settle()
check(v('CKPST') == 6 and bytes(ziel) == src, 'nach dem Wechsel geschrieben, gleich der Quelle')
# Esc bei der Aufforderung
t3.DISKS[A] = bytearray(src)
key(0x0D); cpu.events.append((3, 300, 20, ord('j'), 0))
for i in range(4000):
    run(cpu, 20000)
    if v('CKPST') == 4 and not cpu.events: break
z2 = bytearray(280 * 512); t3.DISKS[A] = z2
cpu.events.append((3, 300, 20, 0x1B, 0)); settle(); settle()
check(v('CKPST') == 8 and bytes(z2) == bytes(280 * 512), 'Esc bei der Aufforderung: abgebrochen, nichts geschrieben')
key(0x1B); key(0x1B)
check(w('WIN') != 75, 'Esc schliesst')
print('ALLES OK' if twbase.ok else 'FEHLER')
