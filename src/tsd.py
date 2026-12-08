# 2.1.66: ScanDisk prueft wirklich (Ordner, Dateien, Belegung) - echtes Image und Fehler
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
fl = files(base)
nd = sum(1 for _ in range(1))
r = scan(bytearray(base), 'sauber')
check(r['SKST'] == 2 and r['SKDONE'] == 1, 'Pruefung fertig')
check(r['SKNF'] == len(fl), 'alle Dateien gezaehlt (%d/%d)' % (r['SKNF'], len(fl)))
check(r['SKND'] > 5, 'Ordner gezaehlt (%d)' % r['SKND'])
check(r['SKEL'] + r['SKED'] + r['SKEF'] + r['SKEB'] + r['SKEP'] == 0, 'sauberes Image: keine Fehler')
render(cpu, 'tsd_ok.png', 3)
key(0x1B)
# Fehler einbauen
d = bytearray(base)
seeds = [f for f in fl if f[2] == 1 and f[3]]
a, b2 = seeds[3], seeds[7]
bmset(d, a[3], True)                            # 1) benutzt, aber frei
spare = next(n for n in range(NB - 1, 0, -1) if isfree(base, n))
bmset(d, spare, False)                          # 2) belegt, aber von nichts benutzt
f5 = seeds[10]; o = f5[0] * 512 + f5[1] + 0x13; d[o] += 1  # 3) falsche Blockzahl
o = b2[0] * 512 + b2[1] + 0x11                  # 4) Datei b2 zeigt auf den Block von seeds[12]
d[o] = seeds[12][3] & 0xFF; d[o + 1] = seeds[12][3] >> 8
o = seeds[14][0] * 512 + seeds[14][1] + 0x11    # 5) Zeiger hinter das Ende
d[o] = 0xFF; d[o + 1] = 0xFF
r = scan(d, 'kaputt')
check(r['SKEF'] == 1, 'benutzt, aber frei: %d' % r['SKEF'])
check(r['SKEL'] == 3, 'verlorene Bloecke (Reserve + alte Bloecke von b2 und seeds[14]): %d' % r['SKEL'])
check(r['SKED'] == 1, 'doppelt benutzt: %d' % r['SKED'])
check(r['SKEB'] == 2, 'falsche Blockzahl (f5 + Datei mit ungueltigem Zeiger): %d' % r['SKEB'])
check(r['SKEP'] == 1, 'ungueltiger Zeiger: %d' % r['SKEP'])
render(cpu, 'tsd_err.png', 3)
# 2.1.82: R repariert. Mit Doppelbelegung/ungueltigem Zeiger nur "benutzt, aber frei"
key(ord('r'))
check(cpu.rd16(0x350000 + lbl['SKASK']) == 1, 'R fragt erst nach der Sicherung')
render(cpu, 'tsd_ask.png', 3)
key(ord('n')); settle()   # 2.1.84: ohne Sicherung weiter
r = {k: w6(k) for k in ('SKST', 'SKDONE', 'SKEL', 'SKED', 'SKEF', 'SKEB', 'SKEP', 'SKREP')}
print('nach R (kaputt)', r, 'SKFN', cpu.rd16(0x340000 + lbl['SKFN']))
dd = t3.DISKS[1]
check(r['SKREP'] == 1 and r['SKEF'] == 0 and not isfree(dd, a[3]), 'benutzt, aber frei: jetzt belegt')
check(r['SKEL'] == 3 and isfree(dd, spare) is False, 'verlorene Bloecke bleiben (Baum nicht heil)')
# 2.1.83: Querverweis behoben: eine der beiden Dateien hat jetzt eine eigene Kopie
def kof(f): o = f[0] * 512 + f[1] + 0x11; return dd[o] | dd[o + 1] << 8
k1, k2 = kof(b2), kof(seeds[12])
check(r['SKED'] == 0 and k1 != k2 and blk(dd, k1) == blk(dd, k2) and not isfree(dd, k1) and not isfree(dd, k2), 'doppelt benutzter Block: Kopie angelegt (%d/%d)' % (k1, k2))
render(cpu, 'tsd_fix1.png', 3)
key(0x1B)
# nur reparierbare Fehler: alles beheben
d = bytearray(base)
bmset(d, a[3], True)
bmset(d, spare, False)
o = f5[0] * 512 + f5[1] + 0x13; d[o] += 1
r = scan(d, 'reparierbar')
check(r['SKEF'] == 1 and r['SKEL'] == 1 and r['SKEB'] == 1, 'drei reparierbare Fehler gefunden')
key(ord('R')); key(ord('n')); settle()
r = {k: w6(k) for k in ('SKST', 'SKDONE', 'SKEL', 'SKED', 'SKEF', 'SKEB', 'SKEP', 'SKREP')}
fn = cpu.rd16(0x340000 + lbl['SKFN'])
print('nach R', r, 'SKFN', fn)
dd = t3.DISKS[1]
check(r['SKEL'] + r['SKED'] + r['SKEF'] + r['SKEB'] + r['SKEP'] == 0 and fn == 3, 'nach dem Reparieren keine Fehler, 3 Aenderungen')
check(not isfree(dd, a[3]) and isfree(dd, spare) and dd[o] == base[o], 'Tabelle und Blockzahl auf dem Datentraeger korrigiert')
check(sum(1 for i in range(len(base)) if dd[i] != base[i]) == 0, 'Datentraeger wieder wie das saubere Abbild')
render(cpu, 'tsd_fix2.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
