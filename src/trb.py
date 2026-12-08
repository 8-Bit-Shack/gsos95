# 2.1.85: Startpruefung - nicht richtig beendet, letzte funktionierende Einstellungen
from twbase import *
import twbase, t3
F, FS = t3.FILES, t3.FS
X9 = 0x360000
F[':SYSTEM.DISK:SYSTEM:GSOS95.LAUF'] = b''
FS[':SYSTEM.DISK:SYSTEM'].append(('GSOS95.LAUF', 0x04))
F[':SYSTEM.DISK:SYSTEM:GSOS95.PREFS.OK'] = bytes([1, 0, 5, 0, 0, 0, 0, 0])     # Englisch, Schoner 5 min
FS[':SYSTEM.DISK:SYSTEM'].append(('GSOS95.PREFS.OK', 0x06))
cpu = boot(); settle()
check(w('WIN') == 61, 'nach unsauberem Ende: Startpruefung offen (WIN %d)' % w('WIN'))
render(cpu, 'trb_0.png', 3)
key(ord('w'))
p = next((v for k, v in F.items() if k.upper() == ':SYSTEM.DISK:SYSTEM:GSOS95.PREFS'), None)
check(p is not None and p[:3] == bytes([1, 0, 5]), 'GSOS95.PREFS aus GSOS95.PREFS.OK (%r)' % p)
check(cpu.rd16(cpu.D + 0x54) == 1 and w('SSMIN') == 5 and w('WIN') != 61, 'Einstellungen neu geladen, Fenster zu')
# richtiges Beenden: Merker weg, Sicherung angelegt
def far(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X9 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 50_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0); settle()
has = lambda n: any(k.upper() == (':SYSTEM.DISK:SYSTEM:' + n).upper() for k in F)
check(has('GSOS95.LAUF'), 'Merker beim Start angelegt')
F.pop(':SYSTEM.DISK:SYSTEM:GSOS95.PREFS.OK', None)
far('xf_rb_quit')
check(not has('GSOS95.LAUF'), 'beim Beenden geloescht')
ok = next((v for k, v in F.items() if k.upper() == ':SYSTEM.DISK:SYSTEM:GSOS95.PREFS.OK'), None)
check(ok is not None and ok[:3] == bytes([1, 0, 5]), 'Sicherung GSOS95.PREFS.OK geschrieben')
# A: nicht mehr fragen
far('xf_rb_boot')
check(w('WIN') != 61, 'Merker fehlte: keine Frage')
F[':SYSTEM.DISK:SYSTEM:GSOS95.LAUF'] = b''
far('xf_rb_boot')
check(w('WIN') == 61, 'Merker da: Frage')
key(ord('a'))
check(cpu.mem[ADDR + lbl['NPREF'] + 2002] & 1 == 1 and w('WIN') != 61, 'A: nicht mehr fragen gemerkt')
far('xf_rb_boot')
check(w('WIN') != 61, 'danach keine Frage mehr')
print('ALLES OK' if twbase.ok else 'FEHLER')
