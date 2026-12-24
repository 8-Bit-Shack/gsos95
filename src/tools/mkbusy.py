# 2.2.6: Sanduhr-Bilder fuer den Beschaeftigt-Zeiger -> bzspr.inc
# 7 Bilder je 7 Bytes x 17 Zeilen (320er-Modus, 2 Pixel/Byte, linkes Pixel oben)
A = """
kkkkkkkkkkk
.kyyyyyyyk.
.kyyyyyyyk.
..kyyyyyk..
...kyyyk...
....kyk....
....kwk....
...kwwwk...
..kwwwwwk..
.kwwwwwwwk.
.kwwwwwwwk.
.kwwwwwwwk.
kkkkkkkkkkk"""
B = """
kkkkkkkkkkk
.kwwwwwwwk.
.kwwwwwwwk.
..kyyyyyk..
...kyyyk...
....kyk....
....kyk....
...kwywk...
..kwwywwk..
.kwwwywwwk.
.kwwyyywwk.
.kyyyyyyyk.
kkkkkkkkkkk"""
C = """
kkkkkkkkkkk
.kwwwwwwwk.
.kwwwwwwwk.
..kwwwwwk..
...kwwwk...
....kwk....
....kwk....
...kwwwk...
..kwwywwk..
.kwyyyyywk.
.kyyyyyyyk.
.kyyyyyyyk.
kkkkkkkkkkk"""
CM = {'k': 0, 'w': 15, 'y': 13}   # Sand: blau
def grid(s): return [r for r in s.strip('\n').split('\n')]
def rot(g):            # 90 Grad im Uhrzeigersinn
    h, w = len(g), len(g[0])
    return [''.join(g[h - 1 - y][x] for y in range(h)) for x in range(w)]
def place(g, x0, y0):
    pix = bytearray(7 * 17); mask = bytearray([0xFF] * (7 * 17))
    for y, row in enumerate(g):
        for x, ch in enumerate(row):
            if ch == '.': continue
            X, Y = x0 + x, y0 + y
            i = Y * 7 + X // 2; sh = 4 if X % 2 == 0 else 0
            mask[i] &= ~(0xF << sh) & 0xFF
            pix[i] |= CM[ch] << sh
    return pix, mask
ARROW = '''
k..........
kk.........
kwk........
kwwk.......
kwwwk......
kwwwwk.....
kwwwwwk....
kwwwwwwk...
kwwwwwwwk..
kwwwwwwwwk.
kwwwwwkkkkk
kwwkwwk....
kwk.kwwk...
kk..kwwk...
k....kwwk..
.....kwwk..
......kk...'''      # = ICONS['i_cursor'] in assets.py
frames = [place(grid(A), 1, 2), place(grid(B), 1, 2), place(grid(C), 1, 2), place(rot(grid(C)), 0, 3),
          place(grid(ARROW), 0, 0), place(grid(ARROW), 1, 0), place(['.'], 0, 0)]
# 0-3 Sanduhr, 4 Pfeil (MX gerade), 5 Pfeil (MX ungerade), 6 leer (nur Hintergrund)
out = ['; erzeugt von tools/mkbusy.py - nicht von Hand aendern']
for name, k in (('bzpix', 0), ('bzmsk', 1)):
    out.append(name + ':')
    for f in frames:
        d = f[k]
        for i in range(0, len(d), 17):
            out.append('        .byte ' + ','.join('$%02X' % b for b in d[i:i + 17]))
open('bzspr.inc', 'w').write('\n'.join(out) + '\n')
for f in frames:
    for y in range(17):
        print(''.join('%X' % ((f[0][y*7+x//2] >> (4 if x%2==0 else 0)) & 15) if not (f[1][y*7+x//2] >> (4 if x%2==0 else 0)) & 15 else '.' for x in range(14)))
    print()
