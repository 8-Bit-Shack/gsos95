# zwoelfte Codebank X11 wird geladen, verschoben und ist erreichbar
from twbase import *
import twbase
X11 = 0x380000
cpu = boot(); settle()
ret = ADDR + lbl['code_end']
PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
a = X11 + lbl['xf_x11_ping']; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF
P0 = cpu.getP(); cpu.setP(P0 & ~0x30); cpu.A = 41
run(cpu, 100000, stop_at=ret)
check(cpu.A == 42, 'Bank X11: xf_x11_ping liefert %d' % cpu.A)
cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0)
s = bytes(cpu.mem[X11 + lbl['x11_ok']:X11 + lbl['x11_ok'] + 3])
check(s == b'\x02OK', 'Texte der Bank X11 geladen (%r)' % s)
print('ALLES OK' if twbase.ok else 'FEHLER')
