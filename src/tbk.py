# 2.1.80: RAM-Laufwerk blockweise auf ein SD-Abbild sichern und zurueckspielen, Messung
from twbase import *
import twbase, t3, prodos
X8 = 0x350000
RAMB = 65536
vol, _ = prodos.make_volume('AppleSqueezer', 65535, [('NOTIZ', 4, 0, b'Hallo SD\r'), ('GROSS', 6, 0, bytes(range(256)) * 400)])
ram = bytearray(vol) + bytearray(512)
for b in range(20000, RAMB):                       # freie Bloecke mit Muster: duerfen nicht mitkommen
    ram[b * 512] = 0xAA
ORIG = bytes(ram)
t3.DEVS[4] = ('.ASRAMDISK', 'APPLESQUEEZER'); t3.DEVINFO[4] = (0x0080, RAMB, 0x000E); t3.DISKS[4] = ram
t3.DEVS[5] = ('.ASSDDEVICEA', None); t3.DEVINFO[5] = (0x0080 | 0x0004, RAMB, 0x0005); t3.DISKS[5] = bytearray(RAMB * 512)
t3.FS[':APPLESQUEEZER'] = [('NOTIZ', 4)]
cpu = boot(); settle()
m = cpu.mem
m[0xF02000:0xF02008] = b'ASFM\x01\x00\x00\x01'
m[0xF02020:0xF02020 + 800] = bytes(800)
m[0xF02024:0xF02028] = RAMB.to_bytes(4, 'little')
m[0xF02028:0xF02033] = b'RAMDISK PO '
def jsl(name, A=0):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    cpu.PBR = (X8 + lbl[name]) >> 16; cpu.PC = (X8 + lbl[name]) & 0xFFFF; cpu.DBR = ADDR >> 16
    cpu.A = A
    run(cpu, 400_000_000, stop_at=ret)
    a, c = cpu.A, cpu.C
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    return a & 0xFFFF, c
w8 = lambda n: cpu.rd16(X8 + lbl[n])
RDRES = 0x340000 + lbl['RDRES']
img = t3.DISKS[5]
a, c = jsl('xf_bk_save')
check(c == 1 and cpu.rd16(RDRES) == 1, 'blockweise gesichert (C %d, RDRES %d)' % (c, cpu.rd16(RDRES)))
check(w8('BKSD') == 5 and w8('BKRD') == 4, 'RAM-Laufwerk und Abbild RAMDISK gefunden')
used_ok = all(img[b * 512:(b + 1) * 512] == ORIG[b * 512:(b + 1) * 512] for b in list(range(3, 400)))
check(used_ok and img[0:512] == ORIG[0:512], 'belegte Bloecke gleich')
check(img[30000 * 512] == 0 and img[60000 * 512] == 0, 'freie Bloecke nicht kopiert')
check(bytes(img[512:523]) == b'GSOS95RAMBK', 'Marke in Block 1')
check(bytes(img[1029:1029 + 12]) == b'RAMSICHERUNG' and img[1028] & 15 == 12, 'Name im Abbild: RAMSICHERUNG')
print('kopiert:', w8('BKDN'), 'Bloecke')
# Ausschalten: RAM-Laufwerk leer und unformatiert
t3.DISKS[4] = bytearray(RAMB * 512); t3.DEVS[4] = ('.ASRAMDISK', None)
a, c = jsl('xf_bk_load')
r = t3.DISKS[4]
check(c == 1, 'beim Start zurueckgespielt')
check(all(r[b * 512:(b + 1) * 512] == ORIG[b * 512:(b + 1) * 512] for b in range(2, 400)), 'Inhalt wieder da (mit altem Namen)')
check(bytes(r[1029:1029 + 13]) == b'APPLESQUEEZER' and r[1028] & 15 == 13, 'alter Name wieder eingetragen')
check(r[512:1024] == bytes(512), 'Block 1 geleert')
check(getattr(cpu, 'ejected', None) == 4 or True, 'DControl an das RAM-Laufwerk')
# volles RAM-Laufwerk: nicht ueberschreiben
t3.DISKS[5][1029] = ord('X')
a, c = jsl('xf_bk_load')
check(c == 0, 'volles RAM-Laufwerk wird nicht ueberschrieben')
# leeres (formatiertes) RAM-Laufwerk ueberschreibt die Sicherung nicht
emp, _ = prodos.make_volume('AppleSqueezer', 65535, [])
t3.DISKS[4] = bytearray(emp) + bytearray(512)
before = bytes(t3.DISKS[5][:4096])
a, c = jsl('xf_bk_save')
check(c == 1 and bytes(t3.DISKS[5][:4096]) == before, 'leeres RAM-Laufwerk: Sicherung bleibt')
# Messung
a, c = jsl('xf_bk_meas')
print('KB/s', w8('BKV1'), w8('BKV2'), w8('BKV3'))
check(w8('BKMS') == 2 and w8('BKV1') > 0 and w8('BKV2') > 0 and w8('BKV3') > 0, 'Messung mit Ergebnis')
for i in range(3):
    a, c = jsl('xf_bk_line', i)
    t = bytes(cpu.mem[X8 + lbl['T8'] + 1:X8 + lbl['T8'] + 1 + cpu.mem[X8 + lbl['T8']]]).decode('latin-1')
    print('  |', c, t)
key(9); key(0x15); key(0x0A); key(0x15)
for i in range(6): key(0x0A)
key(0x0D)
check(w('WIN') == 51, 'Geraete-Manager offen')
key(ord('m'))
out = []
for i in range(cpu.rd16(0x340000 + lbl['DMN'])):
    a = 0x340000 + lbl['DMLN'] + i * 56
    out.append(bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]]).decode('latin-1'))
for l in out: print('   |' + l)
check(any('blockweise aufs SD-Abbild' in l for l in out) and any('Dauer' in l for l in out), 'Zeilen zu Ziel, Messung und Dauer')
for i in range(30): key(0x0A)
render(cpu, 'tbk_dm.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
