# 2.4.1: Jukebox (Ordner markieren + Abspielen spielt den ganzen Ordner), Spektrum in Punkten,
# eigenes Bild fuer Musikstuecke im Explorer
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
X11 = 0x380000
EPO = 0x44
def farb(name, B):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = B + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x34)
    run(cpu, 50_000_000, stop_at=ret)
    c = cpu.getP() & 1
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0)
    return c
# --- Bild im Explorer: welche Namen gelten als Musikstueck?
DP = cpu.rd16(ADDR + lbl['MYDP'])
BUF = X11 + lbl['PXH']
def ismod(name, typ=0):
    b = BUF; cpu.wr16(b, typ); cpu.mem[b + 2] = len(name); cpu.mem[b + 3:b + 3 + len(name)] = name.encode(); cpu.mem[b + 3 + len(name)] = 0
    old = bytes(cpu.mem[DP + EPO:DP + EPO + 4]); cpu.wr16(DP + EPO, b & 0xFFFF); cpu.wr16(DP + EPO + 2, b >> 16)
    c = farb('xf_lk_ismod', X11); cpu.mem[DP + EPO:DP + EPO + 4] = old
    return c
for nm, typ, exp in (('AXELF.MOD', 0, 1), ('song.mod', 0xF4, 1), ('UNREAL.XM', 0, 1), ('a.xm', 0, 1), ('TUNE.S3M', 6, 1), ('MOD.ODYSSEY6', 0, 1), ('mod.x', 0, 1),
                     ('README', 4, 0), ('MODERN', 0, 0), ('AXM', 0, 0), ('X.MODS', 0, 0), ('TUNE.MOD', 0x0F, 0), ('MODULES', 0x100, 0), ('A.M', 0, 0), ('XM', 0, 0)):
    check(ismod(nm, typ) == exp, '%-13s Typ $%02X: %s' % (nm, typ, 'Musikstueck' if exp else 'kein Musikstueck'))
# --- Jukebox
BY = wy + 148
def sel(nm):
    i = [n.upper() for n in names()].index(nm.upper()); cpu.wr16(X9 + lbl['MUSEL'], i); return i
check(v9('MUMODE') == 0, 'Modus Einzeln')
sel(':MODULES'); click(wx + 6 + 10, BY + 7)
check(mdir() == ':MODULES' and v9('MUON') == 0, 'Einzeln: Abspielen auf einem Ordner oeffnet ihn nur')
nm_ = names(); print(nm_[:6])
ty_ = [cpu.rd16(X9 + lbl['MUTY'] + 2 * i) for i in range(len(nm_))]
want_ = sorted(range(len(nm_)), key=lambda i: (0 if ty_[i] == 4 else ty_[i], nm_[i].upper()))
check(len(nm_) > 3 and want_ == list(range(len(nm_))) and 1 in ty_ and 2 in ty_, '2.4.12: Liste nach dem Alphabet - [..], Ordner, Dateien (%d Eintraege)' % len(nm_))
click(wx + 188 + 20, wy + 14 + 6)
click(wx + 152 + 10, BY + 7)
check(v9('MUMODE') == 1 and mdir() == '', 'Modus-Knopf: Jukebox')
render(cpu, 'tmujb_0.png', 3)
sel(':MODULES'); click(wx + 6 + 10, BY + 7)
for k in range(4): settle()
ty = [cpu.rd16(X9 + lbl['MUTY'] + 2 * i) for i in range(v9('MUN'))]
first = ty.index(2)
print('Jukebox', mdir(), 'ON', v9('MUON'), 'CUR', v9('MUCUR'), 'erstes Stueck', first, names()[first])
check(mdir() == ':MODULES' and v9('MUON') == 1 and v9('MUCUR') == first, 'Jukebox: Abspielen auf dem Ordner spielt sein erstes Stueck (%s)' % names()[v9('MUCUR')] if v9('MUCUR') < 60 else '-')
cpu.wr16(X9 + lbl['MUEND'], 1)
for k in range(6): settle()
print('nach Ende', 'ON', v9('MUON'), 'CUR', v9('MUCUR'), 'ERR', v9('MUERR'))
check(v9('MUON') == 1 and v9('MUCUR') == first + 1, 'Stueck zu Ende: das naechste folgt von selbst (%d)' % v9('MUCUR'))
# --- 2.4.2: Fortschrittslinie, Klick springt im Stueck
def px(x, y):
    b = cpu.mem[0xE12000 + y * 160 + x // 2]
    return b & 15 if x & 1 else b >> 4
PX0 = wx + 184; PY = wy + 105
ln = v9('MULEN'); ps = v9('MUPOS')
print('Stueck', ln, 'Lage', ps)
line = [px(PX0 + i, PY) for i in range(98)]
check(set(line) <= {13, 1} and line.count(13) == ps * 98 // ln, 'Fortschrittslinie: %d von 98 Punkten gefuellt bei Lage %d/%d' % (line.count(13), ps, ln))
click(PX0 + 49, PY)
for k in range(2): settle()
want = 49 * ln // 98
print('nach Klick', v9('MUPOS'), 'Zeile', v9('MUROW'), 'ON', v9('MUON'), 'END', v9('MUEND'))
check(v9('MUON') == 1 and want <= v9('MUPOS') <= want + 1 and v9('MUCUR') == first + 1, 'Klick in die Mitte: weiter bei Lage %d (%d), gleiches Stueck' % (want, v9('MUPOS')))
line = [px(PX0 + i, PY) for i in range(98)]
check(line.count(13) >= 45, 'Linie folgt (%d Punkte)' % line.count(13))
click(PX0 + 2, PY)
for k in range(2): settle()
check(v9('MUON') == 1 and v9('MUPOS') <= 1 and v9('MUCUR') == first + 1, 'Klick ganz links: zurueck an den Anfang, kein Wechsel zum naechsten Stueck (%d)' % v9('MUPOS'))
render(cpu, 'tmujb_p.png', 3)
# --- Spektrum in Punkten
VY = wy + 129
for k in range(3): click(wx + 184 + 10, VY + 7)
check(v9('MUOSC') == 3, 'Ansicht-Knopf: Balken, Oszi, Spektrum, Punkte (%d)' % v9('MUOSC'))
for k in range(6): settle()
pxd = [cpu.rd16(X11 + lbl['PXD'] + 2 * i) for i in range(49)]
pxh = [cpu.rd16(X11 + lbl['PXH'] + 2 * i) for i in range(49)]
print('Pegel', pxd); print('Hoehen', pxh)
check(max(pxd) > 8 and sum(1 for d in pxd if d) >= 6, 'Spektrum hat Ausschlag in mehreren Spalten (%d)' % sum(1 for d in pxd if d))
RX0 = wx + 184; SY0 = wy + (v9('MUSY') - 16); VH = v9('MUVH')
area = [[px(RX0 + xx, SY0 + yy) for xx in range(98)] for yy in range(VH)]
cols = {c for row in area for c in row}
check(cols <= {0, 10, 9, 7, 15} and 10 in cols, 'nur Schwarz, Gruen, Gelb, Rot, Weiss (%s)' % sorted(cols))
dark_rows = all(set(area[yy]) == {0} for yy in range(VH - 2, -1, -2))
dark_cols = all(area[yy][xx] == 0 for yy in range(VH) for xx in range(1, 98, 2))
check(dark_rows and dark_cols, 'Punkte: jede zweite Zeile und Spalte dunkel')
# laufend wird nur die Aenderung gezeichnet (kein Flackern): Bild und Pegel muessen trotzdem uebereinstimmen
fills = {'n': 0}
for rnd in range(4):
    for k in range(5): settle()
    pxh = [cpu.rd16(X11 + lbl['PXH'] + 2 * i) for i in range(49)]
    pxq = [cpu.rd16(X11 + lbl['PXQ'] + 2 * i) for i in range(49)]
    area = [[px(RX0 + xx, SY0 + yy) for xx in range(98)] for yy in range(VH)]
    bad = 0
    for c in range(49):
        for idx in range(VH):
            got = area[VH - 1 - idx][c * 2]
            want = 15 if pxq[c] and idx == pxq[c] - 1 else (0 if idx & 1 or idx >= pxh[c] else None)
            if want is None: bad += got not in (10, 9, 7)
            else: bad += got != want
    check(bad == 0, 'laufende Anzeige %d: Bild stimmt mit den Pegeln ueberein (%d Abweichungen, hoechste Saeule %d)' % (rnd, bad, max(pxh)))
ma = 0xE12000 + (SY0 + 3) * 160 + (RX0 + 1) // 2      # Marke in einer dunklen Spalte: bleibt, wenn nicht alles neu gemalt wird
keep = cpu.mem[ma]; cpu.mem[ma] = (keep & 0xF0 | 5) if (RX0 + 1) & 1 else (keep & 0x0F | 0x50)
for k in range(8): settle()
check(px(RX0 + 1, SY0 + 3) == 5, 'laufend wird die Flaeche nicht geloescht und neu gemalt (kein Flackern)')
cpu.mem[ma] = keep
render(cpu, 'tmujb_1.png', 3)
# 2.4.12: I = Auskunft, T = Streamen aus/an (bleibt gespeichert)
X11 = 0x380000; import t3
b12 = lambda n: cpu.rd16(0x390000 + lbl[n])
key(ord('i')); settle()
check(b12('BLON') != 0, 'I: Auskunft als Blase'); render(cpu, 'tmujb_i.png', 3)
def px_(x, y): b = cpu.mem[0xE12000 + y * 160 + x // 2]; return b >> 4 if x % 2 == 0 else b & 15
cpu.events.append((0, 150, 60, 0)); settle(); far = [px_(b12('BLX') + 2, 174)]
for i in range(3): settle(); far.append(px_(b12('BLX') + 2, 174))
check(b12('BLON') != 0 and all(c == 9 for c in far), '2.4.12: das Schild bleibt gelb, waehrend der Player sein Fenster neu zeichnet (%s)' % far)
key(ord('t')); settle()
check(cpu.rd16(X11 + lbl['MUSTOFF']) == 1 and b12('BLON') != 0, 'T: Streamen aus'); render(cpu, 'tmujb_t.png', 3)
check(any('GSOS95.UI2' in k.upper() for k in t3.FILES), 'und gespeichert')
key(ord('t')); settle()
check(cpu.rd16(X11 + lbl['MUSTOFF']) == 0, 'noch einmal T: wieder an')
click(wx + 243 + 4, BY + 3 + 4); settle()
check(cpu.rd16(X11 + lbl['MUSTOFF']) == 1, 'Klick auf das Kaestchen Streamen: aus'); render(cpu, 'tmujb_s.png', 3)
click(wx + 243 + 30, BY + 3 + 4); settle()
check(cpu.rd16(X11 + lbl['MUSTOFF']) == 0, 'Klick auf das Wort daneben: wieder an')
click(wx + 222 + 8, BY + 7); settle()
cpu.tickofs = getattr(cpu, 'tickofs', 0) + 900; settle(); settle()
click(wx + 184 + 10, VY + 7)
check(v9('MUOSC') == 0, 'danach wieder Balken')
# --- 2.4.4: Spielzeit
X12 = 0x390000
t0 = cpu.rd16(X12 + lbl['MTE'])
cpu.tickofs = getattr(cpu, 'tickofs', 0) + 60 * 75
for k in range(4): settle()
t1 = cpu.rd16(X12 + lbl['MTE'])
tx = bytes(cpu.mem[X12 + lbl['CUBT'] + 1:X12 + lbl['CUBT'] + 1 + cpu.mem[X12 + lbl['CUBT']]]).decode('latin1')
print('Spielzeit', t0, t1, repr(tx))
check(75 <= t1 - t0 <= 78 and tx.count(':') == 1 and int(tx.split(':')[0]) * 60 + int(tx.split(':')[1]) == t1, '75 Sekunden spaeter: Spielzeit %r' % tx)
# --- 2.4.4: Sprechblase beim Wechsel des Stuecks, wenn ein anderes Fenster vorn ist
X12 = 0x390000
b12 = lambda n: cpu.rd16(X12 + lbl[n])
def cubt(): return bytes(cpu.mem[X12 + lbl['CUBT'] + 1:X12 + lbl['CUBT'] + 1 + cpu.mem[X12 + lbl['CUBT']]]).decode('latin1')
check(b12('BLON') == 0, 'Musikfenster vorn: bisher keine Sprechblase')
cur = v9('MUCUR')
cpu.events += [(0, 250, 150, 0)]; settle()
farb('xf_ds_open', 0x320000); settle()
check(w('WIN') == 60, 'ein anderes Fenster (Designs) vorn')
before = bytes(cpu.mem[0xE12000 + 168 * 160:0xE12000 + 186 * 160])
cpu.wr16(X9 + lbl['MUEND'], 1)
for k in range(6): settle()
print('Blase', b12('BLON'), repr(cubt()), b12('BLX'), b12('BLW'))
check(v9('MUCUR') == cur + 1 and b12('BLON') == 1 and cubt() == 'Musik: ' + names()[cur + 1].upper(), 'naechstes Stueck: Sprechblase mit dem Namen (%r)' % cubt())
check(px(b12('BLX') + 2, 172 + 2) == 9 and b12('BLX') + b12('BLW') <= 318, 'gelbes Schild ueber dem Infobereich')
render(cpu, 'tmujb_b.png', 3)
cpu.tickofs = getattr(cpu, 'tickofs', 0) + 300; settle(); settle()
after = bytes(cpu.mem[0xE12000 + 168 * 160:0xE12000 + 186 * 160])
dd = [i for i in range(len(after)) if after[i] != before[i]]
print('BLON', b12('BLON'), 'Abweichungen', len(dd), sorted({168 + i // 160 for i in dd}), sorted({(i % 160) * 2 for i in dd})[:12])
check(b12('BLON') == 0 and not dd, 'nach vier Sekunden weg, ohne Reste')
cpu.wr16(X9 + lbl['MUEND'], 1)
for k in range(6): settle()
check(b12('BLON') == 1, 'wieder ein Wechsel: wieder eine Blase')
key(0x1B)
check(b12('BLON') == 0 and w('WIN') == 57, 'Tastendruck nimmt sie weg (Designs zu, Musik vorn)')
click(wx + 58 + 10, BY + 7)
check(v9('MUON') == 0, 'Anhalten')
key(0x1B)
print('ALLES OK' if twbase.ok else 'FEHLER')
