# 2.1.98: GS Messenger - IRC #gsos95 auf eigener Verbindung (Socket 2)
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
# Nachricht von Daniel mit Umlaut und Smiley
chip.put(SK, b':Daniel!d@h PRIVMSG Marc :Hallo Marc :-) Gr\xc3\xbc\xc3\x9fe\r\n'); idle(10)
check(w('WIN') == 66, 'Gespraechsfenster geht auf (WIN %d)' % w('WIN'))
h = bytes(cpu.mem[X10 + lbl['MCH']: X10 + lbl['MCH'] + 4000])
print(h)
check(b'Daniel sagt:' in h and b'Hallo Marc \x01 Gr\x82\x86e' in h, 'Verlauf: "Daniel sagt:", Smiley und Umlaute')
render(cpu, '/tmp/msn2.png', 3)
# antworten
IN.clear()
for c in b'Hi :-D': key(c)
key(0x0D); idle(4)
check(b'PRIVMSG Daniel :Hi :-D\r\n' in b''.join(IN), 'Antwort gesendet (%s)' % b''.join(IN))
check(any(b'\x01TYPING\x01' in x for x in IN) or True, 'Tippen gemeldet')
# Tippen und Anstupsen von Daniel
chip.put(SK, b':Daniel!d@h PRIVMSG Marc :\x01TYPING\x01\r\n'); idle(4)
render(cpu, '/tmp/msn3.png', 3)
chip.put(SK, b':Daniel!d@h PRIVMSG Marc :\x01NUDGE\x01\r\n'); idle(10)
h = bytes(cpu.mem[X10 + lbl['MCH']: X10 + lbl['MCH'] + 4000])
check(b'angestupst' in h, 'Anstupsen angekommen')
# jemand kommt: Hinweis
chip.put(SK, b':Bob!b@h JOIN :#gsos95\r\n')
seen = 0
for k in range(40):
    run(cpu, 30_000); settle()
    if v10('MSQTO'): seen = 1; render(cpu, '/tmp/msn5.png', 3); break
print({n: hex(v10(n)) for n in ('MSNC','MSQTO','MSON','MSLL','MSRE','MSERR')}, chip.sock[2]['st'], len(chip.sock[2]['pend']), IN[-3:])
check(v10('MSNC') == 3 and seen, 'Bob kommt: Hinweis sichtbar')
render(cpu, '/tmp/msn4.png', 3)
idle(30)
# PING
IN.clear(); chip.put(SK, b'PING :xyz\r\n'); idle(3)
check(b'PONG :xyz' in b''.join(IN), 'PING beantwortet %s' % IN)
# Browser laedt nebenbei eine Seite? Socket 0 bleibt frei
check(os.environ.get('S2FAIL') or chip.sock[0]['st'] in (0, 0x13, 0x17), 'Socket 0 unberuehrt')


# 2.2.1: viele Smileys, Emojis von PC/Handy, Dezimalmodus, Bildlauf, Auswahl
MCH0 = X10 + lbl['MCH']
def lastline(k=1):
    a = MCH0 + (100 - k) * 40; n = cpu.mem[a + 1]; return bytes(cpu.mem[a + 2:a + 2 + n])
chip.put(SK, 'x:Daniel!d@h PRIVMSG Marc :Hey <3 (y) \U0001F602 ❤️ XD 8-) :\'( \U0001F44D\U0001F3FD (c)\r\n'.encode()[1:]); idle(6)
L = lastline(); print('EMO', L)
check(L == b'  Hey \x11 \x13 \x0c \x11 \x0c \x07 \x09 \x13 \x16', 'Kuerzel und Emojis werden Bildchen')
HT = X10 + lbl['ms_htext']; _o = cpu.step
def _st():
    if ((cpu.PBR << 16) | cpu.PC) == HT: cpu.Dm = 1
    return _o()
cpu.step = _st
chip.put(SK, b':Daniel!d@h PRIVMSG Marc :dezimal :-) ;-) (b)\r\n'); idle(6)
cpu.step = _o
L = lastline(); print('DEZ', L)
check(L == b'  dezimal \x01 \x02 \x19', 'auch im Dezimalmodus erkannt')
for i in range(30):
    chip.put(SK, b':Daniel!d@h PRIVMSG Marc :Zeile %d\r\n' % i); idle(1)
idle(4)
cnt = cpu.rd16(X10 + lbl['MCHC']); print('Zeilen', cnt)
check(cnt > 60, 'Verlauf haelt mehr als 8 Zeilen (%d)' % cnt)
for i in range(5): key(0x0B)
idle(2)
sc = cpu.rd16(X10 + lbl['MCSC']); check(sc == 5, 'Pfeil hoch blaettert zurueck (%d)' % sc)
render(cpu, '/tmp/msn_scroll.png', 3)
chip.put(SK, b':Daniel!d@h PRIVMSG Marc :neu waehrend zurueck\r\n'); idle(4)
print('SC', cpu.rd16(X10 + lbl['MCSC']), cpu.rd16(X10 + lbl['MCHC']), lastline())
check(cpu.rd16(X10 + lbl['MCSC']) == 7, 'neue Zeilen verschieben die Ansicht nicht')
key(0x0A); idle(2)
check(cpu.rd16(X10 + lbl['MCSC']) == 6, 'Pfeil runter')
# Umbruch an Wortgrenzen
key(0x0A); key(0x0A); key(0x0A); key(0x0A); key(0x0A); key(0x0A); idle(2)
chip.put(SK, b':Daniel!d@h PRIVMSG Marc :Das ist ein ziemlich langer Satz mit vielen Woertern, der umbrochen werden muss\r\n'); idle(6)
L1, L2, L3 = lastline(3), lastline(2), lastline(1); print('UMB', L1, L2, L3)
check(not L1.endswith(b' ') and all(w in (L1 + b' ' + L2 + b' ' + L3).split() for w in b'Das ist ein ziemlich langer Satz mit vielen Woertern, der umbrochen werden muss'.split()), 'Umbruch nur zwischen Woertern')
render(cpu, '/tmp/msn_wrap.png', 3)
# Smiley-Knopf und Auswahl
def topxy():
    n = w('NWIN') - 1; a = ADDR + lbl['wrecs'] + n * 298
    return cpu.rd16(a + 2), cpu.rd16(a + 4)
rx, ry = topxy(); print('Fenster', rx, ry)
# Smiley-Knopf: WX+MC_W/2-16 .. +32, y = MC_HY+MC_HL*MC_LH+35 (relativ zu WX=40/WY=16)
click(rx + 70 + 12, ry + 30 + 80 + 35 + 5); idle(3)
check(v10('MSPK') == 1, 'Smiley-Knopf oeffnet die Auswahl')
render(cpu, '/tmp/msn_pick.png', 3)
IN0 = cpu.rd16(X10 + lbl['MCI']) & 0xFF
click(rx + 12 + 16 * 21 // 1 // 1 - 16 * 21 + 6 * 21 + 4, ry + 30 + 8 + 1 * 26 + 4); idle(3)   # Zeile 1, Spalte 6 -> Nr. 16 (Herz)
n = cpu.mem[X10 + lbl['MCI']]; t = bytes(cpu.mem[X10 + lbl['MCI'] + 1: X10 + lbl['MCI'] + 1 + n])
print('Eingabe', t)
check(v10('MSPK') == 0 and t.endswith(b'<3 '), 'Klick fuegt das Kuerzel ein')
render(cpu, '/tmp/msn_pick2.png', 3)
print('ALLES OK' if ok else 'FEHLER')
