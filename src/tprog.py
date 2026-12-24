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
# 2.1.92: Fortschrittsbalken von ScanDisk/Defragmentieren folgt der echten Arbeit
X8 = 0x350000
SKP = X8 + lbl['SKP']
log = []
o_wr = cpu.wr
def wr(a, v):
    a &= 0xFFFFFF
    if a == SKP: log.append((cpu.icount, v & 0xFF | (cpu.mem[SKP + 1] << 8)))
    o_wr(a, v)
cpu.wr = wr
d = bytearray(base)
t3.DISKS[1] = d; t3.DEVINFO[1] = (0x0004, NB, 4)
t3.VOLFREE[1] = sum(1 for n in range(NB) if isfree(d, n))
def run_one(tool, extra):
    log.clear()
    tools(tool); i0 = cpu.icount; key(0x0D)
    for k in extra: key(k)
    for k in range(10): idle(3)
    i1 = cpu.icount
    v = [x for _, x in log]
    return i0, i1, log[:]
i0, i1, L = run_one(8, [])
vals = [x for _, x in L]
print('ScanDisk', len(L), vals[:5], vals[-5:])
mono = all(vals[i] <= vals[i + 1] for i in range(len(vals) - 1) if vals[i + 1] != 252)
check(len(set(vals)) > 30 and mono, 'ScanDisk: Balken steigt in vielen Schritten (%d Werte)' % len(set(vals)))
# Zeitpunkt, an dem 50 % erreicht sind: nicht schon ganz am Anfang
t50 = next(t for t, x in L if x >= 126)
tend = max(t for t, x in L)
check((t50 - L[0][0]) > 0.3 * (tend - L[0][0]), 'ScanDisk: 50 %% nicht vor einem Drittel der Zeit (%.2f)' % ((t50 - L[0][0]) / (tend - L[0][0])))
key(0x1B)
i0, i1, L = run_one(9, [ord('n'), ord('s')])   # 2.4.9: grosse Datentraeger fragen schnell/ausfuehrlich
vals = [x for _, x in L]
print('Defrag', len(L), vals[:5], vals[-5:])
check(len(set(vals)) > 20 and any(126 < x < 252 for x in vals), 'Defragmentieren: Balken auch in der zweiten Haelfte (%d Werte)' % len(set(vals)))
print('ALLES OK' if twbase.ok else 'FEHLER')
