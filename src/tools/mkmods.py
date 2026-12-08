# Weitere selbst komponierte 4-Kanal-MODs ("M.K.") fuer den Musik-Player (2.1.85).
# Alles hier erzeugt: Samples aus Formeln, Noten nach Akkordfolgen. Gemeinfrei.
# python3 mkmods.py ZIELORDNER
import sys, os, math, random, struct
RATE = 8287
def s8(v): return max(-128, min(127, int(round(v))))
def wave(kind, n):
    if kind == 'square': return [s8(80 if i < n // 2 else -80) for i in range(n)]
    if kind == 'pulse':  return [s8(80 if i < n // 4 else -80) for i in range(n)]
    if kind == 'saw':    return [s8(-100 + 200 * i / n) for i in range(n)]
    if kind == 'sine':   return [s8(110 * math.sin(2 * math.pi * i / n)) for i in range(n)]
    if kind == 'tri':    return [s8(110 * (1 - 4 * abs(i / n - 0.5))) for i in range(n)]
    if kind == 'organ':  return [s8(60 * math.sin(2 * math.pi * i / n) + 40 * math.sin(4 * math.pi * i / n) + 20 * math.sin(8 * math.pi * i / n)) for i in range(n)]
def kick(n=2400):
    out, ph = [], 0.0
    for i in range(n):
        ph += 2 * math.pi * (150 * math.exp(-i / 450) + 45) / RATE
        out.append(s8(120 * math.sin(ph) * math.exp(-i / 1300)))
    return out
def hat(rnd, n=700):  return [s8(rnd.uniform(-80, 80) * math.exp(-i / 140)) for i in range(n)]
def snare(rnd, n=1700): return [s8((rnd.uniform(-80, 80) + 40 * math.sin(i * 0.27)) * math.exp(-i / 480)) for i in range(n)]
base = [856, 808, 762, 720, 678, 640, 604, 570, 538, 508, 480, 453]
NAMES = ['C-', 'C#', 'D-', 'D#', 'E-', 'F-', 'F#', 'G-', 'G#', 'A-', 'A#', 'H-']
def period(semi):                       # Halbton ab C-1 (0..35)
    semi = max(0, min(35, semi))
    return base[semi % 12] >> (semi // 12)
def cell(semi, s, eff=0, par=0):
    p = period(semi) if semi is not None else 0
    return bytes([(s & 0xF0) | (p >> 8), p & 0xFF, ((s & 0x0F) << 4) | eff, par])
EMPTY = bytes(4)
MAJ = [0, 2, 4, 5, 7, 9, 11]; MIN = [0, 2, 3, 5, 7, 8, 10]
def chord(scale, deg):                  # Stufe -> Grundton-Halbtoene der Dreiklangtoene
    return [scale[(deg + k) % 7] + 12 * ((deg + k) // 7) for k in (0, 2, 4)]

def song(name, title, seed, key, scale, prog, speed, lead, lvol, bvol, style):
    rnd = random.Random(seed)
    S = [('LEAD', wave(lead, 64 if lead != 'organ' else 128), lvol, 'loop'),
         ('BASS', wave('saw' if style != 'soft' else 'tri', 128), bvol, 'loop'),
         ('KICK', kick(), 64, None), ('HAT', hat(rnd), 36, None), ('SNARE', snare(rnd), 50, None),
         ('PAD', wave('organ', 128), 30, 'loop')]
    pats = []
    for pi in range(4):
        rows = []
        degs = prog[(pi * 4) % len(prog):(pi * 4) % len(prog) + 4] or prog[:4]
        while len(degs) < 4: degs.append(prog[0])
        last = 12 + key + chord(scale, degs[0])[0]
        for r in range(64):
            d = degs[r // 16]
            tones = chord(scale, d)
            c = [EMPTY] * 4
            # Melodie: Rhythmus je Stil, Akkordtoene und Durchgaenge, kleine Schritte
            hit = {'arp': r % 2 == 0, 'drive': r % 4 in (0, 3), 'soft': r % 8 == 0, 'chip': r % 4 in (0, 2) and rnd.random() < .85}[style]
            if pi == 0 and r < 16 and style != 'soft': hit = hit and r % 4 == 0
            if hit:
                if style == 'arp':
                    m = 12 + key + tones[(r // 2) % 3] + (12 if (r // 6) % 2 else 0)
                else:
                    cand = [12 + key + t + o for t in tones for o in (0, 12)] + [12 + key + scale[(d + 1) % 7], 12 + key + scale[(d + 5) % 7]]
                    cand.sort(key=lambda x: abs(x - last) + rnd.random() * 3)
                    m = cand[0] if rnd.random() < .7 else cand[1]
                last = m
                c[0] = cell(min(m, 35), 1)
            elif style == 'drive' and r % 4 == 2:
                c[0] = bytes([0, 0, 0x0C, 0x18])            # Effekt C: leiser nachklingen
            # Bass
            if style == 'soft':
                if r % 16 == 0: c[1] = cell(key + tones[0], 2)
                if r % 16 == 8: c[1] = cell(key + tones[2], 2)
            elif style == 'drive':
                if r % 2 == 0: c[1] = cell(key + tones[0] + (12 if r % 4 == 2 else 0), 2)
            else:
                if r % 4 == 0: c[1] = cell(key + tones[0], 2)
                if r % 8 == 6: c[1] = cell(key + tones[2], 2)
            # Schlagzeug / Flaeche
            if style == 'soft':
                if r % 16 == 0: c[2] = cell(24 + key + tones[0], 6)
                if r % 4 == 2: c[3] = cell(24, 4)
            else:
                if pi > 0 or r >= 32:
                    if r % 8 == 0 or (style == 'drive' and r % 8 == 6): c[2] = cell(12, 3)
                    elif r % 8 == 4: c[2] = cell(12, 5)
                if r % 2 == 0 and (pi > 0 or style == 'chip'): c[3] = cell(24, 4)
            if pi == 0 and r == 0:
                c[3] = cell(24, 4, 0xF, speed) if c[3] != EMPTY else bytes([0, 0, 0x0F, speed])
            if pi == 3 and r == 63 and style == 'soft':
                c[0] = bytes([0, 0, 0x0A, 0x02])            # Effekt A: leiser werden
            rows.append(b''.join(c))
        pats.append(b''.join(rows))
    order = [0, 1, 2, 1, 3, 2, 1, 3]
    hdr = title.encode().ljust(20, b'\0')
    for i in range(31):
        if i < len(S):
            n, d, v, lp = S[i]
            ls, ll = ((0, len(d)) if lp else (0, 2))
            hdr += n.encode().ljust(22, b'\0') + struct.pack('>HBBHH', len(d) // 2, 0, v, ls // 2, max(1, ll // 2))
        else:
            hdr += bytes(22) + struct.pack('>HBBHH', 0, 0, 0, 0, 1)
    hdr += bytes([len(order), 127]) + bytes(order + [0] * (128 - len(order))) + b'M.K.'
    data = b''.join(bytes(x & 0xFF for x in s[1][:len(s[1]) // 2 * 2]) for s in S)
    out = hdr + b''.join(pats) + data
    open(os.path.join(sys.argv[1], name), 'wb').write(out)
    print(name, len(out))

os.makedirs(sys.argv[1], exist_ok=True)
song('MORGEN.MOD', 'Morgenlicht', 1, 0, MAJ, [0, 4, 5, 3, 0, 4, 3, 4, 5, 3, 0, 4, 0, 3, 4, 0], 6, 'sine', 48, 52, 'arp')
song('NACHTFAHRT.MOD', 'Nachtfahrt', 2, 9, MIN, [0, 5, 2, 6, 0, 5, 3, 4, 5, 6, 0, 4, 0, 5, 2, 6], 4, 'saw', 44, 56, 'drive')
song('REGENTAG.MOD', 'Regentag', 3, 2, MIN, [0, 3, 5, 4, 0, 5, 3, 4, 5, 3, 0, 4, 3, 4, 0, 0], 8, 'organ', 40, 40, 'soft')
song('PIXELPARTY.MOD', 'Pixelparty', 4, 7, MAJ, [0, 3, 4, 0, 5, 3, 4, 4, 0, 5, 3, 4, 3, 4, 0, 0], 3, 'pulse', 46, 52, 'chip')
