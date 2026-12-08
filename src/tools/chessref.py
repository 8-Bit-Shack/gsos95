# GS/OS95 2.1.90: Schach-Referenz (0x88), gleiche Kodierung wie sc.inc.
# Figur: 0 leer, 1 Bauer, 2 Springer, 3 Laeufer, 4 Turm, 5 Dame, 6 Koenig, +8 = Schwarz.
# Feld: 0x88 (Zeile * 16 + Spalte), a1 = 0, h8 = 0x77.
# Zug: (von, nach, Umwandlung 0/2..5, Art) Art: 1 Schlag, 2 en passant, 4 Rochade, 8 Doppelschritt.
KN = (-33, -31, -18, -14, 14, 18, 31, 33)
KG = (-17, -16, -15, -1, 1, 15, 16, 17)
DIAG = (-17, -15, 15, 17)
ORTH = (-16, -1, 1, 16)


class Pos:
    def __init__(s):
        s.b = [0] * 128
        back = [4, 2, 3, 5, 6, 3, 2, 4]
        for c in range(8):
            s.b[c] = back[c]; s.b[16 + c] = 1
            s.b[0x60 + c] = 9; s.b[0x70 + c] = back[c] + 8
        s.stm = 0          # 0 Weiss, 8 Schwarz
        s.cas = 15         # 1 WK, 2 WD, 4 SK, 8 SD
        s.ep = 0xFF
        s.kp = [4, 0x74]

    def attacked(s, sq, by):
        """by = 0 (Weiss) oder 8 (Schwarz)"""
        b = s.b
        # Bauern
        if by == 0:
            for d in (-15, -17):
                t = sq + d
                if not t & 0x88 and b[t] == 1: return True
        else:
            for d in (15, 17):
                t = sq + d
                if not t & 0x88 and b[t] == 9: return True
        for d in KN:
            t = sq + d
            if not t & 0x88 and b[t] == 2 + by: return True
        for d in KG:
            t = sq + d
            if not t & 0x88 and b[t] == 6 + by: return True
        for dirs, p1, p2 in ((DIAG, 3, 5), (ORTH, 4, 5)):
            for d in dirs:
                t = sq + d
                while not t & 0x88:
                    p = b[t]
                    if p:
                        if p == p1 + by or p == p2 + by: return True
                        break
                    t += d
        return False

    def gen(s):
        b = s.b; me = s.stm; op = me ^ 8; mv = []
        for sq in range(128):
            if sq & 0x88: continue
            p = b[sq]
            if not p or (p & 8) != me: continue
            k = p & 7
            if k == 1:
                fw = 16 if me == 0 else -16
                start = 1 if me == 0 else 6
                last = 7 if me == 0 else 0
                t = sq + fw
                if not t & 0x88 and not b[t]:
                    if t >> 4 == last:
                        for pr in (5, 4, 3, 2): mv.append((sq, t, pr, 0))
                    else:
                        mv.append((sq, t, 0, 0))
                        t2 = t + fw
                        if sq >> 4 == start and not b[t2]: mv.append((sq, t2, 0, 8))
                for d in (fw - 1, fw + 1):
                    t = sq + d
                    if t & 0x88: continue
                    if b[t] and (b[t] & 8) == op:
                        if t >> 4 == last:
                            for pr in (5, 4, 3, 2): mv.append((sq, t, pr, 1))
                        else:
                            mv.append((sq, t, 0, 1))
                    elif t == s.ep:
                        mv.append((sq, t, 0, 2))
            elif k == 2 or k == 6:
                for d in (KN if k == 2 else KG):
                    t = sq + d
                    if t & 0x88: continue
                    if not b[t]: mv.append((sq, t, 0, 0))
                    elif (b[t] & 8) == op: mv.append((sq, t, 0, 1))
                if k == 6:
                    if me == 0 and sq == 4:
                        if s.cas & 1 and not b[5] and not b[6] and b[7] == 4 and not s.attacked(4, op) and not s.attacked(5, op):
                            mv.append((4, 6, 0, 4))
                        if s.cas & 2 and not b[3] and not b[2] and not b[1] and b[0] == 4 and not s.attacked(4, op) and not s.attacked(3, op):
                            mv.append((4, 2, 0, 4))
                    if me == 8 and sq == 0x74:
                        if s.cas & 4 and not b[0x75] and not b[0x76] and b[0x77] == 12 and not s.attacked(0x74, op) and not s.attacked(0x75, op):
                            mv.append((0x74, 0x76, 0, 4))
                        if s.cas & 8 and not b[0x73] and not b[0x72] and not b[0x71] and b[0x70] == 12 and not s.attacked(0x74, op) and not s.attacked(0x73, op):
                            mv.append((0x74, 0x72, 0, 4))
            else:
                dirs = DIAG if k == 3 else ORTH if k == 4 else DIAG + ORTH
                for d in dirs:
                    t = sq + d
                    while not t & 0x88:
                        if not b[t]: mv.append((sq, t, 0, 0))
                        else:
                            if (b[t] & 8) == op: mv.append((sq, t, 0, 1))
                            break
                        t += d
        return mv

    def make(s, m):
        f, t, pr, fl = m
        b = s.b
        u = (b[t], s.cas, s.ep, s.kp[:])
        p = b[f]
        b[t] = (pr | s.stm) if pr else p
        b[f] = 0
        if fl & 2:   # en passant
            b[t - 16 if s.stm == 0 else t + 16] = 0
        if fl & 4:   # Rochade: Turm mitziehen
            if t == 6: b[5] = 4; b[7] = 0
            elif t == 2: b[3] = 4; b[0] = 0
            elif t == 0x76: b[0x75] = 12; b[0x77] = 0
            elif t == 0x72: b[0x73] = 12; b[0x70] = 0
        if p & 7 == 6: s.kp[s.stm >> 3] = t
        # Rochaderechte
        for sq, bit in ((0, 2), (7, 1), (4, 3), (0x70, 8), (0x77, 4), (0x74, 12)):
            if f == sq or t == sq: s.cas &= ~bit
        s.ep = ((f + t) >> 1) if fl & 8 else 0xFF
        s.stm ^= 8
        return u

    def unmake(s, m, u):
        f, t, pr, fl = m
        b = s.b
        s.stm ^= 8
        p = b[t]
        b[f] = (1 | s.stm) if pr else p
        b[t] = u[0]
        if fl & 2: b[t - 16 if s.stm == 0 else t + 16] = 1 | (s.stm ^ 8)
        if fl & 4:
            if t == 6: b[7] = 4; b[5] = 0
            elif t == 2: b[0] = 4; b[3] = 0
            elif t == 0x76: b[0x77] = 12; b[0x75] = 0
            elif t == 0x72: b[0x70] = 12; b[0x73] = 0
        s.cas, s.ep, s.kp = u[1], u[2], u[3]

    def legal(s):
        out = []
        me = s.stm
        for m in s.gen():
            u = s.make(m)
            if not s.attacked(s.kp[me >> 3], s.stm): out.append(m)
            s.unmake(m, u)
        return out


def perft(p, d):
    if d == 0: return 1
    n = 0
    for m in p.legal():
        u = p.make(m); n += perft(p, d - 1); p.unmake(m, u)
    return n


def sq(name): return (ord(name[1]) - 49) * 16 + ord(name[0]) - 97
def name(s): return chr(97 + (s & 7)) + chr(49 + (s >> 4))


def from_fen(fen):
    p = Pos(); p.b = [0] * 128
    rows, side, cas, ep = fen.split()[:4]
    m = {'p': 1, 'n': 2, 'b': 3, 'r': 4, 'q': 5, 'k': 6}
    for r, row in enumerate(rows.split('/')):
        c = 0
        for ch in row:
            if ch.isdigit(): c += int(ch); continue
            v = m[ch.lower()] + (0 if ch.isupper() else 8)
            q = (7 - r) * 16 + c
            p.b[q] = v
            if v == 6: p.kp[0] = q
            if v == 14: p.kp[1] = q
            c += 1
    p.stm = 0 if side == 'w' else 8
    p.cas = (1 if 'K' in cas else 0) | (2 if 'Q' in cas else 0) | (4 if 'k' in cas else 0) | (8 if 'q' in cas else 0)
    p.ep = 0xFF if ep == '-' else sq(ep)
    return p


if __name__ == '__main__':
    p = Pos()
    print([perft(p, d) for d in (1, 2, 3)])                   # 20 400 8902
    k = from_fen('r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq -')
    print([perft(k, d) for d in (1, 2)])                       # 48 2039
    e = from_fen('8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - -')
    print([perft(e, d) for d in (1, 2, 3)])                    # 14 191 2812
