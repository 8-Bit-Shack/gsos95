# 2.1.87: eigene Symbole in Systemprogramme (Bank X8)
from twbase import *
import twbase
from emu import render
cpu = boot(); settle()
def px(x, y): return cpu.mem[0xE12000 + y * 160 + x // 2] >> (0 if x & 1 else 4) & 15
key(9); key(0x15); key(0x0A); key(0x15)
for k in range(3): key(0x0A)
check(w('S2G') == 2, 'Systemprogramme offen')
render(cpu, '/tmp/ssico.png', 3)
x0 = lbl['S2X'] + 2 if 'S2X' in lbl else 0
print('S2Y', w('S2Y'))
print('ALLES OK' if twbase.ok else 'FEHLER')
