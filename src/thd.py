# 2.1.81: 256-Farben-BMP auf dem HDMI-Ausgang der AppleSqueezer GS Turbo (Kern 27, GFX)
from twbase import *
import twbase, t3, struct
X8 = 0x350000
W, H = 320, 200
pal = b''.join(bytes([i, 255 - i, (i * 3) & 255, 0]) for i in range(256))      # B, G, R, 0
pix = bytes(((x + y) & 255) for y in range(H) for x in range(W))               # Zeile 0 = unten
hdr = b'BM' + struct.pack('<IHHI', 54 + 1024 + len(pix), 0, 0, 54 + 1024)
hdr += struct.pack('<IiiHHIIiiII', 40, W, H, 1, 8, 0, len(pix), 2835, 2835, 256, 0)
BMP = hdr + pal + pix
t3.FILES[':SYSTEM.DISK:BILDER:TEST.BMP'] = BMP
def mk(n):                                       # einfarbige Bilder, Farbe 0 = (n, n, n)
    p = bytes([n, n, n, 0]) + bytes(1020)
    h = b'BM' + struct.pack('<IHHI', 54 + 1024 + W * H, 0, 0, 54 + 1024)
    h += struct.pack('<IiiHHIIiiII', 40, W, H, 1, 8, 0, W * H, 2835, 2835, 256, 0)
    return h + p + bytes(W * H)
t3.FILES[':SYSTEM.DISK:BILDER:A.BMP'] = mk(0x11)
t3.FILES[':SYSTEM.DISK:BILDER:C.BMP'] = mk(0x33)
t3.FILES[':SYSTEM.DISK:BILDER:B.TXT'] = b'x'
t3.FS[':SYSTEM.DISK:BILDER'] = [('A.BMP', 0x06), ('TEST.BMP', 0x06), ('B.TXT', 0x04), ('C.BMP', 0x06)]
cpu = boot(); settle()
regs = {}
ord_rd, ord_wr = cpu.rd, cpu.wr
kc = [0]
keys = []
seen = []
def rd(a):
    a &= 0xFFFFFF
    if a == 0xE0C000 and regs.get(2, [0])[-1] == 3:
        kc[0] += 1
        if kc[0] > 5:
            kc[0] = 0
            B = regs[3][-1] << 16
            seen.append(cpu.mem[B + 0xFC00])
            return 0x80 | (keys.pop(0) if keys else 0x1B)
        return 0
    if a == 0xE2000A: return 1
    if a == 0xE2000C: return 27
    if a == 0xE2000E: return 0x08
    if 0xE20000 <= a <= 0xE2000F: return 0
    return ord_rd(a)
def wr(a, v):
    a &= 0xFFFFFF
    if 0xE50000 <= a <= 0xE5000F: regs.setdefault(a & 0xF, []).append(v & 0xFF); return
    ord_wr(a, v)
cpu.rd, cpu.wr = rd, wr
SP = ADDR + lbl['srcpath']
def run_try(path):
    p = path.encode(); cpu.wr16(SP, len(p)); cpu.mem[SP + 2:SP + 2 + len(p)] = p
    cpu.kbd = 0x8D                          # Taste: gleich wieder zurueck
    PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
    _A, _X, _Y, _D = cpu.A, cpu.X, cpu.Y, cpu.D   # (falls run mitten in einer Routine stand)
    ret = ADDR + lbl['code_end']
    cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
    cpu.PBR = (X8 + lbl['xf_hd_try']) >> 16; cpu.PC = (X8 + lbl['xf_hd_try']) & 0xFFFF; cpu.DBR = ADDR >> 16
    run(cpu, 200_000_000, stop_at=ret)
    c = cpu.C
    cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
    cpu.A, cpu.X, cpu.Y, cpu.D = _A, _X, _Y, _D
    return c
keys[:] = [0x15, 0x15, 0x15, 0x08, 0x20]
c = run_try(':SYSTEM.DISK:BILDER:TEST.BMP')
print('Register', {k: v[:4] for k, v in regs.items()})
bank = regs.get(3, [0])[0]
check(c == 1 and regs.get(2, [None])[0] == 0x03 and regs[2][-1] == 0, 'VMODE $03 und danach 0 (%r)' % regs.get(2))
check(0x02 <= bank < 0xE0 and bank != 0, 'Bild in Bank $%02X' % bank)
B = bank << 16
check(cpu.mem[B + 0xFC00:B + 0xFC08] == bytes([0, 255, 0, 0, 3, 254, 1, 0]), 'Palette RGB0 (%s)' % cpu.mem[B + 0xFC00:B + 0xFC08].hex())
top = cpu.mem[B:B + 4]; row199 = cpu.mem[B + 199 * 320:B + 199 * 320 + 4]
check(top == bytes([199, 200, 201, 202]) and row199 == bytes([0, 1, 2, 3]), 'Zeilen umgedreht (oben = letzte Dateizeile)')
print('Farbe 0 je Bild', [hex(x) for x in seen])
check(seen == [0x00, 0x33, 0x11, 0x00, 0x11, 0x00], 'Diashow: rechts C, A (rundum), TEST, links A, Leertaste TEST')
t3.FILES[':SYSTEM.DISK:BILDER:TEST.BMP'] = BMP
keys[:] = []
check(run_try(':SYSTEM.DISK:BILDER:TEST.TXT') == 0, 'andere Endung: nicht zustaendig')
cpu.rd = lambda a: 0 if (a & 0xFFFFFF) == 0xE2000A else ord_rd(a)
print('vor Meldung', w('WIN'))
c = run_try(':SYSTEM.DISK:BILDER:TEST.BMP')
print('nach', c, w('WIN'), cpu.rd16(cpu.D + 0x4A))
check(c == 1 and w('WIN') == 9 and cpu.rd16(cpu.D + 0x4A) == 28, 'ohne Karte: Meldung 28')
render(cpu, 'thd_msg.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
