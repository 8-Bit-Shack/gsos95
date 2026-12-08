# 2.1.67: Ordnerfreigabe: Rohliste des Webservers, Freigabe-Fenster, Kopieren mit Typ
exec(open('tw1.py').read().split("# 1) Schnellstart")[0])
X6 = 0x330000
def w6(n): return cpu.rd16(X6 + lbl[n])
def idle(n=4):
    for _ in range(n): settle(); cpu.events.append((0, 200, 150, 0)); settle()
def get(path):
    n = len(net.served)
    chip.client(2, b'GET ' + path + b' HTTP/1.0\r\nHost: iigs\r\n\r\n')
    idle()
    return net.served[n] if len(net.served) > n else b''
# Webserver: Rohliste
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
for i in range(7): key(0x0A)
key(0x0D)
key(ord('s'))
check(w6('WVON') == 1, 'Webserver laeuft')
t3.FILES[':SYSTEM.DISK:WEB:LIESMICH'] = b'Hallo'
t3.FS[':SYSTEM.DISK:WEB'].append(('LIESMICH', 0x04))
t3.FILES[':SYSTEM.DISK:WEB:BILD'] = bytes(32768)
t3.FS[':SYSTEM.DISK:WEB'].append(('BILD', 0xC1)); t3.AUX['BILD'] = 0x0002
t3.FS[':SYSTEM.DISK:WEB'].append(('SPIELE', 0x0F)); t3.FS[':SYSTEM.DISK:WEB:SPIELE'] = []
r = get(b'/?gs95'); print(r)
check(r.startswith(b'HTTP/1.0 200') and b'text/plain' in r, 'Liste als Text')
body = r.split(b'\r\n\r\n', 1)[1]
check(body.startswith(b'GSOS95-LISTE\n'), 'Kennung')
check(b'F04000000000005 LIESMICH\n' in body and b'FC1000200008000 BILD\n' in body and b'D0F000000000000 SPIELE\n' in body, 'Eintraege mit Typ, Zusatztyp, Laenge')
r2 = get(b'/'); check(b'<a href' in r2 or b'<html' in r2.lower(), 'ohne ?gs95 weiter HTML')
key(ord('s')); key(0x1B); idle()
# Freigabe eines anderen IIgs
peer = b'HTTP/1.0 200 OK\r\nContent-Type: text/plain\r\n\r\nGSOS95-LISTE\nD0F000000000000 SPIELE\nF62000000000400 PROG\nFC1000200008000 BILD\n'
sub = b'HTTP/1.0 200 OK\r\n\r\nGSOS95-LISTE\nF04000000000003 TEXT\n'
prog = bytes(range(256)) * 4
net.pages[('10.0.2.20', 80, '/?gs95')] = peer
net.pages[('10.0.2.20', 80, '/SPIELE/?gs95')] = sub
net.pages[('10.0.2.20', 80, '/PROG')] = b'HTTP/1.0 200 OK\r\nContent-Length: 1024\r\n\r\n' + prog
net.peers = {'10.0.2.20': b'GSOS95-HIER\rAnna\rCW\r'}
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
for i in range(9): key(0x0A)
key(0x0D); idle(); cpu.tickofs = 300; idle(3)
dx, dy = [(v ^ 0x8000) - 0x8000 for v in (cpu.rd16(cpu.D + 8), cpu.rd16(cpu.D + 10))]
click(dx + 40 + 10 + 60 + 25, dy + 16 + 32 + 10)
click(dx + 40 + 130 + 20, dy + 16 + 16 + 5)                 # Knopf Ordner
idle()
check(w('WIN') == 47, 'Freigabe-Fenster (%d)' % w('WIN'))
check(w6('FRCNT') == 3 and w6('FRMSG') == 0, 'drei Eintraege (%d, %d)' % (w6('FRCNT'), w6('FRMSG')))
def ent(i):
    a = X6 + lbl['FRE'] + i * 24
    return chr(cpu.mem[a]), cpu.mem[a + 1], cpu.rd16(a + 2), cpu.rd16(a + 4) | cpu.rd16(a + 6) << 16, bytes(cpu.mem[a + 9:a + 9 + cpu.mem[a + 8]])
print([ent(i) for i in range(3)])
check(ent(1) == ('F', 0x62, 0, 0x400, b'PROG') and ent(2) == ('F', 0xC1, 2, 0x8000, b'BILD'), 'Eintraege gelesen')
render(cpu, 'tfr_a.png', 3)
# PROG kopieren: Pfeil runter, Return
key(0x0A); key(0x0D); idle()
f = t3.FILES.get(':SYSTEM.DISK:DOWNLOADS:PROG')
check(f == prog, 'PROG kopiert (%s)' % (len(f) if f else None))
e = [x for x in t3.FS.get(':SYSTEM.DISK:Downloads', t3.FS.get(':SYSTEM.DISK:DOWNLOADS', [])) if x[0].upper() == 'PROG']
check(e and e[0][1] == 0x62, 'Typ $62 erhalten')
check(w6('FRMSG') == 4, 'Meldung fertig')
render(cpu, 'tfr_b.png', 3)
# in den Ordner SPIELE (Pfeil hoch zweimal, Return), zurueck mit Ruecktaste
key(0x0B); key(0x0D); idle()
check(w6('FRCNT') == 1 and w6('FRPL') == 7, 'Ordner SPIELE geoeffnet')
key(0x08); idle()
check(w6('FRCNT') == 3 and w6('FRPL') == 0, 'zurueck nach oben')
print('ALLES OK' if ok else 'FEHLER')
