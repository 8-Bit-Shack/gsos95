# 2.4.2: Programmfenster oeffnen sich dort, wo sie zuletzt standen (bis zum Neustart)
from twbase import *
import twbase
X5, X9 = 0x320000, 0x360000
cpu = boot(); settle()
def wpos():
    r = ADDR + lbl['wrecs'] + (w('NWIN') - 1) * 298
    return cpu.rd16(r + 2), cpu.rd16(r + 4)
def far(name, B):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = B + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 400_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0); settle()
def drag(x0, y0, x1, y1):
    cpu.events += [(0, x0, y0, 0)]; settle()
    cpu.events += [(1, x0, y0, 0)] + [(0, x0 + (x1 - x0) * k // 4, y0 + (y1 - y0) * k // 4, 0) for k in range(1, 5)] + [(2, x1, y1, 0)]; settle(); settle()
for name, B, kind in (('xf_ds_open', X5, 'Designs'), ('xf_mu_open', X9, 'Musik')):
    far(name, B); x, y = wpos(); n = w('NWIN')
    drag(x + 60, y + 8, x + 60 - 6, y + 8 + 9)
    nx, ny = wpos()
    check((nx, ny) == (x - 6, y + 9), '%s verschoben nach %d,%d' % (kind, nx, ny))
    key(0x1B)
    if w('NWIN') == n: click(nx + 285, ny + 9)
    check(w('NWIN') == n - 1, '%s geschlossen' % kind)
    far(name, B)
    check(wpos() == (nx, ny), '%s oeffnet sich wieder bei %d,%d (%s)' % (kind, nx, ny, wpos()))
    key(0x1B)
    if w('NWIN') == n: click(nx + 285, ny + 9)
dclick(30, 16); a = wpos(); dclick(30, 52); b = wpos()
check(a != b, 'Explorer-Fenster bleiben versetzt (%s, %s)' % (a, b))
print('ALLES OK' if twbase.ok else 'FEHLER')
