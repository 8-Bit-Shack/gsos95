# 2.1.91: Live-Anzeige des Players zeichnet direkt und nur Geaendertes
# (vorher redraw_rect des ganzen Fensters, ~180000 Befehle je Aktualisierung)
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
    if a in (0xE0C03C, 0xE0C03D): return 0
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
name = ':SYSTEM.DISK:MUSIK:PIXELPARTY.MOD'
F[name] = open('demo/mods/PIXELPARTY.MOD', 'rb').read()
play(name)
cpu.hb = []
def px(x, y): return cpu.mem[0xE12000 + y * 160 + x // 2] >> (0 if x & 1 else 4) & 15
wr0 = lbl['wrecs'] + (w('NWIN') - 1) * 298
wx, wy = cpu.rd16(ADDR + wr0 + 2), cpu.rd16(ADDR + wr0 + 4)
MD = X9 + lbl['MCHD']
def live(levels):
    for c, v in enumerate(levels): cpu.wr16(MD + 2 * c, v)
    cpu.wr16(X9 + lbl['MULR'], 0)
    n0 = cpu.icount; far('xf_mu_tick'); return cpu.icount - n0
def green(c):
    bs = 0
    x0 = wx + 184 + c * (cpu.rd16(X9 + lbl['MUBS'])) 
    return sum(1 for x in range(x0, x0 + cpu.rd16(X9 + lbl['MUBW'])) for y in range(wy + 28, wy + 96) if px(x, y) in (10, 9, 7))
far('xf_mu_draw')
n = live([64, 32, 0, 16])
g = [green(c) for c in range(4)]
check(g[0] > g[1] > g[3] > 0 and g[2] == 0, 'Saeulen nach Pegel 64/32/0/16: %s' % g)
check(n < 70000,   # 2.3.1: gerasterter Verlauf (Zeile fuer Zeile) kostet rund 13 %
           'Aktualisierung mit 4 neuen Saeulen: %d Befehle' % n)
n2 = live([64, 32, 0, 16])
check(n2 < 25000, 'nichts geaendert: %d Befehle (nur Lage)' % n2)
n3 = live([64, 8, 0, 16])
g2 = [green(c) for c in range(4)]
check(g2[1] < g[1] and g2[0] == g[0] and g2[3] == g[3], 'nur Kanal 2 neu: %s' % g2)
render(cpu, '/tmp/tlive.png', 3)
# Vollbild-Zeichnen danach stimmt weiter (MCHL wird mitgefuehrt)
far('xf_mu_draw')
check([green(c) for c in range(4)] == g2, 'volles Neuzeichnen gleich')
print('ALLES OK' if twbase.ok else 'FEHLER')
