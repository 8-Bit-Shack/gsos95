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

X6=0x330000
def b6(n): return cpu.rd16(X6+lbl[n])
m=cpu.mem
twbase.DPV.update({'MX':0xAA,'MY':0xAC,'CURVIS':0xBC,'SAVB':0xAE,'SAVY':0xB0})
def px(x,y): return (m[0xE12000+y*160+x//2]>>(4 if x%2==0 else 0))&15
check(getattr(cpu,'hb',None) and any((h&0xFFFF)==lbl['BZHB']&0xFFFF for h in cpu.hb),'Sanduhr-Task angemeldet')
d=bytearray(base); t3.DISKS[1]=d; t3.DEVINFO[1]=(0x0004,NB,4)
t3.VOLFREE[1]=sum(1 for n in range(NB) if isfree(d,n))
tools(8)
cpu.events += [(0,40,150,0)]; settle()        # Zeiger neben das Fenster
mx,my=w('MX'),w('MY'); print('Zeiger',mx,my)
def holes(x,y):
    cpu.mem[0x047C]=x&255; cpu.mem[0x057C]=x>>8; cpu.mem[0x04FC]=y&255; cpu.mem[0x05FC]=y>>8
holes(40,150)
for i in range(10): settle()
check(b6('BZHOK')==1,'Maus-Loecher: erste Stelle passt')
cpu.events += [(0,44,152,0)]; holes(44,152)
for i in range(10): settle()
check(b6('BZHOK')==2,'Maus-Loecher: zweite Stelle passt, werden benutzt')
cpu.events += [(0,40,150,0)]; holes(40,150)
for i in range(20): settle()
check(b6('BZON')==0,'im Leerlauf keine Sanduhr')
snap0=bytes(m[0xE12000:0xE12000+32000])
# System "haengt": Endlosschleife mit offenen Interrupts (wie ein langer GS/OS-Aufruf)
print('Pfeil an der Spitze',px(mx,my),px(mx+1,my+1))
st=(cpu.PC,cpu.PBR,cpu.DBR,cpu.getP())
cpu.mem[0xE0C029]=0xC1; cpu.mem[0x00C029]=0xC1   # Super-Hires an (der Emulator bildet $C029 nicht nach)
cpu.mem[0x071000]=0x80; cpu.mem[0x071001]=0xFE
cpu.PBR=0x07; cpu.PC=0x1000
cpu.setP(cpu.getP() & ~0x04)
frames=set(); shot=False
for k in range(60):
    run(cpu,100_000)
    if k==0:
        holes(61,160)                        # Maus bewegt sich, waehrend das System arbeitet
        for q in range(40):
            run(cpu,5_000)
            if w('MX')==61: break
        check(w('MX')==61 and w('MY')==160,'Zeiger folgt der Maus im Interrupt (%d,%d)'%(w('MX'),w('MY')))
        mx,my=61,160
    if b6('BZON'):
        frames.add(b6('BZF'))
        if not shot and not getattr(cpu,'inirq',None) and k>15:
            render(cpu,'tbusy_a.png',3); shot=True
            sand=[px(mx//2*2+x,my+y) for x in range(14) for y in range(17)].count(13)
            check(sand>5,'Sanduhr zu sehen (%d blaue Pixel) nach %d00k Schritten'%(sand,k+1))
print('Bilder',sorted(frames))
check(5 in frames or 4 in frames,'erst der Pfeil an der neuen Stelle, dann die Sanduhr')
frames.discard(4); frames.discard(5)
check(len(frames)==4,'Sanduhr dreht sich (%d Bilder)'%len(frames))
cpu.PC,cpu.PBR,cpu.DBR=st[0],st[1],st[2]; cpu.setP(st[3])
for i in range(80):                # 2.2.7: die Sanduhr bleibt mindestens 1 s
    cpu.I=0; run(cpu,50_000)         # (der Emulator laesst sonst keine Interrupts durch)
print('BZHOLD',b6('BZHOLD'),'BZT',b6('BZT'))
for i in range(4): settle()
check(b6('BZON')==0 and w('CURVIS')==1,'danach wieder der Pfeil')
sand=[px(mx//2*2+x,my+y) for x in range(14) for y in range(17)].count(13)
check(sand==0,'keine Sanduhrreste (%d)'%sand)
for i in range(10): settle()
snap1=bytes(m[0xE12000:0xE12000+32000])
nd=sum(1 for a,b in zip(snap0,snap1) if a!=b)
check(w('MX')==40 and nd==0,'Zeiger zurueck, Schirm wie vorher (%d Bytes anders)'%nd)
render(cpu,'tbusy_b.png',3)
print('ALLES OK' if twbase.ok else 'FEHLER')
