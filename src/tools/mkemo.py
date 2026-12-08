# 2.2.1: Smileys des GS Messengers -> msemo.inc
# 9x9-Bildchen (Farbnummern der Schreibtisch-Palette, '.' durchsichtig),
# Kuerzel zum Tippen und UTF-8-Emojis, die auf dasselbe Bildchen fuehren.
import os

COL = {'.': 16, 'k': 0, 'd': 1, 'n': 2, 'v': 3, 'b': 4, 'G': 5, 'o': 6, 'r': 7,
       'p': 8, 'y': 9, 'g': 10, 'l': 11, 't': 12, 'N': 13, 's': 14, 'w': 15}

def face(r3='kyykykyyk', r5='kykyyykyk', r6='kyykkkyyk', r2='kyyyyyyyk', r4='kyyyyyyyk',
         r7='.kyyyyyk.', c='y'):
    rows = ['..kkkkk..', '.kyyyyyk.', r2, r3, r4, r5, r6, r7, '..kkkkk..']
    return [r.replace('y', c) for r in rows]

# Code, Name, Bild, Kuerzel, Emojis (Unicode-Nummern)
E = [
 (1, 'laechelt', face(), [':-)', ':)', '=)'], [0x1F642, 0x1F60A, 0x263A, 0x1F600 + 0x0F]),
 (2, 'zwinkert', face(r3='kyykykkyk'), [';-)', ';)'], [0x1F609]),
 (3, 'traurig', face(r5='kyykkkyyk', r6='kykyyykyk'), [':-(', ':('], [0x1F641, 0x1F61E, 0x2639, 0x1F614]),
 (4, 'grinst', face(r5='kykkkkkyk', r6='kykwwwkyk', r7='.kykkkyk.'), [':-D', ':D'],
     [0x1F600, 0x1F603, 0x1F604, 0x1F601, 0x1F606]),
 (5, 'Zunge', face(r5='kykkkkkyk', r6='kyyyrryyk', r7='.kyyrryk.'), [':-P', ':P', ':-p', ':p'],
     [0x1F61B, 0x1F61C, 0x1F61D, 0x1F92A]),
 (6, 'staunt', face(r5='kyykkkyyk', r6='kyykkkyyk'), [':-O', ':O', ':-o', ':o'], [0x1F62E, 0x1F632, 0x1F631, 0x1F62F]),
 (7, 'cool', face(r3='kkkkkkkkk', r4='kykkykkyk'), ['8-)', 'B-)'], [0x1F60E]),
 (8, 'verwirrt', face(r5='kyyyykkyk', r6='kykkkyyyk'), [':-S', ':S', ':-s', ':s'], [0x1F615, 0x1F616, 0x1F928]),
 (9, 'weint', face(r4='kyylylyyk', r5='kyykkkyyk', r6='kykyyykyk'), [":'(", ";-("], [0x1F622, 0x1F62D, 0x1F625]),
 (10, 'wuetend', face(r2='kkyyyyykk', r3='kykkykkyk', r5='kyykkkyyk', r6='kykyyykyk', c='r'),
     [':-@', ':@', '>:(', '>:-('], [0x1F620, 0x1F621, 0x1F92C]),
 (11, 'Kuss', face(r5='kyyyrryyk', r6='kyyyrryyk'), [':-*', ':*'], [0x1F618, 0x1F617, 0x1F61A, 0x1F48B]),
 (12, 'lacht', face(r2='kykyyykyk', r3='kyykykyyk', r4='kykyyykyk', r5='kykkkkkyk', r6='kykrrrkyk',
                    r7='.kykkkyk.'), ['XD', 'xD'], [0x1F602, 0x1F923, 0x1F605]),
 (13, 'neutral', face(r5='kyyyyyyyk', r6='kykkkkkyk'), [':-|', ':|'], [0x1F610, 0x1F611, 0x1F636]),
 (14, 'verlegen', face(r4='kppyyyppk', r5='kyyyyyyyk', r6='kyykkkyyk'), [':-$', ':$'], [0x1F633]),
 (15, 'Engel', ['.lllllll.', '..kkkkk..', '.kyyyyyk.', 'kyykykyyk', 'kyyyyyyyk', 'kykyyykyk',
                'kyykkkyyk', '.kyyyyyk.', '..kkkkk..'], ['O:-)', 'O:)', '0:-)', '0:)'], [0x1F607]),
 (16, 'Teufel', ['v.kkkkk.v', 'vkvvvvvkv', 'kvkvvvkvk', 'kvvkvkvvk', 'kvvvvvvvk', 'kvkvvvkvk',
                 'kvvkkkvvk', '.kvvvvvk.', '..kkkkk..'], ['>:-)', '>:)', '3:)', '3:-)'], [0x1F608, 0x1F47F]),
 (17, 'Herz', ['.rr...rr.', 'rrrr.rrrr', 'rrrrrrrrr', 'rrrrrrrrr', '.rrrrrrr.', '..rrrrr..',
               '...rrr...', '....r....', '.........'], ['<3', '(l)', '(L)'],
     [0x2764, 0x1F495, 0x1F496, 0x1F497, 0x1F499, 0x1F49A, 0x1F49B, 0x1F49C, 0x1F9E1, 0x1F60D, 0x1F970, 0x2665]),
 (18, 'gebrochenes Herz', ['.rr...rr.', 'rrrr.rrrr', 'rrrrkrrrr', 'rrrkrrrrr', '.rrrkrrr.', '..rkrrr..',
                           '...rkr...', '....r....', '.........'], ['</3', '(u)', '(U)'], [0x1F494]),
 (19, 'Daumen hoch', ['....k....', '...kpk...', '...kpk...', 'kkkkpkkk.', 'kppppppk.', 'kppppppk.',
                      'kppppppk.', 'kkkkkkk..', '.........'], ['(y)', '(Y)'], [0x1F44D, 0x1F44C]),
 (20, 'Daumen runter', ['.........', 'kkkkkkk..', 'kppppppk.', 'kppppppk.', 'kppppppk.', 'kkkkpkkk.',
                        '...kpk...', '...kpk...', '....k....'], ['(n)', '(N)'], [0x1F44E]),
 (21, 'Sonne', ['....o....', '.o..o..o.', '..ooooo..', '..oyyyo..', 'ooyyyyyoo', '..oyyyo..',
                '..ooooo..', '.o..o..o.', '....o....'], ['(#)'], [0x2600, 0x1F31E, 0x1F324]),
 (22, 'Kaffee', ['..d..d...', '...d..d..', '.........', 'kkkkkkk..', 'knnnnnkkk', 'knnnnnk.k',
                 'knnnnnkkk', '.knnnk...', '..kkk....'], ['(c)', '(C)'], [0x2615]),
 (23, 'Blume', ['...rrr...', '..rrrrr..', '..rrkrr..', '..rrrrr..', '...rrr...', '....G....',
                '..GGG....', '....G....', '....G....'], ['(f)', '(F)', '@}->--'], [0x1F339, 0x1F338, 0x1F33A, 0x1F337, 0x1F490]),
 (24, 'Geschenk', ['..r...r..', '...r.r...', 'kkkkkkkkk', 'kbbbrbbbk', 'kbbbrbbbk', 'krrrrrrrk',
                   'kbbbrbbbk', 'kbbbrbbbk', 'kkkkkkkkk'], ['(g)', '(G)'], [0x1F381]),
 (25, 'Bier', ['.kkkkk...', 'kwwwwwk..', 'kyyyyykk.', 'kyyyyyk.k', 'kyyyyyk.k', 'kyyyyykk.',
               'kyyyyyk..', 'kyyyyyk..', '.kkkkk...'], ['(b)', '(B)'], [0x1F37A, 0x1F37B, 0x1F377, 0x1F942]),
 (26, 'Telefon', ['.........', '.kkkkkkk.', 'kkkkkkkkk', 'kk.....kk', '...kkk...', '..kkkkk..',
                  '.kkdkdkk.', '.kkkkkkk.', '.........'], ['(t)', '(T)'], [0x1F4DE, 0x260E, 0x1F4F1]),
 (27, 'Stern', ['....o....', '....o....', '...ooo...', 'ooooyoooo', '.ooyyyoo.', '..ooooo..',
                '..oo.oo..', '.oo...oo.', '.o.....o.'], ['(*)'], [0x2B50, 0x1F31F, 0x2728]),
 (28, 'Musik', ['...kkkkk.', '...kkkkk.', '...k...k.', '...k...k.', '...k...k.', '.kkk.kkk.',
                'kkkkkkkk.', '.kk..kk..', '.........'], ['(8)'], [0x1F3B5, 0x1F3B6, 0x1F3B8]),
 (29, 'muede', face(r3='kykkykkyk', r5='kyyyyyyyk', r6='kyyykyyyk'), ['|-)', 'I-)'], [0x1F634, 0x1F62A, 0x1F971]),
 (30, 'Torte', ['..o.o.o..', '..r.r.r..', '.kkkkkkk.', '.kpppppk.', '.kwwwwwk.', '.kpppppk.',
                '.kpppppk.', 'kkkkkkkkk', '.........'], ['(^)'], [0x1F382, 0x1F389, 0x1F973]),
]

# unsichtbare Zeichen (Varianten-Waehler, Verbinder, Hautfarben) einfach weglassen
SKIP = [0xFE0F, 0xFE0E, 0x200D, 0x1F3FB, 0x1F3FC, 0x1F3FD, 0x1F3FE, 0x1F3FF]

def main():
    out = ['; 2.2.1: von tools/mkemo.py erzeugt - nicht von Hand aendern',
           'MS_NEMO = %d' % len(E), 'ms_smp:']
    for code, name, img, kz, em in E:
        assert len(img) == 9 and all(len(r) == 9 for r in img), name
        b = [COL[ch] for r in img for ch in r]
        out.append('        .byte ' + ','.join(str(x) for x in b) + '   ; %d %s' % (code, name))
    # Tabelle: Laenge, Flags (1 = nur am Wortanfang), Code, Zeichen
    ent = []
    for code, name, img, kz, em in E:
        for k in kz:
            fl = 1 if k[0].isalnum() else 0
            ent.append((k.encode(), fl, code))
        for u in em:
            if u > 0x10FFFF: continue
            ent.append((chr(u).encode('utf-8'), 0, code))
    for u in SKIP:
        ent.append((chr(u).encode('utf-8'), 0, 0))
    seen = set(); uniq = []
    for e in ent:
        if e[0] in seen: continue
        seen.add(e[0]); uniq.append(e)
    uniq.sort(key=lambda e: -len(e[0]))          # laengste zuerst
    out.append('; Laenge, Flags, Code, Zeichen ... ; 0 = Ende')
    out.append('ms_emt:')
    for s, fl, code in uniq:
        out.append('        .byte %d,%d,%d,%s' % (len(s), fl, code, ','.join('$%02X' % c for c in s)))
    out.append('        .byte 0')
    # erstes Kuerzel je Bildchen (fuer die Auswahl)
    out.append('; erstes Kuerzel je Bildchen (Laenge + Zeichen), fuer die Auswahl')
    out.append('ms_emk:')
    for code, name, img, kz, em in E:
        k = kz[0].encode()
        out.append('        .byte %d,%s' % (len(k), ','.join('$%02X' % c for c in k)) + ('' if len(k) == 4 else ',' + ','.join(['0'] * (4 - len(k)))))
    here = os.path.dirname(os.path.abspath(__file__))
    open(os.path.join(here, '..', 'msemo.inc'), 'w').write('\n'.join(out) + '\n')
    print(len(E), 'Bildchen,', len(uniq), 'Kuerzel/Emojis')

if __name__ == '__main__':
    main()
