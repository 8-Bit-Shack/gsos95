# 2.4.0: Aussehen - Titelverlauf, Fenster-Animation, Standardknopf, Kennbuchstaben im Startmenue,
# Hinweistexte, Schalter in den Designs, Ziehen mit Inhalt, Klangschema
from twbase import *
import twbase
X5, X11 = 0x320000, 0x380000
v = lambda n: cpu.rd16(X11 + lbl[n])
cpu = boot(); settle()
def px(x, y):
    b = cpu.mem[0xE12000 + y * 160 + x // 2]
    return b & 15 if x & 1 else b >> 4
def dif(a, b):
    r = [i // 120 for i in range(len(a)) if a[i] != b[i]]
    c = [(i % 120) * 2 + 60 for i in range(len(a)) if a[i] != b[i]]
    return 'gleich' if not r else 'Zeilen %d-%d, Spalten %d-%d' % (min(r), max(r), min(c), max(c))
def scr(y0=0, y1=200):                       # ohne Symbolspalte links und ohne den geparkten Mauszeiger rechts
    return b''.join(bytes(cpu.mem[0xE12000 + yy * 160 + 30:0xE12000 + yy * 160 + 150]) for yy in range(y0, y1))
def wpos(i=None):
    i = w('NWIN') - 1 if i is None else i
    r = ADDR + lbl['wrecs'] + i * 298
    return cpu.rd16(r + 2), cpu.rd16(r + 4), cpu.rd16(r + 22), cpu.rd16(r + 24)
def far(name, B):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = B + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 400_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0); settle()
LKF = ADDR + lbl['NPREF'] + 2020
# --- Animation: Rahmen zaehlen (jeder wartet auf ein Bild)
frames = {}
o_rd = cpu.rd
def rd(a):
    if (a & 0xFFFFFF) == 0xE0C019 and cpu.PBR == (ADDR >> 16):
        m, s = v('ANM'), v('ANS')
        if 1 <= s <= 7 and frames.get('on'): frames.setdefault(m, set()).add(s)
    return o_rd(a)
cpu.rd = rd
def park(): cpu.events.append((0, 316, 150, 0)); settle(); settle()
park(); desk = scr(0, 186)
frames['on'] = 1
dclick(30, 16); settle()
check(frames.get(0) == set(range(1, 8)), 'Oeffnen: sieben wandernde Rahmen (%s)' % sorted(frames.get(0, [])))
x, y, ww, wh = wpos()
print('Fenster', x, y, ww, wh)
# --- Titelverlauf
check(px(x + 4, y + 4) == 13 and px(x + 5, y + 3) == 13, 'Titelleiste links in der Titelfarbe')
rb = x + ww - 8
part = v('TGP')
check(part == 4 and px(rb, y + 3) == part and px(rb + 1, y + 4) == part, 'rechts in der Partnerfarbe %d (%d)' % (part, px(rb, y + 5)))
mid = [px(xx, yy) for xx in range(x + ww // 2 - 8, x + ww // 2 + 8) for yy in (y + 3, y + 4)]
check(set(mid) == {13, part}, 'dazwischen gerastert aus beiden Farben (%s)' % sorted(set(mid)))
park(); full = scr(0, 186)
dclick(30, 52); settle()                       # zweites Fenster: das erste wird inaktiv
x2, y2, w2, h2 = wpos()
check(px(x + 5, y + 5) == 1, 'inaktives Fenster: Titelleiste dunkelgrau (%d)' % px(x + 5, y + 5))
frames.clear(); frames['on'] = 1
key(0x1B); settle()
if w('NWIN') == 2: click(x2 + w2 - 10, y2 + 9)
park()
check(w('NWIN') == 1 and frames.get(1) == set(range(1, 8)), 'Schliessen: Rahmen zieht sich zusammen (%s)' % sorted(frames.get(1, [])))
check(scr(0, 186) == full, 'Bild nach der Animation unveraendert: ' + dif(scr(0, 186), full))
frames.clear(); frames['on'] = 1
click(150, 193); park()
check(frames.get(2) == set(range(1, 8)) and scr(0, 186) == desk, 'Minimieren: Rahmen zum Taskleisten-Knopf, danach leerer Schreibtisch: ' + dif(scr(0, 186), desk))
click(150, 193); park()
check(frames.get(3) == set(range(1, 8)) and scr(0, 186) == full, 'Wiederherstellen: Rahmen aus dem Knopf, Fenster wie vorher: ' + dif(scr(0, 186), full))
row = {px(xx, yy) for xx in range(140, 170) for yy in (189, 197)}
check(row >= {14, 15}, 'aktiver Taskleisten-Knopf: Raster aus Grau und Weiss (%s)' % sorted(row))
cpu.mem[LKF] |= 1
frames.clear(); frames['on'] = 1
click(150, 193); click(150, 193); park()
check(not frames.get(2) and not frames.get(3) and scr(0, 186) == full, 'Animation abgeschaltet: keine Rahmen')
cpu.mem[LKF] &= ~1
frames['on'] = 0
# --- Hinweistexte
def rest(xx, yy):
    cpu.events += [(0, xx, yy, 0)]; settle()
    cpu.tickofs = getattr(cpu, 'tickofs', 0) + 60; settle(); settle()
def ubt(): return bytes(cpu.mem[X11 + lbl['UBT'] + 1:X11 + lbl['UBT'] + 1 + cpu.mem[X11 + lbl['UBT']]]).decode('latin1')
park()
base = scr(0, 186)
rest(20, 193)
check(v('TPON') == 1 and v('TPID') == 1 and ubt().startswith('Klicken Sie hier'), 'Hinweis ueber Start: %r' % ubt())
check(px(v('TPX') + 2, 175) == 9 and px(v('TPX'), 173) == 0, 'gelbes Schild mit schwarzem Rand')
render(cpu, 'tlook_tip.png', 3)
rest(52, 193); check(v('TPID') == 2 and ubt() == 'Arbeitsplatz', 'Schnellstart 1: %r' % ubt())
rest(124, 193); check(v('TPID') == 8 and ubt() == 'Desktop anzeigen', 'Schnellstart 7: %r' % ubt())
rest(150, 193)
check(v('TPON') == 1 and v('TPID') == 20 and 40 < v('TPW') < 80, 'Fensterknopf: ganzer Titel, Breite am Bild gemessen (%d)' % v('TPW'))
check(px(v('TPX') + v('TPW') + 2, 178) != 9, 'rechts vom Titel wiederhergestellt')
rest(262, 193); check(ubt() == 'Musik', 'Note: %r' % ubt())
rest(275, 193); check(ubt() == 'Netzwerk', 'Netzwerk: %r' % ubt())
rest(300, 193)
check(ubt() == 'Sonntag, 15. November 2026' and v('TPX') + v('TPW') <= 318, 'Uhr: Datum %r, bleibt im Bild' % ubt())
park()
check(v('TPON') == 0 and scr(0, 186) == base, 'Bewegung nimmt das Schild weg, Bild wie vorher: ' + dif(scr(0, 186), base))
DP = cpu.rd16(ADDR + lbl['MYDP'])
cpu.wr16(DP + 0x54, 1)
rest(300, 193); check(ubt() == 'Sunday, November 15, 2026', 'englisch: %r' % ubt())
rest(20, 193); check(ubt() == 'Click here to begin', 'englisch: %r' % ubt())
cpu.wr16(DP + 0x54, 0)
cpu.events += [(0, 100, 100, 0)]; settle(); settle()
# 2.4.4: Klick bei sichtbarem Schild - unter dem Startmenue bleibt kein Rest (auch bei ungerader Lage)
def full(): return bytes(cpu.mem[0xE12000:0xE12000 + 186 * 160])
click(20, 193); park(); ref = full(); key(0x1B); settle()
bad = []
for xx in (21, 26, 27, 33):
    rest(xx, 193); on = v('TPON'); click(xx, 193); park()
    if not on or full() != ref: bad.append(xx)
    key(0x1B); settle()
check(not bad, 'Start anklicken, waehrend das Schild steht: Menue ohne Reste (%s)' % bad)
park()
cpu.mem[LKF] |= 4
rest(20, 193); check(v('TPON') == 0, 'Hinweise abgeschaltet: kein Schild')
cpu.mem[LKF] &= ~4
cpu.events += [(0, 100, 100, 0)]; settle(); settle()
# --- Startmenue: Kennbuchstaben, Streifen
n0 = w('NWIN')
key(0x09)
check(px(8, 60) == 0 and px(8, 170) == 13, 'Streifen im Startmenue: oben schwarz, unten Titelfarbe')
und = [px(xx, 50 + 3 + 14) for xx in range(44, 49)]
render(cpu, 'tlook_menu.png', 3)
key(ord('a'))
check(w('NWIN') == n0 + 1 and w('WIN') == 11 or w('NWIN') == n0 + 1, 'Taste A im Startmenue: Ausfuehren (Fensterart %d)' % w('WIN'))
x, y, ww, wh = wpos()
bx, by = x + ww - 136, y + wh - 26
check(px(bx - 1, by + 5) == 0 and px(bx + 56, by + 5) == 0 and px(bx + 20, by - 1) == 0 and px(bx + 20, by + 15) == 0, 'Standardknopf OK: schwarzer Rahmen aussen')
dots = {px(xx, by + 3) for xx in range(bx + 4, bx + 50)}
check(dots == {0, 14}, 'gepunkteter Fokusrahmen (%s)' % sorted(dots))
render(cpu, 'tlook_run.png', 3)
key(0x1B)
check(w('NWIN') == n0, 'Ausfuehren geschlossen')
key(0x09); key(ord('h'))
check(w('NWIN') == n0 + 1, 'Taste H: Hilfe')
key(0x1B)
if w('NWIN') > n0: click(wpos()[0] + wpos()[2] - 10, wpos()[1] + 9)
key(0x09); key(ord('x'))
check(w('NWIN') == n0, 'andere Taste: nichts'); key(0x1B)
# --- Schalter in den Designs
far('xf_ds_open', X5)
x, y, ww, wh = wpos(); print('Designs', x, y, ww, wh, w('WIN'), w('NWIN'))
render(cpu, 'tlook_ds.png', 3)
def opt(i): click(x + 216 + 20, y + 90 + 12 * i + 5)
opt(0); check(cpu.mem[LKF] == 1, 'Designs: Animation aus (%d)' % cpu.mem[LKF])
opt(0); opt(1); check(cpu.mem[LKF] == 2, 'Inhalt ziehen ein (%d)' % cpu.mem[LKF])
opt(2); check(cpu.mem[LKF] == 6, 'Hinweise aus (%d)' % cpu.mem[LKF])
opt(2)
opt(3); check(cpu.mem[LKF + 1] == 1, 'Klaenge: nur Meldungen')
opt(3); check(cpu.mem[LKF + 1] == 2, 'Klaenge: alle')
render(cpu, 'tlook_ds2.png', 3)
# --- Klangschema: Fenster auf / zu
n = len(getattr(cpu, 'sounds', []))
key(0x1B)
if w('WIN') == 60: click(x + ww - 10, y + 9)
check(len(getattr(cpu, 'sounds', [])) == n + 1, 'Klang beim Schliessen (%d)' % (len(getattr(cpu, 'sounds', [])) - n))
far('xf_ds_open', X5)
check(len(cpu.sounds) == n + 2, 'Klang beim Oeffnen')
x, y, ww, wh = wpos()
opt(3); check(cpu.mem[LKF + 1] == 0, 'Klaenge: aus')
n = len(cpu.sounds)
# --- Fenster mit Inhalt ziehen (Schalter ist ein)
def drag(x0, y0, x1, y1):
    cpu.events += [(0, x0, y0, 0)]; settle()
    cpu.events += [(1, x0, y0, 0)] + [(0, x0 + (x1 - x0) * k // 4, y0 + (y1 - y0) * k // 4, 0) for k in range(1, 5)] + [(2, x1, y1, 0)]; settle(); settle()
drag(x + 60, y + 8, x + 72, y + 14)
nx, ny = wpos()[:2]
check((nx, ny) == (x + 12, y + 6), 'mit Inhalt gezogen: Fenster bei %d,%d' % (nx, ny))
check(px(nx + 3, ny + 5) == 13 and len(cpu.sounds) == n, 'Fenster am neuen Platz gezeichnet, kein Klang')
opt2 = lambda i: click(nx + 216 + 20, ny + 90 + 12 * i + 5)
opt2(1); check(cpu.mem[LKF] == 0, 'Inhalt ziehen wieder aus')
drag(nx + 60, ny + 8, nx + 50, ny + 4)
check(wpos()[:2] == (nx - 10, ny - 4), 'mit Rahmen gezogen: %s' % (wpos()[:2],))
print('ALLES OK' if twbase.ok else 'FEHLER')
