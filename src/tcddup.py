# 2.1.80: CD-Laufwerk unter zwei Geraetenummern (CD300 auf mehreren LUNs) nur einmal
# im Arbeitsplatz; kleine Symbole im Ordnerbaum
from twbase import *
import twbase, t3, cdsim
cd = cdsim.CD('scsi2', 'MATSHITA', 'CD-ROM CR-8004')
cdsim.install(t3, {4: cd, 5: cd})
t3.DEVS[4] = ('.SCSI.CD4', 'DATENCD'); t3.DEVS[5] = ('.SCSI.CD5', 'DATENCD')
t3.FS[':DATENCD'] = [('LIESMICH', 0x04)]
t3.DEVS[8] = ('.ASRAMDISK', 'RAM'); t3.DEVINFO[8] = (0x0080, 65535, 0x000E); t3.FS[':RAM'] = []
t3.DEVS[6] = ('.SCSI6', 'MODULES'); t3.DEVS[7] = ('.SCSI7', 'Modules'); t3.FS[':MODULES'] = [('A.MOD', 0x04)]   # 2.4.10: gleicher Name zweimal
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
check(sum(1 for t_, n, k in e if n.upper() == 'MODULES') == 1, 'gleichnamiger Datentraeger nur einmal')
settle(); settle()
check(cpu.rd16(0x390000 + lbl['VDF']) == 2 and cpu.rd16(0x390000 + lbl['BLON']) != 0, 'Hinweis als Blase (VDF %d)' % cpu.rd16(0x390000 + lbl['VDF']))
render(cpu, 'tcddup0.png', 3)
cpu.tickofs = getattr(cpu, 'tickofs', 0) + 1200; settle(); settle()
print('Blase danach', cpu.rd16(0x390000 + lbl['BLON']))
check(any(n == 'RAM' and k == 4 for t, n, k in e), 'RAM-Laufwerk')
render(cpu, 'tcddup.png', 3)
# 2.4.10: das geoeffnete RAM-Laufwerk behaelt im Baum sein Symbol (Art 4 in Bit 4-6)
def rows():
    n = cpu.rd16(ADDR + lbl['TRCNT']); b = ADDR + lbl['treebuf']
    return [(cpu.mem[b + i * 18], cpu.mem[b + i * 18 + 1]) for i in range(n)]
i = [n for t_, n, k in e].index('RAM')
key(0x15)
for _ in range(i): key(0x0A)
for _ in range(i): key(0x15)
r0 = rows()
key(13); settle(); settle()
r1 = rows(); print(r0, r1)
check(any(d == 1 and f & 1 and (f >> 4) & 7 == 4 for d, f in r1), 'RAM-Laufwerk geoeffnet: Symbol bleibt')
check(sum(1 for d, f in r1 if (f >> 4) & 7 == 4) == 1, 'und nur dieses eine')
render(cpu, 'tcddup2.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
