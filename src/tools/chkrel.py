# 2.1.95: prueft "bxx *+N": N muss = 2 + Laenge der uebersprungenen Befehle sein (Ziel = Befehlsanfang)
import re, sys
SZ1 = {'rts','rtl','inc','dec','asl','lsr','rol','ror','tax','tay','txa','tya','tcd','tdc','pha','pla','phx','plx','phy','ply','phb','plb','phd','pld','phk','php','plp','clc','sec','cli','sei','xba','inx','iny','dex','dey','nop','tsx','txs','rti','tcs','tsc','txy','tyx'}
MAC = {'LDAL':4,'LDALX':4,'STAL':4,'STALX':4,'ADCL':4,'SBCL':4,'CMPL':4,'CMPLX':4,'ADCLX':4,'SBCLX':4,'EORLX':4,'ANDL':4,'ORAL':4,'EORL':4,'INCL':9,'DECL':9,'JSLF':4,'CALL':4}
def size(line, m16=True):
    t = line.split(';')[0].strip()
    t = re.sub(r'^@?\w+:\s*', '', t)
    if not t: return 0
    op = t.split()[0]; arg = t[len(op):].strip()
    if op in MAC: return MAC[op]
    o = op.lower()
    if o in SZ1 and (not arg or arg.lower() == 'a'): return 1
    if o in ('jsr','jmp') : return 4 if arg.startswith('[') else 3
    if o in ('jsl','jml'): return 4
    if o in ('bra','beq','bne','bcc','bcs','bmi','bpl','bvc','bvs'): return 2
    if o in ('brl','per'): return 3
    if o in ('rep','sep'): return 2
    if o in ('pea',): return 3
    if arg.startswith('#'): return 3 if m16 else 2
    if arg.startswith('['): return 2
    if arg.startswith('('): return 2
    if ',s' in arg: return 2
    a = arg.split(',')[0]
    if re.fullmatch(r'\$[0-9A-Fa-f]{6}', a): return 4
    if re.fullmatch(r'[A-Z][A-Z0-9_]*', a) and len(a) <= 5 and a in DP: return 2
    return 3
import glob
DP = set(re.findall(r'^([A-Z][A-Z0-9_]*)\s*=\s*\$[0-9A-Fa-f]{1,2}\b', open('app.s').read(), re.M))
def _px(t, op):
    m = re.search(r'\b' + op + r'\s+#\$([0-9A-Fa-f]{2})', t)
    return bool(m) and bool(int(m.group(1), 16) & 0x20)     # 2.1.97: auch rep #$21 usw.
def SEP(t): return _px(t, 'sep')
def REP(t): return _px(t, 'rep')
bad = 0
for f in sys.argv[1:]:
    L = open(f).read().splitlines()
    m16 = True
    for i, l in enumerate(L):
        t = l.split(';')[0]
        if SEP(t): m16 = False
        if REP(t): m16 = True
        m = re.search(r'\b(b\w\w)\s+\*\+(\d+)', t)
        if not m: continue
        n = int(m.group(2)); acc = 2; j = i + 1; ok = False; mm = m16
        while acc < n and j < len(L):
            tj = L[j].split(';')[0]
            if SEP(tj): mm = False
            acc += size(L[j], mm)
            if REP(tj): mm = True
            j += 1
        if acc != n:
            bad += 1; print('%s:%d: %s  (gerechnet %d)' % (f, i + 1, l.strip(), acc))
print('verdaechtig:', bad)
if bad: raise SystemExit('FEHLER: Sprungweite *+N passt nicht (tools/chkrel.py)')
