# 2.1.77: Geraete-Manager mit AppleSqueezer (SD-Karte, Abbilder, RAM-Laufwerk),
# RAM-Laufwerk-Symbol im Arbeitsplatz, Hinweis im Beenden-Dialog
from twbase import *
import twbase, t3, struct
X7 = 0x340000
def w7(n): return cpu.rd16(X7 + lbl[n])
t3.DEVS[4] = ('.ASRAMDISK', 'RAM.DISK')
t3.DEVINFO[4] = (0x0080, 0, 0x000E)
t3.FS[':RAM.DISK'] = []
cpu = boot(); settle()
ord_rd, ord_wr = cpu.rd, cpu.wr
class AS:
    def __init__(s, core, flash, flags=0):
        s.core, s.flash, s.flags = core, flash, flags
        s.cs = 1; s.cmd = []; s.rx = 0; s.ptr = None; s.log = []; s.w16 = 0; s.speed = []
    def rd(s, a):
        a &= 0xFFFFFF
        if 0xE20000 <= a <= 0xE2000F:
            r = a & 0xF
            if r == 0x0A: return 1
            if r == 0x0C: return s.core
            if r == 0x0E: return s.flags if s.core >= 25 else 0
            if r == 0x08: return 1
            if r == 0x04: return s.rx
            return 0
        return ord_rd(a)
    def wr(s, a, v):
        a &= 0xFFFFFF
        if 0xE20000 <= a <= 0xE2000F:
            r = a & 0xF; s.log.append((r, v))
            if r == 0x06:
                s.cs = v
                if v == 0: s.cmd = []; s.ptr = None
            elif r == 0x00 and s.cs == 0:
                s.cmd.append(v)
                if len(s.cmd) == 4 and s.cmd[0] == 3:
                    s.ptr = (s.cmd[1] << 16) | (s.cmd[2] << 8) | s.cmd[3]
            elif r == 0x02 and s.cs == 0 and s.ptr is not None:
                s.rx = s.flash.get(s.ptr, 0xFF); s.ptr += 1
            return
        if a == 0xE50000: s.speed.append(v); return
        ord_wr(a, v)

a = AS(27, {0x0F0000: 0x07, 0x0F0001: 255})
tab = bytearray(0x20 + 800 * 2)
tab[0:4] = b'ASFM'; tab[4] = 1; tab[5] = 0xC0; tab[6] = 4; tab[7] = 2
for i, (st, blk, nm) in enumerate([(0, 65535, b'SYSTEM  HDV'), (1, 1600, b'SPIELE  PO ')]):
    e = 0x20 + 800 * i
    tab[e] = st; tab[e + 4:e + 8] = struct.pack('<I', blk); tab[e + 8:e + 19] = nm
cpu.mem[0xF02000:0xF02000 + len(tab)] = tab
def rd2(x):
    x &= 0xFFFFFF
    if x == 0xE40012: return 1
    return a.rd(x)
cpu.rd, cpu.wr = rd2, a.wr
def lines():
    out = []
    for i in range(w7('DMN')):
        b = X7 + lbl['DMLN'] + i * 56
        out.append(bytes(cpu.mem[b + 1:b + 1 + cpu.mem[b]]).decode('latin-1'))
    return out
key(9); key(0x15); key(0x0A); key(0x15)
for i in range(6): key(0x0A)
key(0x0D)
check(w('WIN') == 51, 'Geraete-Manager offen')
L = lines()
for l in L: print('   |' + repr(l))
check(any('AppleSqueezer GS Turbo' in l for l in L), 'Beschleuniger erkannt')
check(any('SD-Karte: eingesteckt' in l for l in L), 'SD-Karte')
check(any('SYSTEM.HDV' in l and '31 MB' in l for l in L), 'Abbild 1 mit Groesse')
check(any('SPIELE.PO' in l and '800 KB' in l and 'zerst' in l for l in L), 'Abbild 2 mit Zustand')
check(any('RAM-Laufwerk: ' in l and 'Reset' in l for l in L), 'Hinweis RAM-Laufwerk')
check(any('ASRAMDISK' in l and 'RAM-Disk' in l for l in L), 'RAM-Laufwerk als Geraet')
render(cpu, 'tdm2.png', 3)
key(0x1B)
cpu.rd, cpu.wr = ord_rd, ord_wr
# Arbeitsplatz: RAM-Laufwerk mit eigenem Symbol
dclick(28, 14); settle()
VC = ADDR + lbl['volcache']
E = []
for i in range(16):
    b = VC + i * 48
    if cpu.rd16(b) & 0xFF00 != 0x0100: break
    E.append((cpu.rd16(b), bytes(cpu.mem[b + 3:b + 3 + cpu.mem[b + 2]]), cpu.rd16(b + 38)))
print(E)
check(any(n == b'RAM.DISK' and k == 4 for t, n, k in E), 'RAM-Laufwerk mit Kennung 4 (eigenes Symbol)')
render(cpu, 'tdm2_ap.png', 3)
key(0x1B); settle()
# Beenden-Dialog: Hinweis zum RAM-Laufwerk
jm = None
PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
ret = ADDR + lbl['code_end']
cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
cpu.PBR = (ADDR + lbl['win_open']) >> 16; cpu.PC = (ADDR + lbl['win_open']) & 0xFFFF; cpu.DBR = ADDR >> 16; cpu.A = 10
run(cpu, 80_000_000, stop_at=ret)
cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
cpu.PBR = (ADDR + lbl['redraw_all']) >> 16; cpu.PC = (ADDR + lbl['redraw_all']) & 0xFFFF; cpu.DBR = ADDR >> 16
run(cpu, 80_000_000, stop_at=ret)
cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
settle()
check(w('WIN') == 10, 'Beenden-Dialog offen')
render(cpu, 'tdm2_quit.png', 3)
key(0x1B); settle()
print('ALLES OK' if twbase.ok else 'FEHLER')
