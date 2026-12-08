# 2.1.47: Editor (Notepad), Fensterart 28
from twbase import *
import twbase
from t3 import FILES, FS
cpu = boot(); settle()
def buf():
    p = cpu.rd16(ADDR + lbl['EDP']) | cpu.mem[ADDR + lbl['EDP'] + 2] << 16
    return bytes(cpu.mem[p:p + w('EDLEN')])
key(9); key(0x15); key(0x15); key(0x0A); key(0x0A); key(0x0A); key(0x0D)   # Werkzeuge > Editor
check(w('WIN') == 28, 'Start > Programme > Werkzeuge > Editor (WIN %d)' % w('WIN'))
typ('eins'); key(0x0D); typ('zwei'); key(0x0D); typ('drei')       # 2.1.85: Apfel-L
key(ord('l'), 0x0100); typ('2'); key(0x0D)
check(w('EDCUR') == 5 and w('EDLCN') == 2, 'Apfel-L: Zeile 2 (EDCUR %d, Zeile %d)' % (w('EDCUR'), w('EDLCN')))
key(ord('a'), 0x0100); key(0x7F)
print('ALLES OK' if twbase.ok else 'FEHLER')
