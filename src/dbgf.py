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
# Formular: Passwort, Ankreuz- und Optionsfelder
FORM = (b'<title>Formular</title><form action="/send" method="get">Name <input name="u"> '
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
    REQ.append(d); return H + b'<title>Danke</title><p>ok</p>'
net.pages[('10.1.1.2', 80, '*')] = send
go('test.local/form.html')
print(bstr(0xFC00), w('HNFLD'), w('HNF'), txt()[:300])
render(cpu,'dbgf.png',3)
