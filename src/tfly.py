# 2.1.89: Bildschirmschoner Fliegende Fenster (X4); Tempo nach dem Musikpegel,
# bei Musik wird er statt der Reihe gewaehlt; Ende bei Mausbewegung.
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
RAM = bytearray(65536)
rds = []
o_wr = cpu.wr
def wr(a, v):
    a &= 0xFFFFFF
    if a == 0xE0C03C: cur['ctl'] = v & 0xFF
    elif a == 0xE0C03E: cur['half'] = True; cur['reg'] = v & 0xFF; cur['ad'] = (cur['ad'] & 0xFF00) | (v & 0xFF)
    elif a == 0xE0C03F: cur['ad'] = (cur['ad'] & 0xFF) | ((v & 0xFF) << 8)
    elif a == 0xE0C03D: cur['half'] = False
    if a == 0xE0C03D and cur['ctl'] & 0x40:
        RAM[cur['ad']] = v & 0xFF
        if cur['ctl'] & 0x20: cur['ad'] = (cur['ad'] + 1) & 0xFFFF
    elif a == 0xE0C03D and not cur['ctl'] & 0x40:
        reg[cur['reg']] = v & 0xFF
        if TRACE and cur['reg'] >= 0xA0 and cur['reg'] < 0xC0 and v & 0xFF == 1: print('  halt', hex(cur['reg']), hex((cpu.PBR << 16) | cpu.PC))
    o_wr(a, v)
cpu.wr = wr
o_rd = cpu.rd
def rd(a):
    a &= 0xFFFFFF
    if a == 0xE0C03C: return 0
    if a == 0xE0C03D:                         # Register $60+n: Sinus je Kanal
        r = cur['reg']
        if 0x60 <= r < 0x80:
            import math
            cur['n'] = cur.get('n', 0) + 1
            rds.append(r)
            return int(128 + 100 * math.sin(cur['n'] / 7.0 * (1 + (r & 7))))
        return reg.get(r, 0)
    return o_rd(a)
cpu.rd = rd
def far(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X9 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x34)
    run(cpu, 200_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0)
def play(path):
    p = path.encode()
    sp = ADDR + lbl['srcpath']
    cpu.wr16(sp, len(p))
    for i, ch in enumerate(p): cpu.mem[sp + 2 + i] = ch
    far('xf_mu_try')
from emu import render
X4 = 0x300000
def px(x, y): return cpu.mem[0xE12000 + y * 160 + x // 2] >> (0 if x & 1 else 4) & 15
def saver(entry, frames):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X4 + lbl[entry]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    ev = cpu.D + 0x30                            # EVREC (Direktseite): Maus = aktuelle Maus
    cpu.wr16(ev + 12, cpu.mouse[0]); cpu.wr16(ev + 10, cpu.mouse[1])
    early = run(cpu, frames * 60000, stop_at=ret)
    check(not early, '%s laeuft ohne Eingabe weiter' % entry)
    shot = bytes(cpu.mem[0xE12000:0xE12000 + 32000])
    render(cpu, '/tmp/%s.png' % entry, 3)
    sp = cpu.rd16(ADDR + lbl['FWSP'])
    cpu.mouse = [cpu.mouse[0] + 5, cpu.mouse[1]]; cpu.events.append((0, cpu.mouse[0], cpu.mouse[1], 0))  # Maus bewegt -> Ende
    done = run(cpu, 50_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0)
    return done, shot, sp
done, shot, sp = saver('xf_ss_fly', 40)
cols = {}
for i in range(0, 30000):
    b = shot[i]
    for c in (b >> 4, b & 15): cols[c] = cols.get(c, 0) + 1
check(done, 'Mausbewegung beendet den Schoner')
check(all(cols.get(c, 0) >= 15 for c in (7, 10, 4, 9)), 'Flaggen in Rot/Gruen/Blau/Gelb: %s' % {c: cols.get(c, 0) for c in (7, 10, 4, 9)})
check(sp == 2, 'ohne Musik Grundtempo 2 (%d)' % sp)
open('/tmp/fly.bin', 'wb').write(shot)
name = ':SYSTEM.DISK:MUSIK:PIXELPARTY.MOD'
F[name] = open('demo/mods/PIXELPARTY.MOD', 'rb').read()
play(name)
key(0x1B) if False else None
for k in range(8): far('xf_mu_step')           # Pegel aufbauen
done, shot2, sp2 = saver('xf_ss_fly', 20)
check(sp2 > 2, 'mit Musik schneller (Tempo %d)' % sp2)
# Wahl: Musik spielt -> Fliegende Fenster
PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
print('ALLES OK' if twbase.ok else 'FEHLER')
