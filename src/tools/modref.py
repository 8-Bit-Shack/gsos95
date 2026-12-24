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
SIGS = {b'M.K.': 4, b'M!K!': 4, b'FLT4': 4, b'4CHN': 4, b'6CHN': 6, b'8CHN': 8, b'OCTA': 8, b'CD81': 8, b'10CH': 10, b'12CH': 12}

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
        self.nch, self.nsx = 4, 31; self.wide = 0; self.lin = 0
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
            s['ft'] = d[h + 24] & 15; s['oc'] = (d[h + 24] >> 4) & 3
            if d[h + 24] & 0x80: self.wide = 1
            if d[h + 24] & 0x40: self.lin = 1    # 2.2.9: XM mit linearen Frequenzen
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
        q += self.np * 64 * self.nch                # 2.2.9: Huellkurven (nur XM)
        self.envo = q if self.vpo and len(d) >= q + 31 * 16 + 31 * 326 else 0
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
        T = min(T, 32759)
        tc = self.tcalc(s)
        if tc: T = tc[0] - 9            # 2.4.10: geteilt -> nur der Anfang
        return T
    def tact(self, s):
        return s.get('sp') and not s['hf'] and s['ll'] < 3
    def tcalc(self, s, force=False):
        """2.4.10: Sample auf zwei Tabellen teilen -> (2^k, Rest, Tabelle des Rests) oder None"""
        if not force and not self.tact(s): return None
        T = s['len']; K = 0x4000
        while K > T + 8:
            K >>= 1
            if K < 512: return None
        R = T + 9 - K; J = 256
        while J < R + 9: J *= 2
        return (K, R, J) if J < K else None
    def squeeze(self):
        if self.wide: return False
        best, bl, bi = 0, 0xFFFF, -1
        for i, s in enumerate(self.S):
            if s.get('sq') or s['hf'] or s['len'] < 4 or not 513 <= s['ll'] <= 32768: continue
            J = 1024
            while J < s['ll']: J *= 2
            if s['ll'] > J - (J >> 2): continue
            if J > best or (J == best and s['ll'] < bl): best, bl, bi = J, s['ll'], i
        if bi < 0: return False
        self.S[bi]['sq'] = 1
        return True
    def split(self):
        best, bi = 0, -1
        for i, s in enumerate(self.S):
            if s.get('sp') or s['hf'] or s['ll'] >= 3 or not 512 <= s['len'] < 32760: continue
            tc = self.tcalc(s, True)
            if tc and tc[0] - tc[2] > best: best, bi = tc[0] - tc[2], i
        if bi < 0: return False
        self.S[bi]['sp'] = 1
        return True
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
                tc = self.tcalc(s)
                if tc:
                    sc = 0
                    while (256 << sc) < tc[2]: sc += 1
                    if sc == psc:
                        a = self.alloc(tc[2] >> 8, (tc[1] + 9 + 255) >> 8)
                        if not a: fail += 1
                        else: s['salt'], s['salts'], s['salq'] = a, sc, 16384
                if s['ll'] < 3: continue
                l2 = s['ll'] >> hf
                if l2 < 2: continue
                sqa = s.get('sq') and not hf and not self.wide     # 2.4.10: gestauchte Schleife
                sc, pn = self.size((min(l2, 32768) + 1) >> 1 if sqa else min(l2, 32768))
                if sc != psc: continue
                a = self.alloc(pn)
                if not a: fail += 1; continue
                s['salt'], s['salts'] = a, sc
                l2 = min(l2, 32767)
                if sc == 0:                                   # 2.2.9: kurze Schleife 2, 4, 8 ... mal
                    while l2 <= 128: l2 *= 2
                q = l2 >> (sc - 6) if sc >= 6 else (l2 << (6 - sc)) & 0xFFFF
                s['salq'] = min(q, 32767) if sqa else min(q, 16384)
        return fail == 0
    def shrink(self):
        best, bi = 0, -1
        for i, s in enumerate(self.S):
            if s['hf'] >= 7: continue                    # 2.2.9: bis 1/128 (vorher 1/4 - der Rest fehlte ganz)
            v = s['len'] >> s['hf']
            if v >= best: best, bi = v, i
        if bi < 0: return False
        s = self.S[bi]; s['hf'] += 1
        self.half = max(self.half, s['hf'])
        return True
    def dedupe(self):
        """2.2.9: nie gespielte Samples und Doppelte (gleiche Daten und Schleife) brauchen kein Klang-RAM"""
        d = self.d; used = set()
        for o in range(self.op0, self.op0 + self.np * self.nch * 256, 4):
            x = (d[o] & 0xF0) | (d[o + 2] >> 4)
            if x: used.add(x - 1)
        for i, s in enumerate(self.S):
            s['len0'] = s['len']; s['dup'] = 0
            if s['len'] == 0: continue
            if i not in used: s['len'] = 0; continue
            for j in range(i):
                m = self.S[j]
                if (m['len0'] == s['len0'] and not m['dup'] and m['len'] and m['ls'] == s['ls'] and m['ll'] == s['ll']
                        and d[m['of']:m['of'] + m['len0']] == d[s['of']:s['of'] + s['len0']]):
                    s['dup'] = j + 1; s['len'] = 0; break
    def undup(self):
        for s in self.S:
            s['len'] = s['len0']
            if s['dup']:
                m = self.S[s['dup'] - 1]
                for k in ('saa', 'saas', 'saau', 'hf', 'salt', 'salts', 'salq'):
                    if k in m: s[k] = m[k]
    def upload(self):
        self.dedupe()
        self.half = 0
        for s in self.S: s['hf'] = 0; s['salq'] = 0
        for s in self.S:                # 2.1.92: Anschlag ueber 32 KB halbieren
            while s['hf'] < 7:
                hf = s['hf']; T = s['len'] >> hf
                if s['ll'] >= 3:
                    t2 = (s['ls'] >> hf) + (s['ll'] >> hf)
                    if t2 < T: T = t2
                if T < 32760: break
                s['hf'] += 1; self.half = s['hf']
        while not self.plan():
            if self.split() or self.squeeze(): continue          # 2.4.10
            if not self.shrink(): break
        self.undup()
    def start(self):
        self.pos = self.row = self.tk = 0; self.jp = 0; self.pdl = 0; self.jr = 0
        self.spd, self.tmp = 6, 125; self.end = 0
        z = lambda: [0] * 12
        self.V, self.Sm, self.EF, self.EP, self.P, self.PT, self.PS = z(), z(), z(), z(), z(), z(), z()
        self.VB, self.VP, self.VW, self.TB, self.TP, self.TW, self.FT = z(), z(), z(), z(), z(), z(), z()
        self.O, self.LR, self.LC, self.DN, self.TV, self.PE, self.VS, self.SC = z(), z(), z(), z(), z(), z(), z(), z()
        self.PER = [0xFFFF] * 12
        self.ET, self.KO, self.VC = z(), z(), z(); self.FD = [0x8000] * 12
        self.Sn = [0] * 12
        self.SD = [0 if (c & 3) in (0, 3) else 0x10 for c in range(12)]
        self.dtf(); self.wr(0x5E, 0); self.wr(0x9E, 0); self.wr(0xDE, 0); self.wr(0xBE, 8)   # 2.3.0: Zeitgeber
    def dtf(self):
        """2.3.0: Oszillator 30 gibt den Takt: Frequenz = Tempo * 510 / 256 (249 = 50 Hz)"""
        f = 2 * self.tmp - ((self.tmp + 64) >> 7)
        self.wr(0x1E, f); self.wr(0x3E, f >> 8)
    # Klangchip
    def wr(self, r, v): self.reg[r] = v & 0xFF
    @staticmethod
    def szr(sc, hf=0): return sc * 8 | min(sc + 4 + hf, 7)      # 2.2.9: halbiert -> feinere Aufloesung
    def fdiv(self, sc, fh, p, f4=0, oc=0):
        fh -= min(sc + 4 + fh, 7) - min(sc + 4, 7)
        sh = max(0, sc - 3) + fh + 4 - f4 - oc; ps = 0
        if sh < 0: ps, sh = -sh, 0
        q = (((17663360 >> sh) + (p >> 1)) // p) & 0xFFFF
        for _ in range(ps): q = min(q * 2, 0xFFFF) if q * 2 <= 0xFFFF else 0xFFFF
        return q
    def fwr(self, o, q): self.wr(o, q & 0xFF); self.wr(0x20 + o, q >> 8)
    def freq(self, c, p):
        s = self.S[self.Sn[c]]; o = self.o0 + 2 * c   # 2.1.92: klingendes Sample
        self.fwr(o, self.fdiv(self.SC[c], s['hf'], p, 0, s['oc']))
        if s['salt']:
            p2 = max(((p * s['salq'] + 512) >> 10) & 0xFFFF, 320)
            f4 = 4
            if p2 >= 0x8000: p2 >>= 1; f4 = 3     # 2.2.8: Teiler nur 15 Bits
            self.fwr(o + 1, self.fdiv(s['salts'], s['hf'], p2, f4, s['oc']))
    def env(self, c, v):
        """2.2.9: Lautstaerke 0..64 -> Viertelstufen 0..255 mit Huellkurve und Ausblenden, danach einen Takt weiter"""
        d = self.d; h = self.envo + self.Sm[c] * 16
        fl = d[h]
        if self.tk and self.VC[c]:                  # Lautstaerkespalte gleitet
            x = self.VC[c] & 15
            if self.VC[c] >= 0x80: self.V[c] = min(self.V[c] + x, 64)
            else: self.V[c] = max(self.V[c] - x, 0)
            if not self.tv: v = self.V[c]
        e = 64
        if fl & 1: e = d[self.envo + 496 + self.Sm[c] * 326 + self.ET[c]]
        w = (v * e) >> 4
        f = self.FD[c] >> 8 if self.KO[c] else 128
        v4 = min((w * f) >> 7, 255)
        if self.KO[c]:
            fo = d[h + 10] | d[h + 11] << 8
            self.FD[c] = self.FD[c] - fo if self.FD[c] > fo else 0
        if fl & 1:
            t = self.ET[c]
            g = lambda k: d[h + k] | d[h + k + 1] << 8
            if fl & 2 and not self.KO[c] and t == g(2): pass
            else:
                if t < g(8): t += 1
                if fl & 4 and t >= g(6) and not (fl & 8 and self.KO[c]): t = g(4)
            self.ET[c] = t
        return v4
    def setv(self, c, v):
        if self.envo:
            t = min((((v * self.vol) & 0xFFFF) * 3) >> 5, 255)   # 2.2.9: Viertelstufen
        else:
            t = min((((v * self.vol) & 0xFFFF) * 3) >> 3, 255)   # 2.1.88: Reserve
        o = self.o0 + 2 * c
        self.wr(0x40 + o, t); self.wr(0x41 + o, t)
    def note(self, c, off):
        if not self.P[c]: return                    # 2.2.9: noch keine Tonhoehe (E9x vor der ersten Note)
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
        self.wr(0x80 + o, T); self.wr(0xC0 + o, self.szr(SC, s['hf']))
        lp = 0
        if s['salt'] and not (s['ll'] < 3 and T != s['saa']):     # 2.4.10: geteilt + 9xx -> nur der Anfang
            self.wr(0xC1 + o, self.szr(s['salts'], s['hf'])); self.wr(0x81 + o, s['salt'])
            self.wr(0xA1 + o, self.SD[c] | (1 if s['ll'] >= 3 else 3)); lp = 1
        self.PER[c] = self.P[c]; self.freq(c, self.P[c])
        self.wr(0xA0 + o, self.SD[c] | (6 if lp else 2))
    def ftp(self, c, p):
        f = self.FT[c] & 15
        return mulq(p, FTM[f]) if f else p
    def clamp(self, c, p):
        p &= 0xFFFF
        if p < 108: p = 108
        if self.wide:
            if p >= 4096: p = 4095
        elif p >= 908: p = 907
        self.P[c] = p
    def lind(self, c, x, up):
        """2.2.9: Gleiten bei linearen Frequenzen: x/16 Halbton je Takt = Periode * x * 237 / 65536,
        gerechnet mit der Periode in der Mitte des Schritts (up: Ton hoeher, Periode kleiner)"""
        if not self.lin or not x: return x
        k = (x * 237) & 0xFFFF
        d = (k * self.P[c] + 0x8000) >> 16
        m = self.P[c] - (d >> 1) if up else self.P[c] + (d >> 1)
        return max((k * (m & 0xFFFF) + 0x8000) >> 16, 1)
    def row_(self):
        q = self.patofs(self.b(self.oo + self.pos)) + self.row * self.pb
        self.jp = 0
        for c in range(self.nch):
            b0, b1, b2, b3 = self.d[q + c * 4:q + c * 4 + 4]
            ef, ep = b2 & 15, b3
            self.EF[c], self.EP[c] = ef, ep
            s = (b0 & 0xF0) | (b2 >> 4); s0 = s
            if s:
                s -= 1
                if s < self.nsx:
                    self.Sm[c] = s; self.FT[c] = self.S[s]['ft']; self.V[c] = self.S[s]['vol']
            if self.vpo:
                v = self.d[self.vpo + (q - self.op0) // 4 + c]
                self.VC[c] = 0
                if self.envo and s0 and v != 0xFE:   # 2.2.9: Instrument -> Huellkurve von vorn
                    self.ET[c] = 0; self.KO[c] = 0; self.FD[c] = 0x8000
                if v == 0xFE:
                    self.KO[c] = 1
                    if not (self.envo and self.d[self.envo + self.Sm[c] * 16] & 1): self.V[c] = 0
                elif v >= 0xA0: self.V[c] = min(self.V[c] + (v & 15), 64)
                elif v >= 0x90: self.V[c] = max(self.V[c] - (v & 15), 0)
                elif v >= 0x70: self.VC[c] = v
                elif v: self.V[c] = v - 1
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
                else: self.tmp = ep; self.dtf()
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
                p = self.P[c] - self.lind(c, ep, 1)
                self.clamp(c, p if p >= 0 else 0)
            elif ef == 2: self.clamp(c, self.P[c] + self.lind(c, ep, 0))
            elif ef in (3, 5):
                pt = self.PT[c]
                if pt and self.P[c] != pt:
                    p = self.P[c]; ps = self.lind(c, self.PS[c], p > pt)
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
                if self.envo: neg = not neg          # 2.2.9: XM (FT2) beginnt nach oben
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
            self.tv = 0
            if self.TV[c] & 0x8000:
                v = self.TV[c] & 0x7F; self.TV[c] = 0; self.tv = 1
            else: v = self.V[c]
            if self.envo: v = self.env(c, v)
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
