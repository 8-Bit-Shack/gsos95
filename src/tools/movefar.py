#!/usr/bin/env python3
"""Verschiebt einen Codeblock aus der Hauptbank in eine ferne Bank (GS/OS95).

movefar.py QUELLE START ENDE ZIEL.inc [--keep LABEL ...]

Nimmt die Zeilen von 'START:' bis vor 'ENDE:' aus QUELLE.
- Jede Marke oberster Ebene im Block bekommt in der Hauptbank einen Stub
  'MARKE: JSLF xf_mf_MARKE / rts', im Ziel heisst sie 'mf_MARKE' und
  'xf_mf_MARKE: jsr mf_MARKE / rtl'.
- 'jsr X' auf Marken ausserhalb des Blocks wird 'CALL X',
  'jmp X' wird 'CALL X' + 'rts', 'JSLF' bleibt.
- Verzweigungen (bcc/beq/bra...) auf Marken ausserhalb: Fehler (von Hand).
Der Block wird an ZIEL.inc angehaengt.
"""
import re, sys

src, start, end, dst = sys.argv[1:5]
lines = open(src).read().split('\n')
si = next(i for i, l in enumerate(lines) if re.match(re.escape(start) + r':', l))
ei = next(i for i, l in enumerate(lines) if i > si and re.match(re.escape(end) + r':', l))
block = lines[si:ei]
top = []
for l in block:
    m = re.match(r'^([A-Za-z_][A-Za-z0-9_]*):', l)
    if m: top.append(m.group(1))
tops = set(top)
BR = r'(bcc|bcs|beq|bne|bmi|bpl|bvc|bvs|bra|brl)'
out = []
for l in block:
    m = re.match(r'^([A-Za-z_][A-Za-z0-9_]*):(.*)$', l)
    if m:
        l = 'mf_' + m.group(1) + ':' + m.group(2)
    code = l.split(';')[0]
    m = re.match(r'^(\S*:)?(\s+)(jsr|jmp)\s+([A-Za-z_][A-Za-z0-9_]*)\s*$', code)
    if m:
        lab, sp, op, tgt = m.group(1) or '', m.group(2), m.group(3), m.group(4)
        if tgt in tops:
            l = l.replace(tgt, 'mf_' + tgt, 1)
        else:
            l = lab + sp + 'CALL ' + tgt
            if op == 'jmp':
                l += '\n        rts'
    else:
        m = re.match(r'^(\S*:)?\s+' + BR + r'\s+([A-Za-z_][A-Za-z0-9_]*)\s*$', code)
        if m:
            tgt = m.group(3)
            if tgt in tops:
                l = l.replace(tgt, 'mf_' + tgt, 1)
            else:
                sys.exit('Verzweigung nach draussen: ' + l)
        else:
            for t in tops:   # Adressen von Marken im Block (z. B. lda #marke)
                if re.search(r'#' + re.escape(t) + r'\b', code):
                    sys.exit('Adresse einer verschobenen Marke: ' + l)
    out.append(l)
stub = []
for t in top:
    stub += [t + ':  JSLF xf_mf_' + t, '        rts']
lines[si:ei] = ['; nach Bank X7 verschoben (' + dst + ')'] + stub
open(src, 'w').write('\n'.join(lines))
with open(dst, 'a') as f:
    f.write('\n; ---- aus %s ----\n' % src)
    for t in top:
        f.write('xf_mf_%s:  jsr mf_%s\n        rtl\n' % (t, t))
    f.write('\n'.join(out) + '\n')
print(src, 'Marken:', ' '.join(top), 'Zeilen:', len(block))
