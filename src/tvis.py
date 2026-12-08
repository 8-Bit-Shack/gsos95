# 2.1.87: Anzeige pruefen - Selbsttest-Zeilen, Netzwerksymbol, Diskettensymbole im Baum
from twbase import *
import twbase, t3
from emu import render
X5 = 0x320000
cpu = boot(); settle()
def far(name, bank):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = bank + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 400_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0); settle()
def px(x, y): return cpu.mem[0xE12000 + y * 160 + x // 2] >> (0 if x & 1 else 4) & 15
dclick(20, 30); idle()                  # Arbeitsplatz
render(cpu, '/tmp/vis_tree.png', 3)
# Baum: erste Laufwerkszeile ist :SYSTEM.DISK (3,5-Zoll-Diskette) -> weisses Etikett im Symbol
ok = any(px(x, y) == 15 for x in range(0, 120) for y in range(40, 70))
check(ok, 'Baum zeichnet Pixel')
far('xf_st_open', X5)
render(cpu, '/tmp/vis_st.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
C = ' 1234567890abteN.W'
for y in range(187, 199):
    print(''.join('#' if px(x, y) == 0 else ('o' if px(x, y) == 1 else ('t' if px(x, y) == 12 else ('.' if px(x, y) == 14 else ('W' if px(x, y) == 15 else '?')))) for x in range(254, 300)))
