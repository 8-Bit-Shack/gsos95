# 2.4.6: Liesmich vom Schreibtisch: eigenes Fenster (Art 70) in der Systemschrift, mit Rollbalken
from twbase import *
import subprocess, os
X12 = 0x390000
cpu = boot(); settle()
v12 = lambda n: cpu.rd16(X12 + lbl[n])
def px(x, y):
    b = cpu.mem[0xE12000 + y * 160 + x // 2]
    return b & 15 if x & 1 else b >> 4
os.makedirs('/tmp/rdme', exist_ok=True); subprocess.check_call(['python3', 'mkreadme.py', '/tmp/rdme'])
txt = open('/tmp/rdme/LIESMICH', 'rb').read()
check(b'Version ' + open('BUILD').read().strip().encode() in txt and b'Marc A. Golombeck' in txt and b'General' in txt and max(len(l) for l in txt.split(b'\r')) <= 38, 'Textdatei: Version, Autor, Lizenz, Zeilen bis 38 Zeichen')
dclick(28, 90); settle()
render(cpu, 'trdme_0.png', 2)
check(w('NWIN') == 1 and w('WIN') == 70, 'Doppelklick auf Liesmich: Fenster Art %d' % w('WIN'))
wr = ADDR + lbl['wrecs']; wx, wy, ww, wh = [cpu.rd16(wr + 2 + 2 * i) for i in range(4)]
print('Fenster', wx, wy, ww, wh)
check(wx >= 0 and wy >= 0 and wx + ww <= 320 and wy + wh <= 186, 'Fenster ganz im Bild')
def ink(): return sum(1 for y in range(wy + 18, wy + 18 + 140) for x in range(wx + 8, wx + 270) if px(x, y) == 0)
i0 = ink()
check(i0 > 600, 'Text steht da (%d Punkte)' % i0)
key(0x0A); key(0x0A); key(0x0A)
check(v12('CRDT') == 3 and ink() != i0, 'Pfeil runter rollt (%d)' % v12('CRDT'))
key(0x20)
check(v12('CRDT') == 16, 'Leertaste: eine Seite weiter (%d)' % v12('CRDT'))
for i in range(60): key(0x0A)
n = cpu.rd16(X12 + lbl['rd_tab_en']) and (lbl['rd_tab_en'] - lbl['rd_tab']) // 2
check(v12('CRDT') == n - 14, 'am Ende bleibt die letzte Seite stehen (%d von %d)' % (v12('CRDT'), n))
render(cpu, 'trdme_1.png', 2)
for i in range(60): key(0x0B)
check(v12('CRDT') == 0, 'Pfeil hoch bis zum Anfang')
click(wx + 300 - 20 + 6, wy + 16 + 144 - 5); settle()
check(v12('CRDT') >= 1, 'Klick auf den Pfeil des Rollbalkens rollt (%d)' % v12('CRDT'))
key(27); settle()
check(w('NWIN') == 0, 'Esc schliesst')
