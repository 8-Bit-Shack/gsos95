# 2.1.79: AppleSqueezer-RAM-Disk-Treiber ASRAMDISK (asram/asram.s) im Emulator:
# Laden mit Verschiebung, AppleSqueezer-Register und XRAM-Fenster nachgebildet.
# Prueft den korrigierten Treiber und zeigt die Fehler des Originals (DRIVER.A).
import sys, os
from emu import CPU, run
ORIG = sys.argv[1] if len(sys.argv) > 1 else '/tmp/asq/asram_a.bin'
NEU = 'asram/ASRAMDISK'
fails = 0
def check(c, t):
    global fails
    print(('ok   ' if c else 'FEHLER ') + t)
    if not c: fails += 1

def load(cpu, path, base):
    d = open(path, 'rb').read()
    i = 0x40; assert d[i] == 0xF2
    ln = int.from_bytes(d[i+1:i+5], 'little'); code = bytearray(d[i+5:i+5+ln]); p = i+5+ln
    while d[p] == 0xF7:
        L = int.from_bytes(d[p+1:p+5], 'little'); typ = d[p+5]; body = d[p+6:p+5+L]
        page = 0; q = 0
        while q < len(body):
            b = body[q]; q += 1
            if b & 0x80: page += b & 0x7F; continue
            for k in range(b + 1):
                o = page * 256 + body[q]; q += 1
                if typ == 0:
                    v = (int.from_bytes(code[o:o+2], 'little') + base) & 0xFFFF; code[o:o+2] = v.to_bytes(2, 'little')
                else:
                    v = (int.from_bytes(code[o:o+3], 'little') + base) & 0xFFFFFF; code[o:o+3] = v.to_bytes(3, 'little')
            page += 1
        p += 5 + L
    while d[p] == 0xF5:
        L, sh = d[p+1], d[p+2]; o = int.from_bytes(d[p+3:p+5], 'little'); ref = int.from_bytes(d[p+5:p+7], 'little')
        assert sh == 0xF0
        v = ((ref + base) >> 16).to_bytes(L, 'little'); code[o:o+L] = v; p += 7
    assert d[p] == 0
    cpu.mem[base:base+len(code)] = code
    dib = base + int.from_bytes(code[0:2], 'little')
    return dib

class Rig:
    def __init__(s, path, core=27, present=True):
        s.cpu = cpu = CPU(None)
        s.present, s.core = present, core
        s.xram = {}; s.reg = [0, 0, 0, 0]; s.cross = 0; s.wrap = False
        s.base = 0x051230
        s.dib = load(cpu, path, s.base)
        s.entry = cpu.rd16(s.dib + 4) | (cpu.mem[s.dib + 6] << 16)
        s.tasks = []; s.dsw = 0; s.gsos = []; s.vol_err = 0x52
        o_rd, o_wr = cpu.rd, cpu.wr
        def rd(a):
            a &= 0xFFFFFF
            if s.present and 0xE20000 <= a <= 0xE2000F:
                return {0x0A: 1, 0x0C: s.core}.get(a & 0xF, 0)
            if s.present and a == 0xE30008:
                if s.wrap: s.cross += 1
                v = s.xram.get(s.adr(), 0); s.inc(); return v
            if a == 0xE0C061: return s.oa
            return o_rd(a)
        def wr(a, v):
            a &= 0xFFFFFF
            if s.present and a in (0xE30000, 0xE30002, 0xE30004, 0xE30006):
                s.reg[(a & 0xF) // 2] = v & 0xFF; s.wrap = False; return
            if s.present and a == 0xE30008:
                if s.wrap: s.cross += 1
                s.xram[s.adr()] = v & 0xFF; s.inc(); return
            o_wr(a, v)
        cpu.rd, cpu.wr = rd, wr
        s.oa = 0
    def adr(s):
        m, a0, a8, a16 = s.reg
        return (m << 24) | (a16 << 16) | (a8 << 8) | a0
    def inc(s):
        m, a0, a8, a16 = s.reg
        lo = ((a16 << 16) | (a8 << 8) | a0) + 1
        if lo > 0xFFFFFF: s.wrap = True     # naechster Zugriff laeuft ueber das Bankende
        lo &= 0xFFFFFF
        s.reg = [m, lo & 0xFF, (lo >> 8) & 0xFF, lo >> 16]
    def go(s, pc24, A, stop=0x00FF00, limit=60_000_000):
        c = s.cpu
        c.E = 0; c.M = 0; c.XF = 0; c.DBR = 0x07; c.D = 0x0B00; c.S = 0x01F0
        c.push(stop >> 16); c.push16((stop - 1) & 0xFFFF)
        c.PBR = pc24 >> 16; c.PC = pc24 & 0xFFFF; c.A = A
        for _ in range(limit):
            here = (c.PBR << 16) | c.PC
            if here == stop: return True
            if here == 0xE10000: s.tool()
            elif here == 0x01FC90: s.dsw += 1; s.rtl()
            elif here == 0xE100B0: s.os()
            else: c.step()
        raise SystemExit('Zeitlimit')
    def rtl(s):
        c = s.cpu; lo = c.pull16(); b = c.pull(); c.PC = (lo + 1) & 0xFFFF; c.PBR = b
    def tool(s):
        c = s.cpu; lo = c.pull16(); b = c.pull()
        if c.X == 0x0907:
            a = c.pull16(); bk = c.pull16(); s.tasks.append((bk << 16) | a)
        c.A = 0; c.C = 0; c.push(b); c.push16(lo); s.rtl()
    def os(s):
        c = s.cpu; lo = c.pull16(); b = c.pull()
        num = c.pull16(); pa = c.pull16(); pb = c.pull16(); parm = (pb << 16) | pa
        err = s.vol_err if num == 0x2008 else 0
        s.gsos.append((num, parm, err))
        c.A = err; c.C = 1 if err else 0; c.push(b); c.push16(lo); s.rtl()
    def call(s, num, **dp):
        c = s.cpu
        for k in range(0x00, 0x40): c.mem[0x0B00 + k] = 0
        for k, v in dp.items():
            off = {'buf': 4, 'req': 8, 'blk': 0x10, 'bsz': 0x14, 'code': 0x16}[k]
            for j in range(4 if k in ('buf', 'req', 'blk') else 2): c.mem[0x0B00 + off + j] = (v >> (8 * j)) & 0xFF
        s.go(s.entry, num)
        err = c.A & 0xFFFF
        xfer = int.from_bytes(c.mem[0x0B0C:0x0B10], 'little')
        return err, c.C, xfer
    def name(s):
        n = s.cpu.mem[s.dib + 0x0E]; return bytes(s.cpu.mem[s.dib + 0x0F:s.dib + 0x0F + n]).decode()

BUF = 0x061000
def pattern(n):
    return bytes(((i * 7 + (i >> 9) * 13 + 1) & 0xFF) for i in range(n * 512))

def suite(path, neu):
    tag = 'neu ' if neu else 'alt '
    r = Rig(path); c = r.cpu
    e, cf, _ = r.call(0)
    check(e == 0 and r.name() == 'ASRAMDISK', tag + 'Start mit AppleSqueezer, Name %r' % r.name())
    check(len(r.tasks) == 1, tag + 'Format-Aufgabe angemeldet')
    if neu: check(c.DBR == 0x07, tag + 'Datenbank-Register erhalten')
    # 4 Bloecke ueber die 16-MB-Grenze (Block 32767 -> 32768) schreiben
    data = pattern(4)
    c.mem[BUF:BUF + len(data)] = data
    e, cf, x = r.call(3, buf=BUF, req=4 * 512, blk=32766, bsz=512)
    check(e == 0 and x == 2048, tag + 'Schreiben 4 Bloecke ab 32766 (Fehler %02X, %d Bytes)' % (e, x))
    ok = all(r.xram.get(32766 * 512 + i) == data[i] for i in range(len(data)))
    check(ok == neu, tag + 'Bloecke 32768/32769 %s in Hauptbank $01' % ('liegen' if ok else 'liegen NICHT'))
    check((r.cross == 0) == neu, tag + 'Laeufe ueber das Bankende: %d' % r.cross)
    if not ok:
        hit = sum(1 for i in range(1024) if r.xram.get(i) == data[1024 + i])
        print('     -> %d von 1024 Bytes landeten in Block 0/1 (Bank $00, Adresse 0)' % hit)
    c.mem[BUF:BUF + len(data)] = bytes(len(data))
    e, cf, x = r.call(2, buf=BUF, req=4 * 512, blk=32766, bsz=512)
    check(e == 0 and bytes(c.mem[BUF:BUF + len(data)]) == data, tag + 'Zuruecklesen gleich')
    # Ende des Laufwerks
    before = len(r.xram)
    e, cf, x = r.call(3, buf=BUF, req=2 * 512, blk=65535, bsz=512)
    if neu: check(e == 0x2D and len(r.xram) == before, tag + 'Block 65535 + 2 abgewiesen ($%02X)' % e)
    else: check(e == 0, tag + 'Block 65535 + 2 angenommen, schreibt hinter die 32 MB (Fehler %02X)' % e)
    e, cf, x = r.call(2, buf=BUF, req=0, blk=5, bsz=512)
    if neu: check(e == 0 and x == 0, tag + 'Anzahl 0: kein Fehler')
    else: check(e == 0x2C, tag + 'Anzahl 0 meldet $%02X' % e)
    if neu:
        e, cf, x = r.call(2, buf=BUF, req=0x2000000, blk=0, bsz=512)
        check(e == 0x2C, tag + '32 MB auf einmal abgewiesen ($%02X)' % e)
    else:
        print('     alt: 32 MB auf einmal -> Zaehler wird 0, Schleife 65536 Bloecke (nicht ausgefuehrt)')
    e, cf, x = r.call(2, buf=BUF, req=512, blk=0x10000, bsz=512)
    check(e == 0x2D, tag + 'Block 65536 abgewiesen ($%02X)' % e)
    e, cf, x = r.call(2, buf=BUF, req=300, blk=0, bsz=512)
    check(e == 0x2C, tag + 'krumme Anzahl abgewiesen ($%02X)' % e)
    # Status
    e, cf, x = r.call(5, buf=BUF, req=6, code=0)
    st = c.rd16(BUF); blks = c.rd16(BUF + 2) | (c.rd16(BUF + 4) << 16)
    check(e == 0 and x == 6 and st == 0x10 and blks == 0x10000, tag + 'Status: $%04X, %d Bloecke' % (st, blks))
    e, cf, x = r.call(5, buf=BUF, req=2, code=7)
    check(e == 0x21, tag + 'unbekannter Status $21')
    # Formatieren ohne Apfeltaste: nur Rueckkehr
    n = len(r.xram)
    e, cf, x = r.call(6, buf=BUF, req=0, code=1)
    check(e == 0 and len(r.xram) == n, tag + 'Formatieren ohne Apfeltaste loescht nichts')
    # Aufgabe: Volume-Fehler $57 (doppelter Name) darf nicht formatieren
    for ve, want in ((0x57, False), (0x27, False), (0x52, True), (0, False)):
        r.gsos = []; r.vol_err = ve
        r.go(r.tasks[0], 0)
        fmt = any(g[0] == 0x2024 for g in r.gsos)
        if neu: check(fmt == want, tag + 'Aufgabe bei Volume-Fehler $%02X: %s' % (ve, 'formatiert' if fmt else 'formatiert nicht'))
        else: print('     alt: Volume-Fehler $%02X -> %s' % (ve, 'FORMATIERT' if fmt else 'nichts'))
        if fmt:
            pa = [g[1] for g in r.gsos if g[0] == 0x2024][0]
            dv = c.rd16(pa + 2) | (c.mem[pa + 4] << 16); vn = c.rd16(pa + 6) | (c.mem[pa + 8] << 16)
            s = lambda a: bytes(c.mem[a + 2:a + 2 + c.rd16(a)]).decode()
            check(s(dv) == '.ASRAMDISK' and s(vn) == ':AppleSqueezer' and c.rd16(pa + 12) == 1, tag + 'Format: %s %s ProDOS' % (s(dv), s(vn)))
    # ohne AppleSqueezer
    r2 = Rig(path, present=False)
    e, cf, _ = r2.call(0)
    if neu: check(e == 0x28 and cf == 1 and not r2.tasks, tag + 'ohne AppleSqueezer: Start meldet $%02X' % e)
    else: check(e == 0, tag + 'ohne AppleSqueezer: Start meldet trotzdem Erfolg, Name %r' % r2.name())
    r3 = Rig(path, core=5)
    e, cf, _ = r3.call(0)
    if neu: check(e == 0x28, tag + 'alter Kern 5: Start meldet $%02X' % e)

if os.path.exists(ORIG):
    print('== Original DRIVER.A (Fehler werden erwartet)')
    suite(ORIG, False)
print('== korrigierter Treiber')
suite(NEU, True)
# 2.1.80: 224-MB-Variante (14 Hauptbaenke, HFS) und Control $8000
print('== 224 MB')
r = Rig('asram/ASRAM224'); c = r.cpu
e, cf, _ = r.call(0)
check(e == 0, '224: Start')
data = pattern(4)
c.mem[BUF:BUF + len(data)] = data
e, cf, x = r.call(3, buf=BUF, req=4 * 512, blk=65534, bsz=512)
ok = all(r.xram.get(65534 * 512 + i) == data[i] for i in range(len(data)))
check(e == 0 and ok and r.cross == 0, '224: Bloecke 65534..65537 ueber die Grenze Bank 1/2 richtig')
e, cf, x = r.call(3, buf=BUF, req=2 * 512, blk=458750, bsz=512)
ok = all(r.xram.get(458750 * 512 + i) == data[i] for i in range(1024))
check(e == 0 and ok and (458751 * 512) >> 24 == 13, '224: letzte Bloecke in Hauptbank $0D')
e, cf, x = r.call(3, buf=BUF, req=2 * 512, blk=458751, bsz=512)
check(e == 0x2D, '224: ueber das Ende abgewiesen ($%02X)' % e)
check(not any(a >> 24 >= 14 for a in r.xram), '224: nie Hauptbank $0E oder hoeher')
e, cf, x = r.call(5, buf=BUF, req=6, code=0)
blks = c.rd16(BUF + 2) | (c.rd16(BUF + 4) << 16)
check(blks == 458752, '224: Status %d Bloecke' % blks)
r.gsos = []; r.vol_err = 0x52
r.go(r.tasks[0], 0)
pa = [g[1] for g in r.gsos if g[0] == 0x2024][0]
check(c.rd16(pa + 12) == 6, '224: Formatieren mit HFS')
e, cf, x = r.call(6, buf=BUF, req=0, code=0x8000)
check(e == 0 and r.call(2, buf=BUF, req=512, blk=0, bsz=512)[0] == 0x2E and r.dsw == 1, 'Control $8000: naechster Zugriff meldet Datentraeger gewechselt')
print('ALLES OK' if fails == 0 else '%d FEHLER' % fails)
