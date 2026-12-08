# 2.1.80: CD-Laufwerk unter zwei Geraetenummern (CD300 auf mehreren LUNs) nur einmal
# im Arbeitsplatz; kleine Symbole im Ordnerbaum
from twbase import *
import twbase, t3, cdsim
cd = cdsim.CD('scsi2', 'MATSHITA', 'CD-ROM CR-8004')
cdsim.install(t3, {4: cd, 5: cd})
t3.DEVS[4] = ('.SCSI.CD4', 'DATENCD'); t3.DEVS[5] = ('.SCSI.CD5', 'DATENCD')
t3.FS[':DATENCD'] = [('LIESMICH', 0x04)]
t3.DEVS[6] = ('.ASRAMDISK', 'RAM'); t3.DEVINFO[6] = (0x0080, 65535, 0x000E); t3.FS[':RAM'] = []
cpu = boot(); settle()
VC = ADDR + lbl['volcache']
def ents():
    out = []
    for i in range(16):
        a = VC + i * 48
        t = cpu.rd16(a)
        if t & 0xFF00 != 0x0100: break
        out.append((t, bytes(cpu.mem[a + 3:a + 3 + cpu.mem[a + 2]]).decode('latin-1'), cpu.rd16(a + 38)))
    return out
dclick(28, 14); settle()
e = ents(); print(e)
check(sum(1 for t, n, k in e if n == 'DATENCD') == 1, 'Daten-CD nur einmal')
check(any(n == 'RAM' and k == 4 for t, n, k in e), 'RAM-Laufwerk')
render(cpu, 'tcddup.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
