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
def dirs(d):
    """(parentblock, offset, key) aller Unterordner"""
    out=[]; q=[2]; seen=set()
    while q:
        b=q.pop(0); first=True
        while b and b not in seen:
            seen.add(b); x=blk(d,b)
            if first: el,epb=x[0x23],x[0x24]
            for i in range(1 if first else 0, epb):
                o=4+i*el
                if x[o]>>4==0xD:
                    k=x[o+0x11]|x[o+0x12]<<8; out.append((b,o,k)); q.append(k)
            first=False; b=x[2]|x[3]<<8
    return out
def used(d): return [n for n in range(NB) if not isfree(d,n)]
DL=dirs(base)
# Unterordner mit Dateien, nicht die Wurzel
def files_in(d,key):
    return [f for f in files(d) if f[0]==key]
X=next(k for (_,_,k) in DL if len(files_in(base,k))>=2)
sap=next(f for f in fl if f[2]==2 and f[0]==2)        # Sapling in der Wurzel
idx=sap[3]
spare = next(n for n in range(NB - 1, 0, -1) if isfree(base, n))
# A) Lesefehler erst beim Reparieren: Ordner X und Index der Sapling-Datei
d=bytearray(base); bmset(d,spare,False)
o=sap[0]*512+sap[1]+0x13; cnt0=d[o]|d[o+1]<<8; d[o]+=1   # falsche Blockzahl der Sapling-Datei
r=scan(d,'reparierbar')
check(r['SKEL']==1 and r['SKEB']==1 and r['SKEP']==0,'Ausgang: 1 verlorener Block, 1 falsche Zahl')
before=set(used(d))
t3.BADREAD=lambda dv,b: b in (X,idx)
key(ord('R')); key(ord('n')); settle()
t3.BADREAD=None
dd=t3.DISKS[1]
r={k: w6(k) for k in ('SKST','SKREP','SKEL','SKEB','SKEP')}
print('nach R mit Lesefehler',r)
lost=[n for n in before if isfree(dd,n) and n!=spare]
check(r['SKREP']==1,'Reparatur beendet')
check(not lost,'kein Block guter Dateien freigegeben (%d frei geworden)'%len(lost))
check(not isfree(dd,spare),'verlorener Block bleibt, weil nicht alles lesbar war')
check((dd[o]|dd[o+1]<<8)==cnt0+1,'Blockzahl der unlesbaren Datei nicht verkleinert')
key(0x1B)
# B) Ordner zeigt auf sich selbst (Eintrag in X ist "Ordner" mit Schluessel X)
d=bytearray(base)
f=files_in(base,X)[0]; o=f[0]*512+f[1]
d[o]=(d[o]&0x0F)|0xD0; d[o+0x11]=X&0xFF; d[o+0x12]=X>>8
r=scan(d,'Selbstverweis')
check(r['SKST']==2 and r['SKDONE']==1,'Pruefung endet trotz Schleife')
check(r['SKED']>=1,'Schleife als doppelt gemeldet (%d)'%r['SKED'])
before=set(used(d))
key(ord('R')); key(ord('n'))
for i in range(6): settle()
dd=t3.DISKS[1]
r={k: w6(k) for k in ('SKST','SKREP','SKEL','SKED','SKEP')}
print('nach R Selbstverweis',r)
check(r['SKREP']==1,'Reparatur endet (keine Endlosschleife)')
check(not [n for n in before if isfree(dd,n)],'nichts freigegeben')
render(cpu,'tsdrep.png',3)
print('ALLES OK' if twbase.ok else 'FEHLER')
