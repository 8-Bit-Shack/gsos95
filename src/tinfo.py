# 2.1.74: Info ueber GS/OS95 zeigt die aktuelle Build-Nummer
from twbase import *
import twbase
cpu = boot(); settle()
def jmain(name, A=None):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    cpu.PBR = (ADDR + lbl[name]) >> 16; cpu.PC = (ADDR + lbl[name]) & 0xFFFF; cpu.DBR = ADDR >> 16
    if A is not None: cpu.A = A
    run(cpu, 80_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
jmain('win_open', 7); jmain('redraw_all'); settle()
check(w('WIN') == 7, 'Info-Fenster offen')
render(cpu, 'tinfo.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
