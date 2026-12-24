# 2.1.96: S3M/XM werden beim Laden in ein MOD umgesetzt (cv.inc) - Byte fuer Byte wie tools/cvref.py,
# danach spielt der Kern Takt fuer Takt wie das Referenzmodell
from twbase import *
import twbase, t3, sys, os
sys.path.insert(0, 'tools')
from modref import Ref
import cvref, mktracker
F, FS = t3.FILES, t3.FS
X9 = 0x360000
v9 = lambda n: cpu.rd16(X9 + lbl[n])
cpu = boot(); settle()
TRACE = os.environ.get('TRACE')
reg = {}; cur = {'reg': 0, 'ctl': 0}
o_wr = cpu.wr
def wr(a, v):
    a &= 0xFFFFFF
    if a == 0xE0C03C: cur['ctl'] = v & 0xFF
    elif a == 0xE0C03E: cur['reg'] = v & 0xFF
    elif a == 0xE0C03D and not cur['ctl'] & 0x40:
        reg[cur['reg']] = v & 0xFF
        if TRACE and cur['reg'] >= 0xA0 and cur['reg'] < 0xC0 and v & 0xFF == 1: print('  halt', hex(cur['reg']), hex((cpu.PBR << 16) | cpu.PC))
    o_wr(a, v)
cpu.wr = wr
o_rd = cpu.rd
def rd(a):
    a &= 0xFFFFFF
    if a in (0xE0C03C, 0xE0C03D): return 0
    return o_rd(a)
cpu.rd = rd
def far(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X9 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 80_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0)
def play(path):
    p = path.encode()
    sp = ADDR + lbl['srcpath']
    cpu.wr16(sp, len(p))
    for i, ch in enumerate(p): cpu.mem[sp + 2 + i] = ch
    far('xf_mu_try')
    cpu.hb = []                 # 2.1.88: Takt hier von Hand (kein Interrupt)

names = [('TEST.S3M', mktracker.s3m(), 400), ('TEST.XM', mktracker.xm(), 400), ('ZWEI.S3M', mktracker.s3m(7), 150)]
# echte Module nur lokal (nicht im Repo): CVREAL=Ordner
if os.environ.get('CVREAL'):
    names = [(f.upper()[-12:], open(os.path.join(os.environ['CVREAL'], f), 'rb').read(), 600) for f in sorted(os.listdir(os.environ['CVREAL']))]
ONLY = os.environ.get('ONLY')
for name, data, ticks in names:
    if ONLY and ONLY != name: continue
    F[':SYSTEM.DISK:MUSIK:' + name] = data
    FS.setdefault(':SYSTEM.DISK:MUSIK', []).append((name, 0x06))
    play(':SYSTEM.DISK:MUSIK:' + name)
    for k in [k for k in reg if k >= 0xE0 or (k & 31) != 30]: del reg[k]      # 2.3.0: der Zeitgeber (Oszillator 30) bleibt
    exp = cvref.convert(data)
    check(v9('MUON') == 1 and v9('MUERR') == 0, '%s laedt (ON %d ERR %d Kanaele %d)' % (name, v9('MUON'), v9('MUERR'), v9('MUNCH')))
    h = cpu.rd16(X9 + lbl['MUH']) | cpu.rd16(X9 + lbl['MUH'] + 2) << 16
    p = cpu.rd16(h) | cpu.rd16(h + 2) << 16
    sz = cpu.rd16(X9 + lbl['MUSZ']) | cpu.rd16(X9 + lbl['MUSZ'] + 2) << 16
    got = bytes(cpu.mem[p:p + len(exp)])
    diff = [i for i in range(len(exp)) if got[i] != exp[i]]
    if diff: open('/tmp/cv_' + name, 'wb').write(got)
    if diff: print('  erste Unterschiede', [(hex(i), got[i], exp[i]) for i in diff[:8]])
    check(sz == len(exp) and not diff, '%s: umgesetzt %d Bytes (Referenz %d), %d Abweichungen' % (name, sz, len(exp), len(diff)))
    ref = Ref(exp, vol=v9('MUVOL'), vplane=True)
    check(v9('MUNCH') == ref.nch and v9('MUHALF') == ref.half and v9('MUO0') == ref.o0, '%s: Kopf wie Referenz (%d/%d, %d/%d)' % (name, v9('MUNCH'), ref.nch, v9('MUHALF'), ref.half))
    hf = [(cpu.rd16(X9 + lbl['SAHF'] + 2 * i), ref.S[i]['hf'], cpu.rd16(X9 + lbl['SAA'] + 2 * i), ref.S[i]['saa']) for i in range(31)]
    check(all(a == b and c == d for a, b, c, d in hf), '%s: Samples wie Referenz %s' % (name, [x for x in hf if x[0] != x[1] or x[2] != x[3]][:4]))
    bad = 0
    for t in range(ticks):
        far('xf_mu_step'); ref.tick()
        got = [(reg.get(o, 0) | reg.get(0x20 + o, 0) << 8, reg.get(0x40 + o, 0), reg.get(0x80 + o, 0), reg.get(0xC0 + o, 0), reg.get(0xA0 + o, 0)) for o in range(ref.o0, 32)]
        e = ref.state()
        if got != e:
            bad += 1
            if bad < 3:
                k = [i for i in range(len(e)) if got[i] != e[i]][0]
                print('  Takt %d Pos %d Zeile %d Osz %d: Kern %s Referenz %s (EF %X EP %02X)' % (t, ref.pos, ref.row, k, got[k], e[k], ref.EF[k // 2], ref.EP[k // 2]))
            if bad > 4: break
    check(bad == 0, '%s: %d Takte gleich wie die Referenz' % (name, ticks))
    far('xf_mu_stopx') if 'xf_mu_stopx' in lbl else None
# kein Modul: Text mit Endung .XM wird abgelehnt
F[':SYSTEM.DISK:MUSIK:KAPUTT.XM'] = b'Extended Module: ' + bytes(40)
FS[':SYSTEM.DISK:MUSIK'].append(('KAPUTT.XM', 0x06))
play(':SYSTEM.DISK:MUSIK:KAPUTT.XM')
check(v9('MUON') == 0, 'kaputtes XM wird nicht gespielt (ON %d ERR %d)' % (v9('MUON'), v9('MUERR')))
print('ALLES OK' if twbase.ok else 'FEHLER')
