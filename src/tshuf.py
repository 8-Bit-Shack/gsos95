# 2.1.95: Zufallswiedergabe ohne Wiederholung (Mischen in Bank X10)
from twbase import *
import twbase, t3, subprocess
X9 = 0x360000
subprocess.run(['python3', 'tools/mkmod.py', 'demo/GSOS95.MOD'], check=True, capture_output=True)
F, FS = t3.FILES, t3.FS
mod = open('demo/GSOS95.MOD', 'rb').read()
names = ['A.MOD', 'B.MOD', 'C.MOD', 'D.MOD', 'E.MOD']
FS[':SYSTEM.DISK'] += [('MUSIK', 0x0F)]
FS[':SYSTEM.DISK:MUSIK'] = [(n, 0x06) for n in names] + [('LIESMICH', 0x04)]
for n in names: F[':SYSTEM.DISK:MUSIK:' + n] = mod
F[':SYSTEM.DISK:MUSIK:LIESMICH'] = b'kein Modul'
cpu = boot(); settle()
v9 = lambda n: cpu.rd16(X9 + lbl[n])
def far(name, bank):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = bank + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 400_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0); settle()
far('xf_mu_open', X9)
n = v9('MUN')
mods = [i for i in range(n) if cpu.rd16(X9 + lbl['MUTY'] + 2 * i) == 2]
check(len(mods) == 5, 'Ordner: %d Eintraege, %d Module' % (n, len(mods)))
cpu.wr16(X9 + lbl['MUMODE'], 2)
cpu.wr16(X9 + lbl['MUSEL'], mods[0])
key(0x0D); settle()                         # erstes Modul spielen
check(v9('MUON') == 1 and v9('MUCUR') == mods[0], 'erstes Modul spielt')
seq = [v9('MUCUR')]
for k in range(9):
    key(ord('n')); settle()
    seq.append(v9('MUCUR'))
print('Reihenfolge', seq)
check(sorted(seq[:5]) == sorted(mods), 'die ersten fuenf Stuecke: jedes Modul genau einmal %s' % seq[:5])
check(sorted(seq[5:10]) == sorted(mods) and seq[5] != seq[4], 'danach neu gemischt, wieder jedes einmal %s' % seq[5:])
check(all(cpu.rd16(X9 + lbl['MUTY'] + 2 * i) == 2 for i in seq), 'nur Module gespielt (keine Textdatei)')
print('ALLES OK' if twbase.ok else 'FEHLER')
