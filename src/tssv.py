# v2.18: Bildschirmschoner abwechselnd Linienspiel (XCODE4) und Sternenfeld
import sys; sys.path.insert(0,'.')
from t3 import *
import t3
from emu import run, render
lbl = {l.split()[2].lstrip('.'): int(l.split()[1],16) for l in open('app.lbl')}
ADDR=0x030400; ML = ADDR + lbl['mainloop']
cpu = boot_app(ADDR)
ok = True
def check(c, m):
    global ok; print(('ok  ' if c else 'FEHLER ') + m); ok = ok and c
def settle(maxn=8_000_000):
    run(cpu, 30)
    while True:
        if run(cpu, maxn, stop_at=ML) and not cpu.events: return
settle()
desk = bytes(cpu.mem[0xE12000:0xE1A000])
cpu.mem[ADDR+lbl['SSMIN']] = 1
cpu.tickofs = 5000
run(cpu, 6_000_000)
pc = cpu.PBR << 16 | cpu.PC
check(0x300000 <= pc < 0x310000, 'erst das Linienspiel (fuenfte Codebank), PC %06X' % pc)
scr = cpu.mem[0xE12000:0xE19D00]
cols = set(); [cols.update((b >> 4, b & 15)) for b in scr]
check(len(cols - {0}) >= 2 and sum(1 for b in scr if b) > 300, 'Linien zu sehen (Farben %s)' % sorted(cols))
check(all(cpu.mem[0xE19D00 + y] == 0 for y in range(200)), 'alle Zeilen Palette 0')
render(cpu, 'tssv_a.png', 3)
run(cpu, 3_000_000)
render(cpu, 'tssv_b.png', 3)
cpu.events.append((3,160,100,0x20)); settle(); settle()
check(bytes(cpu.mem[0xE19D00:0xE1A000]) == desk[0x7D00:], 'Taste: Farben und SCBs wie vorher')
check(bytes(cpu.mem[0xE12000:0xE19D00]) == desk[:0x7D00], 'Schreibtisch wieder da')
cpu.tickofs += 5000
run(cpu, 12_000_000)
pc = cpu.PBR << 16 | cpu.PC
check(cpu.mem[ADDR+lbl['SSALT']] == 2 and 0x300000 <= pc < 0x310000, 'dann das 3D-Labyrinth (PC %06X)' % pc)
scr = cpu.mem[0xE12000:0xE19D00]
cols = set(); [cols.update((b >> 4, b & 15)) for b in scr]
check({1, 2, 3} <= cols and cpu.mem[0xE19E02] | cpu.mem[0xE19E03] << 8 == 0x0333, 'Decke, Boden und Waende (Farben %s)' % sorted(cols))
render(cpu, 'tssv_m1.png', 3)
run(cpu, 20_000_000)
render(cpu, 'tssv_m2.png', 3)
check(cpu.rd16(ADDR+lbl['MZX']) + cpu.rd16(ADDR+lbl['MZY']) > 2 or cpu.rd16(ADDR+lbl['MZD']) != 1, 'der Wanderer bewegt sich')
cpu.events.append((3,160,100,0x20)); settle(); settle()
check(bytes(cpu.mem[0xE12000:0xE19D00]) == desk[:0x7D00], 'Taste: Schreibtisch wieder da')
cpu.tickofs += 5000
run(cpu, 6_000_000)
pc = cpu.PBR << 16 | cpu.PC
scr = cpu.mem[0xE12000:0xE19D00]
check(cpu.mem[ADDR+lbl['SSALT']] == 3 and sum(1 for b in scr if b == 0) > 25000, '2.1.89: dann Fliegende Fenster (Schirm schwarz, PC %06X)' % pc)
render(cpu, 'tssv_f.png', 3)
cpu.events.append((3,160,100,0x20)); settle(); settle()
check(bytes(cpu.mem[0xE12000:0xE19D00]) == desk[:0x7D00], 'Taste: Schreibtisch wieder da')
cpu.tickofs += 5000
run(cpu, 3_000_000)
pc = cpu.PBR << 16 | cpu.PC
# 2.4.12: Zeichenregen, Feuerwerk, Schneefall (Bank X13)
for nr, name, fn in ((4, 'Zeichenregen', 'tssv_r.png'), (5, 'Feuerwerk', 'tssv_w.png'), (6, 'Schneefall', 'tssv_s.png')):
    run(cpu, 9_000_000)
    pc = cpu.PBR << 16 | cpu.PC
    scr = cpu.mem[0xE12000:0xE19D00]
    lit = sum(1 for b in scr if b)
    check(cpu.mem[ADDR+lbl['SSALT']] == nr and sum(1 for b in scr if b == 0) > 20000 and lit > 20, '2.4.12: %s (Schirm schwarz, %d Bytes hell, PC %06X)' % (name, lit, pc))
    render(cpu, fn, 3)
    cpu.events.append((3,160,100,0x20)); settle(); settle()
    check(bytes(cpu.mem[0xE12000:0xE19D00]) == desk[:0x7D00], 'Taste: Schreibtisch wieder da')
    cpu.tickofs += 5000
run(cpu, 3_000_000)
pc = cpu.PBR << 16 | cpu.PC
check(cpu.mem[ADDR+lbl['SSALT']] == 0 and not 0x300000 <= pc < 0x310000 and cpu.PC != ML & 0xFFFF, 'beim naechsten Mal: Sternenfeld (PC %06X)' % pc)
render(cpu, 'tssv_c.png', 3)
cpu.events.append((3,160,100,0x20)); settle(); settle()
print('ALLES OK' if ok else 'FEHLER')
