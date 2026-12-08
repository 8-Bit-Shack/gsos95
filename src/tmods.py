# 2.1.84: Extras - Selbsttest, Protokoll, Zeichentabelle, Lupe, Designs, Strg-Z, Musik (MOD)
from twbase import *
import twbase, t3, struct, subprocess
X5, X6 = 0x320000, 0x330000
X9 = 0x360000                            # 2.1.86: Musik liegt in Bank X9
subprocess.run(['python3', 'tools/mkmod.py', 'demo/GSOS95.MOD'], check=True, capture_output=True)
subprocess.run(['python3', 'tools/mkwall.py', 'demo/wall'], check=True, capture_output=True)
F, FS = t3.FILES, t3.FS
F[':SYSTEM.DISK:SYSTEM:GSOS95.LOG'] = b'\r'.join(b'03.12.2026 10:%02d Ereignis %d' % (i, i) for i in range(40)) + b'\r'
FS[':SYSTEM.DISK:SYSTEM'].append(('GSOS95.LOG', 0x04))
FS[':SYSTEM.DISK'] += [('HINTERGRUND', 0x0F), ('MUSIK', 0x0F)]
FS[':SYSTEM.DISK:HINTERGRUND'] = [('WOLKEN', 0xC1), ('KACHELN', 0xC1)]
F[':SYSTEM.DISK:HINTERGRUND:WOLKEN'] = open('demo/wall/WOLKEN', 'rb').read()
F[':SYSTEM.DISK:HINTERGRUND:KACHELN'] = open('demo/wall/KACHELN', 'rb').read()
FS[':SYSTEM.DISK:MUSIK'] = [('GSOS95.MOD', 0x06)]
F[':SYSTEM.DISK:MUSIK:GSOS95.MOD'] = open('demo/GSOS95.MOD', 'rb').read()
cpu = boot(); settle()
def far(name, bank):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = bank + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 400_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0)
    settle()
v5 = lambda n: cpu.rd16(X5 + lbl[n])
v6 = lambda n: cpu.rd16(X6 + lbl[n])
v9 = lambda n: cpu.rd16(X9 + lbl[n])
def buf():
    h = X5 + lbl['G9H']; hp = cpu.rd16(h) | cpu.mem[h + 2] << 16
    p = cpu.rd16(hp) | cpu.mem[hp + 2] << 16
    return bytes(cpu.mem[p:p + v5('G9L')])

import os
names = sorted(os.listdir('demo/mods'))
FS[':SYSTEM.DISK:MUSIK'] += [(n, 0x06) for n in names]
for n in names: F[':SYSTEM.DISK:MUSIK:' + n] = open('demo/mods/' + n, 'rb').read()
far('xf_mu_open', X9)
check(v9('MUN') == 1 + 1 + len(names), 'alle MODs in der Liste (%d)' % v9('MUN'))
for i in range(1, v9('MUN')):
    cpu.wr16(X9 + lbl['MUSEL'], i); key(0x0D)
    nm = bytes(cpu.mem[X9 + lbl['MUNM'] + 32 * i + 1:X9 + lbl['MUNM'] + 32 * i + 1 + cpu.mem[X9 + lbl['MUNM'] + 32 * i]])
    for k in range(10): settle()
    print(nm, 'ERR', v9('MUERR'), 'LEN', v9('MULEN'), 'SPD', v9('MUSPD'), 'Zeile', v9('MUROW'), 'Pegel', [cpu.rd16(X9 + lbl['MCHD'] + 2 * c) for c in range(4)])
    check(v9('MUON') == 1 and v9('MUERR') == 0, '%s spielt' % nm.decode())
# 2.1.86: Musteransicht (P) und 8 Kanaele
key(ord('p'))
for k in range(8): settle()
render(cpu, 'tmods_pv.png', 3)
check(v9('MUPV') == 1, 'Musteransicht an')
F[':SYSTEM.DISK:MUSIK:FX8.MOD'] = open('demo/fx/FX8.MOD', 'rb').read()
FS[':SYSTEM.DISK:MUSIK'].append(('FX8.MOD', 0x06))
key(ord('p')); key(0x7F); key(0x0D)              # neu einlesen: .. und wieder hinein
key(0x7F)
names = []
far('xf_mu_open', X9)
for i in range(v9('MUN')):
    nm = bytes(cpu.mem[X9 + lbl['MUNM'] + 32 * i + 1:X9 + lbl['MUNM'] + 32 * i + 1 + cpu.mem[X9 + lbl['MUNM'] + 32 * i]])
    if nm == b'FX8.MOD': cpu.wr16(X9 + lbl['MUSEL'], i)
key(0x0D)
for k in range(10): settle()
check(v9('MUON') == 1 and v9('MUNCH') == 8, '8-Kanal-Modul spielt (%d Kanaele)' % v9('MUNCH'))
render(cpu, 'tmods_8.png', 3)
for k in range(140):
    settle()
    if any(cpu.mem[0xE12000 + 192 * 160 + 131 + k2] != cpu.mem[0xE12000 + 192 * 160 + 129] for k2 in range(3)): break
note = [cpu.mem[0xE12000 + y * 160 + x] for y in range(190, 197) for x in range(130, 134)]
check(len(set(note)) >= 2, 'Notensymbol in der Taskleiste (%d Bilder gewartet)' % k)
key(ord('p'))
for k in range(8): settle()
render(cpu, 'tmods_pv8.png', 3)
render(cpu, 'tmods.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
