# 2.1.80: Dateien suchen (Startmenue > Programme > Zubehoer > Suchen)
from twbase import *
import twbase, t3
X7 = 0x340000
t3.DEVS[4] = ('.ASRAMDISK', 'RAM.DISK')
t3.DEVINFO[4] = (0x0080, 65535, 0x000E)
t3.FS[':RAM.DISK'] = [('NOTIZ', 0x04), ('PROJEKT', 0x0F)]
t3.FS[':RAM.DISK:PROJEKT'] = [('QUELLE.S', 0x04), ('ALT', 0x0F)]
t3.FS[':RAM.DISK:PROJEKT:ALT'] = [('Quelle.Alt', 0x04)]
t3.FILES[':RAM.DISK:NOTIZ'] = b'Einkauf: Milch, ' + b'x' * 600 + b'Apfelkuchen backen\r'
t3.FILES[':RAM.DISK:PROJEKT:QUELLE.S'] = b'y'
t3.FILES[':RAM.DISK:PROJEKT:ALT:QUELLE.ALT'] = b'z'
cpu = boot(); settle()
w7 = lambda n: cpu.rd16(X7 + lbl[n])
def hits():
    out = []
    for i in range(w7('FSN')):
        a = X7 + lbl['FSR'] + i * 66
        out.append(bytes(cpu.mem[a + 2:a + 2 + cpu.rd16(a)]).decode('latin-1'))
    return out
key(9); key(0x15); key(0x0A); key(0x15)
for i in range(7): key(0x0A)
key(0x0D)
check(w('WIN') == 52, 'Suchen offen (WIN %d)' % w('WIN'))
render(cpu, 'tfs_leer.png', 3)
typ('quelle')
check(bytes(cpu.mem[X7 + lbl['FSQ']:X7 + lbl['FSQ'] + w7('FSQN')]) == b'quelle', 'Eingabe')
key(0x0D)
H = hits(); print(H)
check(w7('FSST') == 2, 'Suche fertig')
check(':RAM.DISK:PROJEKT:QUELLE.S' in H and ':RAM.DISK:PROJEKT:ALT:Quelle.Alt' in H, 'Treffer in Unterordnern, Gross/klein egal')
check(not any('NOTIZ' in h for h in H), 'kein falscher Treffer')
render(cpu, 'tfs.png', 3)
key(0x7F); key(0x7F); typ('xx'); key(0x0D)
check(w7('FSN') == 0 and w7('FSST') == 2, 'kein Treffer: Gefunden 0')
key(0x7F); key(0x7F); typ('le'); key(0x0D)
check(w7('FSN') >= 2, 'wieder gefunden')
i = hits().index(':RAM.DISK:PROJEKT:QUELLE.S')
for k in range(i): key(0x0A)
check(w7('FSSEL') == i, 'Markierung mit Pfeilen')
key(0x0D)
check(w('WIN') != 52, 'Return oeffnet den Ordner (WIN %d)' % w('WIN'))
pb = ADDR + lbl['pathbuf']
p = bytes(cpu.mem[pb + 2:pb + 2 + cpu.rd16(pb)]).decode('latin-1')
print(p)
check(p.upper().rstrip(':') == ':RAM.DISK:PROJEKT', 'Explorer zeigt den Ordner der Datei (%s)' % p)
render(cpu, 'tfs_ordner.png', 3)
# 2.1.81: '#' sucht im Inhalt von Textdateien (auch ueber die 448-Byte-Grenze)
key(9); key(0x15); key(0x0A); key(0x15)
for i in range(7): key(0x0A)
key(0x0D)
for i in range(10): key(0x7F)
typ('#apfelkuchen'); key(0x0D)
H = hits(); print(H)
check(H == [':RAM.DISK:NOTIZ'], 'Inhaltssuche findet den Text in NOTIZ')
for i in range(12): key(0x7F)
typ('#gibtsnicht'); key(0x0D)
check(w7('FSN') == 0, 'Inhaltssuche ohne Treffer')
print('ALLES OK' if twbase.ok else 'FEHLER')
