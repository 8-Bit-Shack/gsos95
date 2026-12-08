# GS/OS95 2.1.90: Schachfiguren (14x14) -> Strecken fuer scu.inc (scdata.inc)
# je Strecke 4 Bytes: Zeile, Spalte, Laenge, Art (1 Rand, 2 Fuellung); Ende $FF
P = {
 'p': ["..............",
       "..............",
       ".....oooo.....",
       "....oxxxxo....",
       "....oxxxxo....",
       ".....oxxo.....",
       "....oxxxxo....",
       ".....oxxo.....",
       ".....oxxo.....",
       "....oxxxxo....",
       "...oxxxxxxo...",
       "..oxxxxxxxxo..",
       "..oooooooooo..",
       ".............."],
 'n': ["..............",
       ".....oo.......",
       "....oxxoo.....",
       "...oxxxxxo....",
       "..oxxoxxxxo...",
       "..oxxxxxxxxo..",
       ".oxxxxxxoxxo..",
       ".oxxoooooxxo..",
       "..oo...oxxxo..",
       "......oxxxxo..",
       ".....oxxxxxo..",
       "....oxxxxxxxo.",
       "....ooooooooo.",
       ".............."],
 'b': ["......oo......",
       ".....oxxo.....",
       "....oxxoxo....",
       "....oxoxxo....",
       "....oxxxxo....",
       ".....oxxo.....",
       "....oxxxxo....",
       "....oxxxxo....",
       ".....oxxo.....",
       "....oxxxxo....",
       "...oxxxxxxo...",
       "..oxxxxxxxxo..",
       "..oooooooooo..",
       ".............."],
 'r': ["..............",
       "..oo.oooo.oo..",
       "..oxooxxooxo..",
       "..oxxxxxxxxo..",
       "...oxxxxxxo...",
       "...oxxxxxxo...",
       "...oxxxxxxo...",
       "...oxxxxxxo...",
       "...oxxxxxxo...",
       "...oxxxxxxo...",
       "..oxxxxxxxxo..",
       ".oxxxxxxxxxxo.",
       ".oooooooooooo.",
       ".............."],
 'q': ["..o...oo...o..",
       ".oxo.oxxo.oxo.",
       "..oxooxxooxo..",
       "..oxxxxxxxxo..",
       "...oxxxxxxo...",
       "...oxxxxxxo...",
       "....oxxxxo....",
       "....oxxxxo....",
       "...oxxxxxxo...",
       "..oxxxxxxxxo..",
       ".oxxxxxxxxxxo.",
       ".oooooooooooo.",
       "..............",
       ".............."],
 'k': ["......oo......",
       "....ooxxoo....",
       "....ooxxoo....",
       "......oo......",
       "..oooooooooo..",
       ".oxxxxxxxxxxo.",
       ".oxxxxooxxxxo.",
       ".oxxxxooxxxxo.",
       "..oxxxxxxxxo..",
       "...oxxxxxxo...",
       "...oxxxxxxo...",
       "..oxxxxxxxxo..",
       "..oooooooooo..",
       ".............."],
}
out = ['; erzeugt von tools/mkscpieces.py - nicht von Hand aendern',
       'sc_pt:  .addr sc_pp, sc_pn, sc_pb, sc_pr, sc_pq, sc_pk']
for k in 'pnbrqk':
    rows = P[k]
    assert len(rows) == 14 and all(len(r) == 14 for r in rows), k
    b = []
    for y, r in enumerate(rows):
        x = 0
        while x < 14:
            c = r[x]
            if c == '.': x += 1; continue
            e = x
            while e < 14 and r[e] == c: e += 1
            b += [y, x, e - x, 1 if c == 'o' else 2]
            x = e
    b.append(255)
    out.append('sc_p%s:  .byte %s' % (k, ', '.join(map(str, b))))
open('scdata.inc', 'w').write('\n'.join(out) + '\n')
print(sum(len(l) for l in out))

# 2.1.91: Figur-Feld-Tabelle (16 Figuren x 128 Felder, Wort), gleiche Formel wie
# frueher sc_eval: Material + Mitte (Springer doppelt, Laeufer, Dame) +
# Bauern 4 je Reihe, d/e auf Reihe 3..6 +8. Schwarz negativ.
VAL = [0, 100, 300, 320, 500, 900, 0, 0]
CB = [0, 2, 4, 6, 6, 4, 2, 0]
def pv(p, sq):
    k = p & 7
    if not k or sq & 0x88: return 0
    r, f = sq >> 4, sq & 7
    v = VAL[k]
    if k == 1:
        v += 4 * (r if p < 8 else 7 - r)
        if 3 <= f <= 4 and 2 <= r <= 5: v += 8
    elif k in (2, 3, 5):
        c = CB[f] + CB[r]
        v += 2 * c if k == 2 else c
    return v if p < 8 else -v
words = []
for p in range(16):
    for sq in range(128):
        words.append(pv(p, sq) & 0xFFFF)
lines = ['; 2.1.91: Figur-Feld-Werte (Index Figur*256 + Feld*2)']
for i in range(0, len(words), 16):
    lines.append(('sc_pst: ' if i == 0 else '        ') + '.word ' + ', '.join('$%04X' % w for w in words[i:i + 16]))
open('scdata.inc', 'a').write('\n'.join(lines) + '\n')
