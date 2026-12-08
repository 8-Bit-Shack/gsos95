# 2.1.80: Schnellstart - Kopie des Programms auf dem RAM-Laufwerk, RAMPFAD fuer START95
from twbase import *
import twbase, t3
X7 = 0x340000
t3.DEVS[4] = ('.ASRAMDISK', 'RAM.DISK')
t3.DEVINFO[4] = (0x0080, 65535, 0x000E)
t3.FS[':RAM.DISK'] = [('NOTIZ', 0x04)]
t3.FILES[':RAM.DISK:NOTIZ'] = b'Hallo\r'
ORIG = ':SYSTEM.DISK:SYSTEM:GSOS95'
t3.FILES[ORIG] = b'P' * 5000
if all(e[0] != 'GSOS95' for e in t3.FS.setdefault(':SYSTEM.DISK:SYSTEM', [])):
    t3.FS[':SYSTEM.DISK:SYSTEM'].append(('GSOS95', 0xB3))
cpu = boot(); settle()
def jsl(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    cpu.PBR = (X7 + lbl[name]) >> 16; cpu.PC = (X7 + lbl[name]) & 0xFFFF; cpu.DBR = ADDR >> 16
    run(cpu, 200_000_000, stop_at=ret)
    a = cpu.A
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    return a
RAM = ':RAM.DISK:GSOS95.SCHNELL'
RP = ':SYSTEM.DISK:SYSTEM:GSOS95.RAMPFAD'
P = ADDR + lbl['NPREF'] + 2046
st = lambda: cpu.rd16(X7 + lbl['QSST'])
check(cpu.mem[P] == 0 and RP not in t3.FILES and st() == 0, 'anfangs aus, kein RAMPFAD')
cpu.mem[P] = 1
jsl('xf_qs_boot')
check(t3.FILES.get(RAM) == b'P' * 5000, 'Kopie auf dem RAM-Laufwerk')
rp = t3.FILES.get(RP, b'')
check(rp[:2] == len(RAM).to_bytes(2, 'little') and rp[2:].decode() == RAM, 'RAMPFAD: %r' % rp)
check(st() == 1, 'Zustand: an')
t3.FILES[RAM] = b'Q' * 5000                     # gleich lang: gilt als aktuell
jsl('xf_qs_boot')
check(t3.FILES.get(RAM) == b'Q' * 5000, 'aktuelle Kopie wird nicht neu kopiert')
t3.FILES[ORIG] = b'N' * 6000                    # Update: andere Laenge
jsl('xf_qs_boot')
check(t3.FILES.get(RAM) == b'N' * 6000 and st() == 1, 'nach Update neu kopiert')
# Sicherung des RAM-Laufwerks nimmt die Kopie nicht mit
cpu.mem[ADDR + lbl['NPREF'] + 2045] = 1
jsl('xf_rd_savenow')
bk = sorted(k for k in t3.FILES if 'SICHERUNG' in k.upper())
check(bk == [':SYSTEM.DISK:RAM.SICHERUNG:NOTIZ'], 'Sicherung ohne Schnellstart-Kopie (%r)' % bk)
# ausschalten
cpu.mem[P] = 0
jsl('xf_qs_boot')
check(RP not in t3.FILES and st() == 0, 'aus: RAMPFAD geloescht')
# Taste Q im Geraete-Manager
key(9); key(0x15); key(0x0A); key(0x15)
for i in range(6): key(0x0A)
key(0x0D)
check(w('WIN') == 51, 'Geraete-Manager offen')
key(ord('q'))
check(cpu.mem[P] == 1 and RP in t3.FILES, 'Q schaltet an und legt RAMPFAD an')
out = []
for i in range(cpu.rd16(X7 + lbl['DMN'])):
    a = X7 + lbl['DMLN'] + i * 56
    out.append(bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]]).decode('latin-1'))
check(any(l.startswith('Schnellstart aus dem RAM-Laufwerk: an') for l in out), 'Zeile im Geraete-Manager')
render(cpu, 'tqs_dm.png', 3)
key(ord('q'))
check(cpu.mem[P] == 0 and RP not in t3.FILES, 'Q schaltet wieder aus')
# ohne RAM-Laufwerk
del t3.DEVS[4]
cpu.mem[P] = 1
jsl('xf_qs_boot')
check(st() == 2 and RP not in t3.FILES, 'kein RAM-Laufwerk: Zustand 2, kein RAMPFAD')
print('ALLES OK' if twbase.ok else 'FEHLER')
