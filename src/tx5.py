# 2.1.48: Systemmonitor, Laufwerke (Torte), ScanDisk, Defragmentieren, Absturz-Dialog
from twbase import *
import twbase, t3
X5 = 0x320000
import re as _re
_X8N = set(_re.findall(r'^([A-Za-z_][A-Za-z0-9_]*):', open('drv8.inc').read() + open('scan8.inc').read(), _re.M))
def w6(n): return cpu.rd16((0x350000 if n in _X8N else X5) + lbl[n])   # 2.1.83: Laufwerke/ScanDisk in X8
cpu = boot(); settle()
def tools(n):
    g, n = {0:(0,0),1:(0,1),2:(1,0),3:(1,1),4:(0,2),5:(0,3),6:(1,2),7:(1,3),8:(1,4),9:(1,5),10:(0,4),11:(0,5),12:(1,6),13:(1,7),14:(1,8),15:(1,9)}[n]   # 2.1.85: Werkzeuge/Systemprogramme
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
tools(6)
check(w('WIN') == 30, 'Werkzeuge > Systemmonitor (WIN %d)' % w('WIN'))
check(w6('MOTOT') == 4096, 'Speicher gesamt %d KB' % w6('MOTOT'))
check(w6('MOBN') == 64, 'Baenke %d' % w6('MOBN'))
render(cpu, 'tx5_mon.png', 3)
click(2 + 176 + 10, 4 + 159 + 5)          # Laufwerk...
check(w('WIN') == 31, 'Laufwerk-Fenster (WIN %d)' % w('WIN'))
check(w6('LWN') >= 2, 'Laufwerke gefunden: %d' % w6('LWN'))
render(cpu, 'tx5_drv.png', 3)
key(0x15); check(w6('LWSEL') == 1, 'Pfeil rechts: naechstes Laufwerk')
render(cpu, 'tx5_drv2.png', 3)
key(0x08)
# ScanDisk
click((320 - 244) // 2 + 8 + 10, (186 - 172) // 2 + 172 - 20 + 5)
check(w('WIN') == 32, 'ScanDisk-Fenster (WIN %d)' % w('WIN'))
render(cpu, 'tx5_sd0.png', 3)
key(0x0D)
check(w6('SKST') == 2, 'ScanDisk fertig (%d)' % w6('SKST'))
render(cpu, 'tx5_sd1.png', 3)
key(0x1B)
click((320 - 244) // 2 + 86 + 10, (186 - 172) // 2 + 172 - 20 + 5)
check(w('WIN') == 32 and w6('SKM') == 2, 'Defrag-Fenster')
key(0x0D); key(ord('n')); (key(ord('s')) if cpu.rd16(0x390000 + lbl['DXASK2']) else None)                # 2.1.84: Sicherungsfrage
check(w6('SKST') == 2, 'Defrag fertig (%d)' % w6('SKST'))
render(cpu, 'tx5_df.png', 3)
key(0x1B); key(0x1B)
# echte ProDOS-Belegungstabelle (Block 2: Verzeichniskopf, Tabelle ab Block 6)
import t3
d = bytearray(1600 * 512)
d[2 * 512 + 4] = 0xF0 | 10; d[2 * 512 + 5:2 * 512 + 15] = b'SYSTEM.DISK'[:10]
d[2 * 512 + 0x27] = 6; d[2 * 512 + 0x29] = 1600 & 0xFF; d[2 * 512 + 0x2A] = 1600 >> 8
bm = bytearray(b'\xff' * 200)                 # alles frei ...
for b in list(range(0, 300)) + list(range(700, 760)):   # ... ausser 0..299 und 700..759
    bm[b // 8] &= ~(0x80 >> (b % 8))
d[6 * 512:6 * 512 + 200] = bm
t3.DISKS[1] = d
t3.VOLFREE[1] = 1600 - 360
tools(8)                                       # Werkzeuge > ScanDisk
check(w('WIN') == 32 and w6('SKEST') == 0, 'ScanDisk liest die echte Tabelle (geschaetzt=%d)' % w6('SKEST'))
check(w6('SKFR') == 1240, 'freie Bloecke laut Tabelle %d' % w6('SKFR'))
key(0x0D)
check(w6('SKST') == 2, 'ScanDisk fertig')
render(cpu, 'tx5_sd2.png', 3)
key(0x1B)
# Absturz-Dialog: Schalter im Systemmonitor, Taste C fuehrt vor
tools(6)
click(2 + 6 + 3, 4 + 162 + 4)
check(cpu.mem[ADDR + lbl['NPREF'] + 2040] == 1, 'Schalter: Abstuerze simulieren an')
key(ord('c'))
check(w('WIN') == 33, 'Dialog "Programm reagiert nicht" (WIN %d)' % w('WIN'))
render(cpu, 'tx5_cr.png', 3)
n = w('NWIN')
key(0x1B); check(w('NWIN') == n - 1 and w('WIN') == 30, 'Warten: Systemmonitor laeuft weiter')
key(ord('c')); key(0x0D)
check(w('NWIN') == n - 2, 'Beenden schliesst auch den Systemmonitor (NWIN %d)' % w('NWIN'))
# Minutentakt: mit Schalter irgendwann ein Dialog
print('ALLES OK' if twbase.ok else 'FEHLER')
