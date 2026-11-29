# v2.18: Netzwerkbefehle der MS-DOS-Eingabeaufforderung (Uthernet II nachgebildet)
from twbase import *
import twbase
from w5100sim import W5100
chip = W5100(net)
oldrd, oldwr = t3.AppCPU.io_rd, t3.AppCPU.io_wr
def io_rd(s, r):
    if 0xB4 <= r <= 0xB7: return chip.io_rd(r - 0xB4)
    return oldrd(s, r)
def io_wr(s, r, v):
    if 0xB4 <= r <= 0xB7: chip.io_wr(r - 0xB4, v); return
    oldwr(s, r, v & 0xFF)
t3.AppCPU.io_rd, t3.AppCPU.io_wr = io_rd, io_wr
net.dns['finger.test'] = '10.1.1.79'
net.pages[('10.1.1.79', 79, '*')] = lambda d: None if d is None else (b'Login: marc\r\nName: Marc G.\r\nPlan:\r\nGS/OS95 fertig machen.\r\n', 'zu')
# WHOIS: whois.iana.org verweist auf den Server der Endung
WH = []
net.dns['whois.iana.org'] = '10.1.1.43'
net.dns['whois.denic.de'] = '10.1.1.44'
def iana(d):
    if d is None: return b''
    WH.append(('iana', d))
    return (b'% IANA WHOIS server\r\n\r\ndomain:       DE\r\n\r\nrefer:        whois.denic.de\r\n\r\nstatus:       ACTIVE\r\n', 'zu')
def denic(d):
    if d is None: return b''
    WH.append(('denic', d))
    return (b'Domain: apple2.de\r\nStatus: connect\r\nChanged: 2026-01-02\r\n', 'zu')
net.pages[('10.1.1.43', 43, '*')] = iana
net.pages[('10.1.1.44', 43, '*')] = denic
# DICT
DQ = []
net.dns['dict.org'] = '10.1.1.26'
DB = [b'']
def dictsrv(d):
    if d is None: DB[0] = b''; return b'220 dict.org ready\r\n'
    DB[0] += d
    if not DB[0].endswith(b'QUIT\r\n'): return b''
    DQ.append(DB[0])
    if b'gibtsnicht' in DB[0]: return (b'552 no match\r\n221 bye\r\n', 'zu')
    return (b'150 1 definitions retrieved\r\n151 "apple" wn "WordNet"\r\napple\r\n    n 1: fruit with red or yellow or green skin\r\n.\r\n250 ok\r\n221 bye\r\n', 'zu')
net.pages[('10.1.1.26', 2628, '*')] = dictsrv
# CURL / WETTER
net.dns['example.org'] = '10.1.1.50'
net.dns['wttr.in'] = '10.1.1.51'
net.dns['feeds.bbci.co.uk'] = '10.1.1.53'
net.pages[('10.1.1.1', 80, '/read.php?a=https://de.wikipedia.org/wiki/Apple_IIgs')] = (b'HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n'
    b'<html><body><h1>Apple IIgs</h1><p>Der Apple IIgs ist ein Heimcomputer von Apple. ' + b'Mehr Text. ' * 300 + b'</p></body></html>')
net.pages[('10.1.1.53', 80, '/news/rss.xml')] = (b'HTTP/1.1 200 OK\r\nContent-Type: application/rss+xml\r\n\r\n'
    b'<?xml version="1.0"?><rss><channel><title><![CDATA[BBC News]]></title><description>x</description>'
    b'<item><title><![CDATA[Erste Meldung]]></title><description>lang</description></item>'
    b'<item><title>Zweite &amp; letzte</title><link>http://x</link></item></channel></rss>')
net.pages[('10.1.1.50', 80, '/seite.html')] = (b'HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=utf-8\r\n\r\n'
    b'<html><head><title>Test</title><style>p{color:red}</style><script>var x="<b>";</script></head>'
    b'<body><h1>Titel</h1><p>Erster &amp; zweiter Absatz mit &auml; und K\xc3\xa4se.</p>\n\n\n'
    b'<p>Noch <strong>fett</strong>   ein Satz &#8211; Ende.</p></body></html>')
net.pages[('10.1.1.50', 80, '/alt')] = b'HTTP/1.1 301 Moved Permanently\r\nLocation: https://example.org/neu\r\nContent-Length: 0\r\n\r\n'
net.pages[('10.1.1.50', 8080, '/')] = b'HTTP/1.0 200 OK\r\nContent-Type: text/plain\r\n\r\nZeile eins\r\nZeile zwei\r\n'
net.pages[('10.1.1.51', 80, '/Berlin?0Tm&lang=de')] = ('HTTP/1.1 200 OK\r\nContent-Type: text/plain; charset=utf-8\r\n\r\n'
    'Wetterbericht: Berlin\n\n     \\   /     Sonnig\n      .-.      +3(1) °C\n   ― (   ) ―   ↗ 11 km/h\n').encode('utf-8')
def scr(): return [r.rstrip() for r in term_rows(25)]
def has(t): return any(t in r for r in scr())
def show(): print('\n'.join(r for r in scr() if r))
def cmd(t): typ(t); key(0x0D); settle()
cpu = boot(); settle()
key(9); key(0x15); key(0x15); key(0x0A); key(0x0A); key(0x0D)   # Werkzeuge > MS-DOS
check(w('DOSON') == 1, 'MS-DOS offen')
cmd('ipconfig')
show()
check(has('IP-Konfiguration') and has('Uthernet II') and has('IP-Adresse') and has('DHCP'), 'IPCONFIG')
cmd('cls'); cmd('ping frogfind.com')
show()
check(has('Ping wird ausgef') and sum(1 for r in scr() if r.startswith('Antwort von frogfind.com')) == 4, 'PING: vier Antworten')
cmd('cls'); cmd('nslookup frogfind.com')
check(has('Adresse:  10.1.1.1'), 'NSLOOKUP')
cmd('nslookup gibtsnicht.test')
check(has('nicht gefunden'), 'NSLOOKUP unbekannt')
cmd('cls'); cmd('finger marc@finger.test')
show()
check(has('[finger.test]') and has('Name: Marc G.') and has('GS/OS95 fertig machen.'), 'FINGER')
render(cpu, 'tdosnet.png', 3)
cmd('cls'); cmd('help')
check(has('IPCONFIG') and has('FINGER'), 'HELP nennt die Netzwerkbefehle')
cmd('cls'); cmd('whois apple2.de')
show(); print(WH)
check(len(WH) == 2 and WH[0][1] == b'apple2.de\r\n' and WH[1][1] == b'apple2.de\r\n', 'WHOIS: erst IANA, dann der verwiesene Server')
check(has('[whois.iana.org]') and has('[whois.denic.de]') and has('Status: connect'), 'WHOIS: Antwort von whois.denic.de')
cmd('cls'); cmd('dict apple')
show(); print(DQ)
check(DQ and DQ[-1] == b'DEFINE ! "apple"\r\nQUIT\r\n', 'DICT: Anfrage')
check(has('fruit with red or yellow') and not has('150 1') and not has('250 ok'), 'DICT: Erklaerung ohne Statuszeilen')
cmd('dict gibtsnicht')
check(has('Kein Eintrag gefunden'), 'DICT: kein Treffer')
cmd('cls'); cmd('curl http://example.org/seite.html')
show(); R = [r for (srv, r) in net.requests if srv[0] == '10.1.1.50']; print(R[-1:])
check(R and R[-1].startswith(b'GET /seite.html HTTP/1.0\r\nHost: example.org\r\n') and R[-1].endswith(b'\r\n\r\n'), 'CURL: Anfrage')
check(has('Titel') and has('Erster & zweiter Absatz mit ä und Käse.') and has('Noch fett ein Satz - Ende.'), 'CURL: HTML als Text')
check(not has('color') and not has('var x') and not has('Content-Type'), 'CURL: Kopf, Stil und Skript weg')
cmd('cls'); cmd('curl example.org/alt')
show()
check(has('301 Moved') and has('https://example.org/neu'), 'CURL: Weiterleitung')
cmd('cls'); cmd('curl example.org:8080')
check(has('Zeile eins') and has('Zeile zwei'), 'CURL: Port, Text')
cmd('cls'); cmd('curl https://example.org/')
check(has('https braucht'), 'CURL: https')
cmd('cls'); cmd('wetter Berlin')
show()
check(has('[wttr.in]') and has('Sonnig') and has('+3(1) °C') and has('- (   ) -   / 11 km/h'), 'WETTER')
cmd('cls'); cmd('help')
check(has('CURL') and has('WETTER'), 'HELP nennt CURL und WETTER')
cmd('cls'); cmd('help')
check(has('WHOIS') and has('DICT') and has('Pfeil hoch'), 'HELP nennt WHOIS und DICT')
cmd('cls'); cmd('wiki Apple IIgs')
show()
check(has('Apple IIgs') and has('Heimcomputer') and has(' ...'), 'WIKI: Artikel, gekuerzt')
cmd('cls'); cmd('news bbc')
show()
check(has('BBC News') and has('- Erste Meldung') and has('- Zweite & letzte') and not has('lang') and not has(']]'), 'NEWS: Titel aus dem Feed')
cmd('cls'); cmd('news')
check(has('- Erste Meldung'), 'NEWS ohne Wert (ohne TLS: BBC)')
cmd('cls'); cmd('curl https://example.org/')
check(has('https braucht'), 'CURL https ohne TLS-Karte')
cmd('cls'); cmd('time /sync')
show()
check(has('Uhr gestellt') and has('Aktuelle Uhrzeit'), 'TIME /SYNC')
cmd('telnet bbs.example 2323'); settle(); settle()
print(bstr(0xFB00))
check(bstr(0xFB00).startswith(b'telnet://bbs.example:2323') and w('DOSON') == 0, 'TELNET: Eingabe verlassen, Adresse geladen')
print('ALLES OK' if twbase.ok else 'FAIL')
