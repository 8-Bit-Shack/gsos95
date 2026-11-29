# Telnet und IRC
exec(open('tw1.py').read().split("# 1) Schnellstart")[0])
net.dns['bbs.example'] = '10.1.1.20'
net.dns['irc.example'] = '10.1.1.21'
TIN = []
def bbs(d):
    if d is None: return b'\xff\xfb\x01\xff\xfb\x03Willkommen in der Mailbox\r\nlogin: '
    TIN.append(d)
    if d.endswith(b'\r\n'): return b'Hallo ' + d[:-2] + b'!\r\n> '
    return b''
IIN = []
NK = [b'']
def irc(d):
    if d is None: return b''
    IIN.append(d); out = b''
    for ln in d.split(b'\r\n'):
        if ln.startswith(b'NICK') and not NK[0]:
            NK[0] = b'x'; out += b':srv 433 * ' + ln[5:] + b' :Nickname is already in use\r\n'
        elif ln.startswith(b'NICK'): NK[0] = ln[5:]
        if ln.startswith(b'USER'): out += b':srv 001 nick :Willkommen im Netz\r\n'
        if ln.startswith(b'WHO'):
            out += b':op!o@h NICK :opa\r\n:op!o@h KICK #apple2 me :raus\r\n:zed!z@h JOIN :#apple2\r\n:srv 353 x = #apple2 :+Anna\r\n'
        if ln.startswith(b'JOIN #apple2'):
            n = NK[0]
            out += (b':me!u@h JOIN :#apple2\r\n:bob!b@h PRIVMSG #apple2 :Hallo IIgs\r\nPING :abc\r\n'
                    b':srv 353 ' + n + b' = #apple2 :bob @op ' + n + b'\r\n:srv 366 ' + n + b' #apple2 :End of /NAMES list.\r\n'
                    b':bob!b@h PRIVMSG #apple2 :\x01ACTION winkt\x01\r\n'
                    b':bob!b@h PRIVMSG #apple2 :\x02fett\x02 \x0304,01rot\x03 normal\r\n'
                    b':bob!b@h PRIVMSG #apple2 :Gr\xc3\xbc\xc3\x9fe\r\n'
                    b':bob!b@h PRIVMSG ' + n + b' :geheim\r\n'
                    b':bob!b@h PRIVMSG ' + n + b' :\x01VERSION\x01\r\n'
                    b':bob!b@h PRIVMSG #retro :anderswo\r\n'
                    b':bob!b@h PRIVMSG #apple2 :hallo ' + n.lower() + b' wie gehts\r\n'
                    b':bob!b@h PART #apple2 :tschuess\r\n:carl!c@h QUIT :weg\r\n'
                    b':srv NOTICE ' + n + b' :Server-Hinweis\r\n')
    return out
net.pages[('10.1.1.20', 23, '*')] = bbs
net.pages[('10.1.1.21', 6667, '*')] = irc
def idle(n=12):
    for i in range(n): settle()
click(101, 193)
typ('telnet://bbs.example'); key(0x0D)
idle()
check(w('TNON') == 1 and w('VTON') == 1, 'Telnet verbunden (Vollbild-Terminal)')
imb = w('IMBK') << 16
row0 = bytes(cpu.mem[imb + 2 * i] for i in range(80)).decode('cp437')
row1 = ''.join(bytes(cpu.mem[imb + 160 * r + 2 * i] for i in range(80)).decode('cp437') for r in (1, 2, 3))
print(repr(row0), repr(row1))
check('Willkommen in der Mailbox' in row0 + row1, 'Begruessung im Terminal')
for ch in 'gast': key(ord(ch))
key(0x0D)
idle(4)
print(TIN)
check(b''.join(TIN).startswith(b'\xff\xfd\x01\xff\xfd\x03') or b'\xff\xfd\x01' in b''.join(TIN), 'Telnet-Antworten DO ECHO/SGA')
check(b''.join(TIN).endswith(b'gast\r\x00'), 'Tasten einzeln gesendet, Return als CR NUL')
key(0x1B, 0x0100); idle(4)
check(w('VTON') == 0 and w('TNON') == 0, 'Apfel-Esc beendet Telnet')
render(cpu, 'tw10a.png', 3)
click(101, 193)
typ('irc://irc.example/apple2'); key(0x0D)
idle(30)
print(IIN)
A = b''.join(IIN)
check(b'NICK GS95' in A and b'USER gsos95' in A, 'NICK/USER')
check(b'JOIN #apple2\r\n' in A, 'JOIN nach 001')
check(b'PONG :abc\r\n' in A, 'PONG')
L = lines(); print(L)
T = '\n'.join(L)
import re
nick = NK[0].decode()
check(re.search(r'\[\d\d:\d\d\] <bob> Hallo IIgs', T), 'Nachricht mit Uhrzeit')
check(any('* me hat #apple2 betreten' in l for l in L), 'JOIN-Zeile')
check(b'NICK GS95' in A and NK[0].endswith(b'_') and (b'NICK ' + NK[0] + b'\r\n') in A, '433: anderer Spitzname (%s)' % nick)
check(any('* Im Kanal: bob @op ' + nick in l for l in L) and not any('End of /NAMES' in l for l in L), 'Namen im Kanal, Ende still')
check(any('* bob winkt' in l for l in L), 'CTCP ACTION')
check(any('<bob> fett rot normal' in l for l in L), 'mIRC-Farben und fett')
check(any('<bob> Grüße' in l for l in L), 'UTF-8 Umlaute')
check(any('*bob* geheim' in l for l in L), 'private Nachricht')
check(b'NOTICE bob :\x01VERSION GS/OS95' in b''.join(IIN) and any('* CTCP VERSION von bob' in l for l in L), 'CTCP VERSION beantwortet')
check(any('<bob:#retro> anderswo' in l for l in L), 'anderer Kanal')
check(any('* bob hat #apple2 verlassen (tschuess)' in l for l in L) and any('* carl ist gegangen (weg)' in l for l in L), 'PART und QUIT')
check(any('-srv- Server-Hinweis' in l for l in L), 'NOTICE')
b = bank(); te = w('TXTEND'); raw = bytes(cpu.mem[b + 0x8000:b + te])
i = raw.find(b'wie gehts'); j = raw.rfind(b'\n', 0, i)
check(b'\x11' in raw[j:i] and b'\x10' in raw[i:i + 12], 'eigener Name: Zeile fett')
check(b'\x11fett\x10' in raw, 'mIRC fett')
def nlist():
    b = bank(); n = w('NLN'); r = []
    for i in range(n):
        a = b + 0xA000 + 16 * i; r.append(bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]]).decode('latin-1'))
    return r
NL = nlist(); print(NL)
check(NL == ['@op', nick, 'me'], 'Teilnehmerliste aus 353/JOIN/PART/QUIT')
typ('/leute'); key(0x0D); idle(4)
check(w('WIN') == 21 and w('NWIN') >= 2, '/leute oeffnet das Fenster, Eingabe bleibt im Browser'); render(cpu, 'tw10n.png', 3)
typ('/who'); key(0x0D); idle(6)
NL = nlist(); print(NL)
check(NL == ['@opa', '+Anna', nick, 'zed'], 'NICK behaelt @, KICK, JOIN, Stimme sortiert')
L = lines(); print(L[-6:])
check(any('* op heißt jetzt opa' in l for l in L) and '* op hat me aus #apple2 geworfen (raus)' in ' '.join(x.strip() for x in L), 'NICK/KICK-Zeilen')
render(cpu, 'tw10c.png', 3)
typ('hi there'); key(0x0D); idle(4)
typ('/msg bob yo'); key(0x0D); idle(4)
typ('/me tanzt'); key(0x0D); idle(4)
typ('/join x2'); key(0x0D); idle(12)
typ('hallo'); key(0x0D); idle(4)
typ('/part'); key(0x0D); idle(4)
typ('/query bob'); key(0x0D); idle(4)
typ('psst'); key(0x0D); idle(4)
typ('/topic #x2 :neu'); key(0x0D); idle(4)
A = b''.join(IIN); print(A[-200:])
check(b'PRIVMSG #apple2 :hi there\r\n' in A, 'Text an den Kanal')
check(b'PRIVMSG bob :yo\r\n' in A, '/msg')
check(b'PRIVMSG #apple2 :\x01ACTION tanzt\x01\r\n' in A, '/me')
check(b'JOIN #x2\r\n' in A and b'PRIVMSG #x2 :hallo\r\n' in A, '/join wechselt den Kanal')
check(b'PART #x2\r\n' in A, '/part ohne Wert')
check(b'PRIVMSG bob :psst\r\n' in A, '/query')
check(b'TOPIC #x2 :neu\r\n' in A, 'anderer Befehl')
L = lines(); print('\n'.join(L[-8:]))
check(any(('<' + nick + '> hi there') in l for l in L), 'eigene Zeile')
check(any(('* ' + nick + ' tanzt') in l for l in L), 'eigene Aktion')
check(any('-> *bob* yo' in l for l in L), 'eigene private Nachricht')
IIN.clear()
typ('irc://Marc:geheim@irc.example/apple2'); key(0x0D); idle(30)
A = b''.join(IIN); print(A[:80])
check(A.startswith(b'PASS geheim\r\nNICK Marc\r\nUSER'), 'Name und Passwort aus der Adresse')
check(w('TNNICK') & 0xFF == 4, 'eigener Name gemerkt')
render(cpu, 'tw10b.png', 3)
print('ALLES OK' if ok else 'FEHLER')
