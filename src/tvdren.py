# 2.4.12: zwei Datentraeger mit demselben Namen - der zweite laesst sich umbenennen
# (neuer Name im ProDOS-Kopf, Block 2; danach Neustart)
import os; os.environ['NEUSTART'] = '1'
from twbase import *
import twbase, t3
def hdr(name, nb=1600):
    d = bytearray(nb * 512); b = 2 * 512
    d[b + 4] = 0xF0 | len(name); d[b + 5:b + 5 + len(name)] = name.encode()
    d[b + 0x23] = 0x27; d[b + 0x24] = 0x0D; d[b + 0x29] = nb & 255; d[b + 0x2A] = nb >> 8
    return d
t3.DEVS[3] = ('.SCSI6', 'MODULES'); t3.DEVS[4] = ('.SCSI7', 'Modules'); t3.FS[':MODULES'] = [('A.MOD', 0x04)]
cpu = boot(); settle()          # beim Start noch ohne ProDOS-Kopf: nur der Hinweis
print('nach dem Start VDF', cpu.rd16(0x390000 + lbl['VDF']))
t3.DISKS[3] = hdr('MODULES'); t3.DISKS[4] = hdr('MODULES')
cpu.wr16(0x390000 + lbl['VDF'], 0); cpu.wr16(0x390000 + lbl['VDDEV'], 0)
X12 = 0x390000
v = lambda n: cpu.rd16(X12 + lbl[n])
def name7():
    b = 2 * 512; return bytes(t3.DISKS[4][b + 5:b + 5 + (t3.DISKS[4][b + 4] & 15)])
def openmc():
    cpu.events += [(0, 28, 14, 0)]; settle()
    cpu.events += [(1, 28, 14, 0), (2, 28, 14, 0)]; settle()
    cpu.events += [(1, 28, 14, 0), (2, 28, 14, 0)]
    for i in range(80):
        run(cpu, 1_000_000)
        if v('VDF') == 2 and not cpu.events: break
    print('Schritte', i, 'VDF', v('VDF'), 'VDDEV', v('VDDEV'), 'WIN', w('WIN'))
    for i in range(6): run(cpu, 1_000_000)
openmc()
check(v('VDF') == 2 and v('VDDEV') == 4, 'Arbeitsplatz: zweiter MODULES gefunden (Geraet %d)' % v('VDDEV'))
nn = X12 + lbl['VDNN']
check(bytes(cpu.mem[nn + 1:nn + 1 + cpu.mem[nn]]) == b'MODULES.2', 'Vorschlag MODULES.2')
render(cpu, 'tvdren_0.png', 3)
d6 = bytes(t3.DISKS[3]); d7 = bytes(t3.DISKS[4])
cpu.events.append((3, 300, 20, 0x1B, 0)); settle(); settle()
check(bytes(t3.DISKS[4]) == d7 and getattr(cpu, 'quit', None) is None, 'Esc: nichts geschrieben, kein Neustart')
render(cpu, 'tvdren_1.png', 3)
# noch einmal, diesmal Klick auf Umbenennen
cpu.wr16(X12 + lbl['VDF'], 1)
for i in range(12): run(cpu, 1_000_000)
check(v('VDF') == 2, 'Frage kommt wieder')
cpu.events += [(0, 100, 112, 0), (1, 100, 112, 0), (2, 100, 112, 0)]
try:
    for i in range(300): run(cpu, 2_000_000)
except StopIteration: pass
check(name7() == b'MODULES.2', 'Klick auf Umbenennen: Block 2 traegt den neuen Namen (%s)' % name7())
e = bytearray(d7); e[1024 + 4] = 0xF9; e[1024 + 5:1024 + 20] = b'MODULES.2' + bytes(6)
check(bytes(t3.DISKS[4]) == bytes(e), 'sonst kein Byte geaendert')
check(bytes(t3.DISKS[3]) == d6, 'der erste Datentraeger bleibt unberuehrt')
check(getattr(cpu, 'quit', None) == ('OSShutdown', 1), 'danach Neustart (%s)' % (getattr(cpu, 'quit', None),))
print('ALLES OK' if twbase.ok else 'FEHLER')
