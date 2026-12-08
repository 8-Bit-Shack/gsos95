# 2.1.80: Abbilder der AppleSqueezer-SD-Karte (.ASSDDEVICEx) im Arbeitsplatz
from twbase import *
import twbase, t3
t3.DEVS[4] = ('.ASSDDEVICEA', ':SPIELE')
t3.DEVINFO[4] = (0x0080, 65535, 0x0005)
t3.FS[':SPIELE'] = [('README', 0x04)]
t3.DEVS[5] = ('.SCSI2', ':DATEN')
t3.DEVINFO[5] = (0x0080, 65535, 0x0005)
t3.FS[':DATEN'] = []
cpu = boot(); settle()
VC = ADDR + lbl['volcache']
def ents():
    out = []
    for i in range(16):
        a = VC + i * 48
        t = cpu.rd16(a)
        if t & 0xFF00 != 0x0100: break
        n = bytes(cpu.mem[a + 3:a + 3 + cpu.mem[a + 2]]).decode('latin-1')
        out.append((t, n, cpu.rd16(a + 38)))
    return out
dclick(28, 14); settle()
check(w('WIN') == 1, 'Arbeitsplatz offen')
e = ents(); print(e)
check(any(n == 'SPIELE' and k == 6 for t, n, k in e), 'SD-Abbild erkannt')
check(any(n == 'DATEN' and k == 0 for t, n, k in e), 'andere Festplatte unveraendert')
key(ord('d'), 0) if False else None
cpu.wr16(ADDR + lbl['MODE'] if 'MODE' in lbl else 0, 1) if False else None
render(cpu, 'tsdimg.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
