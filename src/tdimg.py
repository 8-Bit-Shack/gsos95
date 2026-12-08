# 2.1.67: Diskettenabbild schreiben (.PO 800 KB und .DSK 140 KB in DOS-Reihenfolge)
from twbase import *
import twbase, t3, random
random.seed(3)
PO = bytes(random.randrange(256) for _ in range(819200))
DSK = bytes(random.randrange(256) for _ in range(143360))
t3.FS[':SYSTEM.DISK'].insert(0, ('AAA', 0x0F))
t3.FS[':SYSTEM.DISK:AAA'] = [('SPIEL.PO', 0xE0), ('ALT.DSK', 0x06)]
t3.FILES[':SYSTEM.DISK:AAA:SPIEL.PO'] = PO
t3.FILES[':SYSTEM.DISK:AAA:ALT.DSK'] = DSK
t3.DEVINFO[3] = (0x0000, 65535, 2)
X7 = 0x340000
def w7(n): return cpu.rd16(X7 + lbl[n])
cpu = boot(); settle()
dclick(28, 14)
key(0x15); key(13)                     # SYSTEM.DISK
key(0x15); key(13)                     # AAA
key(0x15); key(13)                     # SPIEL.PO
check(w('WIN') == 49, 'Fenster Abbild schreiben (%d)' % w('WIN'))
check(w7('DIBLK') == 1600 and w7('DIND') == 1 and w7('DIORD') == 0, 'ein passendes Laufwerk (%d, %d)' % (w7('DIBLK'), w7('DIND')))
render(cpu, 'tdimg_a.png', 3)
key(13)
check(w7('DIST') == 1, 'erst eine Warnung')
render(cpu, 'tdimg_b.png', 3)
cpu.events.append((3, 160, 100, 13, 0))
for i in range(100):
    run(cpu, 10_000_000)
    if w7('DIST') >= 4: break
check(w7('DIST') == 4, 'fertig (%d)' % w7('DIST'))
check(bytes(t3.DISKS.get(2, b'')) == PO, 'Diskette = Abbild')
render(cpu, 'tdimg_c.png', 3)
key(0x1B)
# 140 KB in DOS-Reihenfolge
t3.DEVINFO[2] = (0x0004, 280, 1); t3.DISKS.pop(2, None)
key(0x15); key(0x15); key(13)          # ALT.DSK (zweiter Eintrag)
check(w('WIN') == 49 and w7('DIBLK') == 280 and w7('DIORD') == 1, 'DSK erkannt (%d %d)' % (w7('DIBLK'), w7('DIORD')))
key(13); cpu.events.append((3, 160, 100, 13, 0))
for i in range(60):
    run(cpu, 10_000_000)
    if w7('DIST') >= 4: break
p2d = [0, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 15]
exp = bytearray()
for t in range(35):
    for k in range(8):
        for h in range(2):
            d = p2d[2 * k + h]; exp += DSK[(t * 16 + d) * 256:(t * 16 + d) * 256 + 256]
check(bytes(t3.DISKS.get(2, b'')) == bytes(exp), 'DOS-Sektoren in ProDOS-Bloecke umsortiert')
print('ALLES OK' if twbase.ok else 'FEHLER')
