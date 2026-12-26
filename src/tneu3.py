#!/usr/bin/env python3
# 2.4.9/2.4.10: neue Programme im Startmenue (ui12.inc, Fensterarten 72..): Stoppuhr/Wecker, Snake
from twbase import *
import twbase, t3
cpu = boot(); settle()
X12 = 0x390000
def v(n): return cpu.rd16(X12 + lbl[n])
# 2.4.12: Umrechner, Adressbuch
import t3
X12 = 0x390000
def v(n, i=0): return cpu.rd16(X12 + lbl[n] + 2 * i)
def wv(n, val, i=0): cpu.wr16(X12 + lbl[n] + 2 * i, val)
def menu(g, n):
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
def far12(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    ret = ADDR + lbl['code_end']; cpu.push16((ret - 1) & 0xFFFF)
    a = X12 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF
    # naher Aufruf in X12: Ruecksprung muss in derselben Bank liegen -> ueber einen RTS-Platz gehen wir nicht; stattdessen rechnen wir im Fenster nach
menu(0, 9); settle()
check(w('WIN') == 83 and v('CUW') == 0, 'Start > Werkzeuge > Umrechner')
def typ(s):
    for ch in s: key(ord(ch))
def val(): return v('VQW'), v('VQF'), v('VQDP'), v('VQNG')
key(ord('c')); typ('12,5'); check(val() == (12, 50, 2, 0), 'Eingabe 12,5 -> %s' % (val(),))
typ('7'); check(val() == (12, 57, 3, 0), '12,57')
key(0x7F); check(val() == (12, 50, 2, 0), 'Ruecktaste nimmt die letzte Stelle')
key(0x7F); key(0x7F); key(0x7F); check(val() == (1, 0, 0, 0), 'bis zur 1')
key(ord('c')); typ('100'); render(cpu, 'tneu3_1.png', 3)
# die Zeilen stehen als Text im Bild; nachgerechnet wird ueber die Rechenroutine: Zeile setzen, zeichnen lassen, VQP lesen
FAC = [0.621371, 1.609344, 3.28084, 0.3048, 0.393701, 2.54, 2.204623, 0.453592, 0.264172, 3.785412]
def rows():
    out = []
    for i in range(12):
        wv('VQI', i)
        # uw_calc ueber einen kleinen Einsprung aufrufen
        PBR, PC, S, P0 = cpu.PBR, cpu.PC, cpu.S, cpu.getP()
        A, X_, Y = cpu.A, cpu.X, cpu.Y
        stub = X12 + 0xFFF0
        keep = bytes(cpu.mem[stub:stub + 4]); a = lbl['uw_calc']
        cpu.mem[stub:stub + 4] = bytes([0x20, a & 255, a >> 8, 0x6B])     # JSR uw_calc, RTL
        ret = ADDR + lbl['code_end']; cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
        cpu.PBR = stub >> 16; cpu.PC = stub & 0xFFFF; cpu.setP(P0 & ~0x34)
        run(cpu, 3_000_000, stop_at=ret)
        cpu.mem[stub:stub + 4] = keep
        cpu.PBR, cpu.PC, cpu.S = PBR, PC, S; cpu.A, cpu.X, cpu.Y = A, X_, Y; cpu.setP(P0)
        r = v('VQP') | v('VQP', 1) << 16
        out.append(-r if v('VQS') else r)
    return out
def want(x):
    return [round(x * f * 100) for f in FAC] + [round((x * 9 / 5 + 32) * 100), round((x - 32) * 5 / 9 * 100)]
bad = 0
for s, x in (('100', 100), ('1', 1), ('9999,99', 9999.99), ('0,05', 0.05), ('37,5', 37.5), ('-40', -40), ('-273,15', -273.15), ('0', 0), ('32', 32)):
    key(ord('c')); typ(s); r = rows(); wnt = want(x)
    for i in range(12):
        if x < 0 and i < 10: continue
        tol = 2 if i < 10 else 1
        tol = max(tol, abs(wnt[i]) // 5000)          # Faktoren haben vier Stellen
        if abs(r[i] - wnt[i]) > tol: bad += 1; print('falsch', s, i, r[i], wnt[i])
check(bad == 0, 'zwoelf Umrechnungen fuer neun Werte stimmen (auch -40 Grad C = -40 Grad F)')
key(0x1B); settle()
# ---- Adressbuch
menu(0, 8); settle()
check(w('WIN') == 82 and v('ABN') == 0, 'Start > Werkzeuge > Adressbuch, leer')
def rec(i):
    b = X12 + lbl['ABD'] + i * 80
    f = lambda o: bytes(cpu.mem[b + o + 1:b + o + 1 + cpu.mem[b + o]]).decode('latin1')
    return f(0), f(26), f(48)
key(ord('n')); check(v('ABN') == 1 and v('ABE') == 1 and v('ABF') == 0, 'N: neuer Eintrag, Name wird bearbeitet')
typ('Marc Golombeck'); key(13); typ('0531 12345'); key(13); typ('marc@example.org'); render(cpu, 'tneu3_2.png', 3); key(13)
check(rec(0) == ('Marc Golombeck', '0531 12345', 'marc@example.org') and v('ABE') == 0, 'drei Felder, Return weiter und am Ende fertig: %s' % (rec(0),))
check(any('ADRESSEN.DAT' in k.upper() for k in t3.FILES), 'gespeichert')
key(ord('n')); typ('Rob'); key(0x7F); typ('b' + 'x' * 40); key(0x1B)
check(rec(1)[0] == 'Rob' + 'x' * 22 and v('ABN') == 2, 'Ruecktaste, Laenge begrenzt (25 Zeichen)')
key(ord('n')); typ('Louis'); key(0x1B)
check(v('ABN') == 3 and v('ABS') == 2, 'dritter Eintrag gewaehlt')
key(0x0B); check(v('ABS') == 1, 'Pfeil hoch')
key(0x7F); check(v('ABN') == 3 and v('ABDL') == 1, 'Entf einmal: nur Nachfrage')
key(0x7F); check(v('ABN') == 2 and rec(0)[0] == 'Marc Golombeck' and rec(1)[0] == 'Louis', 'Entf noch einmal: Eintrag weg, die anderen ruecken nach')
key(13); key(0x7F); typ('s'); key(0x1B)
check(rec(v('ABS'))[0] in ('Louis', 'Louis'[:-1] + 's', 'Louis') and v('ABE') == 0 and w('WIN') == 82, 'Return bearbeitet, Esc beendet nur das Bearbeiten')
render(cpu, 'tneu3_3.png', 3)
key(0x1B); settle(); check(w('NWIN') == 0, 'Esc schliesst')
wv('ABL', 0); wv('ABN', 0)
menu(0, 8); settle()
check(v('ABN') == 2 and rec(0)[0] == 'Marc Golombeck', 'nach dem Schliessen wieder geladen')
# 2.4.12: M schreibt eine E-Mail an den Eintrag
key(0x0A); key(ord('m')); settle(); check(w('WIN') == 82, 'M ohne E-Mail-Adresse (Louis): nichts')
key(0x0B); key(ord('m'))
for k in range(4): settle()
p = cpu.rd16(ADDR + lbl['EDP']) | cpu.mem[ADDR + lbl['EDP'] + 2] << 16
ed = bytes(cpu.mem[p:p + w('EDLEN')]); print(ed)
check(w('WIN') == 28 and ed.startswith(b'An: marc@example.org\rBetreff: \r'), 'M: Editor mit An: und Betreff:')
render(cpu, 'tneu3_4.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
