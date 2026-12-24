P = '/home/claude/gs95render/manual.md'
s = open(P).read()
def rep(a, b, cnt=1):
    global s
    assert a in s, 'MISSING: ' + a[:90]
    s = s.replace(a, b, cnt)

s = s.replace('Build v2.4.9', 'Build v2.4.10').replace('/home/claude/shots249/', '/home/claude/shots2410/')
s = s.replace('GSOS95_v2409_System.hdv', 'GSOS95_v2410_System.hdv')

rep('| Tools | Calculator, CD Player, Paint, Notepad, Sticky Note, Appointments & Alarm |',
    '| Tools | Calculator, CD Player, Paint, Notepad, Sticky Note, Calendar & Alarm, Stopwatch |')
rep('| System Tools | MS-DOS, ProDOS, System Monitor, Drives, ScanDisk, Disk Defragmenter, Device Manager, Find, Back up drive, Task Manager |',
    '| System Tools | MS-DOS, ProDOS, System Monitor, Drives, ScanDisk, Disk Defragmenter, Device Manager, Find, Back up drive, Task Manager, Hex viewer, Copy disk |')
rep('| Internet | Internet, Terminal, E-Mail, Newsgroups, Software Archive, News, Weather, Web Server, Chat, Network Places, GS Messenger |',
    '| Internet | Internet, Terminal, E-Mail, Newsgroups, Software Archive, News, Weather, Web Server, Chat, Network Places, GS Messenger, CoGS Web |')
rep('| Games | Minesweeper, Solitaire, FreeCell, Hearts, Pinball, Spider Solitaire, Ski Run, Battleships, Chess |',
    '| Games | Minesweeper, Solitaire, FreeCell, Hearts, Pinball, Spider Solitaire, Ski Run, Battleships, Chess, Snake, Tetris |')
rep('| Extras | Self test, Log viewer, Music (MOD), Magnifier, Character map, Themes |',
    '| Extras | Self test, Log viewer, Music (MOD), Magnifier, Character map, Themes, CoGS card |')

# More programs -> small programs in the groups
a = s.index('### More programs'); b = s.index('### Magnifier')
s = s[:a] + '''### Small programs

Since Build 2.4.9 GS/OS95 has five small programs more. Since Build 2.4.10 each sits in its Start menu group with an icon of its own:

| Program | Where | What it does |
| --- | --- | --- |
| Stopwatch | Tools | A stopwatch with Start, Stop and Reset; M switches to a countdown timer (+ / - set the minutes) that rings when the time is up. Both keep running in the background and with the window closed |
| Hex viewer | System Tools | Shows the selected file, or one dragged onto the window, in hex and ASCII; D shows the blocks of a drive. Arrows page, A/E jump to start and end |
| Copy disk | System Tools | Copies a floppy to another one, also with a single drive (insert source and target in turn) |
| Snake, Tetris | Games | See chapter 7 |
| CoGS card | Extras | Temperature, supply voltage, uptime, serial number and the last TLS session of a CoGS card, depending on its firmware |

<img src="/home/claude/shots2410/hexv.png" />

*Figure 0: The Hex viewer showing the blocks of a drive.*

<img src="/home/claude/shots2410/swatch.png" />

*Figure 0: The Stopwatch.*

''' + s[b:]

# games: Snake + Tetris
rep('## 8. Extras', '''### Snake and Tetris

**Snake** (Games): eat, grow and do not bite yourself. The arrows steer, Space starts and pauses.

**Tetris** (Games, Build 2.4.10): a 10 × 18 field with the seven classic pieces. The arrows move and rotate, Space drops, P pauses. Clearing 1, 2, 3 or 4 rows gives 40, 100, 300 or 1200 points times the level; every 10 rows the level goes up.

<img src="/home/claude/shots2410/tetris.png" />

*Figure 0: Tetris.*

## 8. Extras''')

# defrag 2.4.10
rep('Before that, since Build 2.2.2, it packed the disk this way:',
    'Since Build 2.4.10 it also moves the blocks of subdirectories, so a thorough run (and every floppy) really ends without gaps; for a DOS 3.3 disk the map shows the true allocation as soon as the question appears. After a run that moved anything, GS/OS95 shows a message and **restarts** after a key press, because GS/OS keeps blocks it has read in memory and would otherwise look for folders at their old place; after rearranging a DOS 3.3 disk, eject and reinsert it. Before that, since Build 2.2.2, it packed the disk this way:')
rep('- The Disk Defragmenter does not move folders or extended files, and DOS 3.3 disks are not safe against a power cut while they are written back.',
    '- The Disk Defragmenter does not move extended files (files with a resource fork) block by block, and DOS 3.3 disks are not safe against a power cut while they are written back.')

# music 2.4.10
rep('### Music since Build 2.2.8\n', '''### Music since Build 2.2.8

Since Build 2.4.10 the window is called **MOD Player** and carries a note icon. Samples just above a power of two are spread over two sound-chip tables and long loops are slightly compressed, so tunes like MEGAMIX90II (42 KB) fit into the sound RAM unchanged instead of being halved or streamed.
''')
# task manager
rep('**Ctrl-Apple-Delete** or System Tools > Task Manager lists the open windows, free memory and the window count.',
    '**Ctrl-Apple-Delete** or System Tools > Task Manager lists the open windows, free memory and the window count, and since Build 2.4.10 a load history of the last 44 seconds.')
# volumes with same name
rep('### Recycle Bin\n', '''### Volumes with the same name

GS/OS reaches a volume by its name, so when two volumes share a name (two disk images called MODULES, or one disk seen through two drivers), only the first can be used. Since Build 2.4.10 My Computer lists such a volume only once and shows a hint once per session.

### Recycle Bin
''')
# keys
rep('| Snake | Arrows / Space | Steer / start or pause |', '| Snake | Arrows / Space | Steer / start or pause |\n| Tetris | Arrows / Space / P | Move and rotate / drop / pause |')
# story
rep('| Build 2.4.9 | Quick or thorough defragmenting of hard disks with time left, DOS 3.3 disks, More programs (Hex viewer, Copy disk, Stopwatch, Snake, CoGS details), window shadows, pointers, desktop minis, docking windows |',
    '| Build 2.4.9 | Quick or thorough defragmenting of hard disks with time left, DOS 3.3 disks, Hex viewer, Copy disk, Stopwatch, Snake, CoGS card details, window shadows, pointers, desktop minis, docking windows |\n'
    '| Build 2.4.10 | Defragmenting moves subdirectories and restarts afterwards, Tetris, new programs in the Start menu groups, MOD Player with shared samples, volumes with the same name listed once, Task Manager load history |')
open(P, 'w').write(s)
print('ok')
