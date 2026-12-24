# 2.4.5: Wiedergabeliste ueber mehrere Ordner (L im Musikfenster, Klick auf die Anzeige leert)
from twbase import *
import twbase, t3, sys, os
sys.path.insert(0, 'tools')
from pdread import mount
X9 = 0x360000
v9 = lambda n: cpu.rd16(X9 + lbl[n])
IMG = os.environ.get('MODIMG', '/tmp/modimg')
r1 = mount(t3, IMG + '/MODULES.po', 4, '.SCSI2')
r2 = mount(t3, IMG + '/Audio_and_Utilities.hdv', 5, '.SCSI3')
cpu = boot(); settle()
def far(name):
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    a = X9 + lbl[name]; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
    P0 = cpu.getP(); cpu.setP(P0 & ~0x30)
    run(cpu, 400_000_000, stop_at=ret)
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S; cpu.setP(P0); settle()
def names():
    return [bytes(cpu.mem[X9 + lbl['MUNM'] + 32 * i + 1:X9 + lbl['MUNM'] + 32 * i + 1 + cpu.mem[X9 + lbl['MUNM'] + 32 * i]]).decode('latin1') for i in range(v9('MUN'))]
def mdir(): return bytes(cpu.mem[X9 + lbl['MUDIR'] + 2:X9 + lbl['MUDIR'] + 2 + cpu.mem[X9 + lbl['MUDIR']]]).decode()
far('xf_mu_open')
print('Start', mdir(), names())
check(mdir().upper() == ':SYSTEM.DISK:MUSIK', '*:MUSIK aufgeloest (%s)' % mdir())
def wpos():
    i = w('NWIN') - 1
    return cpu.rd16(ADDR + lbl['wrecs'] + i * 298 + 2), cpu.rd16(ADDR + lbl['wrecs'] + i * 298 + 4)
wx, wy = wpos(); print('Fenster', wx, wy)
click(wx + 188 + 20, wy + 14 + 6)          # Hoch
print('Hoch', mdir(), len(names()))
check(mdir().upper() == ':SYSTEM.DISK', 'Hoch: Laufwerk (%s)' % mdir())
click(wx + 188 + 20, wy + 14 + 6)          # Hoch
print('Hoch', mdir(), names())
check(mdir() == '' and set(n.upper() for n in names()) >= {':SYSTEM.DISK', ':MODULES', ':UTILS.AUDIO'}, 'Hoch: alle Laufwerke (%s)' % names())
X12 = 0x390000
v12 = lambda n: cpu.rd16(X12 + lbl[n])
def pl(i):
    a = X12 + lbl['CPL'] + 130 * i
    return bytes(cpu.mem[a + 2:a + 2 + cpu.rd16(a)]).decode('latin1')
def mupath():
    a = X9 + lbl['MUPATH']; return bytes(cpu.mem[a + 2:a + 2 + cpu.rd16(a)]).decode('latin1')
BY = wy + 148
def sel(nm):
    i = [n.upper() for n in names()].index(nm.upper()); cpu.wr16(X9 + lbl['MUSEL'], i); return i
def tracks():
    ty = [cpu.rd16(X9 + lbl['MUTY'] + 2 * i) for i in range(v9('MUN'))]
    return [i for i in range(len(ty)) if ty[i] == 2]
sel(':MODULES'); click(wx + 6 + 10, BY + 7)
check(mdir() == ':MODULES', 'im Laufwerk MODULES')
t1 = tracks(); n1 = names()
cpu.wr16(X9 + lbl['MUSEL'], t1[0]); key(ord('l'))
cpu.wr16(X9 + lbl['MUSEL'], t1[2]); key(ord('L'))
check(v12('CPLN') == 2 and pl(0).upper() == ':MODULES:' + n1[t1[0]].upper() and pl(1).upper() == ':MODULES:' + n1[t1[2]].upper(), 'L nimmt das gewaehlte Stueck auf (%d: %s, %s)' % (v12('CPLN'), pl(0), pl(1)))
cpu.wr16(X9 + lbl['MUSEL'], 0); key(ord('l'))
check(v12('CPLN') == 2, 'L auf [..]: nichts')
f = [k for k in t3.FILES if k.endswith('GSOS95.PLS')]
check(len(f) == 1 and len(t3.FILES[f[0]]) == 4 + 16 * 130 and t3.FILES[f[0]][0] == 2, '2.4.7: Liste gespeichert in %s' % f)
cpu.wr16(X12 + lbl['CPLN'], 0); cpu.wr16(X12 + lbl['CPLLD'], 0)
for k in range(260): cpu.mem[X12 + lbl['CPL'] + k] = 0
cpu.wr16(X9 + lbl['MUSEL'], t1[1]); key(ord('l'))
check(v12('CPLN') == 3 and pl(1).upper() == ':MODULES:' + n1[t1[2]].upper() and pl(2).upper() == ':MODULES:' + n1[t1[1]].upper(), 'wie nach einem Neustart: Liste wird wieder gelesen, neues Stueck dahinter (%d)' % v12('CPLN'))
cpu.wr16(X12 + lbl['CPLN'], 2)
click(wx + 188 + 20, wy + 14 + 6)          # Hoch
sel(':MODULES'); click(wx + 6 + 10, BY + 7)
sub = [n for i, n in enumerate(names()) if cpu.rd16(X9 + lbl['MUTY'] + 2 * i) == 1 and n != '..']
print('Unterordner', sub)
sel(sub[0]); click(wx + 6 + 10, BY + 7)
print('Ordner', mdir(), names()[:6])
t2 = tracks(); n2 = names()
check(mdir().upper() == ':MODULES:' + sub[0].upper() and len(t2) > 0, 'im Unterordner %s' % mdir())
cpu.wr16(X9 + lbl['MUSEL'], t2[0]); key(ord('l'))
check(v12('CPLN') == 3 and pl(2).upper() == mdir().upper() + ':' + n2[t2[0]].upper(), 'Stueck aus dem anderen Ordner auf der Liste (%s)' % pl(2))
# abspielen: gewaehltes Stueck, danach geht es nach der Liste weiter
click(wx + 6 + 10, BY + 7)
for k in range(4): settle()
check(v9('MUON') == 1, 'spielt (%s)' % mupath())
seq = []
for r in range(4):
    cpu.wr16(X9 + lbl['MUEND'], 1)
    for k in range(6): settle()
    seq.append(mupath().upper()); print('weiter', mupath(), 'ON', v9('MUON'), 'ERR', v9('MUERR'), 'CPLI', v12('CPLI'))
check(seq == [pl(1).upper(), pl(2).upper(), pl(0).upper(), pl(1).upper()] and v9('MUON') == 1, 'Stueckende: der Reihe nach durch die Liste, ringsum, ueber Ordner hinweg')
render(cpu, 'tpl_0.png', 3)
def px(x, y):
    b = cpu.mem[0xE12000 + y * 160 + x // 2]
    return b & 15 if x & 1 else b >> 4
txt = sum(1 for yy in range(8) for xx in range(44) if px(wx + 248 + xx, wy + 118 + yy) == 0)
check(txt > 40, 'Anzeige "Liste 2/3" steht (%d Punkte)' % txt)
click(wx + 248 + 20, wy + 118 + 4)
cpu.events += [(0, wx + 100, wy + 60, 0)]; settle()
txt = sum(1 for yy in range(8) for xx in range(44) if px(wx + 248 + xx, wy + 118 + yy) == 0)
check(v12('CPLN') == 0 and txt == 0, 'Klick auf die Anzeige leert die Liste (%d, %d)' % (v12('CPLN'), txt))
cur = v9('MUCUR')
cpu.wr16(X9 + lbl['MUEND'], 1)
for k in range(6): settle()
print('ohne Liste', mupath(), v9('MUCUR'), v9('MUMODE'))
