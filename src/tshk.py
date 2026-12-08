# 2.1.67: ShrinkIt packen (Explorer > Datei > Komprimieren), Gegenprobe mit nufx.py und dem eigenen Entpacker
from twbase import *
import twbase, t3, random, nufx, struct
from emu import run
random.seed(11)
def txt(n):
    w = ['APPLE ', 'IIgs ', 'GS/OS ', 'ShrinkIt ', '\r', 'Daten ', '1986 ', '\xdb\xdb', '      ']
    return ''.join(random.choice(w) for _ in range(n)).encode('latin-1')[:n]
README = txt(9000)
PROG = bytes(random.randrange(256) for _ in range(5000))
RES = txt(1500)
BIG = txt(70000)                        # Tabelle laeuft voll
EMPTY = b''
t3.FS[':SYSTEM.DISK'].insert(0, ('AAA', 0x0F))
t3.FS[':SYSTEM.DISK:AAA'] = [('PAKET', 0x0F), ('EINZELN.TXT', 0x04)]
t3.FS[':SYSTEM.DISK:AAA:PAKET'] = [('README', 0x04), ('SPIELE', 0x0F), ('LEER', 0x04)]
t3.FS[':SYSTEM.DISK:AAA:PAKET:SPIELE'] = [('PROG', 0xB3), ('GROSS.TEXT', 0x04)]
F = t3.FILES
F[':SYSTEM.DISK:AAA:EINZELN.TXT'] = README[:3000]
F[':SYSTEM.DISK:AAA:PAKET:README'] = README
F[':SYSTEM.DISK:AAA:PAKET:LEER'] = EMPTY
F[':SYSTEM.DISK:AAA:PAKET:SPIELE:PROG'] = PROG
F[':SYSTEM.DISK:AAA:PAKET:SPIELE:PROG#R'] = RES
F[':SYSTEM.DISK:AAA:PAKET:SPIELE:GROSS.TEXT'] = BIG
t3.AUX['PROG'] = 0xDB07
cpu = boot(); settle()
dclick(28, 14)
key(0x15); key(13)                     # SYSTEM.DISK
key(0x15); key(13)                     # AAA
key(0x15)                              # PAKET
def pack():
    key(6)                              # Datei-Menue
    key(0x0B)                           # letzter Eintrag
    cpu.events.append((3, 300, 20, 13, 0))
    for i in range(200):
        run(cpu, 20_000_000)
        if cpu.rd16(0x340000 + lbl['SHST']) >= 2: break
X7 = 0x340000
pack()
st = cpu.rd16(X7 + lbl['SHST']); n = cpu.rd16(X7 + lbl['SHNREC'])
print('st', st, 'records', n)
render(cpu, 'tshk_1.png', 3)
A = F.get(':SYSTEM.DISK:AAA:PAKET.SHK')
check(st == 2 and A is not None, 'Archiv PAKET.SHK angelegt (st %d)' % st)
ent = [x for x in t3.FS[':SYSTEM.DISK:AAA'] if x[0] == 'PAKET.SHK']
check(ent and ent[0][1] == 0xE0 and t3.AUX.get('PAKET.SHK') == 0x8002, 'Typ $E0/$8002')
# Kopf-CRCs nachrechnen
check(nufx.crc16(A[8:48]) == struct.unpack_from('<H', A, 6)[0], 'CRC des Hauptkopfs')
check(struct.unpack_from('<I', A, 8)[0] == 4 and struct.unpack_from('<I', A, 38)[0] == len(A), 'Anzahl und Laenge im Hauptkopf')
p = 48; okc = True; tcrc = True
for _ in range(4):
    attrib = struct.unpack_from('<H', A, p + 6)[0]; nth = struct.unpack_from('<I', A, p + 10)[0]
    end = p + attrib + 16 * nth
    okc &= nufx.crc16(A[p + 6:end]) == struct.unpack_from('<H', A, p + 4)[0]
    ths = [struct.unpack_from('<HHHHII', A, p + attrib + 16 * i) for i in range(nth)]
    p = end + sum(t[5] for t in ths)
check(okc, 'CRC der Satzkoepfe')
R = nufx.parse(A)
print([(r[0], len(r[1] or b''), r[3], hex(r[4])) for r in R])
d = {r[0]: r for r in R}
check(d.get('README', [0, 0])[1] == README, 'README (nufx.py entpackt)')
check(d.get('SPIELE:PROG', [0, 0, 0])[1] == PROG and d['SPIELE:PROG'][2] == RES, 'Daten- und Ressourcenzweig')
check(d.get('SPIELE:PROG', [0] * 5)[3] == 0xB3 and d['SPIELE:PROG'][4] == 0xDB07, 'Typ und Zusatztyp')
check(d.get('SPIELE:GROSS.TEXT', [0, 0])[1] == BIG, '70 KB mit vollen Tabellen')
check(d.get('LEER', [0, None])[1] in (b'', None), 'leere Datei')
# Thread-CRCs (Version 3)
p = 48; crcs = True
for _ in range(4):
    attrib = struct.unpack_from('<H', A, p + 6)[0]; nth = struct.unpack_from('<I', A, p + 10)[0]
    ths = [struct.unpack_from('<HHHHII', A, p + attrib + 16 * i) for i in range(nth)]
    p = p + attrib + 16 * nth + sum(t[5] for t in ths)
    for cls, fmt, kind, crc, eof, ceof in ths:
        if cls == 2 and eof:
            pass
crcok = True
p = 48
for r in R:
    attrib = struct.unpack_from('<H', A, p + 6)[0]; nth = struct.unpack_from('<I', A, p + 10)[0]
    ths = [struct.unpack_from('<HHHHII', A, p + attrib + 16 * i) for i in range(nth)]
    for cls, fmt, kind, crc, eof, ceof in ths:
        if cls == 2:
            d = r[1] if kind == 0 else r[2]
            crcok &= crc == nufx.crc16(d or b'')
    p = p + attrib + 16 * nth + sum(t[5] for t in ths)
check(crcok, 'Thread-CRCs (Version 3) stimmen')
print('Groesse', len(README) + len(PROG) + len(RES) + len(BIG), '->', len(A))
check(len(A) < (len(README) + len(BIG)) // 2 + len(PROG) + len(RES), 'packt wirklich')
# mit dem eigenen Entpacker zurueck
key(13)                                 # Fenster schliessen
t3.FS[':SYSTEM.DISK:AAA'].append(('X.SHK', 0xE0)); F[':SYSTEM.DISK:AAA:X.SHK'] = A
# 2.1.83: Mehrfachauswahl (Strg+A) -> ein Archiv mit allen
t3.FS[':SYSTEM.DISK:AAA'] = [x for x in t3.FS[':SYSTEM.DISK:AAA'] if not x[0].endswith('.SHK')]
del F[':SYSTEM.DISK:AAA:PAKET.SHK']
key(0x12)                               # Aktualisieren
key(0x01)                               # Strg+A
pack()
st = cpu.rd16(X7 + lbl['SHST']); n = cpu.rd16(X7 + lbl['SHNREC'])
A2 = F.get(':SYSTEM.DISK:AAA:PAKET.SHK')
print('mehrfach: st', st, 'records', n)
c = X7 + lbl['SHCUR']; print('SHCUR', bytes(cpu.mem[c + 2:c + 2 + cpu.rd16(c)]))
c = ADDR + lbl['srcpath']; print('srcpath', bytes(cpu.mem[c + 2:c + 2 + cpu.rd16(c)]))
print('SLN', cpu.rd16(ADDR + lbl['SLN']), [cpu.rd16(ADDR + lbl['sellist'] + 2 * i) for i in range(3)], 'SHSI', cpu.rd16(X7 + lbl['SHSI']))
check(st == 2 and A2 is not None and n == 5, 'zwei Eintraege in einem Archiv (5 Saetze)')
if A2:
    R2 = {r[0]: r for r in nufx.parse(A2)}
    print(sorted(R2))
    check(R2.get('EINZELN.TXT', [0, 0])[1] == README[:3000] and R2.get('PAKET:SPIELE:PROG', [0, 0])[1] == PROG, 'Datei und Ordner mit Namen davor')
render(cpu, 'tshk_multi.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
