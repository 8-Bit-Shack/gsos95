# 2.2.2: GS Messenger - Dateien senden und empfangen (CTCP GSFILE)
exec(open('tw1.py').read().split("# 1) Schnellstart")[0])
X10 = 0x370000
def v10(n): return cpu.rd16(X10 + lbl[n])
net.dns['irc.libera.chat'] = '10.1.1.30'
IN = []
ST = {'nick': b''}
def irc(d):
    if d is None: return b''
    IN.append(d); out = b''
    for ln in d.split(b'\r\n'):
        if ln.startswith(b'CAP REQ'): out += b':srv CAP * ACK :away-notify\r\n'
        if ln.startswith(b'NICK '): ST['nick'] = ln[5:]
        if ln.startswith(b'USER'): out += b':srv 001 ' + ST['nick'] + b' :Willkommen\r\n'
        if ln.startswith(b'JOIN #gsos95'):
            n = ST['nick']
            out += (b':' + n + b'!u@h JOIN :#gsos95\r\n:srv 353 ' + n + b' = #gsos95 :@Daniel Anna ' + n + b'\r\n'
                    b':srv 366 ' + n + b' #gsos95 :End\r\n')
        if ln.startswith(b'WHO #gsos95'):
            n = ST['nick']
            out += (b':srv 352 ' + n + b' #gsos95 d host srv Daniel H@ :0 GS Messenger\r\n'
                    b':srv 352 ' + n + b' #gsos95 a host srv Anna G :0 Anna Irc\r\n:srv 315 ' + n + b' #gsos95 :End\r\n')
    return out
net.pages[('10.1.1.30', 6667, '*')] = irc
import os
SK = 0 if os.environ.get('S2FAIL') else 2
if os.environ.get('S2FAIL'):                  # wie GSSquared: Socket 2 verbindet nie
    o_cmd = chip.cmd
    def cmd(i, c):
        o_cmd(i, c)
        if i == 2 and c == 0x04: chip.sock[2]['st'] = 0x00
    chip.cmd = cmd
def idle(n=12):
    for i in range(n): run(cpu, 200_000); settle()
# Start > Programme > Internet > GS Messenger (letzter Eintrag)
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
for i in range(10): key(0x0A)
key(0x0D); idle(4)
check(w('WIN') == 65, 'Messenger offen (WIN %d)' % w('WIN'))
render(cpu, '/tmp/msn0.png', 3)
for c in b'\x08\x08\x08\x08\x08\x08\x08Marc': key(c)
key(0x0D); idle(20)
sent = b''.join(IN)
print(sent)
check(b'CAP REQ :away-notify' in sent and b'NICK Marc' in sent and b'CAP END' in sent and b'JOIN #gsos95' in sent, 'Anmeldung: CAP, NICK, USER, CAP END, JOIN')
check(v10('MSON') == 2 and v10('MSREG') == 1, 'angemeldet')
if os.environ.get('S2FAIL'):
    check(chip.sock[0]['srv'] == ('10.1.1.30', 6667) and v10('MSSOCK') == 0, 'Rueckfall auf Socket 0')
else:
    check(chip.sock[2]['srv'] == ('10.1.1.30', 6667), 'eigene Verbindung auf Socket 2')
check(v10('MSNC') == 2, 'zwei Kontakte (%d)' % v10('MSNC'))
f = [v10('MSCF'), cpu.rd16(X10 + lbl['MSCF'] + 2)]
check(f[0] & 9 == 9 and f[1] & 7 == 5, 'Daniel online + GS Messenger, Anna abwesend (%s)' % f)
render(cpu, '/tmp/msn1.png', 3)
import base64, t3
chip.put(SK, b':Daniel!d@h PRIVMSG Marc :Hallo\r\n'); idle(10)
check(w('WIN') == 66, 'Gespraech offen')
DATA = bytes((i * 7 + 3) & 0xFF for i in range(1000))
root = next(k for k in t3.FS if k.upper() == ':SYSTEM.DISK')
t3.FS[root].insert(0, ('AAA.TEST', 0x06)); t3.FILES[(root + ':AAA.TEST').upper()] = DATA
t3.AUX['AAA.TEST'] = 0x2000
def topxy():
    n = w('NWIN') - 1; a = ADDR + lbl['wrecs'] + n * 298
    return cpu.rd16(a + 2), cpu.rd16(a + 4)
rx, ry = topxy()
by = ry + 30 + 80 + 35 + 5
IN.clear()
click(rx + 104 + 20, by); idle(3)                     # Datei...
check(v10('GFST') == 1, 'Datei-Knopf oeffnet die Liste (%d Eintraege)' % v10('GFLN'))
render(cpu, '/tmp/mft_list.png', 3)
names = []
for i in range(v10('GFLN')):
    a = X10 + lbl['GFL'] + i * 24; names.append(bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]]))
print('Liste', names[:10])
k = names.index(b'AAA.TEST')
for i in range(k): key(0x0A)
key(0x0D); idle(4)
out = b''.join(IN); print('OUT', out.replace(b'\x00', b'')[:400])
check(b'PRIVMSG Daniel :\x01GSFILE O 1000 0006 2000 AAA.TEST\x01' in out, 'Angebot gesendet')
check(v10('GFST') == 2, 'wartet auf Annahme')
IN.clear()
import collections
HIST = collections.deque(maxlen=60)
_o = cpu.step
def _st():
    HIST.append(((cpu.PBR << 16) | cpu.PC, cpu.A, cpu.X, cpu.S))
    try: return _o()
    except Exception:
        for h in HIST: print('%06X A=%04X X=%04X S=%04X' % h)
        raise
cpu.step = _st
chip.put(SK, b':Daniel!d@h PRIVMSG Marc :\x01GSFILE A\x01\r\n'); idle(4)
check(v10('GFST') == 3, 'angenommen: sendet')
render(cpu, '/tmp/mft_send.png', 3)
for i in range(80):
    idle(2)
    if v10('GFST') == 0: break
out = b''.join(IN)
blocks = [ln.split(b'GSFILE B ')[1].rstrip(b'\x01') for ln in out.split(b'\r\n') if b'GSFILE B ' in ln]
got = b''.join(base64.b64decode(b) for b in blocks)
print('Bloecke', len(blocks), 'Bytes', len(got))
check(got == DATA, 'Daten kommen richtig an (%d Zeilen)' % len(blocks))
endl = [ln for ln in out.split(b'\r\n') if b'GSFILE E ' in ln]
check(endl and endl[0].split(b'GSFILE E ')[1].rstrip(b'\x01') == b'%04X' % (sum(DATA) & 0xFFFF), 'Ende mit Pruefsumme')
check(v10('GFST') == 0, 'fertig')
# Empfangen
RX = bytes((i * 13 + 1) & 0xFF for i in range(500))
IN.clear()
chip.put(SK, b':Daniel!d@h PRIVMSG Marc :\x01GSFILE O 500 00C1 0000 BILD\x01\r\n'); idle(6)
check(v10('GFST') == 4, 'Angebot erhalten: Frage')
render(cpu, '/tmp/mft_ask.png', 3)
key(0x0D); idle(4)
out = b''.join(IN)
check(b'GSFILE A' in out and v10('GFST') == 5, 'angenommen')
for i in range(0, 500, 192):
    chip.put(SK, b':Daniel!d@h PRIVMSG Marc :\x01GSFILE B ' + base64.b64encode(RX[i:i + 192]) + b'\x01\r\n'); idle(2)
chip.put(SK, b':Daniel!d@h PRIVMSG Marc :\x01GSFILE E %04X\x01\r\n' % (sum(RX) & 0xFFFF)); idle(6)
f = {k: v for k, v in t3.FILES.items() if 'EMPFANGEN' in k.upper()}
print('Empfangen', {k: len(v) for k, v in f.items()})
check(any(v == RX for v in f.values()), 'Datei in *:EMPFANGEN gespeichert, Inhalt gleich')
check(v10('GFST') == 0, 'Empfang fertig')
render(cpu, '/tmp/mft_done.png', 3)
# Ablehnen
IN.clear()
chip.put(SK, b':Daniel!d@h PRIVMSG Marc :\x01GSFILE O 10 0004 0000 X\x01\r\n'); idle(6)
key(ord('n')); idle(3)
check(b'GSFILE D' in b''.join(IN) and v10('GFST') == 0, 'abgelehnt')
print('ALLES OK' if ok else 'FEHLER')
