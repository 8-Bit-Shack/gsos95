#!/usr/bin/env python3
# 2.4.12: Sokoban, Galgenmaennchen, Aufgaben, Klavier, Uhr
from twbase import *
import twbase, t3, sys
sys.path.insert(0, 'tools')
cpu = boot(); settle()
X12 = 0x3A0000   # die Programme liegen seit 2.4.12 in Bank X13
def v(n, i=0): return cpu.rd16(X12 + lbl[n] + 2 * i)
def b(n, i=0): return cpu.mem[X12 + lbl[n] + i]
def menu(g, n):
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
def typ(s):
    for ch in s: key(ord(ch))
KEY = {'l': 0x08, 'r': 0x15, 'u': 0x0B, 'd': 0x0A}
# ---- Sokoban: alle fuenf Level mit dem Loeser durchspielen
menu(5, 6); settle()
check(w('WIN') == 84 and v('OKL') == 0, 'Start > Denkspiele > Sokoban')
render(cpu, 'tneu4_0.png', 3)
try:
    import soklv as lv, soklv2 as lv2
    LV = [lv2.LV[i] for i in (0, 3, 1, 4, 2)]
except ImportError: LV = None
if LV:
    for n, L in enumerate(LV):
        g = ''.join(L); brd = bytes(cpu.mem[X12 + lbl['OKB']:X12 + lbl['OKB'] + 80])
        want = bytes({'#': 1, ' ': 0, '.': 2, '$': 4, '*': 6, '@': 0, '+': 2}[c] for c in g)
        check(brd == want and v('OKP') == g.index('@'), 'Level %d geladen' % (n + 1))
        path = lv.solve(L)
        if n == 0:
            key(KEY[path[0]]); p1 = v('OKP'); key(ord('u'))
            check(v('OKP') == g.index('@') and v('OKM') == 0 and p1 != v('OKP'), 'U nimmt den Zug zurueck')
            key(0x0B); key(0x0B); key(0x0B); key(0x0B)
            check(v('OKP') >= 10 and b('OKB', v('OKP')) & 1 == 0, 'gegen die Wand: bleibt stehen')
            key(ord('r')); check(v('OKP') == g.index('@') and v('OKM') == 0, 'R: von vorn')
        for ch in path: key(KEY[ch])
        check(v('OKW') == 1 and v('OKM') == len(path), 'Level %d in %d Zuegen geloest' % (n + 1, len(path)))
        if n == 0: render(cpu, 'tneu4_1.png', 3)
        key(0x15); check(v('OKM') == len(path), 'danach kein Zug mehr') if n == 0 else None
        key(ord('n'))
    check(v('OKL') == 0, 'nach dem letzten Level wieder das erste')
key(ord('p')); check(v('OKL') == 4, 'P: voriges Level')
key(0x1B); settle(); check(w('NWIN') == 0, 'Esc schliesst')
# ---- Galgenmaennchen
menu(5, 7); settle()
check(w('WIN') == 85, 'Start > Denkspiele > Galgenmaennchen')
def word(): n = b('HGC'); return bytes(cpu.mem[X12 + lbl['HGC'] + 1:X12 + lbl['HGC'] + 1 + n]).decode()
wd = word(); print('Wort', wd)
check(wd.isalpha() and wd.isupper() and 4 <= len(wd) <= 10, 'ein Wort gewaehlt')
wrong = [c for c in 'QXYJVWZKFGH' if c not in wd]
key(ord(wrong[0].lower())); check(v('HGF') == 1, 'falscher Buchstabe: ein Fehler')
key(ord(wrong[0])); check(v('HGF') == 1, 'derselbe noch einmal: zaehlt nicht')
for c in sorted(set(wd)): key(ord(c.lower()))
check(v('HGST') == 1 and v('HGF') == 1, 'alle Buchstaben: gewonnen')
render(cpu, 'tneu4_2.png', 3)
key(ord('q')); check(v('HGST') == 1, 'danach zaehlen Buchstaben nicht mehr')
key(0x0D); wd = word(); check(v('HGST') == 0 and v('HGF') == 0, 'Return: neues Wort (%s)' % wd)
wrong = [c for c in 'QXYJVWZKFGHBCD' if c not in wd][:7]
for c in wrong: key(ord(c))
check(v('HGST') == 2 and v('HGF') == 7, 'sieben Fehler: verloren')
render(cpu, 'tneu4_3.png', 3)
key(0x1B); settle()
# ---- Aufgaben
menu(0, 10); settle()
check(w('WIN') == 86 and v('TDN') == 0, 'Start > Werkzeuge > Aufgaben, leer')
def task(i):
    a = X12 + lbl['TDD'] + 32 * i
    return cpu.mem[a] & 1, bytes(cpu.mem[a + 2:a + 2 + cpu.mem[a + 1]]).decode('latin1')
key(ord('n')); typ('Disketten sortierem'); key(0x7F); typ('n'); key(0x0D)
check(v('TDN') == 1 and task(0) == (0, 'Disketten sortieren') and v('TDE') == 0, 'N, Text, Ruecktaste, Return: %s' % (task(0),))
check(any('AUFGABEN.DAT' in k.upper() for k in t3.FILES), 'gespeichert')
key(ord('n')); typ('Handbuch lesen ' + 'x' * 30); key(0x0D)
check(len(task(1)[1]) == 30, 'Laenge begrenzt (30 Zeichen)')
key(ord('n')); typ('Louis anrufen'); key(0x1B)
key(ord('n')); key(0x0D); check(v('TDN') == 3, 'leerer neuer Eintrag verschwindet wieder')
key(0x0B); key(0x0B); key(0x0B); check(v('TDS') == 0, 'Pfeil hoch')
key(ord(' ')); check(task(0)[0] == 1, 'Leertaste hakt ab')
render(cpu, 'tneu4_4.png', 3)
key(0x0A); key(ord(' ')); key(ord(' ')); check(task(1)[0] == 0, 'zweimal: wieder offen')
key(0x7F); check(v('TDN') == 2 and task(0)[1].startswith('Handbuch') and task(1)[1] == 'Louis anrufen', 'Entf: Erledigtes weg, der Rest rueckt nach')
key(0x1B); settle(); check(w('NWIN') == 0, 'Esc schliesst')
cpu.wr16(X12 + lbl['TDL'], 0); cpu.wr16(X12 + lbl['TDN'], 0)
menu(0, 10); settle(); check(v('TDN') == 2 and task(1)[1] == 'Louis anrufen', 'wieder geladen')
key(0x1B); settle()
# ---- Klavier
menu(0, 11); settle()
check(w('WIN') == 87, 'Start > Werkzeuge > Klavier')
key(ord('a')); check(v('KVL') == 0, 'A: tiefes C')
key(ord('w')); check(v('KVL') == 1, 'W: Cis')
key(ord('k')); check(v('KVL') == 12, 'K: hohes C')
key(ord('y')); check(v('KVL') == 8, 'Y wie Z: Gis')
render(cpu, 'tneu4_5.png', 3)
key(0x1B); settle()
# ---- Uhr
menu(0, 12); settle()
check(w('WIN') == 88, 'Start > Werkzeuge > Uhr')
render(cpu, 'tneu4_6.png', 3)
key(0x1B); settle(); check(w('NWIN') == 0, 'Esc schliesst')
print('ALLES OK' if twbase.ok else 'FEHLER')
