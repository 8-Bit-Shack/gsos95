# Neues Programm eintragen: Fensterart (g9-Tabellen, wincont, Titel) und Startmenue.
# python3 tools/addprog.py <kuerzel> <gruppe 0..5> <symbolnr> <xf-Einstieg> <Titel de> <Titel en> <art>
import sys, re
key, grp, icon, entry, de, en, kind = sys.argv[1], int(sys.argv[2]), sys.argv[3], sys.argv[4], sys.argv[5], sys.argv[6], sys.argv[7]
g = open('g9.inc').read().split('\n')
for i, l in enumerate(g):
    for k, v in (('g9_dt:', ', u13_draw'), ('g9_ct:', ', u13_click'), ('g9_kt:', ', u13_key'), ('g9_tt:', ', g%s_ttl' % kind), ('g9_tte:', ', g%s_ttl_en' % kind)):
        if l.startswith(k):
            c = ''
            if ';' in l: l, c = l.split(';', 1); c = ' ;' + c
            g[i] = l.rstrip() + v + c
open('g9.inc', 'w').write('\n'.join(g))
a = open('app.s').read()
x = "wc_ndlg  ; 2.4.9"; assert a.count(x) == 1
open('app.s', 'w').write(a.replace(x, "wc_ndlg, " + x))
t = open('x5texte.py').read()
x = "('rd_ttl', 'Liesmich', 'Readme'),"; assert t.count(x) == 1
open('x5texte.py', 'w').write(t.replace(x, x + " ('g%s_ttl', %r, %r)," % (kind, de, en)))
t = open('mkwebstr.py').read()
x = "('sud', 'Sudoku', 'Sudoku'),"; assert t.count(x) == 1
open('mkwebstr.py', 'w').write(t.replace(x, x + " (%r, %r, %r)," % (key, de, en)))
s = open('startsub.s').read()
m = re.search(r'sg_n:      \.byte ([0-9, ]+)\nsg_first:  \.byte ([0-9, ]+)\n', s)
n = [int(v) for v in m.group(1).split(',')]; f = [int(v) for v in m.group(2).split(',')]
pos = f[grp] + n[grp]           # ans Ende der Gruppe
n[grp] += 1
assert n[grp] <= 13, 'Gruppe voll'
for i in range(grp + 1, len(f)): f[i] += 1
s = s.replace(m.group(0), 'sg_n:      .byte %s\nsg_first:  .byte %s\n' % (', '.join(map(str, n)), ', '.join(map(str, f))))
def ins(label, item):
    global s
    i = s.index(label); j = s.index('\n', i); line = s[i:j]
    c = ''
    if ';' in line: line, c = line.split(';', 1); c = '   ;' + c
    head, body = line.split('.addr', 1)
    parts = [p.strip() for p in body.split(',')]
    parts.insert(pos, item)
    s = s[:i] + head + '.addr ' + ', '.join(parts) + c + s[j:]
ins('si_icon:', icon); ins('si_text:', 'ws_' + key); ins('si_text_en:', 'ws_%s_en' % key)
ins('@t:     .addr @calc', '@' + key)
x = "@sok:   JSLF xf_ui_sok\n"; assert s.count(x) == 1
s = s.replace(x, "@%s: JSLF %s\n        rts\n" % (key, entry) + x)
open('startsub.s', 'w').write(s)
print('eingetragen an Stelle', pos, 'Gruppe', grp, n, f)
