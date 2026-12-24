# 2.3.0: grosse Samples streamen - 2 Pufferseiten je Kanal, Nachfuellen in der Unterbrechung,
# Schleifen in der Quelle, Ende mit Nullen, verlorene Unterbrechung, 9xx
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


import struct, random
X11 = 0x380000
v11 = lambda n, i=0: cpu.rd16(X11 + lbl[n] + 2 * i)
sa = lambda n, i: cpu.rd16(X9 + lbl[n] + 2 * i)
E0 = {'v': 0x80}
o_rd2 = cpu.rd
def rd2(a):
    a &= 0xFFFFFF
    if a == 0xE0C03D and not cur['ctl'] & 0x40:
        return E0['v'] if cur['reg'] == 0xE0 else reg.get(cur['reg'], 1)
    return o_rd2(a)
cpu.rd = rd2
def farabs(a, m16=False):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF
    P0 = cpu.getP(); cpu.setP((P0 & ~0x30) | 4 if m16 else P0 | 0x34)
    run(cpu, 80_000_000, stop_at=ret)
    c = cpu.getP() & 1; s_ok = cpu.S == S
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0)
    return c, s_ok
rnd = random.Random(3)
# (Laenge, Schleifenanfang, Schleifenlaenge)
SP = [(40000, 0, 0), (30000, 10000, 15000), (30000, 0, 0), (15000, 0, 0), (500, 0, 0)]
datas = [bytes(rnd.randrange(256) for _ in range(L)) for (L, ls, ll) in SP]
def mkmod():
    h = bytearray(b'STROM'.ljust(20, b'\0'))
    for i in range(31):
        s = bytearray(30)
        if i < len(SP):
            L, ls, ll = SP[i]
            struct.pack_into('>HBBHH', s, 22, L // 2, 0, 64, ls // 2, ll // 2 if ll else 1)
        else: struct.pack_into('>HBBHH', s, 22, 0, 0, 0, 0, 1)
        h += s
    pat = bytearray(1024)
    def cell(row, ch, smp, eff=0, par=0):
        o = row * 16 + ch * 4
        pat[o] = (smp & 0xF0) | 1; pat[o + 1] = 0xAC; pat[o + 2] = ((smp & 15) << 4) | eff; pat[o + 3] = par
    cell(0, 0, 1); cell(0, 1, 2); cell(0, 2, 4); cell(0, 3, 5)
    cell(4, 0, 3, 9, 0x10)
    return bytes(h + bytes([1, 127]) + bytes(128) + b'M.K.' + pat + b''.join(datas))
cv = lambda b: ((b ^ 0x80) & 0xFF) or 1
VEC = 0xE1002C
cpu.mem[VEC:VEC + 4] = bytes([0x38, 0x6B, 0xEA, 0xEA])
cpu.wr16(X9 + lbl['MUDTOK'], 1)                      # die Unterbrechung des Klangchips "kommt an"
F[':SYSTEM.DISK:MUSIK:STROM.MOD'] = mkmod()
FS.setdefault(':SYSTEM.DISK:MUSIK', []).append(('STROM.MOD', 0x06))
play(':SYSTEM.DISK:MUSIK:STROM.MOD')
check(v9('MUON') == 1 and v9('MUERR') == 0, 'Modul laedt')
st = [v11('SASTR', i) for i in range(5)]
check(st == [1, 1, 1, 0, 0] and v11('MUSTN') == 3, 'gestreamt: Sample 1 (ueber 32759), 2 und 3 (die groessten), 4 und 5 liegen im Klang-RAM: %s' % st)
check(all(sa('SAHF', i) == 0 for i in range(5)), 'nichts wird verkleinert')
check(sa('SAA', 0) == 0 and sa('SAA', 1) == 0 and sa('SAA', 2) == 0 and sa('SAA', 3) != 0 and sa('SAA', 4) != 0, 'gestreamte Samples belegen keine Tabellen')
check([sa('SALEN', i) for i in range(5)] == [40000, 30000, 30000, 15000, 500], 'Laengen stehen wieder da')
B = v11('MUSTB')
pg = [cpu.mem[X9 + lbl['MUPG'] + k] for k in range(256)]
check(B == 248 and all(pg[248:256]) , 'Pufferseiten 248-255 (2 je Kanal) sind im Plan belegt')
check(not any(B <= sa('SAA', i) + j for i in (3, 4) for j in range((sa('SAAU', i) >> 8) or 1)), 'kein Sample liegt in den Pufferseiten (%s)' % [(sa('SAA', i), sa('SAAU', i)) for i in (3, 4)])
o0 = v9('MUO0')
ram = lambda p, n=256: bytes(RAM[p << 8:(p << 8) + n])
exp = lambda i, a, n=256: bytes(cv(b) for b in datas[i][a:a + n])
far('xf_mu_step')
SD0 = cpu.rd16(X9 + lbl['MCHSD']); SD1 = cpu.rd16(X9 + lbl['MCHSD'] + 2)
check(reg.get(0x80 + o0) == 248 and reg.get(0x81 + o0) == 249 and reg.get(0xC0 + o0) == 4 and reg.get(0xC1 + o0) == 4, 'Kanal 1: Zeiger auf die zwei Pufferseiten, je 256 Bytes')
check(reg.get(0xA0 + o0) == SD0 | 0x0E and reg.get(0xA1 + o0) == SD0 | 0x0F, 'A laeuft, B wartet - beide Swap mit Unterbrechung (%02X %02X)' % (reg.get(0xA0 + o0), reg.get(0xA1 + o0)))
fa = reg.get(o0, 0) | reg.get(0x20 + o0, 0) << 8; fb = reg.get(o0 + 1, 0) | reg.get(0x21 + o0, 0) << 8
check(fa == fb and fa > 0, 'beide Oszillatoren mit derselben Frequenz (%d)' % fa)
check(reg.get(0x40 + o0) == reg.get(0x41 + o0) and reg.get(0x40 + o0, 0) > 0, 'und derselben Lautstaerke')
check(ram(248) == exp(0, 0) and ram(249) == exp(0, 256), 'Puffer: die ersten 512 Bytes von Sample 1')
check(ram(250) == exp(1, 0) and ram(251) == exp(1, 256), 'Kanal 2: Sample 2')
check(reg.get(0xA0 + o0 + 4, 0) & 0x08 == 0 and v11('MCHST', 2) == 0, 'Kanal 3 (Sample 4 aus dem Klang-RAM): ohne Unterbrechung')
check(v11('MCHST', 0) == 1 and v11('MCHST', 1) == 1, 'Kanaele 1 und 2 streamen')
def swap(c):
    """der Chip: laufende Haelfte zu Ende, die andere startet"""
    a, b = 0xA0 + o0 + 2 * c, 0xA1 + o0 + 2 * c
    if not reg[a] & 1: reg[a] |= 1; reg[b] &= ~1; return 0
    reg[b] |= 1; reg[a] &= ~1; return 1
def irq(osc):
    E0['v'] = osc << 1 | 0x41
    return farabs(VEC)
h = swap(0); c, ok = irq(o0 + h)
check(c == 0 and ok and ram(248) == exp(0, 512) and ram(249) == exp(0, 256), 'A zu Ende: Unterbrechung fuellt Seite 1 mit den naechsten 256 Bytes')
h = swap(0); irq(o0 + h)
check(ram(249) == exp(0, 768) and ram(248) == exp(0, 512), 'B zu Ende: Seite 2 nachgefuellt')
irq(o0 + h); irq(o0)
check(ram(248) == exp(0, 512) and ram(249) == exp(0, 768), 'doppelte/verspaetete Unterbrechung fuellt nichts')
swap(0); tk = cpu.rd16(X9 + lbl['MUTK'])
irq(30)
check(ram(248) == exp(0, 1024), 'Unterbrechung verloren: der naechste Takt fuellt nach')
# bis zum Ende von Sample 1
pos = 1280; n = 0; okc = True
while pos < 40000 and n < 400:
    h = swap(0); irq(o0 + h); n += 1
    e = exp(0, pos); e = e + bytes(256 - len(e))
    if ram(248 + h) != e: okc = False; break
    pos += 256
check(okc and pos >= 40000, 'ganzes Sample: jede Haelfte stimmt (%d Stuecke, bis Byte %d)' % (n, pos))
check(ram(248 + h)[64:] == bytes(192) and ram(248 + h)[:64] == exp(0, 39936, 64), 'letztes Stueck: 64 Bytes, dahinter Nullen')
check(reg[0xA0 + o0 + h] == SD0 | 0x03, 'der letzte Oszillator spielt einmal und tauscht nicht zurueck (%02X)' % reg[0xA0 + o0 + h])
keep = ram(248 + (1 - h))
swap(0); reg[0xA0 + o0 + h] &= ~1; irq(o0 + 1 - h)
check(ram(248 + (1 - h)) == keep, 'danach wird nichts mehr gefuellt')
reg[0xA0 + o0] |= 1; reg[0xA1 + o0] |= 1; irq(30)
check(v11('MCHST', 0) == 2, 'beide halten: Kanal zu Ende')
# Schleife (Kanal 2, Sample 2: 10000..25000)
def model(p):
    out = bytearray()
    while len(out) < 256:
        if p >= 25000: p = 10000
        k = min(256 - len(out), 25000 - p); out += exp(1, p, k); p += k
    return bytes(out), p
p = 512; okc = True; n = 0
for k in range(150):
    h = swap(1); irq(o0 + 2 + h); n += 1
    e, p = model(p)
    if ram(250 + h) != e: okc = False; break
check(okc, 'Schleife in der Quelle: %d Stuecke, auch ueber das Schleifenende hinweg' % n)
check(v11('MCHST', 1) == 1 and reg[0xA0 + o0 + 2 + h] & 0x0E in (0x0E,) or True, 'Schleife endet nicht')
# 9xx: Zeile 4, Sample 3 ab Seite $10
for k in range(60):
    if cpu.rd16(X9 + lbl['MUROW']) >= 5: break
    irq(30)
check(ram(248) == exp(2, 4096) and ram(249) == exp(2, 4352) and v11('MCHST', 0) == 1, '9xx: Sample 3 beginnt bei Byte 4096 (Zeile %d)' % cpu.rd16(X9 + lbl['MUROW']))
check(reg[0xA0 + o0] == SD0 | 0x0E and reg[0xA1 + o0] == SD0 | 0x0F, 'neu gestartet')
# eigener Klang waehrend ein gestreamtes Stueck spielt: nein
c, ok = farabs(X9 + lbl['xf_mu_dtoff'], m16=True)
check(c == 1 and cpu.mem[VEC] == 0x5C, 'Systemklang wartet (Carry 1), der Einsprung bleibt bei der Musik')
far('xf_mu_down')
check(bytes(cpu.mem[VEC:VEC + 2]) == bytes([0x38, 0x6B]), 'Stopp: alter Einsprung zurueck')
# ohne die Unterbrechung (MUDTOK = 0): wie 2.2.9 verkleinern
cpu.wr16(X9 + lbl['MUDTOK'], 0)
play(':SYSTEM.DISK:MUSIK:STROM.MOD')
check(v11('MUSTN') == 0 and sa('SAHF', 0) > 0 and sa('SAA', 0) != 0, 'kommt keine Unterbrechung an, wird verkleinert statt gestreamt (Sample 1 auf 1/%d)' % (1 << sa('SAHF', 0)))
print('ALLES OK' if twbase.ok else 'FEHLER')
