# 2.4.5: Sprechblase, wenn das Netzwerk verbunden oder getrennt wird
from twbase import *
X12 = 0x390000
cpu = boot(); settle(); settle()
v12 = lambda n: cpu.rd16(X12 + lbl[n])
n0 = w('NSTATE')
check(v12('BLON') == 0 and v12('CNST') == n0, 'nach dem Start: keine Meldung (Zustand %d)' % n0)
cpu.mem[ADDR + lbl['NSTATE']] = n0 ^ 1
for i in range(6): cpu.events += [(0, 100 + i, 100, 0)]; settle()
render(cpu, 'tnbal_0.png', 2)
check(v12('BLON') == 1 and v12('CNST') == n0 ^ 1, 'Zustand wechselt: Sprechblase')
cpu.mem[ADDR + lbl['NSTATE']] = n0
for i in range(6): cpu.events += [(0, 100 + i, 100, 0)]; settle()
render(cpu, 'tnbal_1.png', 2)
check(v12('BLON') == 1 and v12('CNST') == n0, 'und zurueck: neue Sprechblase')
