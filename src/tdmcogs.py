# Geraete-Manager: eine CoGS-Karte im Steckplatz wird beim Namen genannt
# (dm_cogs, xf_cg_at in net.s; cogssim.py in Steckplatz 3).   python3 tdmcogs.py
import sys
from twbase import *
import twbase, t3
from cogssim import CoGS
X7 = 0x340000
def w7(n): return twbase.cpu.rd16(X7 + lbl[n])
def lines():
    out = []
    for i in range(w7('DMN')):
        a = X7 + lbl['DMLN'] + i * 56
        out.append(bytes(twbase.cpu.mem[a + 1:a + 1 + twbase.cpu.mem[a]]).decode('latin-1'))
    return out
def dm():
    key(9); key(0x15); key(0x0A); key(0x15)
    for i in range(6): key(0x0A)
    key(0x0D)
    check(w('WIN') == 51, 'Geraete-Manager offen (WIN %d)' % w('WIN'))
    return lines()
def sp(slot):                                       # SmartPort-Kennung im ROM des Steckplatzes
    for o, v in ((1, 0x20), (3, 0x00), (5, 0x03), (7, 0x00), (0xFB, 0x00)):
        twbase.cpu.mem[0xE0C000 + slot * 256 + o] = v
def start():
    boot(); settle()
    if w('WIN') == 61: key(0x1B)
    twbase.cpu.mem[0xC02D] = 0xB6; twbase.cpu.mem[0xE0C02D] = 0xB6     # Steckplaetze 1, 2, 4, 5, 7: eigene Karte
# 1. keine CoGS-Karte: SmartPort-Karte in 5 wie bisher
start(); sp(5)
L = dm()
check(any(l.strip().startswith('5: SmartPort') for l in L), 'ohne CoGS: Steckplatz 5 ist eine SmartPort-Karte')
check(not any('CoGS' in l for l in L), 'und nirgends CoGS')
key(0x1B)
# 2. CoGS-Karte in Steckplatz 3
card = CoGS(net)
oldrd, oldwr = t3.AppCPU.io_rd, t3.AppCPU.io_wr
reads = []
def io_rd(s, r):
    if 0x90 <= r <= 0xFF and not 0xB0 <= r <= 0xBF: reads.append(r)
    if 0xB0 <= r <= 0xBF: return card.io_rd(r - 0xB0)
    return oldrd(s, r)
def io_wr(s, r, v):
    if 0xB0 <= r <= 0xBF: card.io_wr(r - 0xB0, v); return
    oldwr(s, r, v & 0xFF)
t3.AppCPU.io_rd, t3.AppCPU.io_wr = io_rd, io_wr
start(); sp(5); sp(3)
for o, v in ((1, 0x20), (3, 0x00), (5, 0x03), (7, 0x3C)):              # Laufwerkskarte in 4
    twbase.cpu.mem[0xE0C400 + o] = v
slot0, x0 = w('NCSLOT'), w('NSLOTX')
del reads[:]
L = dm()
for l in L[:9]: print('   |' + repr(l))
check(any(l.strip().startswith('3: CoGS') for l in L), 'Steckplatz 3: CoGS-Karte')
check(any(l.strip().startswith('5: SmartPort') for l in L), 'Steckplatz 5 bleibt eine SmartPort-Karte')
check(not any(0xC0 <= r <= 0xCF for r in reads), 'die Laufwerkskarte in 4 wird nicht gelesen (%s)' % sorted(set(hex(r) for r in reads)))
check(not any(0xE0 <= r <= 0xEF for r in reads), 'Steckplatz 6 auch nicht')
check((w('NCSLOT'), w('NSLOTX')) == (slot0, x0), 'Steckplatz des Netzwerks unveraendert')
check(not [x for x in net.log if x[0] == 'cogs'], 'kein Befehl an die Karte')
if len(sys.argv) > 1: render(twbase.cpu, sys.argv[1] + '/dm_cogs.png', 3)
twbase.cpu.wr16(twbase.cpu.D + 0x54, 1); key(ord('r'))
L = lines()
check(any(l.strip().startswith('3: CoGS card') for l in L), 'englisch: CoGS card')
print('ALLES OK' if twbase.ok else 'FEHLER')
sys.exit(0 if twbase.ok else 1)
