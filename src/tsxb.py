# 2.1.60: ShrinkIt in Binary II (.bxy) mit Diskimage (NuFX, Bank X6), Doppelklick im Explorer
from twbase import *
import twbase, t3, random, nufx
from emu import run
random.seed(7)
def txt(n):
    w = ['APPLE ', 'IIgs ', 'GS/OS ', 'ShrinkIt ', '\r', 'Daten ', '1986 ']
    return ''.join(random.choice(w) for _ in range(n)).encode()[:n]
README = txt(9000)
PROG = bytes(random.randrange(256) for _ in range(5000))
RES = txt(1500)
BIG = txt(150000)                       # LZW/2 mit vollen Tabellen
RAW = b'Ohne Packen\r' * 30
OLD = txt(20000)                        # LZW/1
IMG = txt(140 * 1024)
recs = [nufx.file_record('README', README, fmt=3, ftype=4),
        nufx.file_record('Spiele:Prog', PROG, fmt=3, rsrc=RES, ftype=0xB3, aux=0xDB07),
        nufx.file_record('Spiele:Gross.Text', BIG, fmt=3, ftype=4),
        nufx.file_record('raw/1st file!', RAW, fmt=0, sep='/', ftype=4),
        nufx.file_record('ALT.LZW1', OLD, fmt=2, ftype=4),
        nufx.record('SQ', [nufx.thread(3, 0, 0, 2, b'SQ' + bytes(30)), nufx.thread(2, 1, 0, 10, b'x' * 10)])]
A1 = nufx.archive(recs)
assert [r[0] for r in nufx.parse(A1)][:5] == ['README', 'Spiele:Prog', 'Spiele:Gross.Text', 'raw/1st file!', 'ALT.LZW1']
A2 = nufx.archive([nufx.disk_record('Mein Disk', IMG)], bxy=True)
t3.FS[':SYSTEM.DISK'].insert(0, ('AAA', 0x0F))
t3.FS[':SYSTEM.DISK:AAA'] = [('DISK.BXY', 0xE0), ('NOTIZ.TXT', 0x04)]
t3.FILES[':SYSTEM.DISK:AAA:DISK.BXY'] = A2
t3.FILES[':SYSTEM.DISK:AAA:NOTIZ.TXT'] = b'hallo'
cpu = boot(); settle()
dclick(28, 14)
key(0x15); key(13)
key(0x15); key(13)
key(0x15)
cpu.events.append((3, 160, 100, 13, 0))
for i in range(80):
    run(cpu, 20_000_000)
    if cpu.rd16(0x330000 + lbl['QXST']) == 1: break
X6 = 0x330000
st, err, cnt, skp = (cpu.rd16(X6 + lbl[n]) for n in ('QXST', 'QXERR', 'QXCNT', 'QXSKP'))
print(st, err, cnt, skp, [(k, len(v)) for k, v in t3.FILES.items() if ':AAA:DISK:' in k])
check(st == 1 and err == 0 and cnt == 1, 'Binary II erkannt, ein Eintrag')
check(t3.FILES.get(':SYSTEM.DISK:AAA:DISK:MEIN.DISK.PO') == IMG, 'Diskimage 140 KB als NAME.PO (12 Zeichen + .PO)')
key(13)
check(w('NWIN') >= 1, 'Fenster zu')
print('ALLES OK' if twbase.ok else 'FEHLER')
