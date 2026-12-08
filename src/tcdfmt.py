# 2.1.82: Unlesbare CD in einem Laufwerk, dessen Treiber nicht die Kennung $0007 meldet
# (z. B. der CD-Treiber von System 6.0.4): nie das Formatieren anbieten
from twbase import *
import twbase, t3, cdsim
cd = cdsim.CD('scsi2', 'MATSHITA', 'CD-ROM CR-8004')
cdsim.install(t3, {4: cd})
t3.DEVINFO[4] = (0x0004 | 0x0080, 0, 5)        # meldet sich als SCSI-Festplatte
cd.disc = False; cd.state = 'none'
cpu = boot(); settle()
def jsl(name, bank=0x050000):
    PBR, PC, DBR = cpu.PBR, cpu.PC, cpu.DBR
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    cpu.PBR = (bank + lbl[name]) >> 16; cpu.PC = (bank + lbl[name]) & 0xFFFF; cpu.DBR = ADDR >> 16
    run(cpu, 80_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR = PBR, PC, DBR
jsl('xf_dpoll')                                 # Anfangszustand merken
cd.disc = True                                  # CD einlegen, GS/OS kann sie nicht lesen
jsl('xf_dpoll'); settle(); jsl('xf_win_redraw') if 'xf_win_redraw' in lbl else None; settle()
print('WIN', w('WIN'), 'Meldung', cpu.rd16(cpu.D + 0x4A))
render(cpu, 'tcdfmt.png', 3)
check(w('WIN') == 9 and cpu.rd16(cpu.D + 0x4A) == 27, 'Meldung "Daten-CD nicht lesbar" statt Formatieren')
print('ALLES OK' if twbase.ok else 'FEHLER')
