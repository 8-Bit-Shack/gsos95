# CoGS Web pages in the Internet window (cwwin.inc) with the browser's tabs
# and its memory for Back. Both bring a page back as it was kept, without
# loading it. The memory keeps the browser's text, and a page the CoGS card
# drew has none, so such a page is asked of the card again (xf_cw_back); a
# page of text that comes back has the window to itself.
#   python3 tcwtab.py [folder for pictures]
# The site, the simulated card and the engine's kept answers are tcwin.py's
# (tcwin.fix), here looked up by the request and not in their order.
import sys
SRC = open('tcwin.py').read()
exec(compile(SRC[:SRC.index('cpu = boot()')], 'tcwin.py', 'exec'))
bypath = {}
for p, b in kept: bypath.setdefault(p, b)
def engine(path):
    if path not in bypath:
        print('FEHLER the engine has no kept answer for %s' % path); twbase.ok = False
        return b''
    return bypath[path]
def title(): return bstr(0xFC00)
def isgo(u): return asked().startswith('card:/e/go?') and asked().endswith('&u=' + u)
def start():
    boot(); settle()
    if w('WIN') == 61: key(0x1B)
start()
click(101 + w('QLX'), 193)
check(w('WIN') == 21, 'the Internet window is open')

# 1. tab 1: a page the card draws
typ('127.0.0.1:%d/' % SITE); key(0x0D)
check(fw('v_on') == 1 and title() == b'CoGS Web test' and isgo(BASE), 'tab 1: the card draws the page (%s)' % asked())
same('tab 1')
pic('tab_a_one')
# 2. Ctrl-T: a second tab with the start page
key(0x14)
check(fw('v_on') == 0 and title() == b'GS/OS95 Internet' and w('NLINES') > 20, 'Ctrl-T: the start page, the card\'s page is not up (%r, %d lines)' % (title(), w('NLINES')))
pic('tab_b_two_start')
typ('127.0.0.1:%d/page2.html' % SITE); key(0x0D)
check(fw('v_on') == 1 and title() == b'Second page' and isgo(BASE + 'page2.html'), 'tab 2: the card draws the second page')
same('tab 2')
# 3. Ctrl-N: back to tab 1. The card is asked for its page again
n = len(card.streams)
key(0x0E)
check(len(card.streams) == n + 1 and isgo(BASE), 'Ctrl-N: tab 1\'s page is asked of the card again (%s)' % asked())
check(fw('v_on') == 1 and title() == b'CoGS Web test' and bstr(0xF800) == BASE.encode(), 'and it is up: %r %r' % (title(), bstr(0xF800)))
same('tab 1 again')
pic('tab_c_one_again')
# 4. a third tab with a page of text
key(0x14)
typ('about:keys'); key(0x0D)
check(fw('v_on') == 0 and w('NLINES') > 20, 'tab 3: about:keys, a page of text (%d lines)' % w('NLINES'))
keys_title, keys_lines = title(), w('NLINES')
n = len(card.streams)
key(0x0E)
check(len(card.streams) == n + 1 and isgo(BASE) and fw('v_on') == 1 and title() == b'CoGS Web test', 'Ctrl-N: tab 1, from the card')
key(0x0E)
check(len(card.streams) == n + 2 and isgo(BASE + 'page2.html') and fw('v_on') == 1 and title() == b'Second page', 'Ctrl-N: tab 2, from the card')
same('tab 2 again')
key(0x0E)
check(len(card.streams) == n + 2 and fw('v_on') == 0, 'Ctrl-N: tab 3 comes from the memory, the card is not asked and its page is not up')
check(title() == keys_title and w('NLINES') == keys_lines, 'it is about:keys as it was (%r, %d lines)' % (title(), w('NLINES')))
pic('tab_d_three_text')
# 5. Back from a page the card drew to a page of text
typ('127.0.0.1:%d/' % SITE); key(0x0D)
check(fw('v_on') == 1 and title() == b'CoGS Web test', 'tab 3: now a page the card draws')
n = len(card.streams)
key(0x08)
check(len(card.streams) == n and fw('v_on') == 0 and title() == keys_title and w('NLINES') == keys_lines,
      'Back: about:keys from the memory, the card\'s page is gone (%r, %d lines, v_on %d)' % (title(), w('NLINES'), fw('v_on')))
pic('tab_e_back_text')
# 6. Back from a page of text to one the card drew
key(0x0E)                                           # tab 1
check(fw('v_on') == 1 and title() == b'CoGS Web test', 'tab 1 again')
typ('about:keys'); key(0x0D)
check(fw('v_on') == 0 and title() == keys_title, 'about:keys in tab 1')
n = len(card.streams)
key(0x08)
check(len(card.streams) == n + 1 and isgo(BASE) and fw('v_on') == 1 and title() == b'CoGS Web test',
      'Back: the card is asked for its page again (%s)' % asked())
same('back to the card\'s page')
# 7. Ctrl-W closes the tab
key(0x17)
check(w('WIN') == 21, 'Ctrl-W: the window stays, with the next tab')
print('ALLES OK' if twbase.ok else 'FAIL tcwtab')
sys.exit(0 if twbase.ok else 1)
