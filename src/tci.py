#!/usr/bin/env python3
# 2.4.9: CoGS-Karte, technische Angaben (ui12.inc, Fensterart 77) gegen die nachgebildete Karte
from twbase import *
import twbase, struct
from cogssim import CoGS
class Karte(CoGS):
    neu = True
    def cmd(s, op, p):
        if s.neu and op == 0x01:
            s.net.log.append(('cogs', op))
            s.frame(0x81, bytes([s.link, 192, 168, 2, 77, s.rssi]) + struct.pack('<H', 212) + bytes([0]) + struct.pack('<hHI', 415, 5020, 3 * 86400 + 4 * 3600 + 7 * 60 + 5)); return
        if s.neu and op == 0x0A:
            s.frame(0x8A, bytes.fromhex('E6614C311B5A2D37') + bytes([1]) + struct.pack('<I', 150000000)); return
        if s.neu and op == 0x09:
            v, c, n = b'TLSv1.2', b'ECDHE-RSA-AES128-GCM-SHA256', b'example.com'
            s.frame(0x89, bytes([1, 1, len(v)]) + v + bytes([len(c)]) + c + bytes([len(n)]) + n); return
        if not s.neu and op in (0x09, 0x0A):
            s.frame(0x93, bytes([0xFF, 2, 0])); return
        return super().cmd(op, p)
card = Karte(net)
oldrd, oldwr = t3.AppCPU.io_rd, t3.AppCPU.io_wr
def io_rd(s, r):
    if 0xB0 <= r <= 0xBF: return card.io_rd(r - 0xB0)
    return oldrd(s, r)
def io_wr(s, r, v):
    if 0xB0 <= r <= 0xBF: card.io_wr(r - 0xB0, v); return
    oldwr(s, r, v & 0xFF)
t3.AppCPU.io_rd, t3.AppCPU.io_wr = io_rd, io_wr
cpu = boot(); settle()
X12 = 0x390000
def v(n): return cpu.rd16(X12 + lbl[n])
def mem(n, k): return bytes(cpu.mem[X12 + lbl[n]:X12 + lbl[n] + k])
def menu(g, n):
    key(9); key(0x15)
    for i in range(g): key(0x0A)
    key(0x15)
    for i in range(n): key(0x0A)
    key(0x0D)
print('NCARD', w('NCARD'))
menu(4, 6)
check(w('WIN') == 77, 'Fenster offen (WIN %d)' % w('WIN'))
check(v('CCIOK') == 1 and mem('CCIP', 3) == bytes([1, 31, 4]), 'PING: Firmware 1.31, Protokoll 4')
check(v('CCISN') == 17 and struct.unpack('<hHI', mem('CCIS', 17)[9:]) == (415, 5020, 274025), 'STATUS: Temperatur, Spannung, Laufzeit uebernommen')
check(v('CCICN') == 13 and mem('CCIC', 8).hex().upper() == 'E6614C311B5A2D37', 'CARD_INFO: Seriennummer')
check(v('CCITN') > 40 and mem('CCIT', 2) == bytes([1, 1]), 'TLS_INFO uebernommen')
render(cpu, 'tci_0.png', 3)
card.neu = False
key(ord('r'))
check(v('CCIOK') == 1 and v('CCISN') == 9 and v('CCICN') == 0 and v('CCITN') == 0, 'aeltere Firmware: nur die Grundangaben (%d %d %d)' % (v('CCISN'), v('CCICN'), v('CCITN')))
render(cpu, 'tci_1.png', 3)
key(0x1B); check(w('WIN') != 77, 'Esc schliesst')
print('ALLES OK' if twbase.ok else 'FEHLER')
