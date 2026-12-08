# 2.1.86: Explorer > Ansicht > Zwei Fenster (untereinander)
from twbase import *
import twbase
cpu = boot(); settle()
WX, WY, MBY = 40, 16, 33
click(53, 193)                                  # Schnellstart: Arbeitsplatz
check(w('NWIN') == 1, 'Arbeitsplatz offen')
def recw(i, off): return cpu.rd16(ADDR + lbl['wrecs'] + i * 38 + off) if False else None
x0, y0 = cpu.rd16(ADDR + lbl['wrecs'] + 2), cpu.rd16(ADDR + lbl['wrecs'] + 4)
ax = lambda rel: x0 + rel - WX
ay = lambda rel: y0 + rel - WY
mbx = cpu.rd16(ADDR + lbl['MBXT'] + 4)
click(ax(mbx + 6), ay(MBY + 4))                 # Menue Ansicht
check(cpu.mem[cpu.D + 0x64] == 3, 'Ansicht offen (DROP %d)' % cpu.mem[cpu.D + 0x64])
render(cpu, 'ttwo_0.png', 3)
click(ax(mbx + 20), ay(WY + 28 + 2 + 5 * 12 + 6))    # 6. Eintrag: Zwei Fenster
render(cpu, 'ttwo_1.png', 3)
check(w('NWIN') == 2, 'zweites Explorer-Fenster (NWIN %d)' % w('NWIN'))
RS = lbl['wrecs']; sz = 298
a = [cpu.rd16(ADDR + RS + i) for i in (2, 4, 22, 24)]
b = [cpu.rd16(ADDR + RS + sz + i) for i in (2, 4, 22, 24)]
print('oben', a, 'unten', b)
check(a == [0, 0, 320, 93] and b == [0, 93, 320, 93], 'untereinander angeordnet')
print('ALLES OK' if twbase.ok else 'FEHLER')
