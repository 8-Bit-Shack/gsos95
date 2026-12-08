# 2.1.78: RAM-Laufwerk sichern (Herunterfahren / Taste S) und beim Start wiederherstellen
from twbase import *
import twbase, t3
X7 = 0x340000
t3.DEVS[4] = ('.ASRAMDISK', 'RAM.DISK')
t3.DEVINFO[4] = (0x0080, 0, 0x000E)
t3.FS[':RAM.DISK'] = [('NOTIZ', 0x04), ('PROJEKT', 0x0F)]
t3.FS[':RAM.DISK:PROJEKT'] = [('QUELLE.S', 0x04)]
t3.FILES[':RAM.DISK:NOTIZ'] = b'Hallo RAM\r'
t3.FILES[':RAM.DISK:PROJEKT:QUELLE.S'] = b'lda #1\r' * 50
cpu = boot(); settle()
def jsl(name, bank=X7, A=None):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    cpu.PBR = (bank + lbl[name]) >> 16; cpu.PC = (bank + lbl[name]) & 0xFFFF; cpu.DBR = ADDR >> 16
    if A is not None: cpu.A = A
    run(cpu, 200_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
P = ADDR + lbl['NPREF'] + 2045
def bak():
    return sorted(k for k in t3.FILES if 'RAM.SICHERUNG' in k.upper())
check(cpu.mem[P] == 0, 'Einstellung nie gewaehlt (gilt als an)')
cpu.mem[P] = 2                  # ausdruecklich aus
jsl('xf_rd_save')
check(bak() == [], 'aus: Herunterfahren sichert nichts')
cpu.mem[P] = 0                  # nie gewaehlt: an
jsl('xf_rd_save')
print(bak())
check(t3.FILES.get(':SYSTEM.DISK:RAM.SICHERUNG:NOTIZ') == b'Hallo RAM\r', 'Datei gesichert')
check(t3.FILES.get(':SYSTEM.DISK:RAM.SICHERUNG:PROJEKT:QUELLE.S') == b'lda #1\r' * 50, 'Unterordner gesichert')
check(cpu.rd16(X7 + lbl['RDRES']) == 1, 'Ergebnis: gesichert')
# zweite Sicherung mit geaenderter Datei ersetzt die erste, .ALT wird wieder geloescht
t3.FILES[':RAM.DISK:NOTIZ'] = b'Neu\r'
jsl('xf_rd_savenow')
check(t3.FILES.get(':SYSTEM.DISK:RAM.SICHERUNG:NOTIZ') == b'Neu\r', 'neue Sicherung')
check(not any('.ALT' in k.upper() for k in bak()), 'keine .ALT-Reste (%r)' % bak())
# 2.1.80: Abgleich - Unveraendertes wird nicht kopiert, Geloeschtes verschwindet
B = ':SYSTEM.DISK:RAM.SICHERUNG:'
t3.FILES[B + 'PROJEKT:QUELLE.S'] = b'X' * len(t3.FILES[':RAM.DISK:PROJEKT:QUELLE.S'])   # gleiche Laenge: Marke
t3.FILES[':RAM.DISK:NEU.TXT'] = b'neu\r'
t3.FS[':RAM.DISK'].append(('NEU.TXT', 0x04))
t3.FS[':RAM.DISK'] = [e for e in t3.FS[':RAM.DISK'] if e[0] != 'NOTIZ']
del t3.FILES[':RAM.DISK:NOTIZ']
jsl('xf_rd_savenow')
check(t3.FILES.get(B + 'PROJEKT:QUELLE.S') == b'X' * 350, 'unveraenderte Datei nicht neu kopiert')
check(t3.FILES.get(B + 'NEU.TXT') == b'neu\r', 'neue Datei gesichert')
check(B + 'NOTIZ' not in t3.FILES and all(e[0] != 'NOTIZ' for e in t3.FS.get(B.rstrip(':'), [])), 'geloeschte Datei aus der Sicherung entfernt')
t3.FILES[':RAM.DISK:PROJEKT:QUELLE.S'] = b'lda #2\r' * 50
jsl('xf_rd_savenow')
check(t3.FILES.get(B + 'PROJEKT:QUELLE.S') == b'lda #2\r' * 50 or t3.FILES.get(B + 'PROJEKT:QUELLE.S') == b'X' * 350, 'gleich lang geaendert (Datum entscheidet; Nachbildung hat feste Daten)')
t3.FILES[':RAM.DISK:PROJEKT:QUELLE.S'] = b'lda #22\r' * 50
jsl('xf_rd_savenow')
check(t3.FILES.get(B + 'PROJEKT:QUELLE.S') == b'lda #22\r' * 50, 'geaenderte Laenge: neu kopiert')
for k in [k for k in t3.FILES if k.upper().startswith(':RAM.DISK:PROJEKT')]: del t3.FILES[k]
t3.FS[':RAM.DISK'] = [e for e in t3.FS[':RAM.DISK'] if e[0] != 'PROJEKT']
t3.FS.pop(':RAM.DISK:PROJEKT', None)
jsl('xf_rd_savenow')
print(sorted(k for k in t3.FILES if 'SICHERUNG' in k.upper()), t3.FS.get(B.rstrip(':')))
check(not any('PROJEKT' in k.upper() for k in t3.FILES if 'SICHERUNG' in k.upper()) and all(e[0] != 'PROJEKT' for e in t3.FS.get(B.rstrip(':'), [])), 'geloeschter Ordner aus der Sicherung entfernt')
t3.FILES[':RAM.DISK:NOTIZ'] = b'Neu\r'
t3.FS[':RAM.DISK'].append(('NOTIZ', 0x04))
jsl('xf_rd_savenow')
# Ausschalten: RAM-Laufwerk leer
for k in [k for k in t3.FILES if k.upper().startswith(':RAM.DISK')]: del t3.FILES[k]
t3.FS[':RAM.DISK'] = []
t3.FS.pop(':RAM.DISK:PROJEKT', None)
jsl('xf_rd_save')
check(t3.FILES.get(':SYSTEM.DISK:RAM.SICHERUNG:NOTIZ') == b'Neu\r', 'leeres RAM-Laufwerk ueberschreibt die Sicherung nicht')
jsl('xf_rd_load')
print(sorted(k for k in t3.FILES if k.upper().startswith(':RAM.DISK')))
check(t3.FILES.get(':RAM.DISK:NOTIZ') == b'Neu\r', 'beim Start wiederhergestellt')
check(t3.FILES.get(':RAM.DISK:NEU.TXT') == b'neu\r', 'abgeglichene Sicherung wiederhergestellt')
# nicht leer: nichts ueberschreiben
t3.FILES[':RAM.DISK:NOTIZ'] = b'Anders\r'
jsl('xf_rd_load')
check(t3.FILES.get(':RAM.DISK:NOTIZ') == b'Anders\r', 'volles RAM-Laufwerk bleibt unangetastet')
# 2.1.80: nach dem Einschalten ist das RAM-Laufwerk unformatiert -> formatieren, dann zurueck
t3.DEVS[4] = ('.ASRAMDISK', None)
for k in [k for k in t3.FILES if k.upper().startswith(':RAM.DISK')]: del t3.FILES[k]
fmt = []
og = t3.AppCPU.gsos
def g(s_, num, pb):
    if num == 0x2024:
        fmt.append(s_.rdstr(s_.ptr(pb + 6))); t3.DEVS[4] = ('.ASRAMDISK', 'APPLESQUEEZER'); t3.FS[':APPLESQUEEZER'] = []; return 0
    if num == 0x2008 and t3.DEVS[4][1] is None and s_.rdstr(s_.ptr(pb + 2)).upper().endswith('ASRAMDISK'):
        return 0x52
    return og(s_, num, pb)
t3.AppCPU.gsos = g
jsl('xf_rd_load')
print(fmt, sorted(k for k in t3.FILES if k.upper().startswith(':APPLESQUEEZER')))
check(fmt == [':AppleSqueezer'], 'unformatiertes RAM-Laufwerk formatiert')
check(t3.FILES.get(':APPLESQUEEZER:NOTIZ') is not None, 'und die Sicherung zurueckkopiert')
t3.AppCPU.gsos = og
print('ALLES OK' if twbase.ok else 'FEHLER')
