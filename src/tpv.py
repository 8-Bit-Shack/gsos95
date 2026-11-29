# 2.1.58: Bildbetrachter mit Diashow (Bank X6)
from twbase import *
import twbase, t3
def mkpic(c0):
    pic = bytearray(32768)
    for y in range(200):
        for x in range(160): pic[y * 160 + x] = (((x // 10) + c0) % 16) * 17
    for c in range(16):
        v = (c << 8) | (15 - c); pic[32256 + c * 2] = v & 0xFF; pic[32256 + c * 2 + 1] = v >> 8
    return bytes(pic)
t3.FS[':SYSTEM.DISK'].insert(0, ('AAA', 0x0F))
t3.FS[':SYSTEM.DISK:AAA'] = [('EINS.PIC', 0xC1), ('NOTIZ.TXT', 0x04), ('ZWEI.PIC', 0xC1)]
t3.FILES[':SYSTEM.DISK:AAA:EINS.PIC'] = mkpic(0)
t3.FILES[':SYSTEM.DISK:AAA:ZWEI.PIC'] = mkpic(5)
t3.FILES[':SYSTEM.DISK:AAA:NOTIZ.TXT'] = b'hallo'
cpu = boot(); settle()
dclick(28, 14)
key(0x15); key(13)                     # SYSTEM.DISK
key(0x15); key(13)                     # AAA (erster Eintrag)
key(0x15)                              # EINS.PIC
cpu.events.append((3, 160, 100, 13, 0))
from emu import run
run(cpu, 4_000_000)
p1 = bytes(cpu.mem[0xE12000:0xE12000 + 160])
check(p1 == mkpic(0)[:160], 'erstes Bild auf dem Schirm')
cpu.events.append((3, 160, 100, 0x15, 0)); run(cpu, 4_000_000)
check(bytes(cpu.mem[0xE12000:0xE12000 + 160]) == mkpic(5)[:160], 'Pfeil rechts: naechstes Bild (Text uebersprungen)')
cpu.events.append((3, 160, 100, 0x15, 0)); run(cpu, 4_000_000)
check(bytes(cpu.mem[0xE12000:0xE12000 + 160]) == mkpic(0)[:160], 'am Ende wieder das erste')
cpu.events.append((3, 160, 100, 0x08, 0)); run(cpu, 4_000_000)
check(bytes(cpu.mem[0xE12000:0xE12000 + 160]) == mkpic(5)[:160], 'Pfeil links: voriges')
cpu.events.append((3, 160, 100, ord('d'), 0)); run(cpu, 2_000_000)
check(cpu.rd16(0x330000 + lbl['QVDIA']) == 1, 'D: Diashow an')
cpu.tickofs = getattr(cpu, 'tickofs', 0) + 400; run(cpu, 4_000_000)
check(bytes(cpu.mem[0xE12000:0xE12000 + 160]) == mkpic(0)[:160], 'Diashow: nach 5 s weiter')
cpu.events.append((3, 160, 100, 0x1B, 0)); settle(); settle()
check(cpu.mem[0xE19D00] != 0 or w('NWIN') >= 1, 'Esc: zurueck zum Schreibtisch')
render(cpu, 'tpv.png', 3)
print('ALLES OK' if twbase.ok else 'FEHLER')
