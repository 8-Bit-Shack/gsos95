#!/usr/bin/env python3
# 2.4.9: Defragmentieren einer DOS-3.3-Diskette (ui12.inc dz_*). Zufaellig gefuellte, zerstueckelte
# Diskette mit Datei ueber zwei Spur-/Sektorlisten, Textdatei mit Luecke, geloeschter Datei.
from twbase import *
import twbase, t3, os, sys, random
seed = int(sys.argv[1]) if len(sys.argv) > 1 else 1
rnd = random.Random(seed)
LO = [0, 13, 11, 9, 7, 5, 3, 1]; HI = [14, 12, 10, 8, 6, 4, 2, 15]
dsk = bytearray(35 * 16 * 256)                      # DOS-Reihenfolge
def sec(d, t, s): return d[(t * 16 + s) * 256:(t * 16 + s + 1) * 256]
def put(d, t, s, b): d[(t * 16 + s) * 256:(t * 16 + s + 1) * 256] = bytes(b) + bytes(256 - len(b))
used = set((t, s) for t in range(3) for s in range(16)) | set((17, s) for s in range(16))
for i, b in enumerate(os.urandom(0)): pass
for t in range(3):
    for s in range(16): put(dsk, t, s, bytes([0xD0 + t, s]) * 128)       # "DOS"
free = [(t, s) for t in range(3, 35) for s in range(16) if (t, s) not in used]
rnd.shuffle(free)                                    # zerstueckelt: Sektoren kreuz und quer
def take():
    p = free.pop(); used.add(p); return p
cat = []                                             # (name, typ, tsl0, nsect, sektoren)
want = {}
def addfile(name, nsec, hole=None):
    data = [bytes(rnd.randrange(256) for _ in range(256)) for _ in range(nsec)]
    if hole is not None: data[hole] = None
    tsls = []; pairs = []
    for i in range(0, nsec, 122):
        ts = take(); tsls.append(ts)
        pp = []
        for d in data[i:i + 122]:
            if d is None: pp.append((0, 0))
            else: p = take(); put(dsk, p[0], p[1], d); pp.append(p)
        pairs.append(pp)
    for i, ts in enumerate(tsls):
        b = bytearray(256)
        if i + 1 < len(tsls): b[1], b[2] = tsls[i + 1]
        b[5] = (i * 122) & 255; b[6] = (i * 122) >> 8
        for k, p in enumerate(pairs[i]): b[0x0C + 2 * k], b[0x0D + 2 * k] = p
        put(dsk, ts[0], ts[1], b)
    cat.append([name, 0x04, tsls[0], nsec + len(tsls)]); want[name] = data
addfile('HELLO', 3); addfile('GROSS', 150); addfile('WEG', 20); addfile('TEXT', 12, hole=5)
for i in range(8): addfile('D%d' % i, rnd.choice([1, 2, 5, 9, 17, 30]))
addfile('WEG2', 9)
for n in ('WEG', 'WEG2'):                             # loeschen: Sektoren frei, Eintrag $FF
    e = [c for c in cat if c[0] == n][0]; e.append('del'); del want[n]
def filesecs(d, t, s):
    out = []; data = []
    n = 0
    while t:
        n += 1; assert n < 600
        out.append((t, s)); b = sec(d, t, s)
        for k in range(122):
            p = (b[0x0C + 2 * k], b[0x0D + 2 * k])
            if p[0] == 0: data.append(None)
            else: out.append(p); data.append(bytes(sec(d, *p)))
        t, s = b[1], b[2]
    while data and data[-1] is None: data.pop()
    return out, data
for c in cat:
    if c[-1] == 'del':
        for p in filesecs(dsk, *c[2])[0]: used.discard(p)
# Katalog: Spur 17, Sektor 15 abwaerts
ents = cat[:]
for ci, s in enumerate(range(15, 0, -1)):
    b = bytearray(256)
    if s > 1: b[1], b[2] = 17, s - 1
    for k in range(7):
        if not ents: break
        c = ents.pop(0); o = 0x0B + 35 * k
        b[o], b[o + 1] = c[2]; b[o + 2] = c[1]
        nm = c[0].encode().ljust(30); b[o + 3:o + 33] = bytes(x | 0x80 for x in nm)
        b[o + 33] = c[3] & 255; b[o + 34] = c[3] >> 8
        if c[-1] == 'del': b[o + 32] = b[o]; b[o] = 0xFF
    put(dsk, 17, s, b)
v = bytearray(256); v[1], v[2], v[3] = 17, 15, 3; v[6] = 254; v[0x27] = 122; v[0x30] = 18; v[0x31] = 1; v[0x34] = 35; v[0x35] = 16; v[0x36], v[0x37] = 0, 1
def vbit(v, t, s, free):
    o = 0x38 + 4 * t + (0 if s >= 8 else 1); m = 1 << (s & 7)
    v[o] = (v[o] | m) if free else (v[o] & ~m)
for t in range(35):
    for s in range(16): vbit(v, t, s, (t, s) not in used)
put(dsk, 17, 0, v)
def toblocks(d):
    out = bytearray()
    for b in range(280):
        t, i = b >> 3, b & 7
        out += sec(d, t, LO[i]) + sec(d, t, HI[i])
    return out
def todos(blk):
    d = bytearray(35 * 16 * 256)
    for b in range(280):
        t, i = b >> 3, b & 7
        put(d, t, LO[i], blk[b * 512:b * 512 + 256]); put(d, t, HI[i], blk[b * 512 + 256:b * 512 + 512])
    return d
def catalog(d):
    out = {}; t, s = sec(d, 17, 0)[1], sec(d, 17, 0)[2]; n = 0
    while t:
        n += 1; assert n < 40
        b = sec(d, t, s)
        for k in range(7):
            o = 0x0B + 35 * k
            if b[o] in (0, 0xFF): continue
            out[bytes(x & 0x7F for x in b[o + 3:o + 33]).decode().strip()] = (b[o], b[o + 1])
        t, s = b[1], b[2]
    return out
def vfree(d, t, s):
    v = sec(d, 17, 0); o = 0x38 + 4 * t + (0 if s >= 8 else 1); return bool(v[o] & (1 << (s & 7)))
def order(p): return ((p[0] - 3) % 35) * 16 + (15 - p[1])      # Reihenfolge der neuen Anordnung
def pruefe(d, lab, fertig):
    c = catalog(d); seen = {}; ok = 0; stueck = 0; dbl = 0; frei = 0
    for n, ts in c.items():
        secs, data = filesecs(d, *ts)
        if n in want:
            w = want[n][:]
            while w and w[-1] is None: w.pop()
            if data == w: ok += 1
        for p in secs:
            if p in seen: dbl += 1
            seen[p] = n
            if vfree(d, *p): frei += 1
        o = [order(p) for p in secs]
        fix = [order((t, s)) for t in range(35) for s in range(16) if not vfree(d, t, s) and (t, s) not in secs]
        # am Stueck: zwischen erstem und letztem Sektor liegt nur Eigenes oder Festes, in aufsteigender Folge
        if o == sorted(o) and all((q in o) or (q in fix) for q in range(o[0], o[-1] + 1)): stueck += 1
    verl = sum(1 for t in range(3, 35) for s in range(16) if t != 17 and not vfree(d, t, s) and (t, s) not in seen)
    print(lab, 'Dateien', len(c), 'inhaltsgleich', ok, 'am Stueck', stueck, 'doppelt', dbl, 'benutzt aber frei', frei, 'belegt ohne Datei', verl)
    check(len(c) == len(want) and ok == len(want) and dbl == 0 and frei == 0 and verl == 0, lab + ': alle Dateien heil, Belegung stimmt')
    if fertig: check(stueck == len(want), lab + ': jede Datei am Stueck')
    return stueck
base = toblocks(dsk)
assert todos(base) == dsk
s0 = pruefe(dsk, 'vorher', False)
cpu = boot(); settle()
def tools(n):
    g, n = {0:(0,0),1:(0,1),2:(1,0),3:(1,1),4:(0,2),5:(0,3),6:(1,2),7:(1,3),8:(1,4),9:(1,5),10:(0,4),11:(0,5),12:(1,6),13:(1,7),14:(1,8),15:(1,9)}[n]
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
tools(6)
click(2 + 176 + 10, 4 + 159 + 5)
key(0x15); key(0x08); key(0x1B)
t3.DISKS[1] = bytearray(base); t3.DEVINFO[1] = (0x0004, 280, 4); t3.VOLFREE[1] = 100; t3.VOLFS[1] = int(os.environ.get('FS', 2))
tools(9)
X8 = 0x350000; X12 = 0x390000
check(w('WIN') == 32 and cpu.rd16(X8 + lbl['SKM']) == 2, 'Defragmentieren offen')
print('SKEST', cpu.rd16(X8 + lbl['SKEST']), 'SKTOT', cpu.rd16(X8 + lbl['SKTOT']))
wr = []
FEHL = int(os.environ.get('SCHREIBFEHLER', 0))
def onwrite(dv, b):
    if dv == 1:
        wr.append(b)
        if FEHL and len(wr) >= FEHL: return True
    return False
t3.BADWRITE = onwrite
if os.environ.get('KAPUTT'):                         # Verweis auf einen freien Sektor: nichts anfassen
    d = todos(t3.DISKS[1]); ts = catalog(d)['D3']; b = sec(d, *ts); p = free[0]
    b2 = bytearray(b); b2[0x0C], b2[0x0D] = p; put(d, ts[0], ts[1], b2); t3.DISKS[1] = bytearray(toblocks(d)); base = bytes(t3.DISKS[1])
key(0x0D)
if not os.environ.get('KAPUTT'):
    d0 = todos(t3.DISKS[1]); ab = []
    for b in range(280):
        tt, i = b >> 3, b & 7
        u = (not vfree(d0, tt, LO[i])) + (not vfree(d0, tt, HI[i]))
        if cpu.mem[X8 + lbl['SKC'] + b] != u: ab.append(b)
    check(not ab and cpu.rd16(X8 + lbl['SKNC']) == 280 and not wr, 'schon bei der Rueckfrage zeigt die Karte die echte Belegung (falsch: %s)' % ab[:8])
    render(cpu, 'tdos33_v.png', 3)
key(ord('n'))
t3.BADWRITE = None
res = cpu.rd16(X12 + lbl['DZRES'])
print('DZRES', res, 'Dateien', cpu.rd16(X12 + lbl['DZNF']), 'geschriebene Bloecke', cpu.rd16(X12 + lbl['DZNW']), len(wr), 'SKASK', cpu.rd16(X8 + lbl['SKASK']))
render(cpu, 'tdos33_0.png', 3)
dd = todos(t3.DISKS[1])
if os.environ.get('KAPUTT'):
    check(res == 3 and not wr and bytes(t3.DISKS[1]) == base, 'fehlerhafter Katalog: gemeldet, nichts geschrieben')
elif FEHL:
    check(res == 5, 'Schreibfehler gemeldet')
else:
    check(res == 1 and len(wr) == cpu.rd16(X12 + lbl['DZNW']) and wr, 'fertig gemeldet, Bloecke geschrieben')
    pruefe(dd, 'nachher', True)
    check(bytes(dd[:3 * 4096]) == bytes(dsk[:3 * 4096]), 'DOS-Spuren 0-2 unveraendert')
    # Karte: Kaestchen = Block
    ab = []
    for b in range(280):
        t, i = b >> 3, b & 7
        u = (not vfree(dd, t, LO[i])) + (not vfree(dd, t, HI[i]))
        if cpu.mem[X8 + lbl['SKC'] + b] != u: ab.append(b)
    check(not ab and cpu.rd16(X8 + lbl['SKNC']) == 280, 'Karte zeigt die neue Belegung (falsch: %s)' % ab[:8])
    key(0x20)
    check(cpu.rd16(X8 + lbl['SKASK']) == 0, 'Taste raeumt die Ergebniszeile weg')
    # zweiter Lauf: nichts mehr zu tun
    wr.clear(); t3.BADWRITE = onwrite
    key(0x0D); key(ord('n'))
    t3.BADWRITE = None
    check(cpu.rd16(X12 + lbl['DZRES']) == 2 and not wr, 'zweiter Lauf: schon alles am Stueck, nichts geschrieben')
    check(cpu.rd16(X12 + lbl['DZH']) == 0 and cpu.rd16(X12 + lbl['DZH'] + 2) == 0, 'Speicher wieder frei')
print('ALLES OK' if not twbase.FEHLER else 'FEHLER') if hasattr(twbase, 'FEHLER') else None
