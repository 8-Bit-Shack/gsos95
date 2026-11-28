# 2.1.52: Browser-Verbesserungen (Suchen, Passwort/Radio, Zurueck aus dem Speicher, ...)
from twbase import *
import twbase
from t3 import FILES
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
HITS = {}
def page(path, body):
    def f(d, body=body, path=path):
        if d is None: HITS[path] = HITS.get(path, 0) + 1; return H + body
        return b''
    net.pages[('10.1.1.2', 80, path)] = H + body
LONG = b'<title>Lang</title>' + b''.join(b'<p>Absatz %d mit etwas Text.</p>' % i for i in range(60)) + \
       b'<p>Hier steht das Zauberwort GR\xc3\x9cNKOHL im Text.</p>' + b''.join(b'<p>Weiter %d.</p>' % i for i in range(20)) + \
       b'<p>Und noch einmal Gr\xc3\xbcnkohl.</p>'
net.pages[('10.1.1.2', 80, '/lang.html')] = H + LONG
def go(u): typ(u); key(0x0D); idle(2)
cpu = boot(); settle()
click(101, 193)
go('test.local/lang.html')
check(bstr(0xFC00) == b'Lang', 'Seite geladen')
nl = w('NLINES'); print('Zeilen', nl)
check(w('PAGE') == 0, 'oben')
# Strg-F: Adresszeile "/"
key(0x06)
check(bstr(0xF800) == b'/' and w('ADRFOC') == 1, 'Strg-F: Adresszeile mit "/"')
typ('KOHL'); key(0x0D); idle(1)
p1 = w('PAGE'); print('PAGE', p1, 'STNUM', w('STNUM'))
check(p1 > 20, 'Treffer weit unten: Seite geblaettert (PAGE %d)' % p1)
check(w('STNUM') >= p1 + 1 and w('STNUM') <= p1 + 3, 'Statuszeile: Zeile %d' % w('STNUM'))
check(bstr(0xF800).startswith(b'test.local') or b'lang.html' in bstr(0xF800), 'Adresszeile wieder die Seite: %r' % bstr(0xF800))
render(cpu, 'tbrw_1.png', 3)
l1 = w('STNUM')
key(0x07); idle(1)                                  # Strg-G: weiter
print('weiter', w('PAGE'), w('STNUM'))
check(w('STNUM') > l1, 'Strg-G: naechster Treffer (Zeile %d)' % w('STNUM'))
key(0x07); idle(1)
check(w('STMSG') == lbl['ws_nfnd'] or w('STMSG') == lbl['ws_nfnd_en'], 'dann: nicht gefunden')

# Formular: Passwort, Ankreuz- und Optionsfelder
FORM = (b'<title>Formular</title><form action="http://send.local/send" method="get">Name <input name="u"> '
        b'Kennwort <input type="password" name="pw"><br>'
        b'<input type="checkbox" name="news" value="ja"> Neuigkeiten '
        b'<input type="checkbox" name="agb" checked> AGB<br>'
        b'<input type="radio" name="farbe" value="rot" checked> rot '
        b'<input type="radio" name="farbe" value="gruen"> gr&uuml;n '
        b'<input type="radio" name="farbe" value="blau"> blau<br>'
        b'<input type="submit" value="Los"></form>')
net.pages[('10.1.1.2', 80, '/form.html')] = H + FORM
REQ = []
def send(d):
    if d is None: return b''
    REQ.append(d)
    return (H + b'<title>Danke</title><p>ok</p>', 'zu')
net.pages[('10.1.1.3', 80, '*')] = send
net.dns['send.local'] = '10.1.1.3'
go('test.local/form.html')
check(bstr(0xFC00) == b'Formular', 'Formularseite')
print('Felder', w('HNFLD'))
check(w('HNFLD') == 8, 'acht Felder (Text, Passwort, 2 Ankreuz, 3 Optionen, Knopf)')
def frec(i): return cpu.rd16(0) and None
nwb = w('NWB') << 16
def fart(i): return cpu.mem[nwb + 0xC210 + i * 100]
def fflag(i, o): return cpu.mem[nwb + 0xC210 + i * 100 + o]
print([fart(i) for i in range(8)], [fflag(i, 98) for i in range(8)], [fflag(i, 99) for i in range(8)])
check(fflag(1, 99) == 1 and fflag(0, 99) == 0, 'Passwortfeld erkannt')
check(fart(2) == 7 and fart(3) == 6, 'Ankreuzfelder: aus / an (checked)')
check([fart(i) for i in (4, 5, 6)] == [6, 7, 7] and all(fflag(i, 98) == 1 for i in (4, 5, 6)), 'Optionsfelder: rot an')
click(52, 61); idle(1)                              # gruen
check([fart(i) for i in (4, 5, 6)] == [7, 6, 7], 'Klick auf gruen: nur gruen an')
click(21, 51); idle(1)                              # Neuigkeiten
check(fart(2) == 6, 'Klick: Neuigkeiten angekreuzt')
click(87, 51); idle(1)                              # AGB aus
check(fart(3) == 7, 'Klick: AGB aus')
click(230, 41); typ('geheim'); idle(1)
check(bytes(cpu.mem[nwb + 0xC210 + 100 + 35:nwb + 0xC210 + 100 + 41]) == b'geheim', 'Passwort eingegeben')
render(cpu, 'tbrw_2.png', 3)
key(0x0D); idle(3)
q = b''.join(REQ); print(q[:200])
check(b'GET /send?u=&pw=geheim&news=ja&farbe=gruen ' in q, 'Absenden: Passwort, Neuigkeiten, gruen; AGB fehlt')


# Zurueck aus dem Speicher: Seite A -> B -> zurueck ohne neue Anfrage
CNT = {}
net.dns['c.local'] = '10.1.1.4'
def cpage(d):
    if d is None: return b''
    p = d.split(b' ')[1].decode(); CNT[p] = CNT.get(p, 0) + 1
    if p == '/a': return (H + b'<title>A</title>' + b''.join(b'<p>Zeile %d von A</p>' % i for i in range(50)) + b'<a href="/b">weiter</a>', 'zu')
    return (H + b'<title>B</title><p>Seite B</p><form action="/x"><input name="q" value="vorgabe"></form>', 'zu')
net.pages[('10.1.1.4', 80, '*')] = cpage
go('c.local/a')
check(bstr(0xFC00) == b'A', 'Seite A')
for k in range(5): key(0x0A)
pa = w('PAGE'); print('PAGE A', pa)
go('c.local/b')
check(bstr(0xFC00) == b'B' and CNT == {'/a': 1, '/b': 1}, 'Seite B (%r)' % CNT)
key(0x08); idle(2)                                  # Pfeil links: zurueck
print(CNT, bstr(0xFC00), w('PAGE'), bstr(0xF800))
check(bstr(0xFC00) == b'A', 'zurueck: Seite A')
check(CNT.get('/a') == 1, 'ohne neue Anfrage an den Server (%r)' % CNT)
check(w('PAGE') == pa and w('NLINES') > 40, 'Bildlage und Zeilen wieder da (PAGE %d, %d Zeilen)' % (w('PAGE'), w('NLINES')))
check(bstr(0xF800) == b'http://c.local/a', 'Adresszeile: %r' % bstr(0xF800))
render(cpu, 'tbrw_3.png', 3)
key(0x12); idle(2)                                   # Strg-R: neu laden geht weiter ins Netz
check(CNT.get('/a') == 2, 'Strg-R laedt neu (%r)' % CNT)

# verborgene Teile
HID = (b'<title>Versteckt</title><p>Sichtbar eins.</p>'
       b'<div style="display: none"><p>GEHEIM1</p><div><p>GEHEIM2</p></div><p>GEHEIM3</p></div>'
       b'<p>Sichtbar zwei.</p><nav hidden><ul><li>MENUE</li></ul></nav>'
       b'<span aria-hidden="true">SYMBOL</span><p style="border:none">Sichtbar drei.</p>'
       b'<img hidden src="x.gif" alt="BILD"><p>Sichtbar vier.</p>')
net.pages[('10.1.1.2', 80, '/hid.html')] = H + HID
go('test.local/hid.html')
t = txt(); print(t)
check(all(x in t for x in (b'Sichtbar eins', b'Sichtbar zwei', b'Sichtbar drei', b'Sichtbar vier')), 'sichtbarer Text da (auch nach verschachtelten div und <img hidden>)')
check(not any(x in t for x in (b'GEHEIM', b'MENUE', b'SYMBOL')), 'display:none, hidden, aria-hidden ausgeblendet')

print('ALLES OK' if twbase.ok else 'FEHLER')

# JPEG/PNG ueber wsrv.nl als GIF
from PIL import Image
import io
def mkgif2(w, h):
    im = Image.new('P', (w, h)); im.putpalette([0, 0, 0, 255, 0, 0, 0, 0, 255] + [255] * 759)
    px = im.load()
    for y in range(h):
        for x in range(w): px[x, y] = (x // 8 + y // 8) % 3
    b = io.BytesIO(); im.save(b, 'GIF'); return b.getvalue()
WS = []
net.dns['wsrv.nl'] = '10.1.1.5'
def wsrv(d):
    if d is None: return b''
    WS.append(d.split(b'\r\n')[0])
    return (b'HTTP/1.0 200 OK\r\nContent-Type: image/gif\r\n\r\n' + mkgif2(120, 80), 'zu')
net.pages[('10.1.1.5', 80, '*')] = wsrv
net.pages[('10.1.1.2', 80, '/bild.html')] = H + (b'<title>Fotos</title><p>Oben</p><img src="fotos/katze.JPG" alt="Katze">'
    b'<p>Mitte</p><img src="https://cdn.test/a.png?v=2&x=1"><p>Unten</p>')
go('test.local/bild.html'); idle(6)
print(WS)
check(len(WS) == 2, 'zwei Bilder ueber wsrv.nl geholt')
check(WS and WS[0].startswith(b'GET /?url=test.local/fotos/katze.JPG&w=160&h=100&output=gif&n=1 '), 'JPEG: relative Adresse aufgeloest')
check(len(WS) > 1 and WS[1].startswith(b'GET /?url=ssl:cdn.test/a.png%3Fv=2%26x=1&w=160'), 'PNG ueber https: ssl:, ? und & verschluesselt')
check(w('IMGN') == 2 and cpu.rd16(ADDR + lbl['IMGH']) > 0, 'Bild in der Seite (Hoehe %d)' % cpu.rd16(ADDR + lbl['IMGH']))
render(cpu, 'tbrw_4.png', 3)

print('ALLES OK' if twbase.ok else 'FEHLER')

# Zentrieren
CEN = (b'<title>Mitte</title><center><h1>Titel</h1></center><p>Links steht dieser Text.</p>'
       b'<p align="center">Kurz</p><div style="text-align: center">Auch mittig</div><p>Wieder links.'
       b'<p align=center>Ohne Ende<p>Danach links</p>')
net.pages[('10.1.1.2', 80, '/mitte.html')] = H + CEN
go('test.local/mitte.html')
nwb = w('NWB') << 16
def lfl(i): return cpu.mem[nwb + 0xC800 + i * 6 + 2]
def lines():
    out = []; n = w('NLINES')
    for i in range(n):
        o = cpu.rd16(nwb + 0xC800 + 6 * i); e = cpu.rd16(nwb + 0xC800 + 6 * i + 6) if i + 1 < n else w('TXTEND')
        out.append(''.join(chr(c) for c in cpu.mem[nwb + o:nwb + e] if c >= 0x20))
    return out
L = lines(); print(L, [lfl(i) >> 3 for i in range(w('NLINES'))])
off = {}
for i, l in enumerate(L):
    if l.strip(): off[l.strip()] = lfl(i) >> 3
print(off)
check(off.get('Titel', 0) > 10 and off.get('Kurz', 0) > 10 and off.get('Auch mittig', 0) > 5 and off.get('Ohne Ende', 0) > 5, '<center>, align=center, text-align:center, <p> ohne Ende: zentriert')
check(off.get('Links steht dieser Text.') == 0 and off.get('Wieder links.') == 0 and off.get('Danach links') == 0, 'normale Absaetze links')
render(cpu, 'tbrw_5.png', 3)

# Ladeanzeige in Prozent (Daten kommen in Happen)
BIG = b'<title>Gross</title>' + b''.join(b'<p>Zeile %d mit Text zum Laden.</p>' % i for i in range(300))
net.pages[('10.1.1.2', 80, '/gross.html')] = b'HTTP/1.0 200 OK\r\nContent-Type: text/html\r\nContent-Length: %d\r\n\r\n' % len(BIG) + BIG
SEEN = []
oldtr = chip.trickle
def tr():
    oldtr()
    if w('STXK') == 3: SEEN.append(w('STNUM'))
chip.trickle = tr
chip.TRICKLE = 512
go('test.local/gross.html'); idle(4)
chip.TRICKLE = 0
pc = sorted(set(SEEN)); print('Prozent', pc[:5], '...', pc[-5:], len(pc))
check(len(pc) > 5 and pc[0] < 20 and pc[-1] >= 90, 'Prozent steigt beim Laden (%d Stufen)' % len(pc))
check(bstr(0xFC00) == b'Gross', 'Seite geladen')

# Menue fuer Links (Wahltaste + Klick)
LNKREQ = []
def lsrv(d):
    if d is None: return b''
    p = d.split(b' ')[1].decode(); LNKREQ.append(p)
    if p == '/links': return (H + b'<title>Links</title><a href="/ziel.txt">Zieldatei</a> und mehr Text.', 'zu')
    return (b'HTTP/1.0 200 OK\r\nContent-Type: text/plain\r\n\r\nInhalt der Zieldatei', 'zu')
net.dns['l.local'] = '10.1.1.6'
net.pages[('10.1.1.6', 80, '*')] = lsrv
go('l.local/links')
check(bstr(0xFC00) == b'Links', 'Seite mit Link')
def optclick(h, v):
    cpu.events += [(0, h, v, 0), (1, h, v, 0, 0x0800), (2, h, v, 0, 0x0800)]
    run(cpu, 3_000_000)
X5LM = 0x300000
def lm(n): return cpu.rd16(X5LM + lbl[n])
optclick(20, 41)
print('Menue bei', lm('LMX'), lm('LMY'))
check(lm('LMX') > 0, 'Menue offen')
render(cpu, 'tbrw_6.png', 3)
mx, my = lm('LMX'), lm('LMY')
# "Adresse kopieren" (3. Eintrag)
cpu.events += [(0, mx + 20, my + 2 + 2 * 11 + 4, 0), (1, mx + 20, my + 2 + 2 * 11 + 4, 0), (2, mx + 20, my + 2 + 2 * 11 + 4, 0)]
settle(); settle()
print('Ablage', w('EDCLEN'))
check(w('EDCLEN') == len(b'http://l.local/ziel.txt'), 'Adresse kopiert (Ablage des Editors)')
check(LNKREQ == ['/links'], 'nichts geladen')
# "Ziel speichern" (2. Eintrag)
n0 = len(FILES)
optclick(20, 41)
cpu.events += [(0, mx + 20, my + 2 + 11 + 4, 0), (1, mx + 20, my + 2 + 11 + 4, 0), (2, mx + 20, my + 2 + 11 + 4, 0)]
settle(); idle(3)
k = [x for x in FILES if 'ZIEL' in x.upper()]; print(k, LNKREQ)
check(k and b'Inhalt der Zieldatei' in FILES[k[0]], 'Ziel gespeichert nach Downloads')
print('nach dem Speichern:', bstr(0xFC00))
# "Link oeffnen" (1. Eintrag)
optclick(20, 41)
cpu.events += [(0, mx + 20, my + 2 + 4, 0), (1, mx + 20, my + 2 + 4, 0), (2, mx + 20, my + 2 + 4, 0)]
settle(); idle(3)
check(LNKREQ[-1] == '/ziel.txt' and w('WSAVE') == 0, 'Link oeffnen laedt das Ziel')

# Lange Seite: Weiterlesen
LONG2 = b'<title>Roman</title>' + b''.join(b'<p>Kapitel %04d: Es war einmal ein langer Text, der nicht in den Puffer passt.</p>' % i for i in range(400))
net.pages[('10.1.1.2', 80, '/roman.html')] = H + LONG2
go('test.local/roman.html')
t1 = txt(); print(len(t1), t1[-80:])
check(b'Weiterlesen' in t1 and b'Kapitel 0000' in t1, 'Teil 1 mit Link Weiterlesen')
last1 = int(t1[t1.rindex(b'Kapitel ') + 8:t1.rindex(b'Kapitel ') + 12])
p1 = w('WPART'); print('Teil 1 bis Kapitel', last1, 'WPART', p1)
go('about:zweiter')
t2 = txt(); print(t2[:120])
first2 = int(t2[t2.index(b'Kapitel ') + 8:t2.index(b'Kapitel ') + 12])
print('Teil 2 ab Kapitel', first2)
check(bstr(0xFC00) == b'Roman' and last1 - 1 <= first2 <= last1 + 1, 'Teil 2 setzt dort fort, wo Teil 1 endete (%d -> %d)' % (last1, first2))
check(b'Kapitel 0000' not in t2, 'Teil 2 ohne den Anfang')
check(bstr(0xF800) == b'http://test.local/roman.html', 'Adresse bleibt die Seite')
key(0x08); idle(2)
check(b'Kapitel 0000' in txt(), 'Zurueck: wieder Teil 1')

# Apfel-V: Ablage (vom Link-Menue kopiert) in die Adresszeile
print('Ablage', w('EDCLEN'))
key(ord('v'), 0x0100)
check(bstr(0xF800) == b'http://l.local/ziel.txt' and w('ADRFOC') == 1, 'Apfel-V: Adresse aus der Ablage (%r)' % bstr(0xF800))
key(0x0D); idle(2)
check(LNKREQ[-1] == '/ziel.txt', 'Return laedt die eingefuegte Adresse')

# Fettschrift aus style
net.pages[('10.1.1.2', 80, '/fett.html')] = H + (b'<title>Fett</title><p>Normal <span style="font-weight: bold">FETT1</span> normal '
    b'<b>FETT2</b> und <strong style="color:red">FETT3</strong> <div style="font-weight:700">FETT4</div><p>Ende normal</p>')
go('test.local/fett.html')
t = txt(); print(t)
check(b'\x11 FETT1\x10' in t and b'\x11\nFETT4\x10' in t.replace(b'\x11\x11',b'\x11'), 'font-weight:bold / 700 aus style fett')
check(t.count(b'\x10') == t.count(b'\x11'), 'Fett wird wieder ausgeschaltet')

# Gemini ueber portal.mozz.us
GM = []
net.dns['portal.mozz.us'] = '10.1.1.7'
def gm(d):
    if d is None: return b''
    GM.append(d.split(b'\r\n')[0])
    return (H + b'<title>Gemini-Kapsel</title><p>Willkommen im Geminiversum</p>', 'zu')
net.pages[('10.1.1.7', 80, '*')] = gm
go('gemini://gem.test/start.gmi')
print(GM, bstr(0xF800))
check(GM and GM[0] == b'GET /gemini/gem.test/start.gmi HTTP/1.0', 'gemini:// ueber portal.mozz.us')
check(bstr(0xFC00) == b'Gemini-Kapsel', 'Gemini-Seite angezeigt')

# Kurzformen: wiki Begriff, wetter Ort
FF = []
net.dns['frogfind.com'] = '10.1.1.8'
def ff(d):
    if d is None: return b''
    FF.append(d.split(b'\r\n')[0])
    return (H + b'<title>Wiki</title><p>Artikel</p>', 'zu')
net.pages[('10.1.1.8', 80, '*')] = ff
go('wiki Apple IIgs')
print(FF)
check(FF and FF[-1] == b'GET /read.php?a=https://de.wikipedia.org/wiki/Apple_IIgs HTTP/1.0', 'wiki Begriff -> Wikipedia ueber FrogFind')
check(bstr(0xFC00) == b'Wiki', 'Wiki-Seite angezeigt')
go('wiki Brot & Butter')
print(FF[-1])
check(FF[-1] == b'GET /read.php?a=https://de.wikipedia.org/wiki/Brot_%2526_Butter HTTP/1.0', 'wiki: & kodiert')
WT = []
net.dns['wttr.in'] = '10.1.1.9'
def wt(d):
    if d is None: return b''
    WT.append(d.split(b'\r\n')[0])
    return (H + b'<title>Wetter</title><pre>Sonnig</pre>', 'zu')
net.pages[('10.1.1.9', 80, '*')] = wt
go('wetter Bad Homburg')
idle(4)
print(WT, bstr(0xF800))
check(WT and b'Bad+Homburg' in WT[-1], 'wetter Ort -> wttr.in')

# Farben aus CSS und <font color>
net.pages[('10.1.1.2', 80, '/farbe.html')] = H + (b'<title>Farbe</title><p style="color: red">ROT</p><p>schwarz</p>'
    b'<font color="#0000ff">BLAU</font> <span style="background-color:yellow">NICHT</span> <b style="color:Green;font-weight:bold">GRUEN</b>'
    b'<div style="color:#800000"><p>DUNKEL<span style="color:navy">NAVY</span>WIEDER</p></div>')
go('test.local/farbe.html')
t = txt(); print(t)
check(b'\x12\x07ROT\x12\x00' in t, 'style color: red')
check(b'\x12\x04\n\nBLAU\x12\x00' in t, 'font color=#0000ff')
check(b'\x12' not in t[t.index(b'BLAU') + 6:t.index(b'NICHT') + 5], 'background-color zaehlt nicht')
check(b'\x12\x05' in t[t.index(b'GRUEN') - 4:t.index(b'GRUEN')], 'Name gross geschrieben')
i = t.index(b'NAVY'); check(t[i - 2:i] == b'\x12\x0d' and t[i + 4:i + 6] == b'\x12\x02', 'verschachtelt: navy, danach wieder dunkelrot')
render(cpu, 'tbrw_col.png', 3)

# Reiter: Strg-T, Strg-N, Strg-W
X4 = 0x300000
def w4(n): return cpu.rd16(X4 + lbl[n])
go('test.local/farbe.html')
t1 = bstr(0xFC00)
nreq = len(net.requests)
key(0x14); idle(4)
print('Reiter', w4('TBNUM'), w4('TBCUR'), bstr(0xFC00))
check(w4('TBNUM') == 2 and w4('TBCUR') == 1 and bstr(0xFC00) != t1, 'Strg-T: neuer Reiter mit der Startseite')
render(cpu, 'tbrw_tab1.png', 3)
key(0x0E); idle(2)
check(w4('TBCUR') == 0 and bstr(0xFC00) == t1, 'Strg-N: zurueck zum ersten Reiter (%s)' % bstr(0xFC00))
check(not any(b'farbe.html' in r for (_, r) in net.requests[nreq:]), 'aus dem Speicher, ohne neue Anfrage')
render(cpu, 'tbrw_tab2.png', 3)
key(0x17); idle(2)
check(w4('TBNUM') == 0 and bstr(0xFC00) != t1, 'Strg-W: Reiter zu, der andere bleibt')

# Datei hochladen (multipart/form-data)
import t3
t3.FILES[':SYSTEM.DISK:TEST.TXT'] = b'Inhalt 123\r\nZweite Zeile'
t3.FS[':SYSTEM.DISK'].append(('TEST.TXT', 0x04))
UPR = []
def upsrv(req):
    UPR.append(req); return H + b'<title>Hochgeladen</title><p>ok</p>'
net.dns['up.local'] = '10.1.1.12'
net.pages[('10.1.1.12', 80, '/up')] = upsrv
net.pages[('10.1.1.2', 80, '/up.html')] = H + (b'<title>Upload</title><form action="http://up.local/up" method="post" enctype="multipart/form-data">'
    b'<input name="titel" value="Hallo"> <input type="file" name="datei"> <input type="submit" value="Senden"></form>')
go('test.local/up.html')
print('Titel', bstr(0xFC00), w('HNFLD'), bstr(0xF800)); check(w('HNFLD') == 3, 'drei Felder')
path = b':SYSTEM.DISK:TEST.TXT'
cpu.mem[nwb + 0xC210 + 100 + 34] = len(path); cpu.mem[nwb + 0xC210 + 100 + 35:nwb + 0xC210 + 100 + 35 + len(path)] = path
setw('FFOC', 0)                  # Schreibmarke ins erste Feld
key(0x0D); idle(6)
print(UPR[:1])
r = UPR[0] if UPR else b''
check(r.startswith(b'POST /up HTTP/1.0\r\nHost: up.local\r\n') and b'Content-Type: multipart/form-data; boundary=GSOS95-U' in r, 'POST multipart')
body = r.split(b'\r\n\r\n', 1)[1] if b'\r\n\r\n' in r else b''
import re
cl = re.search(rb'Content-Length: (\d+)', r)
check(cl and int(cl.group(1)) == len(body), 'Content-Length stimmt (%s / %d)' % (cl and cl.group(1), len(body)))
check(b'name="titel"\r\n\r\nHallo\r\n' in body and b'name="datei"; filename="TEST.TXT"\r\n' in body and b'Inhalt 123\r\nZweite Zeile\r\n--GSOS95-U--\r\n' in body, 'Teile: Feld und Datei')
check(bstr(0xFC00) == b'Hochgeladen', 'Antwort angezeigt')
print('ALLES OK' if twbase.ok else 'FEHLER')
