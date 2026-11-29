# NuFX (ShrinkIt) fuer die Tests: Archive bauen und lesen.
# Kompression nach NufxLib (Lzw.c, Nu_CompressLZW/Nu_CompressLZWBlock),
# Entpacken als Gegenprobe nach Nu_ExpandLZW1/2 und Nu_ExpandRLE.
import struct

BLK = 4096
ESC = 0xDB
CLEAR, FIRST, STOP = 0x100, 0x101, 0xFFD

def crc16(data, crc=0):
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            crc = ((crc << 1) ^ 0x1021) & 0xFFFF if crc & 0x8000 else (crc << 1) & 0xFFFF
    return crc

def rle(block):
    out = bytearray(); i = 0
    while i < len(block):
        c = block[i]; n = 1
        while i + n < len(block) and block[i + n] == c: n += 1
        i += n
        if n > 3:
            while n > 256:
                out += bytes([ESC, c, 255]); n -= 256
            if n > 3: out += bytes([ESC, c, n - 1])
            else:
                for _ in range(n):
                    out += bytes([ESC, c, 0]) if c == ESC else bytes([c])
        else:
            for _ in range(n):
                out += bytes([ESC, c, 0]) if c == ESC else bytes([c])
    return bytes(out)

class LZWEnc:
    def __init__(s): s.clear(); s.initial_clear = False
    def clear(s):
        s.tab = {}; s.next = FIRST; s.bits = 9; s.high = 0x1FF; s.initial_clear = False
    def block(s, data):
        out = bytearray(); acc = [0, 0]
        def put(code, bits):
            acc[0] |= code << acc[1]; acc[1] += bits
            while acc[1] >= 8:
                out.append(acc[0] & 0xFF); acc[0] >>= 8; acc[1] -= 8
        if s.initial_clear:
            put(CLEAR, s.bits); s.clear()
        i = 0; prefix = data[i]; i += 1
        while i < len(data):
            c = data[i]; i += 1
            k = (prefix, c)
            if k in s.tab:
                prefix = s.tab[k]; continue
            put(prefix, s.bits)
            code = s.next; s.tab[k] = code
            if code >= s.high:
                s.high += code + 1; s.bits += 1
            s.next += 1
            prefix = c
            if code == STOP:
                put(prefix, s.bits)
                if i < len(data):
                    put(CLEAR, s.bits); s.clear()
                    prefix = data[i]; i += 1
                    continue
                s.initial_clear = True
                if acc[1]: out.append(acc[0] & 0xFF)
                return bytes(out)
        put(prefix, s.bits)
        if s.next >= s.high:
            s.high += s.next + 1; s.bits += 1
        s.next += 1
        if s.next > STOP: s.initial_clear = True
        if acc[1]: out.append(acc[0] & 0xFF)
        return bytes(out)

def compress(data, kind2=True, force_raw=False):
    out = bytearray(); crc = 0
    if not kind2: out += b'\0\0'
    out += bytes([0xFE, ESC])
    enc = LZWEnc()
    pos = 0
    while pos < len(data):
        blk = data[pos:pos + BLK]; pos += len(blk)
        blk = blk + bytes(BLK - len(blk))
        if not kind2: crc = crc16(blk, crc)
        r = rle(blk)
        if len(r) < BLK: src = r
        else: src = blk
        n = len(src)
        if not kind2: enc.clear()
        lz = enc.block(src)
        keep = (len(lz) + 2 < n) if kind2 else (len(lz) < n)
        if force_raw: keep = False
        if keep:
            if kind2: out += struct.pack('<HH', n | 0x8000, len(lz) + 4)
            else: out += struct.pack('<HB', n, 1)
            out += lz
        else:
            if kind2: out += struct.pack('<H', n); enc.clear()
            else: out += struct.pack('<HB', n, 0)
            out += src
    if not kind2: out[0:2] = struct.pack('<H', crc)
    return bytes(out)

# ---------- Entpacken (Gegenprobe) ----------
def width(entry):
    n = (entry + 1) >> 8
    return 9 if n < 2 else 10 if n < 4 else 11 if n < 8 else 12

class LZWDec:
    def __init__(s): s.entry = FIRST; s.reset_fix = False; s.pfx = [0] * 4096; s.ch = [0] * 4096
    def chunk(s, buf, p, outlen, kind2):
        bits = [0, 0]; pos = [p]
        def get():
            w = width(s.entry)
            while bits[1] < w:
                bits[0] |= buf[pos[0]] << bits[1]; pos[0] += 1; bits[1] += 8
            c = bits[0] & ((1 << w) - 1); bits[0] >>= w; bits[1] -= w
            return c
        out = bytearray()
        if not kind2: s.entry = FIRST; s.reset_fix = False
        clear = not (s.entry != FIRST or s.reset_fix)
        if not clear:
            old, inc, fin = s.old, s.inc, s.fin; s.reset_fix = False
        while True:
            if clear:
                clear = False
                s.entry = FIRST
                if len(out) == outlen:
                    old = inc = fin = 0
                else:
                    fin = old = inc = get(); out.append(inc)
                    assert inc <= 0xFF, 'erster Code'
                    if len(out) == outlen: s.reset_fix = True
            while len(out) < outlen:
                inc = ptr = get()
                if kind2 and inc == CLEAR:
                    clear = True; break
                stack = []
                if ptr >= s.entry:
                    assert ptr == s.entry, 'bad code'
                    stack.append(fin); ptr = old
                while ptr > 0xFF:
                    stack.append(s.ch[ptr]); ptr = s.pfx[ptr]
                fin = ptr; out.append(ptr); out += bytes(reversed(stack))
                s.ch[s.entry] = fin; s.pfx[s.entry] = old; s.entry += 1; old = inc
            if not clear: break
        s.old, s.inc, s.fin = old, inc, fin
        assert len(out) == outlen, (len(out), outlen)
        return bytes(out), pos[0]

def unrle(src, esc):
    out = bytearray(); i = 0
    while len(out) < BLK:
        c = src[i]; i += 1
        if c == esc:
            c = src[i]; n = src[i + 1]; i += 2
            out += bytes([c]) * (n + 1)
        else: out.append(c)
    assert len(out) == BLK
    return bytes(out), i

def expand(comp, size, kind2):
    p = 0
    if not kind2: fcrc = comp[0] | comp[1] << 8; p = 2
    esc = comp[p + 1]; p += 2
    dec = LZWDec(); out = bytearray(); crc = 0
    while len(out) < size:
        if kind2:
            hdr = comp[p] | comp[p + 1] << 8; p += 2
            lzw = bool(hdr & 0x8000); rlen = hdr & 0x1FFF
            if lzw: llen = (comp[p] | comp[p + 1] << 8) - 4; p += 2
        else:
            rlen = comp[p] | comp[p + 1] << 8; lzw = comp[p + 2] == 1; p += 3
        wl = min(BLK, size - len(out))
        if lzw:
            d, np_ = dec.chunk(comp, p, rlen, kind2)
            if kind2: assert np_ == p + llen, (np_, p, llen); p = p + llen
            else: p = np_
            if rlen != BLK: d, _ = unrle(d, esc)
        else:
            if rlen != BLK: d, used = unrle(comp[p:], esc); p += used
            else: d = comp[p:p + BLK]; p += wl
            dec.entry = FIRST; dec.reset_fix = False
        if not kind2: crc = crc16(d + bytes(BLK - len(d)), crc)
        out += d[:wl]
    if not kind2: assert crc == fcrc, 'CRC'
    return bytes(out)

# ---------- Archiv ----------
def thread(cls, fmt, kind, eof, data, crc=0):
    return struct.pack('<HHHHII', cls, fmt, kind, crc, eof, len(data)), data

def record(name, threads, ftype=0x06, aux=0, storage=1, sep=':', access=0xE3, version=3):
    hdr = b'N\xf5F\xd8' + b'\0\0'
    body = struct.pack('<HHIHHIIIH', 0, version, len(threads), 1, ord(sep), access, ftype, aux, storage)
    body += bytes(24)                                 # drei Datumsangaben
    opt = struct.pack('<H', 0) if version > 0 else b''
    attrib = 4 + 2 + len(body) + len(opt) + 2         # bis einschliesslich Namenslaenge
    body = struct.pack('<H', attrib) + body[2:]
    rec = hdr + body + opt + struct.pack('<H', 0)       # alter Dateiname: keiner
    for th, _ in threads: rec += th
    for _, d in threads: rec += d
    return rec

def file_record(name, data, fmt=3, rsrc=None, rfmt=3, **kw):
    nm = name.encode('latin-1')
    ths = [thread(3, 0, 0, len(nm), nm + bytes(32 - len(nm)) if len(nm) < 32 else nm)]
    def dth(kind, d, f):
        if f == 0: return thread(2, 0, kind, len(d), d, crc16(d))
        return thread(2, f, kind, len(d), compress(d, kind2=(f == 3)), crc16(d))
    ths.append(dth(0, data, fmt))
    if rsrc is not None:
        ths.append(dth(2, rsrc, rfmt)); kw.setdefault('storage', 5)
    return record(name, ths, **kw)

def disk_record(name, image, fmt=3):
    nm = name.encode('latin-1')
    ths = [thread(3, 0, 0, len(nm), nm + bytes(32 - len(nm))),
           thread(2, fmt, 1, 0, compress(image, kind2=(fmt == 3)) if fmt else image)]
    return record(name, ths, ftype=0, aux=len(image) // 512, storage=512)

def archive(records, bxy=False):
    master = b'N\xf5F\xe9l\xe5' + b'\0\0' + struct.pack('<I', len(records)) + bytes(16) + struct.pack('<H', 2) + bytes(8)
    body = b''.join(records)
    master += struct.pack('<I', 48 + len(body)) + bytes(6)
    assert len(master) == 48
    data = master + body
    if bxy:
        data = bytes([0x0A, 0x47, 0x4C]) + bytes(125) + data
    return data

def parse(data):
    """Liste (Name, Daten, Ressourcen, Typ, Aux, Bild) zur Gegenprobe."""
    off = 128 if data[:3] == bytes([0x0A, 0x47, 0x4C]) else 0
    assert data[off:off + 6] == b'N\xf5F\xe9l\xe5'
    n = struct.unpack_from('<I', data, off + 8)[0]; p = off + 48; res = []
    for _ in range(n):
        assert data[p:p + 4] == b'N\xf5F\xd8'
        attrib, ver, nth, fs, sep, acc, ft, aux, st = struct.unpack_from('<HHIHHIIIH', data, p + 6)
        q = p + attrib - 2; fl = struct.unpack_from('<H', data, q)[0]; q += 2 + fl
        ths = [struct.unpack_from('<HHHHII', data, q + 16 * i) for i in range(nth)]
        d = q + 16 * nth; name = ''; fork = {}
        for cls, fmt, kind, crc, eof, ceof in ths:
            blob = data[d:d + ceof]; d += ceof
            if cls == 3: name = blob[:eof].decode('latin-1')
            elif cls == 2:
                size = aux * 512 if kind == 1 else eof
                fork[kind] = blob[:size] if fmt == 0 else expand(blob, size, fmt == 3) if fmt in (2, 3) else None
        res.append((name, fork.get(0), fork.get(2), ft, aux, fork.get(1)))
        p = d
    return res
