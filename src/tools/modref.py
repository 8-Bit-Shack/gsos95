# Referenzmodell des MOD-Kerns (mue.inc), Takt fuer Takt dieselbe Rechnung.
# Liefert nach jedem Takt die Klangchip-Register je Kanal:
# (Frequenz, Lautstaerke, Tabelle, Groesse, Steuerung)
import struct

FTM = [16384, 16266, 16149, 16033, 15917, 15803, 15689, 15576,
       17358, 17233, 17109, 16985, 16863, 16742, 16621, 16502]
ARM = [16384, 15464, 14596, 13777, 13004, 12274, 11585, 10935,
       10321, 9742, 9195, 8679, 8192, 7732, 7298, 6889]
SIN = [0, 24, 49, 74, 97, 120, 141, 161, 180, 197, 212, 224, 235, 244, 250, 253,
       255, 253, 250, 244, 235, 224, 212, 197, 180, 161, 141, 120, 97, 74, 49, 24]
SIGS = {b'M.K.': 4, b'M!K!': 4, b'FLT4': 4, b'4CHN': 4, b'6CHN': 6, b'8CHN': 8, b'OCTA': 8, b'CD81': 8}

def mulq(a, x): return ((a * x) >> 14) & 0xFFFF

class Ref:
    def __init__(self, data, vol=8, vplane=False):
        self.d = data; self.vol = vol; self.reg = {}; self.vplane = vplane
        self.parse(); self.upload()
        self.start()
    def b(self, o): return self.d[o]
    def w(self, o): return (self.d[o] << 8) | self.d[o + 1]
    def parse(self):
        d = self.d
        self.nch, self.nsx = 4, 31
        sig = d[1080:1084] if len(d) >= 1084 + 1024 else b''
        if sig in SIGS:
            self.nch = SIGS[sig]; self.ol, self.oo, self.op0 = 950, 952, 1084
        else:
            self.nsx = 15; self.ol, self.oo, self.op0 = 470, 472, 600
        self.pb = self.nch * 4; self.o0 = (15 - self.nch) * 2   # 2.1.92: 30/31 frei
        self.len = d[self.ol]
        self.np = max(d[self.oo:self.oo + 128]) + 1
        q = self.patofs(self.np)
        self.S = []
        for i in range(31):
            if i >= self.nsx:
                self.S.append(dict(of=0, len=0, ft=0, vol=0, ls=0, ll=0)); continue
            h = 20 + i * 30
            n = self.w(h + 22)
            s = dict(of=q)
            q += 2 * n
            s['len'] = min(2 * n, 0xFFFE) if 2 * n <= 0xFFFF else 0xFFFE
            s['ft'] = d[h + 24] & 15
            s['vol'] = min(d[h + 25], 64)
            ls = self.w(h + 26)
            if self.nsx != 15: ls = (ls * 2) & 0xFFFF
            s['ls'] = ls
            ll = (self.w(h + 28) * 2) & 0xFFFF
            if ll >= 3 and ls + ll > s['len']:
                ll = s['len'] - ls if s['len'] >= ls else 0
            s['ll'] = ll
            self.S.append(s)
        self.vpo = q if self.vplane and len(d) >= q + self.np * 64 * self.nch else 0   # 2.1.97: Lautstaerkeebene
    def patofs(self, p):
        return self.op0 + ((p * self.nch) << 8)
    def size(self, n):
        m = ((n - 1) >> 8) & 0xFF
        x, y = 0, 1
        while x < 7 and y - 1 < m: y *= 2; x += 1
        return x, y
    def alloc(self, pn, pu=None):     # 2.1.92: Ausrichtung pn, belegt pu Seiten
        if pu is None: pu = pn
        s = 0
        while s + pu <= 256:
            if all(not self.pg[k] for k in range(s, s + pu)):
                for k in range(s, s + pu): self.pg[k] = 1
                return s
            s += pn
        return 0
    # 2.1.87: Halbieren je Sample, Anschlag bis Schleifenende, Schleife auf 2^k
    def alen(self, s):
        hf = s['hf']; T = s['len'] >> hf
        if s['ll'] >= 3:
            t2 = (s['ls'] >> hf) + (s['ll'] >> hf)
            if t2 < T: T = t2
        return min(T, 32759)
    def plan(self):                     # 2.1.92: Groesse absteigend, Anschlag nur belegte Seiten
        self.pg = [1 if (k < 1 or 0x80 <= k < 0x90) else 0 for k in range(256)]   # 2.1.94: 1-7 gesichert/frei
        fail = 0
        for s in self.S: s['saa'] = s['salt'] = 0; s['saau'] = 0
        for psc in range(7, -1, -1):
            for s in self.S:
                hf = s['hf']
                if (s['len'] >> hf) < 4: continue
                T = self.alen(s)
                sc, pn = self.size(T + 9)
                if sc == psc:
                    pu = (T + 9 + 255) >> 8
                    a = self.alloc(pn, pu)
                    if not a: fail += 1
                    else: s['saa'], s['saas'], s['saau'] = a, sc, pu
                if s['ll'] < 3: continue
                l2 = s['ll'] >> hf
                if l2 < 2: continue
                sc, pn = self.size(min(l2, 32768))
                if sc != psc: continue
                a = self.alloc(pn)
                if not a: fail += 1; continue
                s['salt'], s['salts'] = a, sc
                l2 = min(l2, 32767)
                q = l2 >> (sc - 6) if sc >= 6 else (l2 << (6 - sc)) & 0xFFFF
                s['salq'] = min(q, 16384)
        return fail == 0
    def shrink(self):
        best, bi = 0, -1
        for i, s in enumerate(self.S):
            if s['hf'] >= 2: continue
            v = s['len'] >> s['hf']
            if v >= best: best, bi = v, i
        if bi < 0: return False
        s = self.S[bi]; s['hf'] += 1
        self.half = max(self.half, s['hf'])
        return True
    def upload(self):
        self.half = 0
        for s in self.S: s['hf'] = 0; s['salq'] = 0
        for s in self.S:                # 2.1.92: Anschlag ueber 32 KB halbieren
            while s['hf'] < 2:
                hf = s['hf']; T = s['len'] >> hf
                if s['ll'] >= 3:
                    t2 = (s['ls'] >> hf) + (s['ll'] >> hf)
                    if t2 < T: T = t2
                if T < 32760: break
                s['hf'] += 1; self.half = s['hf']
        while not self.plan():
            if not self.shrink(): break
    def start(self):
        self.pos = self.row = self.tk = 0; self.jp = 0; self.pdl = 0; self.jr = 0
        self.spd, self.tmp = 6, 125; self.end = 0
        z = lambda: [0] * 8
        self.V, self.Sm, self.EF, self.EP, self.P, self.PT, self.PS = z(), z(), z(), z(), z(), z(), z()
        self.VB, self.VP, self.VW, self.TB, self.TP, self.TW, self.FT = z(), z(), z(), z(), z(), z(), z()
        self.O, self.LR, self.LC, self.DN, self.TV, self.PE, self.VS, self.SC = z(), z(), z(), z(), z(), z(), z(), z()
        self.PER = [0xFFFF] * 8
        self.Sn = [0] * 8
        self.SD = [0 if (c & 3) in (0, 3) else 0x10 for c in range(8)]
    # Klangchip
    def wr(self, r, v): self.reg[r] = v & 0xFF
    @staticmethod
    def szr(sc): return sc * 8 | min(sc + 4, 7)
    def fdiv(self, sc, fh, p, f4=0):
        return (((17663360 >> (max(0, sc - 3) + fh + 4 - f4)) + (p >> 1)) // p) & 0xFFFF
    def fwr(self, o, q): self.wr(o, q & 0xFF); self.wr(0x20 + o, q >> 8)
    def freq(self, c, p):
        s = self.S[self.Sn[c]]; o = self.o0 + 2 * c   # 2.1.92: klingendes Sample
        self.fwr(o, self.fdiv(self.SC[c], s['hf'], p))
        if s['salt']:
            p2 = max(((p * s['salq'] + 512) >> 10) & 0xFFFF, 320)
            self.fwr(o + 1, self.fdiv(s['salts'], s['hf'], p2, 4))
    def setv(self, c, v):
        t = min((((v * self.vol) & 0xFFFF) * 3) >> 3, 255)   # 2.1.88: Reserve
        o = self.o0 + 2 * c
        self.wr(0x40 + o, t); self.wr(0x41 + o, t)
    def note(self, c, off):
        o = self.o0 + 2 * c
        self.wr(0xA1 + o, 1); self.wr(0xA0 + o, 1)
        s = self.S[self.Sm[c]]
        if not s['saa']: return
        T, SC = s['saa'], s['saas']
        if off:
            off = off >> s['hf']
            if off:
                if (s['saau'] or 0x80) <= off: return
                T += off
                while SC and (T & ((1 << SC) - 1)): SC -= 1
        self.Sn[c] = self.Sm[c]
        self.SC[c] = SC
        self.wr(0x80 + o, T); self.wr(0xC0 + o, self.szr(SC))
        lp = 0
        if s['salt']:
            self.wr(0xC1 + o, self.szr(s['salts'])); self.wr(0x81 + o, s['salt'])
            self.wr(0xA1 + o, self.SD[c] | 1); lp = 1
        self.PER[c] = self.P[c]; self.freq(c, self.P[c])
        self.wr(0xA0 + o, self.SD[c] | (6 if lp else 2))
    def ftp(self, c, p):
        f = self.FT[c] & 15
        return mulq(p, FTM[f]) if f else p
    def clamp(self, c, p):
        p &= 0xFFFF
        if p < 108: p = 108
        if p >= 908: p = 907
        self.P[c] = p
    def row_(self):
        q = self.patofs(self.b(self.oo + self.pos)) + self.row * self.pb
        self.jp = 0
        for c in range(self.nch):
            b0, b1, b2, b3 = self.d[q + c * 4:q + c * 4 + 4]
            ef, ep = b2 & 15, b3
            self.EF[c], self.EP[c] = ef, ep
            s = (b0 & 0xF0) | (b2 >> 4)
            if s:
                s -= 1
                if s < self.nsx:
                    self.Sm[c] = s; self.FT[c] = self.S[s]['ft']; self.V[c] = self.S[s]['vol']
            if self.vpo:
                v = self.d[self.vpo + (q - self.op0) // 4 + c]
                if v: self.V[c] = v - 1
            if ef == 9 and ep: self.O[c] = ep
            if ef == 0xE and (ep & 0xF0) == 0x50: self.FT[c] = ep & 15
            per = ((b0 & 15) << 8) | b1
            if per:
                pf = self.ftp(c, per)
                if ef in (3, 5): self.PT[c] = pf
                elif ef == 0xE and (ep & 0xF0) == 0xD0 and ep & 15: self.DN[c] = pf
                else:
                    self.P[c] = pf
                    if not self.VW[c] & 4: self.VB[c] = 0
                    if not self.TW[c] & 4: self.TB[c] = 0
                    self.note(c, self.O[c] if ef == 9 else 0)
            self.fx0(c, ef, ep)
        jp = self.jp
        if jp:
            if jp & 0x2000:
                self.row = jp & 0x3F; return
            if jp & 0x8000:
                t = jp & 0x7F
                if t <= self.pos: self.end = 1
                self.pos = t
                self.row = self.jr if jp & 0x4000 else 0
            else:
                self.row = self.jr; self.pos += 1
        else:
            self.row += 1
            if self.row < 64: return
            self.row = 0; self.pos += 1
        if self.row >= 64: self.row = 0
        if self.pos >= self.len: self.end = 1; self.pos = 0
    def pan(self, c, right):
        self.SD[c] = 0x10 if right else 0; self.PER[c] = 0xFFFF
    def fx0(self, c, ef, ep):
        if ef == 3:
            if ep: self.PS[c] = ep
        elif ef == 4:
            if ep & 0xF0: self.VP[c] = (self.VP[c] & 0x0F) | (ep & 0xF0)
            if ep & 0x0F: self.VP[c] = (self.VP[c] & 0xF0) | (ep & 0x0F)
        elif ef == 7:
            if ep & 0xF0: self.TP[c] = (self.TP[c] & 0x0F) | (ep & 0xF0)
            if ep & 0x0F: self.TP[c] = (self.TP[c] & 0xF0) | (ep & 0x0F)
        elif ef == 8: self.pan(c, ep >= 0x80)
        elif ef in (5, 6, 0xA): self.VS[c] = ep
        elif ef == 0xB: self.jp = 0x8000 | (ep & 0x7F)
        elif ef == 0xC: self.V[c] = min(ep, 64)
        elif ef == 0xD:
            self.jr = (ep >> 4) * 10 + (ep & 15)
            self.jp = self.jp | 0x4000 if self.jp & 0x8000 else 0x4000
        elif ef == 0xF:
            if ep:
                if ep < 32: self.spd = ep
                else: self.tmp = ep
        elif ef == 0xE:
            sub, x = ep >> 4, ep & 15
            if sub == 1: self.clamp(c, self.P[c] - x)
            elif sub == 2: self.clamp(c, self.P[c] + x)
            elif sub == 4: self.VW[c] = x
            elif sub == 7: self.TW[c] = x
            elif sub == 8: self.pan(c, x >= 8)
            elif sub == 6:
                if x == 0: self.LR[c] = self.row
                else:
                    if self.LC[c] == 0: self.LC[c] = x; self.jp = self.LR[c] | 0x2000
                    else:
                        self.LC[c] -= 1
                        if self.LC[c]: self.jp = self.LR[c] | 0x2000
            elif sub == 0xA: self.V[c] = min(self.V[c] + x, 64)
            elif sub == 0xB: self.V[c] = max(self.V[c] - x, 0)
            elif sub == 0xC:
                if x == 0: self.V[c] = 0
            elif sub == 0xE:
                if self.pdl == 0: self.pdl = x
    def wave(self, pos, w):
        t = w & 3; neg = pos >= 32
        if t == 0: return SIN[pos & 31], neg
        if t == 1:
            v = (pos & 31) * 8
            return (255 - v if neg else v), neg
        return 255, neg
    def xa(self, c):
        vs = self.VS[c]
        if vs >= 0x10: self.V[c] = min(self.V[c] + (vs >> 4), 64)
        else: self.V[c] = max(self.V[c] - (vs & 15), 0)
    def fx(self):
        for c in range(self.nch):
            ef, ep = self.EF[c], self.EP[c]
            if ef == 0:
                if ep:
                    n = self.tk % 3
                    if n:
                        semi = ep >> 4 if n == 1 else ep & 15
                        self.PE[c] = mulq(self.P[c], ARM[semi]) | 0x8000
            elif ef == 1:
                p = self.P[c] - ep
                self.clamp(c, p if p >= 0 else 0)
            elif ef == 2: self.clamp(c, self.P[c] + ep)
            elif ef in (3, 5):
                pt = self.PT[c]
                if pt and self.P[c] != pt:
                    p, ps = self.P[c], self.PS[c]
                    if p > pt:
                        q = p - ps
                        self.P[c] = pt if (q < 0 or q < pt) else q
                    else:
                        q = (p + ps) & 0xFFFF
                        self.P[c] = pt if q >= pt else q
                if ef == 5: self.xa(c)
            elif ef in (4, 6):
                val, neg = self.wave(self.VB[c], self.VW[c])
                dd = ((val * (self.VP[c] & 15)) & 0xFFFF) >> 7
                e = (self.P[c] - dd) if neg else (self.P[c] + dd)
                self.PE[c] = (e & 0xFFFF) | 0x8000
                self.VB[c] = (self.VB[c] + ((self.VP[c] >> 4) & 15)) & 63
                if ef == 6: self.xa(c)
            elif ef == 7:
                val, neg = self.wave(self.TB[c], self.TW[c])
                dd = ((val * (self.TP[c] & 15)) & 0xFFFF) >> 6
                v = max(self.V[c] - dd, 0) if neg else min(self.V[c] + dd, 64)
                self.TV[c] = v | 0x8000
                self.TB[c] = (self.TB[c] + ((self.TP[c] >> 4) & 15)) & 63
            elif ef == 0xA: self.xa(c)
            elif ef == 0xE:
                sub, x = ep & 0xF0, ep & 15
                if sub == 0x90:
                    if x and self.tk % x == 0: self.note(c, 0)
                elif sub == 0xC0:
                    if x == self.tk: self.V[c] = 0
                elif sub == 0xD0:
                    if x == self.tk and self.DN[c]:
                        self.P[c] = self.DN[c]; self.DN[c] = 0; self.note(c, 0)
    def out(self):
        for c in range(self.nch):
            if self.PE[c] & 0x8000:
                p = self.PE[c] & 0x7FFF; self.PE[c] = 0
            else: p = self.P[c]
            if p < 57: p = 57
            if p != self.PER[c]:
                self.PER[c] = p; self.freq(c, p)
            if self.TV[c] & 0x8000:
                v = self.TV[c] & 0x7F; self.TV[c] = 0
            else: v = self.V[c]
            self.setv(c, v)
    def tick(self):
        if self.tk == 0: self.row_()
        else: self.fx()
        self.out()
        self.tk += 1
        if self.tk >= self.spd:
            if self.pdl: self.pdl -= 1; self.tk = 1
            else: self.tk = 0
    def state(self):
        r = self.reg
        return [(r.get(o, 0) | r.get(0x20 + o, 0) << 8, r.get(0x40 + o, 0), r.get(0x80 + o, 0), r.get(0xC0 + o, 0), r.get(0xA0 + o, 0))
                for o in range(self.o0, 32)]
