# 2.1.84: Extras - Selbsttest, Protokoll, Zeichentabelle, Lupe, Designs, Strg-Z, Musik (MOD)
from twbase import *
import twbase, t3, struct, subprocess
X5, X6 = 0x320000, 0x330000
X9 = 0x360000                            # 2.1.86: Musik liegt in Bank X9
subprocess.run(['python3', 'tools/mkmod.py', 'demo/GSOS95.MOD'], check=True, capture_output=True)
subprocess.run(['python3', 'tools/mkwall.py', 'demo/wall'], check=True, capture_output=True)
F, FS = t3.FILES, t3.FS
F[':SYSTEM.DISK:SYSTEM:GSOS95.LOG'] = b'\r'.join(b'03.12.2026 10:%02d Ereignis %d' % (i, i) for i in range(40)) + b'\r'
FS[':SYSTEM.DISK:SYSTEM'].append(('GSOS95.LOG', 0x04))
FS[':SYSTEM.DISK'] += [('HINTERGRUND', 0x0F), ('MUSIK', 0x0F)]
FS[':SYSTEM.DISK:HINTERGRUND'] = [('WOLKEN', 0xC1), ('KACHELN', 0xC1)]
F[':SYSTEM.DISK:HINTERGRUND:WOLKEN'] = open('demo/wall/WOLKEN', 'rb').read()
F[':SYSTEM.DISK:HINTERGRUND:KACHELN'] = open('demo/wall/KACHELN', 'rb').read()
FS[':SYSTEM.DISK:MUSIK'] = [('GSOS95.MOD', 0x06)]
F[':SYSTEM.DISK:MUSIK:GSOS95.MOD'] = open('demo/GSOS95.MOD', 'rb').read()
cpu = boot(); settle()
def far(name, bank):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = bank + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 400_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0)
    settle()
v5 = lambda n: cpu.rd16(X5 + lbl[n])
v6 = lambda n: cpu.rd16(X6 + lbl[n])
v9 = lambda n: cpu.rd16(X9 + lbl[n])
def buf():
    h = X5 + lbl['G9H']; hp = cpu.rd16(h) | cpu.mem[h + 2] << 16
    p = cpu.rd16(hp) | cpu.mem[hp + 2] << 16
    return bytes(cpu.mem[p:p + v5('G9L')])
# --- Selbsttest
far('xf_st_open', X5)
check(w('WIN') == 55, 'Selbsttest offen')
rep = buf().decode('latin-1')
print(rep.replace('\r', '\n')[:600])
check('Selbsttest' in rep and '.APPLEDISK3.5A' in rep and 'SYSTEM.DISK' in rep, 'Bericht mit Geraeten')
render(cpu, 'tex_st.png', 3)
key(ord('s'))
check(F.get(':SYSTEM.DISK:GSOS95.TEST', b'').startswith(b'GS/OS95 Selbsttest'), 'S speichert *:GSOS95.TEST')
key(0x1B)
# --- Protokoll
far('xf_lg_open', X5)
print(buf()[:200])
check(w('WIN') == 56 and b'START GS/OS95' in buf(), 'Protokoll zeigt GSOS95.LOG')
render(cpu, 'tex_lg.png', 3)
key(ord('k'))
r = F.get(':SYSTEM.DISK:FEHLERBERICHT.TXT', b'')
check(b'START GS/OS95' in r and b'ABSTURZ' in r, 'K schreibt den Fehlerbericht')
key(0x1B)
# --- Zeichentabelle
far('xf_zt_open', X5)
check(w('WIN') == 59, 'Zeichentabelle offen')
# Zelle 'A' (Index 33): Zeile 2, Spalte 1 -> Fensterlage aus dem Satz
rec = lambda: None
key(0x15)
for i in range(32): key(0x15)
key(0x0D)
key(ord('b'))
key(ord('c'), 0x0100)                            # Apfel-C
ln = cpu.rd16(ADDR + lbl['EDCLEN']) if 'EDCLEN' in lbl else cpu.rd16(cpu.D + 0)
zs = bytes(cpu.mem[X5 + lbl['ZTS'] + 2:X5 + lbl['ZTS'] + 2 + v5('ZTS')])
print('ZTS', zs, 'EDCLEN', ln)
check(zs == b'Ab' and v5('ZTMSG') == 1, 'Zeichen gesammelt und in die Ablage')
render(cpu, 'tex_zt.png', 3)
key(0x1B)
# --- Lupe
for y in range(200):
    for x in range(160): cpu.mem[0xE12000 + y * 160 + x] = (x * 7 + y) & 0xFF
far('xf_lu_open', X5)
check(w('WIN') == 58, 'Lupe offen')
cpu.events += [(0, 60, 60, 0)]; settle(); settle()
print('LUMX', v5('LUMX'), v5('LUMY'), 'Ziel', v5('LUDX'), v5('LUDY'))
check(v5('LUMX') == cpu.rd16(cpu.D + 0xAA), 'Lupe folgt der Maus')
dx, dy = v5('LUDX'), v5('LUDY')
a = 0xE12000 + dy * 160 + dx // 2
row = cpu.mem[a:a + 8]
check(row[0] == row[1] and (row[0] >> 4) == (row[0] & 15), 'vergroesserte Punkte (je 4 gleich)')
render(cpu, 'tex_lu.png', 3)
key(0x1B)
# --- Designs
far('xf_ds_open', X5)
check(w('WIN') == 60 and v5('WPN') == 2, 'Designs: 2 Bilder in *:HINTERGRUND (%d)' % v5('WPN'))
key(0x0A)
pal = ADDR + lbl['palettes']
check(v5('DSCUR') == 1 and cpu.rd16(pal + 24) == 0x0733 and cpu.rd16(0xE19E00 + 24) == 0x0733, 'Schema Ziegel gesetzt')
key(0x15); key(0x0A)                       # 2.1.85: rechte Liste, erstes Bild
print('WPSEL', v5('WPSEL'), 'WPON', v5('WPON'))
check(v5('WPON') == 1 and v5('WPSEL') == 1, 'Hintergrundbild geladen und umgesetzt')
render(cpu, 'tex_ds.png', 3)
# Klick auf das zweite Bild in der Liste (Fenster mittig: x = (320-302)/2)
wx = (320 - 302) // 2; wy = (186 - 178) // 2
click(wx + 116 + 20, wy + 29 + 2 * 10 + 5)
check(v5('WPSEL') == 2 and v5('WPON') == 1, 'Klick waehlt das zweite Bild (%d)' % v5('WPSEL'))
vx = [cpu.mem[0xE12000 + (wy + 40) * 160 + (wx + 218) // 2 + k] for k in range(40)]
check(len(set(vx)) > 1, 'Vorschau zeigt das Bild')
render(cpu, 'tex_ds2.png', 3)
key(0x1B); settle()
px = [cpu.mem[0xE12000 + y * 160 + x] for y in range(20, 180, 3) for x in range(70, 150)]
check(len(set(px)) > 2, 'Schreibtisch zeigt das Bild (%d verschiedene Bytes)' % len(set(px)))
render(cpu, 'tex_wall.png', 3)
far('xf_ds_open', X5); key(0x15); key(0x0B); key(0x0B); key(0x08); key(0x0B); key(0x1B); settle()        # zurueck: kein Bild, Standard
check(v5('WPON') == 0 and v5('DSCUR') == 0 and cpu.rd16(pal + 24) == 0x0088, 'zurueck auf Standard ohne Bild')
# --- Strg-Z
def gstr(addr, s):
    b = s.encode(); cpu.wr16(addr, len(b)); cpu.mem[addr + 2:addr + 2 + len(b)] = b
SPA, DPA = ADDR + lbl['srcpath'], ADDR + lbl['dstpath']
gstr(SPA, ':SYSTEM.DISK:README'); gstr(DPA, ':SYSTEM.DISK:LIESMICH.ALT')
cpu.wr16(ADDR + lbl['chpath_pb'] + 2, SPA & 0xFFFF); cpu.wr16(ADDR + lbl['chpath_pb'] + 6, DPA & 0xFFFF)
i = [e[0] for e in FS[':SYSTEM.DISK']].index('README'); FS[':SYSTEM.DISK'][i] = ('LIESMICH.ALT', 0x04)
F[':SYSTEM.DISK:LIESMICH.ALT'] = F.pop(':SYSTEM.DISK:README')
far('xf_un_rec', X6)
check(v6('UNN') == 1, 'Umbenennen gemerkt')
far('xf_un_do', X6)
names = [e[0] for e in FS[':SYSTEM.DISK']]
check('README' in names and 'LIESMICH.ALT' not in names and v6('UNN') == 0, 'Strg-Z: README wieder da')
# --- Musik
doc = {}; ram = [0]; cur = {'reg': 0, 'ctl': 0}
o_wr = cpu.wr
def wr(a, v):
    a &= 0xFFFFFF
    if a == 0xE0C03C: cur['ctl'] = v & 0xFF
    elif a == 0xE0C03E: cur['reg'] = v & 0xFF
    elif a == 0xE0C03D:
        if cur['ctl'] & 0x40: ram[0] += 1
        else: doc.setdefault(cur['reg'], []).append(v & 0xFF)
    o_wr(a, v)
cpu.wr = wr
o_rd = cpu.rd
def rd(a):
    a &= 0xFFFFFF
    if a == 0xE0C03C: return 0
    if a == 0xE0C03D: return 0
    return o_rd(a)
cpu.rd = rd
far('xf_mu_open', X9)
check(w('WIN') == 57 and v9('MUN') == 2, 'Musik: .. und eine MOD in *:MUSIK (%d)' % v9('MUN'))
key(0x0A); key(0x0D)
print('MUON', v9('MUON'), 'MUERR', v9('MUERR'), 'LEN', v9('MULEN'), 'NP', v9('MUNP'), 'RAM', ram[0])
check(v9('MUON') == 1 and v9('MULEN') == 6 and v9('MUNP') == 4, 'MOD geladen (6 Positionen, 4 Muster)')
check(ram[0] > 5000, 'Samples ins Klang-RAM (%d Bytes)' % ram[0])
for k in range(40): settle()
print('Position', v9('MUPOS'), 'Zeile', v9('MUROW'), 'Tempo', v9('MUSPD'))
check(v9('MUROW') > 0 or v9('MUPOS') > 0, 'Musik laeuft (Zeile %d)' % v9('MUROW'))
osc = [0x1C, 0x1D, 0x1E, 0x1F]
check(any(doc.get(0x80 + o) for o in osc) and any(doc.get(o) for o in osc), 'Oszillatoren 28-31 gestellt (Tabelle, Frequenz)')
check(v9('MUSPD') == 5, 'Effekt F: Geschwindigkeit 5')
render(cpu, 'tex_mu.png', 3)
mx = lambda n: [cpu.rd16(X9 + lbl['MCHD'] + 2 * c) for c in range(4)]
check(any(mx('MCHD')), 'Pegelanzeige bewegt sich %s' % mx('MCHD'))
px = set(cpu.mem[0xE12000 + y * 160 + x] for y in range(40, 110) for x in range(118, 150))
check(len(px) >= 3, 'Kanalsaeulen farbig gezeichnet (%d Farben)' % len(px))
# Lautstaerke
key(ord('-')); key(ord('-'))
check(v9('MUVOL') == 6, 'Lautstaerke 6/8')
key(ord('+')); key(ord('+')); key(ord('+'))
check(v9('MUVOL') == 8, 'Lautstaerke hoechstens 8')
key(ord(' '))
check(v9('MUON') == 0 and all(doc[0xA0 + o][-1] & 1 for o in osc if doc.get(0xA0 + o)), 'Leertaste haelt an (alle angehalten)')
# Ordner wechseln: .. -> :SYSTEM.DISK (2.1.87: *:MUSIK wird aufgeloest), Ruecktaste -> Datentraeger
key(0x0B); key(0x0D)
d6 = lambda: bytes(cpu.mem[X9 + lbl['MUDIR'] + 2:X9 + lbl['MUDIR'] + 2 + cpu.mem[X9 + lbl['MUDIR']]])
print('Ordner', d6(), 'N', v9('MUN'))
check(d6() == b':SYSTEM.DISK' and v9('MUN') >= 3, 'eine Stufe hoeher: :SYSTEM.DISK (%d Eintraege)' % v9('MUN'))
key(0x08)
print('Ordner', d6(), 'N', v9('MUN'))
check(d6() == b'' and v9('MUN') == 2, 'Datentraegerliste (%d)' % v9('MUN'))
render(cpu, 'tex_mu2.png', 3)
key(0x0D)                                # erster Datentraeger
check(d6() == b':SYSTEM.DISK', 'Datentraeger geoeffnet (%s)' % d6())
names = [bytes(cpu.mem[X9 + lbl['MUNM'] + 32 * i + 1:X9 + lbl['MUNM'] + 32 * i + 1 + cpu.mem[X9 + lbl['MUNM'] + 32 * i]]) for i in range(v9('MUN'))]
i = names.index(b'MUSIK')
for k in range(i): key(0x0A)
key(0x0D)
check(d6() == b':SYSTEM.DISK:MUSIK' and v9('MUN') == 2, 'Ordner MUSIK ueber den Datentraeger')
# Modus Alle: Stueck zu Ende -> naechstes
key(0x0A); key(0x0D)
key(ord('m'))
check(v9('MUMODE') == 1, 'Modus Alle')
cpu.wr16(X9 + lbl['MUPOS'], v9('MULEN') - 1); cpu.wr16(X9 + lbl['MUROW'], 63)
for k in range(20): settle()
check(v9('MUON') == 1 and v9('MUCUR') == 1, 'nach dem Ende wieder gestartet (MUCUR %d)' % v9('MUCUR'))
key(0x1B)
print('ALLES OK' if twbase.ok else 'FEHLER')
