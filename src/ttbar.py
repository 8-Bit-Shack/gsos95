# Titelleiste: Doppelklick auf das linke Ende schliesst das Fenster (von Rob Perissi),
# Doppelklick weiter rechts vergroessert wie bisher
exec(open('tw1.py').read().split("# 1) Schnellstart")[0])
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
for i in range(7): key(0x0A)
key(0x0D)                                   # Webserver-Fenster (klein, verschiebbar)
n0 = w('NWIN')
check(n0 >= 1 and cpu.rd16(cpu.D + 0xB4) == 43, 'Fenster offen')
def dbl(h, v):
    cpu.events += [(0, h, v, 0)]; settle()
    cpu.events += [(1, h, v, 0), (2, h, v, 0), (1, h, v, 0), (2, h, v, 0)]; settle(); settle()
def top():
    i = w('NWIN') - 1
    r = ADDR + lbl['wrecs'] + 298 * i
    return [cpu.rd16(r + k) for k in (2, 4, 22, 24)]
x, y, ww, hh = top()
print('Fenster', x, y, ww, hh)
dbl(x + 60, y + 5)                 # Mitte der Titelleiste: groesser, bleibt offen
check(w('NWIN') == n0, 'Doppelklick in der Mitte schliesst nicht')
x, y, ww, hh = top()
print("nach Vergroessern", top()); dbl(x + 4, y + 5)
check(w('NWIN') == n0 - 1, 'Doppelklick links in der Titelleiste schliesst (%d -> %d)' % (n0, w('NWIN')))
print('ALLES OK' if ok else 'FEHLER')
