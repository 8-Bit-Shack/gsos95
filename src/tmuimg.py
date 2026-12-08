# 2.1.87: Musik-Dateiliste mit echten Laufwerken (MODULES.po, Audio_and_Utilities.hdv)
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
render(cpu, 'tmuimg_0.png', 3)
def openrow(nm):
    i = [n.upper() for n in names()].index(nm.upper())
    cpu.wr16(X9 + lbl['MUTOP'], max(0, i - 3))
    row = i - v9('MUTOP')
    click(wx + 6 + 30, wy + 28 + 2 + row * 10 + 5)
openrow(':MODULES')
print('MODULES', mdir(), v9('MUN'))
check(mdir() == ':MODULES' and v9('MUN') == 1 + 1 + 50, 'MODULES: .., MOD1 und 50 MODs (%d)' % v9('MUN'))
render(cpu, 'tmuimg_1.png', 3)
openrow('MOD1')
print('MOD1', mdir(), v9('MUN'))
check(mdir() == ':MODULES:MOD1' and v9('MUN') >= 30, 'Unterordner MOD1 (%d Eintraege)' % v9('MUN'))
key(0x7F); key(0x7F)                              # Entf: zweimal hoch
check(mdir() == '', 'Entf: zurueck zur Laufwerksliste')
for p in (':UTILS.AUDIO', 'SW.AURAL', 'AMI.MOD.PLAYERS', 'MODS'): openrow(p)
nm = names()
print('MODS', mdir(), len(nm), nm[:6])
check(mdir() == ':UTILS.AUDIO:SW.AURAL:AMI.MOD.PLAYERS:MODS' and sum(1 for n in nm if n.upper().startswith('MOD.')) == 27, 'Amiga-Namen MOD.xxx werden angezeigt (%d)' % len(nm))
render(cpu, 'tmuimg_2.png', 3)
# spielen: ein grosses Modul (ueber 256 KB) und ein Amiga-benanntes
for p, n in (((':MODULES', 'DOPE.MOD'),) if os.environ.get('DOPE') else ((':UTILS.AUDIO:SW.AURAL:AMI.MOD.PLAYERS:MODS', 'MOD.ODYSSEY6'), (':MODULES', 'SPACEDEBRIS.MOD'), (':MODULES', 'DOPE.MOD'))):
    cpu.wr16(X9 + lbl['MUDIR'], len(p)); cpu.mem[X9 + lbl['MUDIR'] + 2:X9 + lbl['MUDIR'] + 2 + len(p)] = p.encode()
    far('xf_mu_open')
    i = [x.upper() for x in names()].index(n.upper())
    cpu.wr16(X9 + lbl['MUSEL'], i); key(0x0D)
    for k in range(6): settle()
    print(n, 'ON', v9('MUON'), 'ERR', v9('MUERR'), 'Kanaele', v9('MUNCH'), 'halb', v9('MUHALF'), 'LEN', v9('MULEN'))
    if n == 'DOPE.MOD':                  # 28 Kanaele ("28CH"): klare Meldung statt Absturz
        check(v9('MUON') == 0 and v9('MUERR') == 3, 'DOPE.MOD (28 Kanaele) abgelehnt mit Meldung "zu viele Kanaele"')
    else:
        check(v9('MUON') == 1 and v9('MUERR') == 0, '%s spielt' % n)
key(0x1B)
print('ALLES OK' if twbase.ok else 'FEHLER')
