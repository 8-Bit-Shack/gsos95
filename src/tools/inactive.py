#!/usr/bin/env python3
# Setzt Systemdateien im Image auf "inaktiv" (Bit 15 des Hilfstyps, wie im
# Control Panel). Die Dateien bleiben liegen.
# Aufruf: python3 tools/inactive.py IMAGE PFAD [PFAD ...]
# Standard fuer GS/OS95 (Hinweis von Rob Perissi): Mr.Apple dreht Farben in
# jedem Programm, das den Desk Manager startet, DeskMaker zeichnet den
# Finder-Schreibtisch in jedes Programm, das den Window Manager startet.
import os, sys
sys.path.insert(0, os.path.dirname(__file__))
from pdtool import Vol
img = sys.argv[1]
paths = sys.argv[2:] or ['SYSTEM/DESK.ACCS/MR.APPLE', 'SYSTEM/DESK.ACCS/DESKMAKER']
v = Vol(bytearray(open(img, 'rb').read()))
for p in paths:
    e = v.lookup(p)
    if not e:
        print('nicht im Image:', p); continue
    b, off = e[0], e[1]
    a = b * 512 + off + 0x20                # Hilfstyp hoch (Eintrag +$1F/+$20)
    if v.d[a] & 0x80:
        print('schon inaktiv:', p); continue
    v.d[a] |= 0x80
    print('inaktiv:', p)
open(img, 'wb').write(bytes(v.d))
