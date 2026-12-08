# 2.1.80: Einstellungen ab NPREF+2040 (Systemmonitor, RAM-Laufwerk ...) ueberstehen den Neustart
from twbase import *
import twbase, t3
cpu = boot(); settle()
NP = ADDR + lbl['NPREF']
def jmain(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    cpu.PBR = (ADDR + lbl[name]) >> 16; cpu.PC = (ADDR + lbl[name]) & 0xFFFF; cpu.DBR = ADDR >> 16
    run(cpu, 80_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
check(cpu.rd16(ADDR + lbl['NPLD']) != 0, 'GSOS95.NET beim Start geladen')
cpu.mem[NP + 2040] = 1                         # Abstuerze simulieren
cpu.mem[NP + 2041] = 1                         # Tempo merken
cpu.mem[NP + 2046] = 1                         # Schnellstart
jmain('save_prefs')
f = [v for k, v in t3.FILES.items() if k.upper().endswith('GSOS95.NET')]
check(f and len(f[0]) == 2048 and f[0][2040] == 1 and f[0][2041] == 1, 'save_prefs schreibt GSOS95.NET mit')
cpu = twbase.boot(); settle()
NP = ADDR + lbl['NPREF']
check(cpu.mem[NP + 2040] == 1 and cpu.mem[NP + 2041] == 1 and cpu.mem[NP + 2046] == 1, 'nach dem Neustart wieder da')
print('ALLES OK' if twbase.ok else 'FEHLER')
