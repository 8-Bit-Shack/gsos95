# 2.1.75: CD-Laufwerke im Arbeitsplatz: Audio-CD, Daten-CD, leeres Laufwerk
from twbase import *
import twbase, t3, cdsim
cd = cdsim.CD('scsi2', 'MATSHITA', 'CD-ROM CR-8004')
cdsim.install(t3, {4: cd})
cpu = boot(); settle()
VC = ADDR + lbl['volcache']
def ents():
    out = []
    for i in range(16):
        a = VC + i * 48
        t = cpu.rd16(a)
        if t & 0xFF00 != 0x0100: break
        n = bytes(cpu.mem[a + 3:a + 3 + cpu.mem[a + 2]]).decode('latin-1')
        out.append((t, n, cpu.rd16(a + 38)))
    return out
dclick(28, 14); settle()
check(w('WIN') == 1, 'Arbeitsplatz offen')
e = ents(); print(e)
check(any(t == 0x0101 and n == 'Audio-CD' and k == 2 for t, n, k in e), 'Audio-CD mit eigenem Symbol')
render(cpu, 'tcdvol_audio.png', 3)
cd.disc = False; cd.state = 'none'; cd.seen = False
def jmain(name, A=None):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    cpu.PBR = (ADDR + lbl[name]) >> 16; cpu.PC = (ADDR + lbl[name]) & 0xFFFF; cpu.DBR = ADDR >> 16
    if A is not None: cpu.A = A
    run(cpu, 80_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
jmain('reload_view'); jmain('redraw_all'); settle()
e = ents(); print(e)
check(any(t == 0x0101 and n == 'CD-Laufwerk' and k == 3 for t, n, k in e), 'leeres CD-Laufwerk')
render(cpu, 'tcdvol_empty.png', 3)
cd.disc = True
t3.DEVS[4] = ('.SCSI.CD4', 'DATENCD')
jmain('reload_view'); jmain('redraw_all'); settle()
e = ents(); print(e)
check(any(t == 0x0100 and n == 'DATENCD' and k == 1 for t, n, k in e), 'Daten-CD als Laufwerk mit CD-Symbol')
render(cpu, 'tcdvol_data.png', 3)
# 2.1.80: Doppelklick auf eine (noch) nicht lesbare Daten-CD: nie die CD-Wiedergabe
cd.tracks = [(0, 4)]
t3.DEVS[4] = ('.SCSI.CD4', None)
jmain('reload_view'); jmain('redraw_all'); settle()
e = ents(); print(e)
i = next(k for k, x in enumerate(e) if x[0] == 0x0101 and x[2] == 5)
jmain('open_entry', i); settle()
check(w('WIN') == 9 and cpu.rd16(cpu.D + 0x4A) == 27, 'nicht lesbare Daten-CD: Meldung statt CD-Wiedergabe (WIN %d)' % w('WIN'))
render(cpu, 'tcdvol_unles.png', 3)
key(0x0D)
t3.DEVS[4] = ('.SCSI.CD4', 'DATENCD')
t3.FS[':DATENCD'] = [('LIESMICH', 0x04)]
jmain('open_entry', i); settle()
pb = ADDR + lbl['pathbuf']
p = bytes(cpu.mem[pb + 2:pb + 2 + cpu.rd16(pb)]).decode('latin-1')
check(w('WIN') != 23 and p.upper().strip(':') == 'DATENCD', 'inzwischen lesbar: Explorer zeigt die Dateien (%r, WIN %d)' % (p, w('WIN')))
render(cpu, 'tcdvol_offen.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
