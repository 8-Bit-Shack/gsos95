# 2.3.0: Takt aus dem Klangchip - Oszillator 30 als Zeitgeber, Einsprung $E1002C,
# Heartbeat als Rueckfall, Freigabe fuer eigene Klaenge
from twbase import *
import twbase, t3, sys, os
sys.path.insert(0, 'tools')
from modref import Ref
F, FS = t3.FILES, t3.FS
X9 = 0x360000
v9 = lambda n: cpu.rd16(X9 + lbl[n])
cpu = boot(); settle()
TRACE = os.environ.get('TRACE')
reg = {}; cur = {'reg': 0, 'ctl': 0, 'ad': 0}
RAM = bytearray(65536)
o_wr = cpu.wr
def wr(a, v):
    a &= 0xFFFFFF
    if a == 0xE0C03C: cur['ctl'] = v & 0xFF
    elif a == 0xE0C03E: cur['reg'] = v & 0xFF; cur['ad'] = (cur['ad'] & 0xFF00) | (v & 0xFF)
    elif a == 0xE0C03F: cur['ad'] = (cur['ad'] & 0xFF) | ((v & 0xFF) << 8)
    elif a == 0xE0C03D and cur['ctl'] & 0x40:
        RAM[cur['ad']] = v & 0xFF
        if cur['ctl'] & 0x20: cur['ad'] = (cur['ad'] + 1) & 0xFFFF
    elif a == 0xE0C03D and not cur['ctl'] & 0x40:
        reg[cur['reg']] = v & 0xFF
        if TRACE and cur['reg'] >= 0xA0 and cur['reg'] < 0xC0 and v & 0xFF == 1: print('  halt', hex(cur['reg']), hex((cpu.PBR << 16) | cpu.PC))
    o_wr(a, v)
cpu.wr = wr
o_rd = cpu.rd
def rd(a):
    a &= 0xFFFFFF
    if a == 0xE0C03D and cur['ctl'] & 0x40: return RAM[cur['ad']]   # 2.1.94
    if a in (0xE0C03C, 0xE0C03D): return 0
    return o_rd(a)
cpu.rd = rd
def far(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X9 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 80_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0)
def play(path):
    p = path.encode()
    sp = ADDR + lbl['srcpath']
    cpu.wr16(sp, len(p))
    for i, ch in enumerate(p): cpu.mem[sp + 2 + i] = ch
    far('xf_mu_try')
    cpu.hb = []                 # 2.1.88: Takt hier von Hand (kein Interrupt)


import struct
E0 = {'v': 0x80}
o_rd2 = cpu.rd
def rd2(a):
    a &= 0xFFFFFF
    if a == 0xE0C03D and cur['reg'] == 0xE0 and not cur['ctl'] & 0x40: return E0['v']
    return o_rd2(a)
cpu.rd = rd2
def farabs(a):
    """wie die Firmware: JSL im 8-Bit-Modus, Interrupts gesperrt -> Carry bei der Rueckkehr"""
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF
    P0 = cpu.getP(); cpu.setP(P0 | 0x34)
    run(cpu, 80_000_000, stop_at=ret)
    c = cpu.getP() & 1; s_ok = cpu.S == S
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0)
    return c, s_ok
def mkmod():
    h = bytearray(b'ZEIT'.ljust(20, b'\0'))
    for i in range(31):
        s = bytearray(30)
        if i == 0: struct.pack_into('>HBBHH', s, 22, 500, 0, 64, 0, 1)
        else: struct.pack_into('>HBBHH', s, 22, 0, 0, 0, 0, 1)
        h += s
    pat = bytearray(1024)
    pat[0] = 1; pat[1] = 0xAC; pat[2] = 0x10                       # Note, Sample 1
    pat[16 * 8 + 4 + 2] = 0x0F; pat[16 * 8 + 4 + 3] = 150          # Zeile 8: Tempo 150
    return bytes(h + bytes([1, 127]) + bytes(128) + b'M.K.' + pat + bytes((i * 7) % 200 + 20 for i in range(1000)))
VEC = 0xE1002C
cpu.mem[VEC:VEC + 4] = bytes([0x38, 0x6B, 0xEA, 0xEA])             # alter Einsprung: sec, rtl
F[':SYSTEM.DISK:MUSIK:ZEIT.MOD'] = mkmod()
FS.setdefault(':SYSTEM.DISK:MUSIK', []).append(('ZEIT.MOD', 0x06))
play(':SYSTEM.DISK:MUSIK:ZEIT.MOD')
check(v9('MUON') == 1, 'Modul laedt')
dt = X9 + lbl['xf_mu_dt']
check(bytes(cpu.mem[VEC:VEC + 4]) == bytes([0x5C, dt & 0xFF, (dt >> 8) & 0xFF, dt >> 16]), 'Einsprung $E1002C zeigt auf den Zeitgeber (%s)' % bytes(cpu.mem[VEC:VEC + 4]).hex())
check(v9('MUDTI') == 1, 'Zeitgeber eingeschaltet')
check(reg.get(0x1E) == 249 and reg.get(0x3E) == 0, 'Frequenz 249 = 50 Hz bei Tempo 125 (%s, %s)' % (reg.get(0x1E), reg.get(0x3E)))
check(reg.get(0xBE) == 0x08 and reg.get(0x9E) == 0 and reg.get(0xDE) == 0 and reg.get(0x5E) == 0, 'Oszillator 30: frei laufend mit Unterbrechung, Seite 0, 256 Bytes, stumm')
check(all(b == 0x80 for b in RAM[0:256]), 'Seite 0 ist mit $80 gefuellt (kein Nullbyte haelt den Zeitgeber an)')
check(reg.get(0xE1) == 0x3E, 'alle 32 Oszillatoren laufen (26320 Hz)')
pos = lambda: (v9('MUPOS'), v9('MUROW'), v9('MUTK'))
# Unterbrechung von Oszillator 30 -> genau ein Takt
E0['v'] = 30 << 1 | 0x41
p0 = pos(); c, ok = farabs(VEC); p1 = pos()
check(c == 0 and ok, 'Unterbrechung bedient (Carry 0), Stapel stimmt')
check(p1 != p0, 'ein Takt gespielt: %s -> %s' % (p0, p1))
check(v9('MUDTC') == 12, 'Zeitgeber lebt (MUDTC %d)' % v9('MUDTC'))
n = 0
for i in range(5):
    q = pos(); farabs(VEC)
    if pos() != q: n += 1
check(n == 5 and pos() == (0, 1, 0), 'sechs Takte = eine Zeile: %s' % (pos(),))
# Heartbeat tut nichts, solange der Zeitgeber lebt
hb = X9 + lbl['xf_mu_hb']
q = pos()
for i in range(11): farabs(hb)
check(pos() == q and v9('MUDTC') == 1, 'Heartbeat zaehlt nur herunter (MUDTC %d), kein Takt' % v9('MUDTC'))
# bleibt der Zeitgeber aus, uebernimmt der Heartbeat
farabs(hb)
q = pos()
for i in range(12): farabs(hb)
check(v9('MUDTC') == 0 and pos() != q, 'ohne Unterbrechung spielt der Heartbeat weiter: %s -> %s' % (q, pos()))
# fremder Oszillator -> alter Einsprung
E0['v'] = 4 << 1 | 0x41
q = pos(); c, ok = farabs(VEC)
check(c == 1 and ok and pos() == q, 'fremder Oszillator geht an den alten Einsprung (Carry 1), kein Takt')
# Pause: Unterbrechung ohne Takt
E0['v'] = 30 << 1 | 0x41
cpu.wr16(X9 + lbl['MUPAU'], 1); q = pos(); farabs(VEC)
check(pos() == q, 'Pause: kein Takt'); cpu.wr16(X9 + lbl['MUPAU'], 0)
# gesperrt: Takt wird nachgeholt
cpu.wr16(X9 + lbl['MULOCK'], 1); q = pos(); farabs(VEC); farabs(VEC)
check(pos() == q and v9('MUPENT') == 2, 'gesperrt: zwei Takte vorgemerkt'); cpu.wr16(X9 + lbl['MULOCK'], 0)
# Tempo 150 in Zeile 8
for i in range(200):
    if v9('MUTMP') == 150: break
    farabs(VEC)
f = reg.get(0x1E, 0) | reg.get(0x3E, 0) << 8
check(v9('MUTMP') == 150 and f == 299, 'Tempo 150 -> Frequenz 299 (%d)' % f)
# eigener Klang: Einsprung zurueck, danach wieder ein
far('xf_mu_dtoff')
check(bytes(cpu.mem[VEC:VEC + 2]) == bytes([0x38, 0x6B]) and reg.get(0xBE) == 0x01 and v9('MUDTI') == 0 and v9('MUDTW') == 1, 'vor einem Klang: alter Einsprung, Oszillator 30 haelt')
far('xf_mu_tick')
check(cpu.mem[VEC] == 0x5C and v9('MUDTI') == 1 and reg.get(0xBE) == 0x08 and v9('MUDTW') == 0, 'danach wieder eingeschaltet')
f = reg.get(0x1E, 0) | reg.get(0x3E, 0) << 8
check(f == 299, 'mit dem laufenden Tempo (%d)' % f)
# Stopp
far('xf_mu_down')
check(bytes(cpu.mem[VEC:VEC + 2]) == bytes([0x38, 0x6B]) and reg.get(0xBE) == 0x01 and v9('MUDTI') == 0, 'Stopp: alter Einsprung zurueck, Zeitgeber aus')
print('ALLES OK' if twbase.ok else 'FEHLER')
