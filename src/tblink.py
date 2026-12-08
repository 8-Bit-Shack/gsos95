# 2.2.1: Eingabemarke im GS Messenger blinkt, ohne den Mauszeiger zu verstecken
exec(open('tw1.py').read().split("# 1) Schnellstart")[0])
X10 = 0x370000
def v10(n): return cpu.rd16(X10 + lbl[n])
D = lambda o: cpu.rd16(cpu.D + o)
def idle(n=12):
    for i in range(n): run(cpu, 200_000); settle()
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
for i in range(10): key(0x0A)
key(0x0D); idle(4)
check(w('WIN') == 65, 'Messenger offen (WIN %d)' % w('WIN'))
SH = set()
def probe(mx, my, n=40):
    print('vorher', 'CURVIS', D(0xBC), 'MX', D(0xAA), D(0xAC))
    cpu.events.append((0, mx, my, 0)); settle(); settle()
    print('nachher', 'CURVIS', D(0xBC), 'MX', D(0xAA), D(0xAC))
    CH = ADDR + lbl['cur_hide']; hides = [0]; o = cpu.step; RR = ADDR + lbl['redraw_rect']; RL = []
    def st2():
        if ((cpu.PBR << 16) | cpu.PC) == CH and D(0xBC): hides[0] += 1
        if ((cpu.PBR << 16) | cpu.PC) == RR: RL.append((w('KL'),w('KR'),w('KT'),w('KB'),D(0xAE),D(0xB0),D(0xBC)))
        return o()
    cpu.step = st2; car = set(); cv = set(); SH.clear()
    for k in range(n):
        run(cpu, 100_000); settle(); car.add(v10('MSBLK')); cv.add(D(0xBC)); SH.add(bytes(cpu.mem[0xE12000+160*77+47:0xE12000+160*77+112]))
    cpu.step = o
    print('Bildzustaende', len(SH))
    print(mx, my, 'Marke', car, 'versteckt', hides[0], 'CURVIS', cv)
    return car, hides[0], cv
car, h, cv = probe(10, 40)
check(len(SH) == 2 and len(car) == 2 and h == 0 and cv == {1}, 'Zeiger weit weg: bleibt stehen, Marke blinkt')
render(cpu, '/tmp/blink1.png', 3)
car, h, cv = probe(150, 76)
check(len(car) == 2 and h > 0 and D(0xBC) == 1, 'Zeiger ueber dem Feld: Marke blinkt, Zeiger kommt wieder')
render(cpu, '/tmp/blink2.png', 3)
print('ALLES OK' if ok else 'FEHLER')
