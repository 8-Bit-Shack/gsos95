# 2.1.69: Beschleunigerkarten im Systemmonitor (AppleSqueezer, ZipGS) und
# Warnung der CD-Wiedergabe bei Beschleuniger ohne DMA + SCSI-Karte
from twbase import *
import twbase, t3, cdsim
X5 = 0x320000
X3 = 0x200000
def w5(n): return cpu.rd16(X5 + lbl[n])
def x3(n): return cpu.rd16(X3 + lbl[n])
def x3s(n):
    a = X3 + lbl[n]; return bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]]).decode('latin-1')
cd2 = cdsim.CD('scsi2')
cdsim.install(t3, {4: cd2})
cpu = boot(); settle()
ord_rd, ord_wr = cpu.rd, cpu.wr

def tools(n):
    g, n = {0:(0,0),1:(0,1),2:(1,0),3:(1,1),4:(0,2),5:(0,3),6:(1,2),7:(1,3),8:(1,4),9:(1,5),10:(0,4),11:(0,5),12:(1,6),13:(1,7),14:(1,8),15:(1,9)}[n]   # 2.1.85: Werkzeuge/Systemprogramme
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
def mon():
    tools(6)
    check(w('WIN') == 30, 'Systemmonitor offen')

# ---- ohne Karte
mon()
check(w5('ACCT') == 0 and w5('ACCDMA') == 1, 'keine Karte erkannt (ACCT %d)' % w5('ACCT'))
render(cpu, 'tacc_none.png', 3)
key(0x1B)

# ---- AppleSqueezer nachbilden (8-Bit-Register, SPI-Flash)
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

def use(dev):
    if dev is None:
        cpu.rd, cpu.wr = ord_rd, ord_wr
    else:
        cpu.rd, cpu.wr = dev.rd, dev.wr

a = AS(12, {0x0F0000: 0x07, 0x0F0001: 251})
use(a)
mon()
check(w5('ACCT') == 2 and w5('ACCV') == 12, 'AppleSqueezer GS, Kern 12 (%d/%d)' % (w5('ACCT'), w5('ACCV')))
check(w5('ACCF') == 7 and w5('ACCS') == 251, 'Einstellungen aus dem Flash (%d/%d)' % (w5('ACCF'), w5('ACCS')))
check(w5('ACCDMA') == 0, 'kein DMA bei Beschleunigung')
check((0, 3) in a.log and (6, 1) == a.log[-1] and not any(r == 0x00 and v not in (3, 0x0F, 0) for r, v in a.log),
      'SPI: nur Lesebefehl $03 ab $0F0000, Chip danach abgewaehlt')
check(all(r in (0, 2, 6) for r, v in a.log), 'nur Register 0/2/6 beschrieben (kein Tempo, kein Flash-Schreiben)')
render(cpu, 'tacc_as.png', 3)
# ---- Tempo im laufenden Betrieb
key(ord('+'))
check(a.speed == [255] and w5('ACCCUR') == 255 and w5('ACCSET') == 1, 'Taste +: 14 MHz (255) geschrieben %r' % a.speed)
key(ord('+'))
check(a.speed == [255], 'schneller als 255 geht nicht')
key(ord('-')); key(ord('-'))
check(a.speed == [255, 251, 247], 'Taste - zweimal: 10, 8 MHz %r' % a.speed)
click(2 + 274 + 8, 4 + 138 + 5)            # Knopf -
check(a.speed[-1] == 239, 'Knopf -: 5 MHz (%r)' % a.speed)
for i in range(4): key(ord('-'))
check(a.speed[-1] == 223 and min(a.speed) == 223, 'nie unter 223 (GS) %r' % a.speed)
click(2 + 294 + 8, 4 + 138 + 5)            # Knopf +
check(a.speed[-1] == 239, 'Knopf +: wieder 5 MHz')
render(cpu, 'tacc_as2.png', 3)
# ---- merken: Tempo beim Start anwenden
click(2 + 214 + 4, 4 + 138 + 5)
P = ADDR + lbl['NPREF']
check(cpu.mem[P + 2041] == 1 and cpu.mem[P + 2042] == 239 and cpu.mem[P + 2044] == 2,
      'Kaestchen merken: an, Wert 239, Karte 2 (%d/%d/%d)' % tuple(cpu.mem[P + 2041:P + 2044 + 1][i] for i in (0, 1, 3)))
render(cpu, 'tacc_keep.png', 3)
key(ord('+'))
check(cpu.mem[P + 2042] == 247, 'neues Tempo sofort gemerkt (%d)' % cpu.mem[P + 2042])
key(ord('-'))
key(ord('r'))
check(w5('ACCCUR') == 239 and w5('ACCS') == 251, 'neu messen behaelt das eingestellte Tempo')
c0 = cpu.mem[0xC036]
key(ord('t'))
check(cpu.mem[0xC036] == c0 ^ 0x80, 'Taste T: IIgs-Takt umgeschaltet')
key(ord('t'))
key(0x1B)
def jsl(name, bank=X5):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    cpu.PBR = (bank + lbl[name]) >> 16; cpu.PC = (bank + lbl[name]) & 0xFFFF; cpu.DBR = ADDR >> 16
    run(cpu, 80_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
jsl('xf_acc_rest')
check(a.speed[-1] == 251 and w5('ACCSET') == 0, 'beim Verlassen: gespeichertes Tempo 251 zurueck')
# Start von GS/OS95 mit gemerktem Tempo (neue Karte, gleiche Art)
a = AS(12, {0x0F0000: 0x07, 0x0F0001: 251})
use(a)
jsl('xf_acc_boot')
check(a.speed == [239] and w5('ACCSET') == 1, 'beim Start: gemerktes Tempo 239 geschrieben %r' % a.speed)
jsl('xf_acc_rest')
a = AS(27, {0x0F0000: 0x07, 0x0F0001: 255})       # andere Kartenart: nichts tun
use(a)
jsl('xf_acc_boot')
check(a.speed == [], 'andere Karte: gemerktes Tempo nicht angewendet')
a = AS(12, {0x0F0000: 0x07, 0x0F0001: 251})
use(a)
cpu.mem[P + 2042] = 100
jsl('xf_acc_boot')
check(a.speed == [223], 'GS: zu kleiner gemerkter Wert wird auf 223 begrenzt %r' % a.speed)
jsl('xf_acc_rest')
cpu.mem[P + 2041] = 0
use(None)

a = AS(27, {}, flags=0x04)          # Turbo mit Steckbruecke J2: Grundeinstellung
use(a)
mon()
check(w5('ACCT') == 3 and w5('ACCF') == 7 and w5('ACCS') == 255, 'GS Turbo mit J2: alles an, volles Tempo')
check(not any(r == 0 for r, v in a.log), 'mit J2 kein Flash-Lesen')
render(cpu, 'tacc_turbo.png', 3)
key(0x1B)

a = AS(27, {0x0F0000: 0x02, 0x0F0001: 253})   # Turbo, nur RAM: DMA moeglich
use(a)
mon()
check(w5('ACCT') == 3 and w5('ACCF') == 2 and w5('ACCDMA') == 1, 'Turbo ohne Beschleunigung/XRAM: DMA moeglich')
render(cpu, 'tacc_turbo2.png', 3)
key(0x1B)

# ---- ZipGS nachbilden
class Zip:
    def __init__(s, speed, c059):
        s.speed, s.c059 = speed, c059; s.n = 0; s.unl = 0; s.log = []; s.c05d = []
    def rd(s, a):
        a &= 0xFFFFFF
        if (a & 0xFFFF00) in (0x00C000, 0xE0C000) and s.unl >= 4:
            r = a & 0xFF
            if r == 0x5A: return (s.speed << 4) | 0x0F
            if r == 0x59: return s.c059
            if r == 0x5B:
                s.n += 1; return (0x80 if (s.n // 50) & 1 else 0) | 0x03
        return ord_rd(a)
    def wr(s, a, v):
        a &= 0xFFFFFF
        if (a & 0xFFFF00) in (0x00C000, 0xE0C000) and (a & 0xFF) == 0x5A:
            s.log.append(v)
            if v == 0x5A: s.unl += 1
            elif v == 0xA5: s.unl = 0
        if (a & 0xFFFF00) in (0x00C000, 0xE0C000) and (a & 0xFF) == 0x5D and s.unl >= 4:
            s.c05d.append(v)
        ord_wr(a, v)

z = Zip(4, 0x01)        # 75 %, ohne DMA
use(z)
mon()
check(w5('ACCT') == 4 and w5('ACCZ') == 4 and w5('ACCV') == 3, 'ZipGS, Stufe 4, 64 KB Cache')
check(w5('ACCDMA') == 0, 'ZipGS ohne DMA-Bit')
check(z.log[:4] == [0x5A] * 4 and z.log[-1] == 0xA5, 'Zip entsperrt und wieder gesperrt')
render(cpu, 'tacc_zip.png', 3)
z.c05d = []
key(ord('+'))
check(w5('ACCZ') == 3 and z.c05d == [0x30], 'ZipGS: + schreibt Stufe 3 nach $C05D (%r)' % z.c05d)
check(z.unl == 0, 'ZipGS danach gesperrt')
key(0x1B)
jsl('xf_acc_rest')
check(z.c05d[-1] == 0x40, 'ZipGS: urspruengliches Tempo zurueck')
z = Zip(0, 0x03)
use(z)
mon()
check(w5('ACCT') == 4 and w5('ACCDMA') == 1, 'ZipGS mit DMA')
key(0x1B)

# ---- CD-Wiedergabe: AppleSqueezer ohne DMA + SCSI-Karte in Steckplatz 7
use(AS(12, {0x0F0000: 0x01, 0x0F0001: 255}))
for o, v in ((1, 0x20), (3, 0x00), (5, 0x03), (0xFB, 0x02)):
    cpu.mem[0xE0C700 + o] = v
key(9); key(0x15); key(0x15); key(0x0A); key(0x0D)
check(w('WIN') == 23, 'CD-Wiedergabe offen')
check(x3('CDWARN') == 1, 'Warnung gesetzt (Beschleuniger ohne DMA + SCSI)')
p = x3('CDL0P')
s = bytes(cpu.mem[X3 + p + 1:X3 + p + 1 + cpu.mem[X3 + p]]).decode('latin-1')
check('Schalter 1' in s or 'switch 1' in s, 'Zeile 1 zeigt die Warnung (%r)' % s)
render(cpu, 'tacc_cd.png', 3)
key(0x1B)
use(None)
cpu.mem[0xE0C7FB] = 0
key(9); key(0x15); key(0x15); key(0x0A); key(0x0D)
check(w('WIN') == 23 and x3('CDWARN') == 0, 'ohne Karte keine Warnung')
print('ALLES OK' if twbase.ok else 'FEHLER')
