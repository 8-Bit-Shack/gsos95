#!/usr/bin/env python3
# 2.4.12: Tabelle (Art 91, Bank X13)
from twbase import *
import twbase, t3
cpu = boot(); settle()
X13 = 0x3A0000
def v(n, i=0): return cpu.rd16(X13 + lbl[n] + 2 * i)
def menu(g, n):
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
def typ(s):
    for ch in s: key(ord(ch))
def cell(i):
    a = X13 + lbl['KKD'] + 12 * i
    return bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]]).decode('latin1')
def lines():
    # Text der Summenzeile steht nicht im Speicher: die Summen rechnen wir aus dem Bild nicht nach,
    # sondern rufen kk_parse/kk_fmt ueber den Puffer DUBT nach dem Zeichnen ab (letzter Text = Hilfe)
    return None
menu(4, 7); settle()
check(w('WIN') == 91 and v('KKS') == 0, 'Start > Extras > Tabelle')
typ('Miete'); check(v('KKE') == 1, 'Tippen beginnt das Schreiben'); key(0x0D)
check(cell(0) == 'Miete' and v('KKS') == 4 and v('KKE') == 0, 'Return: fertig, eine Zeile tiefer')
typ('Strom'); key(0x0D); typ('Telefon'); key(0x0D)
key(0x0B); key(0x0B); key(0x0B); key(0x15); check(v('KKS') == 1, 'Pfeile: B1')
typ('650'); key(0x0D); typ('82,50'); key(0x0D); typ('-19.99x'); key(0x7F); key(0x0D)
check((cell(1), cell(5), cell(9)) == ('650', '82,50', '-19.99'), 'Zahlen stehen wie getippt: %s' % ((cell(1), cell(5), cell(9)),))
check(any('TABELLE.DAT' in k.upper() for k in t3.FILES), 'gespeichert')
render(cpu, 'tneu7_0.png', 3)
# Summen: kk_parse/kk_fmt direkt pruefen ueber die Summenspalte im Bild ist muehsam -> Werte aus KKSUM nach dem Zeichnen:
# nach dem Zeichnen steht in KKSUM die Summe der letzten Spalte (D) = 0; wir legen Zahlen nach D und lesen dort
key(0x0B); key(0x0B); key(0x0B); key(0x15); key(0x15); check(v('KKS') == 3, 'D1')
for s in ('650', '82,50', '-19.99', '0,5', '1000000', 'abc', '12,345', '7,'):
    typ(s); key(0x0D)
sm = cpu.rd16(X13 + lbl['KKSUM']) | cpu.rd16(X13 + lbl['KKSUM'] + 2) << 16
if sm & 0x80000000: sm -= 1 << 32
want = 65000 + 8250 - 1999 + 50 + 100000000 + 700
check(sm == want, 'Summe in Hundertsteln: %d (soll %d; "abc" und "12,345" zaehlen nicht)' % (sm, want))
render(cpu, 'tneu7_1.png', 3)
key(0x0B); key(0x7F); check(cell(v('KKS')) == '', 'Entf leert die Zelle')
key(0x0D); typ('x'); key(0x1B); check(v('KKE') == 0 and cell(v('KKS')) == '', 'Esc verwirft')
key(0x08); key(0x08); key(0x08); key(0x08); check(v('KKS') % 4 == 0, 'links am Rand ist Schluss')
typ('12345678901234'); key(0x0D); check(len(cell(v('KKS') - 4)) == 11, 'hoechstens elf Zeichen')
key(0x1B); settle(); check(w('NWIN') == 0, 'Esc schliesst')
cpu.wr16(X13 + lbl['KKL'], 0)
for i in range(48): cpu.mem[X13 + lbl['KKD'] + 12 * i] = 0
menu(4, 7); settle(); check(cell(0) == 'Miete' and cell(5) == '82,50', 'wieder geladen')
key(0x1B); settle()
print('ALLES OK' if twbase.ok else 'FEHLER')
