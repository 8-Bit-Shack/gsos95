# 2.1.59: FTP ueber die CoGS-Karte (Socket 1 fuer die Daten)
import sys; sys.path.insert(0, '.')
from t3 import *
import t3
from emu import run, render
from w5100sim import Net
from cogssim import CoGS
lbl = {l.split()[2].lstrip('.'): int(l.split()[1], 16) for l in open('app.lbl')}
ADDR = 0x030400; ML = ADDR + lbl['mainloop']
net = Net(); card = CoGS(net)
net.dns['secure.test'] = '10.1.1.5'; net.dns['bad.test'] = '10.1.1.6'
oldrd, oldwr = AppCPU.io_rd, AppCPU.io_wr
def io_rd(s, r):
    if 0xB0 <= r <= 0xBF: return card.io_rd(r - 0xB0)
    return oldrd(s, r)
def io_wr(s, r, v):
    if 0xB0 <= r <= 0xBF: card.io_wr(r - 0xB0, v); return
    oldwr(s, r, v & 0xFF)
AppCPU.io_rd, AppCPU.io_wr = io_rd, io_wr
cpu = boot_app(ADDR); cpu.hnext = 0x0A0000
def settle(maxn=60_000_000):
    run(cpu, 30)
    while True:
        if run(cpu, maxn, stop_at=ML) and not cpu.events: return
settle()
DPV = {'WIN': 0xB4, 'PAGE': 0x1C}
def w(n):
    if n in DPV: return cpu.rd16(cpu.D + DPV[n])
    return cpu.rd16(ADDR + lbl[n])
def key(c, mods=0): cpu.events.append((3, 160, 100, c, mods)); settle(); settle()
def typ(t):
    for ch in t: key(ord(ch))
def click(h, v):
    cpu.events += [(0, h, v, 0)]; settle()
    cpu.events += [(1, h, v, 0), (2, h, v, 0)]; settle(); settle()
def dclick(h, v):
    cpu.events += [(0, h, v, 0)]; settle()
    cpu.events += [(1, h, v, 0), (2, h, v, 0)]; settle()
    cpu.events += [(1, h, v, 0), (2, h, v, 0)]; settle(); settle()
def bstr(off):
    b = w('NWB') << 16; n = cpu.mem[b + off]; return bytes(cpu.mem[b + off + 1:b + off + 1 + n])
def txt():
    b = w('NWB') << 16; return bytes(cpu.mem[b + 0x8000:b + w('TXTEND')])
ok = True
def check(cond, msg):
    global ok
    print(('ok  ' if cond else 'FEHLER ') + msg); ok &= bool(cond)
from ftpsrv import FTPSrv, BIG
net.dns['ftp.apple2.org'] = '10.1.1.2'
def conn(port):
    for so in card.socks.values():
        if so['port'] == port and 'conn' in so: return so['conn']
srv = FTPSrv(net, '10.1.1.2', lambda: conn(2000))
_cmd = card.cmd
def ccmd(op, p):
    if op == 0x12 and p and p[0] in card.socks and card.socks[p[0]]['port'] == 2000: srv.closed(conn(21))
    _cmd(op, p)
card.cmd = ccmd
def idle(n=8):
    for i in range(n): settle()
click(101, 193)
typ('ftp://ftp.apple2.org/'); key(0x0D); idle()
T = txt(); print(T[:300], srv.cmds)
check(w('NCARD') == 2, 'CoGS')
check(srv.cmds[:5] == ['USER anonymous', 'PASS gs95@', 'TYPE I', 'PASV', 'LIST'], 'Anmeldung, PASV, LIST')
check(b'[pub]' in T and b'1234 Bytes' in T, 'Verzeichnis ueber die CoGS')
check(w('NSOCK') == 0 and not card.socks, 'beide Sockets zu')
srv.cmds.clear()
click(250, 150); click(150, 28); typ('ftp://ftp.apple2.org/pub/Total%20Replay.shk'); key(0x0D); idle(10)
dk = [x for x in FILES if 'DOWNLOADS' in x.upper()]
print(srv.cmds, [len(FILES[x]) for x in dk])
check('RETR /pub/Total Replay.shk' in srv.cmds and any(FILES[x] == BIG for x in dk), 'Datei geladen')
srv.cmds.clear()
FILES[':SYSTEM.DISK:SYSTEM:HALLO.TXT'] = b'Hallo FTP-Server! ' * 200
click(250, 150); click(150, 28); typ('ftp://ftp.apple2.org/pub/?put=*%3ASYSTEM%3AHALLO.TXT'); key(0x0D); idle(10)
print(srv.cmds, len(b''.join(srv.up)), txt()[:120])
check('STOR HALLO.TXT' in srv.cmds and b''.join(srv.up) == FILES[':SYSTEM.DISK:SYSTEM:HALLO.TXT'], 'Hochladen ueber die CoGS')
check(b'Hochgeladen' in txt() and not card.socks and w('NSOCK') == 0, 'Ergebnisseite, Sockets zu')
print('ALLES OK' if ok else 'FEHLER')
