# JavaScript 2: window.status, setTimeout/setInterval, onmouseover/onmouseout, Bildwechsel, Aufraeumen
exec(open('tw1.py').read().split("# 1) Schnellstart")[0])
exec(open('tw9.py').read().split("G1, im1")[0].split("exec(open('tw1.py')")[1].split('\n',1)[1])
X6 = 0x340000                          # JavaScript und Browser-Extras liegen in XCODE7
def w6(n): return cpu.rd16(X6 + lbl[n])
def s6(n): a = X6 + lbl[n]; return bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]])
GA, ima, pala = mkgif(40, 20)
GB, imb, palb = mkgif(60, 30)
for p, g in (('/a.gif', GA), ('/b.gif', GB)):
    net.pages[('10.1.1.1', 80, p)] = b'HTTP/1.0 200 OK\r\nContent-Type: image/gif\r\n\r\n' + g
net.pages[('10.1.1.1', 80, '/r')] = (b'HTTP/1.0 200 OK\r\n\r\n<title>Roll</title>'
    b'<script>var on = new Image(); on.src = "b.gif"; window.status = "Willkommen";'
    b'var n = 0, m = 0, h;'
    b'function tick() { n++; document.f.a.value = "t" + n; if (n < 3) setTimeout("tick()", 200); }'
    b'function iv() { m++; document.f.b.value = "i" + m; if (m == 2) clearInterval(h); }'
    b'setTimeout(tick, 100); h = setInterval(iv, 150);</script>'
    b'<form name=f><input name=a value=x><input name=b value=y></form>'
    b'<a href="/z" onmouseover="document.bild.src=on.src; window.status=\'Dr\xc3\xbcber\'; return true" '
    b'onmouseout="document.images[0].src=\'a.gif\'; window.status=\'\'"><img name=bild src="a.gif"></a>'
    b'<p><a href="/plain">Normaler Link</a></p>')
click(101, 193)
typ('frogfind.com/r'); key(0x0D)
settle()
def fld(i):
    b = bank(); o = 0xC210 + 100 * i + 34
    return bytes(cpu.mem[b + o + 1:b + o + 1 + cpu.mem[b + o]])
print('Status', s6('WSTAT'), w('STXK'), w('STMSG'))
check(s6('WSTAT') == b'Willkommen' and w('STXK') == 4, 'window.status beim Laden (%r)' % s6('WSTAT'))
render(cpu, 'tjs4a.png', 3)
n0 = sum(1 for r in net.requests if b'b.gif' in r[1])
print('b.gif geholt', n0, [cpu.rd16(ADDR + lbl['IMGH'] + 2 * i) for i in range(3)])
def wait(n):
    for _ in range(n):
        run(cpu, 400_000); cpu.events.append((0, 300, 190, 0)); settle()
wait(40)
print('Felder', fld(0), fld(1))
check(fld(0) == b't3', 'setTimeout mit Text und Funktion (%r)' % fld(0))
check(fld(1) == b'i2', 'setInterval + clearInterval (%r)' % fld(1))
check(n0 == 1, 'new Image().src laedt vorab (%d)' % n0)
check(s6('WSTAT') == b'Willkommen' and w('STXK') == 4, 'Statuszeile nach dem Vorladen (%r)' % s6('WSTAT'))
def move(h, v):
    cpu.events.append((0, h, v, 0)); settle(); run(cpu, 400_000); settle()
nreq = len(net.requests)
move(30, 55)                            # ueber das Bild im Link
IH = [cpu.rd16(ADDR + lbl['IMGH'] + 2 * i) for i in range(2)]
IW = [cpu.rd16(ADDR + lbl['IMGW'] + 2 * i) for i in range(2)]
print('Hover', s6('WSTAT'), IW, IH, w6('J7HL'))
render(cpu, 'tjs4b.png', 3)
check(IW[0] == 60 and IH[0] == 30, 'onmouseover tauscht das Bild (%dx%d)' % (IW[0], IH[0]))
check(s6('WSTAT') == b'Dr\x82ber' and w('STXK') == 4, 'onmouseover setzt window.status (%r)' % s6('WSTAT'))
check(len(net.requests) == nreq, 'vorgeladenes Bild ohne neue Anfrage')
move(200, 150)                          # weg
IH = [cpu.rd16(ADDR + lbl['IMGH'] + 2 * i) for i in range(2)]
check(IH[0] == 20, 'onmouseout: altes Bild zurueck (%d)' % IH[0])
check(len(net.requests) == nreq, 'altes Bild aus dem Speicher')
check(w('STMSG') == lbl['ws_ready'] and w('STXK') == 0, 'Statuszeile wieder Fertig')
render(cpu, 'tjs4c.png', 3)
move(40, 91)                            # normaler Link: Ziel in der Statuszeile
print('Link', s6('WSTAT'))
check(s6('WSTAT') == b'/plain' and w('STXK') == 4, 'Linkziel in der Statuszeile (%r)' % s6('WSTAT'))
render(cpu, 'tjs4d.png', 3)
move(200, 150)
check(w('STMSG') == lbl['ws_ready'], 'Link verlassen: Fertig')
# Aufraeumen: viele Texte ueber Zeitgeber (ohne GC waere der Heap nach ~70 Laeufen voll)
net.pages[('10.1.1.1', 80, '/gc')] = (b'HTTP/1.0 200 OK\r\n\r\n<title>GC</title>'
    b'<script>var s = "", k = 0, a = new Array(1, 2, "drei");'
    b'function g() { s = "x" + k + s.substring(0, 300); k++; a[0] = s.substring(0, 5); document.f.a.value = k + ":" + a[2];'
    b' if (k < 150) setTimeout(g, 16); }'
    b'setTimeout("g()", 16);</script><form name=f><input name=a value=0></form>')
click(101, 193)
typ('frogfind.com/gc'); key(0x0D)
settle()
for _ in range(60):
    wait(5)
    if fld(0) == b'150:drei': break
jb = (cpu.rd16(X6 + lbl['QJBANK']) & 0xFF) << 16
print('GC', fld(0), hex(cpu.rd16(jb + 0x220)))
check(fld(0) == b'150:drei', 'Heap aufgeraeumt, Werte bleiben (%r)' % fld(0))
print('ALLES OK' if ok else 'FEHLER')
