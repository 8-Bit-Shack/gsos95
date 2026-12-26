# 2.1.90: Schach - Perft der Engine (sce.inc) gegen tools/chessref.py,
# Zug per Klick mit Computerantwort, Netzzug empfangen/senden
from twbase import *
import twbase, t3
from emu import render
X5 = 0x320000
X8 = 0x350000
X6 = 0x330000
import sys
sys.path.insert(0, 'tools')
import chessref
cpu = boot(); settle()
def far(name, bank=X8):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = bank + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 400_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    cpu.setP(P0); settle()
def px(x, y): return cpu.mem[0xE12000 + y * 160 + x // 2] >> (0 if x & 1 else 4) & 15

from emu import render
def r8(n): return cpu.rd16(X8 + lbl[n])
def w8(n, v): cpu.wr16(X8 + lbl[n], v)
def setpos(p):
    b = X8 + lbl['SCB']
    for i in range(128): cpu.mem[b + i] = p.b[i]
    w8('SCSTM', p.stm); w8('SCCAS', p.cas); w8('SCEP', p.ep)
    cpu.wr16(X8 + lbl['SCKP'], p.kp[0]); cpu.wr16(X8 + lbl['SCKP'] + 2, p.kp[1])
def perft(d):
    cpu.A = d
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X8 + lbl['xf_sc_perft']; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30); cpu.A = d
    run(cpu, 400_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0)
    return cpu.rd16(X8 + lbl['SXN']) | cpu.rd16(X8 + lbl['SXN'] + 2) << 16
POS = [('Grundstellung', chessref.Pos(), 3),
       ('Kiwipete', chessref.from_fen('r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq -'), 2),
       ('Endspiel', chessref.from_fen('8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - -'), 3),
       ('Umwandlungen', chessref.from_fen('n1n5/PPPk4/8/8/8/8/4Kppp/5N1N b - -'), 2),
       ('Rochaden', chessref.from_fen('r3k2r/8/8/8/8/8/8/R3K2R w KQkq -'), 2),
       ('en passant', chessref.from_fen('rnbqkbnr/ppp1p1pp/8/3pPp2/8/8/PPPP1PPP/RNBQKBNR w KQkq f6'), 2)]
for name, p, dmax in POS:
    got = []; exp = []
    for d in range(1, dmax + 1):
        setpos(p)
        got.append(perft(d)); exp.append(chessref.perft(p, d))
    check(got == exp, 'Perft %s: %s (Referenz %s)' % (name, got, exp))
# 2.1.91: laufende Bewertung = vollstaendige, ueber Zufallspartien mit Sonderzuegen
import random
def callA(name, A=0):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X8 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30); cpu.A = A
    run(cpu, 50_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0)
rnd = random.Random(7); bad = 0; moves = 0; kinds = set()
for name, p, dmax in POS:
    setpos(p); callA('xf_sc_tlegal'); callA('xf_sc_evchk')
    for k in range(40):
        n = r8('SCLN')
        if not n: break
        i = rnd.randrange(n)
        kinds.add(cpu.mem[X8 + lbl['SCLM'] + 4 * i + 3] | (8 if cpu.mem[X8 + lbl['SCLM'] + 4 * i + 2] else 0))
        callA('xf_sc_tplay', i); moves += 1
        callA('xf_sc_evchk')
        if r8('SXN'): bad += 1
setpos(POS[5][1]); callA('xf_sc_tlegal'); callA('xf_sc_evchk')
ep = [i for i in range(r8('SCLN')) if cpu.mem[X8 + lbl['SCLM'] + 4 * i + 3] == 2]
check(len(ep) == 1, 'en passant in der Liste')
callA('xf_sc_tplay', ep[0]); callA('xf_sc_evchk')
check(r8('SXN') == 0, 'en passant: Bewertung stimmt')
check(bad == 0 and moves > 150, 'laufende Bewertung stimmt nach %d Zufallszuegen (%d Abweichungen, Arten %s)' % (moves, bad, sorted(kinds)))
# Fenster: neues Spiel gegen den Computer
far('xf_sc_open', X8); idle(2)
check(w('WIN') == 63 and r8('SCLN') == 20, 'Schachfenster offen, 20 legale Zuege (WIN %d, %d)' % (w('WIN'), r8('SCLN')))
wr0 = lbl['wrecs'] + (w('NWIN') - 1) * 298
wx, wy = cpu.rd16(ADDR + wr0 + 2), cpu.rd16(ADDR + wr0 + 4)
def sqxy(s):                     # Weiss unten
    f, r = s & 7, s >> 4
    return wx + 6 + f * 18 + 9, wy + 16 + (7 - r) * 18 + 9
click(*sqxy(chessref.sq('e2'))); click(*sqxy(chessref.sq('e4')))
b = X8 + lbl['SCB']
check(cpu.mem[b + chessref.sq('e4')] == 1 and cpu.mem[b + chessref.sq('e2')] == 0, 'Klick e2, e4: Bauer gezogen')
for k in range(6): idle(2)
check(r8('SCSTM') == 0 and r8('SCMN') == 2, 'Computer hat geantwortet (Zuege %d, am Zug %d)' % (r8('SCMN'), r8('SCSTM')))
lf, lt = r8('SCLF'), r8('SCLT')
print('Computer:', chessref.name(lf), chessref.name(lt))
check(cpu.mem[b + lt] & 8, 'schwarze Figur auf dem Zielfeld')
render(cpu, '/tmp/chess.png', 3)
# 2.4.11: Koenig im Schach -> roter Rahmen um sein Feld
def redcount():
    n = 0
    for y in range(200):
        row = cpu.mem[0xE12000 + y * 160:0xE12000 + y * 160 + 160]
        n += sum((v >> 4 == 7) + (v & 15 == 7) for v in row)
    return n
click(*sqxy(chessref.sq('a1'))); idle(2); r0 = redcount()
st0 = r8('SCST'); w8('SCST', 2)
click(*sqxy(chessref.sq('a1'))); idle(2); click(*sqxy(chessref.sq('a1'))); idle(2)
r1 = redcount(); render(cpu, '/tmp/chess2.png', 3)
check(r8('SCST') == 2 and r1 - r0 >= 100, 'Schach: roter Rahmen um das Koenigsfeld (%d -> %d rote Punkte)' % (r0, r1))
w8('SCST', st0); w8('SCSEL', 0xFFFF); click(wx + 200, wy + 8); idle(2)
# 2.1.92: Zuruecknehmen (Taste U): Grundstellung, Weiss am Zug
key(ord('u')); idle(2)
p0 = init = bytes(cpu.mem[b:b + 128])
check(r8('SCSTM') == 0 and r8('SCMN') == 0 and cpu.mem[b + chessref.sq('e2')] == 1 and cpu.mem[b + chessref.sq('e4')] == 0, 'U: beide Halbzuege zurueck (Zuege %d)' % r8('SCMN'))
check(sum(1 for i in range(128) if p0[i]) == 32, 'U: 32 Figuren wieder da')
key(ord('u')); idle(2)
check(r8('SCMN') == 0, 'U ohne Zuege: nichts passiert')
# Stufe: Knopf 6 (Index 5) schaltet reihum (2.1.97: fuenf Stufen)
# Anzeige-Stufe aus SCLV: 0 Anfaenger, 1 leicht, 2 mittel, 3 schwer, 4 Meister
def lvl(): return [2, 1, 2, 3, 0, 4][r8('SCLV')]
wr0 = lbl['wrecs'] + (w('NWIN') - 1) * 298
wx, wy = cpu.rd16(ADDR + wr0 + 2), cpu.rd16(ADDR + wr0 + 4)
lv = []
for k in range(5):
    click(wx + 156 + 30, wy + 50 + 5 * 16 + 7); idle(2)
    lv.append(lvl())
check(lv == [3, 4, 0, 1, 2], 'Stufe-Knopf: schwer, Meister, Anfaenger, leicht, mittel (%s)' % lv)
render(cpu, '/tmp/chess_lv.png', 3)
for k in range(2):
    click(wx + 156 + 30, wy + 50 + 5 * 16 + 7); idle(2)
render(cpu, '/tmp/chess_lv4.png', 3)
ink = sum(1 for x in range(wx + 156, wx + 230) for y in range(wy + 50 + 5 * 16, wy + 50 + 5 * 16 + 14) if px(x, y) == 0)
check(lvl() == 4 and ink > 40, 'Meister gewaehlt, Knopf beschriftet (%d Punkte)' % ink)
# leicht: Computer antwortet (Tiefe 1)
click(wx + 156 + 30, wy + 50 + 5 * 16 + 7); click(wx + 156 + 30, wy + 50 + 5 * 16 + 7); idle(2)
check(lvl() == 1, 'Stufe leicht gewaehlt')
def sqxyw(s):
    f, r = s & 7, s >> 4
    return wx + 6 + f * 18 + 9, wy + 16 + (7 - r) * 18 + 9
click(*sqxyw(chessref.sq('d2'))); click(*sqxyw(chessref.sq('d4')))
for k in range(6): idle(2)
check(r8('SCSTM') == 0 and r8('SCMN') == 2, 'leicht: Computer hat geantwortet')
click(wx + 156 + 30, wy + 50 + 4 * 16 + 7); idle(2)
check(r8('SCMN') == 0 and bytes(cpu.mem[b:b + 128]) == init, 'Knopf Zurueck: Grundstellung (Zuege %d, Unterschiede %s)' % (r8('SCMN'), [hex(i) for i in range(128) if cpu.mem[b + i] != init[i]]))
click(wx + 156 + 30, wy + 50 + 5 * 16 + 7); idle(2)
check(lvl() == 2, 'wieder mittel')
# 2.1.97: Anfaenger (jeder zweite Zug zufaellig) und Meister (Tiefe 4 mit Zeitgrenze)
def answer(sv):
    w8('SCLV', sv)
    i0 = cpu.icount
    click(*sqxyw(chessref.sq('a2'))); click(*sqxyw(chessref.sq('a3')))   # nicht im Eroeffnungsbuch
    for k in range(40):
        idle(2)
        if r8('SCMN') == 2 and r8('SCSTM') == 0: break
    mv = (r8('SCLF'), r8('SCLT'))
    ok = r8('SCMN') == 2 and r8('SCSTM') == 0 and cpu.mem[b + mv[1]] & 8
    n = cpu.icount - i0
    key(ord('u')); idle(2)
    return ok, mv, n
res = [answer(4) for k in range(8)]
moves = set(m for o, m, n in res)
check(all(o for o, m, n in res) and len(moves) >= 4, 'Anfaenger: 8 legale Antworten, %d verschiedene' % len(moves))
ok, mv, n = answer(3)
print('schwer: %s-%s, %.1f Mio. Befehle' % (chessref.name(mv[0]), chessref.name(mv[1]), n / 1e6))
ok, mv, n = answer(5)
check(ok, 'Meister: Antwort %s-%s, %.1f Mio. Befehle, abgebrochen %d' % (chessref.name(mv[0]), chessref.name(mv[1]), n / 1e6, r8('SCAB')))
# Zeitgrenze erzwingen: GetTick laeuft nach dem ersten Aufruf davon
class _T:
    n = 0
    def __get__(self, o, t=None):
        _T.n += 1
        return _T.n * 3000
type(cpu).tickofs = _T()
ok, mv, n = answer(5)
del type(cpu).tickofs
cpu.tickofs = (_T.n + 1) * 3000
check(ok and r8('SCAB') == 1, 'Meister mit erzwungener Zeitgrenze: Zug aus Tiefe 3 (%s-%s, abgebrochen %d)' % (chessref.name(mv[0]), chessref.name(mv[1]), r8('SCAB')))
w8('SCLV', 0)
# 2.1.94: Zugliste, geschlagene Figuren, Sichern/Laden
cpu.wr16(X8 + lbl['SCLV'], 1)                     # leicht
for f, t in (('e2', 'e4'), ('d2', 'd4'), ('d1', 'h5')):
    click(*sqxyw(chessref.sq(f))); click(*sqxyw(chessref.sq(t)))
    for k in range(6): idle(2)
n = r8('SCMN')
ml = [cpu.rd16(X8 + lbl['SCML'] + 2 * i) for i in range(n)]
check(n == 6 and (ml[0] & 0xFF) == chessref.sq('e2') and (ml[0] >> 8) == chessref.sq('e4') and (ml[4] >> 8) == chessref.sq('h5'), 'Zugliste: %d Halbzuege %s' % (n, [hex(x) for x in ml]))
render(cpu, '/tmp/chess_list.png', 3)
def px(x, y): return cpu.mem[0xE12000 + y * 160 + x // 2] >> (0 if x & 1 else 4) & 15
ink = sum(1 for x in range(wx + 238, wx + 306) for y in range(wy + 17, wy + 44) if px(x, y) == 0)
check(ink > 60, 'Zugliste gezeichnet (%d Punkte)' % ink)
save_b = bytes(cpu.mem[b:b + 128])
key(ord('s')); idle(2)
fn = [k for k in t3.FILES if k.upper().endswith('GSOS95.SCHACH')]
check(fn and len(t3.FILES[fn[0]]) >= 138 + 8 + 2 * n and r8('SCST') == 13, 'Sichern: Datei %s, Meldung' % fn)
key(ord('u')); idle(2); key(ord('u')); idle(2)
check(r8('SCMN') == 2, 'zwei Zuege zurueckgenommen')
click(wx + 238 + 36 + 17, wy + 155 + 6); idle(2)
check(bytes(cpu.mem[b:b + 128]) == save_b and r8('SCMN') == 6 and r8('SCST') == 14, 'Laden (Knopf): Stellung und Zuege wieder da')
ml2 = [cpu.rd16(X8 + lbl['SCML'] + 2 * i) for i in range(6)]
check(ml2 == ml, 'Laden: Zugliste wieder da')
# geschlagene Figuren: Weiss fehlt die Dame, Schwarz zwei Bauern
bb = bytearray(cpu.mem[b:b + 128])
for i in range(128):
    if bb[i] == 5: bb[i] = 0
cpu.mem[b + chessref.sq('a7')] = 0; cpu.mem[b + chessref.sq('b7')] = 0
cpu.mem[b + chessref.sq('d1')] = 0; cpu.mem[b + chessref.sq('h5')] = 0
for i in range(128):
    if cpu.mem[b + i] == 5: cpu.mem[b + i] = 0
click(wx + 156 + 30, wy + 50 + 3 * 16 + 7); idle(2)   # Drehen: neu zeichnen
click(wx + 156 + 30, wy + 50 + 3 * 16 + 7); idle(2)
render(cpu, '/tmp/chess_cap.png', 3)
cw = sum(1 for x in range(wx + 250, wx + 306) for y in range(wy + 135, wy + 152) if px(x, y) == 0)
check(cw > 15, 'geschlagene Figuren angezeigt (%d Punkte)' % cw)
key(ord('l')); idle(2)
check(bytes(cpu.mem[b:b + 128]) == save_b, 'Taste L: wieder geladen')
# 2.1.95: Remisregeln (xf_sc_after in Bank X10) direkt mit erzeugten Stellungen
X10 = 0x370000
def call10(name, A):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _X, _Y, _D = cpu.X, cpu.Y, cpu.D
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X10 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30); cpu.A = A
    run(cpu, 50_000_000, stop_at=ret)
    r = cpu.A
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.X, cpu.Y, cpu.D = _X, _Y, _D; cpu.setP(P0)
    return r
saveb = bytes(cpu.mem[b:b + 134])
def stellung(k):
    cpu.mem[b:b + 134] = bytes(134); cpu.mem[b + 4] = 6; cpu.mem[b + 0x74] = 14
    cpu.mem[b + 0x10 + (k % 4)] = 2; cpu.mem[b + 128] = 8 * (k & 1)
res = []
for i in range(9):
    stellung(i); w8('SCMN', i); res.append(call10('xf_sc_after', 1 if i == 0 else 0))
check(res[:8] == [0] * 8 and res[8] == 2, 'dritte Wiederholung erkannt %s' % res)
res = []
for i in range(101):
    cpu.mem[b:b + 134] = bytes(134); cpu.mem[b + 4] = 6; cpu.mem[b + 0x74] = 14
    cpu.mem[b + 0x20 + (i % 64)] = 2 + (i // 64); cpu.mem[b + 128] = 8 * (i & 1)
    w8('SCMN', i); res.append(call10('xf_sc_after', 1 if i in (0,) else 0))
check(res[100] == 1 and res.count(1) == 1 and 2 not in res, '50-Zuege-Regel nach 100 Halbzuegen (%s)' % res[95:])
res = []
for i in range(101):
    cpu.mem[b:b + 134] = bytes(134); cpu.mem[b + 4] = 6; cpu.mem[b + 0x74] = 14
    cpu.mem[b + 0x20 + (i % 64)] = 2 + (i // 64); cpu.mem[b + 128] = 8 * (i & 1)
    w8('SCMN', i); res.append(call10('xf_sc_after', 1 if i in (0, 60) else 0))
check(1 not in res, 'Bauernzug/Schlag setzt den Zaehler zurueck')
cpu.mem[b:b + 134] = saveb
# 2.1.95: Umwandlung waehlen (Knopf Turm)
setpos(chessref.from_fen('8/1P6/8/8/8/8/k7/4K3 w - -'))
w8('SCME', 0); w8('SCMODE', 0); w8('SCOVER', 0); w8('SCMN', 0); w8('SCAIQ', 0)
callA('xf_sc_tlegal')
click(wx + 156 + 30, wy + 50 + 3 * 16 + 7); idle(2); click(wx + 156 + 30, wy + 50 + 3 * 16 + 7); idle(2)
click(*sqxyw(chessref.sq('b7'))); click(*sqxyw(chessref.sq('b8'))); idle(2)
check(r8('SCPQ') == 1 and r8('SCST') == 19 and cpu.mem[b + chessref.sq('b7')] == 1, 'Umwandlung: Auswahl erscheint, noch nicht gezogen')
render(cpu, '/tmp/chess_pq.png', 3)
click(wx + 238 + 34, wy + 17 + 16 + 7); idle(2)
check(r8('SCPQ') == 0 and cpu.mem[b + chessref.sq('b8')] == 4 and cpu.mem[b + chessref.sq('b7')] == 0, 'Umwandlung in einen Turm (Feld b8 = %d)' % cpu.mem[b + chessref.sq('b8')])
for k in range(6): idle(2)
# 2.1.95: Eroeffnungsbuch - nach 1. e4 antwortet der Computer aus dem Buch
click(wx + 156 + 30, wy + 50 + 0 * 16 + 7); idle(2)
check(r8('SCMN') == 0, 'neue Partie gegen den PC')
click(*sqxyw(chessref.sq('e2'))); click(*sqxyw(chessref.sq('e4')))
for k in range(6): idle(2)
m1 = cpu.rd16(X8 + lbl['SCML'] + 2)
buch = {(chessref.sq(a), chessref.sq(c)) for a, c in (('e7', 'e5'), ('c7', 'c5'), ('e7', 'e6'), ('c7', 'c6'), ('d7', 'd5'))}
check(r8('SCMN') == 2 and (m1 & 0xFF, m1 >> 8) in buch, 'Antwort aus dem Buch (%s)' % hex(m1))
# Netz: Einladung empfangen -> wir Schwarz; Gegner zieht e2e4; wir antworten e7e5 (wird gesendet)
def rx(cmd):
    a = X6 + lbl['SC6IN']
    cpu.mem[a] = len(cmd); cpu.mem[a + 1:a + 1 + len(cmd)] = cmd
    cpu.wr16(X6 + lbl['SC6GOT'], 1); idle(2)
rx(b'N')
check(r8('SCMODE') == 1 and r8('SCME') == 8 and r8('SCST') == 6, 'Einladung: Netzspiel, wir Schwarz, Gegner zieht')
rx(b'Ze2e4')
check(cpu.mem[b + chessref.sq('e4')] == 1 and r8('SCSTM') == 8, 'Netzzug e2e4 angenommen')
wr0 = lbl['wrecs'] + (w('NWIN') - 1) * 298
wx, wy = cpu.rd16(ADDR + wr0 + 2), cpu.rd16(ADDR + wr0 + 4)
def sqxy(s):                     # Schwarz unten (gedreht)
    f, r = s & 7, s >> 4
    return wx + 6 + (7 - f) * 18 + 9, wy + 16 + r * 18 + 9
cpu.wr16(X6 + lbl['SC6Q'], 0)
click(*sqxy(chessref.sq('e7'))); click(*sqxy(chessref.sq('e5')))
out = bytes(cpu.mem[X6 + lbl['SC6OUT']:X6 + lbl['SC6OUT'] + cpu.rd16(X6 + lbl['SC6OL'])])
check(out == b'Ze7e5', 'eigener Zug wird gesendet: %r' % out)
rx(b'Zd1h9')
check(r8('SCST') == 9, 'ungueltiger Netzzug wird gemeldet')
render(cpu, '/tmp/chess2.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
