# 2.4.7: Autostart-Ordner: erstes Textdokument in den Editor, erstes Musikstueck spielen
import t3, os, sys
sys.path.insert(0, 'tools')
from pdread import mount
IMG = os.environ.get('MODIMG', '/tmp/modimg')
r1 = mount(t3, IMG + '/MODULES.po', 4, '.SCSI2')
mods = [k for k in t3.FILES if k.upper().startswith(':MODULES:') and k.upper().endswith('.MOD')]
name = sorted(mods)[0].split(':')[-1]
t3.FS[':SYSTEM.DISK'].append(('AUTOSTART', 0x0F))
t3.FS[':SYSTEM.DISK:AUTOSTART'] = [('NOTIZ', 0x04), (name, 0xF4), ('ZWEI', 0x04)]
t3.FILES[':SYSTEM.DISK:AUTOSTART:NOTIZ'] = b'Guten Morgen\rheute: Testen\r'
t3.FILES[':SYSTEM.DISK:AUTOSTART:ZWEI'] = b'zwei\r'
t3.FILES[':SYSTEM.DISK:AUTOSTART:' + name] = t3.FILES[sorted(mods)[0]]
from twbase import *
X9, X12 = 0x360000, 0x390000
cpu = boot(); settle(); settle(); settle()
v9 = lambda n: cpu.rd16(X9 + lbl[n]); v12 = lambda n: cpu.rd16(X12 + lbl[n])
def edpath(): return bytes(cpu.mem[ADDR + lbl['EDPATH'] + 2:ADDR + lbl['EDPATH'] + 2 + cpu.mem[ADDR + lbl['EDPATH']]]).decode('latin1')
render(cpu, 'tauto_0.png', 2)
print('Fenster', w('NWIN'), 'Editor', repr(edpath()), 'MUON', v9('MUON'), 'CAUT', v12('CAUT'), v12('CAUE'), v12('CAUM'))
check(v12('CAUT') == 1 and v12('CAUE') == 1 and v12('CAUM') == 1, 'Ordner gelesen: ein Text, ein Musikstueck')
check(edpath().upper().endswith('AUTOSTART:NOTIZ'), 'erster Text im Editor (%s)' % edpath())
check(v9('MUON') == 1, 'Musik spielt')
