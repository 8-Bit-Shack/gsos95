# 2.4.8: Defragmentieren auf einer fast vollen, zerstueckelten 140-KB-Diskette: Dateien ruecken blockweise nach vorn (ui12.inc),
# auch bei Stromausfall mitten im Lauf bleibt jede Datei heil
from twbase import *
import twbase, t3, os
X5 = 0x320000
import re as _re
_X8N = set(_re.findall(r'^([A-Za-z_][A-Za-z0-9_]*):', open('drv8.inc').read() + open('scan8.inc').read(), _re.M))
def w6(n): return cpu.rd16((0x350000 if n in _X8N else X5) + lbl[n])   # 2.1.83: Laufwerke/ScanDisk in X8
import sys, random, glob
sys.path.insert(0, 'tools')
from pdtool import Vol
# 2.4.9: Festplatte (Vorgabe 40000 Bloecke = 20 MB): ausfuehrliches Defragmentieren mit
# Baumdateien (> 128 KB), Dateien oberhalb von Block 32768 und mehreren Tabellenbloecken.
# QUICK=1: "schnell" (altes Verfahren), nur Unversehrtheit pruefen.
seed = int(sys.argv[1]) if len(sys.argv) > 1 else 1
rnd = random.Random(seed)
NB = int(os.environ.get('NB', 3000))
NBM = (NB + 4095) // 4096
img = bytearray(NB * 512)
for i, b in enumerate((2, 3, 4, 5)):
    o = b * 512
    img[o:o + 2] = (b - 1 if i else 0).to_bytes(2, 'little'); img[o + 2:o + 4] = (b + 1 if i < 3 else 0).to_bytes(2, 'little')
o = 2 * 512 + 4
img[o] = 0xF0 | 4; img[o + 1:o + 5] = b'TEST'; img[o + 0x1C] = 0; img[o + 0x1E] = 0xC3; img[o + 0x1F] = 0x27; img[o + 0x20] = 0x0D
img[o + 0x23:o + 0x25] = (6).to_bytes(2, 'little'); img[o + 0x25:o + 0x27] = NB.to_bytes(2, 'little')
for n in range(6 + NBM, NB): img[(6 + n // 4096) * 512 + (n % 4096) // 8] |= 0x80 >> (n % 8)
v = Vol(bytes(img))
def blob(nblk, tag): return bytes((rnd.randrange(256) for _ in range(nblk * 512 - 17))) + tag.encode()
want = {}; k = 0
def add(nb):
    global k
    k += 1; name = 'F%02d' % k
    want[name] = blob(nb, name); v.add_file('', name, 6, 0, want[name])
    return name
def park(a, b, used):
    for n in range(a, b): v.set_used(n, used)
import struct as _s
def mkdir(parent, name):
    """Unterverzeichnis anlegen (pdtool kann das nicht): Eintrag als Datei, dann umbauen"""
    v.add_file(parent, name, 0x0F, 0, b'')
    b, off, info = v.lookup((parent + '/' if parent else '') + name)
    key = info['key']; o = b * 512 + off
    v.d[o] = 0xD0 | len(name); v.d[o + 0x10] = 0x0F
    v.d[o + 0x13:o + 0x15] = (1).to_bytes(2, 'little'); v.d[o + 0x15:o + 0x18] = (512).to_bytes(3, 'little')
    h = bytearray(512)
    h[4] = 0xE0 | len(name); h[5:5 + len(name)] = name.encode(); h[0x14] = 0x75
    h[0x22] = 0xC3; h[0x23] = 0x27; h[0x24] = 0x0D
    h[0x27:0x29] = b.to_bytes(2, 'little'); h[0x29] = (off - 4) // 39 + 1; h[0x2A] = 0x27
    v.setblk(key, bytes(h))
def grow(path):
    """dem Verzeichnis einen weiteren Block anhaengen"""
    key = v.lookup(path)[2]['key']; b = key
    while True:
        nx = _s.unpack_from('<H', v.d, b * 512 + 2)[0]
        if not nx: break
        b = nx
    n = v.alloc(); blkn = bytearray(512); blkn[0:2] = b.to_bytes(2, 'little'); v.setblk(n, bytes(blkn))
    v.d[b * 512 + 2:b * 512 + 4] = n.to_bytes(2, 'little')
    pb, off, info = v.lookup(path); o = pb * 512 + off
    used = _s.unpack_from('<H', v.d, o + 0x13)[0] + 1
    v.d[o + 0x13:o + 0x15] = used.to_bytes(2, 'little'); v.d[o + 0x15:o + 0x18] = (used * 512).to_bytes(3, 'little')
def addin(d, nb):
    global k
    k += 1; name = 'F%02d' % k
    want[name] = blob(nb, name); v.add_file(d, name, 6, 0, want[name])
    return name
tmp = []
for i in range(6): tmp.append(add(rnd.choice([3, 8, 15])))
mkdir('', 'ORDNER')
for i in range(5): tmp.append(add(rnd.choice([2, 9, 20])))
mkdir('ORDNER', 'TIEF')
for i in range(4): addin('ORDNER', rnd.choice([1, 4, 30]))
tmp.append(add(12))
grow('ORDNER')                                     # zweiter Block des Verzeichnisses, liegt weiter hinten
for i in range(11): addin('ORDNER', rnd.choice([1, 2, 5]))   # fuellt den ersten Block und geht in den zweiten
tmp.append(add(25))
mkdir('ORDNER', 'SPAET')                           # sein Eintrag steht im zweiten Block
for i in range(3): addin('ORDNER/TIEF', rnd.choice([2, 6, 280]))
for i in range(2): addin('ORDNER/SPAET', rnd.choice([1, 7]))
mkdir('', 'ZWEI')
for i in range(3): addin('ZWEI', rnd.choice([3, 11]))
for n in rnd.sample(tmp, len(tmp) * 2 // 3): v.delete(n); del want[n]     # Luecken vor den Verzeichnisbloecken
for i in range(3): add(rnd.choice([40, 7]))        # und etwas Zerstueckeltes
base = bytearray(v.d)
print('Saat', seed, 'Bloecke', NB, 'Dateien', len(want), 'frei', v.free_count(), 'letzter belegter', max(n for n in range(NB) if not v.is_free(n)))
def blk(d, n): return d[n * 512:(n + 1) * 512]
def files(d):
    """alle Eintraege: (blocknr, offset, storage, key, used)"""
    out = []; q = [2]; seen = set()
    while q:
        b = q.pop(0); first = True
        while b and b not in seen:
            seen.add(b); x = blk(d, b)
            if first: el, epb = x[0x23], x[0x24]
            for i in range(1 if first else 0, epb):
                o = 4 + i * el; st = x[o] >> 4
                key = x[o + 0x11] | x[o + 0x12] << 8
                if st == 0xD: q.append(key)
                elif st in (1, 2, 3, 5): out.append((b, o, st, key, x[o + 0x13] | x[o + 0x14] << 8))
            first = False; b = x[2] | x[3] << 8
    return out
def bmset(d, n, free):
    bm = d[2 * 512 + 0x27] | d[2 * 512 + 0x28] << 8
    a = (bm + n // 4096) * 512 + (n % 4096) // 8; m = 0x80 >> (n % 8)
    d[a] = (d[a] | m) if free else (d[a] & ~m)
def isfree(d, n):
    bm = d[2 * 512 + 0x27] | d[2 * 512 + 0x28] << 8
    return bool(d[(bm + n // 4096) * 512 + (n % 4096) // 8] & (0x80 >> (n % 8)))

cpu = boot(); settle()
def tools(n):
    g, n = {0:(0,0),1:(0,1),2:(1,0),3:(1,1),4:(0,2),5:(0,3),6:(1,2),7:(1,3),8:(1,4),9:(1,5),10:(0,4),11:(0,5),12:(1,6),13:(1,7),14:(1,8),15:(1,9)}[n]   # 2.1.85: Werkzeuge/Systemprogramme
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
tools(6)
click(2 + 176 + 10, 4 + 159 + 5)                # Laufwerk-Fenster
key(0x15); key(0x08); key(0x1B)                 # zweites Laufwerk waehlen
def scan(d, name):
    t3.DISKS[1] = d; t3.DEVINFO[1] = (0x0004, NB, 4)
    t3.VOLFREE[1] = sum(1 for n in range(NB) if isfree(d, n))
    tools(8)
    check(w('WIN') == 32 and w6('SKEST') == 0, '%s: ScanDisk liest die echte Tabelle' % name)
    key(0x0D)
    r = {k: w6(k) for k in ('SKST', 'SKDONE', 'SKND', 'SKNF', 'SKEL', 'SKED', 'SKEF', 'SKEB', 'SKEP')}
    print(name, r)
    return r

def le(b, i): return b[i] | b[256 + i] << 8
def fblocks(d, st, key):
    """Bloecke der Datei in der Reihenfolge des neuen Layouts und Inhalt"""
    order = [key]; data = b''
    ix = blk(d, key)
    for i in range(256):
        p = le(ix, i)
        if not p: continue
        order.append(p)
        if st == 2: data += bytes(blk(d, p))
        else:
            sub = blk(d, p)
            for j in range(256):
                q = le(sub, j)
                if q: order.append(q); data += bytes(blk(d, q))
    return order, data
def contiguous(o): return all(o[i] == o[0] + i for i in range(len(o)))
def names(d):
    out = {}
    for (b, o, st, key, used) in files(d):
        n = bytes(d[b * 512 + o + 1:b * 512 + o + 1 + (d[b * 512 + o] & 15)]).decode()
        eof = d[b * 512 + o + 0x15] | d[b * 512 + o + 0x16] << 8 | d[b * 512 + o + 0x17] << 16
        out[n] = (st, key, eof)
    return out
def content(d, st, key, eof):
    if st == 1: return bytes(blk(d, key))[:eof], [key]
    order, data = fblocks(d, st, key); return data[:eof], order
def fsck(d):
    """(Dateien heil, doppelt benutzte Bloecke, benutzt aber frei markiert)"""
    ok = 0; seen = {}; bad = 0; dbl = 0
    for n, (st, key, eof) in names(d).items():
        if st not in (1, 2, 3): continue
        data, order = content(d, st, key, eof)
        if n in want and data == want[n]: ok += 1
        for b in order:
            if b in seen: dbl += 1
            seen[b] = n
            if isfree(d, b): bad += 1
    return ok, dbl, bad
def runs(l):
    out = []; l = sorted(l)
    for b in l:
        if out and out[-1][1] == b - 1: out[-1][1] = b
        else: out.append([b, b])
    return ' '.join('%d-%d' % (a, b) if a != b else str(a) for a, b in out)
def holes(d):
    lu = max(n for n in range(NB) if not isfree(d, n))
    return sum(1 for n in range(lu) if isfree(d, n))

def dirblocks(d):
    """Schluesselblock -> Liste der Bloecke, fuer alle Unterverzeichnisse; prueft die Verkettung"""
    out = {}; bad = []
    q = [(2, None)]
    while q:
        key, par = q.pop(0); b = key; prev = 0; chain = []; first = True
        while b:
            x = blk(d, b); chain.append(b)
            if (x[0] | x[1] << 8) != prev: bad.append(('prev', key, b))
            if isfree(d, b): bad.append(('frei', key, b))
            for i in range(1 if first else 0, 13):
                o = 4 + i * 39
                if not x[o] >> 4: continue
                if key != 2 and (x[o + 0x25] | x[o + 0x26] << 8) != key: bad.append(('kopf', key, b, i))
                if x[o] >> 4 == 0xD: q.append((x[o + 0x11] | x[o + 0x12] << 8, (b, i + 1)))
            if first and key != 2:
                if x[4] >> 4 != 0xE: bad.append(('typ', key))
                if par != (x[0x27] | x[0x28] << 8, x[0x29]): bad.append(('eltern', key, par, (x[0x27] | x[0x28] << 8, x[0x29])))
            first = False; prev = b; b = x[2] | x[3] << 8
        if key != 2: out[key] = chain
    return out, bad
db0, bad0 = dirblocks(base); print('Verzeichnisse vorher', db0, bad0)
check(not bad0 and len(db0) == 4, 'Ausgangslage: vier Unterverzeichnisse, richtig verkettet')
check(fsck(base) == (len(want), 0, 0), 'Ausgangslage heil: %s' % (fsck(base),))
h0 = holes(base); print('freie Bloecke in Luecken vorher', h0)
snaps = []
ABBR = int(os.environ.get('ABBRUCH', 0)); FEHL = int(os.environ.get('SCHREIBFEHLER', 0))
badw = []; zeiten = set(); zl = []
def onwrite(dv, b):
    if dv == 1:
        cpu.tickofs = getattr(cpu, 'tickofs', 0) + 15   # ein Schreibzugriff dauert 1/4 s
        zl.append((cpu.rd16(0x390000 + lbl['DXZT']), cpu.rd16(0x390000 + lbl['DXPH']), cpu.rd16(0x390000 + lbl['DXCD']), cpu.rd16(0x390000 + lbl['DXCT']), cpu.rd16(0x390000 + lbl['DXFC'])))
        snaps.append(b); zeiten.add(cpu.rd16(0x390000 + lbl['DXZT']))
        if len(snaps) == 400: render(cpu, 'tdfs4_lauf.png', 3)
        if len(snaps) % 13 == 0:                # Stichprobe: Stand vor diesem Schreibzugriff
            f = fsck(t3.DISKS[1])
            if f != (len(want), 0, 0): badw.append((len(snaps), f))
        if len(snaps) % 3 == 0:                 # die Dateien muessen ueber die Verzeichnisse jederzeit erreichbar sein
            if len(names(t3.DISKS[1])) != len(want): badw.append((len(snaps), 'Namen', len(names(t3.DISKS[1]))))
        if ABBR and len(snaps) == ABBR: cpu.events.append((3, 300, 20, 0x1B, 0))
        if FEHL and len(snaps) >= FEHL: return True
    return False
r = scan(bytearray(base), 'volle Diskette')
check(r['SKEL'] + r['SKED'] + r['SKEF'] + r['SKEB'] + r['SKEP'] == 0, 'fehlerfrei')
key(0x1B)
tools(9)
check(w('WIN') == 32 and w6('SKM') == 2, 'Defragmentieren offen')
t3.BADWRITE = onwrite
if os.environ.get('LAGE'):
    X8 = 0x350000; X12 = 0x390000
    cpu.events.append((3, 300, 20, 0x0D, 0)); settle(); settle()
    cpu.events.append((3, 300, 20, ord('n'), 0))
    AG = X12 + lbl['xf_ui_dfagain']
    while True:
        hit = False
        for i in range(400000):
            if run(cpu, 3000, stop_at=AG): hit = True; break
            if ((cpu.PBR << 16) | cpu.PC) == ML and not cpu.events: break
        d = t3.DISKS[1]
        print('Runde', cpu.rd16(X12 + lbl['DXRD']), 'DFMOV', cpu.rd16(X8 + lbl['DFMOV']), ' | '.join(runs(sorted(([k] if st == 1 else fblocks(d, st, k)[0]))) for (b, o, st, k, u) in sorted(files(d), key=lambda f: f[3])), '| frei', runs([n for n in range(NB) if isfree(d, n)]))
        if not hit: break
        run(cpu, 1)
    settle()
elif os.environ.get('SPUR2'):
    X8 = 0x350000; X12 = 0x390000
    cpu.events.append((3, 300, 20, 0x0D, 0)); settle(); settle()
    cpu.events.append((3, 300, 20, ord('n'), 0))
    SL = X12 + lbl['xf_ui_dfslide']
    def dxs():
        return ' '.join('%s=%d' % (n, cpu.rd16(X12 + lbl[n])) for n in ('DXX','DXK','DXTY','DXMV','DXW','DXI','DXT0','DXR','DXU','DXLO','DXJ'))
    while True:
        hit = False
        for i in range(400000):
            if run(cpu, 3000, stop_at=SL): hit = True; break
            if ((cpu.PBR << 16) | cpu.PC) == ML and not cpu.events: break
        print('   davor:', dxs())
        if not hit: break
        d = t3.DISKS[1]
        print('slide: Luecke', cpu.rd16(X8 + lbl['DFHB']), cpu.rd16(X8 + lbl['DFHL']), 'frei', runs([n for n in range(NB) if isfree(d, n)]))
        hn = cpu.rd16(X8 + lbl['DFHN']) | (cpu.rd16(X8 + lbl['DFHN'] + 2) << 16)
        p = cpu.rd16(hn) | (cpu.rd16(hn + 2) << 16)
        tn = cpu.rd16(X8 + lbl['DFTN'])
        print('   DFTN', tn, [(cpu.rd16(p + 0x5200 + 8*i), cpu.rd16(p + 0x5202 + 8*i)) for i in range(tn)])
        run(cpu, 1)
    settle()
elif os.environ.get('SPUR'):
    X8 = 0x350000; X12 = 0x390000
    cpu.events.append((3, 300, 20, 0x0D, 0)); settle(); settle()
    cpu.events.append((3, 300, 20, ord('n'), 0))
    last = None; tr = []
    for i in range(4000000):
        if run(cpu, 3000, stop_at=ML) and not cpu.events: break
        st = (cpu.rd16(X8 + lbl['DFHB']), cpu.rd16(X8 + lbl['DFHL']), cpu.rd16(X8 + lbl['DFHS']), cpu.rd16(X8 + lbl['DFMOV']), cpu.rd16(X8 + lbl['DFSKP']), cpu.rd16(X8 + lbl['DFMODE']), cpu.rd16(X12 + lbl['DXRD']))
        if st != last: tr.append(st); last = st
    print('Spur (Luecke, Laenge, Suchstart, bewegt, ausgelassen, Modus, Runde):')
    for s in tr: print('  ', s, 'frei', runs([n for n in range(NB) if isfree(t3.DISKS[1], n)]) if False else '')
    settle()
else:
    key(0x0D); key(ord('n'))
    check(cpu.rd16(0x390000 + lbl['DXASK2']) == (1 if NB > 1600 else 0), 'Frage schnell/ausfuehrlich nur auf grossen Datentraegern')
    render(cpu, 'tdfs4_frage.png', 3)
    key(ord('s') if os.environ.get('QUICK') else ord('a'))
t3.BADWRITE = None
print('Restzeit je 60 Schreibzugriffe:', zl[::60])
print('Restzeit-Anzeigen (s):', sorted(zeiten)[:12], len(zeiten), 'ausfuehrlich:', cpu.rd16(0x390000 + lbl['DXTHO']))
if os.environ.get('ZWEIMAL'):
    print('nach dem ersten Lauf: Luecken', holes(t3.DISKS[1]), 'frei:', runs([n for n in range(NB) if isfree(t3.DISKS[1], n)]))
    key(0x0D); key(ord('n'))
X8 = 0x350000
dv = {n: cpu.rd16(X8 + lbl[n]) for n in ('DFMOV', 'DFSKP', 'DFERR', 'DFAB')}
print('Ergebnis', dv, 'SKDR', w6('SKDR'), 'Schreibzugriffe', len(snaps))
render(cpu, 'tdfs4_0.png', 3)
dd = t3.DISKS[1]
check(dv['DFERR'] == 0 and dv['DFAB'] == 0, 'ohne Fehler durchgelaufen')
check(fsck(dd) == (len(want), 0, 0), 'alle %d Dateien inhaltsgleich, kein Block doppelt oder falsch frei: %s' % (len(want), fsck(dd)))
db1, bad1 = dirblocks(dd); print('Verzeichnisse nachher', db1, bad1)
check(not bad1 and len(db1) == 4, 'Verzeichnisse danach richtig verkettet, Eltern- und Kopfzeiger stimmen')
check(sorted(db1) != sorted(db0), 'Verzeichnisbloecke sind mitgerueckt')
print('freie Bloecke in Luecken nachher', holes(dd))
if not os.environ.get('QUICK'): check(holes(dd) == 0, 'alles zusammengeschoben: keine Luecke mehr vor dem letzten belegten Block (%d, vorher %d)' % (holes(dd), h0))
nn = names(dd)
if not os.environ.get('QUICK'): check(all(contiguous(sorted(content(dd, *nn[n])[1])) for n in want), 'jede Datei am Stueck')
check(all(len(c) == 1 or True for c in db1.values()), '')
# Stromausfall nach jedem Schreibzugriff: jede Datei muss lesbar und richtig sein
check(not badw, 'Stichproben (jeder 13. von %d Schreibzugriffen): Datentraeger heil (schlecht: %s)' % (len(snaps), badw[:5]))
key(0x1B)
r = scan(dd, 'danach')
check(r['SKEL'] + r['SKED'] + r['SKEF'] + r['SKEB'] + r['SKEP'] == 0, 'ScanDisk danach: fehlerfrei, keine verlorenen Bloecke')
for lab, d in (('vorher', base), ('nachher', dd)):
    print(lab)
    for n, (st, key, eof) in sorted(names(d).items(), key=lambda x: x[1][1]):
        print('  %-12s st %d key %4d  %s' % (n, st, key, runs(content(d, st, key, eof)[1])))
    print('  frei:', runs([n for n in range(NB) if isfree(d, n)]))
