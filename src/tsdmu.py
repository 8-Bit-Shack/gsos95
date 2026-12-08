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
# 2.1.92: ScanDisk, R und Defragmentieren, waehrend Musik aus dem Interrupt
# spielt. Der Takt verstellte PSRC (ScanDisk-Puffer) -> falsche Blockzahlen,
# Verzeichnisblock auf die falsche Nummer geschrieben (Fehlerbild vom 05.12.).
X9 = 0x360000
v9 = lambda n: cpu.rd16(X9 + lbl[n])
F, FS = t3.FILES, t3.FS
def far9(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X9 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x34)
    run(cpu, 200_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0)
name = ':SYSTEM.DISK:MUSIK:PIXELPARTY.MOD'
F[name] = open('demo/mods/PIXELPARTY.MOD', 'rb').read()
p = name.encode(); sp = ADDR + lbl['srcpath']
cpu.wr16(sp, len(p))
for i, ch in enumerate(p): cpu.mem[sp + 2 + i] = ch
far9('xf_mu_try'); settle()
check(v9('MUON') == 1 and getattr(cpu, 'hb', None), 'Musik spielt mit Interrupt-Takt')
cpu.hbint = 700                                   # haeufig, damit er sicher mitten hinein trifft
o_step = None
d = bytearray(base)
t3.DISKS[1] = d; t3.DEVINFO[1] = (0x0004, NB, 4)
t3.VOLFREE[1] = sum(1 for n in range(NB) if isfree(d, n))
cpu.I = 0
tools(8); key(0x0D); cpu.I = 0; settle()
r = {k: w6(k) for k in ('SKST', 'SKDONE', 'SKEL', 'SKED', 'SKEF', 'SKEB', 'SKEP')}
check(v9('MUON') == 1 and v9('MUHBC') > 50, 'Musik lief waehrend der Pruefung (%d Takte)' % v9('MUHBC'))
check(r['SKDONE'] == 1 and r['SKEL'] + r['SKED'] + r['SKEF'] + r['SKEB'] + r['SKEP'] == 0, 'Pruefung mit Musik: keine falschen Fehler %s' % r)
cpu.I = 0; key(ord('r')); key(ord('n')); cpu.I = 0; settle()
dd = t3.DISKS[1]
ch = [i for i in range(NB) if dd[i*512:(i+1)*512] != base[i*512:(i+1)*512]]
check(ch == [], 'R mit Musik: Datentraeger unveraendert (%s)' % ch[:10])
key(0x1B); cpu.I = 0
tools(9); key(0x0D); key(ord('n')); cpu.I = 0
for k in range(40): cpu.I = 0; idle(5)
dd = bytes(t3.DISKS[1])
open('/tmp/tsdmu.hdv', 'wb').write(dd)
import subprocess
out = subprocess.run(['python3', 'fsck.py', '/tmp/tsdmu.hdv'], capture_output=True, text=True).stdout
check('doppelt: 0 ' in out and 'belegt-aber-frei: 0' in out and len(files(dd)) == len(files(base)), 'Defragmentieren mit Musik: Datentraeger heil (%s)' % out.splitlines()[0])
print('ALLES OK' if twbase.ok else 'FEHLER')
