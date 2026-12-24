# 2.1.82: Defragmentieren mit Funktion: zerstueckelte Dateien werden zusammengelegt
from twbase import *
import twbase, t3, os
X5 = 0x320000
import re as _re
_X8N = set(_re.findall(r'^([A-Za-z_][A-Za-z0-9_]*):', open('drv8.inc').read() + open('scan8.inc').read(), _re.M))
def w6(n): return cpu.rd16((0x350000 if n in _X8N else X5) + lbl[n])   # 2.1.83: Laufwerke/ScanDisk in X8
import glob
IMG = os.environ.get('GSOS95_IMG') or sorted(glob.glob('/home/claude/out/GSOS95_v*_System.hdv'))[-1]
base = bytearray(open(IMG, 'rb').read())
NB = len(base) // 512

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
fl = files(base)
d = bytearray(base)
base0 = bytes(base)
sap = [f for f in fl if f[2] == 2 and f[4] >= 6][:3]
check(len(sap) == 3, 'drei Sapling-Dateien gefunden')
before = {}
freeb = [n for n in range(NB - 1, 100, -1) if isfree(d, n)]
k = 0
for (b, o, st, kb, used) in sap:                # jeden zweiten Datenblock nach hinten verlegen
    ix = bytearray(blk(d, kb))
    for i in range(0, 256, 2):
        p = le(ix, i)
        if not p: continue
        n = freeb[k]; k += 1
        d[n * 512:(n + 1) * 512] = d[p * 512:(p + 1) * 512]
        bmset(d, n, False); bmset(d, p, True)
        ix[i] = n & 0xFF; ix[256 + i] = n >> 8
    d[kb * 512:(kb + 1) * 512] = ix
    order, data = fblocks(d, st, kb)
    check(not contiguous(order), 'Datei %d zerstueckelt' % kb)
    before[(b, o)] = data
dfrag = bytes(d)                                  # 2.1.95: fuer den Test "defekte Platte"
r = scan(d, 'zerstueckelt')
check(r['SKEL'] + r['SKED'] + r['SKEF'] + r['SKEB'] + r['SKEP'] == 0, 'zerstueckelt, aber fehlerfrei')
key(0x1B)
tools(9)                                         # Defragmentieren
check(w('WIN') == 32 and w6('SKM') == 2, 'Defragmentieren offen')
t3_before = bytes(t3.DISKS[1])
key(0x0D); key(ord('n')); (key(ord('s')) if cpu.rd16(0x390000 + lbl['DXASK2']) else None)   # 2.1.84: Rueckfrage Sicherung
X8 = 0x350000
dv = {n: cpu.rd16(X8 + lbl[n]) for n in ('DFMOV', 'DFSKP', 'DFERR', 'DFAB')}
print('Ergebnis', dv, 'SKDR', w6('SKDR'))
check(w6('SKDR') == 2 and dv['DFERR'] == 0 and dv['DFMOV'] >= 3, 'mindestens drei Dateien zusammengelegt')
dd = t3.DISKS[1]
for (b, o), data in before.items():
    st = dd[b * 512 + o] >> 4; key_ = dd[b * 512 + o + 0x11] | dd[b * 512 + o + 0x12] << 8
    order, nd = fblocks(dd, st, key_)
    check(contiguous(order) and nd == data, 'Datei jetzt am Stueck (%d..%d), Inhalt gleich' % (order[0], order[-1]))
# 2.1.83: alle Dateien (auch erweiterte) am Stueck, Inhalte gleich, freier Platz hinten
def forkdata(d, st, k):
    if st == 1: return [k], bytes(blk(d, k))
    return fblocks(d, st, k)
def fileinfo(d, b, o):
    st = d[b * 512 + o] >> 4; k = d[b * 512 + o + 0x11] | d[b * 512 + o + 0x12] << 8
    if st != 5: return forkdata(d, st, k)
    e = blk(d, k); order = [k]; data = b''
    for f in (0, 256):
        fo, fd = forkdata(d, e[f], e[f + 1] | e[f + 2] << 8); order += fo; data += fd
    return order, data
ext = [f for f in fl if f[2] == 5]
print('erweiterte Dateien', len(ext), 'Durchgaenge', cpu.rd16(X8 + lbl['DFPASS']))
okc = 0; okd = 0
for f in fl:
    if f[2] not in (2, 3, 5): continue
    o1, d1 = fileinfo(base0, f[0], f[1]); o2, d2 = fileinfo(dd, f[0], f[1])
    okd += d1 == d2; okc += contiguous(o2)
n235 = sum(1 for f in fl if f[2] in (2, 3, 5))
check(okd == n235, 'alle %d Dateien inhaltsgleich (%d)' % (n235, okd))
check(okc == n235, 'alle Dateien am Stueck (%d/%d)' % (okc, n235))
def holes(d):
    lu = max(n for n in range(NB) if not isfree(d, n))
    return sum(1 for n in range(lu) if isfree(d, n))
print('freie Bloecke in Luecken vorher/nachher', holes(t3_before), holes(dd))
check(holes(dd) < holes(t3_before), 'freier Platz rueckt nach hinten')
check(holes(dd) * 20 < holes(t3_before), '2.2.2: Luecken fast alle gefuellt (%d)' % holes(dd))
render(cpu, 'tdf.png', 3)
key(0x1B)
r = scan(dd, 'danach')
check(r['SKEL'] + r['SKED'] + r['SKEF'] + r['SKEB'] + r['SKEP'] == 0 and r['SKNF'] == len(fl), 'danach fehlerfrei, alle Dateien da')
# mit Fehlern: verweigern
key(0x1B)
e = bytearray(dd); bmset(e, freeb[-1] if not isfree(e, freeb[-1]) else 5, True)
spare = next(n for n in range(NB - 1, 0, -1) if isfree(e, n)); bmset(e, spare, False)
t3.DISKS[1] = e
tools(9); key(0x0D); key(ord('n')); (key(ord('s')) if cpu.rd16(0x390000 + lbl['DXASK2']) else None)
check(w6('SKDR') == 3 and t3.DISKS[1] == e, 'Datentraeger mit Fehler: erst ScanDisk, nichts geaendert')
# 2.1.95: defekte Platte - Schreibvorgaenge in freie Bloecke kommen falsch an.
# Defragmentieren muss das beim Zuruecklesen merken, abbrechen und darf keine
# Datei auf die falschen Daten umstellen.
key(0x1B)
g = bytearray(dfrag)                              # zerstueckelter Stand von oben
frei = set(n for n in range(NB) if isfree(g, n))
t3.BADWRITE = lambda dev, b: dev == 1 and b in frei
t3.DISKS[1] = g; t3.VOLFREE[1] = len(frei)
tools(9); key(0x0D); key(ord('n')); (key(ord('s')) if cpu.rd16(0x390000 + lbl['DXASK2']) else None)
dv = {n: cpu.rd16(X8 + lbl[n]) for n in ('DFMOV', 'DFERR', 'DFAB', 'DFVBAD')}
print('defekte Platte', dv)
t3.BADWRITE = None
check(dv['DFERR'] > 0 and dv['DFVBAD'] > 0 and dv['DFMOV'] == 0, 'defekte Platte: Abweichung erkannt, abgebrochen, nichts verschoben')
gg = t3.DISKS[1]
same = sum(1 for f in fl if f[2] in (2, 3, 5) and fileinfo(gg, f[0], f[1])[1] == fileinfo(dfrag, f[0], f[1])[1])
check(same == n235, 'alle %d Dateien unveraendert lesbar (%d)' % (n235, same))
key(0x1B)
r = scan(bytearray(gg), 'nach Abbruch')
check(r['SKEL'] + r['SKED'] + r['SKEF'] + r['SKEB'] + r['SKEP'] == 0, 'nach Abbruch fehlerfrei, Ziel wieder frei (verlorene: %d)' % r['SKEL'])
print('ALLES OK' if twbase.ok else 'FEHLER')
