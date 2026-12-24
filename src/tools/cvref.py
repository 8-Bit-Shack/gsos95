# 2.1.96: Referenz-Umsetzer S3M/XM -> MOD (Abbild im Speicher, wie cv.inc in Bank X10)
# Der 65816-Code muss fuer dieselbe Datei Byte fuer Byte dasselbe MOD erzeugen.
import struct

BASE = [6848, 6464, 6096, 5760, 5424, 5120, 4832, 4560, 4304, 4064, 3840, 3624]   # C-0 .. H-0 (XM/S3M Oktave 0)
FRAC = [round(16384 / 2 ** (f / 192)) for f in range(16)]                          # 1/16 Halbton
MAXCH = 12
MAXSMP = 31
MAXPAT = 100
MAXLEN = 65534
ENVT = 324                                       # 2.2.9: Huellkurve hoechstens bis Takt 324
ENVC = ENVT + 2                                  # Platz je Kurve (gerade)
ENVSZ = MAXSMP * 16 + MAXSMP * ENVC

def xm_env(nv, sus, ls, le, vt, fo, pts):
    """XM-Lautstaerkehuellkurve -> (Kopf 16 Bytes, Kurve ENVT+1 Bytes): Wert je Takt vorgerechnet"""
    nv = min(nv, 12)
    if not vt & 1 or nv < 1: return bytes(16), bytes(ENVC)
    X = []; Y = []
    for j in range(nv):
        x, y = pts[2 * j], min(pts[2 * j + 1], 64)
        if x > ENVT or (j and x <= X[-1]): break
        X.append(x); Y.append(y)
    n = len(X)
    if n < 1: return bytes(16), bytes(ENVC)
    fl = 1; sx = lsx = lex = 0
    if vt & 2 and sus < n: fl |= 2; sx = X[sus]
    if vt & 4 and le < n and ls <= le:
        fl |= 4; lsx, lex = X[ls], X[le]
        if fl & 2 and sus == le: fl |= 8
    cv = bytearray(ENVC)
    for t in range(X[0] + 1): cv[t] = Y[0]
    for i in range(n - 1):
        dx = X[i + 1] - X[i]
        for t in range(X[i] + 1, X[i + 1] + 1):
            if Y[i + 1] >= Y[i]: cv[t] = Y[i] + ((Y[i + 1] - Y[i]) * (t - X[i])) // dx
            else: cv[t] = Y[i] - ((Y[i] - Y[i + 1]) * (t - X[i])) // dx
    return struct.pack('<BBHHHHHHH', fl, 0, sx, lsx, lex, X[-1], fo, 0, 0), bytes(cv)

def fold(p):
    if p <= 0: return 0
    while p > 856: p >>= 1
    while p < 113: p <<= 1
    return p

def per_s3m(note, c2spd):
    o, s = note >> 4, note & 15
    if s > 11: return 0
    p = BASE[s] >> o
    if c2spd == 0: c2spd = 8363
    p = (p * 8363) // c2spd
    return fold(p)

def foldw(p):                                   # 2.2.8: XM, Perioden bis 4095
    if p <= 0: return 0
    while p > 4095: p >>= 1
    while p < 113: p <<= 1
    return p

def per_xm(n, rel, ft, k=0):
    """-> (Periode im MOD, ungefaltet). k = Oktavverschiebung des Instruments"""
    u = (n - 1 + rel) * 16 + (ft >> 3)         # 1/16 Halbton
    if u < 0: u = 0
    sem, fr = u >> 4, u & 15
    p = (BASE[sem % 12] * FRAC[fr]) >> (14 + sem // 12 - k)
    return foldw(p), min(p, 0xFFFF)

def xm_scale(eff, P, k, linear):
    """Gleiten (1, 2, 3) und Vibrato (4) auf MOD-Perioden umrechnen"""
    e, pr = eff
    if e == 0 or e >= 5: return eff
    def calc(v):
        if not P: return v
        if linear: return (((v * 237) & 0xFFFF) * P + 0x8000) >> 16
        return (v << k) & 0xFFFF
    if e == 4:
        y = pr & 15
        if not y: return eff
        return (e, (pr & 0xF0) | min(max(calc(y), 1), 15))
    if not pr or linear: return eff             # 2.2.9: linear rechnet die Wiedergabe je Takt aus der laufenden Periode
    return (e, min(max(calc(pr), 1), 255))

def bcd(v): return ((v // 10) << 4) | (v % 10)

class Out:
    def __init__(s, nch):
        s.nch = nch; s.pats = []; s.orders = []
        s.smp = [None] * MAXSMP          # (name, data, vol, ls, ll)
        s.title = b''
        s.vp = []                        # 2.1.97: Lautstaerkeebene (0 = nichts, sonst Lautstaerke + 1)
        s.env = None                     # 2.2.9: XM-Huellkurven je Sample (Kopf, Kurve)
    def newpat(s):
        s.pats.append(bytearray(64 * s.nch * 4)); s.vp.append(bytearray(64 * s.nch)); return len(s.pats) - 1
    def vol(s, p, row, ch, v):
        s.vp[p][row * s.nch + ch] = min(v, 64) + 1
    def vraw(s, p, row, ch, b):          # 2.2.9: $70+x/$80+x gleiten, $90+x/$A0+x fein, $FE Note aus
        s.vp[p][row * s.nch + ch] = b
    def cell(s, p, row, ch, smp, per, eff, par):
        o = (row * s.nch + ch) * 4
        c = s.pats[p]
        c[o] = (smp & 0xF0) | (per >> 8); c[o + 1] = per & 0xFF
        c[o + 2] = ((smp & 0x0F) << 4) | eff; c[o + 3] = par
    def free_eff(s, p, row):
        for ch in range(s.nch):
            o = (row * s.nch + ch) * 4
            if (s.pats[p][o + 2] & 0x0F) == 0 and s.pats[p][o + 3] == 0: return ch
        return None
    def seteff(s, p, row, ch, eff, par):
        o = (row * s.nch + ch) * 4
        c = s.pats[p]; c[o + 2] = (c[o + 2] & 0xF0) | eff; c[o + 3] = par
    def build(s):
        h = bytearray(s.title[:20].ljust(20, b'\0'))
        for i in range(MAXSMP):
            e = s.smp[i]
            if e is None: h += bytes(22) + struct.pack('>HBBHH', 0, 0, 0, 0, 1); continue
            name, data, vol, ls, ll = e[:5]; ftb = e[5] if len(e) > 5 else 0
            n = len(data) // 2
            if ll >= 4 and ls + ll <= len(data): a, b = ls // 2, ll // 2
            else: a, b = 0, 1
            h += name[:22].ljust(22, b'\0') + struct.pack('>HBBHH', n, ftb, min(vol, 64), a, b)
        h.append(len(s.orders)); h.append(127)
        h += bytes(s.orders).ljust(128, b'\0')
        h += {4: b'M.K.', 6: b'6CHN', 8: b'8CHN', 10: b'10CH', 12: b'12CH'}[s.nch]
        for p in s.pats: h += p
        for e in s.smp:
            if e is not None: h += e[1][:len(e[1]) // 2 * 2]
        s.vpo = len(h)
        for v in s.vp: h += v
        if s.env is not None:
            for i in range(MAXSMP): h += s.env[i][0] if s.env[i] else bytes(16)
            for i in range(MAXSMP): h += s.env[i][1] if s.env[i] else bytes(ENVC)
        return bytes(h)

def nch_out(n): return 4 if n <= 4 else min(12, (n + 1) & ~1)

def put_tempo(out, first, speed, tempo):
    """Startgeschwindigkeit in Zeile 0 des ersten Musters (freie Effektspalte)"""
    if not out.orders: return
    p = out.orders[0]
    if speed and speed != 6:
        ch = out.free_eff(p, 0)
        if ch is not None: out.seteff(p, 0, ch, 0xF, min(speed, 31))
    if tempo and tempo != 125 and tempo >= 32:
        ch = out.free_eff(p, 0)
        if ch is not None: out.seteff(p, 0, ch, 0xF, min(tempo, 255))

# ---------------- S3M ----------------
def s3m_eff(cmd, info, mem, ch):
    """S3M-Befehl (1='A') -> (MOD-Effekt, Parameter) oder None"""
    L = chr(64 + cmd) if 1 <= cmd <= 26 else ''
    if L in 'DEFKL' and info == 0: info = mem.get((ch, 'DEF' if L in 'DKL' else 'EF'), 0)
    elif L in 'DEFKL': mem[(ch, 'DEF' if L in 'DKL' else 'EF')] = info
    x, y = info >> 4, info & 15
    if L == 'A': return (0xF, min(info, 31)) if info else None
    if L == 'B': return (0xB, info)
    if L == 'C': return (0xD, info)
    if L in 'DKL':
        if y == 0xF and x: v = (0xE, 0xA0 | x)
        elif x == 0xF and y: v = (0xE, 0xB0 | y)
        elif x and y: v = (0xA, x << 4)
        else: v = (0xA, info)
        if L == 'D': return v
        if v[0] != 0xA: return (6 if L == 'K' else 5, 0)
        return (6 if L == 'K' else 5, v[1])
    if L in 'EF':
        up = L == 'F'
        if x == 0xF: return (0xE, (0x10 if up else 0x20) | y)
        if x == 0xE: return (0xE, (0x10 if up else 0x20) | (y >> 2))
        return (1 if up else 2, info)
    if L == 'G': return (3, info)
    if L == 'H': return (4, info)
    if L == 'U': return (4, (info & 0xF0) | (info & 15) >> 2)
    if L == 'J': return (0, info) if info else None
    if L == 'O': return (9, info)
    if L == 'Q': return (0xE, 0x90 | y)
    if L == 'R': return (7, info)
    if L == 'S':
        m = {1: 0x30, 2: 0x50, 3: 0x40, 4: 0x70, 8: 0x80, 0xB: 0x60, 0xC: 0xC0, 0xD: 0xD0, 0xE: 0xE0}
        return (0xE, m[x] | y) if x in m else None
    if L == 'T': return (0xF, info) if info >= 32 else None
    if L == 'X': return (8, min(info * 2, 255))
    return None

def s3m(d):
    assert d[0x2C:0x30] == b'SCRM'
    ordnum, insnum, patnum = struct.unpack_from('<HHH', d, 0x20)
    ffi = struct.unpack_from('<H', d, 0x2A)[0]
    speed, tempo = d[0x31], d[0x32]
    chmap = {}
    for c in range(32):
        if d[0x40 + c] < 16 and len(chmap) < MAXCH: chmap[c] = len(chmap)
    out = Out(nch_out(max(len(chmap), 1)))
    out.title = d[0:28].split(b'\0')[0]
    orders = list(d[0x60:0x60 + ordnum])
    ipp = 0x60 + ordnum
    insp = [struct.unpack_from('<H', d, ipp + 2 * i)[0] * 16 for i in range(insnum)]
    patp = [struct.unpack_from('<H', d, ipp + 2 * insnum + 2 * i)[0] * 16 for i in range(patnum)]
    c2 = [8363] * 100
    for i in range(min(insnum, MAXSMP)):
        o = insp[i]
        if d[o] != 1: continue
        mem = (d[o + 0x0D] << 16 | struct.unpack_from('<H', d, o + 0x0E)[0]) * 16
        ln, lb, le = struct.unpack_from('<III', d, o + 0x10)
        vol, flags = d[o + 0x1C], d[o + 0x1F]
        c2[i + 1] = struct.unpack_from('<I', d, o + 0x20)[0] & 0xFFFF or 8363
        w = 2 if flags & 4 else 1
        raw = d[mem:mem + ln * w]
        data = bytearray()
        for k in range(min(ln, MAXLEN)):
            v = raw[k * w + w - 1]
            if ffi == 2: v ^= 0x80
            data.append(v)
        ls, ll = (lb, le - lb) if flags & 1 and le > lb else (0, 0)
        if ls + ll > len(data): ll = 0
        out.smp[i] = (d[o + 0x30:o + 0x30 + 28].split(b'\0')[0][:22], data, vol, ls, ll)
    used = []
    for x in orders:
        if x == 255: break
        if x == 254 or x >= patnum or x >= MAXPAT: continue
        if len(out.orders) < 128: out.orders.append(x); used.append(x)
    np = max(out.orders) + 1 if out.orders else 0
    for p in range(np): out.newpat()
    mem = {}
    for p in range(np):
        lastins = {}
        if not patp[p]: continue
        o = patp[p] + 2; row = 0
        while row < 64:
            b = d[o]; o += 1
            if b == 0: row += 1; continue
            c = b & 31; note = ins = vol = cmd = info = None
            if b & 32: note, ins = d[o], d[o + 1]; o += 2
            if b & 64: vol = d[o]; o += 1
            if b & 128: cmd, info = d[o], d[o + 1]; o += 2
            if c not in chmap: continue
            ch = chmap[c]
            if ins: lastins[c] = ins
            smp = ins if ins and ins <= MAXSMP else 0
            per = 0; eff = None
            if note is not None and note < 254:
                si = lastins.get(c, 0)
                per = per_s3m(note, c2[si] if si < 100 else 8363)
            if note == 254: eff = (0xC, 0)
            if cmd: eff = s3m_eff(cmd, info, mem, c) or eff
            if eff is None and vol is not None and vol <= 64: eff = (0xC, vol)
            e, pr = eff if eff else (0, 0)
            out.cell(p, row, ch, smp, per, e, pr)
            if vol is not None and vol <= 64: out.vol(p, row, ch, vol)
    put_tempo(out, 0, speed, tempo)
    return out.build()

# ---------------- XM ----------------
def xm_eff(e, pr, mem, ch):
    if e in (1, 2, 0xA):
        if pr == 0: pr = mem.get((ch, e), 0)
        else: mem[(ch, e)] = pr
    if e <= 0xF:
        if e == 0 and pr == 0: return None
        return (e, pr)
    if e == 27: return (0xE, 0x90 | (pr & 15))           # R: Retrigger
    if e == 33:                                          # X: extra fein
        if pr >> 4 == 1: return (0xE, 0x10 | ((pr & 15) >> 2))
        if pr >> 4 == 2: return (0xE, 0x20 | ((pr & 15) >> 2))
    return None

def xm(d):
    assert d[0:17] == b'Extended Module: '
    hs = struct.unpack_from('<I', d, 60)[0]
    slen, rst, nch, npat, nins, flags, speed, bpm = struct.unpack_from('<HHHHHHHH', d, 64)
    orders = list(d[80:80 + min(slen, 256)])
    out = Out(nch_out(min(max(nch, 1), MAXCH)))
    out.title = d[17:37].split(b'\0')[0]
    o = 60 + hs
    pats = []
    for p in range(npat):
        phl, pk, rows, psz = struct.unpack_from('<IBHH', d, o)
        pats.append((rows, o + phl, psz)); o += phl + psz
    smpinfo = {}
    out.env = [None] * MAXSMP
    for i in range(nins):
        ihs = struct.unpack_from('<I', d, o)[0]
        name = d[o + 4:o + 26].split(b'\0')[0]
        ns = struct.unpack_from('<H', d, o + 27)[0]
        if ns == 0: o += ihs; continue
        shs = struct.unpack_from('<I', d, o + 29)[0]
        if i < MAXSMP and ihs >= 241:
            out.env[i] = xm_env(d[o + 225], d[o + 227], d[o + 228], d[o + 229], d[o + 233], struct.unpack_from('<H', d, o + 239)[0], struct.unpack_from('<24H', d, o + 129))
        o += ihs
        hdrs = []
        for k in range(ns):
            ln, ls, ll = struct.unpack_from('<III', d, o)
            vol, ft, typ, pan, rel = d[o + 12], struct.unpack_from('<b', d, o + 13)[0], d[o + 14], d[o + 15], struct.unpack_from('<b', d, o + 16)[0]
            hdrs.append((ln, ls, ll, vol, ft, typ, rel)); o += shs
        for k, (ln, ls, ll, vol, ft, typ, rel) in enumerate(hdrs):
            raw = d[o:o + ln]; o += ln
            if k != 0 or i >= MAXSMP: continue
            data = bytearray(); acc = 0
            if typ & 16:
                for j in range(ln // 2):
                    acc = (acc + struct.unpack_from('<h', raw, 2 * j)[0]) & 0xFFFF
                    if j < MAXLEN: data.append(acc >> 8)
                ls //= 2; ll //= 2
            else:
                for j in range(ln):
                    acc = (acc + raw[j]) & 0xFF
                    if j < MAXLEN: data.append(acc)
            if not typ & 3 or ll < 2 or ls + ll > len(data): ls, ll = 0, 0
            out.smp[i] = (name[:22], data, vol, ls, ll)
            smpinfo[i + 1] = (rel, ft)
    nc = min(nch, MAXCH)
    linear = flags & 1
    def run(out, kmap, mins):
      mem = {}
      pmap = {}
      curp = {}; curk = {}
      lastins = {}                              # 2.2.9: Instrument je Kanal gilt ueber die Mustergrenze weiter
      snd = {}                                  # 2.2.9: klingendes Instrument (zum Ton gleiten wechselt das Sample nicht)
      for x in orders:
        if x >= npat: continue
        if x not in pmap:
            rows, po, psz = pats[x]
            chunks = []
            q = po; end = po + psz
            for r0 in range(0, max(rows, 1), 64):
                if len(out.pats) >= MAXPAT: break
                pn = out.newpat(); chunks.append(pn)
                n = min(64, rows - r0)
                for r in range(n):
                    for c in range(nch):
                        note = ins = vol = e = pr = 0
                        if psz and q < end:
                            b = d[q]; q += 1
                            if b & 0x80:
                                if b & 1: note = d[q]; q += 1
                                if b & 2: ins = d[q]; q += 1
                                if b & 4: vol = d[q]; q += 1
                                if b & 8: e = d[q]; q += 1
                                if b & 16: pr = d[q]; q += 1
                            else:
                                note = b; ins, vol, e, pr = d[q], d[q + 1], d[q + 2], d[q + 3]; q += 4
                        if c >= nc: continue
                        if ins: lastins[c] = ins
                        smp = ins if ins <= MAXSMP else 0
                        per = 0; eff = None
                        if vol >= 0xF0 and e == 0 and pr == 0: e, pr = 3, (vol & 15) << 4      # 2.2.9: Gleiten aus der Lautstaerkespalte
                        if 1 <= note <= 96:
                            li = lastins.get(c, 0)
                            if e in (3, 5) and c in snd: li = snd[c]
                            else: snd[c] = li
                            rel, ft = smpinfo.get(li, (0, 0))
                            k = kmap.get(li, 0) if li in smpinfo else 0
                            per, raw = per_xm(note, rel, ft, k)
                            if mins is not None:
                                if li in smpinfo: mins[li] = min(mins.get(li, 0xFFFF), raw)
                                continue
                            if per: curp[c] = per; curk[c] = k
                        if mins is not None: continue
                        koff = note == 97 or (e == 20 and note == 0)      # 2.2.9: Note aus in die Ebene, der Effekt bleibt
                        if e or pr:
                            eff = xm_eff(e, pr, mem, c) or eff
                            if eff: eff = xm_scale(eff, curp.get(c, 0), curk.get(c, 0), linear)
                        if eff is None and 0x10 <= vol <= 0x50: eff = (0xC, vol - 0x10)
                        ef, p_ = eff if eff else (0, 0)
                        out.cell(pn, r, c, smp, per, ef, p_)
                        if koff: out.vraw(pn, r, c, 0xFE)
                        elif 0x10 <= vol <= 0x50: out.vol(pn, r, c, vol - 0x10)
                        elif 0x60 <= vol <= 0x9F and vol & 15: out.vraw(pn, r, c, vol + 0x10)
                if mins is None and 0 < n < 64:              # kurzes Muster: Ende markieren
                    ch = out.free_eff(pn, n - 1)
                    if ch is not None: out.seteff(pn, n - 1, ch, 0xD, 0)
            pmap[x] = chunks
        for pn in pmap[x]:
            if len(out.orders) < 128: out.orders.append(pn)
    mins = {}                                   # 2.2.8 Vorlauf: kleinste Periode je Instrument
    run(Out(out.nch), {}, mins)
    kmap = {}
    for li, m in mins.items():
        k = 0
        while m != 0xFFFF and m < 113 and k < 3: m <<= 1; k += 1
        kmap[li] = k
    for i in range(MAXSMP):
        if out.smp[i] is not None: out.smp[i] = out.smp[i] + (0x80 | (0x40 if linear else 0) | (kmap.get(i + 1, 0) << 4),)
    run(out, kmap, None)
    put_tempo(out, 0, speed, bpm)
    return out.build()

def convert(d):
    if len(d) > 0x30 and d[0x2C:0x30] == b'SCRM': return s3m(d)
    if d[:17] == b'Extended Module: ': return xm(d)
    return None
