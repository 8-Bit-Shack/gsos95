# 2.1.66: Chat ueber Marinetti: Login, Port 6502, Listen, Accept, Lesen; Senden ueber Marinetti
from twbase import *
import twbase
from marisim import Marinetti
mari = Marinetti(net)
cpu = boot(); cpu.mari = mari
settle()
X6 = 0x330000
def w6(n): return cpu.rd16(X6 + lbl[n])
def pstr(n): a = X6 + lbl[n]; return bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]])
def hist():
    out = []
    for i in range(8):
        a = X6 + lbl['CHH'] + i * 36
        if cpu.mem[a]: out.append((cpu.mem[a + 1], bytes(cpu.mem[a + 2:a + 2 + cpu.mem[a]]).decode('latin-1')))
    return out
def idle(n=6):
    for _ in range(n): settle(); cpu.events.append((0, 200, 150, 0)); settle()
got = []
def peer(data):
    if data: got.append(data)
    return None
net.pages[('192.168.1.50', 6502, '*')] = peer
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
for i in range(8): key(0x0A)
key(0x0D)
idle()
check(w('WIN') == 44, 'Chat-Fenster offen')
check(w6('CHON') == 1 and w6('CHMR') == 1, 'empfangsbereit ueber Marinetti')
check(('mlisten', 6502) in net.log, 'Marinetti lauscht auf Port 6502')
mari.incoming.append((6502, b'GSOS95-CHAT\r192.168.1.50\rBen\rServus aus dem Nachbarzimmer\r'))
idle()
print(hist())
check(w6('CHCNT') == 1 and hist()[-1] == (0, 'Ben: Servus aus dem Nachbarzimmer'), 'Nachricht ueber Marinetti empfangen')
check(pstr('CHTO_') == b'192.168.1.50' and w6('CHCI') == 0, 'Antwortadresse, Verbindung zu')
for c in 'Servus Ben': key(ord(c))
key(0x0D); idle()
print(got)
check(len(got) == 1 and got[0].startswith(b'GSOS95-CHAT\r192.168.1.77\rIIgs\rServus Ben\r'), 'Antwort ueber Marinetti gesendet')
render(cpu, 'tchatm.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
