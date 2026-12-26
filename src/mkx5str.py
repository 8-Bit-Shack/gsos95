#!/usr/bin/env python3
# Texte der Bank X5 (x5str.inc): Laengenbyte + Zeichen, Umlaute -> $80..$86
import re, sys
UM = {c: 0x80 + i for i, c in enumerate("äöüÄÖÜß")}
UM['•'] = 0x87
def enc(t):
    out = []
    for ch in t:
        if ch in UM: out.append(UM[ch])
        else:
            o = ord(ch); assert o < 128, (t, ch); out.append(o)
    return out
def emit(f, name, t):
    b = enc(t); assert len(b) < 256, name
    f.write('%s: .byte %s\n' % (name, ','.join(str(x) for x in [len(b)] + b)))
exec(open('x5texte.py').read())
with open('x5str.inc', 'w') as f:
    f.write('; erzeugt von mkx5str.py aus x5texte.py - nicht von Hand aendern\n')
    for name, de, en in T:
        emit(f, name, de)
        if en is not None: emit(f, name + '_en', en)
    for name, t in R:   # rohe Texte (Protokolle): Laengenbyte, keine Umlaute
        emit(f, name, t)
    for name, t in Z:   # nullterminiert (HTML-Bausteine)
        f.write('%s: .byte %s,0\n' % (name, ','.join(str(x) for x in t.encode('latin-1'))))
    for name, de, en in ZL:
        for n, t in ((name, de), (name + '_en', en)):
            f.write('%s: .byte %s,0\n' % (n, ','.join(str(x) for x in t.encode('latin-1'))))
# Texte der Bank X6 (x6str.inc) aus x6texte.py, gleiche Form
import os
if os.path.exists('x6texte.py'):
    T = []; R = []; Z = []; ZL = []
    exec(open('x6texte.py').read())
    with open('x6str.inc', 'w') as f:
        f.write('; erzeugt von mkx5str.py aus x6texte.py - nicht von Hand aendern\n')
        for name, de, en in T:
            emit(f, name, de)
            if en is not None: emit(f, name + '_en', en)
        for name, t in R:
            emit(f, name, t)

# Texte der Bank X7 (x7str.inc) aus x7texte.py, gleiche Form
if os.path.exists('x7texte.py'):
    T = []; exec(open('x7texte.py').read())
    with open('x7str.inc', 'w') as f:
        f.write('; erzeugt von mkx5str.py aus x7texte.py - nicht von Hand aendern\n')
        for name, de, en in T:
            emit(f, name, de)
            if en is not None: emit(f, name + '_en', en)

# Texte der Bank X8 (x8str.inc) aus x8texte.py, gleiche Form
if os.path.exists('x8texte.py'):
    T = []
    exec(open('x8texte.py').read())
    with open('x8str.inc', 'w') as f:
        f.write('; erzeugt von mkx5str.py aus x8texte.py - nicht von Hand aendern\n')
        for name, de, en in T:
            emit(f, name, de)
            if en is not None: emit(f, name + '_en', en)

# Texte der Bank X9 (x9str.inc) aus x9texte.py, gleiche Form (seit 2.1.85)
if os.path.exists('x9texte.py'):
    T = []; exec(open('x9texte.py').read())
    with open('x9str.inc', 'w') as f:
        f.write('; erzeugt von mkx5str.py aus x9texte.py - nicht von Hand aendern\n')
        for name, de, en in T:
            emit(f, name, de)
            if en is not None: emit(f, name + '_en', en)

# Texte der Bank X10 (x10str.inc) aus x10texte.py (seit 2.1.95)
if os.path.exists('x10texte.py'):
    T = []; exec(open('x10texte.py').read())
    with open('x10str.inc', 'w') as f:
        f.write('; erzeugt von mkx5str.py aus x10texte.py - nicht von Hand aendern\n')
        for name, de, en in T:
            emit(f, name, de)
            if en is not None: emit(f, name + '_en', en)

# Texte der Bank X11 (x11str.inc) aus x11texte.py
if os.path.exists('x11texte.py'):
    T = []; exec(open('x11texte.py').read())
    with open('x11str.inc', 'w') as f:
        f.write('; erzeugt von mkx5str.py aus x11texte.py - nicht von Hand aendern\n')
        for name, de, en in T:
            emit(f, name, de)
            if en is not None: emit(f, name + '_en', en)

# Texte der Bank X12 (x12str.inc) aus x12texte.py
if os.path.exists('x12texte.py'):
    T = []; exec(open('x12texte.py').read())
    with open('x12str.inc', 'w') as f:
        f.write('; erzeugt von mkx5str.py aus x12texte.py - nicht von Hand aendern\n')
        for name, de, en in T:
            emit(f, name, de)
            if en is not None: emit(f, name + '_en', en)

# Texte der Bank X13 (x13str.inc) aus x13texte.py
if os.path.exists('x13texte.py'):
    T = []; exec(open('x13texte.py').read())
    with open('x13str.inc', 'w') as f:
        f.write('; erzeugt von mkx5str.py aus x13texte.py - nicht von Hand aendern\n')
        for name, de, en in T:
            emit(f, name, de)
            if en is not None: emit(f, name + '_en', en)
