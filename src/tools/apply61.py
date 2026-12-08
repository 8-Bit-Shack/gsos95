# Uebernimmt die Fehlerkorrekturen von System 6.1 in ein GS/OS95-Image - ohne die
# 6.1-Erweiterungen (Looks, Sprachen, Phoenix, Video640, Japanisch usw.).
#
# Aufruf: apply61.py <GSOS61_HardDisk_32MB.2mg> <ziel.hdv> [--fst FST_Update.2mg] [--pascal] [--p8] [--dry]
#   Quelle: das Festplatten-Image eines 6.1-Builds (bekannt: 17, 25; siehe SITES)
#   --fst     zusaetzlich aus der FST-Update-Diskette: HS.FST ersetzen, MSDOS.FST anlegen
#   --pascal  dazu PASCAL.FST anlegen
#   --p8      P8 aus der Quelle (ab Build 25: ProDOS 8 2.4.3); sonst bleibt P8 im Image
#   --dry     nur pruefen und berichten, nichts schreiben
#
# Nicht angefasst: START.GS.OS (GS/OS95-Bootbild, sys/START.GS.OS.95; 6.1 hat darin seit
# Build 17 nur die Build-Nummer geaendert), PRODOS (sys/PRODOS.95), DOS3.3.FST
# (Brutal-Deluxe-Version mit Formatieren), HFS*.FST (1.04b; nur Pruefung auf F-16).
#
# Die 6.1-Werkzeuge lesen das Aussehen aus dem Battery RAM ($5E Bits 5-7, $5F Flamme);
# an jeder dieser neuen Stellen wird fest "Standard" (wie 6.0.1) eingesetzt:
#   48 F4 5E 00 A2 03 0C 22 00 00 E1 68 (ReadBParam $5E) -> A9 60 00 + 9 x NOP
#   dasselbe mit $5F (Phoenix-Flamme)                    -> A9 00 00 + 9 x NOP
# Die Stellen verschieben sich zwischen den Builds (SITES). Danach muessen genau die
# aelteren ReadBParam-$5E/$5F-Stellen uebrig sein (REST), sonst hat 6.1 neue eingebaut.
import sys, os, re, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import copy_files as CF
from pdtool import Vol, delete_tree

FILES = ['SYSTEM/GS.OS', 'SYSTEM/GS.OS.DEV', 'SYSTEM/ERROR.MSG', 'SYSTEM/FINDER',
         'SYSTEM/SYSTEM.SETUP/TOOL.SETUP', 'SYSTEM/SYSTEM.SETUP/TS2', 'SYSTEM/SYSTEM.SETUP/TS3',
         'SYSTEM/SYSTEM.SETUP/RESOURCE.MGR', 'SYSTEM/SYSTEM.SETUP/SYS.RESOURCES',
         'SYSTEM/FSTS/PRO.FST'] + \
        ['SYSTEM/TOOLS/TOOL%03d' % n for n in (14, 15, 16, 18, 20, 23, 27, 28, 34)] + \
        ['SYSTEM/DRIVERS/' + n for n in ('APPLEDISK3.5', 'APPLEDISK5.25', 'SCSI.MANAGER', 'SCSIHD.DRIVER',
                                         'MODEM', 'PRINTER', 'IMAGEWRITER', 'IMAGEWRITER.LQ')]
SITES = {   # Build: Datei: [(Offset, Parameter)] - nur die in 6.1 neuen Stellen
    17: {'SYSTEM/SYSTEM.SETUP/TS2': [(0x2E97, 0x5E), (0x2EC3, 0x5F)],
         'SYSTEM/SYSTEM.SETUP/TS3': [(0x77DC, 0x5E), (0x7808, 0x5F)],
         'SYSTEM/SYSTEM.SETUP/TOOL.SETUP': [(0x02F3, 0x5E)],
         'SYSTEM/TOOLS/TOOL014': [(0x70F1, 0x5E)],
         'SYSTEM/TOOLS/TOOL015': [(0x3A0D, 0x5E), (0x3A77, 0x5F)],
         'SYSTEM/TOOLS/TOOL016': [(0x36A7, 0x5E)],
         'SYSTEM/TOOLS/TOOL018': [(0x1AB2, 0x5E)]},
    25: {'SYSTEM/SYSTEM.SETUP/TS2': [(0x2E97, 0x5E), (0x2ED5, 0x5F)],
         'SYSTEM/SYSTEM.SETUP/TS3': [(0x77F5, 0x5E), (0x7833, 0x5F)],
         'SYSTEM/SYSTEM.SETUP/TOOL.SETUP': [(0x02F3, 0x5E)],
         'SYSTEM/TOOLS/TOOL014': [(0x70F1, 0x5E)],
         'SYSTEM/TOOLS/TOOL015': [(0x3A13, 0x5E), (0x3A7D, 0x5F)],
         'SYSTEM/TOOLS/TOOL016': [(0x3709, 0x5E)],
         'SYSTEM/TOOLS/TOOL018': [(0x1AB2, 0x5E)]},
}
REST = {   # ReadBParam $5E/$5F, die schon vor 6.1 da waren und bleiben (Build 17 = Build 25)
    'SYSTEM/SYSTEM.SETUP/TS2': {0x5E: 0, 0x5F: 1}, 'SYSTEM/SYSTEM.SETUP/TS3': {0x5E: 1, 0x5F: 1},
    'SYSTEM/SYSTEM.SETUP/TOOL.SETUP': {0x5E: 0, 0x5F: 4}, 'SYSTEM/TOOLS/TOOL015': {0x5E: 1, 0x5F: 0},
    'SYSTEM/FINDER': {0x5E: 1, 0x5F: 0},
}
RBP = re.compile(rb'\xF4([\x5E\x5F])\x00\xA2\x03\x0C\x22\x00\x00\xE1', re.S)
# HFS F-16 (word_multiply): korrigiert = lsr dp; bcc; clc; adc dp; ror a; ror dp; dex; bne
F16_OK = re.compile(rb'\x46.\x90.\x18\x65.\x6A\x66.\xCA\xD0', re.S)
F16_BAD = re.compile(rb'\x46.\x90.\x18\x65.(?:\x1A|\x90\x01\x1A)\x6A\x66.\xCA\xD0', re.S)


def poke(v, path, offset, data):
    """Bytes in der Datei (Datenzweig) ueberschreiben, Groesse bleibt"""
    i = v.lookup(path)[2]
    st, key = i['st'], i['key']
    if st == 5:
        ext = v.blk(key); st, key = ext[0], struct.unpack_from('<H', ext, 1)[0]
    blocks = v.fork_blocks(st, key)
    for k, b in enumerate(data):
        o = offset + k
        v.d[blocks[o // 512] * 512 + o % 512] = b


def build_of(src):
    s = bytes(c & 0x7F for c in src.read(src.lookup('SYSTEM/START.GS.OS')[2])[0])
    m = re.search(rb'GS/OS +v4\.10 Build (\d+)', s)
    assert m, 'keine 6.1-Build-Nummer in START.GS.OS der Quelle'
    return int(m.group(1))


def unlook(src, build):
    assert build in SITES, 'Build %d unbekannt: Stellen in SITES eintragen (bekannt: %s)' % (build, sorted(SITES))
    for path, sites in SITES[build].items():
        data = src.read(src.lookup(path)[2])[0]
        for o, par in sites:
            old = bytes([0x48, 0xF4, par, 0x00, 0xA2, 0x03, 0x0C, 0x22, 0x00, 0x00, 0xE1, 0x68])
            assert data[o:o + 12] == old, '%s %X: %s' % (path, o, data[o:o + 12].hex())
            poke(src, path, o, [0xA9, 0x60 if par == 0x5E else 0x00, 0x00] + [0xEA] * 9)
    for path in set(SITES[build]) | set(REST):
        forks = src.read(src.lookup(path)[2])
        n = {0x5E: 0, 0x5F: 0}
        for f in forks:
            for m in RBP.finditer(f or b''):
                n[m.group(1)[0]] += 1
        want = REST.get(path, {0x5E: 0, 0x5F: 0})
        assert n == want, '%s: ReadBParam $5E/$5F uebrig %s, erwartet %s - neue Look-Stelle in 6.1?' % (path, n, want)


def replace(src, d, p):
    parent, name = p.rsplit('/', 1)
    old = d.lookup(p)
    if old: delete_tree(d, p)
    CF.copy_any(src, d, p, d.lookup(parent)[2]['key'])
    a = src.read(src.lookup(p)[2]); b = d.read(d.lookup(p)[2])
    assert a == b, 'nach dem Kopieren anders: ' + p
    return 'ersetzt' if old else 'neu'


def main(argv):
    opts = [a for a in argv if a.startswith('--')]
    args = [a for a in argv if not a.startswith('--')]
    fst = None
    if '--fst' in argv:
        fst = argv[argv.index('--fst') + 1]; args.remove(fst)
    if len(args) == 3:
        print('Hinweis: START.GS.OS wird nicht mehr kopiert, 3. Argument ignoriert:', args.pop())
    assert len(args) == 2, __doc__ if __doc__ else 'apply61.py <quelle.2mg> <ziel.hdv> [--fst X] [--pascal] [--p8] [--dry]'
    src61, dst = args
    dry = '--dry' in opts
    src, _ = CF.load(src61)
    build = build_of(src)
    print('Quelle: System 6.1 Build %d' % build)
    unlook(src, build)
    from debrand61 import debrand          # keine Hinweise auf "System 6.1" / Phoenix
    debrand(src)
    d, wrap = CF.load(dst)
    free0 = d.free_count()
    files = FILES + (['SYSTEM/P8'] if '--p8' in opts else [])
    for p in files:
        same = d.lookup(p) and src.read(src.lookup(p)[2]) == d.read(d.lookup(p)[2])
        if same:
            print('6.1: %-36s schon gleich' % p); continue
        print('6.1: %-36s %s' % (p, 'wuerde ersetzt' if dry else replace(src, d, p)))
    if fst:
        u, _ = CF.load(fst)
        want = ['SYSTEM/FSTS/HS.FST', 'SYSTEM/FSTS/MSDOS.FST'] + (['SYSTEM/FSTS/PASCAL.FST'] if '--pascal' in opts else [])
        for p in want:
            if d.lookup(p) and u.read(u.lookup(p)[2]) == d.read(d.lookup(p)[2]):
                print('FST: %-36s schon gleich' % p); continue
            print('FST: %-36s %s' % (p, 'wuerde geschrieben' if dry else replace(u, d, p)))
    fk = d.lookup('SYSTEM/FSTS')[2]['key']
    for _, _, e in d.dir_entries(fk):
        n = Vol.ent_info(e)['name']
        if n.upper().startswith('HFS'):
            h = d.read(d.lookup('SYSTEM/FSTS/' + n)[2])[0]
            r = 'F-16 FEHLT (falsche Bloecke ueber 190 MB)' if F16_BAD.search(h) else \
                'F-16 korrigiert' if F16_OK.search(h) else 'F-16-Muster nicht erkannt'
            print('HFS: %s bleibt, %s' % (n, r))
    if dry:
        print('--dry: nichts geschrieben'); return
    out = bytes(d.d) if wrap is None else wrap[0] + bytes(d.d) + wrap[1]
    tmp = dst + '.tmp61'
    open(tmp, 'wb').write(out)
    os.replace(tmp, dst)
    print('frei: %d (vorher %d)' % (d.free_count(), free0))


if __name__ == '__main__':
    main(sys.argv[1:])
