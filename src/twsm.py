# Webserver ueber Marinetti: Login, Port 80, Listen, Accept, Lesen, Schreiben, Schliessen
from twbase import *
import twbase
from marisim import Marinetti
mari = Marinetti(net)
cpu = boot(); cpu.mari = mari
settle()
X6 = 0x330000
def w6(n): return cpu.rd16(X6 + lbl[n])
def get(path):
    n = len(net.served)
    mari.incoming.append(b'GET ' + path + b' HTTP/1.0\r\nHost: iigs\r\n\r\n')
    for _ in range(6): settle(); cpu.events.append((0, 200, 150, 0)); settle()
    return net.served[n] if len(net.served) > n else None
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
for i in range(7): key(0x0A)
key(0x0D)
check(cpu.rd16(cpu.D + 0xB4) == 43, 'Fenster Webserver offen')
key(ord('s'))
print('WVON', w6('WVON'), 'WVMR', w6('WVMR'), 'MSG', w6('WVMSG'), net.log[-5:])
check(w6('WVON') == 1 and w6('WVMR') == 1, 'Server laeuft ueber Marinetti')
check(('mlisten', 80) in net.log, 'Marinetti lauscht auf Port 80')
r = get(b'/')
print(r[:120] if r else r)
check(r is not None and r.startswith(b'HTTP/1.0 200 OK') and b'Hallo vom Apple IIgs' in r, 'Startseite ueber Marinetti')
check(w6('WVCI') == 0 and len([c for c in mari.conns.values() if c['ip'] == 'client']) == 0, 'Verbindung geschlossen und abgemeldet')
t3.FILES[':SYSTEM.DISK:WEB:GROSS.TXT'] = bytes(range(32, 127)) * 60
t3.FS[':SYSTEM.DISK:WEB'].append(('GROSS.TXT', 0x04))
r = get(b'/gross.txt')
check(r is not None and r.endswith(bytes(range(32, 127)) * 60) and b'Content-Length: 5700' in r, 'Datei in Stuecken (5700 Bytes)')
r = get(b'/status')
check(r is not None and b'Marinetti' in r, 'Statusseite nennt Marinetti')
render(cpu, 'twsm_a.png', 3)
key(ord('s'))
check(w6('WVON') == 0 and w6('WVMR') == 0 and not mari.conns, 'angehalten: abgemeldet (%r)' % (mari.conns,))
print('ALLES OK' if ok else 'FEHLER')
