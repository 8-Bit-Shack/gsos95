# 2.4.1: Sanduhr ueber dem Bild (bz_over): wird sie uebermalt, bleiben keine Flecken des
# alten Hintergrunds - auch nicht dort, wo das Neue dieselbe Farbe hat wie die Sanduhr
from twbase import *
import twbase
X6 = 0x330000
cpu = boot(); settle()
m = cpu.mem
DP = cpu.rd16(ADDR + lbl['MYDP'])
MXA, MYA, SAVBA, SAVYA = DP + 0xAA, DP + 0xAC, DP + 0xAE, DP + 0xB0
def sub(name):                       # Unterprogramm in Bank X6 (endet mit rts)
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    ret = X6 + lbl['xf_bz_ovoff']
    cpu.push16((ret - 1) & 0xFFFF)
    a = X6 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 5_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0)
def far(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X6 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 5_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0)
def area(x, y): return [bytes(m[0xE12000 + (y + r) * 160 + x // 2:0xE12000 + (y + r) * 160 + x // 2 + 7]) for r in range(17)]
def over(x, y):
    cpu.wr16(X6 + lbl['BZHOK'], 0); cpu.wr16(MXA, x); cpu.wr16(MYA, y)
    sub('bz_over')
def paint(x, y, rows, val=0xFF):
    for r in rows:
        for b in range(-2, 9): m[0xE12000 + (y + r) * 160 + x // 2 + b] = val
snap = bytes(m[0xE12000:0xE12000 + 32000])
def back(): m[0xE12000:0xE12000 + 32000] = snap
mx0, my0 = cpu.rd16(MXA), cpu.rd16(MYA)
# 1. unberuehrt: beim Wegnehmen ist der Hintergrund wieder da
x, y = 150, 100
bg = area(x, y)
over(x, y)
pt = area(x, y)
check(cpu.rd16(X6 + lbl['BZOV']) == 1 and pt != bg, 'Sanduhr liegt ueber dem Bild')
white = sum(row.count(0xFF) for row in pt)
check(white > 5, 'die Sanduhr hat weisse Stellen (%d Bytes) - dort war der Fehler' % white)
far('xf_bz_ovoff')
check(area(x, y) == bg and cpu.rd16(X6 + lbl['BZOV']) == 0, 'unberuehrt: Hintergrund zurueck')
# 2. ein weisses Fenster wird darueber gemalt: alles bleibt weiss
over(x, y); paint(x, y, range(-2, 19))
far('xf_bz_ovoff')
a = area(x, y)
check(all(row == b'\xFF' * 7 for row in a), 'weiss uebermalt: keine Flecken des alten Hintergrunds (%d Bytes)' % sum(7 - row.count(0xFF) for row in a))
back()
# 3. nur die obere Haelfte uebermalt (Fensterkante): oben bleibt das Neue, unten kommt der Hintergrund
over(x, y); paint(x, y, range(-2, 8))
far('xf_bz_ovoff')
a = area(x, y)
check(all(row == b'\xFF' * 7 for row in a[:8]) and a[8:] == bg[8:], 'halb uebermalt: oben das Neue, unten der Hintergrund')
back()
# 4. inzwischen hat der Zeiger seinen Ort gemerkt (SAVB/SAVY): trotzdem am Ort der Sanduhr wegnehmen
over(x, y)
cpu.wr16(SAVBA, 10); cpu.wr16(SAVYA, 20)
other = area(20, 20)
far('xf_bz_ovoff')
check(area(x, y) == bg and area(20, 20) == other, 'Ort der Sanduhr gilt, nicht der des Zeigers')
# 5. jeder Takt nimmt weg und malt neu: wandernd ueber weiss uebermalter Flaeche
over(x, y); paint(x, y, range(-2, 19)); over(x + 4, y + 3); far('xf_bz_ovoff')
a = area(x, y)
check(all(row == b'\xFF' * 7 for row in a), 'naechster Takt nach dem Uebermalen: sauber')
cpu.wr16(MXA, mx0); cpu.wr16(MYA, my0)
print('ALLES OK' if twbase.ok else 'FEHLER')
