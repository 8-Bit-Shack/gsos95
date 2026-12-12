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
EVIL1 = b'HTTP/1.1 302 Found\r\nLocation: about:proxy=10.9.9.9\r\nContent-Length: 0\r\n\r\n'
EVIL2 = b'HTTP/1.1 302 Found\r\nLocation: ftp://10.1.1.1/x?put=*:System:GSOS95.NET\r\nContent-Length: 0\r\n\r\n'
REDIR = b'HTTP/1.1 301 Moved\r\nLocation: /page2\r\nContent-Length: 0\r\n\r\n'
net.pages[('10.1.1.1', 80, '/')] = PAGE1
net.pages[('10.1.1.1', 80, '/page2')] = PAGE2
net.pages[('10.1.1.1', 80, '/alt')] = REDIR
net.pages[('10.1.1.1', 80, '/e1')] = EVIL1
net.pages[('10.1.1.1', 80, '/e2')] = EVIL2
def boot():
    cpu = boot_app(ADDR)
    cpu.hnext = 0x0A0000
    def settle(maxn=40_000_000):
        run(cpu, 30)
        while True:
            if run(cpu, maxn, stop_at=ML) and not cpu.events: break
        __import__('t3').ms_hook(cpu, lbl, ADDR, run, ML)   # 2.1.95: MUSTRESS=1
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

# 1) Schnellstart: Internet -> Startseite
click(101, 193)
check(w('WIN') == 21, 'Browserfenster offen (WIN=%d)' % w('WIN'))
check(bstr(0xFC00) == b'GS/OS95 Internet', 'Titel der Startseite: %r' % bstr(0xFC00))
L = lines()
check(any('FrogFind' in l for l in L) and w('NLINES') > 10, 'Startseite hat %d Zeilen' % w('NLINES'))
render(cpu, 'tw1a.png', 3)
print('\n'.join(L[:14]))

# 2) Adresse tippen -> DHCP, DNS, HTTP
typ('frogfind.com'); key(0x0D)
print('Log:', [x for x in net.log if x[0] in ('dhcp', 'dns', 'connect', 'udp')])
check(('dhcp', 1) in net.log and ('dhcp', 3) in net.log, 'DHCP DISCOVER/REQUEST')
check(bytes(cpu.mem[ADDR + lbl['NCUR']:ADDR + lbl['NCUR'] + 16]) == bytes([10,0,2,15,255,255,255,0,10,0,2,2,10,0,2,3]), 'Adressen per DHCP')
check(('dns', 'frogfind.com') in net.log, 'DNS-Anfrage')
req = net.requests[-1][1] if net.requests else b''
print(req.decode())
check(req.startswith(b'GET / HTTP/1.0\r\nHost: frogfind.com\r\n'), 'HTTP-Anfrage')
check(bstr(0xFC00) == b'FrogFind!', 'Titel %r' % bstr(0xFC00))
check(bstr(0xFD80) == b'http://frogfind.com/', 'Adresse %r' % bstr(0xFD80))
L = lines()
print('\n'.join(L))
T = '\n'.join(L)
check('nein' not in T and 'color' not in T, 'script/style ausgeblendet')
check('Grüße aus Köln & "Anführung" - fertig.' in ' '.join(x.strip() for x in L), 'UTF-8, Entitaeten')
check('<Seite zwei>' in T and '<Andere>' in T, 'Links')
check('Kommentar' not in T, 'Kommentar')
check('  a  b' in T and '  c' in T, 'pre')
check('----' in T, 'Trennlinie')
check(bstr(0xFC00) == b'FrogFind!', 'Seite geladen: %r' % bstr(0xFC00))
# Weiterleitung auf about:... wird nicht ausgefuehrt
typ('frogfind.com/e1'); key(0x0D)
T = '\n'.join(lines())
print(bstr(0xFD80), T[:200])
px = bytes(cpu.mem[ADDR + lbl['NPREF'] + 106:ADDR + lbl['NPREF'] + 130])
check(b'10.9.9.9' not in px, 'about:proxy= nicht ausgefuehrt (%r)' % px)
check('gesperrt' in T or 'blocked' in T, 'Hinweis: Weiterleitung gesperrt')
# Weiterleitung auf ftp://...?put= laedt nichts hoch
n0 = len(net.log)
typ('frogfind.com/e2'); key(0x0D)
T = '\n'.join(lines())
check(not any(e[0] == 'connect' and e[2] == 21 for e in net.log[n0:]), 'keine FTP-Verbindung')
check('gesperrt' in T or 'blocked' in T, 'Hinweis bei ftp://')
# gewoehnliche Weiterleitung geht weiter
typ('frogfind.com/alt'); key(0x0D)
check(bstr(0xFD80) == b'http://frogfind.com/page2', 'Weiterleitung http: %r' % bstr(0xFD80))
check(any('Seite zwei, chunked.' in l for l in lines()), 'Seite zwei angezeigt')
print('ALLES OK' if ok else 'FEHLER')
