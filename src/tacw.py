# 2.2.2: Systemsteuerung > Beschleuniger: TransWarp GS (Firmware), ZipGS-Schalter,
# AppleSqueezer GS Turbo; Kaestchen, Tempo, Werte beim Start
from twbase import *
import twbase, t3
X5 = 0x320000
def w5(n): return cpu.rd16(X5 + lbl[n])
cpu = boot(); settle()
ord_rd, ord_wr = cpu.rd, cpu.wr
def jsl(name, bank=X5):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    cpu.PBR = (bank + lbl[name]) >> 16; cpu.PC = (bank + lbl[name]) & 0xFFFF; cpu.DBR = ADDR >> 16
    run(cpu, 80_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
def openpanel():
    jsl('xf_acw_open', 0x330000); settle()
    check(w('WIN') == 67, 'Fenster Beschleuniger offen (%d)' % w('WIN'))
def topxy():
    n = w('NWIN') - 1; a = ADDR + lbl['wrecs'] + n * 298
    return cpu.rd16(a + 2), cpu.rd16(a + 4)
def at(x, y):                    # Fensterkoordinaten (WX=40, WY=16) -> Bildschirm
    rx, ry = topxy(); return rx + x - 40, ry + y - 16

# ---- TransWarp GS: Firmware in Bank $BC nachbilden
class TW:
    def __init__(s):
        s.freqs = [1000, 2600, 4000, 7000, 10000, 14000]; s.idx = 5; s.cfg = 0x0E; s.calls = []
        s.mem = {}
        for i, c in enumerate(b'TWGSSMJS'): s.mem[0xBCFF00 + i] = c
    def rd(s, a):
        a &= 0xFFFFFF
        if a in s.mem: return s.mem[a]
        return ord_rd(a)
    def wr(s, a, v): ord_wr(a, v)
tw = TW()
o_step = cpu.step
def step():
    pc = (cpu.PBR << 16) | cpu.PC
    if 0xBCFF08 <= pc <= 0xBCFF4F and (pc & 3) == 0:
        f = pc & 0xFF; tw.calls.append(f)
        assert not cpu.M and not cpu.X_ if hasattr(cpu, 'X_') else True
        if f == 0x08: cpu.A = 3; cpu.X = 0x0108
        elif f == 0x0C: tw.idx = 3; tw.cfg = 0x0E
        elif f == 0x10: cpu.A = tw.freqs[-1]
        elif f == 0x14: cpu.X = len(tw.freqs)
        elif f == 0x1C: cpu.A = tw.freqs[cpu.X] if cpu.X < len(tw.freqs) else 0
        elif f == 0x20: cpu.A = tw.freqs[tw.idx]
        elif f == 0x24:
            tw.idx = next((i for i, q in enumerate(tw.freqs) if q >= cpu.A), len(tw.freqs) - 1); cpu.A = tw.freqs[tw.idx]
        elif f == 0x28: cpu.X = tw.idx
        elif f == 0x2C: tw.idx = cpu.X
        elif f == 0x34: tw.cfg &= ~8
        elif f == 0x38: tw.cfg |= 8
        elif f == 0x3C: cpu.A = tw.cfg
        elif f == 0x44: cpu.A = 32
        elif f == 0x48: tw.cfg |= 2
        elif f == 0x4C: tw.cfg &= ~2
        lo = cpu.pull(); hi = cpu.pull(); bank = cpu.pull()
        cpu.PC = ((hi << 8 | lo) + 1) & 0xFFFF; cpu.PBR = bank
        return
    return o_step()
cpu.step = step
for i, c in enumerate(b'TWGSSMJS'): cpu.mem[0xBCFF00 + i] = c
cpu.rd, cpu.wr = tw.rd, tw.wr
openpanel()
check(w5('ACCT') == 5 and w5('ACCTN') == 6 and w5('ACCTI') == 5, 'TransWarp GS erkannt (%d, %d Stufen)' % (w5('ACCT'), w5('ACCTN')))
check(w5('ACCV') == 0x0108 and w5('ACCTC') == 32 and w5('ACCTM') == 14000, 'Version 1.8, 32 KB, bis 14 MHz')
render(cpu, '/tmp/acw_tw.png', 3)
key(ord('-')); settle()
check(tw.idx == 4 and w5('ACCTI') == 4, 'Taste -: eine Stufe langsamer (Index %d)' % tw.idx)
x, y = at(40 + 8 + 2, 16 + 106 + 2); click(x, y); settle()          # IRQ-Logik aus
check(tw.cfg & 8 == 0 and 0x34 in tw.calls, 'IRQ-Logik ausgeschaltet (cfg %02X)' % tw.cfg)
x, y = at(40 + 8 + 2, 16 + 94 + 2); click(x, y); settle()           # Daten-Cache aus
check(tw.cfg & 2 == 0 and 0x4C in tw.calls, 'Daten-Cache ausgeschaltet')
check(cpu.mem[ADDR + lbl['NPREF'] + 2012] == 0x84, 'Schalter gemerkt (%02X)' % cpu.mem[ADDR + lbl['NPREF'] + 2012])
render(cpu, '/tmp/acw_tw2.png', 3)
tw.cfg = 0x0E; tw.calls = []
jsl('xf_acc_boot')
check(tw.cfg & 0x0A == 0 and 0x4C in tw.calls and 0x34 in tw.calls, 'beim Start: gemerkte Schalter gesetzt')
x, y = at(40 + 8 + 10, 16 + 122 + 5); click(x, y); settle()          # Werte der Karte
check(0x0C in tw.calls and tw.idx == 3, 'Werte der Karte geladen (ResetTW)')
jsl('xf_acc_setspd') if False else None
key(0x1B); settle()
cpu.step = o_step
for i in range(8): cpu.mem[0xBCFF00 + i] = 0

# ---- ZipGS
class Zip:
    def __init__(s, speed, c059, c05c):
        s.speed, s.c059, s.c05c = speed, c059, c05c; s.n = 0; s.unl = 0; s.off = False; s.log = []
    def rd(s, a):
        a &= 0xFFFFFF
        if (a & 0xFFFF00) in (0x00C000, 0xE0C000) and s.unl >= 4:
            r = a & 0xFF
            if r == 0x5A: return (s.speed << 4) | 0x0F
            if r == 0x59: return s.c059
            if r == 0x5C: return s.c05c
            if r == 0x5B:
                s.n += 1; return (0x80 if (s.n // 50) & 1 else 0) | (0x10 if s.off else 0) | 0x02
        return ord_rd(a)
    def wr(s, a, v):
        a &= 0xFFFFFF
        if (a & 0xFFFF00) in (0x00C000, 0xE0C000):
            r = a & 0xFF
            if r == 0x5A:
                s.log.append(v)
                if v == 0x5A: s.unl += 1
                elif v == 0xA5: s.unl = 0
                elif (v & 0xF0) not in (0x50, 0xA0) and s.unl >= 4: s.off = True
            elif s.unl >= 4:
                if r == 0x59: s.c059 = (s.c059 & 0x07) | (v & 0xF8)
                if r == 0x5C: s.c05c = v
                if r == 0x5B: s.off = False
                if r == 0x5D: s.speed = v >> 4
        ord_wr(a, v)
z = Zip(2, 0x01 | 0x40 | 0x08, 0x80)          # Paddle + Takt folgen, Steckplatz 7
cpu.rd, cpu.wr = z.rd, z.wr
openpanel()
check(w5('ACCT') == 4 and w5('ACCZ9') & 0xF8 == 0x48 and w5('ACCZC') == 0x80, 'ZipGS mit Schaltern erkannt')
render(cpu, '/tmp/acw_zip.png', 3)
x, y = at(40 + 8 + 134 + 2, 16 + 94 + 2); click(x, y); settle()     # Zaehler-Verzoegerung an
check(z.c059 & 0x10 and z.unl == 0, 'Zaehler-Verzoegerung an, danach gesperrt (%02X)' % z.c059)
x, y = at(40 + 8 + 110 - 22 + 3 * 22 + 2, 16 + 142 + 2); click(x, y); settle()   # Steckplatz 3
check(z.c05c == 0x88, 'Steckplatz 3 dazu (%02X)' % z.c05c)
x, y = at(40 + 8 + 2, 16 + 118 + 2); click(x, y); settle()           # Sprachkarten-Cache aus -> Bit 7
check(z.c059 & 0x80, 'Sprachkarten-Cache aus (Bit 7)')
x, y = at(40 + 8 + 2, 16 + 82 + 2); click(x, y); settle()            # Karte aus
check(z.off and w5('ACCZ') == 0xFF, 'Karte ausgeschaltet')
render(cpu, '/tmp/acw_zip2.png', 3)
click(x, y); settle()
check(not z.off, 'Karte wieder an')
key(ord('+')); settle()
check(z.speed == 1, 'Taste +: schneller (%d)' % z.speed)
key(0x1B); settle()

# ---- AppleSqueezer GS Turbo (Tempo nur, Rest Anzeige)
class AS:
    def __init__(s): s.speed = []
    def rd(s, a):
        a &= 0xFFFFFF
        if 0xE20000 <= a <= 0xE2000F:
            r = a & 0xF
            return {0x0A: 1, 0x0C: 27, 0x0E: 4, 0x08: 1}.get(r, 0)
        return ord_rd(a)
    def wr(s, a, v):
        a &= 0xFFFFFF
        if a == 0xE50000: s.speed.append(v); return
        ord_wr(a, v)
a = AS(); cpu.rd, cpu.wr = a.rd, a.wr
openpanel()
check(w5('ACCT') == 3, 'AppleSqueezer GS Turbo erkannt')
render(cpu, '/tmp/acw_as.png', 3)
key(ord('-')); settle()
check(a.speed[-1:] == [254], 'Turbo: eine Stufe langsamer (24 MHz = 254)')
key(0x1B); settle()

# ---- keine Karte
cpu.rd, cpu.wr = ord_rd, ord_wr
openpanel()
render(cpu, '/tmp/acw_none.png', 3)
key(0x1B); settle()
key(9); key(0x0A); key(0x0A); key(0x0A); key(13)      # Start > Einstellungen
check(w('WIN') == 6, 'Systemsteuerung offen')
for i in range(12):
    if w('CPSEL') == 7: break
    key(0x15)
render(cpu, '/tmp/acw_cp.png', 3)
check(w('CPSEL') == 7, 'achtes Symbol waehlbar')
key(13); settle()
check(w('WIN') == 67, 'Return oeffnet Beschleuniger')
print('ALLES OK' if twbase.ok else 'FEHLER')
