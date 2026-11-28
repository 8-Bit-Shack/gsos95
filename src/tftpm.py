# 2.1.59: FTP ueber Marinetti (zweite TCP-Verbindung fuer die Daten)
from twbase import *
import twbase
from marisim import Marinetti
from ftpsrv import FTPSrv, BIG
from t3 import FILES
mari = Marinetti(net)
net.dns['ftp.apple2.org'] = '10.1.1.2'
def conn(port):
    for c in mari.conns.values():
        if c['port'] == port and c['c'] is not None: return c['c']
srv = FTPSrv(net, '10.1.1.2', lambda: conn(2000))
_call = mari.call
def call(cpu, x, sp, res):
    f = x >> 8
    if f in (0x2F, 0x30):
        c = mari.conns.get(cpu.rd16(sp))
        if c and c['port'] == 2000: srv.closed(conn(21))
    return _call(cpu, x, sp, res)
mari.call = call
cpu = boot(); cpu.mari = mari
settle()
click(101, 193)
typ('ftp://ftp.apple2.org/'); key(0x0D)
for k in range(6): settle()
L = txt().decode('latin-1').split('\n'); print(L, srv.cmds)
check(srv.cmds[:5] == ['USER anonymous', 'PASS gs95@', 'TYPE I', 'PASV', 'LIST'], 'Anmeldung, PASV, LIST')
check(any('pub' in l for l in L) and any('README.TXT' in l and '1234 Bytes' in l for l in L), 'Verzeichnis ueber Marinetti')
check(w('NSOCK') == 0 and w('MRIPID') == 0 and w('MRIP1') == 0, 'beide Verbindungen zu')
render(cpu, 'tftpm_1.png', 3)
srv.cmds.clear()
click(250, 150); click(150, 28); typ('ftp://ftp.apple2.org/pub/Total%20Replay.shk'); key(0x0D)
for k in range(10): settle()
print(srv.cmds)
dk = [x for x in FILES if 'DOWNLOADS' in x.upper()]
check('RETR /pub/Total Replay.shk' in srv.cmds and any(FILES[x] == BIG for x in dk), 'Datei geladen (%s)' % [len(FILES[x]) for x in dk])
srv.cmds.clear()
FILES[':SYSTEM.DISK:SYSTEM:HALLO.TXT'] = b'Hallo FTP-Server! ' * 200
click(250, 150); click(150, 28); typ('ftp://ftp.apple2.org/pub/?put=*%3ASYSTEM%3AHALLO.TXT'); key(0x0D)
for k in range(10): settle()
print(srv.cmds, len(b''.join(srv.up)))
check('STOR HALLO.TXT' in srv.cmds and b''.join(srv.up) == FILES[':SYSTEM.DISK:SYSTEM:HALLO.TXT'], 'Hochladen ueber Marinetti')
L = txt().decode('latin-1').split('\n'); print(L)
check(any('Hochgeladen' in l for l in L), 'Ergebnisseite')
check(w('MRIPID') == 0 and w('MRIP1') == 0 and w('NSOCK') == 0, 'Verbindungen zu')
print('ALLES OK' if twbase.ok else 'FEHLER')
