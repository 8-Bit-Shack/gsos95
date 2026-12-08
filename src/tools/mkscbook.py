# 2.1.95: Eroeffnungsbuch fuer Schach (scbook.inc, Bank X10)
# Zug = von, nach als Feldnummer (Reihe*16 + Linie, a1 = 0); Zeile endet mit $FF
LINES = [
    'e2e4 e7e5 g1f3 b8c6 f1b5 a7a6 b5a4 g8f6',     # Spanisch
    'e2e4 e7e5 g1f3 b8c6 f1c4 f8c5 c2c3 g8f6',     # Italienisch
    'e2e4 c7c5 g1f3 d7d6 d2d4 c5d4 f3d4 g8f6',     # Sizilianisch
    'e2e4 e7e6 d2d4 d7d5 b1c3 g8f6 c1g5 f8e7',     # Franzoesisch
    'e2e4 c7c6 d2d4 d7d5 b1c3 d5e4 c3e4 c8f5',     # Caro-Kann
    'e2e4 d7d5 e4d5 d8d5 b1c3 d5a5 d2d4 g8f6',     # Skandinavisch
    'd2d4 d7d5 c2c4 e7e6 b1c3 g8f6 c1g5 f8e7',     # Damengambit
    'd2d4 d7d5 c2c4 c7c6 g1f3 g8f6 b1c3 d5c4',     # Slawisch
    'd2d4 g8f6 c2c4 e7e6 b1c3 f8b4 e2e3 e8g8',     # Nimzo-Indisch
    'd2d4 g8f6 c2c4 g7g6 b1c3 f8g7 e2e4 d7d6',     # Koenigsindisch
    'c2c4 e7e5 b1c3 g8f6 g1f3 b8c6 g2g3 d7d5',     # Englisch
    'g1f3 d7d5 g2g3 g8f6 f1g2 e7e6 e1g1 f8e7',     # Reti
]
def sq(s): return (int(s[1]) - 1) * 16 + (ord(s[0]) - ord('a'))
out = ['; erzeugt von tools/mkscbook.py - nicht von Hand aendern', 'sc_book:']
for l in LINES:
    b = []
    for m in l.split(): b += [sq(m[:2]), sq(m[2:])]
    out.append('        .byte ' + ', '.join('$%02X' % x for x in b) + ', $FF')
out.append('        .byte $FF')
open('scbook.inc', 'w').write('\n'.join(out) + '\n')
print(len(LINES), 'Zeilen')
