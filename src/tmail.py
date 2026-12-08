# Internet: Uthernet II (nachgebildet), DHCP, DNS, HTTP, HTML-Darstellung, Links, Zurueck
import sys; sys.path.insert(0, '.')
from t3 import *
import t3
from emu import run, render
from w5100sim import W5100, Net

lbl = {l.split()[2].lstrip('.'): int(l.split()[1], 16) for l in open('app.lbl')}
ADDR = 0x030400; ML = ADDR + lbl['mainloop']
net = Net()
import os
if os.environ.get('GS2'):
    from gs2sim import GS2
    GS2.PERIOD = int(os.environ.get('GS2'))
    GS2.DHCP_OK = bool(os.environ.get('DHCP'))
    chip = GS2(net)
else:
    chip = W5100(net)
oldrd, oldwr = AppCPU.io_rd, AppCPU.io_wr
def io_rd(s, r):
    if 0xB4 <= r <= 0xB7: return chip.io_rd(r - 0xB4)
    return oldrd(s, r)
def io_wr(s, r, v):
    if 0xB4 <= r <= 0xB7: chip.io_wr(r - 0xB4, v); return
    oldwr(s, r, v & 0xFF)
AppCPU.io_rd, AppCPU.io_wr = io_rd, io_wr

PAGE1 = (b'HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=utf-8\r\n\r\n'
         b'<html><head><title>FrogFind!</title><style>body{color:red}</style>'
         b'<script>if (a<b) document.write("<p>nein</p>");</script></head><body>'
         b'<h1>FrogFind!</h1><p>The Search Engine for Vintage Computers. Gr\xc3\xbc\xc3\x9fe aus K&ouml;ln &amp; '
         b'&#8222;Anf\xc3\xbchrung&#8220; &mdash; fertig.</p>'
         b'<ul><li><a href="/page2">Seite zwei</a></li><li><a href="http://test.local/x?a=1&amp;b=2">Andere</a>'
         b'<li>Punkt <b>fett</b></ul><!-- Kommentar <a href="x"> -->'
         b'<pre>  a  b\n  c</pre><hr><p>Ende</body></html>')
PAGE2 = (b'HTTP/1.0 200 OK\r\nTransfer-Encoding: chunked\r\nContent-Type: text/html\r\n\r\n'
         b'1a\r\n<title>Zwei</title><p>Seit\r\n'
         b'14\r\ne zwei, chunked.</p>\r\n'
         b'0\r\n\r\n')
REDIR = b'HTTP/1.1 301 Moved\r\nLocation: /page2\r\nContent-Length: 0\r\n\r\n'
LONG = b'HTTP/1.0 200 OK\r\nContent-Type: text/html\r\n\r\n' + b''.join(
    b'<p>Absatz %d mit etwas Text, damit die Zeilen umbrechen muessen und die Seite lang wird.</p>' % i
    for i in range(60))
net.pages[('10.1.1.1', 80, '/')] = PAGE1
net.pages[('10.1.1.1', 80, '/page2')] = PAGE2
net.pages[('10.1.1.1', 80, '/alt')] = REDIR
net.pages[('10.1.1.2', 80, '/x?a=1&b=2')] = LONG

def boot():
    cpu = boot_app(ADDR)
    cpu.hnext = 0x0A0000
    def settle(maxn=40_000_000):
        run(cpu, 30)
        while True:
            if run(cpu, maxn, stop_at=ML) and not cpu.events: return
    return cpu, settle
cpu, settle = boot()
settle()
DPV = {'WIN': 0xB4, 'PAGE': 0x1C}
def w(n):
    if n in DPV: return cpu.rd16(cpu.D + DPV[n])
    return cpu.rd16(ADDR + lbl[n])
def key(c, mods=0):
    cpu.events.append((3, 160, 100, c, mods)); settle(); settle()
def typ(t):
    for ch in t: key(ord(ch))
def click(h, v):
    cpu.events += [(0, h, v, 0)]; settle()
    cpu.events += [(1, h, v, 0), (2, h, v, 0)]; settle(); settle()
def bank(): return w('NWB') << 16
def bstr(off):
    b = bank(); n = cpu.mem[b + off]; return bytes(cpu.mem[b + off + 1:b + off + 1 + n])
WB_TXT, WB_LIN = 0x8000, 0xC800
def text():
    b = bank(); return bytes(cpu.mem[b + WB_TXT:b + w('TXTEND')])
def lines():
    b = bank(); out = []
    n = w('NLINES')
    for i in range(n):
        o = cpu.rd16(b + WB_LIN + 6 * i); e = cpu.rd16(b + WB_LIN + 6 * i + 6) if i + 1 < n else w('TXTEND')
        raw = bytes(cpu.mem[b + o:b + e])
        s = ''; k = 0
        while k < len(raw):
            c = raw[k]
            if c == 1: s += '<'; k += 2 + raw[k + 1]; continue
            if c in (0x18, 0x19): s += '[F%d]' % raw[k + 1]; k += 2; continue
            if c == 0x17: k += 3; continue
            if c in (0x1A, 0x1C, 0x1D): k += 2; continue
            if c == 2: s += '>'
            elif c == 0x14: s += '|'; k += 1
            elif c >= 0x20 and c < 0x7F: s += chr(c)
            elif 0x80 <= c <= 0x86: s += 'äöüÄÖÜß'[c - 0x80]
            elif c == 0x87: s += '•'
            elif c == 0x16: s += '----'
            k += 1
        out.append(s)
    return out
ok = True
def check(cond, msg):
    global ok
    print(('ok  ' if cond else 'FEHLER ') + msg)
    ok &= bool(cond)


# ---- 2.1.48: E-Mail (POP3, SMTP aus dem Editor), Newsgroups (NNTP) ----
from t3 import FILES
net.dns['mail.test'] = '10.1.1.3'
net.dns['news.test'] = '10.1.1.4'
MSG1 = (b'From: Anna Apfel <anna@test>\r\nTo: ich@test\r\nSubject: =?UTF-8?Q?Gr=C3=BC=C3=9Fe?= aus Cupertino\r\n'
        b'Date: Sun, 15 Nov 2026 09:00:00 +0100\r\nContent-Type: text/plain; charset=utf-8\r\n'
        b'Content-Transfer-Encoding: quoted-printable\r\n\r\nHallo! Sch=C3=B6ne Gr=C3=BC=C3=9Fe =\r\nvom IIgs.\r\n.Punkt am Anfang\r\n<tag> & mehr\r\n')
ATT = bytes((i * 7 + 13) & 0xFF for i in range(3000))
MSG2 = (b'From: bob@test\r\nSubject: Anhang\r\nMIME-Version: 1.0\r\nContent-Type: multipart/mixed;\r\n boundary="XYZ"\r\n\r\n'
        b'Vorspann\r\n--XYZ\r\nContent-Type: text/plain\r\nContent-Transfer-Encoding: base64\r\n\r\nSGFsbG8gYXVzIEJhc2U2NCE=\r\n'
        b'--XYZ\r\nContent-Type: application/octet-stream\r\nContent-Disposition: attachment;\r\n filename="bild 1.bin"\r\nContent-Transfer-Encoding: base64\r\n\r\n'
        + __import__('base64').encodebytes(ATT) + b'--XYZ--\r\n')
MBOX = [MSG1, MSG2]
PL = []; PB = {'buf': b''}
def pop(d):
    if d is None: PB['buf'] = b''; PB['ok'] = False; return b'+OK POP3 bereit\r\n'
    PB['buf'] += d; out = b''
    while b'\r\n' in PB['buf']:
        line, PB['buf'] = PB['buf'].split(b'\r\n', 1)
        c = line.decode(); PL.append(c); v = c.split(' ')
        if v[0] == 'USER': out += b'+OK\r\n' if v[1] == 'ich' else b'-ERR wer?\r\n'
        elif v[0] == 'PASS': PB['ok'] = v[1] == 'geh@im'; out += b'+OK drin\r\n' if PB['ok'] else b'-ERR falsch\r\n'
        elif v[0] == 'STAT': out += b'+OK %d 999\r\n' % len(MBOX)
        elif v[0] == 'TOP': out += b'+OK\r\n' + MBOX[int(v[1]) - 1].split(b'\r\n\r\n')[0] + b'\r\n\r\n.\r\n'
        elif v[0] == 'RETR':
            n = int(v[1])
            if n > len(MBOX): out += b'-ERR gibt es nicht\r\n'
            else: out += b'+OK\r\n' + MBOX[n - 1].replace(b'\r\n.', b'\r\n..') + b'.\r\n'
        elif v[0] == 'QUIT': out += b'+OK tschuess\r\n'
    return out
net.pages[('10.1.1.3', 110, '*')] = pop
OV = b''.join(b'%d\tBeitrag Nummer %d\tkarl@test\tSun, 15 Nov 2026\t<%d@x>\t\t100\t3\r\n' % (i, i, i) for i in range(3000, 3050))
ART = (b'From: karl@test\r\nNewsgroups: comp.sys.apple2\r\nSubject: Re: GS/OS95\r\nDate: Sun, 15 Nov 2026\r\nMessage-ID: <abc@karl>\r\n\r\n'
       b'Toller Desktop!\r\n')
NL = []; NB = {'buf': b'', 'post': False, 'art': b''}
def nntp(d):
    if d is None: NB['buf'] = b''; NB['post'] = False; return b'200 news.test bereit\r\n'
    NB['buf'] += d; out = b''
    while b'\r\n' in NB['buf']:
        line, NB['buf'] = NB['buf'].split(b'\r\n', 1)
        if NB['post']:
            if line == b'.': NB['post'] = False; out += b'240 danke\r\n'
            else: NB['art'] += line + b'\r\n'
            continue
        c = line.decode('latin-1'); NL.append(c); v = c.split(' ')
        if c == 'POST': NB['post'] = True; out += b'340 schick\r\n'; continue
        if v[0] == 'GROUP':
            out += b'211 50 3000 3049 comp.sys.apple2\r\n' if v[1] == 'comp.sys.apple2' else b'411 keine solche Gruppe\r\n'
        elif v[0] == 'XOVER':
            a, b = map(int, v[1].split('-'))
            out += b'224 Uebersicht\r\n' + b''.join(l for l in OV.split(b'\r\n') and [x + b'\r\n' for x in OV.split(b'\r\n') if x and a <= int(x.split(b'\t')[0]) <= b]) + b'.\r\n'
        elif v[0] == 'ARTICLE': out += b'220 ' + v[1].encode() + b' <x>\r\n' + ART + b'.\r\n'
        elif v[0] == 'QUIT': out += b'205 tschuess\r\n'
    return out
net.pages[('10.1.1.4', 119, '*')] = nntp
SL = []; SB = {'buf': b'', 'data': False, 'mail': b''}
def smtp(d):
    if d is None: SB['buf'] = b''; SB['data'] = False; return b'220-mail.test ESMTP\r\n220 bereit\r\n'
    SB['buf'] += d; out = b''
    while b'\r\n' in SB['buf']:
        line, SB['buf'] = SB['buf'].split(b'\r\n', 1)
        if SB['data']:
            if line == b'.': SB['data'] = False; out += b'250 angenommen\r\n'
            else: SB['mail'] += line + b'\r\n'
            continue
        c = line.decode('latin-1'); SL.append(c); v = c.split(' ')
        if v[0] == 'EHLO': out += b'250-mail.test\r\n250-AUTH LOGIN\r\n250 OK\r\n'
        elif c == 'AUTH LOGIN': out += b'334 VXNlcm5hbWU6\r\n'
        elif c in ('aWNo', 'Z2VoQGlt'): out += b'334 UGFzc3dvcmQ6\r\n' if c == 'aWNo' else b'235 ok\r\n'
        elif v[0] in ('MAIL', 'RCPT'): out += b'250 ok\r\n'
        elif v[0] == 'DATA': SB['data'] = True; out += b'354 los\r\n'
        elif v[0] == 'QUIT': out += b'221 tschuess\r\n'
        else: out += b'500 was?\r\n'
    return out
net.pages[('10.1.1.3', 587, '*')] = smtp

click(101, 193)
# Posteingang
typ('pop://ich:geh%40im@mail.test/'); key(0x0D)
for k in range(8): settle()
L = lines(); print(L); print(PL)
check(PL[:3] == ['USER ich', 'PASS geh@im', 'STAT'], 'POP3: Anmeldung (%40 entschluesselt), STAT')
check(any('Posteingang (2)' in l for l in L), 'Posteingang (2)')
check(any('Grüße aus Cupertino' in l for l in L), 'Betreff =?UTF-8?Q?...?= entschluesselt')
check(any('Anhang' in l for l in L), 'zweite Nachricht')
render(cpu, 'tmail_1.png', 3)
typ_url = lambda u: (click(150, 28), typ(u), key(0x0D), [settle() for k in range(8)])
click(250, 150); typ_url('pop://ich:geh%40im@mail.test:110/1')
L = lines(); print(L)
check(any('Schöne Grüße vom IIgs.' in l for l in L), 'quoted-printable mit weichem Umbruch')
check(any(l.startswith('.Punkt') for l in L) and any('<tag> & mehr' in l for l in L), 'Punkt am Anfang, Sonderzeichen')
check(any('Von:' in l and 'Anna Apfel' in l for l in L), 'Kopf: Von')
render(cpu, 'tmail_2.png', 3)
click(250, 150); typ_url('pop://ich:geh%40im@mail.test:110/2')
L = lines(); print(L)
check(any('Hallo aus Base64!' in l for l in L), 'multipart: Textteil base64')
check(any('Anhang: <bild 1.bin>' in l for l in L), 'Anhang aufgelistet')
click(250, 150); typ_url('pop://ich:geh%40im@mail.test:110/2?a=2')
L = lines(); print(L)
k = [x for x in FILES if 'DOWNLOADS' in x.upper() and 'BILD' in x.upper()]
print(k); k0 = k[0] if k else 'X'
check(k and FILES[k[0]] == ATT, 'Anhang (Base64) gespeichert: %s' % k)
check(any('Anhang gespeichert' in l for l in L), 'Seite: gespeichert')
click(250, 150); typ_url('pop://ich:falsch@mail.test/')
check(any('Anmeldung abgelehnt' in l for l in lines()), 'falsches Passwort')
# Newsgroups
click(250, 150); typ_url('news://news.test/')
L = lines(); print(L)
check(any('comp.sys.apple2' in l for l in L), 'News: Startseite mit Gruppen')
click(250, 150); typ_url('news://news.test/comp.sys.apple2')
L = lines(); print(L[:8]); print(NL[-4:])
check('XOVER 3020-3049' in NL, 'XOVER der letzten 30')
check(any('Beitrag Nummer 3049' in l for l in L[:6]), 'neueste zuerst')
check(any('ltere Beitr' in l for l in L), 'Link zu aelteren')
render(cpu, 'tnews_1.png', 3)
click(250, 150); typ_url('news://news.test/comp.sys.apple2/3049')
L = lines(); print(L)
check(any('Toller Desktop!' in l for l in L) and any('Re: GS/OS95' in l for l in L), 'Beitrag')
click(250, 150); typ_url('news://news.test/alt.gibtsnicht')
check(any('Gruppe' in l for l in lines()), 'unbekannte Gruppe')
# Konto: about:email speichern
click(250, 150); typ_url('about:email?pop=mail.test&smtp=mail.test%3A587&user=ich&pass=geh%40im&from=ich%40test&news=news.test')
print(FILES.get(':SYSTEM.DISK:SYSTEM:GSOS95.MAIL'))
check(b'smtp=mail.test:587\r' in FILES.get(':SYSTEM.DISK:SYSTEM:GSOS95.MAIL', b''), 'Konto gespeichert')
check(any('Gespeichert' in l for l in lines()), 'Seite: gespeichert')
render(cpu, 'tmail_3.png', 3)
PL.clear()
click(250, 150); typ_url('about:email?inbox')
check(PL[:2] == ['USER ich', 'PASS geh@im'] and any('Posteingang (2)' in l for l in lines()), 'about:email?inbox ruft ab')
# Senden aus dem Editor: Apfel-E Vorlage, Apfel-M
key(9); key(0x15); key(0x15)
for i in range(3): key(0x0A)
key(0x0D)
check(w('WIN') == 28, 'Editor offen (WIN %d)' % w('WIN'))
key(ord('e'), 0x0100)
typ('anna@test, bob@test'); key(0x0A); key(0x15, 0x0100)   # Zeile Betreff: ans Ende
typ('Gr'); key(0x9F); typ('sse')
key(0x0A); key(0x0A); typ('Hallo Anna,'); key(0x0D); typ('.ein Punkt'); key(0x0D)
SL.clear(); SB['mail'] = b''
key(ord('m'), 0x0100)
for k in range(6): settle()
print(SL); print(SB['mail'])
check(SL[:3] == ['EHLO gsos95', 'AUTH LOGIN', 'aWNo'], 'SMTP: EHLO, AUTH LOGIN, Name base64')
check('MAIL FROM:<ich@test>' in SL and 'RCPT TO:<anna@test>' in SL and 'RCPT TO:<bob@test>' in SL, 'MAIL FROM, zwei RCPT TO')
check(b'Subject: =?UTF-8?Q?Gr=C3=BCsse?=' in SB['mail'], 'Betreff mit Umlaut kodiert')
check(b'Hallo Anna,\r\n..ein Punkt\r\n' in SB['mail'], 'Text mit CRLF und Punkt verdoppelt')
check(SL[-1] == 'QUIT', 'QUIT')
render(cpu, 'tmail_4.png', 3)
# Antworten: Nachricht 1 zeigen, dann about:email?re -> Editor mit Vorlage
cpu.wr16(ADDR + lbl['EDMOD'], 0)
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15); key(0x0D)        # Browser nach vorn/neu
click(150, 28); typ('pop://ich:geh%40im@mail.test/1'); key(0x0D)
for k in range(8): settle()
check(any('Antworten' in l for l in lines()), 'Link Antworten')
click(150, 28); typ('about:email?re'); key(0x0D)
for k in range(4): settle()
p = cpu.rd16(ADDR + lbl['EDP']) | cpu.mem[ADDR + lbl['EDP'] + 2] << 16
ed = bytes(cpu.mem[p:p + w('EDLEN')]); print(ed)
check(w('WIN') == 28 and ed.startswith(b'An: anna@test\rBetreff: Re: Gr\x9f\xa7e aus Cupertino\r\r'), 'Antwort im Editor: An, Betreff Re: (Umlaute Mac Roman)')
check(b'\r> Hallo! Sch\x9ane Gr\x9f\xa7e vom IIgs.\r' in ed, 'Zitat mit "> "')
render(cpu, 'tmail_5.png', 3)

# ---- 2.1.50: in Newsgroups schreiben, Anhaenge senden ----
def edtext():
    p = cpu.rd16(ADDR + lbl['EDP']) | cpu.mem[ADDR + lbl['EDP'] + 2] << 16
    return bytes(cpu.mem[p:p + w('EDLEN')])
cpu.wr16(ADDR + lbl['EDMOD'], 0)
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15); key(0x0D)
click(150, 28); typ('news://news.test/comp.sys.apple2/3049'); key(0x0D)
for k in range(8): settle()
check(any('Antworten' in l for l in lines()), 'News: Link Antworten')
click(150, 28); typ('about:email?re'); key(0x0D)
for k in range(4): settle()
ed = edtext(); print(ed)
check(w('WIN') == 28 and ed.startswith(b'Newsgroups: comp.sys.apple2\rBetreff: Re: GS/OS95\rReferences: <abc@karl>\r\r'), 'News-Antwort: Newsgroups, Betreff, References')
check(b'\r> Toller Desktop!\r' in ed, 'News-Antwort: Zitat')
typ('Danke!')
NL.clear(); NB['art'] = b''
key(ord('m'), 0x0100)
for k in range(6): settle()
print(NL); print(NB['art'])
check('POST' in NL and NL[-1] == 'QUIT', 'NNTP: POST, QUIT')
check(b'Newsgroups: comp.sys.apple2\r\n' in NB['art'] and b'References: <abc@karl>\r\n' in NB['art'], 'Kopf: Newsgroups, References')
check(b'Subject: Re: GS/OS95\r\n' in NB['art'] and b'From: ich@test\r\n' in NB['art'], 'Kopf: Subject, From')
check(b'\r\n\r\nDanke!\r\n' in NB['art'] and b'> Toller Desktop!' in NB['art'], 'Text und Zitat gesendet')
check(b'To:' not in NB['art'], 'kein To: bei News')
render(cpu, 'tnews_2.png', 3)
# neuer Beitrag aus der Gruppenseite
cpu.wr16(ADDR + lbl['EDMOD'], 0)
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15); key(0x0D)
click(150, 28); typ('news://news.test/comp.sys.apple2'); key(0x0D)
for k in range(8): settle()
check(any('Neuer Beitrag' in l for l in lines()), 'Gruppe: Link Neuer Beitrag')
click(150, 28); typ('about:email?np'); key(0x0D)
for k in range(4): settle()
ed = edtext(); print(ed)
check(w('WIN') == 28 and ed == b'Newsgroups: comp.sys.apple2\rBetreff: \r\r', 'Neuer Beitrag im Editor')
check(w('EDCUR') == len(b'Newsgroups: comp.sys.apple2\rBetreff: '), 'Schreibmarke hinter Betreff:')
# Anhang senden
cpu.wr16(ADDR + lbl['EDMOD'], 0)
key(ord('n'), 0x0100)
nm = k0.split(':')[-1]
typ('An: anna@test'); key(0x0D); typ('Betreff: Bild'); key(0x0D)
typ('Anhang: *:Downloads:' + nm); key(0x0D); key(0x0D); typ('Hier das Bild.')
SL.clear(); SB['mail'] = b''
key(ord('m'), 0x0100)
for k in range(10): settle()
m = SB['mail']; print(SL); print(m[:600])
check(b'Content-Type: multipart/mixed; boundary="GSOS95-B"' in m, 'multipart/mixed')
check(b'Content-Type: text/plain; charset=UTF-8' in m and b'Hier das Bild.' in m, 'Textteil')
check(('filename="%s"' % nm).encode() in m, 'Dateiname im Anhang')
import base64, re
mm = re.search(rb'Content-Transfer-Encoding: base64\r\n\r\n(.*?)\r\n--GSOS95-B--', m, re.S)
b64 = mm.group(1) if mm else b''
check(all(len(l) <= 76 for l in b64.split(b'\r\n')), 'Base64-Zeilen hoechstens 76 Zeichen')
check(base64.b64decode(b64) == ATT, 'Anhang kommt unveraendert an (%d Bytes)' % len(base64.b64decode(b64 or b'')))
check(b'Anhang:' not in m, 'Zeile Anhang: nicht im Kopf')
# Anhang fehlt: nichts senden
cpu.wr16(ADDR + lbl['EDMOD'], 0)
key(ord('n'), 0x0100)
typ('An: anna@test'); key(0x0D); typ('Anhang: *:GIBTSNICHT'); key(0x0D); key(0x0D); typ('x')
SL.clear()
key(ord('m'), 0x0100)
for k in range(4): settle()
check(SL == [], 'fehlender Anhang: keine Verbindung')
render(cpu, 'tmail_6.png', 3)
print('ALLES OK' if ok else 'FEHLER')
