# JavaScript: onload, onclick, javascript:-Links, alert/confirm, onsubmit, location
exec(open('tw1.py').read().split("# 1) Schnellstart")[0])
P = (b'HTTP/1.0 200 OK\r\nContent-Type: text/html\r\n\r\n<title>Ev</title>'
     b'<body onload="document.forms[0].a.value=\'geladen\'">'
     b'<form name=f action="/s" onsubmit="return pruef()">'
     b'<input name=a value=x><br><input type=button value="Klick" onclick="this.form.a.value=\'geklickt\'">'
     b'<input type=submit value=Los></form>'
     b'<p><a href="javascript:alert(\'Hallo IIgs\')">Alarm</a></p><p><a href="/z" onclick="return false">nein</a></p>'
     b'<p><a href="javascript:location.href=\'/y\'">geh</a></p><p><a href="/z" onclick="return confirm(\'Wirklich?\')">frag</a></p>'
     b'<script>function pruef(){ if (document.f.a.value==\'\') { alert(\'Feld ist leer!\'); return false; } return true; }</script>')
net.pages[('10.1.1.1', 80, '/e')] = P
net.pages[('10.1.1.1', 80, '/y')] = b'HTTP/1.0 200 OK\r\n\r\n<title>Ypsilon</title>ok'
net.pages[('10.1.1.1', 80, '/z')] = b'HTTP/1.0 200 OK\r\n\r\n<title>Zett</title>ok'
net.pages[('10.1.1.1', 80, '/s?a=geklickt')] = b'HTTP/1.0 200 OK\r\n\r\n<title>Gesendet</title>ok'
click(101, 193)
typ('frogfind.com/e'); key(0x0D)
print(lines())
render(cpu, 'tjs2a.png', 3)
def fld(i):
    b = bank(); o = 0xC210 + 100 * i + 34
    return bytes(cpu.mem[b + o + 1:b + o + 1 + cpu.mem[b + o]])
print('Titel', bstr(0xFC00))
check(fld(0) == b'geladen', 'onload setzt Feldwert (%r)' % fld(0))
click(29, 51)
check(fld(0) == b'geklickt', 'onclick eines Knopfs (%r)' % fld(0))
n0 = len(net.requests)
check(bstr(0xFC00) == b'Ev', 'Knopf type=button schickt nicht ab')
# alert: Klick, dann laeuft das Meldungsfenster
def press(h, v):
    cpu.events += [(0, h, v, 0)]; run(cpu, 3_000_000)
    cpu.events += [(1, h, v, 0), (2, h, v, 0)]; run(cpu, 20_000_000)
press(25, 71)
render(cpu, 'tjs2b.png', 3)
inloop = not run(cpu, 2_000_000, stop_at=ML)
check(inloop, 'Meldungsfenster wartet')
cpu.events.append((3, 160, 100, 0x0D, 0)); settle()
render(cpu, 'tjs2c.png', 3)
check(bstr(0xFC00) == b'Ev', 'nach alert noch dieselbe Seite')
click(24, 91)                          # onclick="return false"
check(bstr(0xFC00) == b'Ev', 'return false haelt den Link an')
click(23, 111)                          # javascript:location.href
check(bstr(0xFC00) == b'Ypsilon', 'location.href laedt (%r)' % bstr(0xFC00))
wx = cpu.rd16(ADDR + lbl['wrecs'] + 2); wy = cpu.rd16(ADDR + lbl['wrecs'] + 4)
click(wx + 11, wy + 27)                 # Zurueck
check(bstr(0xFC00) == b'Ev', 'zurueck auf der Seite')
press(24, 131)                          # confirm -> Abbrechen (Esc)
render(cpu, 'tjs2d.png', 3)
cpu.events.append((3, 160, 100, 0x1B, 0)); settle()
check(bstr(0xFC00) == b'Ev', 'confirm abgebrochen: bleibt')
press(24, 131)                          # confirm -> OK
cpu.events.append((3, 160, 100, 0x0D, 0)); settle()
check(bstr(0xFC00) == b'Zett', 'confirm OK: Link folgt (%r)' % bstr(0xFC00))
click(wx + 11, wy + 27)
check(bstr(0xFC00) == b'Ev', 'wieder zurueck')
# Formular: Feld leeren, Los -> alert, nicht senden
b = bank(); cpu.mem[b + 0xC210 + 34] = 0
n0 = len(net.requests)
press(58, 51)
render(cpu, 'tjs2e.png', 3)
cpu.events.append((3, 160, 100, 0x0D, 0)); settle()
check(len(net.requests) == n0 and bstr(0xFC00) == b'Ev', 'onsubmit verhindert das Senden')
click(29, 51)                           # Klick setzt "geklickt"
click(58, 51)                           # Los
check(bstr(0xFC00) == b'Gesendet', 'onsubmit erlaubt das Senden (%r)' % bstr(0xFC00))
print('ALLES OK' if ok else 'FEHLER')
