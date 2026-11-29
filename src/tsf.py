# 2.1.57: Abfahrt (Fensterart 37)
from twbase import *
import twbase
X5 = 0x311000
def w6(n, i=0): return cpu.rd16(X5 + lbl[n] + i)
def s6(n, v, i=0): cpu.wr16(X5 + lbl[n] + i, v & 0xFFFF)
cpu = boot(); settle()
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
for i in range(6): key(0x0A)
key(0x0D)
check(w('WIN') == 37, 'Start > Programme > Spiele > Abfahrt (WIN %d)' % w('WIN'))
render(cpu, 'tsf_1.png', 3)
oy = [w6('ZFOY', 2 * i) for i in range(18)]
# 60 Bilder geradeaus, ohne Hindernisse im Weg
for i in range(18): s6('ZFOX', 0 if w6('ZFOX', 2 * i) > 60 else 150, 2 * i)
s6('ZFTIN', 0x8000 | 0x6000 | 2); s6('ZFTN', 60)
key(ord(' '))
print(w6('ZFM'), w6('ZFST'), w6('ZFCR'))
check(w6('ZFM') == 180 and w6('ZFST') == 2, 'geradeaus: 3 Punkte je Tick, dann Pause')
check(w6('ZFOY') != oy[0], 'Hindernisse wandern nach oben')
render(cpu, 'tsf_2.png', 3)
# Baum direkt vor dem Skifahrer
s6('ZFOX', w6('ZFX')); s6('ZFOY', 36 + 3); s6('ZFOT', 0); s6('ZFTN', 1)
key(ord(' '))
check(w6('ZFCR') == 1 and w6('ZFFALL') > 0, 'Sturz am Baum')
render(cpu, 'tsf_3.png', 3)
# Yeti: ab 2000 m, scharf links ist zu langsam
s6('ZFM', 8000); s6('ZFFALL', 0); s6('ZFTIN', 0x8000 | 0x6000 | 0); s6('ZFTN', 400)
for i in range(18): s6('ZFOX', 170, 2 * i)
key(ord(' '))
print(w6('ZFYON'), w6('ZFYX'), w6('ZFYY'), w6('ZFX'), w6('ZFST'))
check(w6('ZFYON') == 1 and w6('ZFST') == 3, 'Yeti erwischt den Langsamen')
render(cpu, 'tsf_4.png', 3)
key(ord('n')); check(w6('ZFST') == 0 and w6('ZFM') == 0, 'N: neues Spiel')
key(0x1B); check(w('NWIN') == 0, 'Esc schliesst')
print('ALLES OK' if twbase.ok else 'FEHLER')
