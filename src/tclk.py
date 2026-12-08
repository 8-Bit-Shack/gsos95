# 2.1.86: Datum/Uhrzeit > "Uhr per Netz": beim Start ueber das Netz stellen
from twbase import *
import twbase
from marisim import Marinetti
mari = Marinetti(net)
cpu = boot(); cpu.mari = mari
settle()
click(101, 193); typ('frogfind.com'); key(0x0D)        # einmal Netz benutzen: Karte waehlen
check(w('NCARD') == 4, 'Marinetti gewaehlt')
key(0x1B)
click(300, 193)                                        # Uhr: Kalender
check(w('WIN') != 0, 'Datum/Uhrzeit offen (WIN %d)' % w('WIN'))
key(ord('n'))
check(cpu.mem[ADDR + lbl['NPREF'] + 2003] & 1 == 1, 'N: Uhr per Netz an')
render(cpu, 'tclk_0.png', 3)
key(0x1B)
# Start nachstellen: Zeitabgleich zuruecksetzen, Einstieg aufrufen
setw('NTPDONE', 0); n0 = len(twbase.TIMEQ); cpu.timeset = None
X4 = 0x300000
PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
ret = ADDR + lbl['code_end']
cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
a = X4 + lbl['xf_cal_boot']; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
run(cpu, 200_000_000, stop_at=ret)
cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0); settle()
check(w('NTPDONE') == 1 and cpu.timeset is not None and len(twbase.TIMEQ) > n0, 'beim Start: Uhr per Netz gestellt (%r)' % (cpu.timeset,))
key(ord('n')) if False else None
print('ALLES OK' if twbase.ok else 'FEHLER')
