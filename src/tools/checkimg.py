#!/usr/bin/env python3
# Prueft ein System-Image gegen den aktuellen Bau: Startdateien und Programm muessen
# genau die gebauten Dateien sein, und das Startbild muss fuer die Nummer in BUILD gebaut sein.
# Aufruf: python3 tools/checkimg.py GSOS95_vNNNN_System.hdv
import os, sys
sys.path.insert(0, os.path.dirname(__file__))
from pdtool import Vol
root = os.path.join(os.path.dirname(__file__), '..')
P = lambda f: os.path.join(root, f)
build = open(P('BUILD')).read().strip()
ok = True
bb = open(P('boot_build.txt')).read().strip() if os.path.exists(P('boot_build.txt')) else None
if bb != build:
    print('FEHLER Startbild gebaut fuer %s, BUILD ist %s -> sh mkboot61.sh' % (bb, build)); ok = False
v = Vol(bytearray(open(sys.argv[1], 'rb').read()))
for path, local in [('PRODOS', 'sys/PRODOS.95'), ('SYSTEM/START.GS.OS', 'sys/START.GS.OS.95'),
                    ('SYSTEM/GSOS95.SPL', 'sys/GSOS95.SPL'), ('SYSTEM/SYSTEM.SETUP/SPLASH95', 'init95/SPLASH95'),
                    ('SYSTEM/BOOT95', 'boot95x/BOOT95'), ('SYSTEM/GSOS95', 'GSOS95.S16'),
                    ('SYSTEM/SYSTEM.SETUP/GSOS95.INIT', 'init95/GSOS95.INIT')]:
    e = v.lookup(path)
    if not e: print('FEHLER fehlt im Image:', path); ok = False; continue
    same = v.read(e[2])[0] == open(P(local), 'rb').read()
    print('%-30s %s' % (path, 'ok' if same else 'FEHLER: nicht der aktuelle Bau (%s)' % local))
    ok &= same
for p in ('SYSTEM/DESK.ACCS/MR.APPLE', 'SYSTEM/DESK.ACCS/DESKMAKER'):   # muessen inaktiv sein
    e = v.lookup(p)
    if e and not v.d[e[0] * 512 + e[1] + 0x20] & 0x80:
        print('FEHLER %s ist aktiv -> python3 tools/inactive.py IMAGE' % p); ok = False
print('ALLES OK (Build %s)' % build if ok else 'FEHLER')
sys.exit(0 if ok else 1)
