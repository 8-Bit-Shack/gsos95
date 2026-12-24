# 2.4.2: Tipp des Tages (Fensterart 69), Schalter "Tipps" in den Designs
from twbase import *
import twbase
X5, X11 = 0x320000, 0x380000
cpu = boot(); settle()
LKF = ADDR + lbl['NPREF'] + 2020
def wrec(): return ADDR + lbl['wrecs'] + (w('NWIN') - 1) * 298
def wpos(): return cpu.rd16(wrec() + 2), cpu.rd16(wrec() + 4)
def far(name, B):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = B + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 400_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0); settle()
ON = lambda: cpu.mem[LKF + 2] & 1 == 0
cpu.wr16(X11 + lbl['TWB'], 0); settle(); settle()
check(ON() and w('NWIN') == 1 and w('WIN') == 69, 'ab Werk: nach dem Start erscheint der Tipp des Tages')
x, y = wpos()
click(x + 8 + 4, y + 72 + 4)
check(not ON(), 'Kaestchen im Fenster: aus')
key(0x1B); check(w('NWIN') == 0, 'Esc schliesst')
cpu.wr16(X11 + lbl['TWB'], 0); settle(); settle()
check(w('NWIN') == 0, 'abgeschaltet: beim naechsten Start kein Tipp')
far('xf_ds_open', X5); x, y = wpos()
click(x + 216 + 20, y + 90 + 12 * 4 + 5)
check(ON() and w('NWIN') == 2 and w('WIN') == 69, 'Designs > Tipps: eingeschaltet, Fenster erscheint gleich (Art %d)' % w('WIN'))
render(cpu, 'ttw_0.png', 3)
x, y = wpos(); t0 = cpu.mem[LKF + 3]
TW_W, TW_H = 252, 108
click(x + TW_W - 160 + 20, y + TW_H - 20 + 7)
check(cpu.mem[LKF + 3] == (t0 + 1) & 7 and w('WIN') == 69, 'Naechster Tipp')
for k in range(8): key(ord('n'))
check(cpu.mem[LKF + 3] == (t0 + 1) & 7, 'acht Tipps ringsum (Taste N)')
render(cpu, 'ttw_1.png', 3)
click(x + 8 + 4, y + 72 + 4)
check(not ON(), 'Kaestchen: aus')
click(x + 8 + 40, y + 72 + 4)
check(ON(), 'Klick auf den Text: wieder ein')
t1 = cpu.mem[LKF + 3]
click(x + TW_W - 66 + 20, y + TW_H - 20 + 7)
check(w('NWIN') == 1 and cpu.mem[LKF + 3] == (t1 + 1) & 7, 'Schliessen: Fenster zu, naechstes Mal der naechste Tipp')
key(0x1B)
check(w('NWIN') == 0, 'Designs zu')
# beim Start: Merker zuruecksetzen wie nach einem Neustart
cpu.wr16(X11 + lbl['TWB'], 0); settle(); settle()
check(w('NWIN') == 1 and w('WIN') == 69, 'eingeschaltet: nach dem Start erscheint der Tipp einmal')
key(0x0D); settle()
check(w('NWIN') == 0, 'Return schliesst')
settle(); check(w('NWIN') == 0, 'und kommt nicht wieder')
print('ALLES OK' if twbase.ok else 'FEHLER')
