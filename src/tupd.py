# 2.1.76: Update ueber die Ordnerfreigabe eines Update-Servers
exec(open('tw1.py').read().split("# 1) Schnellstart")[0])
X6 = 0x330000
def w6(n): return cpu.rd16(X6 + lbl[n])
def idle(n=4):
    for _ in range(n): settle(); cpu.events.append((0, 200, 150, 0)); settle()
t3.FS[':SYSTEM.DISK:SYSTEM'].append(('GSOS95', 0xB3))
t3.FILES[':SYSTEM.DISK:SYSTEM:GSOS95'] = b'ALT' * 10
neu = bytes(range(256)) * 8
def lst(build):
    return (b'HTTP/1.0 200 OK\r\nContent-Type: text/plain\r\n\r\nGSOS95-LISTE\n'
            b'FB30000%08X GSOS95\nF04000000000000 BUILD %s\n' % (len(neu), build))
net.pages[('10.0.2.30', 80, '/?gs95')] = lst(b'99.0.1')
net.pages[('10.0.2.30', 80, '/GSOS95')] = b'HTTP/1.0 200 OK\r\nContent-Length: %d\r\n\r\n' % len(neu) + neu
net.peers = {'10.0.2.30': b'GSOS95-HIER\rUpdate-Server\rW\r'}
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
for i in range(9): key(0x0A)
key(0x0D); idle(); cpu.tickofs = 300; idle(3)
dx, dy = [(v ^ 0x8000) - 0x8000 for v in (cpu.rd16(cpu.D + 8), cpu.rd16(cpu.D + 10))]
click(dx + 40 + 10 + 60 + 25, dy + 16 + 32 + 10)
click(dx + 40 + 130 + 20, dy + 16 + 16 + 5)                 # Knopf Ordner
idle()
check(w('WIN') == 47 and w6('FRCNT') == 2, 'Freigabe des Update-Servers (%d Eintraege)' % w6('FRCNT'))
check(w6('FRUP') == 1 and w6('FRMSG') == 6, 'neuer Build erkannt (FRUP %d, FRMSG %d)' % (w6('FRUP'), w6('FRMSG')))
a = X6 + lbl['FRUPV']; print(bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]]))
render(cpu, 'tupd_a.png', 3)
a = ADDR + lbl['wrecs'] + (w('NWIN') - 1) * 298          # Lage der Freigabe
wx, wy = cpu.rd16(a + 2), cpu.rd16(a + 4)
print('Fenster', wx, wy)
dx, dy = [(v ^ 0x8000) - 0x8000 for v in (cpu.rd16(cpu.D + 8), cpu.rd16(cpu.D + 10))]
click(dx + wx + 6 + 164 + 20, dy + wy + 136 + 5)          # Knopf Update
idle()
print(sorted(k for k in t3.FILES if 'GSOS95' in k.upper()), 'FRMSG', w6('FRMSG'), 'FRT2', hex(w6('FRT2')), [e for e in t3.FS[':SYSTEM.DISK:SYSTEM'] if 'GSOS' in e[0]])
check(t3.FILES.get(':SYSTEM.DISK:SYSTEM:GSOS95') == neu, 'neues Programm in SYSTEM:GSOS95')
check(t3.FILES.get(':SYSTEM.DISK:SYSTEM:GSOS95.ALT') == b'ALT' * 10, 'altes als GSOS95.ALT')
check(w6('FRMSG') == 7 and w6('FRUP') == 0, 'Meldung: installiert, neu starten')
render(cpu, 'tupd_b.png', 3)
# gleicher oder aelterer Build: kein Update
key(0x1B); idle()
net.pages[('10.0.2.30', 80, '/?gs95')] = lst(open('BUILD').read().strip().encode())
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
for i in range(9): key(0x0A)
key(0x0D); idle(); cpu.tickofs += 300; idle(3)
click(dx + 40 + 10 + 60 + 25, dy + 16 + 32 + 10)
click(dx + 40 + 130 + 20, dy + 16 + 16 + 5)
idle()
check(w('WIN') == 47 and w6('FRUP') == 0 and w6('FRMSG') == 0, 'gleicher Build: kein Update-Knopf')
print('ALLES OK' if ok else 'FEHLER')
