# 2.1.92: ScanDisk/Defragmentieren: Laufwerk mit < > (und Pfeiltasten) waehlen
from twbase import *
import twbase, t3
from emu import render
X8 = 0x350000
v8 = lambda n: cpu.rd16(X8 + lbl[n])
cpu = boot(); settle()
def far(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X8 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 200_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0); settle()
for mode in ('xf_sd_scan', 'xf_sd_defrag'):
    far(mode); idle(2)
    n = v8('LWN')
    check(w('WIN') == 32 and n >= 2 and v8('LWSEL') == 0, '%s: offen, %d Laufwerke, Startlaufwerk gewaehlt' % (mode, n))
    wr0 = lbl['wrecs'] + (w('NWIN') - 1) * 298
    wx, wy = cpu.rd16(ADDR + wr0 + 2), cpu.rd16(ADDR + wr0 + 4)
    click(wx + 30 + 9, wy + 172 - 19 + 7); idle(2)
    check(v8('LWSEL') == 1, 'Knopf >: zweites Laufwerk (%d)' % v8('LWSEL'))
    render(cpu, '/tmp/sdsel_%s.png' % mode, 3)
    click(wx + 8 + 9, wy + 172 - 19 + 7); idle(2)
    check(v8('LWSEL') == 0, 'Knopf <: wieder das erste (%d)' % v8('LWSEL'))
    click(wx + 8 + 9, wy + 172 - 19 + 7); idle(2)
    check(v8('LWSEL') == n - 1, 'Knopf < am Anfang: letztes Laufwerk (%d)' % v8('LWSEL'))
    key(0x15); idle(2)
    check(v8('LWSEL') == 0, 'Pfeil rechts: rundherum zum ersten (%d)' % v8('LWSEL'))
    key(0x1B); idle(2)
print('ALLES OK' if twbase.ok else 'FEHLER')
