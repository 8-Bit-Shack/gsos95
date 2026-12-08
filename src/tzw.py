# 2.1.76: gemeinsame Zwischenablage zwischen zwei IIgs (Gegenstelle nachgebildet)
exec(open('tw1.py').read().split("# 1) Schnellstart")[0])
X4 = 0x300000; X6 = 0x330000
def w4(n): return cpu.rd16(ADDR + lbl[n])
def w6(n): return cpu.rd16(X6 + lbl[n])
def idle(n=3):
    for _ in range(n): settle(); cpu.events.append((0, 200, 150, 0)); settle()
def jsl(name, bank, A=None):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    cpu.PBR = (bank + lbl[name]) >> 16; cpu.PC = (bank + lbl[name]) & 0xFFFF; cpu.DBR = ADDR >> 16
    if A is not None: cpu.A = A
    run(cpu, 80_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
def clip():
    h = cpu.rd16(ADDR + lbl['EDCH']) | cpu.rd16(ADDR + lbl['EDCH'] + 2) << 16
    if not h: return b''
    p = cpu.rd16(h) | cpu.rd16(h + 2) << 16
    return bytes(cpu.mem[p:p + w4('EDCLEN')])
got = []
def anna(data):
    if data: got.append(data)
    return None
net.pages[('10.0.2.70', 6502, '*')] = anna
net.peers = {'10.0.2.70': b'GSOS95-HIER\rAnna\rC\r'}
key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
for i in range(9): key(0x0A)
key(0x0D); idle(); cpu.tickofs = 300; idle(3)
check(w('WIN') == 45, 'Netzwerkumgebung offen')
dx, dy = [(v ^ 0x8000) - 0x8000 for v in (cpu.rd16(cpu.D + 8), cpu.rd16(cpu.D + 10))]
click(dx + 40 + 10 + 60 + 25, dy + 16 + 32 + 10)          # Anna (Platz 1)
check(w6('NBSEL') == 1, 'Anna gewaehlt')
# leere Ablage
click(dx + 40 + 254 + 20, dy + 16 + 16 + 5); idle()
check(w6('NBMSG') == 4 and not got, 'leere Ablage: Hinweis, nichts gesendet')
# Text in die Ablage (wie Kopieren im Editor) und senden
txt = b'Hallo Anna\rzweite Zeile'
a = 0x000300
cpu.mem[a:a + len(txt)] = txt
cpu.wr16(cpu.D + 0xD6, a); cpu.wr16(cpu.D + 0xD8, 0)
jsl('xf_ed_setclip', X4, len(txt))
check(clip() == txt, 'Ablage gesetzt (%r)' % clip()[:40])
click(dx + 40 + 254 + 20, dy + 16 + 16 + 5); idle()
print([g[:60] for g in got])
check(got and got[-1] == b'GSOS95-ABLAG\rIIgs\rHallo Anna\x01zweite Zeile\r', 'an Anna gesendet')
check(w6('NBMSG') == 2, 'Meldung: gesendet')
render(cpu, 'tzw_sent.png', 3)
# Anna schickt ihre Ablage, Fenster ist geschlossen
key(0x1B); idle()
while w('NWIN'): key(0x1B); idle()
chip.client(3, b'GSOS95-ABLAG\rAnna\rVon Anna\x01mit Gruss\r', ip='10.0.2.70'); idle(4)
print('EDQ', w4('EDQ'), 'EDCLEN', w4('EDCLEN'), 'ZWL', w6('ZWL'), 'NBMSG', w6('NBMSG'), 'ZWGOT', w6('ZWGOT'), bytes(cpu.mem[X6+lbl['ZWB']:X6+lbl['ZWB']+20]), bytes(cpu.mem[X6+lbl['CHRQ']:X6+lbl['CHRQ']+40]))
check(clip() == b'Von Anna\rmit Gruss', 'Ablage von Anna uebernommen (%r)' % clip()[:40])
check(w('WIN') == 45 and w6('NBMSG') == 3, 'Netzwerkumgebung zeigt: erhalten')
check(cpu.sounds and True, 'Ding')
render(cpu, 'tzw_got.png', 3)
print('ALLES OK' if ok else 'FEHLER')
