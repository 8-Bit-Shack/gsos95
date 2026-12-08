# Browser: Lauftext, Blinken, Tabellen mit Rahmen, Bilder neben dem Text
exec(open('tw1.py').read().split("# 1) Schnellstart")[0])
exec(open('tw9.py').read().split("G1, im1")[0].split("exec(open('tw1.py')")[1].split('\n',1)[1])
X6 = 0x340000                          # JavaScript und Browser-Extras liegen in XCODE7
def w6(n): return cpu.rd16(X6 + lbl[n])
GA, ima, pala = mkgif(40, 30)
net.pages[('10.1.1.1', 80, '/a.gif')] = b'HTTP/1.0 200 OK\r\nContent-Type: image/gif\r\n\r\n' + GA
net.pages[('10.1.1.1', 80, '/b')] = (b'HTTP/1.0 200 OK\r\n\r\n<title>Neunziger</title>'
    b'<marquee>+++ Willkommen auf meiner Homepage +++ Willkommen auf meiner Homepage +++ Willkommen auf meiner Homepage +++</marquee>'
    b'<p>Hier <blink>NEU!</blink> und normal.</p>'
    b'<table border=1><tr><td>Name</td><td>Wert</td></tr><tr><td>Apple</td><td>IIgs</td></tr><tr><td>Takt</td><td>2,8 MHz</td></tr></table>'
    b'<p><img src="a.gif" align=left>Dieser Text steht rechts neben dem Bild und bricht dort um, bis das Bild zu Ende ist. '
    b'Danach geht er wieder ueber die ganze Breite des Fensters weiter, wie man es kennt.</p>'
    b'<p><img src="a.gif" align="right">Und hier steht das Bild rechts, der Text links daneben.</p><p>Ende</p>')
click(101, 193)
typ('frogfind.com/b'); key(0x0D)
settle()
b = bank()
L = lines()
for i, l in enumerate(L): print(i, cpu.mem[b + WB_LIN + 6 * i + 2], repr(l))
render(cpu, 'tbro_a.png', 3)
check(w6('BRON') == 3, 'Lauftext und Blinken erkannt (%d)' % w6('BRON'))
check(w6('BRTB') == 1, 'Tabelle 0 mit Rahmen (%d)' % w6('BRTB'))
check(w6('FLTN') == 2, 'zwei Bilder neben dem Text (%d)' % w6('FLTN'))
check(any('Willkommen' in l and 'Homepage +++ Willkommen' in l for l in L), 'Lauftext in einer Zeile')
m0 = w6('MQX')
for _ in range(8):
    run(cpu, 400_000); cpu.events.append((0, 300, 190, 0)); settle()
m1 = w6('MQX')
print('MQX', m0, m1, w6('MQW'))
check(m0 != m1, 'Lauftext bewegt sich')
render(cpu, 'tbro_b.png', 3)
ph = set()
for _ in range(12):
    run(cpu, 400_000); cpu.events.append((0, 300, 190, 0)); settle(); ph.add(w6('BRPH'))
check(ph == {0, 1}, 'Blinkphase wechselt (%r)' % ph)
render(cpu, 'tbro_c.png', 3)
for i in range(6): key(0x0A)
render(cpu, 'tbro_d.png', 3)
print('ALLES OK' if ok else 'FEHLER')
