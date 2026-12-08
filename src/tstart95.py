# 2.1.80: Startprogramm START95 (SYSTEM:START): Original oder Kopie auf dem RAM-Laufwerk
from emu import CPU
import omfload as L
fails = 0
def check(c, t):
    global fails
    print(('ok   ' if c else 'FEHLER ') + t); fails += 0 if c else 1
def run(files, quit_err=()):
    """files: Pfad -> (eof, datum8); Datei *:System:GSOS95.RAMPFAD als Inhalt"""
    cpu = CPU(None); base = 0x061230
    L.load(cpu, 'start95/START95', base, dib=False)
    calls = []; opened = {}
    stop = 0x00FF00
    cpu.E = 0; cpu.M = 0; cpu.XF = 0; cpu.S = 0x01F0; cpu.DBR = 0
    cpu.push(0); cpu.push16(stop - 1); cpu.PBR = base >> 16; cpu.PC = base & 0xFFFF
    rs = lambda a: bytes(cpu.mem[a + 2:a + 2 + cpu.rd16(a)]).decode()
    ptr = lambda a: cpu.rd16(a) | (cpu.mem[a + 2] << 16)
    for _ in range(2_000_000):
        here = (cpu.PBR << 16) | cpu.PC
        if here == stop: break
        if here == 0xE100B0:
            lo = cpu.pull16(); b = cpu.pull(); num = cpu.pull16(); pb = cpu.pull16() | (cpu.pull16() << 16)
            err = 0
            if num == 0x2010:
                p = rs(ptr(pb + 4))
                if p in files and isinstance(files[p], bytes): cpu.wr16(pb + 2, 7); opened[7] = files[p]
                else: err = 0x46
            elif num == 0x2012:
                d = opened[cpu.rd16(pb + 2)]; buf = ptr(pb + 4); n = cpu.rd16(pb + 8)
                d = d[:n]; cpu.mem[buf:buf + len(d)] = d; cpu.wr16(pb + 12, len(d))
            elif num == 0x2014: pass
            elif num == 0x2006:
                p = rs(ptr(pb + 2))
                if p in files and isinstance(files[p], tuple):
                    eof, dt = files[p]; cpu.mem[pb + 24:pb + 32] = dt; cpu.wr16(pb + 36, eof & 0xFFFF); cpu.wr16(pb + 38, eof >> 16)
                else: err = 0x46
            elif num == 0x2029:
                p = rs(ptr(pb + 2)) if cpu.rd16(pb) else None
                calls.append(p)
                if p in quit_err: err = 0x46
                else: return calls
            else: raise SystemExit('Aufruf %04X' % num)
            cpu.A = err; cpu.C = 1 if err else 0; cpu.push(b); cpu.push16(lo)
            lo = cpu.pull16(); b = cpu.pull(); cpu.PC = (lo + 1) & 0xFFFF; cpu.PBR = b
            continue
        cpu.step()
    return calls
ORIG = '*:System:GSOS95'; RP = '*:System:GSOS95.RAMPFAD'; RAM = ':AppleSqueezer:GSOS95.SCHNELL'
D = bytes([0, 42, 13, 126, 14, 10, 0, 1])
gs = lambda s: len(s).to_bytes(2, 'little') + s.encode()
check(run({ORIG: (795000, D)}) == [ORIG], 'ohne RAMPFAD: Original')
check(run({ORIG: (795000, D), RP: gs(RAM), RAM: (795000, D)}) == [RAM], 'gleiche Kopie: vom RAM-Laufwerk')
check(run({ORIG: (795000, D), RP: gs(RAM), RAM: (794000, D)}) == [ORIG], 'andere Laenge: Original')
check(run({ORIG: (795000, D), RP: gs(RAM), RAM: (795000, D[:7] + b'\x02')}) == [ORIG], 'anderes Datum: Original')
check(run({ORIG: (795000, D), RP: gs(RAM)}) == [ORIG], 'Kopie fehlt: Original')
check(run({ORIG: (795000, D), RP: gs(RAM), RAM: (795000, D)}, quit_err=(RAM,)) == [RAM, ORIG], 'Start der Kopie scheitert: Original')
check(run({ORIG: (795000, D), RP: b'\x00\x00'}) == [ORIG], 'leerer Pfad: Original')
print('ALLES OK' if fails == 0 else '%d FEHLER' % fails)
