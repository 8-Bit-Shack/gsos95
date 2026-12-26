# 2.1.87: Tonhoehe und Schleifen unabhaengig pruefen: Klangchip-Simulation
# (Rechnung wie MAME es5503) des hochgeladenen Klang-RAMs gegen Amiga-Sollwerte
from twbase import *
import twbase, t3, sys, os
sys.path.insert(0, 'tools')
from modref import Ref
F, FS = t3.FILES, t3.FS
X9 = 0x360000
v9 = lambda n: cpu.rd16(X9 + lbl[n])
cpu = boot(); settle()
TRACE = os.environ.get('TRACE')
reg = {}; cur = {'reg': 0, 'ctl': 0, 'ad': 0}
RAM = bytearray(65536); LOG = []
o_wr = cpu.wr
def wr(a, v):
    a &= 0xFFFFFF
    if a == 0xE0C03C: cur['ctl'] = v & 0xFF
    elif a == 0xE0C03E: cur['reg'] = v & 0xFF; cur['ad'] = (cur['ad'] & 0xFF00) | (v & 0xFF)
    elif a == 0xE0C03F: cur['ad'] = (cur['ad'] & 0xFF) | ((v & 0xFF) << 8)
    elif a == 0xE0C03D and cur['ctl'] & 0x40:
        RAM[cur['ad']] = v & 0xFF
        if cur['ctl'] & 0x20: cur['ad'] = (cur['ad'] + 1) & 0xFFFF
    elif a == 0xE0C03D and not cur['ctl'] & 0x40:
        reg[cur['reg']] = v & 0xFF
        LOG.append((cur['reg'], v & 0xFF))
        if TRACE and cur['reg'] >= 0xA0 and cur['reg'] < 0xC0 and v & 0xFF == 1: print('  halt', hex(cur['reg']), hex((cpu.PBR << 16) | cpu.PC))
    o_wr(a, v)
cpu.wr = wr
o_rd = cpu.rd
def rd(a):
    a &= 0xFFFFFF
    if a == 0xE0C03D and cur['ctl'] & 0x40: return RAM[cur['ad']]   # 2.1.94
    if a in (0xE0C03C, 0xE0C03D): return 0
    return o_rd(a)
cpu.rd = rd
def far(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X9 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 80_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0)
def play(path):
    p = path.encode()
    sp = ADDR + lbl['srcpath']
    cpu.wr16(sp, len(p))
    for i, ch in enumerate(p): cpu.mem[sp + 2 + i] = ch
    far('xf_mu_try')
    cpu.hb = []                 # 2.1.88: Takt hier von Hand (kein Interrupt)


import struct, subprocess
os.makedirs('/tmp/mega', exist_ok=True)
MOD = os.environ.get('MOD', '/tmp/modimg/MEGAMIX90II.MOD'); NT = int(os.environ.get('NT', '16000'))
if not os.path.exists(MOD):
    print('(%s fehlt - uebersprungen)' % MOD); print('ALLES OK'); sys.exit(0)
F[':SYSTEM.DISK:MUSIK:ZZ.MOD'] = open(MOD, 'rb').read(); NOCMP = os.environ.get('NOCMP')
FS.setdefault(':SYSTEM.DISK:MUSIK', []).append(('ZZ.MOD', 0x06))
play(':SYSTEM.DISK:MUSIK:ZZ.MOD')
print('MUON', v9('MUON'), 'o0', v9('MUO0'), 'half', v9('MUHALF'), 'fail', v9('MUFAIL'))
X11 = 0x380000
def arr(n, b=X9): return [cpu.rd16(b + lbl[n] + 2 * i) for i in range(31)]
print('SAHF', arr('SAHF')); print('SAA ', arr('SAA')); print('SAAS', arr('SAAS')); print('SALT', arr('SALT')); print('SALTS', arr('SALTS'))
print('SASP', arr('SASP', int(os.environ.get('X11', '0x380000'), 16))); print('frei', sum(1 for k in range(256) if not cpu.mem[X9 + lbl['MUPG'] + k]))
out = open('/tmp/mega/log.bin', 'wb'); acc = 0.0
def flush(n):
    global LOG
    for r, v in LOG: out.write(struct.pack('<iii', 0, r, v))
    LOG = []
    if n: out.write(struct.pack('<iii', 0, -1, n))
flush(0)
for tk in range(NT):
    far('xf_mu_step')
    acc += 26320 * 2.5 / 125
    n = int(acc); acc -= n
    flush(n)
out.close()
open('/tmp/mega/ram.bin', 'wb').write(RAM)
open('/tmp/mega/o0.txt', 'w').write(str(v9('MUO0')))
check(v9('MUHALF') == 0 and v9('MUFAIL') == 0, 'kein Sample halbiert, alles im Klang-RAM (geteilt: %d)' % sum(arr('SASP', X11)))
if NOCMP:
    print('gespielt', NT, 'Takte; MUON', v9('MUON'), 'POS', v9('MUPOS') if 'MUPOS' in lbl else '-'); print('ALLES OK' if twbase.ok else 'FEHLER'); sys.exit(0)
from modref import Ref
rf = Ref(open(MOD, 'rb').read())
for nm, k in (('SAA', 'saa'), ('SALT', 'salt'), ('SAHF', 'hf')):
    check(arr(nm) == [s[k] for s in rf.S], '%s wie das Modell' % nm)
check([q for q, s in zip(arr('SALQ'), rf.S) if s['salt']] == [s['salq'] for s in rf.S if s['salt']], 'SALQ wie das Modell')
o = subprocess.run([sys.executable, 'tools/modcmp.py', MOD, str(NT)], capture_output=True, text=True).stdout
print(o[-900:])
a = float(o.split('ANTEIL')[1]) if 'ANTEIL' in o else 1
check(a < 0.005, 'Klang wie das Amiga-Vorbild: %.2f %% der Takte weichen ab' % (100 * a))
print('ALLES OK' if twbase.ok else 'FEHLER')
