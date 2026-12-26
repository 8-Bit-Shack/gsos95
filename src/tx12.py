# dreizehnte Codebank X12 wird geladen, verschoben und ist erreichbar
from twbase import *
import twbase
X12 = 0x390000
cpu = boot(); settle()
ret = ADDR + lbl['code_end']
PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
a = X12 + lbl['xf_x12_ping']; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF
P0 = cpu.getP(); cpu.setP(P0 & ~0x30); cpu.A = 41
run(cpu, 100000, stop_at=ret)
check(cpu.A == 43, 'Bank X12: xf_x12_ping liefert %d' % cpu.A)
cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0)
s = bytes(cpu.mem[X12 + lbl['x12_ok']:X12 + lbl['x12_ok'] + 3])
check(s == b'\x02OK', 'Texte der Bank X12 geladen (%r)' % s)
# 2.4.12: vierzehnte Bank X13
X13 = 0x3A0000
PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
a = X13 + lbl['xf_x13_ping']; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF
P0 = cpu.getP(); cpu.setP(P0 & ~0x30); cpu.A = 41
run(cpu, 100000, stop_at=ret)
check(cpu.A == 44, 'Bank X13: xf_x13_ping liefert %d' % cpu.A)
cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0)
s = bytes(cpu.mem[X13 + lbl['x13_ok']:X13 + lbl['x13_ok'] + 3])
check(s == b'\x02OK', 'Texte der Bank X13 geladen (%r)' % s)
print('ALLES OK' if twbase.ok else 'FEHLER')
