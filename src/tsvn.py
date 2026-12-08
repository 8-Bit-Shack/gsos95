# 2.1.67: Schiffe versenken im Netz (Gegenstelle nachgebildet)
exec(open('tw1.py').read().split("# 1) Schnellstart")[0])
X6 = 0x330000
def w6(n): return cpu.rd16(X6 + lbl[n])
def b6(n, i): return cpu.mem[X6 + lbl[n] + i]
def pstr(n): a = X6 + lbl[n]; return bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]])
def idle(n=3):
    for _ in range(n): settle(); cpu.events.append((0, 200, 150, 0)); settle()
got = []
def anna(data):
    if data: got.append(data)
    return None
net.pages[('10.0.2.70', 6502, '*')] = anna
net.peers = {'10.0.2.70': b'GSOS95-HIER\rAnna\rC\r'}
def msg(cmd): return b'GSOS95-SPIEL\rAnna\r' + cmd + b'\r'
# Netzwerkumgebung, Anna waehlen, Spiel
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
for i in range(9): key(0x0A)
key(0x0D); idle(); cpu.tickofs = 300; idle(3)
dx, dy = [(v ^ 0x8000) - 0x8000 for v in (cpu.rd16(cpu.D + 8), cpu.rd16(cpu.D + 10))]
click(dx + 40 + 10 + 60 + 25, dy + 16 + 32 + 10)          # Anna (Platz 1)
check(w6('NBSEL') == 1, 'Anna gewaehlt (%d)' % w6('NBSEL'))
click(dx + 40 + 192 + 20, dy + 16 + 16 + 5)                # Knopf Spiel
idle()
print(got)
check(w('WIN') == 46 and w6('SVNET') == 1 and w6('SVST') == 1, 'Spielfenster, warte auf Anna')
check(got and got[-1] == b'GSOS95-SPIEL\rIIgs\rE\r', 'Einladung gesendet')
chip.client(3, msg(b'J'), ip='10.0.2.70'); idle()
check(w6('SVST') == 2, 'angenommen: wir beginnen')
render(cpu, 'tsvn_a.png', 3)
# Schuss auf B3 (x=1, y=3)
dx, dy = [(v ^ 0x8000) - 0x8000 for v in (cpu.rd16(cpu.D + 8), cpu.rd16(cpu.D + 10))]
click(dx + 40 + 136 + 11 + 5, dy + 16 + 28 + 27 + 4); idle()
print(got[-1:])
check(got[-1] == msg(b'S13').replace(b'Anna', b'IIgs'), 'Schuss S13 gesendet')
check(w6('SVST') == 3, 'warte auf Ergebnis')
chip.client(3, msg(b'R131'), ip='10.0.2.70'); idle()
check(b6('SVEN', 31) == 2 and w6('SVST') == 2, 'Treffer: rot, noch einmal')
click(dx + 40 + 136 + 22 + 5, dy + 16 + 28 + 27 + 4); idle()
chip.client(3, msg(b'R232'), ip='10.0.2.70'); idle()
check(b6('SVEN', 31) == 3 and b6('SVEN', 32) == 3, 'versenkt: beide Felder schwarz')
click(dx + 40 + 136 + 99 + 5, dy + 16 + 28 + 81 + 4); idle()
chip.client(3, msg(b'R990'), ip='10.0.2.70'); idle()
check(b6('SVEN', 99) == 1 and w6('SVST') == 3, 'Wasser: Anna ist dran')
# Anna schiesst auf ein Schiff und ins Wasser
ship = next(i for i in range(100) if b6('SVME', i) & 0x0F)
water = next(i for i in range(100) if not b6('SVME', i))
chip.client(3, msg(b'S%d%d' % (ship % 10, ship // 10)), ip='10.0.2.70'); idle()
print(got[-1:])
check(got[-1] == b'GSOS95-SPIEL\rIIgs\rR%d%d1\r' % (ship % 10, ship // 10), 'Antwort Treffer')
check(w6('SVST') == 3, 'Anna bleibt dran')
chip.client(3, msg(b'S%d%d' % (water % 10, water // 10)), ip='10.0.2.70'); idle()
check(got[-1].endswith(b'0\r') and w6('SVST') == 2, 'Wasser: wir sind dran')
render(cpu, 'tsvn_b.png', 3)
# Aufgeben durch Anna
chip.client(3, msg(b'A'), ip='10.0.2.70'); idle()
check(w6('SVST') == 7, 'Anna hat aufgegeben')
# Einladung von Ben bei geschlossenem Fenster: Fenster springt auf, J zurueck
key(0x1B); idle()
while w('NWIN'): key(0x1B); idle()
bgot = []
net.pages[('10.0.2.71', 6502, '*')] = lambda d: (bgot.append(d) if d else None)
chip.client(3, b'GSOS95-SPIEL\rBen\rE\r', ip='10.0.2.71'); idle(4)
check(w('WIN') == 46 and w6('SVST') == 3 and pstr('SVOPN') == b'Ben', 'Einladung von Ben: Fenster offen, Ben beginnt')
check(bgot and bgot[-1] == b'GSOS95-SPIEL\rIIgs\rJ\r', 'J an Ben gesendet')
print('ALLES OK' if ok else 'FEHLER')
