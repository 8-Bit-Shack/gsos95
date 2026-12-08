# 2.1.90: Dateien vergleichen (cmp.inc): Text wie diff, Binaer, gleich
from twbase import *
import twbase, t3
from emu import render
X5 = 0x320000
X8 = 0x350000
X6 = 0x330000
import sys
sys.path.insert(0, 'tools')
import chessref
cpu = boot(); settle()
def far(name, bank=X8):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = bank + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 400_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0); settle()
def px(x, y): return cpu.mem[0xE12000 + y * 160 + x // 2] >> (0 if x & 1 else 4) & 15

from emu import render
import difflib, t3
F, FS = t3.FILES, t3.FS
def setp(lab, path):
    a = X5 + lbl[lab]; b = path.encode()
    cpu.wr16(a, len(b)); cpu.mem[a + 2:a + 2 + len(b)] = b
def buf():
    h = cpu.rd16(X5 + lbl['G9H']) | cpu.rd16(X5 + lbl['G9H'] + 2) << 16
    p = cpu.rd16(h) | cpu.mem[h + 2] << 16
    return bytes(cpu.mem[p:p + cpu.rd16(X5 + lbl['G9L'])]).decode('latin1').split('\r')[:-1]
A = [b'Zeile eins', b'Zeile zwei', b'drei', b'vier', b'fuenf', b'sechs']
B = [b'Zeile eins', b'drei', b'vier neu', b'vier', b'fuenf', b'sieben', b'acht']
F[':SYSTEM.DISK:A.TXT'] = b'\r'.join(A) + b'\r'
F[':SYSTEM.DISK:B.TXT'] = b'\r\n'.join(B)            # CR LF, ohne Ende
setp('CMPA', ':SYSTEM.DISK:A.TXT'); setp('CMPB', ':SYSTEM.DISK:B.TXT')
far('xf_cm_test', X5); idle(2)
L = buf()
print('\n'.join(L))
check(w('WIN') == 64, 'Vergleichsfenster offen (%d)' % w('WIN'))
check(L[0] == 'A: A.TXT' and L[1] == 'B: B.TXT', 'Kopf mit Dateinamen')
body = L[2:-1]
ref = [l for l in difflib.ndiff([a.decode() for a in A], [b.decode() for b in B]) if not l.startswith('?')]
ndel = sum(1 for l in body if l.startswith('-')); nadd = sum(1 for l in body if l.startswith('+'))
same = [l[1:] for l in body if l.startswith(' ')]
check(ndel == 2 and nadd == 3, 'Zeilen: %d nur A, %d nur B (erwartet 2/3), %d gleiche als Umgebung' % (ndel, nadd, len(same)))
dl = [l[2:] for l in ref if l.startswith('- ')]; al = [l[2:] for l in ref if l.startswith('+ ')]
check([l[1:] for l in body if l.startswith('-')] == dl, 'entfernte Zeilen in Reihenfolge')
check([l[1:] for l in body if l.startswith('+')] == al, 'neue Zeilen in Reihenfolge')
check(L[-1].startswith('2 '), 'Zusammenfassung: %s' % L[-1])
render(cpu, '/tmp/cmp.png', 3)
key(0x1B); idle(2)
F[':SYSTEM.DISK:C.TXT'] = F[':SYSTEM.DISK:A.TXT']
setp('CMPB', ':SYSTEM.DISK:C.TXT'); far('xf_cm_test', X5); idle(2)
check(buf()[-1].startswith('Die Dateien sind gleich'), 'gleiche Dateien erkannt: %s' % buf()[-1])
key(0x1B); idle(2)
F[':SYSTEM.DISK:X.BIN'] = bytes([0, 1, 2, 3, 4, 5, 6, 7])
F[':SYSTEM.DISK:Y.BIN'] = bytes([0, 1, 9, 3, 4, 9, 6, 7, 8])
setp('CMPA', ':SYSTEM.DISK:X.BIN'); setp('CMPB', ':SYSTEM.DISK:Y.BIN'); far('xf_cm_test', X5); idle(2)
L = buf(); print(L)
check(L[2].startswith('Bin') and ' 2 ' in L[2].replace(':', ': ') and L[2].endswith('2'), 'Binaer: 2 Bytes verschieden, erste bei 2: %s' % L[2])
key(0x1B); idle(2)
# ein grosser Fall: 200 Zeilen, jede 7. geaendert
A2 = [b'L%03d' % i for i in range(200)]; B2 = [x if i % 7 else x + b'x' for i, x in enumerate(A2)]
F[':SYSTEM.DISK:G1.TXT'] = b'\r'.join(A2); F[':SYSTEM.DISK:G2.TXT'] = b'\r'.join(B2)
setp('CMPA', ':SYSTEM.DISK:G1.TXT'); setp('CMPB', ':SYSTEM.DISK:G2.TXT')
n0 = cpu.icount; far('xf_cm_test', X5); idle(2)
L = buf()
check(L[-1].startswith('29 ') and 'gek' not in L[-1], '200 Zeilen: %s (%.1f Mio. Befehle)' % (L[-1], (cpu.icount - n0) / 1e6))
check(sum(1 for l in L if l == ' ...') >= 25 and len(L) < 200, '2.1.91: nur Aenderungen mit Umgebung (%d Zeilen, %d x ...)' % (len(L), sum(1 for l in L if l == ' ...')))
# 250 Zeilen, nur eine Aenderung in der Mitte: Ausgabe kurz
A3 = [b'Z%03d' % i for i in range(250)]; B3 = list(A3); B3[120] = b'anders'
F[':SYSTEM.DISK:H1.TXT'] = b'\r'.join(A3); F[':SYSTEM.DISK:H2.TXT'] = b'\r'.join(B3)
setp('CMPA', ':SYSTEM.DISK:H1.TXT'); setp('CMPB', ':SYSTEM.DISK:H2.TXT')
key(0x1B); idle(2); far('xf_cm_test', X5); idle(2)
L = buf(); print(L)
check(L[2:-1] == [' ...', ' Z119', '-Z120', '+anders', ' Z121', ' ...'], 'eine Aenderung in 250 Zeilen: kurze Ausgabe')
key(0x1B); idle(2)
# Explorer-Aktion 32 (Kontextmenue "Vergleichen") ohne zwei markierte Dateien: Hinweis
PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
ret = ADDR + lbl['code_end']
cpu.push16((ret - 1) & 0xFFFF)
a = ADDR + lbl['do_action']; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
P0 = cpu.getP(); cpu.setP(P0 & ~0x30); cpu.A = 32
cpu.wr16(cpu.D + 0x1E, 0xFFFF)                 # SEL2: nichts markiert
run(cpu, 200_000_000, stop_at=ret)
cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0); idle(2)
L = buf()
check(w('WIN') == 64 and L and L[0].startswith('Bitte genau zwei'), 'Aktion 32 ohne Auswahl: %s' % L[:1])
key(0x1B); idle(2)
# Kontextmenue hat 10 Eintraege, der letzte ist Vergleichen (Aktion 32)
cnt = cpu.rd16(ADDR + lbl['dcount'] + 8)
check(cnt == 10, 'Kontextmenue fuer Objekte: %d Eintraege' % cnt)
print('ALLES OK' if twbase.ok else 'FEHLER')
