# 2.4.8: Defragmentieren auf einer fast vollen Diskette: Dateien ruecken blockweise nach vorn (ui12.inc),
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
src = [x for x in glob.glob('/mnt/user-data/uploads/*') if 'Blank_ProDOS_800K' in x][0]
v = Vol(open(src, 'rb').read())
rnd = random.Random(7)
def blob(nblk, tag): return bytes((rnd.randrange(256) for _ in range(nblk * 512 - 17))) + tag.encode()
want = {}
for name, nb in (('EINS', 99), ('ZWEI', 249), ('KLEIN', 1), ('DREI', 249), ('VIER', 249), ('WINZIG', 1), ('FUENF', 199), ('SECHS', 60)):
    want[name] = blob(nb, name); v.add_file('', name, 6, 0, want[name])
free0 = v.free_count()
v.delete('EINS'); del want['EINS']
base = bytearray(v.d)
NB = len(base) // 512
print('Bloecke', NB, 'frei', v.free_count(), '(vor dem Loeschen %d)' % free0)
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
        if st not in (1, 2): continue
        data, order = content(d, st, key, eof)
        if n in want and data == want[n]: ok += 1
        for b in order:
            if b in seen: dbl += 1
            seen[b] = n
            if isfree(d, b): bad += 1
    return ok, dbl, bad
def holes(d):
    lu = max(n for n in range(NB) if not isfree(d, n))
    return sum(1 for n in range(lu) if isfree(d, n))
check(fsck(base) == (len(want), 0, 0), 'Ausgangslage heil: %s' % (fsck(base),))
h0 = holes(base); print('freie Bloecke in Luecken vorher', h0)
snaps = []
hist = {}
karte = [0, 0, 0, set()]                           # Vergleiche, Abweichungen, Leuchtkaestchen, gesehene Zustaende
def onwrite(dv, b):
    if dv == 1:
        snaps.append(bytes(t3.DISKS[1]))
        if len(snaps) % 25 == 0 and (cpu.rd16(0x350000 + lbl['DFHN']) | cpu.rd16(0x350000 + lbl['DFHN'] + 2)):
            # Karte gegen die Belegungstabelle im Speicher (Griff): jedes Kaestchen frei/teilweise/belegt
            X8 = 0x350000; hn = cpu.rd16(X8 + lbl['DFHN']) | (cpu.rd16(X8 + lbl['DFHN'] + 2) << 16)
            p = cpu.rd16(hn) | (cpu.rd16(hn + 2) << 16)
            bpc = w6('SKBPC'); tot = cpu.rd16(X8 + lbl['DFTOT'])
            for c in range(396):
                bl = [n for n in range(c * bpc, min((c + 1) * bpc, tot))]
                if not bl: break
                used = sum(1 for n in bl if not (cpu.mem[p + (n >> 3)] & (0x80 >> (n & 7))))
                soll = 0 if used == 0 else (2 if used == len(bl) else 1)
                ist = cpu.mem[X8 + lbl['SKC'] + c]
                karte[3].add(ist)
                if ist > 2: karte[2] += 1; continue
                karte[0] += 1
                if ist != soll: karte[1] += 1; hist[(ist, soll, len(snaps) // 300)] = hist.get((ist, soll, len(snaps) // 300), 0) + 1
    return False
r = scan(bytearray(base), 'volle Diskette')
check(r['SKEL'] + r['SKED'] + r['SKEF'] + r['SKEB'] + r['SKEP'] == 0, 'fehlerfrei')
key(0x1B)
tools(9)
check(w('WIN') == 32 and w6('SKM') == 2, 'Defragmentieren offen')
t3.BADWRITE = onwrite
key(0x0D); key(ord('n'))
t3.BADWRITE = None
X8 = 0x350000
dv = {n: cpu.rd16(X8 + lbl[n]) for n in ('DFMOV', 'DFSKP', 'DFERR', 'DFAB')}
print('Ergebnis', dv, 'SKDR', w6('SKDR'), 'Schreibzugriffe', len(snaps))
render(cpu, 'tdfs_0.png', 3)
dd = t3.DISKS[1]
check(dv['DFERR'] == 0 and dv['DFAB'] == 0, 'ohne Fehler durchgelaufen')
check(fsck(dd) == (len(want), 0, 0), 'alle %d Dateien inhaltsgleich, kein Block doppelt oder falsch frei: %s' % (len(want), fsck(dd)))
print('freie Bloecke in Luecken nachher', holes(dd))
check(holes(dd) == 0, 'alles zusammengeschoben: keine Luecke mehr vor dem letzten belegten Block (%d, vorher %d)' % (holes(dd), h0))
nn = names(dd)
check(all(contiguous(sorted(content(dd, *nn[n])[1])) for n in want), 'jede Datei am Stueck')
# Stromausfall nach jedem Schreibzugriff: jede Datei muss lesbar und richtig sein
badsnap = [i for i, s in enumerate(snaps) if fsck(s)[0] != len(want) or fsck(s)[1] or fsck(s)[2]]
print(sorted(hist.items()))
print('Karte: %d Vergleiche, %d Abweichungen, %d leuchtend, Zustaende %s, Bloecke je Kaestchen %d' % (karte[0], karte[1], karte[2], sorted(karte[3]), w6('SKBPC')))
check(karte[0] > 1000 and karte[1] <= karte[0] // 200 and 1 in karte[3], 'Karte zeigt waehrend des Laufs den wahren Zustand (auch "teilweise")')
_bpc = w6('SKBPC'); _ab = []
for c in range(396):
    bl = list(range(c * _bpc, min((c + 1) * _bpc, NB)))
    if not bl: break
    u = sum(1 for n in bl if not isfree(dd, n))
    if cpu.mem[0x350000 + lbl['SKC'] + c] != (0 if u == 0 else (2 if u == len(bl) else 1)): _ab.append(c)
check(not _ab, 'Karte am Ende stimmt Kaestchen fuer Kaestchen (falsch: %s)' % _ab[:10])
check(not badsnap, 'nach jedem der %d Schreibzugriffe ist der Datentraeger heil (schlecht: %s)' % (len(snaps), badsnap[:8]))
key(0x1B)
r = scan(dd, 'danach')
check(r['SKEL'] + r['SKED'] + r['SKEF'] + r['SKEB'] + r['SKEP'] == 0, 'ScanDisk danach: fehlerfrei, keine verlorenen Bloecke')
def runs(l):
    out = []; l = sorted(l)
    for b in l:
        if out and out[-1][1] == b - 1: out[-1][1] = b
        else: out.append([b, b])
    return ' '.join('%d-%d' % (a, b) if a != b else str(a) for a, b in out)
for lab, d in (('vorher', base), ('nachher', dd)):
    print(lab)
    for n, (st, key, eof) in sorted(names(d).items(), key=lambda x: x[1][1]):
        print('  %-12s st %d key %4d  %s' % (n, st, key, runs(content(d, st, key, eof)[1])))
    print('  frei:', runs([n for n in range(NB) if isfree(d, n)]))
