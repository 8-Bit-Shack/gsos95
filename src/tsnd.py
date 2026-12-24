# 2.1.67: Klaenge: Medienwiedergabe (WAV 8/16 Bit, $D8) und Systemklaenge
from twbase import *
import twbase, t3, struct, math
def wav(rate, ch, bits, frames):
    data = bytearray()
    for i in range(frames):
        v = math.sin(i * 2 * math.pi * 440 / rate)
        for c in range(ch):
            if bits == 8: data.append(int(128 + 120 * v) & 0xFF if c == 0 else 7)
            else: data += struct.pack('<h', int(30000 * v) if c == 0 else 99)
    fmt = struct.pack('<HHIIHH', 1, ch, rate, rate * ch * bits // 8, ch * bits // 8, bits)
    return b'RIFF' + struct.pack('<I', 4 + 8 + len(fmt) + 8 + 6 + 8 + len(data)) + b'WAVE' + b'fmt ' + struct.pack('<I', len(fmt)) + fmt + b'LIST' + struct.pack('<I', 6) + b'abcdef' + b'data' + struct.pack('<I', len(data)) + bytes(data)
W8 = wav(8000, 1, 8, 8000)
W16 = wav(22050, 2, 16, 4410)
RAW = bytes([0, 1, 2, 128, 255] * 400)
t3.FS[':SYSTEM.DISK'].insert(0, ('AAA', 0x0F))
t3.FS[':SYSTEM.DISK:AAA'] = [('TON.WAV', 0x00), ('STEREO.WAV', 0x00), ('KLANG', 0xD8)]
t3.FILES[':SYSTEM.DISK:AAA:TON.WAV'] = W8
t3.FILES[':SYSTEM.DISK:AAA:STEREO.WAV'] = W16
t3.FILES[':SYSTEM.DISK:AAA:KLANG'] = RAW
X7 = 0x340000
def w7(n, o=0): return cpu.rd16(X7 + lbl[n] + o)
def snd():
    g, pb = cpu.sounds[-1]
    p = pb[0] | pb[1] << 8 | pb[2] << 16
    pages, freq = pb[4] | pb[5] << 8, pb[6] | pb[7] << 8
    return g, p, pages, freq
cpu = boot(); settle()
dclick(28, 14)
key(0x15); key(13)
key(0x15); key(13)                     # AAA
key(0x15); key(13)                     # TON.WAV
check(w('WIN') == 50 and w7('MPST') == 2, 'Medienwiedergabe spielt (%d, %d)' % (w('WIN'), w7('MPST')))
g, p, pages, freq = snd()
check(g == 0x0101 and freq == 8000 // 51, 'Generator 1 (2.2.8), Frequenz fuer 8 kHz (%x, %d)' % (g, freq))
check(w7('MPN') == 8000 and w7('MPRATE') == 8000, 'WAV-Kopf mit LIST-Teil gelesen')
d = bytes(cpu.mem[p:p + 8001])
exp = bytes(max(1, x) for x in W8[-8000:])
check(d[:8000] == exp and d[8000] == 0, '8 Bit unveraendert (ohne Nullbytes), Ende markiert')
check(pages == 8000 // 256 + 1, 'Seiten')
render(cpu, 'tsnd_a.png', 3)
key(ord(' '))
check(w7('MPST') == 1, 'Leertaste: Stopp')
key(0x1B)
key(0x15); key(13)                     # STEREO.WAV
g, p, pages, freq = snd(); print(w7('MPN'), w7('MPRATE'), w7('MPST'), w('WIN'))
check(w7('MPN') == 4410 and w7('MPRATE') == 22050, '16 Bit Stereo: 4410 Bilder')
d = bytes(cpu.mem[p:p + 4410])
exp = bytes(max(1, (struct.unpack_from('<h', W16, len(W16) - 4410 * 4 + 4 * i)[0] >> 8) + 128 & 0xFF) for i in range(4410))
check(d == exp, '16 Bit -> 8 Bit, linker Kanal')
key(0x1B)
# kaputte WAV-Datei
t3.FS[':SYSTEM.DISK:AAA'].append(('KAPUTT.WAV', 0x00)); t3.FILES[':SYSTEM.DISK:AAA:KAPUTT.WAV'] = b'RIFF1234WAVEjunk'
print('ALLES OK' if twbase.ok else 'FEHLER')
