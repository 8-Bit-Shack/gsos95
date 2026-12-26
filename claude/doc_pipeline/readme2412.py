import re
B='/home/claude/out2412/'
for p in ['README.md','docs/Manual.md','docs/Handbuch.md']:
    t=open(B+p).read()
    t=re.sub(r'GSOS95_User_Manual_Build_v2\.[0-9.]+?(?=\.pdf|\.docx)','GSOS95_User_Manual_Build_v2.4.12',t)
    t=re.sub(r'GSOS95_v2[0-9]{3}_System\.hdv','GSOS95_v2412_System.hdv',t)
    open(B+p,'w').write(t)
p=B+'README.md'; t=open(p).read()
def rep(a,b):
    global t
    assert a in t, a[:80]; t=t.replace(a,b,1)
rep('| 🪟 **Real Win95 desktop** | Start menu with cascading submenus, taskbar buttons, minimize/maximize/close, Apple-Tab window switching, context menus, desktop shortcuts |',
'| 🪟 **Real Win95 desktop** | Start menu with cascading submenus and program icons, taskbar buttons, minimize/maximize/close, Apple-Tab bar with all open windows, context menus, desktop shortcuts, free icon placement, a desktop menu |\n| ✨ **Win95 look (new in 2.4)** | Gradient title bars with program icons, window shadows, docking at the screen edges, an hourglass while busy, tooltips, a Tip of the day, hide-the-taskbar, Autostart folder; background windows (Task Manager, MOD Player, Clock) keep refreshing |\n| 🧠 **Brain games (new in 2.4.12)** | Chess, Reversi, Connect Four, 2048, Memory, Sudoku, Sokoban, Hangman and Mahjong in their own Start menu group, best scores saved |')
rep('Icon and detail views, folder tree, sorting, six resizable windows, drag & drop,','Icon and detail views, folder tree, toolbar buttons with tooltips, sorting, six resizable windows, drag & drop with outline and drop targets,')
m=re.search(r'\| 🧰 \*\*System tools\*\* \|[^\n]*\|',t); s=m.group(0)
t=t.replace(s, s[:-2]+'; since 2.4.9 quick or thorough defragmenting with time left, DOS 3.3 disks and subdirectories; Hex viewer, Copy disk and a **Hardware test** (test patterns, memory, input, drive, ROM and chips) |')
m=re.search(r'\| 🃏 \*\*Games\*\* \|[^\n]*\|',t); s=m.group(0)
t=t.replace(s, s[:-2]+'; plus **Snake**, **Tetris**, **Breakout** and **Maze**, with sounds and best scores |')
m=re.search(r'\| 📝 \*\*Accessories\*\* \|[^\n]*\|',t); s=m.group(0)
t=t.replace(s, s[:-2]+'; Stopwatch and timer, World time, Address book (writes e-mails), Converter, Tasks, Piano, Clock and a Table with column sums |')
rep('and FastTracker 2 (`.XM`) modules, with pattern view, spectrum and a mini player','and FastTracker 2 (`.XM`) modules, with pattern view, spectrum and a mini player; since 2.4.12 the MOD Player streams all large samples (check box Stream, key I shows how a tune is played)')
g='''### New in Build 2.4.x (English interface)

| | | |
|:---:|:---:|:---:|
| <img src="docs/screenshots/en/start_brain.png" width="280"><br>**The new group Brain games** | <img src="docs/screenshots/en/reversi.png" width="280"><br>**Reversi** | <img src="docs/screenshots/en/sudoku.png" width="280"><br>**Sudoku** |
| <img src="docs/screenshots/en/mahjong.png" width="280"><br>**Mahjong** | <img src="docs/screenshots/en/n2048.png" width="280"><br>**2048** | <img src="docs/screenshots/en/breakout.png" width="280"><br>**Breakout** |
| <img src="docs/screenshots/en/tetris.png" width="280"><br>**Tetris** | <img src="docs/screenshots/en/worldtime.png" width="280"><br>**World time** | <img src="docs/screenshots/en/hwtest.png" width="280"><br>**Hardware test** |
| <img src="docs/screenshots/en/apptab.png" width="280"><br>**Apple-Tab: all open windows** | <img src="docs/screenshots/en/explorer.png" width="280"><br>**Explorer with toolbar and window shadow** | <img src="docs/screenshots/en/taskmgr_load.png" width="280"><br>**Task Manager with load history** |
| <img src="docs/screenshots/en/defrag.png" width="280"><br>**Disk Defragmenter: quick or thorough** | <img src="docs/screenshots/en/piano.png" width="280"><br>**Piano** | <img src="docs/screenshots/en/maze.png" width="280"><br>**Maze** |

'''
rep('### New in Build 2.2.x (English interface)', g+'### New in Build 2.2.x (English interface)')
t=t.replace('**Disk Defragmenter packing the disk**','**Disk Defragmenter**')
open(p,'w').write(t); print('ok')
