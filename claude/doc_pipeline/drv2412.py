# Screenshot driver for GS/OS95 2.4.9 (English UI). Usage: python3 drv249.py SCENE [SCENE...]
import sys, os
os.chdir('/home/claude/repo2412/src'); sys.path.insert(0, '.')
import t3
t3.FILES[':SYSTEM.DISK:SYSTEM:GSOS95.PREFS'] = bytes([0x0D, 0])
OUT = '/home/claude/shots2412/'
os.makedirs(OUT, exist_ok=True)
pre = open('tw1.py').read().split("# 1) Schnellstart")[0]
exec(pre)

def park(h=316, v=196):
    cpu.events.append((0, h, v, 0)); settle()
def idle(n=6):
    for _ in range(n): run(cpu, 200_000); settle()
def shot(name, h=316, v=196):
    park(h, v); idle(2)
    render(cpu, OUT + name + '.png', 3); print('done', name)
def launch(g, i, extra=0):
    key(9); key(0x15)
    for _ in range(g): key(0x0A)
    key(0x15)
    for _ in range(i): key(0x0A)
    key(0x0D); idle(4)
    if extra: run(cpu, extra); settle()
def grp(g):
    key(9); key(0x15)
    for _ in range(g): key(0x0A)
    key(0x15); idle(2)

SC = {}
def scene(f): SC[f.__name__] = f; return f

@scene
def desktop(): idle(4); shot('desktop')
@scene
def startmenu(): key(9); idle(2); shot('startmenu')
for _g, _n in enumerate(['start_tools', 'start_systools', 'start_internet', 'start_games', 'start_extras', 'start_brain']):
    SC[_n] = (lambda g=_g, n=_n: (grp(g), shot(n)))
@scene
def calc(): launch(0, 0); shot('calc')
@scene
def cdplayer(): launch(0, 1, 8_000_000); shot('cdplayer')
@scene
def paint(): launch(0, 2); shot('paint')
@scene
def notepad():
    launch(0, 3); typ('Hello from GS/OS95!'); key(0x0D); typ('Build 2.4.12 on an Apple IIgs.'); shot('notepad')
@scene
def sticky(): launch(0, 4); typ('Buy milk'); shot('sticky')
@scene
def appts(): launch(0, 5); shot('appts')
@scene
def msdos(): launch(1, 0); typ('ver'); key(0x0D); typ('dir'); key(0x0D); shot('msdos')
@scene
def prodos(): launch(1, 1); typ('cat'); key(0x0D); shot('prodos')
@scene
def sysmon(): launch(1, 2, 12_000_000); shot('sysmon')
@scene
def drives(): launch(1, 3, 12_000_000); shot('drives')
@scene
def scandisk(): launch(1, 4, 8_000_000); shot('scandisk')
@scene
def defrag(): launch(1, 5, 8_000_000); shot('defrag')
@scene
def devmgr(): launch(1, 6, 12_000_000); shot('devmgr')
@scene
def find(): launch(1, 7, 4_000_000); shot('find')
@scene
def backup(): launch(1, 8, 8_000_000); shot('backup')
@scene
def taskmgr(): launch(1, 9, 8_000_000); shot('taskmgr')
@scene
def mines(): launch(3, 0); shot('mines')
@scene
def solitaire(): launch(3, 1); shot('solitaire')
@scene
def freecell(): launch(3, 2); shot('freecell')
@scene
def hearts(): launch(3, 3, 12_000_000); shot('hearts')
@scene
def pinball(): launch(3, 4); key(ord(' '), 0); idle(4); shot('pinball')
@scene
def spider(): launch(3, 5); shot('spider')
@scene
def ski(): launch(3, 6); key(ord(' ')); idle(10); shot('ski')
@scene
def battleships(): launch(3, 7, 8_000_000); shot('battleships')
@scene
def chess(): launch(5, 0, 8_000_000); shot('chess')
@scene
def selftest(): launch(4, 0, 40_000_000); shot('selftest')
@scene
def logview(): launch(4, 1, 4_000_000); shot('logview')
@scene
def music(): launch(4, 2, 8_000_000); shot('music')
@scene
def magnifier(): launch(4, 3, 4_000_000); shot('magnifier', 160, 100)
@scene
def charmap(): launch(4, 4, 4_000_000); shot('charmap')
@scene
def themes(): launch(4, 5, 4_000_000); shot('themes')
@scene
def swatch(): launch(0, 6, 2_000_000); key(0x0D); idle(20); shot('swatch')
@scene
def hexv(): launch(1, 10, 4_000_000); key(ord('D')); idle(6); shot('hexv')
@scene
def dcopy(): launch(1, 11, 4_000_000); shot('dcopy')
@scene
def snake(): launch(3, 8, 2_000_000); key(ord(' ')); idle(25); shot('snake')
@scene
def tetris(): launch(3, 9, 2_000_000); key(ord(' ')); idle(30); shot('tetris')
@scene
def cogscard(): launch(4, 6, 4_000_000); shot('cogscard')
@scene
def deskmenu():
    cpu.events += [(0, 160, 150, 0)]; settle()
    cpu.events += [(1, 160, 150, 0x0800), (2, 160, 150, 0x0800)]; settle(); settle(); idle(2)
    shot('deskmenu', 150, 150)
@scene
def ctrl(): key(9); [key(0x0A) for _ in range(3)]; key(0x0D); idle(4); shot('ctrl')

@scene
def worldtime(): launch(0, 7, 4_000_000); shot('worldtime')
@scene
def addrbook(): launch(0, 8, 4_000_000); shot('addrbook')
@scene
def converter(): launch(0, 9, 4_000_000); shot('converter')
@scene
def tasks(): launch(0, 10, 4_000_000); shot('tasks')
@scene
def piano(): launch(0, 11, 4_000_000); shot('piano')
@scene
def clock(): launch(0, 12, 4_000_000); shot('clock')
@scene
def hwtest(): launch(1, 12, 4_000_000); shot('hwtest')
@scene
def hwchips(): launch(1, 12, 4_000_000); key(ord('5')); idle(20); shot('hwchips')
@scene
def breakout(): launch(3, 10, 2_000_000); key(ord(' ')); idle(12); shot('breakout')
@scene
def maze(): launch(3, 11, 2_000_000); idle(8); shot('maze')
@scene
def table(): launch(4, 7, 4_000_000); shot('table')
@scene
def reversi(): launch(5, 1, 4_000_000); shot('reversi')
@scene
def connect4(): launch(5, 2, 4_000_000); shot('connect4')
@scene
def n2048(): launch(5, 3, 4_000_000); [ (key(c), idle(2)) for c in (0x15, 0x0A, 0x08, 0x0A, 0x15, 0x0B)]; shot('n2048')
@scene
def memory(): launch(5, 4, 4_000_000); shot('memory')
@scene
def sudoku(): launch(5, 5, 4_000_000); shot('sudoku')
@scene
def sokoban(): launch(5, 6, 4_000_000); shot('sokoban')
@scene
def hangman(): launch(5, 7, 4_000_000); [ (key(ord(c)), idle(1)) for c in 'EAR']; shot('hangman')
@scene
def mahjong(): launch(5, 8, 4_000_000); shot('mahjong')
@scene
def musicinfo(): launch(4, 2, 8_000_000); key(ord('I')); idle(3); shot('musicinfo')

for name in sys.argv[1:]:
    SC[name]()
