# 2.1.67: Netzwerkumgebung: UDP-Rundsendung, Antworten, TCP-Anfrage, Chat aus der Liste
exec(open('tw1.py').read().split("# 1) Schnellstart")[0])
from w5100sim import udp_in
X6 = 0x330000
def w6(n): return cpu.rd16(X6 + lbl[n])
def pstr(n): a = X6 + lbl[n]; return bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]])
def hosts():
    out = {}
    for i in range(12):
        a = X6 + lbl['NBT'] + i * 24
        if cpu.rd16(a + 22):
            ip = '.'.join(str(x) for x in cpu.mem[a:a + 4])
            out[ip] = (bytes(cpu.mem[a + 5:a + 5 + cpu.mem[a + 4]]).decode(), cpu.rd16(a + 20), cpu.rd16(a + 22))
    return out
def dclick(h, v):
    cpu.events += [(0, h, v, 0)]; settle()
    cpu.events += [(1, h, v, 0), (2, h, v, 0)]; settle()
    cpu.events += [(1, h, v, 0), (2, h, v, 0)]; settle(); settle()
def idle(n=4):
    for _ in range(n): settle(); cpu.events.append((0, 200, 150, 0)); settle()
def wait_ticks(t):
    cpu.tickofs = getattr(cpu, "tickofs", 0) + t; idle(2)
net.peers = {'10.0.2.20': b'GSOS95-HIER\rAnna\rCW\r'}
cleo = []
def cleo_srv(data):
    if data: cleo.append(data); return b'GSOS95-HIER\rCleo\rC\r'
    return None
net.pages[('10.0.2.40', 6502, '*')] = cleo_srv
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
for i in range(9): key(0x0A)
key(0x0D)
idle()
check(w('WIN') == 45, 'Netzwerkumgebung offen (%d)' % w('WIN'))
check(w6('CHON') == 1 and chip.sock[3]['st'] == 0x14, 'Chat-Empfang an (sichtbar)')
nb = [x for x in net.log if x[0] == 'nb']
print(nb)
check(nb and nb[0][1] == '255.255.255.255' and nb[0][2].startswith(b'GSOS95-WER\rIIgs\rC'), 'Rundsendung WER')
check(chip.sock[1]['st'] == 0x22 and chip.be(0x0504) == 6502, 'Socket 1 UDP auf 6502')
idle(); wait_ticks(200); idle()
h = hosts(); print(h)
check(h.get('10.0.2.20') == ('Anna', 3, 1), 'Anna gefunden (Chat + Webserver)')
check(w6('NBWT') == 0 and w6('NBMSG') == 2, 'Suche beendet')
render(cpu, 'tnetz_a.png', 3)
# Anfrage von Ben per UDP: Antwort an Ben, Ben in der Liste
n0 = len(net.log)
udp_in(chip, 1, '10.0.2.30', 6502, b'GSOS95-WER\rBen\rC\r')
idle()
rep = [x for x in net.log[n0:] if x[0] == 'nb']
print(rep)
check(rep and rep[0][1] == '10.0.2.30' and rep[0][2].startswith(b'GSOS95-HIER\rIIgs\rC'), 'Antwort HIER an Ben')
check(hosts().get('10.0.2.30') == ('Ben', 1, 1), 'Ben eingetragen')
# Adresse eintragen: TCP-Anfrage an Cleo
for c in '10.0.2.40': key(ord(c))
key(0x0D); idle()
print(cleo, hosts())
check(cleo and cleo[0].startswith(b'GSOS95-WER\rIIgs\r'), 'TCP-Anfrage an Cleo')
check(hosts().get('10.0.2.40') == ('Cleo', 1, 1), 'Cleo eingetragen')
# TCP-Anfrage an uns (Socket 3): Antwort, Dora eingetragen
chip.client(3, b'GSOS95-WER\rDora\rC\r', ip='10.0.2.50'); idle()
print(net.served[-1:])
check(net.served and net.served[-1].startswith(b'GSOS95-HIER\rIIgs\rC'), 'TCP-Antwort HIER')
check(hosts().get('10.0.2.50') == ('Dora', 1, 1), 'Dora eingetragen')
check(chip.sock[3]['st'] == 0x14, 'Socket 3 lauscht wieder')
# Chat-Nachricht traegt Absender ein
chip.client(3, b'GSOS95-CHAT\r10.0.2.60\rEmil\rHallo\r', ip='10.0.2.60'); idle()
check(hosts().get('10.0.2.60', ('',))[0] == 'Emil', 'Chat-Absender eingetragen')
key(0x1B); idle()       # Chat-Fenster (kam nach vorn) schliessen
while w('WIN') != 45 and w('NWIN') > 0:
    key(0x1B); idle()
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
for i in range(9): key(0x0A)
key(0x0D); idle(); wait_ticks(200); idle()
render(cpu, 'tnetz_b.png', 3)
# Anna anklicken (Platz 1: zweite Spalte), Doppelklick -> Chat
slots = [cpu.rd16(X6 + lbl['NBMAP'] + 2 * k) for k in range(13)]
print('map', slots)
a_ix = [k for k in range(12) if cpu.rd16(X6 + lbl['NBT'] + k * 24) == 0x000A and cpu.mem[X6 + lbl['NBT'] + k * 24 + 3] == 20][0]
pos = slots.index(a_ix + 1)
wx = cpu.rd16(0x030400 + lbl['WINX']) if 'WINX' in lbl else None
print('pos', pos)
check(pos >= 1, 'Anna hat einen Platz')
check(hosts()['10.0.2.40'][2] == 1 and hosts()['10.0.2.30'][2] == 2, 'Cleo per TCP erreichbar, Ben nicht')
dclick(130, 58); idle()
check(w('WIN') == 44 and pstr('CHTO_') == b'10.0.2.20', 'Doppelklick auf Anna: Chat an 10.0.2.20 (%r)' % pstr('CHTO_'))
print('ALLES OK' if ok else 'FEHLER')
