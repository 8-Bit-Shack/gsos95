# 2.1.81: Laufwerk als Abbild sichern (Datei *:ABBILDER:NAME.PO oder SD-Abbild) und zurueckspielen
from twbase import *
import twbase, t3, prodos
X8 = 0x350000
vol, _ = prodos.make_volume('DATEN', 1600, [('BRIEF', 4, 0, b'Lieber Marc\r' * 40), ('BILD', 6, 0, bytes(range(256)) * 30)])
src = bytearray(vol)
for b in range(200, 1600): src[b * 512] = 0x55          # freie Bloecke: Muster
ORIG = bytes(src)
t3.DEVS[4] = ('.SCSI2', 'DATEN'); t3.DEVINFO[4] = (0x0080, 1600, 0x0005); t3.DISKS[4] = src
t3.FS[':DATEN'] = [('BRIEF', 4)]
t3.DEVS[5] = ('.ASSDDEVICEA', 'SPIELE'); t3.DEVINFO[5] = (0x0080, 1600, 0x0005); t3.DISKS[5] = bytearray(1600 * 512)
t3.FS[':SPIELE'] = []
cpu = boot(); settle()
w8 = lambda n: cpu.rd16(X8 + lbl[n])
key(9); key(0x15); key(0x0A); key(0x15)
for i in range(8): key(0x0A)
key(0x0D)
check(w('WIN') == 53, 'Laufwerk sichern offen (WIN %d)' % w('WIN'))
names = []
for i in range(w8('IMN')):
    a = X8 + lbl['IMNM'] + i * 16
    names.append(bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]]).decode())
print(names, 'SD:', w8('IMSN'))
check('DATEN' in names and w8('IMSN') >= 1, 'Laufwerke und SD-Ziel gefunden')
for k in range(names.index('DATEN')): key(0x0A)
render(cpu, 'tdrvimg.png', 3)
key(0x0D)                                                # Datei schreiben
print('WIN nach Return', w('WIN'), w('NWIN') if 'NWIN' in lbl else '')
F = ':SYSTEM.DISK:ABBILDER:DATEN.PO'
f = t3.FILES.get(F) or b''
print('Datei', len(f), 'Zustand', w8('IMST'))
check(w8('IMST') == 2 and f[:512 * 20] == ORIG[:512 * 20], 'Abbild-Datei geschrieben, Anfang gleich')
# Tab: SD-Abbild als Ziel
key(0x15)
check(w8('IMTGT') == 1, 'Pfeil rechts waehlt das SD-Abbild')
key(0x0D)
sd = t3.DISKS[5]
check(w8('IMST') == 2 and sd[:512 * 20] == ORIG[:512 * 20] and sd[1000 * 512] == 0, 'aufs SD-Abbild: belegte Bloecke, freie nicht')
# zurueckspielen aus der Datei
t3.DISKS[4][:] = bytearray(1600 * 512)
key(0x15)                                                # zurueck auf Datei
check(w8('IMTGT') == 0, 'Pfeil rechts wieder auf Datei')
key(ord('z'))
check(w8('IMST') == 6, 'Rueckfrage')
key(ord('j'))
r = t3.DISKS[4]
check(w8('IMST') == 7 and r[:512 * 20] == ORIG[:512 * 20], 'aus der Datei zurueckgespielt (%d)' % w8('IMST'))
# 2.1.83: woechentlich automatisch
key(ord('a'))
AP = ADDR + lbl['NPREF'] + 1980 if 'NPREF' in lbl else None
ap = cpu.mem[AP:AP + 22]
print('AUTOPREF', ap.hex())
check(ap[0] == 1 and ap[1] == 0 and bytes(ap[5:5 + ap[4]]) == b'DATEN', 'A: woechentlich fuer DATEN eingeschaltet')
render(cpu, 'tdrvimg_auto.png', 3)
key(0x1B)
check(w('WIN') != 53, 'Esc schliesst')
del t3.FILES[F]
cpu.wr16(AP + 2, (cpu.rd16(AP + 2) - 8) & 0xFFFF)          # letzte Sicherung vor 8 Tagen
PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
ret = ADDR + lbl['code_end']
cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
a = X8 + lbl['xf_im_auto']; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
run(cpu, 400_000_000, stop_at=ret)
cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
f = t3.FILES.get(F) or b''
check(len(f) > 0 and f[:512 * 20] == ORIG[:512 * 20], 'faellige Sicherung beim Start geschrieben')
check(w('WIN') == 9 and cpu.rd16(cpu.D + 0x4A) == 33, 'Meldung "Woechentliche Sicherung fertig"')
render(cpu, 'tdrvimg_automsg.png', 3)
key(0x0D)
del t3.FILES[F]
PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
run(cpu, 400_000_000, stop_at=ret)
cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
check(F not in t3.FILES, 'gleich danach nicht noch einmal')
print('ALLES OK' if twbase.ok else 'FEHLER')
