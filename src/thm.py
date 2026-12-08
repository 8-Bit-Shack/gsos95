# 2.1.83: HDMI-Anzeige (Apfel-H), Bildschirmfoto (Apfel-#), IIgs-Bilder ($C1) auf HDMI
from twbase import *
import twbase, t3, struct
X8 = 0x350000
def x8(n): return cpu.rd16(X8 + lbl[n])
# IIgs-Bild: Zeile y in Palette (y % 16), Pixel (x % 16); Palette p Farbe c = $0RGB mit R=p, G=c, B=15-c
shr = bytearray(32768)
for y in range(200):
    for x in range(160): shr[y * 160 + x] = ((2 * x) % 16) << 4 | ((2 * x + 1) % 16)
    shr[0x7D00 + y] = y % 16
for p in range(16):
    for c in range(16):
        v = p << 8 | c << 4 | (15 - c); shr[0x7E00 + (p * 16 + c) * 2:0x7E00 + (p * 16 + c) * 2 + 2] = struct.pack('<H', v)
t3.FILES[':SYSTEM.DISK:BILDER:IIGS.PIC'] = bytes(shr)
t3.FS[':SYSTEM.DISK:BILDER'] = [('IIGS.PIC', 0xC1)]
cpu = boot(); settle()
regs = {}
ord_rd, ord_wr = cpu.rd, cpu.wr
def rd(a):
    a &= 0xFFFFFF
    if a == 0xE2000A: return 1
    if a == 0xE2000C: return 27
    if a == 0xE2000E: return 0x08
    if 0xE20000 <= a <= 0xE2000F: return 0
    if a == 0xE0C000 and regs.get(2, [0])[-1] == 3 and x8('HDON'): return 0x9B   # Esc im Betrachter
    return ord_rd(a)
def wr(a, v):
    a &= 0xFFFFFF
    if 0xE50000 <= a <= 0xE5000F: regs.setdefault(a & 0xF, []).append(v & 0xFF); return
    ord_wr(a, v)
cpu.rd, cpu.wr = rd, wr
key(ord('h'), 0x0100)                            # Apfel-H
check(x8('HMON') == 1 and regs.get(2, [0])[-1] == 3, 'HDMI-Anzeige an (VMODE %r)' % regs.get(2))
bk = regs[3][-1]; B = bk << 16
check(bk == x8('HMBK') and 2 <= bk < 0xE0, 'eigene Bank $%02X' % bk)
pal = cpu.mem[B + 0xFC00:B + 0x10000]
check(pal[250 * 4:250 * 4 + 3] == bytes([255, 255, 255]) and pal[251 * 4:251 * 4 + 3] == bytes([255, 220, 60]), 'Palette mit Schriftfarben')
img = bytes(cpu.mem[B:B + 64000])
from collections import Counter
cnt = Counter(img)
yel = sum(1 for y in range(50, 100) for x in range(320) if img[y * 320 + x] == 251)
check(yel > 1500, 'grosse Uhr gezeichnet (%d gelbe Punkte)' % yel)
check(cnt[252] > 300 and cnt[250] > 100, 'Datum und Zeile mit Speicher (%d / %d)' % (cnt[252], cnt[250]))
check(img[0] == 0 and img[199 * 320] == 99, 'Verlauf von oben nach unten')
try:
    from PIL import Image
    im = Image.frombytes('P', (320, 200), img); im.putpalette(bytes(b for i in range(256) for b in pal[i * 4:i * 4 + 3]))
    im.convert('RGB').resize((640, 400)).save('thm_hdmi.png')
except Exception as e: print('kein Bild', e)
# IIgs-Bild bei eingeschalteter Anzeige: auf HDMI, danach zurueck zur Anzeige
SP = ADDR + lbl['srcpath']
p = b':SYSTEM.DISK:BILDER:IIGS.PIC'; cpu.wr16(SP, len(p)); cpu.mem[SP + 2:SP + 2 + len(p)] = p
seen = []
o_wr = cpu.wr
def wr2(a, v):
    a &= 0xFFFFFF
    if a == 0xE50002 and v == 3 and x8('HDON'):
        b2 = regs[3][-1] << 16
        seen.append((regs[3][-1], bytes(cpu.mem[b2:b2 + 64000]), bytes(cpu.mem[b2 + 0xFC00:b2 + 0x10000])))
    o_wr(a, v)
cpu.wr = wr2
PBR, PC, DBR, S = cpu.PBR, cpu.PC, cpu.DBR, cpu.S
ret = ADDR + lbl['code_end']
cpu.push(ADDR >> 16); cpu.push16((ret - 1) & 0xFFFF)
a = X8 + lbl['xf_hd_shrtry']; cpu.PBR = a >> 16; cpu.PC = a & 0xFFFF; cpu.DBR = ADDR >> 16
run(cpu, 200_000_000, stop_at=ret)
c = cpu.C; cpu.PBR, cpu.PC, cpu.DBR, cpu.S = PBR, PC, DBR, S
check(c == 1 and len(seen) >= 1, 'IIgs-Bild auf HDMI gezeigt')
if seen:
    bb, px, pp = seen[0]
    ok = all(px[y * 320 + x] == (y % 16) * 16 + x % 16 for y in (0, 7, 199) for x in (0, 1, 5, 319))
    check(ok, 'Punkte: Palette der Zeile * 16 + Farbe')
    i = 3 * 16 + 5
    check(pp[i * 4:i * 4 + 3] == bytes([3 * 17, 5 * 17, 10 * 17]), 'Palette aus den 16 SHR-Paletten (%s)' % pp[i * 4:i * 4 + 4].hex())
check(regs[3][-1] == x8('HMBK') and regs[2][-1] == 3 and x8('HDON') == 0, 'danach wieder die HDMI-Anzeige')
cpu.wr = wr
# Bildschirmfoto
for y in range(200):
    cpu.mem[0xE19D00 + y] = 0
for c in range(16): cpu.mem[0xE19E00 + 2 * c:0xE19E00 + 2 * c + 2] = struct.pack('<H', c << 8 | c << 4 | c)
key(ord('#'), 0x0100)
f = t3.FILES.get(':SYSTEM.DISK:FOTO01.BMP') or t3.FILES.get('*:FOTO01.BMP')
names = [k for k in t3.FILES if 'FOTO' in k]
print('Fotos', names)
f = t3.FILES[names[0]] if names else None
check(f is not None and len(f) == 54 + 1024 + 64000 and f[:2] == b'BM', 'FOTO01.BMP geschrieben (%s)' % (len(f) if f else None))
if f:
    scr = cpu.mem[0xE12000:0xE12000 + 32000]
    top = f[54 + 1024 + 199 * 320:54 + 1024 + 200 * 320]          # letzte Dateizeile = Bildschirmzeile 0
    exp = bytes(v for b in scr[:160] for v in (b >> 4, b & 15))
    check(top == exp, 'Zeile 0 des Schreibtischs richtig')
    check(f[54 + 4 * 7:54 + 4 * 7 + 3] == bytes([7 * 17] * 3), 'Palette aus dem Bildschirm')
    from PIL import Image
    im = Image.frombytes('P', (320, 200), f[1078:]); im.putpalette(bytes(f[54 + i * 4 + 2 - k] for i in range(256) for k in range(3)))
    im.transpose(Image.FLIP_TOP_BOTTOM).convert('RGB').resize((640, 400)).save('thm_foto.png')
check(w('WIN') == 9 and cpu.rd16(cpu.D + 0x4A) == 31, 'Meldung Bildschirmfoto gespeichert')
render(cpu, 'thm_msg.png', 3)
key(0x0D)
key(ord('h'), 0x0100)                            # 2.1.84: zweites Apfel-H = Sterne
check(x8('HMON') == 1 and x8('HMMODE') == 1, 'Apfel-H: Sternenflug')
a0 = bytes(cpu.mem[B:B + 64000])
for k in range(6): settle()
a1 = bytes(cpu.mem[B:B + 64000])
check(a0 != a1 and len(set(a1)) >= 2, 'Sterne bewegen sich')
X9 = 0x360000                                    # Musik laeuft -> Pegel (Bank X9)
cpu.wr16(X9 + lbl['MUON'], 1)
for c, v in enumerate((64, 40, 20, 52)): cpu.wr16(X9 + lbl['MCHV'] + 2 * c, v)
for k in range(4): settle()
viz = bytes(cpu.mem[B:B + 64000])
check(x8('HMVZ') == 1 and any(100 <= b <= 163 for b in viz), 'Pegel in Regenbogenfarben')
cpu.wr16(X9 + lbl['MUON'], 0)
for k in range(3): settle()
key(ord('h'), 0x0100)
check(x8('HMON') == 0 and regs[2][-1] == 0, 'Apfel-H schaltet die Anzeige aus')
print('ALLES OK' if twbase.ok else 'FEHLER')
