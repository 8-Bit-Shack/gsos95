# Text edits for Build 2.4.11 and 2.4.12 (applied to manual_v2410.md)
p='/home/claude/gs95render/manual.md'; t=open(p).read()
def rep(a,b,cnt=1):
    global t
    assert a in t, a[:70]
    t=t.replace(a,b,cnt)
def after(a,b): rep(a,a+b)
S='/home/claude/shots2412/'
t=t.replace('Build v2.4.10','Build v2.4.12')
for n in ['start_tools','start_systools','start_games','start_extras','music']:
    t=t.replace('/home/claude/shots2410/%s.png'%n, S+n+'.png')
rep('and nine games from Solitaire to Chess.','and 21 games from Solitaire and Chess to Tetris, Sudoku and Mahjong.')
# Start menu
rep('| Programs > | The groups Tools, System Tools, Internet, Games and Extras,','| Programs > | The groups Tools, System Tools, Internet, Games, Extras and Brain games,')
rep('| Tools | Calculator, CD Player, Paint, Notepad, Sticky Note, Calendar & Alarm, Stopwatch |','| Tools | Calculator, CD Player, Paint, Notepad, Sticky Note, Calendar & Alarm, Stopwatch, World time, Address book, Converter, Tasks, Piano, Clock |')
rep('Task Manager, Hex viewer, Copy disk |','Task Manager, Hex viewer, Copy disk, Hardware test |')
rep('| Games | Minesweeper, Solitaire, FreeCell, Hearts, Pinball, Spider Solitaire, Ski Run, Battleships, Chess, Snake, Tetris |','| Games | Minesweeper, Solitaire, FreeCell, Hearts, Pinball, Spider Solitaire, Ski Run, Battleships, Snake, Tetris, Breakout, Maze |')
rep('| Extras | Self test, Log viewer, Music (MOD), Magnifier, Character map, Themes, CoGS card |','| Extras | Self test, Log viewer, Music (MOD), Magnifier, Character map, Themes, CoGS card, Table |\n| Brain games | Chess, Reversi, Connect Four, 2048, Memory, Sudoku, Sokoban, Hangman, Mahjong (since Build 2.4.12) |')
after('You can add up to 12 programs to **Programs**. To add one, Option-click its icon and choose **Add to Start menu**. Choose it again to remove the program.',
 ' A group holds at most 13 entries, so it always fits on the screen.')
rep('*Figure 0: The Start menu with Programs > Tools open.*','*Figure 0: The Start menu with Programs > Tools open, now with thirteen programs.*')
rep('*Figure 0: Programs > System Tools, now with the Hex viewer and Copy disk.*','*Figure 0: Programs > System Tools, now ending with the Hardware test.*')
# Volumes with same name
after('Since Build 2.4.10 My Computer lists such a volume only once and shows a hint once per session.',
 ' Since Build 2.4.12 GS/OS95 offers to rename the second volume (its name plus ".2", ProDOS volumes only) and restarts afterwards; answer No to keep both names.')
# Paint
after('Paint draws Super Hi-Res pictures with 16 colours. Choose a tool on the left and a colour at the bottom.',
 ' Since Build 2.4.12 the Paint window fills the whole screen (drawing area 284 × 144) and cannot be moved.')
# CD player
after('The sound comes from the drive\'s headphone jack or audio outputs.',
 ' If the track-name server does not answer, GS/OS95 tries a second server once (since Build 2.4.12).')
# Task manager + hardware test
rep('<img src="/home/claude/shots2410/taskmgr.png" />\n\n*Figure 0: The Task Manager.*',
 'Since Build 2.4.12 the Task Manager, the MOD Player, the Clock and World time keep refreshing while another window is in front (in turn, one window per second).\n\n<img src="/home/claude/shots2410/taskmgr_load.png" />\n\n*Figure 0: The Task Manager with four open windows and the load history: the peaks come from starting programs, the plateau from Tetris.*\n\n'
 '### Hardware test\n\n**System Tools > Hardware test** (since Build 2.4.12) checks the machine. Press a number to choose a test, Esc goes back.\n\n'
 '| Key | Test |\n| --- | --- |\n| 1 Screen | Full-screen test patterns: colour bars, grid, solid colours, greyscale and border colours; a key shows the next one |\n'
 '| 2 Memory | Tests every free 64 KB bank with the patterns $55AA, $AA55 and an address pattern, then frees everything; shows total and free memory |\n'
 '| 3 Input | Key codes with the modifier keys (S C L K O A), mouse, joystick and its buttons |\n'
 '| 4 Drive | Reads every block of a drive (+ / − choose it, Return starts), counts read errors and shows the speed in KB/s. Nothing is written |\n'
 '| 5 Chips and ROM | ROM version (01 or 3) with a checksum, measured speed in fast and slow mode, frames per second (50 or 60), the video chip\'s line counter, the clock, a test of the 64 KB sound RAM (K, only without music), a scale through the sound chip (T) and a speaker test (B) |\n\n'
 '<img src="'+S+'hwtest.png" />\n\n*Figure 0: The Hardware test menu.*\n\n<img src="'+S+'hwchips.png" />\n\n*Figure 0: Hardware test, page 5 "Chips and ROM" (in the test emulator, which has no sound RAM).*')
# Games chapter
rep('All games are in **Start > Programs > Games**.','The action and card games are in **Start > Programs > Games**; since Build 2.4.12 the thinking games are in their own group **Brain games**. Since Build 2.4.11 most games play sounds (Minesweeper, Solitaire, FreeCell, Hearts, Spider, Chess, Snake, Tetris, Pinball, Ski Run and the new games); the sound switch in the settings applies to them too.')
rep('*Figure 0: The Games group in the Start menu, now with Snake and Tetris; every game has its own icon.*','*Figure 0: The Games group in the Start menu, now with Breakout and Maze; every game has its own icon.*')
rep('**Start > Programs > Games > Chess.**','**Start > Programs > Brain games > Chess.**')
after('Threefold repetition and 50 moves without a pawn move or capture end in a draw.',' Since Build 2.4.11 a red frame marks a king in check.')
# Snake/Tetris -> best scores + new action games
after('every 10 rows the level goes up.','\n\nSince Build 2.4.12 GS/OS95 keeps the **best scores** of Snake, Tetris, 2048, Memory, Pinball and Breakout in \\*:System:GSOS95.HSC.')
rep('<img src="/home/claude/shots2410/tetris.png" />\n\n*Figure 0: Tetris.*',
 '<img src="/home/claude/shots2410/tetris.png" />\n\n*Figure 0: Tetris.*\n\n'
 '### Breakout and Maze\n\n**Breakout** (Games, Build 2.4.12): move the paddle with the mouse or the arrows, Space launches the ball. Four wall patterns take turns: full, checkerboard, pyramid and columns.\n\n'
 '**Maze** (Games, Build 2.4.12): eat all the dots in the maze while two chasers hunt you; the arrows steer. You have three lives, and every round gets a little faster.\n\n'
 '<img src="'+S+'breakout.png" />\n\n*Figure 0: Breakout.*\n\n<img src="'+S+'maze.png" />\n\n*Figure 0: Maze.*\n\n'
 '### Brain games\n\nThe group **Start > Programs > Brain games** (Build 2.4.12) holds Chess and eight more thinking games.\n\n<img src="'+S+'start_brain.png" />\n\n*Figure 0: The Brain games group.*\n\n'
 '| Game | How to play |\n| --- | --- |\n'
 '| Reversi | Click a square to place a disc and turn the opponent\'s discs. N starts a new game, 2 switches to two players at one IIgs |\n'
 '| Connect Four | You are red: click a column. The computer looks two moves ahead and sees double threats. N new game, 2 two players |\n'
 '| 2048 | The arrow keys slide all tiles; equal tiles merge. N new game |\n'
 '| Memory | Turn two cards at a time and find the pairs with as few tries as possible |\n'
 '| Sudoku | Six puzzles, shuffled each time. 1–9 sets a digit, 0 clears it; wrong digits turn red. N new puzzle |\n'
 '| Sokoban | Push all boxes onto the marked squares in five levels. Arrows move, U takes a move back, R restarts, N/P next and previous level |\n'
 '| Hangman | Type letters to find the word (20 words per language); seven mistakes and the game is lost. Return starts a new word |\n'
 '| Mahjong | 84 tiles: remove free pairs of equal tiles. H shows a pair, M shuffles the rest, N deals anew. Not every deal can be solved |\n\n'
 '<img src="'+S+'reversi.png" />\n\n*Figure 0: Reversi.*\n\n<img src="'+S+'connect4.png" />\n\n*Figure 0: Connect Four.*\n\n'
 '<img src="'+S+'n2048.png" />\n\n*Figure 0: 2048.*\n\n<img src="'+S+'sudoku.png" />\n\n*Figure 0: Sudoku.*\n\n'
 '<img src="'+S+'sokoban.png" />\n\n*Figure 0: Sokoban.*\n\n<img src="'+S+'mahjong.png" />\n\n*Figure 0: Mahjong.*')
# Music
rep('*Figure 0: Music with the level bars and the playlist.*',
 '*Figure 0: The MOD Player with the level bars and the Stream check box.*\n\n'
 '**Since Build 2.4.11 and 2.4.12:**\n\n'
 '- The crash "Unclaimed Sound Interrupt 08FF" with large tunes on real hardware is fixed.\n'
 '- All large samples are streamed (four to eight channels at a time at most), which sounds better than shrinking them. The check box **Stream** right of − and + (or key **T**) switches streaming off and on; it takes effect with the next tune. The player checks on opening whether streaming works on this machine.\n'
 '- Key **I** shows a balloon with how the tune is played ("n reduced, n streamed, n split" or "Fits into the sound RAM unchanged") and the reason when samples had to be reduced.\n'
 '- The file list is sorted alphabetically, folders first. The marks V (reduced) and S (streamed) follow the file name.')
# Small programs
rep('Since Build 2.4.9 GS/OS95 has five small programs more. Since Build 2.4.10 each sits in its Start menu group with an icon of its own:',
 'Since Build 2.4.9 GS/OS95 has grown many small programs. Each sits in its Start menu group with an icon of its own:')
rep('| Snake, Tetris | Games | See chapter 7 |',
 '| World time | Tools | The time in eight cities from Los Angeles to Sydney; + and − set your own zone, which is remembered |\n'
 '| Address book | Tools | Up to 48 entries in \\*:System:ADRESSEN.DAT. N new, Return edit (Return moves to the next field, Esc finishes), Del delete, M writes an e-mail to the selected entry |\n'
 '| Converter | Tools | Type a number (digits, point, minus; C clears) and see it converted at once: kilometres and miles, metres and feet, centimetres and inches, kilograms and pounds, litres and US gallons, °C and °F |\n'
 '| Tasks | Tools | A to-do list with 10 entries in \\*:System:AUFGABEN.DAT. N new, Return edit, Space ticks off, Del removes finished tasks |\n'
 '| Piano | Tools | One octave on the sound chip: keys A–K and W E T Z U, or click the keys |\n'
 '| Clock | Tools | An analogue clock with hands |\n'
 '| Snake, Tetris, Breakout, Maze | Games | See chapter 7 |\n'
 '| Table | Extras | Four columns and twelve rows with a sum per column, saved in \\*:System:TABELLE.DAT. Arrows move, typing or Return writes, Del clears |')
rep('<img src="/home/claude/shots2410/swatch.png" />\n\n*Figure 0: The Stopwatch.*',
 '<img src="/home/claude/shots2410/swatch.png" />\n\n*Figure 0: The Stopwatch.*\n\n'
 '<img src="'+S+'worldtime.png" />\n\n*Figure 0: World time.*\n\n<img src="'+S+'addrbook.png" />\n\n*Figure 0: The Address book.*\n\n'
 '<img src="'+S+'piano.png" />\n\n*Figure 0: The Piano.*\n\n<img src="'+S+'clock.png" />\n\n*Figure 0: The Clock.*\n\n<img src="'+S+'table.png" />\n\n*Figure 0: The Table with a sum per column.*')
# Screen saver
rep('It changes between a star field, Mystify-style moving lines and a 3D maze;','It changes between a star field, Mystify-style moving lines, a 3D maze and, since Build 2.4.12, character rain, fireworks and snowfall;')
# Files
rep('| \\*:System:GSOS95.SCHACH | Saved chess game |\n| \\*:EMPFANGEN','| \\*:System:GSOS95.SCHACH | Saved chess game |\n| \\*:System:GSOS95.HSC | Best scores of the games, World time zone |\n| \\*:System:ADRESSEN.DAT, AUFGABEN.DAT, TABELLE.DAT | Address book, Tasks, Table |\n| \\*:EMPFANGEN')
# Keys
after('| Tetris | Arrows / Space / P | Move and rotate / drop / pause |',
 '\n| MOD Player | I / T | How the tune is played / streaming on or off |\n| 2048 | Arrows / N | Slide / new game |\n| Sokoban | Arrows / U / R | Move / undo / restart level |\n| Mahjong | H / M / N | Hint / shuffle / new deal |')
# Fun fact
rep('has grown to about 1.3 MB in thirteen code segments.','has grown to about 1.4 MB in fourteen code segments.')
# Story
after('| Build 2.4.10 | Defragmenting moves subdirectories and restarts afterwards, Tetris, new programs in the Start menu groups, MOD Player with shared samples, volumes with the same name listed once, Task Manager load history |',
 '\n| Build 2.4.11 | No more sound-interrupt crash with large tunes, sounds in the games, red frame for the king in check |\n'
 '| Build 2.4.12 | Fourteenth code bank; group Brain games; Reversi, Connect Four, 2048, Memory, Sudoku, Sokoban, Hangman, Mahjong, Breakout, Maze; World time, Address book, Converter, Tasks, Piano, Clock, Table, Hardware test; best scores; three new screen savers; MOD Player streams all large samples; background windows stay alive |')
open(p,'w').write(t); print('ok')
