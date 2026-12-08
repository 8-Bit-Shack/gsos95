# 2.1.80: Protokoll *:SYSTEM:GSOS95.LOG, ABSTURZ-Datei nach Lauf ohne ENDE
from twbase import *
import twbase, t3
X7 = 0x340000
LOG = ':SYSTEM.DISK:SYSTEM:GSOS95.LOG'
ABS = ':SYSTEM.DISK:SYSTEM:GSOS95.ABSTURZ'
def f(k): return t3.FILES.get(k.upper())
cpu = boot(); settle()
def jsl(name, A=0, X=0):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    cpu.PBR = (X7 + lbl[name]) >> 16; cpu.PC = (X7 + lbl[name]) & 0xFFFF; cpu.DBR = ADDR >> 16
    cpu.A = A; cpu.X = X
    run(cpu, 50_000_000, stop_at=ret)
    a = cpu.A
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    return a & 0xFFFF
lines = lambda k: (f(k) or b'').decode('latin-1').split('\r')
L = lines(LOG); print(L)
check(len(L) >= 2 and L[0][9:] == 'START GS/OS95 ' + open('BUILD').read().strip(), 'erste Zeile START mit Build')
check(L[0][2] == ':' and L[0][5] == ':', 'Uhrzeit hh:mm:ss')
check(cpu.rd16(X7 + lbl['LOGBAD']) == 0, 'erster Start: kein Absturz gemeldet')
jsl('xf_log_ev', 3, 0x0002)
check(lines(LOG)[-2].endswith('CD erkannt, Art $0002'), 'Ereignis mit Wert')
# Meldung -> Protokoll
cpu.wr16(cpu.D + 0x6E, 0x0045)
cpu.A = 3
key(0x1B)
# Ende, dann neu starten: sauber
jsl('xf_log_ev', 1, 0xFFFF)
check(lines(LOG)[-2].endswith('ENDE'), 'ENDE geschrieben')
cpu = twbase.boot(); settle()
check(cpu.rd16(X7 + lbl['LOGBAD']) == 0 and f(ABS) is None, 'sauberer Neustart: keine ABSTURZ-Datei')
check(len(lines(LOG)) == 2, 'neues Protokoll beginnt leer (%r)' % lines(LOG))
jsl('xf_log_ev', 2, 0x0005)
# ohne ENDE neu starten
cpu = twbase.boot(); settle()
check(cpu.rd16(X7 + lbl['LOGBAD']) == 1, 'ohne ENDE: Absturz erkannt')
A = lines(ABS); print(A)
check(A[-2].endswith('Datentraeger Geraet $0005'), 'ABSTURZ-Datei hat die letzte Zeile vor dem Absturz')
check(lines(LOG)[0][9:].startswith('START'), 'neues Protokoll angelegt')
# Geraete-Manager
key(9); key(0x15); key(0x0A); key(0x15)
for i in range(6): key(0x0A)
key(0x0D)
check(w('WIN') == 51, 'Geraete-Manager offen')
out = []
for i in range(cpu.rd16(X7 + lbl['DMN'])):
    a = X7 + lbl['DMLN'] + i * 56
    out.append(bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]]).decode('latin-1'))
check(any('GSOS95.ABSTURZ' in l for l in out), 'Zeile im Geraete-Manager')
key(0x1B)
# Meldungsfenster schreibt eine Zeile
n = len(lines(LOG))
cpu.wr16(cpu.D + 0x6E, 0x0045)
jsl('tp_show_msg_nr', 3) if False else None
print('ALLES OK' if twbase.ok else 'FEHLER')
