# 2.1.83: Eigenschaften mit Karte "Details" (Typ, Speicherart, Zweige, Fragmente, Zugriff)
from twbase import *
import twbase, t3, prodos, struct
X8 = 0x350000
data = bytes((i * 7) & 255 for i in range(7000))
vol, _ = prodos.make_volume('SYSTEM.DISK', 1600, [('README', 4, 0, b'Hallo Welt' * 1000), ('ANDERS', 6, 0, data)])
d = bytearray(vol)
def entry(d, name):
    b = 2
    while b:
        x = d[b * 512:(b + 1) * 512]
        for i in range(13):
            o = 4 + i * 39
            if x[o] & 0x0F == len(name) and x[o + 1:o + 1 + len(name)] == name.encode(): return b, o
        b = x[2] | x[3] << 8
k = (lambda b, o: d[b * 512 + o + 0x11] | d[b * 512 + o + 0x12] << 8)(*entry(d, 'README'))
ix = bytearray(d[k * 512:(k + 1) * 512])
nblk = 1500                                      # zweiten Datenblock ans Ende verlegen
p = ix[1] | ix[257] << 8
d[nblk * 512:(nblk + 1) * 512] = d[p * 512:(p + 1) * 512]
ix[1] = nblk & 255; ix[257] = nblk >> 8
d[k * 512:(k + 1) * 512] = ix
bm = d[2 * 512 + 0x27] | d[2 * 512 + 0x28] << 8
def bmset(n, free):
    a = bm * 512 + n // 8; m = 0x80 >> (n % 8)
    d[a] = (d[a] | m) if free else (d[a] & ~m)
bmset(nblk, False); bmset(p, True)
t3.DISKS[1] = d; t3.DEVINFO[1] = (0x0004, 1600, 4)
t3.FS[':SYSTEM.DISK'] = [('README', 0x04), ('ANDERS', 0x06)]
cpu = boot(); settle()
dclick(28, 14)
key(0x15); key(13)                               # SYSTEM.DISK
key(0x15)                                        # README
key(0x10)                                        # Strg-P: Eigenschaften
check(w('WIN') == 13, 'Eigenschaften offen (WIN %d)' % w('WIN'))
render(cpu, 'tpt_gen.png', 3)
SPA = ADDR + lbl['srcpath']; print('srcpath', bytes(cpu.mem[SPA + 2:SPA + 2 + cpu.rd16(SPA)]))
click(40 + 70 + 10, 16 + 15 + 5)                 # Karte Details
x8 = lambda n: cpu.rd16(X8 + lbl[n])
print('PTTAB', x8('PTTAB'), 'PTFRG', x8('PTFRG'))
check(x8('PTTAB') == 1, 'Karte Details gewaehlt')
o = [k] + [ix[i] | ix[256 + i] << 8 for i in range(256) if ix[i] | ix[256 + i] << 8]
exp = 1 + sum(1 for i in range(1, len(o)) if o[i] != o[i - 1] + 1)
check(x8('PTFRG') == exp and exp >= 2, 'README in %d Stuecken (%d)' % (exp, x8('PTFRG')))
render(cpu, 'tpt_det.png', 3)
click(40 + 6 + 10, 16 + 15 + 5)                  # zurueck
check(x8('PTTAB') == 0, 'Karte Allgemein')
print('ALLES OK' if twbase.ok else 'FEHLER')
