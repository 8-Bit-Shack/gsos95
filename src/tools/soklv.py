LV = [
["##########",
 "#        #",
 "# @ $  . #",
 "#        #",
 "#   $  . #",
 "#        #",
 "#        #",
 "##########"],
["##########",
 "#  ##    #",
 "#  $  .  #",
 "# @#$ #. #",
 "#  $  .  #",
 "#  ##    #",
 "#        #",
 "##########"],
["##########",
 "###   ####",
 "#.@$  ####",
 "### $.####",
 "#.##$ ####",
 "# # . ####",
 "#$ *$$.###",
 "#   .  ###"],
["##########",
 "#   #    #",
 "# $ # .. #",
 "#  $  .# #",
 "## $###  #",
 "#  @     #",
 "#    #   #",
 "##########"],
["##########",
 "#    #   #",
 "# $$ # . #",
 "# $  # . #",
 "# @ ## . #",
 "#  $   . #",
 "#        #",
 "##########"],
]
from collections import deque
def solve(lv, limit=3000000):
    W = 10
    g = ''.join(lv); assert len(g) == 80
    walls = {i for i, c in enumerate(g) if c == '#'}
    goals = frozenset(i for i, c in enumerate(g) if c in '.*+')
    boxes = frozenset(i for i, c in enumerate(g) if c in '$*')
    p = [i for i, c in enumerate(g) if c in '@+'][0]
    assert len(goals) == len(boxes), (len(goals), len(boxes))
    # geschlossen?
    seen = {(p, boxes)}; q = deque([(p, boxes, '')])
    while q:
        p, b, path = q.popleft()
        if b == goals: return path
        for d, ch in ((-1, 'l'), (1, 'r'), (-W, 'u'), (W, 'd')):
            n = p + d
            assert 0 <= n < 80
            if n in walls: continue
            nb = b
            if n in b:
                n2 = n + d
                if n2 in walls or n2 in b: continue
                nb = (b - {n}) | {n2}
            s = (n, nb)
            if s in seen: continue
            seen.add(s); q.append((n, nb, path + ch))
            if len(seen) > limit: return None
    return None
if __name__ == '__main__':
    for i, l in enumerate(LV):
        try: s = solve(l); print(i, len(s) if s else s)
        except AssertionError as e: print(i, 'FEHLER', e)
