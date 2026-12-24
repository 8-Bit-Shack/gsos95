# 2.2.8: MODs mit 10 und 12 Kanaelen (Kennung 10CH/12CH): Oszillatoren, Pegel, Saeulen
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
import struct, math
def mkmod(nch, tag):
    h = bytearray(b'TEST'.ljust(20, b'\0'))
    for i in range(31):
        s = bytearray(30)
        if i == 0: struct.pack_into('>HBBHH', s, 22, 1000, 0, 64, 0, 1000)
        else: struct.pack_into('>HBBHH', s, 22, 0, 0, 0, 0, 1)
        h += s
    h += bytes([1, 127]) + bytes(128) + tag
    pat = bytearray(64 * nch * 4)
    pers = [428, 381, 339, 320, 285, 254, 226, 214, 190, 170, 160, 143]
    for c in range(nch):
        p = pers[c]
        struct.pack_into('>BBBB', pat, c * 4, (p >> 8) & 15, p & 255, 0x10, 0)
    return bytes(h + pat + bytes(int(100 * math.sin(i / 5.0)) & 255 for i in range(2000)))
click(262, 193); idle(4)
check(w('WIN') == 57, 'grosser Player offen (WIN %d)' % w('WIN'))
for nch, tag in ((10, b'10CH'), (12, b'12CH'), (8, b'8CHN')):
    name = ':SYSTEM.DISK:MUSIK:T%d.MOD' % nch
    F[name] = mkmod(nch, tag)
    reg.clear(); play(name)
    check(v9('MUON') == 1 and v9('MUNCH') == nch, '%s spielt mit %d Kanaelen (MUNCH %d)' % (tag.decode(), nch, v9('MUNCH')))
    o0 = v9('MUO0')
    check(o0 == (15 - nch) * 2, 'erster Oszillator %d' % o0)
    for k in range(6): settle()
    fr = [reg.get(o0 + 2 * c + 1, 0) | reg.get(0x20 + o0 + 2 * c + 1, 0) << 8 for c in range(nch)]
    run_ = [reg.get(0xA0 + o0 + 2 * c, 1) & 1 for c in range(nch)]
    check(all(f > 0 for f in fr) and fr == sorted(fr) and len(set(fr)) == nch, 'jeder Kanal hat seine eigene Tonhoehe %s' % fr)
    check(not any(run_), 'alle %d Anschlag-Oszillatoren laufen' % nch)
    lv = [cpu.rd16(X9 + lbl['MCHD'] + 2 * c) for c in range(nch)]
    check(all(v > 0 for v in lv), 'Pegel fuer alle Kanaele %s' % lv)
    render(cpu, 'tmu12_%d.png' % nch, 3)
    far('xf_mu_down')
    check(v9('MUON') == 0, 'gestoppt')
print('ALLES OK' if twbase.ok else 'FEHLER')
