# The taskbar with a CoGS card, and the title bar
#   - the left end of a title (its first 14 dots, where Windows has the window
#     menu box), clicked twice, closes the window; the rest of the title,
#     clicked twice, still makes it large
#   - with a CoGS card and the program CoGS Web on the disk (*:CoGS.Web) its
#     gear is the first quick-launch picture, the row and the task buttons
#     stand 12 to the right, and Start > Programs > Internet ends with CoGS
#     Web. With no card, or without the program, the taskbar and the menu are
#     as they were
#   python3 tpolish.py [folder for pictures]
import sys
from twbase import *
import twbase
from cogssim import CoGS
OUT = sys.argv[1] if len(sys.argv) > 1 else None
def pic(name):
    if OUT: render(twbase.cpu, '%s/%s.png' % (OUT, name), 3)
def px(x, y):
    b = twbase.cpu.mem[0xE12000 + y * 160 + x // 2]
    return b >> 4 if x % 2 == 0 else b & 15
def row(y, x0, x1): return [px(x, y) for x in range(x0, x1)]
def box(x0, y0, wd, ht): return [row(y, x0, x0 + wd) for y in range(y0, y0 + ht)]
def sgn(v): return v - 65536 if v > 32767 else v
def org():
    c = twbase.cpu
    return 40 + sgn(c.rd16(c.D + 8)), 16 + sgn(c.rd16(c.D + 0x0A))
BLACK, DKGRAY, GRAY, WHITE = 0, 1, 14, 15
def start():                                        # start GS/OS95; the start check's window (not shut down properly) goes
    boot(); settle()
    if w('WIN') == 61: key(0x1B)
    return twbase.cpu
def later(): twbase.cpu.icount += 40000 * 150       # two and a half seconds on the event clock

# ---------------- no CoGS card ----------------
cpu = start()
check(w('QLX') == 0, 'no CoGS card: the quick-launch row is where it was')
quick0 = box(47, 188, 85, 11)
check(len(set(sum(box(49, 189, 9, 9), []))) > 2 and set(sum(box(47, 188, 2, 11), [])) == {GRAY}, 'the first picture is at 49')
pic('taskbar_nocard')

# the title bar
click(101, 193)
check(w('WIN') == 21, 'the Internet window from the fifth picture, as before')
n = w('NWIN')
x, y = org()
pic('title_before')
click(x + 8, y + 9)
check(w('NWIN') == n and w('WIN') == 21, 'one click on the left end of the title: the window stays')
later()
click(x + 8, y + 9)
check(w('NWIN') == n and w('WIN') == 21, 'a second click long after the first: it stays')
later()
x, y = org()
dclick(x + 60, y + 9)
x2, y2 = org()
check(w('NWIN') == n and w('WIN') == 21 and (x2, y2) != (x, y), 'two clicks on the title: the window is large (%s -> %s)' % ((x, y), (x2, y2)))
pic('title_large')
later()
dclick(x2 + 60, y2 + 9)
x3, y3 = org()
check((x3, y3) == (x, y), 'and again: it is back')
later()
click(x3 + 8, y3 + 9); click(x3 + 60, y3 + 9)
check(w('NWIN') == n and org() == (x3, y3), 'a click on the left end, then one further along the title: nothing')
later()
dclick(x3 + 8, y3 + 9)
check(w('NWIN') == n - 1, 'two clicks on the left end of the title: the window closes (%d -> %d)' % (n, w('NWIN')))
pic('title_closed')
# a window that cannot be made large: Settings
later()
click(65, 193)
check(w('WIN') == 6, 'Settings is open')
n = w('NWIN'); x, y = org()
dclick(x + 60, y + 9)
check(w('NWIN') == n and w('WIN') == 6, 'two clicks on its title: it stays')
later()
x, y = org()
dclick(x + 8, y + 9)
check(w('NWIN') == n - 1, 'two clicks on the left end: it closes')
# task buttons
later()
click(53, 193)
check(w('NWIN') == 1 and w('WIN') not in (6, 21), 'My Computer from the first picture')
click(101, 193)
check(w('WIN') == 21 and w('NWIN') == 2, 'two windows')
click(140, 193)
check(w('WIN') != 21, 'the first task button brings My Computer to the front')

# ---------------- a CoGS card in slot 3 ----------------
card = CoGS(net)
oldrd, oldwr = t3.AppCPU.io_rd, t3.AppCPU.io_wr
def io_rd(s, r):
    if 0xB0 <= r <= 0xBF: return card.io_rd(r - 0xB0)
    return oldrd(s, r)
def io_wr(s, r, v):
    if 0xB0 <= r <= 0xBF: card.io_wr(r - 0xB0, v); return
    oldwr(s, r, v & 0xFF)
t3.AppCPU.io_rd, t3.AppCPU.io_wr = io_rd, io_wr
def inet():                                         # Start > Programs > Internet: how many entries
    key(9); key(0x15); key(0x0A); key(0x0A); key(0x15)
    n = w('S2N')
    return n
n0 = inet(); pic('menu_nocard'); key(0x1B); key(0x1B); key(0x1B)
check(n0 == 11, 'no CoGS card: Internet has its 11 entries (%d)' % n0)
cpu = start()
check(w('QLX') == 0, 'a CoGS card and no CoGS.Web on the disk: no gear, the row is where it was')
check(box(47, 188, 85, 11) == quick0, 'the taskbar is the same')
n1 = inet(); key(0x1B); key(0x1B); key(0x1B)
check(n1 == 11, 'and Internet has its 11 entries (%d)' % n1)
t3.FS[':SYSTEM.DISK'].append(('COGS.WEB', 0xB3))
t3.FILES[':SYSTEM.DISK:COGS.WEB'] = b'\0' * 64
cpu = start()
check(w('QLX') == 12, 'a CoGS card and CoGS.Web on the disk: the row stands 12 to the right')
check(box(59, 188, 85, 11) == quick0, 'the seven pictures and the line behind them are the same, 12 further right')
gear = box(49, 189, 9, 9)
check(len(set(sum(gear, []))) > 2, 'a picture is drawn at 49: the gear')
pic('taskbar_card')
click(65, 193)
check(w('NWIN') == 1 and w('WIN') not in (6, 21), 'My Computer is the second picture now')
click(113, 193)
check(w('WIN') == 21 and w('NWIN') == 2, 'Internet is the sixth')
pic('taskbar_card_two')
tb = box(147, 188, 60, 11)
check(set(row(193, 146, 147)) == {GRAY} and px(147, 193) != GRAY, 'the task buttons begin at 147 (%s)' % row(193, 143, 150))
click(152, 193)
check(w('WIN') != 21, 'a click on the first task button brings My Computer to the front')
click(152 + w('TBWV'), 193)
check(w('WIN') == 21, 'and on the second, the Internet window')
click(140, 193)
check(w('WIN') == 21, 'a click between the row and the first button: nothing')
click(77, 193)
check(w('WIN') == 6, 'Settings is the third picture')
key(0x1B)
quit = None
try:
    click(52, 193)
except StopIteration:
    quit = twbase.cpu.quit
check(quit is not None and quit[0] and quit[0].upper().endswith(':COGS.WEB'), 'a click on the gear starts CoGS Web (%s)' % (quit,))
cpu = start()
n2 = inet(); pic('menu_card')
check(n2 == 12, 'Internet has a twelfth entry (%d)' % n2)
quit = None
try:
    for i in range(11): key(0x0A)
    pic('menu_card_last')
    key(0x0D)
except StopIteration:
    quit = twbase.cpu.quit
check(quit is not None and quit[0] and quit[0].upper().endswith(':COGS.WEB'), 'the last entry of Internet starts CoGS Web (%s)' % (quit,))
print('ALLES OK' if twbase.ok else 'FEHLER')
sys.exit(0 if twbase.ok else 1)
