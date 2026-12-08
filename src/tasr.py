# 2.1.79: RAM-Disk-Treiber der AppleSqueezer beim Start ein-/ausschalten,
# Hinweis im Meldungsfenster und Zeile im Geraete-Manager
from twbase import *
import twbase, t3
X5 = 0x320000; X7 = 0x340000; X8 = 0x350000
DRV = ':SYSTEM.DISK:SYSTEM:DRIVERS'
t3.FS.setdefault(DRV, [])
for n, a in (('ASRAMDISK', 0x8101), ('ASRAM224', 0x8101), ('ASSDDRIVER', 0x8108)):
    t3.FS[DRV].append((n, 0xBB))
    t3.FILES[DRV.upper() + ':' + n] = b'\x00' * 900
    t3.AUX[n] = a
cpu = boot(); settle()
ord_rd, ord_wr = cpu.rd, cpu.wr
class AS:
    def __init__(s, core): s.core = core; s.cs = 1; s.cmd = []; s.ptr = None; s.rx = 0
    def rd(s, a):
        a &= 0xFFFFFF
        if 0xE20000 <= a <= 0xE2000F:
            r = a & 0xF
            if r == 0x0A: return 1
            if r == 0x0C: return s.core
            if r == 0x08: return 1
            if r == 0x04: return s.rx
            return 0
        return ord_rd(a)
    def wr(s, a, v):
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
                s.rx = {0: 0x07, 1: 255}.get(s.ptr, 0xFF); s.ptr += 1
            return
        if a == 0xE50000: return
        ord_wr(a, v)
def use(d):
    if d is None: cpu.rd, cpu.wr = ord_rd, ord_wr
    else: cpu.rd, cpu.wr = d.rd, d.wr
def jsl(name, bank):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    cpu.PBR = (bank + lbl[name]) >> 16; cpu.PC = (bank + lbl[name]) & 0xFFFF; cpu.DBR = ADDR >> 16
    run(cpu, 50_000_000, stop_at=ret)
    a = cpu.A
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    return a & 0xFFFF
st = lambda: cpu.rd16(0x370000 + lbl['ASRST'])
aux = lambda: t3.AUX.get('ASRAMDISK')

check(w('WIN') != 9, 'ohne AppleSqueezer beim Start keine Meldung')
check(st() == 0 and aux() == 0x8101, 'ohne AppleSqueezer: Treiber bleibt aus (%d, $%04X)' % (st(), aux()))
t3.AUX['ASRAMDISK'] = 0x0101
a = jsl('xf_asr_boot', 0x370000)
check(a == 0 and aux() == 0x8101 and t3.AUX['ASSDDRIVER'] == 0x8108, 'ohne AppleSqueezer: aktive Treiber werden ausgeschaltet ($%04X)' % aux())

use(AS(5))
a = jsl('xf_asr_boot', 0x370000)
check(a == 0 and st() == 0 and aux() == 0x8101, 'alter Kern 5: bleibt aus')

use(AS(27))
a = jsl('xf_asr_boot', 0x370000)
check(a == 1 and st() == 1 and aux() == 0x0101, 'AppleSqueezer Turbo: Treiber eingeschaltet (A %d, %d, $%04X)' % (a, st(), aux()))
check(t3.AUX['ASSDDRIVER'] == 0x0108 and t3.AUX['ASRAM224'] == 0x8101, 'SD-Treiber an, 224 MB aus')
a = jsl('xf_asr_boot', 0x370000)
check(a == 0 and st() == 2 and aux() == 0x0101, 'zweiter Start: aktiv, keine Meldung')
cpu.mem[ADDR + lbl['NPREF'] + 2047] = 1          # 224 MB
a = jsl('xf_asr_boot', 0x370000)
check(t3.AUX['ASRAM224'] == 0x0101 and aux() == 0x8101 and a == 1, '224 MB gewaehlt: ASRAM224 an, ASRAMDISK aus')
cpu.mem[ADDR + lbl['NPREF'] + 2047] = 0
a = jsl('xf_asr_boot', 0x370000)
check(t3.AUX['ASRAM224'] == 0x8101 and aux() == 0x0101, 'zurueck auf 32 MB')
# Start mit AppleSqueezer: Meldung
t3.AUX['ASRAMDISK'] = 0x8101
cpu = twbase.boot()
ord_rd, ord_wr = cpu.rd, cpu.wr
use(AS(27))
settle()
check(w('WIN') == 9 and cpu.rd16(cpu.D + 0x4A) == 25, 'Start mit AppleSqueezer: Meldungsfenster offen (WIN %d)' % w('WIN'))
check(aux() == 0x0101, 'Treiber auf der Platte eingeschaltet')
render(cpu, 'tasr_msg.png', 3)
key(0x0D)
check(w('WIN') != 9, 'Meldung mit Eingabe geschlossen')
# Geraete-Manager: Zeile zum Treiber (kein RAM-Laufwerk in der Nachbildung)
def lines():
    out = []
    for i in range(cpu.rd16(X7 + lbl['DMN'])):
        a = X7 + lbl['DMLN'] + i * 56
        out.append(bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]]).decode('latin-1'))
    return out
key(9); key(0x15); key(0x0A); key(0x15)
for i in range(6): key(0x0A)
key(0x0D)
check(w('WIN') == 51, 'Geraete-Manager offen (%d)' % w('WIN'))
L = lines()
for l in L: print('   |' + repr(l))
check(any('Treiber eingeschaltet, nach Neustart da' in l for l in L), 'Zeile: Treiber eingeschaltet, nach Neustart')
render(cpu, 'tasr_dm.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
