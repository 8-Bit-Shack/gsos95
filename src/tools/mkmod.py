# Eine kleine, selbst komponierte 4-Kanal-MOD-Datei ("M.K.") fuer den Musik-Player.
# python3 mkmod.py ZIEL.MOD
import sys, math, random, struct
random.seed(84)
RATE = 8287                                   # C-2 bei Periode 428
def s8(v): return max(-128, min(127, int(round(v))))
def sample_square(n=64):  return [s8(90 if i < n // 2 else -90) for i in range(n)]
def sample_saw(n=128):    return [s8(-100 + 200 * i / n) for i in range(n)]
def sample_kick(n=2600):
    out, ph = [], 0.0
    for i in range(n):
        f = 140 * math.exp(-i / 500) + 45
        ph += 2 * math.pi * f / RATE
        out.append(s8(120 * math.sin(ph) * math.exp(-i / 1400)))
    return out
def sample_hat(n=900):   return [s8(random.uniform(-90, 90) * math.exp(-i / 160)) for i in range(n)]
def sample_snare(n=1800):
    return [s8((random.uniform(-80, 80) + 40 * math.sin(i * 0.25)) * math.exp(-i / 500)) for i in range(n)]
# Samples: (Name, Daten, Lautstaerke, Schleife (Anfang, Laenge) in Bytes oder None)
S = [('LEAD', sample_square(), 48, (0, 64)), ('BASS', sample_saw(), 56, (0, 128)),
     ('KICK', sample_kick(), 64, None), ('HAT', sample_hat(), 40, None), ('SNARE', sample_snare(), 52, None)]
PER = {}
base = [856, 808, 762, 720, 678, 640, 604, 570, 538, 508, 480, 453]
for o in range(3):
    for i, n in enumerate(['C-', 'C#', 'D-', 'D#', 'E-', 'F-', 'F#', 'G-', 'G#', 'A-', 'A#', 'H-']):
        PER[n + str(o + 1)] = base[i] >> o
def note(n, s, eff=0, par=0):
    p = PER[n] if n else 0
    return bytes([(s & 0xF0) | (p >> 8), p & 0xFF, ((s & 0x0F) << 4) | eff, par])
EMPTY = bytes(4)
melody = ['E-3', None, 'G-3', None, 'A-3', None, 'H-3', 'A-3', 'G-3', None, 'E-3', None, 'D-3', None, 'E-3', None]
melody2 = ['G-3', None, 'A-3', None, 'H-3', None, 'D-3', None, 'C-3', None, 'H-2', None, 'A-2', None, 'G-2', None]
bassline = ['E-1', 'E-1', 'H-1', 'E-1', 'C-1', 'C-1', 'G-1', 'C-1', 'D-1', 'D-1', 'A-1', 'D-1', 'H-1', 'H-1', 'F#1', 'H-1']
def pattern(mel, drums=True, first=False):
    rows = []
    for r in range(64):
        m = mel[(r // 4) % 16] if r % 4 == 0 else None
        c0 = note(m, 1) if m else EMPTY
        b = bassline[(r // 4) % 16] if r % 2 == 0 else None
        c1 = note(b, 2) if b else EMPTY
        if drums:
            c2 = note('C-2', 3) if r % 8 == 0 else (note('C-2', 5) if r % 8 == 4 else EMPTY)
            c3 = note('C-3', 4) if r % 2 == 0 else EMPTY
        else:
            c2 = c3 = EMPTY
        if first and r == 0:
            c3 = note('C-3', 4, 0xF, 5)        # Geschwindigkeit 5
        rows.append(c0 + c1 + c2 + c3)
    return b''.join(rows)
pats = [pattern(melody, False, True), pattern(melody), pattern(melody2), pattern(melody)]
order = [0, 1, 2, 3, 1, 2]
hdr = b'GSOS95 THEME'.ljust(20, b'\0')
for i in range(31):
    if i < len(S):
        n, d, v, lp = S[i]
        ls, ll = (lp if lp else (0, 2))
        hdr += n.encode().ljust(22, b'\0') + struct.pack('>HBBHH', len(d) // 2, 0, v, ls // 2, max(1, ll // 2))
    else:
        hdr += bytes(22) + struct.pack('>HBBHH', 0, 0, 0, 0, 1)
hdr += bytes([len(order), 127]) + bytes(order + [0] * (128 - len(order))) + b'M.K.'
data = b''.join(bytes(x & 0xFF for x in s[1][:len(s[1]) // 2 * 2]) for s in S)
open(sys.argv[1], 'wb').write(hdr + b''.join(pats) + data)
print('MOD', len(hdr + b''.join(pats) + data))
