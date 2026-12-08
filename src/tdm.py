# 2.1.76: Geraete-Manager (Startmenue > Programme > Zubehoer > Geraete-Manager)
from twbase import *
import twbase, t3, cdsim
X7 = 0x340000
def w7(n): return cpu.rd16(X7 + lbl[n])
cd = cdsim.CD('scsi2', 'MATSHITA', 'CD-ROM CR-8004')
cdsim.install(t3, {4: cd})
cpu = boot(); settle()
for o, v in ((1, 0x20), (3, 0x00), (5, 0x03), (7, 0x00), (0xFB, 0x02)):   # SCSI-Karte in Steckplatz 7
    cpu.mem[0xE0C700 + o] = v
cpu.mem[0xC02D] = 0x80; cpu.mem[0xE0C02D] = 0x80
def lines():
    out = []
    for i in range(w7('DMN')):
        a = X7 + lbl['DMLN'] + i * 56
        out.append(bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]]).decode('latin-1'))
    return out
key(9); key(0x15); key(0x0A); key(0x15)
for i in range(6): key(0x0A)
key(0x0D)
check(w('WIN') == 51, 'Geraete-Manager offen (WIN %d)' % w('WIN'))
L = lines()
for l in L: print('   |' + repr(l))
print(bytes(cpu.mem[0x200000+lbl['CDIQ']:0x200000+lbl['CDIQ']+30]))
check(any('7: SCSI' in l for l in L), 'Steckplatz 7: SCSI-Karte')
check(any('CD-ROM' in l and 'Platz' in l for l in L) or any('CD-ROM' in l and 'slot' in l for l in L), 'CD-ROM-Geraet mit Steckplatz')
check(any(l.strip() == 'MATSHITA CD-ROM CR-8004' for l in L), 'INQUIRY-Kennung des Laufwerks')
render(cpu, 'tdm.png', 3)
key(0x0A); key(0x0A)
check(w7('DMTOP') in (0, 1, 2), 'blaettern')
key(0x1B)
check(w('WIN') != 51, 'Esc schliesst')
print('ALLES OK' if twbase.ok else 'FEHLER')
