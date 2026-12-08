# 2.1.80: Geraete-Manager fasst leere Firmware-Laufwerke (z. B. CFFA-Plaetze) zusammen
from twbase import *
import twbase, t3
X7 = 0x340000
for d in (4, 5, 6):
    t3.DEVS[d] = ('.DEV%d' % d, None); t3.DEVINFO[d] = (0x0080, 0, 0x0002)
t3.DEVS[7] = ('.DEV11', 'GSHARDDRIVE2'); t3.DEVINFO[7] = (0x0080, 65535, 0x0002); t3.FS[':GSHARDDRIVE2'] = []
cpu = boot(); settle()
key(9); key(0x15); key(0x0A); key(0x15)
for i in range(6): key(0x0A)
key(0x0D)
out = []
for i in range(cpu.rd16(X7 + lbl['DMN'])):
    a = X7 + lbl['DMLN'] + i * 56
    out.append(bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]]).decode('latin-1'))
for l in out[-6:]: print('   |' + l)
check(not any('DEV4' in l or 'DEV5 ' in l for l in out), 'leere Firmware-Laufwerke ohne eigene Zeile')
check(any('+ 3 leere Laufwerkspl' in l for l in out), 'eine Zeile "+ 3 leere Laufwerksplaetze"')
check(any('DEV11' in l and 'GSHARD' in l for l in out), 'Laufwerk mit Datentraeger bleibt')
print('ALLES OK' if twbase.ok else 'FEHLER')
