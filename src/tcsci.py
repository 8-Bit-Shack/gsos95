# 2.1.58: wissenschaftlicher Rechner (sin, cos, tan, ln, log, e^x, x^y)
from twbase import *
import twbase, math
X3 = 0x200000
def disp():
    a = X3 + lbl['CLDSP']; return bytes(cpu.mem[a + 1:a + 1 + cpu.mem[a]]).decode('latin-1')
cpu = boot(); settle()
key(9); key(0x15); key(0x15); key(0x0D)
check(w('WIN') == 24, 'Rechner offen')
def calc(keys):
    for c in keys: key(0x1B if c == '\x1b' else ord(c))
    return disp()
def num(s):
    s = s.replace(',', '.')
    if 'e' in s: m, e = s.split('e'); return float(m) * 10 ** int(e)
    return float(s)
T = [('c30s', 0.5, 1e-11), ('c90s', 1.0, 0), ('c180s', 0.0, 0), ('c210s', -0.5, 1e-11), ('c3n0s', -0.5, 1e-11),
     ('c60o', 0.5, 1e-11), ('c90o', 0.0, 0), ('c45t', 1.0, 1e-11), ('c720,5s', math.sin(math.radians(0.5)), 1e-11),
     ('c1x', math.e, 1e-11), ('c10x', math.exp(10), 1e-10), ('c1nx', math.exp(-1), 1e-11),
     ('c2l', math.log(2), 1e-11), ('c1000g', 3.0, 1e-11), ('c0,05l', math.log(0.05), 1e-11), ('c12345l', math.log(12345), 1e-11),
     ('c2y10=', 1024.0, 1e-10), ('c9y0,5=', 3.0, 1e-11)]
for keys, want, tol in T:
    d = calc(keys)
    try: v = num(d)
    except Exception: v = None
    good = v is not None and (abs(v - want) <= tol * max(1, abs(want)))
    check(good, '%s = %s (soll %.12g)' % (keys, d, want))
check(calc('c0l') == 'Fehler' and calc('c90t') == 'Fehler', 'ln 0 und tan 90: Fehler')
key(ord('f'))
check(cpu.rd16(ADDR + lbl['CASCI']) == 1, 'F: wissenschaftliche Tasten')
render(cpu, 'tcsci.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
