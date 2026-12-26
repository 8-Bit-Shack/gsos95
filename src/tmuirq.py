# 2.1.88: MOD-Takt aus dem Bildschirm-Interrupt (Heartbeat). Stresstest mit sehr
# dichten Interrupts: nie zwischen Registernummer und Wert, Stapel stimmt,
# Tempo gleichmaessig auch waehrend die Oberflaeche zeichnet.
from twbase import *
import twbase, t3, sys, os
sys.path.insert(0, 'tools')
from modref import Ref
F, FS = t3.FILES, t3.FS
X9 = 0x360000
v9 = lambda n: cpu.rd16(X9 + lbl[n])
cpu = boot(); settle()
TRACE = os.environ.get('TRACE')
reg = {}; cur = {'reg': 0, 'ctl': 0, 'ad': 0}
RAM = bytearray(65536)
o_wr = cpu.wr
IRQ = {'sp': None, 'snap': None}
def glu(): return (cpu.mem[0xE0C03E], cpu.mem[0xE0C03F], cur['ctl'] & 0x60)
def wr(a, v):
    a &= 0xFFFFFF
    if IRQ['sp'] is not None and cpu.S >= IRQ['sp'] and 0xE0C03C <= a <= 0xE0C03F:
        # 2.3.0: erster Zugriff des Vordergrunds nach einem Takt - Adresse und Modus muessen wie vorher sein
        if glu() != IRQ['snap']: bad.append('%s statt %s bei %06X' % (glu(), IRQ['snap'], (cpu.PBR << 16) | cpu.PC))
        IRQ['sp'] = None
    if a == 0xE0C03C: cur['ctl'] = v & 0xFF
    elif a == 0xE0C03E: cur['half'] = True; cur['reg'] = v & 0xFF; cur['ad'] = (cur['ad'] & 0xFF00) | (v & 0xFF)
    elif a == 0xE0C03F: cur['ad'] = (cur['ad'] & 0xFF) | ((v & 0xFF) << 8)
    elif a == 0xE0C03D: cur['half'] = False
    if a == 0xE0C03D and cur['ctl'] & 0x40:
        RAM[cur['ad']] = v & 0xFF
        if cur['ctl'] & 0x20: cur['ad'] = (cur['ad'] + 1) & 0xFFFF
    elif a == 0xE0C03D and not cur['ctl'] & 0x40:
        reg[cur['reg']] = v & 0xFF
        if TRACE and cur['reg'] >= 0xA0 and cur['reg'] < 0xC0 and v & 0xFF == 1: print('  halt', hex(cur['reg']), hex((cpu.PBR << 16) | cpu.PC))
    o_wr(a, v)
cpu.wr = wr
o_rd = cpu.rd
def rd(a):
    a &= 0xFFFFFF
    if a in (0xE0C03C, 0xE0C03D): return 0
    return o_rd(a)
cpu.rd = rd
def far(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X9 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x34)
    run(cpu, 200_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0)
def play(path):
    p = path.encode()
    sp = ADDR + lbl['srcpath']
    cpu.wr16(sp, len(p))
    for i, ch in enumerate(p): cpu.mem[sp + 2 + i] = ch
    far('xf_mu_try')
# Interrupts mitten in Zugriffe? (Pruefung beim Eintritt)
bad = []; cur['half'] = False
o_go = cpu.irq_go
def go(hp):
    if IRQ['sp'] is None and (hp & 0xFFFF) == (lbl['MUHB'] & 0xFFFF):
        IRQ['sp'] = cpu.S; IRQ['snap'] = glu()
    o_go(hp)
cpu.irq_go = go
# mu_dotick zaehlen
DT = X9 + lbl['mu_dotick']; nt = [0]
o_step = type(cpu).step
def step(s):
    if ((s.PBR << 16) | s.PC) == DT: nt[0] += 1
    return o_step(s)
cpu.step = lambda: step(cpu)
name = ':SYSTEM.DISK:MUSIK:PIXELPARTY.MOD'
F[name] = open('demo/mods/PIXELPARTY.MOD', 'rb').read()
# Emulator startet mit gesetztem I-Flag (echtes GS/OS gibt Interrupts frei)
cpu.I = 0
# 1) dichte Interrupts (alle 37 Befehle) waehrend Laden und Spielen
cpu.hbint = 400
play(name)
check(v9('MUON') == 1 and v9('MUHBON') == 1, '%s spielt, Takt-Interrupt angemeldet (%d Aufgaben)' % (name, len(cpu.hb)))
i0 = getattr(cpu, 'irqs', 0); t0 = nt[0]
for k in range(6): far('xf_mu_draw')          # Vordergrund beschaeftigt (gesperrt)
for k in range(30): far('xf_mu_tick')
irq = getattr(cpu, 'irqs', 0) - i0
check(irq > 1000, 'viele Interrupts waehrend Zeichnen und Anzeige: %d' % irq)
check(not bad, 'der Takt laesst Adresse und Modus des Klangchip-Zugangs, wie der Vordergrund sie gesetzt hat (%d Treffer %s)' % (len(bad), bad[:3]))
check(v9('MULOCK') == 0, 'Sperre wieder frei')
# 2) normale 60 Hz: Takte gleichmaessig, auch waehrend gezeichnet wird
cpu.hbint = 40000; cpu.I = 0
run(cpu, 200000)
i0 = getattr(cpu, 'irqs', 0); t0 = nt[0]; p0 = v9('MUPEND'); n0 = v9('MUNOW')
for k in range(4):
    far('xf_mu_draw'); far('xf_mu_tick'); cpu.I = 0
    run(cpu, 40000 * 30)
irq = getattr(cpu, 'irqs', 0) - i0
exp = (irq + p0) * v9('MUTMP') * 2 / 300.0
dt = nt[0] - t0
check(irq >= 110 and abs(dt - exp) <= 2, '%d Interrupts (60 Hz), dabei gezeichnet: %d Takte (erwartet %.1f)' % (irq, dt, exp))
check(v9('MUNOW') != n0, '2.1.89: Live-Anzeige bekommt die Zeit auch mit Interrupt-Takt (MUNOW %d -> %d)' % (n0, v9('MUNOW')))
# 3) Rueckfallebene: kommen keine Interrupts (I gesetzt), fragt der Player nach 0,5 s selbst ab
hb, cpu.hb = cpu.hb, []
t0 = nt[0]
for k in range(80):
    far('xf_mu_tick'); run(cpu, 40000)
check(nt[0] - t0 >= 40, 'ohne Interrupt nach 0,5 s weiter per Abfrage: %d Takte in 80/60 s' % (nt[0] - t0))
cpu.hb = hb
# 3b) 2.4.11: verspaetete Meldung eines eigenen Oszillators, der nicht (mehr) streamt -
#     frueher ans Sound Tool weitergereicht ("Unclaimed Sound Interrupt 08FF" am echten Rechner)
def stirq(a_in):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D
    ret = ADDR + lbl['code_end']; cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = 0x380000 + lbl['xf_st_irq']; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x34); cpu.A = a_in
    run(cpu, 2_000_000, stop_at=ret)
    c = cpu.getP() & 1
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D; cpu.setP(P0)
    return c
o0 = v9('MUO0'); cur['ctl'] = 0
reg.pop(0xA0 + o0 + 2, None); n0 = cpu.rd16(0x380000 + lbl['STSTALE'])
check(stirq((o0 + 2) * 2) == 0 and reg.get(0xA0 + o0 + 2, 8) & 8 == 0, 'verspaetete Meldung eines eigenen Oszillators: erledigt, seine Unterbrechung aus (o0 %d)' % o0)
check(stirq(62) == 0, 'nichts gemeldet ($FF): erledigt')
check(cpu.rd16(0x380000 + lbl['STSTALE']) == n0 + 2, 'beides gezaehlt')
check(stirq(((o0 + 20) % 30) * 2) == 1, 'fremder Oszillator: weiter an den alten Einsprung')
# 4) Beenden meldet den Interrupt ab
far('xf_mu_down') if False else None
PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
ret = ADDR + lbl['code_end']; cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
a = X9 + lbl['xf_mu_down']; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
P0 = cpu.getP(); cpu.setP(P0 & ~0x30); run(cpu, 20_000_000, stop_at=ret)
cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0)
check(not [h for h in cpu.hb if (h & 0xFFFF) == (lbl['MUHB'] & 0xFFFF)] and v9('MUON') == 0 and v9('MUHBON') == 0, 'xf_mu_down: Musik aus, Interrupt abgemeldet')
print('ALLES OK' if twbase.ok else 'FEHLER')
