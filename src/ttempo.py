# 2.1.81: Tempo pro Programm (*:SYSTEM:GSOS95.TEMPO) und Zuruecknehmen beim naechsten Start
from twbase import *
import twbase, t3
X8 = 0x350000
t3.FILES[':SYSTEM.DISK:SYSTEM:GSOS95.TEMPO'] = b'; Tempo pro Programm\rANDERES=7\rspiel.sys16=2,8\r'
t3.FS.setdefault(':SYSTEM.DISK:SYSTEM', []).append(('GSOS95.TEMPO', 4))
class AS:
    def __init__(s, core): s.core = core; s.cs = 1; s.cmd = []; s.ptr = None; s.rx = 0; s.speed = []
    def hook(s, cpu):
        ord_rd, ord_wr = cpu.rd, cpu.wr
        def rd(a):
            a &= 0xFFFFFF
            if 0xE20000 <= a <= 0xE2000F:
                r = a & 0xF
                return {0x0A: 1, 0x0C: s.core, 0x08: 1, 0x04: s.rx}.get(r, 0)
            return ord_rd(a)
        def wr(a, v):
            a &= 0xFFFFFF
            if 0xE20000 <= a <= 0xE2000F:
                r = a & 0xF
                if r == 0x06:
                    s.cs = v
                    if v == 0: s.cmd = []; s.ptr = None
                elif r == 0x00 and s.cs == 0:
                    s.cmd.append(v)
                    if len(s.cmd) == 4 and s.cmd[0] == 3: s.ptr = 0
                elif r == 0x02 and s.cs == 0 and s.ptr is not None:
                    s.rx = {0: 0x07, 1: 254}.get(s.ptr, 0xFF); s.ptr += 1
                return
            if a == 0xE50000: s.speed.append(v & 0xFF); return
            ord_wr(a, v)
        cpu.rd, cpu.wr = rd, wr
card = AS(27)
cpu = twbase.boot(); card.hook(cpu); settle()
def jsl(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    cpu.PBR = (X8 + lbl[name]) >> 16; cpu.PC = (X8 + lbl[name]) & 0xFFFF; cpu.DBR = ADDR >> 16
    run(cpu, 50_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
LB = ADDR + lbl['launchbuf']
p = b':SYSTEM.DISK:SPIELE:SPIEL.SYS16'
cpu.wr16(LB, len(p)); cpu.mem[LB + 2:LB + 2 + len(p)] = p
card.speed = []
jsl('xf_tp_launch')
P7 = ADDR + lbl['NPREF'] + 2047
print('Tempo', card.speed, hex(cpu.mem[P7]))
check(card.speed[-1:] == [239], 'SPIEL.SYS16: 2,8 MHz (Stufe 239)')
check(cpu.mem[P7] & 0x80, 'Merker: beim naechsten Start zuruecknehmen')
p = b':SYSTEM.DISK:FINDER'
cpu.wr16(LB, len(p)); cpu.mem[LB + 2:LB + 2 + len(p)] = p
card.speed = []
jsl('xf_tp_launch')
check(card.speed == [], 'anderes Programm: Tempo bleibt')
# naechster Start von GS/OS95
card2 = AS(27)
cpu = twbase.boot(); card2.hook(cpu); settle()
P7 = ADDR + lbl['NPREF'] + 2047
print('Start', card2.speed, hex(cpu.mem[P7]))
check(card2.speed[-1:] == [254] and not cpu.mem[P7] & 0x80, 'beim Start: Tempo der Karte (254), Merker geloescht')
print('ALLES OK' if twbase.ok else 'FEHLER')
