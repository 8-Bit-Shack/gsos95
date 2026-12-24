# 2.4.0: Rollbalken der Musikliste: Pfeile (eine Zeile), Spur (eine Seite), Schieber ziehen
from twbase import *
import twbase, t3, sys, os
sys.path.insert(0, 'tools')
from pdread import mount
X9 = 0x360000
v9 = lambda n: cpu.rd16(X9 + lbl[n])
IMG = os.environ.get('MODIMG', '/tmp/modimg')
r1 = mount(t3, IMG + '/MODULES.po', 4, '.SCSI2')
r2 = mount(t3, IMG + '/Audio_and_Utilities.hdv', 5, '.SCSI3')
cpu = boot(); settle()
def far(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X9 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 400_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0); settle()
def names():
    return [bytes(cpu.mem[X9 + lbl['MUNM'] + 32 * i + 1:X9 + lbl['MUNM'] + 32 * i + 1 + cpu.mem[X9 + lbl['MUNM'] + 32 * i]]).decode('latin1') for i in range(v9('MUN'))]
def mdir(): return bytes(cpu.mem[X9 + lbl['MUDIR'] + 2:X9 + lbl['MUDIR'] + 2 + cpu.mem[X9 + lbl['MUDIR']]]).decode()
far('xf_mu_open')
print('Start', mdir(), names())
check(mdir().upper() == ':SYSTEM.DISK:MUSIK', '*:MUSIK aufgeloest (%s)' % mdir())
def wpos():
    i = w('NWIN') - 1
    return cpu.rd16(ADDR + lbl['wrecs'] + i * 298 + 2), cpu.rd16(ADDR + lbl['wrecs'] + i * 298 + 4)
wx, wy = wpos(); print('Fenster', wx, wy)
click(wx + 188 + 20, wy + 14 + 6)          # Hoch
print('Hoch', mdir(), len(names()))
check(mdir().upper() == ':SYSTEM.DISK', 'Hoch: Laufwerk (%s)' % mdir())
click(wx + 188 + 20, wy + 14 + 6)          # Hoch
print('Hoch', mdir(), names())
check(mdir() == '' and set(n.upper() for n in names()) >= {':SYSTEM.DISK', ':MODULES', ':UTILS.AUDIO'}, 'Hoch: alle Laufwerke (%s)' % names())
render(cpu, 'tmuimg_0.png', 3)
def openrow(nm):
    i = [n.upper() for n in names()].index(nm.upper())
    cpu.wr16(X9 + lbl['MUTOP'], max(0, i - 3))
    row = i - v9('MUTOP')
    click(wx + 6 + 30, wy + 28 + 2 + row * 10 + 5)
openrow(':MODULES')
n = v9('MUN'); mx = n - 10
check(n == 52, 'MODULES: 52 Eintraege (%d)' % n)
sx = wx + 6 + 150 + 2 + 7; sy = wy + 28; sh = 104
cpu.wr16(X9 + lbl['MUTOP'], 0); far('xf_mu_open')
render(cpu, 'tmusb_0.png', 3)
sel0 = v9('MUSEL')
click(sx, sy + sh - 6); check(v9('MUTOP') == 1, 'Pfeil runter: eine Zeile (%d)' % v9('MUTOP'))
click(sx, sy + sh - 6); click(sx, sy + sh - 6); check(v9('MUTOP') == 3, 'dreimal runter (%d)' % v9('MUTOP'))
click(sx, sy + 6); check(v9('MUTOP') == 2, 'Pfeil hoch (%d)' % v9('MUTOP'))
click(sx, sy + sh - 16); check(v9('MUTOP') == 12, 'Spur unterhalb: eine Seite vor (%d)' % v9('MUTOP'))
check(v9('MUSEL') == sel0, 'Auswahl bleibt beim Rollen (%d)' % v9('MUSEL'))
render(cpu, 'tmusb_1.png', 3)
click(sx, sy + 14); check(v9('MUTOP') == 2, 'Spur oberhalb: eine Seite zurueck (%d)' % v9('MUTOP'))
for i in range(8): click(sx, sy + sh - 16)
check(v9('MUTOP') == mx, 'Ende: oberste Zeile hoechstens %d (%d)' % (mx, v9('MUTOP')))
click(sx, sy + sh - 6); check(v9('MUTOP') == mx, 'am Ende kein Weiterrollen')
render(cpu, 'tmusb_2.png', 3)
# Schieber ziehen: vom Ende nach ganz oben, dann in die Mitte
X11 = 0x380000
tp = cpu.rd16(X11 + lbl['QSBTP']); th = cpu.rd16(X11 + lbl['QSBTH']); tl = cpu.rd16(X11 + lbl['QSBTL'])
print('Schieber', tp, th, tl)
check(th >= 8 and th == tl * 10 // n, 'Schieberhoehe nach Anteil (%d von %d)' % (th, tl))
ty = sy + 12 + (tl - th) + th // 2            # Mitte des Schiebers am Ende
def drag(y0, y1):
    cpu.events += [(0, sx, y0, 0)]; settle()
    cpu.events += [(1, sx, y0, 0)] + [(0, sx, y0 + (y1 - y0) * k // 4, 0) for k in range(1, 5)] + [(2, sx, y1, 0)]; settle(); settle()
drag(ty, sy)
check(v9('MUTOP') == 0, 'Schieber ganz nach oben gezogen (%d)' % v9('MUTOP'))
render(cpu, 'tmusb_3.png', 3)
drag(sy + 12 + th // 2, sy + 12 + (tl - th) // 2 + th // 2)
check(abs(v9('MUTOP') - mx // 2) <= 1, 'Schieber in die Mitte gezogen (%d)' % v9('MUTOP'))
# 2.4.1: Maustaste auf dem Pfeil gedrueckt halten rollt nach kurzer Pause weiter
cpu.wr16(X9 + lbl['MUTOP'], 0); far('xf_mu_open')
cpu.events += [(0, sx, sy + sh - 6, 0)]; settle()
cpu.events += [(1, sx, sy + sh - 6, 0)]
run(cpu, 600_000); t1 = v9('MUTOP')
run(cpu, 6_000_000); t2 = v9('MUTOP')
cpu.events += [(2, sx, sy + sh - 6, 0)]; settle(); settle()
t3_ = v9('MUTOP')
print('halten', t1, t2, t3_)
check(t1 == 1, 'gedrueckt: erst eine Zeile, dann Pause (%d)' % t1)
check(t2 >= 4, 'gehalten: rollt weiter (%d Zeilen)' % t2)
click(100, 150 if False else sy + 40) if False else None
settle(); check(v9('MUTOP') == t3_, 'losgelassen: steht (%d)' % v9('MUTOP'))
cpu.wr16(X9 + lbl['MUTOP'], mx - 2)
cpu.events += [(1, sx, sy + sh - 6, 0)]; run(cpu, 30_000_000, stop_at=ML)
check(v9('MUTOP') == mx, 'bis zum Anschlag gehalten: bleibt bei %d (%d)' % (mx, v9('MUTOP')))
cpu.events += [(2, sx, sy + sh - 6, 0)]; settle(); settle()
# kurze Liste: kein Schieber, Klick ohne Wirkung
click(wx + 188 + 20, wy + 14 + 6); click(wx + 188 + 20, wy + 14 + 6)
check(mdir() == '', 'Laufwerksliste')
click(sx, sy + sh - 6); click(sx, sy + 40)
check(v9('MUTOP') == 0 and cpu.rd16(X11 + lbl['QSBTH']) == 0, 'kurze Liste: kein Schieber, nichts rollt')
render(cpu, 'tmusb_4.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
