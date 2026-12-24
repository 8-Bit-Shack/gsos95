# 2.4.8: Ausblenden beim Beenden: Paletten dunkler bis schwarz, danach wieder da, Bild schwarz
from twbase import *
X12 = 0x390000
cpu = boot(); settle()
pal0 = bytes(cpu.mem[0xE19E00:0xE1A000])
seen = []
def far(name, B):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = B + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    for k in range(400):
        if run(cpu, 20_000, stop_at=ret): break
        seen.append(sum(cpu.mem[0xE19E00:0xE19E20]))
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0)
far('xf_ui_fade', X12)
print('Helligkeit', seen[0], min(seen), len(seen))
check(min(seen) == 0 and seen[0] > 0 and all(seen[i] >= seen[i + 1] or seen[i + 1] == seen[0] or seen[i] == 0 for i in range(len(seen) - 1)), 'Palette 0 wird stufenweise dunkler bis schwarz')
check(bytes(cpu.mem[0xE19E00:0xE1A000]) == pal0, 'danach sind alle Paletten wieder da')
check(not any(cpu.mem[0xE12000:0xE12000 + 32000]), 'Bild ist schwarz')
