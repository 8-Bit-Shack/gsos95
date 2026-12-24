# 2.4.4: Bank X12 - Programmsymbol in Titelleiste und Taskleiste, Knoepfe und Kennbuchstaben in der
# Menuezeile des Explorers, Groesse der Auswahl in der Statuszeile, Zoom beim Maximieren
from twbase import *
import twbase, t3, sys, os
sys.path.insert(0, 'tools')
from pdread import mount
r1 = mount(t3, os.environ.get('MODIMG', '/tmp/modimg') + '/MODULES.po', 4, '.SCSI2')
X11, X12 = 0x380000, 0x390000
v = lambda n: cpu.rd16(X11 + lbl[n])
cpu = boot(); settle()
def px(x, y):
    b = cpu.mem[0xE12000 + y * 160 + x // 2]
    return b & 15 if x & 1 else b >> 4
def wrec(): return ADDR + lbl['wrecs'] + (w('NWIN') - 1) * 298
def wpos(): return cpu.rd16(wrec() + 2), cpu.rd16(wrec() + 4), cpu.rd16(wrec() + 22), cpu.rd16(wrec() + 24)
def ubt(): return bytes(cpu.mem[X11 + lbl['UBT'] + 1:X11 + lbl['UBT'] + 1 + cpu.mem[X11 + lbl['UBT']]]).decode('latin1')
def ubc(): return bytes(cpu.mem[X12 + lbl['CUBT'] + 1:X12 + lbl['CUBT'] + 1 + cpu.mem[X12 + lbl['CUBT']]]).decode('latin1')
def rest(xx, yy):
    cpu.events += [(0, xx, yy, 0)]; settle()
    cpu.tickofs = getattr(cpu, 'tickofs', 0) + 60; settle(); settle()
VIEWM = lambda: cpu.rd16(ADDR + lbl['VIEWM']) if 'VIEWM' in lbl else None
dclick(30, 16); settle()
x, y, ww, wh = wpos()
print('Fenster', x, y, ww, wh)
ic = {px(xx, yy) for xx in range(x + 5, x + 14) for yy in range(y + 5, y + 14)}
check(9 in ic and 0 in ic, 'Titelleiste: Ordnersymbol links (Farben %s)' % sorted(ic))
tb = {px(xx, yy) for xx in range(138, 148) for yy in range(189, 198)}
check(9 in tb, 'Taskleisten-Knopf: Symbol vor dem Titel (Farben %s)' % sorted(tb))
dclick(176, 71); settle(); settle()
n0 = w('NWIN')
# Kennbuchstaben mit der Wahltaste
key(ord('a'), 0x0800)
check(cpu.rd16(cpu.D + 0x64) == 3, 'Wahltaste-A: Menue Ansicht offen (%d)' % cpu.rd16(cpu.D + 0x64))
render(cpu, 'tui12_0.png', 3)
key(0x1B); check(cpu.rd16(cpu.D + 0x64) == 0, 'Esc schliesst')
key(ord('d'), 0x0800); check(cpu.rd16(cpu.D + 0x64) == 1, 'Wahltaste-D: Datei'); key(0x1B)
key(ord('b'), 0x0800); check(cpu.rd16(cpu.D + 0x64) == 2, 'Wahltaste-B: Bearbeiten'); key(0x1B)
key(ord('q'), 0x0800); check(cpu.rd16(cpu.D + 0x64) == 0, 'Wahltaste-Q: nichts')
und = [px(xx, y + 17 + 9) for xx in range(x + 7, x + 11)]
check(und == [0, 0, 0, 0], 'D von Datei unterstrichen (%s)' % und)
# Statuszeile
click(176, 44)
check(ubc() == 'markiert: 86 KB', 'Statuszeile: Groesse der markierten Datei (%r)' % ubc())
click(250, 44, ) if False else None
cpu.events += [(0, 250, 44, 0), (1, 250, 44, 0, 0x0100), (2, 250, 44, 0, 0x0100)]; settle(); settle()
print('MSELN', w('MSELN'), repr(ubc()))
check(w('MSELN') == 2 and ubc().startswith('markiert: ') and int(ubc().split()[1]) > 86, 'Apfel-Klick dazu: Summe beider Dateien (%r)' % ubc())
key(0x0A if False else 0x15)                       # Pfeil rechts: Einzelauswahl wechselt
print('nach Pfeil', repr(ubc()))
# Knoepfe der Menuezeile
bx = x + ww - 104; by = y + 17 + 5
rest(bx + 6, by); check(v('TPON') == 1 and ubt() == 'Ansicht wechseln', 'Schild ueber Knopf 1: %r' % ubt())
rest(bx + 20, by); check(ubt() == 'Löschen'.encode('latin1').decode('latin1') or ubt().startswith('L'), 'Schild ueber Knopf 2: %r' % ubt())
rest(bx + 34, by); check(ubt() == 'Eigenschaften', 'Schild ueber Knopf 3: %r' % ubt())
vm = w('VIEWM')
click(bx + 6, by); check(w('VIEWM') != vm, 'Knopf 1: Ansicht gewechselt (%d -> %d)' % (vm, w('VIEWM')))
render(cpu, 'tui12_1.png', 3)
click(bx + 6, by); check(w('VIEWM') == vm, 'noch einmal: zurueck')
cpu.tickofs += 120; click(176, 71); print('Auswahl', cpu.rd16(cpu.D + 0x1E), w('MSELN'), w('WIN'))
click(bx + 34, by); check(w('NWIN') == n0 + 1 and w('WIN') == 13, 'Knopf 3: Eigenschaften (Fensterart %d)' % w('WIN'))
key(0x1B); check(w('NWIN') == n0, 'geschlossen')
cpu.tickofs += 120; click(250, 71)
click(bx + 20, by); check(w('NWIN') == n0 + 1 and w('WIN') == 12, 'Knopf 2: Loeschen fragt nach (Fensterart %d)' % w('WIN'))
key(0x1B); check(w('NWIN') == n0, 'abgebrochen')
# Zoom beim Maximieren
frames = set()
o_rd = cpu.rd
def rd(a):
    if (a & 0xFFFFFF) == 0xE0C019 and v('ANM') == 5 and 1 <= v('ANS') <= 7: frames.add(v('ANS'))
    return o_rd(a)
cpu.rd = rd
click(x + ww - 25, y + 9)
check(wpos() == (0, 0, 320, 186) and frames == set(range(1, 8)), 'Maximieren: sieben Rahmen zur vollen Flaeche (%s, %s)' % (sorted(frames), wpos()))
frames.clear()
click(320 - 25, 9)
check(wpos() == (x, y, ww, wh) and frames == set(range(1, 8)), 'Wiederherstellen: Rahmen zurueck (%s)' % (wpos(),))
print('ALLES OK' if twbase.ok else 'FEHLER')
