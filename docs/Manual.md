# GS/OS95 – User Manual

*Version 2.18 · Build 2.4.12 · Created by Marc Golombeck · License: GPLv3*
*Deutsche Fassung: [Handbuch.md](Handbuch.md) · Printable manual with pictures: [GSOS95_User_Manual_Build_v2.4.12.pdf](GSOS95_User_Manual_Build_v2.4.12.pdf)*

GS/OS95 is a Windows 95 style desktop for the Apple IIgs. It replaces the GS/OS Finder and brings a
Start menu, taskbar, Explorer, Recycle Bin, a web browser, a terminal and a handful of small programs.

![Boot screen](screenshots/boot.png)

> The screenshots show the English user interface. Switch the language in Settings (the "Deutsch"/"English" icon).

> **New in this release**
> - **2.4.12:** **New programs:** Reversi and Connect Four (against the computer or two players, key 2), 2048, Memory, Sudoku, Breakout, converter, address book, world time. Start > Programs has a sixth group **Brain games**. **Best scores** for Snake, Tetris, 2048, Memory, Pinball and Breakout are saved. **MOD Player:** key I shows how the tune is played (reduced, streamed, split), key T switches streaming. **Paint:** the window stays put (moved, the program hung). **CD titles:** if the server does not answer, a second one is tried once. Sounds in Solitaire, Hearts and the new games too. **More programs:** Sokoban (five levels, U takes a move back) and Hangman under Brain games; Tasks (a list to tick off), Piano (one octave, keys A–K and W E T Z U or the mouse) and Clock (hands) under Tools. **Address book:** M writes an e-mail to the selected entry. **MOD Player:** check box “Stream” right of − and +. **Volumes with the same name:** GS/OS95 offers to rename the second one (name + “.2”, ProDOS only; restart afterwards). Fixed: “Reply” to an e-mail showed garbage when the editor was not open yet. **Third round:** Maze (Games; eat all dots, two chasers, three lives), Mahjong (Brain games; 84 tiles, H shows a pair, M shuffles the rest) and Table (Extras; four columns, twelve rows, a sum per column, saved). GS/OS95 uses one more memory bank (64 KB) for this. **Breakout:** four wall patterns in turn (full, checkerboard, pyramid, columns). **Address book:** 48 entries instead of 24. **Hardware test** (System programs): 1 full-screen test patterns (colour bars, grid, solid colours), 2 memory test over all free banks, 3 input (key code, mouse, joystick), 4 drive (reads every block, counts read errors, writes nothing). **Three new screen savers:** character rain, fireworks, snowfall (they take turns with the four existing ones). **MOD Player:** file list in alphabetical order (folders first); all large samples are streamed again (four to eight channels at a time at most) - that sounds better than shrinking them; the V/S marks now follow the file name. **Connect Four** looks two moves ahead and no longer falls for double threats. Maze and Sokoban rebuild the window on every step (on the real system only part of it remained otherwise). **Hardware test, key 5 “Chips and ROM”:** ROM version (01 or 3) with a sum over the whole ROM, measured processor speed, the video chip's line counter, the running clock, a test of the sound RAM (key K, only without music) and the figure the MOD Player uses to limit streaming. More checks in the hardware test: speed in slow mode too (does the machine switch to 1 MHz?), frames per second (50 or 60), modifier keys on the input page (S C L K O A), border colours among the test patterns, drive read speed in KB/s. **Background windows stay alive:** Task Manager, MOD Player, Clock and World time keep refreshing while another window is in front (in turn, one per second). Hardware test also: greyscale pattern, memory test with an address pattern and a total/free line, a scale through the sound chip (T) and a speaker test (B). Fixed: self-refreshing windows painted their edges over the open Start menu; the yellow balloon was half covered by a redrawn window; the first tune after start-up was sometimes played shrunk instead of streamed. The yellow balloon now stays steadily on top of the windows (it is drawn along with every redraw). The MOD Player checks on opening whether streaming is possible.
> - **2.4.11:** **Music:** the crash "Unclaimed Sound Interrupt 08FF" while playing large tunes (streamed samples, real hardware) is fixed – a late sound-chip interrupt was passed on to the system instead of being handled. Very large tunes: on loading the player measures how much this machine can stream and reduces the rest – a tune with 16 streamed samples otherwise froze the machine. **Battleships:** with sound on the computer kept firing forever – fixed. **Chess:** red frame around the king in check. **Sounds in the games** (Minesweeper, Solitaire, FreeCell, Spider, Chess, Snake, Tetris, Pinball, downhill); the sound switch in the settings applies here too.
> - **2.4.10:** The **defragmenter** now also moves the blocks of **subdirectories** – "thorough" (and every floppy) really ends without gaps. For **DOS 3.3 disks** the map shows the true allocation as soon as the question appears. New game: **Tetris** (arrows move and rotate, Space drops, P pauses). The menu item "More programs" is gone: the new programs sit in the submenus with icons of their own – Stopwatch under Tools, Hex viewer and Copy disk under System programs, Snake and Tetris under Games, CoGS card under Extras. After a run that moved anything GS/OS95 **restarts** (message, key) – GS/OS caches blocks it has read and would otherwise look for folders at their old place; after rearranging a DOS 3.3 disk please reinsert it. **Music:** samples just above a power of two are spread over two sound-chip tables, long loops slightly compressed – tunes like MEGAMIX90II (42 KB) now fit into the sound RAM unchanged and are no longer halved (dull) or streamed. The window is now called **MOD Player** and carries a note icon. **Volumes sharing a name** (two images with the same name, or one disk seen through two drivers) are listed once only, with a hint – GS/OS reaches only the first by name anyway. **Task Manager:** load history (44 seconds). **Stopwatch/timer** keep running in the background and with the window closed. In the **editor** narrow characters sit centred in their cell. The opened drive keeps its icon in the folder tree. The scroll bar of the CoGS page view can be dragged; leftovers of the hourglass and the pointer (right edge, over GS/OS alerts) are fixed.
> - **2.4.9:** **Defragmenter:** on hard disks it asks, after "N", **Q = quick / T = thorough**. Thorough compacts everything without gaps (files over 128 KB too) and may take hours; both show an estimated **time left** for the current step at the right of the status line. **DOS 3.3 disks** (140 KB) can now be defragmented as well – the disk is rearranged in memory, verified and written back; an interruption while writing back can damage it, so back it up first. **New programs** under Start > Programs > Extras > **More programs**: Hex viewer (the selected file or one dragged onto the window, D for the blocks of a drive), Copy disk (also with one drive), Stopwatch and timer, Snake, CoGS card: details (temperature, supply, uptime, serial, last TLS session – depending on firmware). **Looks** in the desktop menu (Option-click on the free desktop): window shadows, three mouse pointers, desktop minis (date, time, free memory, music). An Explorer window released at the left or right screen edge fills that half of the screen; the maximize button restores the old position.
> - **2.4.8:** **Defragmenting now really compacts** (floppies up to 800K): gaps are closed from the front by moving the file behind them forward block by block – even when there is no contiguous free space anywhere. Files still in pieces afterwards are joined using the free area at the end. The result: everything in one row, free space at the end. The map shows the true state of every cell (free, partly used, used) while it runs. Esc stops at any time; the disk is consistent after every single write. ScanDisk: a second Start redraws the window cleanly; legend for the light grey cells ("not on disk" – the disk is smaller than the map). Mini player: the volume slider can be clicked and dragged. Chess: the computer's last move blinks as a yellow frame for a few seconds, then disappears. Own picture for the full recycle bin, fade-out on shutdown, "Cascade windows" in the desktop menu.
> - **2.4.7:** Clicking an icon and dragging it right away drags it – a double-click now counts on release without movement. **Option-click on the free desktop** opens a menu: tidy up icons (also brings Readme back), date and time, themes, Readme. The music playlist survives a restart. A drive can also be dragged from the My Computer window onto the Recycle Bin to eject it. **Autostart:** if the root of the boot volume has a folder `AUTOSTART`, GS/OS95 opens the first text document in it in the editor and plays the first piece of music after start. ScanDisk and Defragmenter on floppies: a failed first read was counted as a fault of the disk (0 folders, many "lost" blocks). Reads are now tried up to three times; if that fails too, "Cannot read the disk" with the error number is shown. After a repair the bar is full, and without changes the text is "No errors left, nothing changed".
> - **2.4.6:** Fixes. **Readme** has a window of its own in the system font again, now with a scroll bar (arrow keys, space = one page); the text file `README` stays on the disk. The boot screen shows the right build number again. Music window: no grey bar to the right of the frame any more. Chess: the line of captured pieces stays inside the window (several pawns are written as a number, "3P"). ScanDisk/Defragmenter: reads are tried three times; if a ProDOS volume cannot be read, the error number is shown.
> - **2.4.5:** Desktop: icons can be moved freely (drag to an empty spot; the places are saved). The Recycle Bin shows paper as soon as something is in it. **Readme** shows version, creator, licence and credits (since 2.4.6 in a window of its own; the same text is in the file `README` in the root of the boot volume). Music: playlist across folders – press **L** in the music window or drop pieces from the Explorer on it (up to 16); "List 2/5" appears next to the volume, a click on it clears the list; at the end of a piece the list continues. A balloon reports when the network connects or disconnects. Designs > **Hide taskbar**: the taskbar disappears when the mouse leaves it and returns at the bottom edge. Accessory windows have the dithered title gradient.
> - **2.4.4:** Tip of the day is on by default (switch it off with the box in the window or Designs > Tips). Fixed: when Start was clicked while its yellow label was showing, a column of the background stayed visible under the menu. New: a small program icon in every title bar and in the taskbar buttons. Explorer: three buttons in the menu row (change view, delete, properties) with tooltips; the menus open with Option + the underlined letter (F, E, V, H); the status line shows the size of the selected files. Apple-Tab: while the Apple key is held, a bar with all windows is shown, every further Tab selects the next one, releasing brings it to the front. Frames travel on maximise and restore. Music: playing time next to the position; when the Jukebox moves on while another window is in front, a balloon over the tray names the piece; the small player over the note has a volume slider. Drag and drop: the outline of an icon follows the mouse and the target under it (folder, drive, Recycle Bin) gets a frame; Option on release copies instead of moving; a file dropped on a program window is opened there (editor: as text, music: plays); a file dropped on the free desktop becomes a shortcut; resting on a taskbar button while dragging brings its window to the front. The icons on the desktop can be dragged too: a shortcut on the Recycle Bin removes it, a drive on the Recycle Bin ejects it, Readme on the Recycle Bin takes it off the desktop until the next start. GS/OS95 now needs 64 KB more memory (one more program part).
> - **2.4.2:** More comfort. Explorer: when the pointer rests on a truncated file name, a yellow label shows the full name; a letter key jumps to the next entry starting with it; from an empty spot you can drag a frame around several icons. Program windows reopen where they last stood (until restart). Music: thin progress line under the display, a click on it seeks; the bar spectrum no longer flickers. Scroll bar tracks are dithered everywhere. New: **Tip of the day** - switch on "Tips" in Designs and a tip appears after every start (off by default).
> - **2.4.1:** Fixed: when the hourglass disappeared, a patch of dots of the old background sometimes stayed in the window. Music modules (.MOD, .S3M, .XM, MOD.name) have their own icon with blue notes in the Explorer. Music: the mode "All" is now called **Jukebox** - mark a folder and choose Play, and in this mode (or Shuffle) the whole folder is played piece after piece; new fourth view **Pixels**: the spectrum as luminous dots in 49 columns with peak hold. Scroll bars keep scrolling while the mouse button is held on an arrow or in the track (Explorer, browser, music list, GS Messenger).
> - **2.4.0:** New look. Title bars have a dithered gradient (active: from the title colour to a brighter one, inactive: from dark grey to grey; follows every colour scheme). Windows open and close with travelling frames; when minimised the frame travels to the taskbar button and back again on restore. The music list has a real scroll bar with arrows, track and a draggable thumb. The default button of a dialog (OK, Yes) has a black frame and a dotted focus rectangle. In the Start menu the access letters are underlined and work as keys (P, D, A, S, H, R, U); the stripe on the left has a gradient. The taskbar button of the active window is dithered. When the pointer rests on Start, a quick-launch icon, a window button, the note, the network icon or the clock, a yellow label appears (the date over the clock, the full title over a window button). Designs has four new switches: Animation, Full drag (windows move with their contents instead of a frame - slow on an unaccelerated IIgs), Tooltips and Sounds (off, notices, all: short tones on opening, closing and messages).
> - **2.3.1:** The level bars in the music window have a dithered colour gradient from dark green to red.
> - **2.3.0:** Large songs sound clear: samples that do not fit into the sound chip's 64 KB stay in main memory at full quality and are fed to the chip piece by piece while playing (streaming, modelled on NinjaTrackerPlus). The player then shows e.g. "S4" after "Volume" – four samples are streamed. This costs CPU time; while such a song plays, the desktop's own sounds stay silent. The tick now comes from the sound chip and is even at 60 Hz too. If the chip's interrupt does not arrive, the player works as in 2.2.9 (shrunk samples, tick from the frame rate). The level bars have five colour steps. The defragmenter names cause, block and error number when it stops.
> - **2.2.9:** Music sounds cleaner. XM files play with volume envelopes, key-off and the volume-column commands; slides and arpeggios hit the right pitch. Loops are stored in the sound RAM with interpolated values (less noise), short loops no longer buzz. Oversized songs: no instrument is dropped any more – the sound chip has only 64 KB, so oversized samples are shrunk (averaged, down to 1/128); duplicate and never-played samples take no space. With a 50 Hz frame rate the tick is exact; the volume no longer jumps.
> - **2.2.8:** Music plays modules with up to 12 channels (MOD tags 10CH and 12CH, XM and S3M with more than 8 channels); the level display shows one bar per channel of the song (1–9, A, B, C). XM files no longer sound out of tune: notes outside the three MOD octaves are no longer folded by octaves (more than five octaves of range), high notes of short waveforms are in tune, and slides and vibrato are converted to XM's pitch arithmetic
> - **2.2.7:** hourglass reworked: the mouse pointer keeps moving while GS/OS95 is busy. When it is busy for more than half a second, or keeps accessing drives, the pointer becomes a rotating hourglass (blue sand) and stays one for at least a second so that nothing flickers. During ScanDisk, defragmenting and other long jobs the hourglass stays visible at the mouse position
> - **2.2.6:** hourglass: when GS/OS95 is busy for more than half a second (loading, copying, network, reading drives), a turning hourglass replaces the mouse pointer until input is taken again
> - **2.2.5:** safer ScanDisk repair: if a block cannot be read during the repair, R frees no blocks and writes no wrong block count for the file concerned; a folder that points to itself no longer makes the repair run forever
> - **2.2.4:** support for the CoGS network card (contributed by Rob Perissi): Settings > CoGS, a CoGS page in Settings > Network, network tools in the MS-DOS prompt, web pages through the card (CoGS Web), the clock is set from the card; Ctrl-N now shows the right browser tab; a web page can no longer redirect the browser to an about: command or an FTP upload
> - **2.2.3:** the mouse pointer no longer leaves debris behind when windows redraw (2.2.1 bug on GSSquared/real hardware: screen fragments, start menu drawn wrongly); an open program group in the Start menu now disappears when you click beside the menu
> - **2.2.2:** GS Messenger sends and receives files; Defragment packs the disk without gaps and its progress bar follows the real work; Control Panel > Accelerator with all settings of AppleSqueezer, ZipGS and (new) TransWarp GS
> - **2.2.1:** GS Messenger: 100-line history you can scroll back (arrow keys, scroll bar), word wrap at word boundaries, 30 smileys with a picker button, emoji from PCs/phones shown as pictures; smileys failed under GSSquared (the CPU arrived in decimal mode – GS/OS95 now clears it itself); the blinking caret no longer makes the pointer flicker
> - **2.2.0:** Messenger falls back to Uthernet II socket 0 when socket 2 does not connect (GSSquared); the browser then shares that connection
> - **2.1.99:** clicking a covered window brings it to front even when Minesweeper is on top; the pointer is only hidden for the single area being drawn over it (no flicker while music plays); Messenger shows sign-in steps and error numbers, blinking text cursor
> - **2.1.98:** New program GS Messenger: instant messages over IRC (irc.libera.chat, channel #gsos95) with contact list, status, conversation windows, smileys, nudges and "has signed in" pop-ups; music playback needs only about half the CPU time per tick

<details>
<summary><b>Earlier changes (2.1.47 to 2.1.97)</b></summary>

- **2.1.97:** S3M/XM: the volume column is no longer lost (INSIDEOUT.S3M sounded choppy before), progress bar while converting, faster conversion; chess levels Novice and Master; every program in the Start menu has its own icon; the mouse pointer no longer flickers while music plays; the Defragmenter shows its work in the map and reports "already defragmented"
- **2.1.96:** Music also plays Scream Tracker 3 (.S3M) and FastTracker 2 (.XM) modules: they are converted to a MOD while loading (up to 8 channels, 31 instruments)
- **2.1.95:** chess promotion choice, opening book and draws (repetition, 50 moves); shuffle plays each piece once; the defragmenter verifies every write; fixed: possible crash when saving/loading chess games and in the ScanDisk/Defragmenter progress bar (2.1.92-2.1.94); new checklist for real hardware
- **2.1.94:** ScanDisk reads any number of folders (before: at most 192, then false "lost blocks"), reports "not everything read" honestly and asks for a backup before every repair/defragmentation; player remembers view and volume; 1.75 KB more sound RAM; chess move list, captured pieces, save and load
- **2.1.93:** fixed a bug that could disturb ScanDisk/Defragmenter and other programs while music was playing (damaged disks); ScanDisk/Defragmenter progress bar follows the real work; spectrum in addition to the bars (key S, buttons View and +Spectrum); mini player hides the big one; grey note when nothing plays
- **2.1.92:** better MOD sound (instrument without note, denser sound RAM, all 32 oscillators), spectrum in the player (key O), live display no longer draws into covered windows, tray note always shown, chess levels and undo, 4 new colour schemes and 7 wallpapers, drive selection in ScanDisk and Defragmenter
- **2.1.91:** faster player live display, faster chess computer, compare shows only changes with context
- **2.1.90:** chess (vs. computer or over the network), compare files (context menu)
- **2.1.89:** mini player from the tray note, pause, oscilloscope (key O), screen saver "Flying Windows" following the music
- **2.1.88:** music: tick from the VBL interrupt (even tempo), sound-chip accesses locked against interrupts, volume headroom
- **2.1.87:** music sounds right (pitch, gapless loops); file list with Up/Drives, one-click folders, MOD.xxx names; self test lines; floppy icons in the tree; new network icon; Start menu group closes at once; own icons for System Tools
- **2.1.86:** Defragmenter crash fixed; music with all ProTracker effects, 6/8 channels, pattern view and a tray note; Explorer View > Two windows; net clock at startup
- **2.1.85:** Start menu: Tools and System Tools separated (groups fit on the screen), music player with file list, meters, volume and play list, Themes with wallpaper list and preview, startup check after an improper shutdown, Editor Apple-L
- **2.1.84:** New Extras group: Self test, Log viewer, Music (MOD player), Magnifier, Character map, Themes with wallpapers; Ctrl-Z in Explorer; HDMI star field and music level bars; backup prompt before ScanDisk R and defragmenting
- **2.1.83:** HDMI display with a large clock (Apple-H), screenshot as BMP (Apple-#), IIgs pictures on HDMI, ScanDisk fixes cross-linked blocks, defragmenting with resource forks and compaction, weekly backup, several files into one ShrinkIt archive, Properties with a Details tab
- **2.1.82:** ScanDisk repairs (R key), the defragmenter really joins files, HDMI slide show with the arrow keys, five sample pictures (HDMI.BILDER folder), CDs are never offered for formatting any more
- **2.1.81:** Task Manager (Ctrl-Apple-Delete), drive image backup, speed per program, Find with Apple-F and inside file contents, extended help, BMP pictures on the AppleSqueezer GS Turbo HDMI output (experimental)
- **2.1.80:** crash log, faster RAM disk backup, fast start from the RAM disk, file search, SD card images in My Computer, RAM disk backup to the SD card, 224 MB RAM disk, speed measurement, data CD double-click fixed
- **2.1.79:** AppleSqueezer RAM disk driver built in and fixed, switched on automatically when the card is found
- **2.1.78:** back up the RAM disk when shutting down and restore it at start-up
- **2.1.77:** "Measure" button, RAM disks with their own icon, AppleSqueezer SD card and images in the Device Manager, note when shutting down
- **2.1.76:** Device Manager, speed measurement (key B), shared clipboard, network updates, CD hint "switch 1 up"
- **2.1.75:** CD-ROM drives in My Computer with their own icons for data CDs and audio CDs
- **2.1.74:** "About GS/OS95" shows the current build number
- **2.1.73:** CD Player: buttons visibly press down when clicked
- **2.1.72:** CD Player: fallback play commands and an error line
- **2.1.71:** "keep" box: the chosen accelerator speed every time GS/OS95 starts
- **2.1.70:** set the AppleSqueezer and ZipGS speed while running (System Monitor, - and + buttons)
- **2.1.69:** the System Monitor detects accelerator cards (AppleSqueezer, ZipGS) with speed and DMA; the CD Player warns by itself about an accelerator without DMA
- **2.1.68:** note on the CD Player with accelerator cards without DMA (manual and built-in help)
- **2.1.67:** [Network Neighborhood](#network-neighborhood), [Battleships](#battleships) against the
  computer or a second IIgs, [shared folders](#shared-folders), **creating** ShrinkIt archives, writing disk
  images to floppies, a media player for WAV files and system sounds
- **2.1.66:** [ScanDisk](#scandisk) really checks: all folders and files, lost and cross-linked
  blocks, wrong block counts; new [Chat](#chat) program for messages between two IIgs
- **2.1.65:** own Start menu icons for all games; the blue screen and "not responding" name a
  different exception, 24-bit address and module each time; Ski Run steers with the arrow keys
  again, Esc/click pause; eighth code bank (room again)
- **2.1.64:** [JavaScript](#6-internet-web-browser) image rollovers (`onmouseover`), scrolling status
  text (`setTimeout`, `window.status`); `<marquee>`, `<blink>`, tables with borders, images beside the
  text; the [web server](#web-server) also runs over Marinetti, with a folder of your choice, visitor
  counter, guestbook and status page
- **2.1.63:** Start > Run with a text field, close a window by double-clicking the left end of its title
  bar, "fast mouse" takes effect at once, boot picture without stripes on real hardware, buttons in
  control panels work again (fixes by Rob Perissi)
- **2.1.62:** [Web server](#web-server) – the IIgs serves pages from `*:WEB` to your network
- **2.1.61:** [JavaScript](#6-internet-web-browser) in the browser (`document.write`, `alert`, `onclick`, `onsubmit` …)
- **2.1.60:** unpack ShrinkIt archives by double-click, Pinball with drop targets and extra ball
- **2.1.59:** tabs, text colours and file upload in the browser, IRC nick list, FTP over CoGS and Marinetti
- **2.1.57–2.1.58:** Spider, Ski Run, 3D maze, Sticky Note, Appointments & Alarm, scientific calculator,
  picture viewer with slide show
- **2.1.48–2.1.56:** FreeCell, Hearts, Pinball, System Monitor, ScanDisk, e-mail, newsgroups, IRC in mIRC style,
  MS-DOS `CURL`, `WIKI`, `WEATHER` and more

</details>

---

## Contents

1. [Installing and starting](#1-installing-and-starting)
2. [The desktop](#2-the-desktop)
3. [Explorer: files and folders](#3-explorer-files-and-folders)
4. [Settings](#4-settings)
5. [Setting up the network](#5-setting-up-the-network)
6. [Internet (web browser)](#6-internet-web-browser) – also [GS Messenger](#gs-messenger), [Chat](#chat), [Network Neighborhood](#network-neighborhood)
7. [Terminal, Telnet and SSH](#7-terminal-telnet-and-ssh)
8. [MS-DOS prompt](#8-ms-dos-prompt)
9. [Paint](#9-paint)
10. [More programs](#10-more-programs)
11. [Other applications](#11-other-applications)
12. [Keyboard shortcuts](#12-keyboard-shortcuts)
13. [GS/OS95 files](#13-gsos95-files)
14. [Known limits and tips](#14-known-limits-and-tips)

---

## 1. Installing and starting

**What you need**

- An Apple IIgs, or an emulator such as GSSquared, KEGS, GSplus or MAME. Development and testing used
  GSSquared with ROM 3.
- The hard disk image `GSOS95_v2412_System.hdv` (32 MB, ProDOS) from the `image/` folder.
  With a CoGS card you can also boot Rob Perissi's CoGS port of GS/OS95 straight from the card's catalog.

**Setting up**

- **Emulator:** mount the image as the boot drive (slot 7, drive 1).
- **Real IIgs:** copy the image to a BlueSCSI, CFFA3000, MicroDrive or similar card and boot from it.

Do not modify the image from outside while it is mounted in a running emulator. Doing so can damage the
file system.

**Start-up**

Right after power-on the boot screen with its progress bar appears. GS/OS loads its drivers and
extensions, then GS/OS95 takes over. The bar runs to the end and the desktop appears. Folder windows
that were open last time open again.

A short start-up chime plays after power-on. You can switch it off in Settings > Sound.

**Language:** German or English. Switch it in Settings with the "Deutsch"/"English" icon.

---

## 2. The desktop

![Start menu](screenshots/en/start_tools.png)

**Desktop icons**

- **My Computer:** all drives.
- **Recycle Bin:** deleted files, which you can restore.
- **Readme:** a short introduction.
- **Shortcuts:** up to six of your own (see below).

**Taskbar**

- **Start button:** opens the Start menu (the Tab key does too).
- **Quick-launch bar:** My Computer, Settings, Run, Minesweeper, Internet, Terminal and Show Desktop.
  Show Desktop minimizes all windows; a second click brings them back.
- **Window buttons:** one per open window. A click brings the window to the front. A click on the active
  window's button minimizes it.
- **Network icon:** blue means connected, gray means not connected. A click opens the network settings.
- **Clock:** a click opens Date/Time with a month calendar and a clock face (see section 10).

**Start menu**

| Item | Contents |
|---|---|
| Programs | Tools (Calculator, CD Player, Paint, Notepad, Sticky Note, Appointments), System Tools (MS-DOS, ProDOS, System Monitor, Drives, ScanDisk, Defragmenter, Device Manager, Find, Back up drive, Task Manager), Internet (Internet, Terminal, Software Archive, News, Weather), Games (Minesweeper, Solitaire), My Computer and your own programs |
| Documents | the last 8 files you opened |
| Accessories | all desk accessories (NDAs) in `*:System:Desk.Accs` |
| Settings | the control panel |
| Help | list of keyboard shortcuts (about:keys) |
| Run… | type a path or a program name, OK/Return opens it (`:Volume:Folder:Name`, `*:` = start volume, `/` works for `:`) |
| Shut Down… | shut down (H), restart (N) or switch to GS/OS mode (F) |

The Start menu works fully from the keyboard: arrow keys, Return and Esc.

**Your own programs and shortcuts**

Option-click a file to open its context menu. **"Add to Start menu"** puts the file under Programs; a
second time removes it. **"Send to desktop"** creates a shortcut. Delete removes a selected shortcut; the
file itself stays.

**Windows**

Drag a window by its title bar. Resize it with the grip in the bottom-right corner. Maximize it with the
button or by double-clicking the title bar. Windows can also be minimized and closed (X, Esc or a
double-click on the left end of the title bar, where Windows has its window menu).
Apple-Tab brings the next window to the front.

**Screen saver**

Three savers take turns: Mystify-style lines, a 3D maze (a walker follows the right-hand wall through a random maze) and a starfield. Set the delay in Settings > Display >
"Saver (min)" to 1–15 minutes; 0 turns it off. It is off by default.

**Boss key**

Option-Apple-C (or Ctrl-Apple-C) shows a convincing Windows 95 blue screen. Any key brings you back,
and nothing actually crashes.

![Blue screen](screenshots/en/bsod.png)

---

## 3. Explorer: files and folders

![Explorer](screenshots/en/mycomp.png)

Double-click **My Computer** to see the drives, then double-click a drive or folder to open it. Up to
six Explorer windows can be open at once.

**View menu**

- **Icons or Details:** Details shows name, size and type.
- **Sort** by name, size or type. Folders always come first.
- **Folder tree** on the left shows the path, sibling folders and drives. A click goes there.

GS/OS95 remembers the view and sort order.

**Extracting ShrinkIt archives:** double-click an archive (`.shk`, `.sdk`, `.bxy`, even without the matching
file type; GS/OS95 recognises it by its content). A folder with the archive's name appears next to it,
holding the files with subfolders, file type and aux type, including resource forks. Disk images become
a file `NAME.PO`. A window shows the progress; afterwards a key or click opens the new folder. Esc
cancels. Names are made ProDOS-safe (15 characters, starting with a letter). Supported: uncompressed,
LZW/1 and LZW/2 (ShrinkIt, GS/ShrinkIt); old Squeeze archives are skipped.

**Creating ShrinkIt archives:** select a file or folder, then File > **Compress (ShrinkIt)** (also in the
context menu). `NAME.SHK` (type $E0/$8002) appears next to it with all files and subfolders, file type, aux
type, dates and resource forks. Compression is LZW/2 like GS/ShrinkIt; ShrinkIt, GS/ShrinkIt, NuLib2 and
CiderPress can open the archive. The window shows the progress and at the end how much smaller it got. Esc
cancels.

![Compress](screenshots/en/shrinkit_pack.png)

**Writing disk images to floppies:** double-click a 140 KB or 800 KB image (`.po`, `.2mg`, `.dsk`, `.do`).
The window lists the matching drives (removable media of the same size only, never the drive the image is
on). "Write" first warns that everything on the disk will be lost; a second "Write" writes it. `.dsk`/`.do`
images (DOS 3.3 order) are reordered correctly. This turns software from the net into real disks.

![Write image](screenshots/en/disk_image.png)

**Selecting:** click to select. Shift-click or Apple-click adds items. Ctrl-A selects everything.

**Editing**

| Action | How |
|---|---|
| Copy / cut / paste | Ctrl-C / Ctrl-X / Ctrl-V, with a progress dialog and Cancel |
| Drag and drop | onto a folder, another window, a drive or the Recycle Bin. Same drive = move, other drive = copy |
| New folder | Ctrl-N |
| Rename | Ctrl-E |
| Delete (to the Recycle Bin) | Ctrl-D |
| Properties | Ctrl-P |
| Duplicate | File > Duplicate (creates COPY.name) |
| Find | File > Find… (folder and its subfolders) |
| Refresh | Ctrl-R |
| Eject disk | Ctrl-L |

![Properties and folder tree](screenshots/en/props.png)

**Properties**

Change the file type and auxiliary type here (in hexadecimal) and set the lock. Text files show their
first lines and pictures show a colour thumbnail.

**Opening files**

- **Programs** (S16, SYS, EXE) start with a double-click. When they quit, you are back in GS/OS95.
- **Text files** (TXT, SRC) open in Notepad (section 10).
- **Documents** open with their application, as set in the icon files in `*:Icons`.
- **BASIC programs** run through BASIC.SYSTEM.
- **Pictures** ($C1, packed $C0/0001, Apple Preferred $C0/0002) fill the screen. Press B to open the
  picture in Paint.
- **Sound files** ($D8) play.
- **WAV files** (`.wav`, 8 or 16 bit, mono or stereo) open the **Media Player** with Play and Stop (space bar).
  Sounds up to 512 KB.

**Recycle Bin**

Deleted items go to the Recycle Bin. "Restore" (File menu or Ctrl-E) puts them back where they came
from. "Empty Recycle Bin" shows its progress. Hold Option to empty it without being asked.

**Drives**

- **Volumes** can be renamed, erased and copied in My Computer. To copy, copy the drive, select the
  target and paste.
- **Unformatted disks** are recognized and offered for formatting.
- **5.25" drives** are only read when you open them, because an empty drive takes a long time.
- **Drives on the desktop:** optionally, the drives appear on the right of the desktop like on a Mac
  (Settings > Display > "Show drives").

**System folder**

Drag control panels, desk accessories, fonts, drivers, tools or extensions onto the System folder.
GS/OS95 offers to sort them into the right subfolders.

---

## 4. Settings

![Settings](screenshots/en/ctrl.png)

Open Start > Settings or use the quick-launch icon.

| Icon | Settings |
|---|---|
| Display | desktop and border colour, pattern (0–4), screen saver (minutes), drives on the desktop |
| Mouse | double-click speed, fast mouse (takes effect at once, ROM 01 and ROM 3) |
| Date/Time | sets the system clock |
| Sound | volume, pitch, start-up chime |
| Deutsch / English | user interface language |
| Network | network card, addresses, proxy (see section 5) |
| More… | Apple's control panels (for third-party control panels) |
| Accelerator | the accelerator card found and every setting it allows while running (since 2.2.2, see below) |
| CoGS | status, Wi-Fi, drives, clock and network tools of a CoGS card (since 2.2.4, see below) |

The arrow keys, Return and Esc work in the control panel too. Values are kept in Battery RAM and in
`*:System:GSOS95.PREFS`.

**Accelerator (since 2.2.2):** at the top the card, its speed with **-**/**+** (also the - and + keys),
"Set this speed at startup" and whether DMA is possible (important for CDs on a SCSI card); at the bottom
the IIgs clock (fast / 1 MHz, button *Toggle* or key T). Depending on the card:

![Accelerator](screenshots/en/accelerator.png)

- **AppleSqueezer** (v1, GS, GS Turbo): speed in the steps of its control panel (GS 3/5/8/10/14 MHz,
  GS Turbo 2.8/7/16/24/48 MHz), core version, acceleration/RAM/XRAM (shown only), SD card and number of
  mounted images, on the Turbo jumper J2 or factory core, button *HDMI display* (Turbo) and *Stored speed*
  (brings back the speed stored in the card's flash). *Update core...* opens Apple's control panels, where
  the card's own control panel lives. Acceleration, RAM and XRAM are kept in the card's flash; the
  maker's Programmer's Guide strongly advises against writing the flash from other programs (a mistake
  can disable the card). Set these three in the AppleSqueezer CDA (Ctrl-Apple-Esc, built into the card
  since core 15 or 26) or in its control panel; they take effect after Ctrl-Apple-Reset.
- **ZipGS:** speed 6.25–100 %, check boxes Card enabled, Follow IIgs clock, Paddle, Counter, External
  and Speaker delay, Cache language card, delay per slot 1–7, cache size. The switches work at once and
  are set again at the next start.
- **TransWarp GS:** firmware version, cache, top speed; speed in the card's steps, Data cache,
  "Slow down while interrupts are off" (IRQ logic), button *Load card defaults* (the settings of its
  control panel). The TransWarp GS is found through its firmware; untested on real hardware.

**CoGS (since 2.2.4, contributed by Rob Perissi):** five pages in the style of a Windows 95 property sheet.
The card is asked when a page opens and on *Refresh*.

![Settings > CoGS](screenshots/en/cogs_status.png)

| Page | Shows / does |
|---|---|
| Status | card, slot and firmware, network, Wi-Fi name and signal, IP address, mask, gateway, DNS, MAC, free card memory |
| Wi-Fi | the networks the card sees (lock, signal bars); pick one, type the password (*Show* displays it), *Connect* – the card keeps it; *Scan* looks again |
| Drives | the card's mount table, one row per drive (read only) |
| Clock | card clock next to the IIgs clock; *Set clock* copies the card's time |
| Tools | host field and *Ping*, *Trace*, *DNS*, *Port*, *My IP*, *Test* (DNS, TCP and TLS); *Run* starts the tool |

With a CoGS card the Network dialog shows the card's own addresses and network, the IIgs clock is set from
the card, and http/https pages in the browser are laid out and drawn by the card's engine (CoGS Web: style
sheets, JPEG/PNG/GIF, HTTPS on the card; about:, Gopher, IRC and FTP stay GS/OS95's own).

![CoGS Web in the Internet window](screenshots/en/cogs_web.png)

---

## 5. Setting up the network

![Network](screenshots/en/network.png)

Open Settings > Network and choose the card with the − and + buttons:

| Card | Notes |
|---|---|
| **Automatic** | tries CoGS, FujiNet, Marinetti and Uthernet II in turn |
| **Uthernet II** | driven directly, no Marinetti needed. Set the slot (default 3), then DHCP or fixed addresses. https only through a proxy |
| **CoGS** | brings Wi-Fi/Ethernet, DHCP, DNS and **TLS** itself, so https works directly |
| **FujiNet** | on the SmartPort. Handles https, **SSH** and **FTP** itself |
| **Marinetti** | uses the Marinetti 3.0 TCP/IP stack (installed on the image), so any card with a link layer works: Uthernet I, LANceGS, SLIP/PPP … |
| **Wi-Fi modem** | serial port (WiModem232, Zimodem, WiFi232), 2400–57600 baud |

"Test" starts the card and queries the name server. If DHCP fails, the fixed addresses are used.

**https without CoGS or FujiNet:** use a proxy on your network that does the encryption (e.g. WebOne or
Macproxy). Enter it in the "HTTPS proxy" field, or type `about:proxy=192.168.1.10:8080` in the browser.

**Clock from the Internet:** on the first page load, GS/OS95 sets the IIgs clock from a time server. Set
the time zone in the browser:

- `about:tz=+1eu` – Central Europe with daylight saving time (default)
- `about:tz=-5us` – US East Coast with daylight saving time
- `about:tz=+0` – no daylight saving time
- `about:tz=off` – no time sync

`about:net` shows the network status and runs a connection test.

**GSSquared emulator:** add a card with `card = "uthernet2"`. DHCP does not answer there, but the fixed
addresses work.

---

## 6. Internet (web browser)

![Browser](screenshots/en/web.png)

Open Start > Programs > Internet, or click the globe in the quick-launch bar.

**Address bar:** type an address (e.g. `frogfind.com`) or a search term and press Return. On the left are
Back and Home; on the right are Reload, Bookmark (star), Bookmarks (list) and Save (disk).

**Features**

- HTTP with redirects and cookies. Pages of any size load; up to 16 KB of text is shown.
- Headings, lists, tables, quotes and preformatted text. UTF-8, Latin-1 and Windows-1252 characters.
- **Images** in pages (up to 8): GIF directly, JPEG/PNG/WebP through the free wsrv.nl service as small GIFs (even from https sites without a TLS card). Click one to see it full size; Esc skips loading.
- **Forms:** text fields, password fields (stars), clickable check boxes and radio buttons, pop-ups and buttons; GET and POST.
- **JavaScript** (small, 90s style): `document.write`, `alert`/`confirm`, `onclick`, `onsubmit`, `onload`, `onmouseover`, `setTimeout`, `javascript:` links, reading and setting form fields, swapping images. See below.
- **Status bar:** pointing at a link shows its address in the status bar (as in Netscape).
- **90s extras:** `<marquee>` scrolls across the window, `<blink>` blinks, `<table border>` gets grid lines, and `<img align=left>` or `align=right` puts a picture beside the text, which wraps next to it.

![A 90s home page](screenshots/en/browser_retro.png)
- **File upload:** a "file" field (`<input type=file>`) takes a path on the IIgs (e.g. `*:SYSTEM:README`); submitting sends the file as `multipart/form-data` (in 1 KB pieces, so large files work too).
- **Tabs:** Ctrl-T opens a new tab with the home page, Ctrl-N switches to the next one, Ctrl-W closes the current one (up to three tabs). The title shows "(2/3)". Each tab keeps its address, history and page.
- **Find on page:** Ctrl-F (or `/word` in the address bar), Ctrl-G finds the next match, ignoring case.
- **Back** is instant from memory (last three pages); images are fetched again. Ctrl-R reloads. Pages with JavaScript buttons or links are reloaded so their scripts are ready again.
- Hidden parts of modern pages (`hidden`, `display:none`, `aria-hidden`) are left out.
- **Centred text:** `<center>`, `align="center"` and `text-align:center` on paragraphs, blocks and headings.
- **Long pages:** after 16 KB of text the page ends with "[Page cut] Read on"; the link loads the next part. Back returns to the previous part.
- **Progress:** when the server sends the length, the status bar shows percent and a bar.
- **Bold from CSS:** `font-weight:bold` and `font-weight:700` in `style` show in bold.
- **Text colours:** `<font color>`, `color="..."` and `style="color:..."` (names, `#rgb`, `#rrggbb`) are shown in the nearest of the 16 desktop colours; very light colours are darkened so the text stays readable on white.
- **Address bar shortcuts:** `wiki term` opens the Wikipedia article (through FrogFind's reader, no TLS card needed), `weather place` the weather report.
- **Paste address:** Apple-V in the address bar pastes the clipboard (e.g. after *Copy address* or from Notepad).
- **Link menu:** Option-click on a link: *Open link*, *Save target*, *Copy address* (paste into Notepad with Apple-V).
- **Downloads:** anything that is not a page goes to `*:Downloads`. Ctrl-S saves the current page; the link menu (Option-click) saves a link's target.

![Form in the browser: the e-mail account page](screenshots/en/mail_settings.png)
- **Protocols:** `http://`, `https://`, `gopher://`, `ftp://`, `telnet://`, `ssh://`, `irc://`, `pop://`, `pops://`, `news://`, `gemini://` (through the portal.mozz.us Gemini gateway).

![Images in the browser](screenshots/en/browser_images.png)

**JavaScript**

![JavaScript in the browser](screenshots/en/browser_js.png)

The browser runs small scripts as found on late-90s home pages: inserting the date and "last modified",
greetings, calculators and converters in forms, checking input before sending, menus made of
`javascript:` links. Modern sites with large script libraries do not run; their content is shown without
scripts as before.

- **While loading:** `<script>` blocks run in order; whatever `document.write` outputs appears at that
  spot in the page (HTML tags included). `<noscript>` is then left out. Scripts from separate files
  (`<script src=...>`) are not loaded.
- **Events:** `onclick` on links and buttons (also `<input type=button>`, even outside a form),
  `onsubmit` on forms (`return false` stops sending), `onload` on `<body>`, `href="javascript:..."`,
  `onmouseover` and `onmouseout` on links.
- **Image rollovers:** `document.NAME.src = "pic2.gif"`, `document.images[0].src` or
  `document.images["NAME"].src` swaps a picture on the page. `var b = new Image(); b.src = "on.gif";`
  loads a picture in advance so the swap on mouse-over is instant. Pictures fetched once stay in memory,
  so swapping back needs no network.
- **Status bar and timers:** `window.status = "..."` writes to the status bar; `defaultStatus` shows when
  the pointer is not on a link. `setTimeout("code", ms)` or `setTimeout(function, ms)`, `setInterval`
  and `clearTimeout`/`clearInterval` (up to four timers) – enough for the classic scrolling status text.
  Timers run while the browser is the front window. Between runs the interpreter cleans up its memory,
  so such pages can run for a long time.
- **Messages:** `alert`, `confirm` and `prompt` show a window with OK (and Cancel). Return = OK,
  Esc = Cancel.
- **Language:** `var`, functions (recursive too), `if`/`else`, `for`, `while`, `do`, `switch`, `break`,
  `continue`, `return`, `? :`, `typeof`, `try`; numbers with three decimals (e.g. `7/2` = 3.5, up to
  about ±2 million), strings, arrays (`new Array`, `[1,2,3]`, up to 400 entries), dates (`new Date`).
- **Built in:** `Math` (random, floor, ceil, round, abs, min, max, sqrt, pow, PI), string methods (length,
  charAt, indexOf, substring, substr, slice, toUpperCase, split, replace …), `parseInt`, `parseFloat`,
  `isNaN`, `escape`, `navigator` (reports Netscape 4), `document.title`, `document.forms`,
  `location.href` (loads a page), `history.back()`, `form.submit()`, field values
  (`document.form.field.value`, `checked`).
- **Limits:** 16 KB of script text per page, 30,000 steps per run (then the script stops, the page stays).
  A script with an error is skipped, the rest of the page appears normally. JavaScript needs a free
  memory bank (64 KB); if none is free, scripts are just skipped.

**Bookmarks, history and search**

![Bookmarks](screenshots/en/bookmarks.png)

- **Ctrl-D** (or the star) bookmarks the page and **Ctrl-B** shows your bookmarks (`about:lz`). They can
  be sorted into folders; `[x]` deletes one and `[Home]` makes it the home page.
- **History:** the last 20 pages, at `about:verlauf`.
- **Search engine:** choose FrogFind, wiby.me or DuckDuckGo on the bookmarks page.

**FTP**

![FTP](screenshots/en/ftp.png)

`ftp://host/path/` lists a directory: `[folders]`, files with their size, and `[..]` to go up. Click a
file to download it to `*:Downloads`. Without a name the login is anonymous; `ftp://name:password@host/`
logs in with your account (special characters as `%xx`, e.g. `@` = `%40`). FTP works with the
Uthernet II, the CoGS, the FujiNet and through Marinetti (data runs over a second connection).

**Uploading** (Uthernet II, CoGS, Marinetti): below every directory listing there is an "Upload a file" field. Type the
path on the IIgs (e.g. `*:SYSTEM:README`) and click "Upload"; the file goes into the directory shown.

![FTP with login and upload](screenshots/en/ftp_upload.png)

**Pictures to Paint:** Ctrl-P opens the page's first picture in Paint.

**Built-in pages**

| Page | Contents |
|---|---|
| `about:start` | start page with sites for vintage computers (no https needed) |
| `about:lz`, `about:verlauf` | bookmarks, history |
| `about:wetter` | weather forecast for a town (remembered; data from wttr.in), also Start > Programs > Internet > Weather |
| `about:archiv` | software archive (Asimov); click a file to download it |
| `about:rss` | news from RSS/Atom feeds |
| `about:bbs` | BBS phone book for the terminal |
| `about:msdos` | MS-DOS prompt |
| `about:email` | e-mail and news account, get mail, read newsgroups |
| `about:net` | network status |
| `about:keys` | keyboard shortcuts |
| `about:update` | check for a new version (GitHub; needs https, so CoGS, FujiNet or a proxy) |
| `about:cddb` | server for CD track names |

![Software archive](screenshots/en/archive.png) ![News](screenshots/en/news.png)

**Keys:** the arrow keys and space scroll, the left arrow goes back, Ctrl-R reloads. Esc cancels
loading or closes the window.

### Web server

![Web server](screenshots/en/webserver.png)

Start > Programs > Internet > Web Server turns the IIgs into a small web server on your network
(with the **Uthernet II** or over **Marinetti**, so also with an Uthernet I, LANceGS or in an emulator).
**Start** (or S/Return) brings the card online and listens on port 80; the window shows the address,
e.g. `http://192.168.1.40/`, to type into any browser on the same network.

- Pages live in the folder `*:WEB`. If it is missing, the server creates it on first start with a
  sample `INDEX.HTML` that you can change in Notepad.
- **Another folder:** click the "Folder:" line in the window, type the path (e.g. `/HARDDISK/HOMEPAGE`
  or `*:WEB`; `/` becomes `:`) and press Return; Esc cancels. The folder is kept in
  `*:SYSTEM:GSOS95.WEBSRV`.
- **Visitor counter:** `<!--#counter-->` in an `.HTML` file becomes the visitor number,
  `<!--#date-->` the date and time. The counter is saved when the server stops.
- **Guestbook:** `/guestbook` (or `/gaestebuch`) shows a form and the entries so far. Visitors leave
  their name and a message; the entries are kept in `GUESTBOOK.TXT` in the page folder (as HTML, made
  safe).
- **Status page:** `/status` shows time, uptime, requests, visitors, KB sent, free memory, folder and
  network.

![Web server log with guestbook requests](screenshots/en/webserver_log.png)
- A folder shows its `INDEX.HTML` (or `INDEX.HTM`), otherwise a list of its files with sizes.
- Content types by extension: `.html`/`.htm`, `.txt`, `.gif`, `.jpg`, `.png`, `.css`, `.js`; text files
  without an extension go out as text, everything else as a download.
- The window counts requests and shows the last five (method, path, status). The server keeps running
  when the window is closed; **Stop** ends it.
- Limits: one connection at a time, GET and HEAD (POST only for the guestbook), paths only inside the
  page folder. While a file is being sent, the desktop pauses briefly.

### Chat

![Chat](screenshots/en/chat.png)

Start > Programs > Internet > **Chat** sends short messages from IIgs to IIgs on your network – like
WinPopup on Windows 95. When it opens, the card goes online and waits on port **6502** (receiving
needs the **Uthernet II** or **Marinetti**; sending works with every network card).

- **To:** the other IIgs's address (e.g. `192.168.1.41`, a host name works too). Your own address is
  shown in the "Receiving:" line.
- **Name:** how your messages appear on the other side (default "IIgs").
- Type the message at the bottom; **Return** or **Send** sends it. Up/down arrow or a click switch
  fields.
- When a message arrives, the window jumps to the front and beeps – even if it was closed. If "To:"
  is still empty, the sender's address is filled in so you can reply right away.
- Partner and name are remembered in `*:SYSTEM:GSOS95.CHAT`. Esc closes the window; receiving goes
  on.
- If the other side cannot be reached, a red line says so and your text stays.

### GS Messenger

![GS Messenger](screenshots/en/messenger.png)

Start > Programs > Internet > **GS Messenger** (since 2.1.98) sends instant messages like a messenger
around 2002. It uses IRC: everyone currently in channel **#gsos95** on **irc.libera.chat** is in the
contact list – other GS/OS95 computers as well as people with an ordinary IRC program.

- **Signing in:** the steps appear in the blue header (Starting network, Finding server, Connecting); if
  something fails, the message is shown in red with an error number under the button. Type a display name
  (up to 16 characters, no spaces), Return or *Sign in*. If the name is taken, a `_` is added.
- **Contact list:** groups *Online* and *Not online*. The figure shows the status: green online, red
  busy, yellow away, gray gone. Arrows select; double-click, Return or *Message* opens a conversation.
- **Your own status:** a click on the blue header switches Online → Busy → Away.
- **Conversation:** one window per contact (up to 4). The history at the top ("Daniel says:"), the input
  at the bottom; Return or *Send* sends. Below the history: "… is typing a message." or the time of the
  last message. Umlauts work both ways. Long messages wrap between whole words.
- **Scrolling back:** each conversation keeps its last 100 lines. Up/down arrow or the scroll bar at the
  right (arrows: one line, a click in the bar: one page). A new message does not move the view while you
  read further up; sending jumps back to the end.
- **Sending files (since 2.2.2):** the *File…* button shows a file list in the conversation (startup
  disk; folders end in ":", arrows, Return/second click opens or offers, Delete one level up, Esc
  closes). The other side sees "… wants to send you: NAME (n KB)" with *Accept*/*Decline* (Return/Y or
  N/Esc). The file travels in pieces through the IRC server (one line per second, about 11 KB per
  minute) with progress in percent in the status line; Esc stops. Received files go to **\*:EMPFANGEN**
  (same name, otherwise with a digit at the end), file type and aux type are kept; a checksum protects
  the content. Only between GS Messenger users, one transfer at a time.
- **Nudge:** shakes the other person's conversation window (GS Messenger users only; an IRC program
  shows a CTCP message).
- When someone joins the channel, "… has signed in" pops up briefly at the bottom right with a ding.
- The window may be closed: you stay signed in and new messages open the conversation. *Sign out*
  disconnects.
- The Messenger has its **own connection** (Uthernet II: socket 2, Marinetti, CoGS), so the browser stays
  free. It does not work with the FujiNet or the Wi-Fi modem (only one connection). Everything travels
  unencrypted over port 6667.

![Smiley picker](screenshots/en/messenger_smileys.png) ![File transfer](screenshots/en/messenger_file.png)

**Smileys (since 2.2.1):** 30 pictures. The button with the face between *Nudge* and *File…* opens a
picker; a click puts the shortcut into the input field. The shortcut is sent as text; real emoji from a
PC or phone (😀 ❤️ 👍 …) appear as the matching picture. The nose `-` is optional where two forms are
shown; `XD` only counts at the start of a word.

| | Meaning | Type | | Meaning | Type |
|:---:|---|---|:---:|---|---|
| <img src="screenshots/en/emo/e01.png" width="18" alt="Smile"> | Smile | `:-)` `:)` `=)` | <img src="screenshots/en/emo/e02.png" width="18" alt="Wink"> | Wink | `;-)` `;)` |
| <img src="screenshots/en/emo/e03.png" width="18" alt="Sad"> | Sad | `:-(` `:(` | <img src="screenshots/en/emo/e04.png" width="18" alt="Big grin"> | Big grin | `:-D` `:D` |
| <img src="screenshots/en/emo/e05.png" width="18" alt="Tongue out"> | Tongue out | `:-P` `:P` | <img src="screenshots/en/emo/e06.png" width="18" alt="Surprised"> | Surprised | `:-O` `:O` |
| <img src="screenshots/en/emo/e07.png" width="18" alt="Cool"> | Cool | `8-)` `B-)` | <img src="screenshots/en/emo/e08.png" width="18" alt="Confused"> | Confused | `:-S` `:S` |
| <img src="screenshots/en/emo/e09.png" width="18" alt="Crying"> | Crying | `:'(` `;-(` | <img src="screenshots/en/emo/e10.png" width="18" alt="Angry"> | Angry | `:-@` `:@` `>:(` |
| <img src="screenshots/en/emo/e11.png" width="18" alt="Kiss"> | Kiss | `:-*` `:*` | <img src="screenshots/en/emo/e12.png" width="18" alt="Laughing"> | Laughing | `XD` `xD` |
| <img src="screenshots/en/emo/e13.png" width="18" alt="Neutral"> | Neutral | `:-\|` `:\|` | <img src="screenshots/en/emo/e14.png" width="18" alt="Embarrassed"> | Embarrassed | `:-$` `:$` |
| <img src="screenshots/en/emo/e15.png" width="18" alt="Angel"> | Angel | `O:-)` `O:)` | <img src="screenshots/en/emo/e16.png" width="18" alt="Devil"> | Devil | `>:-)` `>:)` `3:)` |
| <img src="screenshots/en/emo/e17.png" width="18" alt="Heart"> | Heart | `<3` `(l)` | <img src="screenshots/en/emo/e18.png" width="18" alt="Broken heart"> | Broken heart | `</3` `(u)` |
| <img src="screenshots/en/emo/e19.png" width="18" alt="Thumbs up"> | Thumbs up | `(y)` | <img src="screenshots/en/emo/e20.png" width="18" alt="Thumbs down"> | Thumbs down | `(n)` |
| <img src="screenshots/en/emo/e21.png" width="18" alt="Sun"> | Sun | `(#)` | <img src="screenshots/en/emo/e22.png" width="18" alt="Coffee"> | Coffee | `(c)` |
| <img src="screenshots/en/emo/e23.png" width="18" alt="Flower"> | Flower | `(f)` `@}->--` | <img src="screenshots/en/emo/e24.png" width="18" alt="Gift"> | Gift | `(g)` |
| <img src="screenshots/en/emo/e25.png" width="18" alt="Beer"> | Beer | `(b)` | <img src="screenshots/en/emo/e26.png" width="18" alt="Telephone"> | Telephone | `(t)` |
| <img src="screenshots/en/emo/e27.png" width="18" alt="Star"> | Star | `(*)` | <img src="screenshots/en/emo/e28.png" width="18" alt="Music"> | Music | `(8)` |
| <img src="screenshots/en/emo/e29.png" width="18" alt="Sleepy"> | Sleepy | `\|-)` `I-)` | <img src="screenshots/en/emo/e30.png" width="18" alt="Cake"> | Cake | `(^)` |

### Network Neighborhood

![Network Neighborhood](screenshots/en/network.png)

Start > Programs > Internet > **Network Places** (window: Network Neighborhood) shows every GS/OS95 computer on your network, like on
Windows 95. Opening it makes your own machine visible (chat receiving on) and looks for the others:

- with the **Uthernet II** by a broadcast to everyone (answers within about two seconds),
- with any card by asking saved or entered addresses (type it at "Address:" and click "Add").

Reachable computers are black, unreachable ones grey. Anyone who sends you a chat message is added too. The
list is kept in `*:SYSTEM:GSOS95.NETZ`.

- **Double-click** or **Chat**: chat with that computer.
- **Folder**: its shared folder (see below).
- **Game**: invites it to Battleships.
- **Search**: look again.

### Shared folders

![Shared folder](screenshots/en/share.png)

When the [web server](#web-server) runs on a IIgs, its folder is **shared** on the network. In the Network
Neighborhood, "Folder" opens a window with that folder like in the Explorer: double-click a folder to open
it, Backspace or "Up" goes back. Double-click a file or "Copy" fetches it to `*:Downloads` – with file type
and aux type, so programs, pictures and sounds work too.

### Battleships

![Battleships](screenshots/en/battleships.png)

Start > Programs > Games > **Battleships** plays against the computer; from the Network Neighborhood
("Game") against a second IIgs. Each side has five ships (5, 4, 3, 3 and 2 cells), placed at random. Click
the right grid to fire: white is water, red a hit, black a sunk ship. After a hit you fire again. An invited
player gets the game brought to the front with a beep, and the inviting player starts. "New game" starts
over (on the network with a new invitation).

### Sounds

GS/OS95 now has system sounds: a ding for chat messages and invitations, boom and splash in Battleships, a
ta-da when an archive is packed or a disk is written. They are made while playing and take no disk space.
If sound is off in Settings, they stay silent.

![Media Player](screenshots/en/media_player.png)

### E-mail

![Inbox](screenshots/en/mail_inbox.png) ![Message](screenshots/en/mail.png)

1. **Set up the account:** Start > Programs > Internet > E-Mail opens `about:email`. Enter the POP3
   server (incoming), SMTP server (outgoing), user name, password and your address, then click "Save".
   Ports go after the name: `mail.example.com:587`. Ports 995 (POP3) and 465 (SMTP) are encrypted and
   need the CoGS card; 110, 25 and 587 are plain.
2. **Get mail:** "Get mail" shows the newest 30 messages with sender, subject and date; click one to
   read it. Encoded subjects, quoted-printable, Base64 and multipart messages (attachments) are
   decoded, and the text part is shown. It also works directly: `pop://name:password@server/`.
3. **Write and send:** in **Notepad**, Apple-E inserts the template:

   ```
   To: anna@example.com, bob@example.com
   Subject: Greetings from the Apple IIgs

   Hello ...
   ```

   Apple-M sends it. The status bar says "E-mail sent." or why it failed. Umlauts go out as UTF-8.
4. **Reply:** an open message has a *Reply* link. Notepad opens with `To:`, `Subject: Re: …` and the
   original text, every line quoted with `> `. Write your answer, Apple-M.
5. **Attachments:** are listed under the text as "Attachment: <name>". A click saves the file
   (Base64 or quoted-printable decoded) to `*:Downloads:`; long names are shortened for ProDOS.

6. **Sending an attachment:** above the empty line add a line `Attach: *:Downloads:PICTURE` (the
   file's path). The file goes out Base64-encoded as a second part of the mail. If the file does not
   exist, nothing is sent and the status bar says so.

![Reply in Notepad](screenshots/en/mail_reply.png)

![E-mail in Notepad](screenshots/en/mail_send.png)

### Newsgroups

![Newsgroups](screenshots/en/newsgroups.png)

Enter the news server (and a login if needed) in `about:email`. Start > Programs > Internet >
Newsgroups lists the Apple II groups (comp.sys.apple2 and others) and has a field for any other group.
A group shows its last 30 articles; "Older articles" at the bottom goes further back. Directly:
`news://server/comp.sys.apple2`.

**Posting:** an article has *Reply*, a group page has *New article*. Notepad opens with `Newsgroups:`,
`Subject:` and, for replies, `References:` and the quoted text. Apple-M posts it to the news server
from `about:email` (with a login if name and password are set; port 563 is encrypted and needs the
CoGS card). The status bar says "Article posted." or e.g. "The server does not allow posting."

![Reply in a newsgroup](screenshots/en/news_reply.png)

---

## 7. Terminal, Telnet and SSH

![BBS phone book](screenshots/en/bbsbook.png)

Start > Programs > Internet > Terminal opens the BBS phone book (up to 8 entries, or "connect directly").
You can also type `telnet://host:port` in the address bar.

- **Full screen** with 80 × 25 characters, the PC character set (CP437) and ANSI colours. Apple-F switches
  between colour (320 mode) and sharp grayscale (640 mode).
- **ANSI/VT100** control sequences are supported. GS/OS95 reports the terminal type "ANSI" with
  80 × 25 characters.
- **File transfer:** ZMODEM downloads start by themselves. Apple-D receives with XMODEM or YMODEM,
  Apple-U sends with XMODEM and **Apple-Z sends with ZMODEM** (it starts `rz` on the other side by
  itself). Received files go to `*:Downloads`; to send, type a name in `*:Downloads` or a full path.
- **Quit:** Apple-Esc or Ctrl-].

**SSH** (FujiNet only): `ssh://user@host`. The terminal then asks for the password.

![SSH](screenshots/en/ssh.png)

**IRC:** `irc://host/channel` runs in the browser window, a little like mIRC. The address bar is the input line.
`irc://name@host/channel` logs in with your own nickname (`name:password@` also sends a password); otherwise
you are GS95 plus four digits. If the nickname is taken, a `_` is appended.

- Every line starts with the time: `<bob> text` in the channel, `* bob waves` for actions, `*bob*` for private
  messages, `-bob-` for notices, `<bob:#other>` from another channel.
- Joins, parts, quits, nick changes and topics are shown as sentences; on joining you see who is in the channel.
- mIRC bold is shown, colour codes are filtered out. UTF-8 and Latin-1 accents.
- Lines that mention your nickname are shown in bold.
- **People in the channel:** `/nicks` (or `/leute`) opens a window on the right with every nickname, operators (@) and voiced users (+) first, then alphabetical. The browser moves aside and input stays in the address bar. The list follows joins, parts, quits, kicks and nick changes. Arrows or a click at the top/bottom scroll, Esc closes.
- Commands: `/join #channel` (also switches the input to that channel), `/msg nick text`, `/me text`,
  `/query nick` (input then goes to that person), `/nicks`, `/part`, `/names`, `/nick name`, `/quit [reason]`;
  anything else is sent as is (`/topic #channel :text` → `TOPIC #channel :text`).
- CTCP VERSION and PING are answered.

---

## 8. MS-DOS prompt

![MS-DOS](screenshots/en/msdos.png)

Start > Programs > System Tools > MS-DOS opens a full-screen prompt like DOS. Drive C: is the boot volume.

| Command | Effect |
|---|---|
| `DIR`, `CD`, `CD ..`, `CD \` | list a folder, change folders |
| `TYPE file` | show a text file page by page (Esc stops) |
| `CLS`, `COLOR 1E` | clear the screen, set colours |
| `DATE`, `TIME`, `MEM`, `VER`, `ECHO` | as in DOS |
| `PING [-t] [-n count] host` | ICMP echo with a CoGS card, otherwise times a connection (TCP port 80) |
| `TRACERT [-h hops] host`, `PORTCHK host [port]` | route to a host, timed port check (CoGS card) |
| `MYIP`, `NETTEST`, `HELP NET` | local and public address; DNS/TCP/TLS test; list of network commands |
| `NSLOOKUP host` | resolves a name |
| `IPCONFIG [/ALL]`, `WINIPCFG` | network card, addresses, DHCP, MAC (CoGS: also Wi-Fi, firmware, card memory) |
| `FINGER user@host` | finger query |
| `WHOIS domain` | domain owner (asks whois.iana.org first, then the responsible server) |
| `DICT word` | definition from dict.org |
| `CURL address` | a web page as text, e.g. `CURL example.org` (http only; HTML without tags, accents converted, redirect target shown) |
| `WEATHER place` | weather report from wttr.in, e.g. `WEATHER London` (also `WETTER`) |
| `WIKI term` | start of the Wikipedia article as text (through FrogFind) |
| `NEWS [name]` | headlines of a feed: `BBC`, `HEISE`, `TAGESSCHAU`, `SLASHDOT`, `HN` or an address |
| `TELNET host [port]`, `FTP host[/path]` | open the connection in the terminal or browser |
| `TIME /SYNC` | set the clock from the network |
| `HELP`, `EXIT` | help, back to the desktop |

The up arrow recalls the last command. The prompt never changes files: `DEL`, `COPY`, `FORMAT` and
similar commands are harmless.

### ProDOS prompt

![ProDOS](screenshots/en/prodos.png)

Start > Programs > System Tools > ProDOS: the same full screen with a `]` prompt. Paths are written the ProDOS
way with `/` (`/SYSTEM.DISK/SYSTEM`) and are relative to the prefix.

| Command | Effect |
|---|---|
| `CAT`, `CATALOG` | directory with name, type (SYS, S16, TXT, DIR …), blocks and date, then blocks free/used/total |
| `PREFIX` | show the prefix; `PREFIX /VOL/DIR` or `PREFIX DIR` sets it |
| `-NAME` | run a program (SYS, S16, EXE); GS/OS95 comes back afterwards |
| `HOME`, `HELP`, `MSDOS`, `BYE` | clear, help, switch to the MS-DOS prompt, quit |

Anything else gets the proper answer: `?SYNTAX ERROR`.

---

## 9. Paint

![Paint](screenshots/en/paint.png)

Open Start > Programs > Tools > Paint. Pictures are 320 × 200 in the 16 desktop colours.

**Tools:** pen, brush, eraser, spray can, line, rectangle, filled rectangle, fill, ellipse, filled
ellipse, colour picker (goes back to the previous tool afterwards) and text.

**Text:** click in the picture and type. Return or a click places the text, Esc throws it away.

| Key | Effect |
|---|---|
| S | save as a $C1 picture; new pictures are called `*:BILD1`, `*:BILD2` … |
| Z | undo |
| N | new picture |
| Arrow keys | move the view |
| Esc | close; if the picture is unsaved it asks first, and a second Esc discards it |

To open a picture, press B in the picture viewer. In the browser, Ctrl-P opens a web page's picture.

![Properties with a picture preview](screenshots/en/props.png)

---

## 10. More programs

| Program | Use |
|---|---|
| **Notepad** | Text files up to 32,000 characters, word wrap at the window edge, umlauts. Arrows, Apple-arrows (line start/end, page), Option-arrows (word), Delete, Ctrl-D (delete right), click to place the cursor. **Select:** drag with the mouse, Shift-click, Shift with the arrows, Apple-A for all. **Clipboard:** Apple-C, Apple-X, Apple-V. **Find:** Apple-F (case-insensitive), Apple-G again, Apple-R replace all. **Apple-L** goes to a line number. **Apple-Z** undoes typing or deleting (again: redo). **Apple-P** prints to `.PRINTER`. Apple-E inserts an e-mail template, Apple-M sends it. Apple-S saves (new texts ask for a path), Apple-N new, Esc closes (asks if changed). Lines end with CR |
| **Date/Time** | Click the clock: month calendar (today in blue), clock face, full date. Arrows change month, up/down change year, H jumps to today, "Change…" sets the clock |
| **Calculator** | 16 digits. Digits, `+ - * /`, Return or `=`, `%`. W square root, Q square, R 1/x, ! factorial, P pi, N sign, memory keys. Esc clears, Esc twice closes. **Scientific:** F switches the top row to sin, cos, tan (degrees), ln, log and x^y; keys S, O, T, L, G, Y, and X for e to the x |
| **Sticky Note** | Start > Programs > Tools > Sticky Note. A yellow note at the top right: type, Return for a new line, Delete. Esc saves and closes. The text is kept in `*:SYSTEM:GSOS95.NOTIZ` (saved on Return, Esc and every minute) |
| **Appointments & Alarm** | Start > Programs > Tools > Appointments & Alarm. One line per appointment: `DD.MM. text` (reminder on that day) or `DD.MM. HH:MM text` (at that minute). The alarm is at the bottom: Ctrl-W on/off, up/down arrow ±5 minutes, left/right ±1 hour. At the time a yellow *Reminder* window appears with a beep, even if the appointments window is closed. Saved in `*:SYSTEM:GSOS95.TERMINE` and `GSOS95.WECKER` |
| **Picture viewer** | Double-click a picture ($C0/$C1) in Explorer. Right/down arrow or Space: next picture in the folder, left/up: previous, D: slide show (every 5 seconds), B: edit in Paint, Esc or click: back |
| **FreeCell** | Start > Programs > Games > FreeCell. Game numbers 1–32000 deal exactly as in Windows. Click a card, then its destination; a double-click puts it in a free cell. Several cards move at once as far as free cells and empty columns allow; safe cards go to the foundations by themselves. N new game, R restart, U undo |
| **Hearts** | Start > Programs > Games > Hearts. You against West, North and East with the Windows rules: pass three cards (left, right, across, none), the 2 of clubs leads, follow suit, no hearts led until hearts are broken, no points in the first trick. Hearts 1 point, queen of spades 13; taking all 26 shoots the moon and everybody else gets 26. The game ends at 100 points, lowest score wins. N new game |
| **Pinball** | Start > Programs > Games > Pinball. One table with a dome, launch lane, three bumpers (100 points), two slingshots and three rollover lanes at the top (500 points each; all three: 2000 bonus and a higher multiplier up to x5). Three drop targets on the left (750 each; all three: 5000 points and they pop up again; every second time an extra ball). An outlane beside each return lane drains the ball. During play the mouse pointer stays visible outside the table; a click pauses the game and goes to the window you clicked (the X closes Pinball). Hold and release Space = plunger (longer is stronger), Z or Option = left flipper, / or Apple = right flipper, Esc = pause, N = new game. Three balls; the high score stays until you switch off. |
| **Spider Solitaire** | Start > Programs > Games > Spider Solitaire. 104 cards in ten columns; same-suit descending runs move as a whole, any card goes on one rank higher. A complete king-to-ace run leaves by itself; eight of them win. Click a card (the run from there), then the target column. *Deal* (bottom right) or Space puts one card on every column (none may be empty). 1, 2 or 4 picks the number of suits, U undoes, N starts over. |
| **Battleships** | See [Battleships](#battleships). |
| **Ski Run** | Start > Programs > Games > Ski Run. A SkiFree-style game: left/right arrows steer in five steps, down arrow goes straight (fastest). Avoid trees and rocks; falls cost time. After 2000 m the yeti comes – go straight to escape. Space or click starts, Esc pauses, N new game. |
| **Solitaire** | Klondike as in Windows. Drag cards, double-click sends a card to a foundation, click the stock to draw. N new game, U undo, D draw one/three, A move everything possible |
| **Minesweeper** | 9 × 9 cells, 10 mines. Option-click places a flag. The smiley starts a new game; the best time is saved |
| **CD Player** | audio CDs in SCSI CD-ROM drives (AppleCD SC/150/300/600 and SCSI-2 drives). Space play/pause, arrows change track, S stop, E eject, L next drive, I track names from the Internet (CDDB). An inserted audio CD plays by itself |
| **News** | RSS/Atom feeds as a page (`about:rss`) |
| **Software Archive** | browse and download the Asimov archive (`about:archiv`) |
| **Weather** | forecast for a town (`about:wetter`) |
| **System Monitor** | Start > Programs > System Tools. Processor and speed, memory (total, free, largest block), versions, clock, the use of every memory bank and the cards in the slots. Below that the detected accelerator card: AppleSqueezer (v1, GS, GS Turbo) with core version, speed, RAM/XRAM and whether DMA is possible (its settings are only read), ZipGS with speed in percent, cache size and DMA. A TransWarp GS cannot be detected. The "-" and "+" buttons next to the card (or the - and + keys) change the speed at once: the AppleSqueezer in the steps of its control panel (GS 3/5/8/10/14 MHz, never below 3 MHz; GS Turbo 2.8/7/16/24/48 MHz), the ZipGS in 6.25 % steps. A speed set this way is marked "(set here)" and lasts until reset; when you leave GS/OS95 the stored speed comes back. With the "keep" box ticked GS/OS95 sets the chosen speed again every time it starts (only if the same kind of card is installed); every change with "-"/"+" is then kept as well. T switches the IIgs clock between fast and 1 MHz. The AppleSqueezer's acceleration, RAM and XRAM have no register for use while running: use the card's control panel and Ctrl-Apple-Reset. GS/OS95 never writes the card's flash. The switch "Simulate crashes" is here too. R measures again, C shows the crash dialog now |
| **Task Manager** | Ctrl-Apple-Delete or Start > Programs > System Tools > Task Manager. Lists the open windows, free memory and window count. Arrows select, Return or Delete closes the selected window, Esc closes the Task Manager |
| **Back up drive** | Start > Programs > System Tools > Back up drive. Lists the drives with a volume. Right arrow chooses the target: a file *:ABBILDER:NAME.PO (ProDOS image, free blocks take no space) or an image on the AppleSqueezer SD card. Return writes the image. Z followed by Y (or J) restores the image onto the selected drive (never the startup drive); restart afterwards |
| **Speed per program** | Text file *:SYSTEM:GSOS95.TEMPO, one line per program: `NAME=MHz` (file name without path, speed such as 2.8, 7, 16, 24 or 48). When such a program starts, GS/OS95 first sets the AppleSqueezer to that speed; back in GS/OS95 the stored speed applies again. Lines starting with `;` are comments; the file shipped contains only examples |
| **Pictures on HDMI** | Experimental, only AppleSqueezer GS Turbo from core 27 with graphics. Double-click a .BMP file (256 colours, 320 pixels wide, 200 lines or more, uncompressed): the picture appears in full colour on the card's HDMI output while the IIgs monitor keeps showing the desktop. Right arrow or Space shows the next .BMP in the same folder, Left arrow the previous one (wrapping around), any other key switches back. Sample pictures: folder HDMI.BILDER on the startup drive (Mandelbrot, plasma, sunset, colour chart, colour wheel). Without a suitable card a message appears |
| **HDMI display** | Apple-H (desktop or Explorer) turns on a second screen on the GS Turbo HDMI output: a large clock with seconds, weekday and date, free memory and window count, updated every second. The IIgs monitor carries on as usual. While it is on, IIgs pictures (type $C1, 32 KB) open on HDMI by double-click; after the picture the display returns. GS/OS95 turns it off before starting a program |
| **Screenshot** | Apple-# (Apple-Shift-3) saves the desktop as `*:FOTO01.BMP`, `FOTO02.BMP` … (320 × 200, 256 colours from the 16 IIgs palettes). Open it on a PC or double-click it for HDMI |
| **HDMI: stars and music** | A second Apple-H switches the HDMI display from the clock to a star field (screen saver), a third turns it off. While music plays (Extras > Music), HDMI shows four rainbow level bars, one per channel |
| **Self test** (Extras) | report on build, memory, accelerator, slots and all devices with volume name; for CD drives whether the CD is recognised as CD-ROM; note about a crash log. M also measures RAM disk and SD card, S saves the report as `*:GSOS95.TEST` – please attach it to bug reports. Arrows scroll |
| **Log viewer** (Extras) | shows `*:SYSTEM:GSOS95.LOG` (key 1) or `GSOS95.ABSTURZ` (key 2); K writes both plus the self test as `*:FEHLERBERICHT.TXT` |
| **Music** (Extras) | Player for MOD modules (4 to 12 channels) on the Ensoniq sound chip; Scream Tracker 3 (.S3M) and FastTracker 2 (.XM) modules are converted to a MOD while loading (since 2.1.96). **Left** the file list: folders in [ ], [..] goes one level up, at the top all drives; a click selects, a second click or Return opens the folder or plays the MOD. Next to the list is the scroll bar (since 2.4.0): arrows one line, a click in the track one page, the thumb can be dragged. **Right** a level per channel (green/yellow/red), position/row and volume (0–8). **Buttons:** Play, Stop, Next, Mode (Single / Jukebox = in order / Shuffle, from the folder shown; since 2.4.1: in Jukebox and Shuffle mode Play on a marked folder plays the whole folder; view button: Bars, Scope, Spectrum, Pixels), - and +. Keys: Space stop, N next, M mode, -/+ volume, Delete or Left one level up, Esc stops and closes. Double-clicking a .MOD file in Explorer plays it too. Music keeps playing while you work. **Since 2.1.86:** all ProTracker effects (0 arpeggio, 1/2/3 pitch slides, 4/6 vibrato, 5/A volume slide, 7 tremolo, 8 left/right, 9 sample offset (approximated to 256-byte pages), B/D jumps, C volume, F speed, E1–EE incl. loop, retrigger, cut, delay, pattern delay; E0, E3, EF have no effect), finetune, stereo L R R L, modules with 4, 6 or 8 channels (M.K., 6CHN, 8CHN, OCTA …) and old 15-instrument Soundtracker modules. If the samples do not fit into the sound chip's 64 KB they are halved or quartered when loading (a bit duller). **P** shows the pattern view: the notes around the row being played, like a tracker (4 channels). While music plays a note sits in the tray at the bottom right; click it to open Music. **Chess (since 2.1.90):** Start > Programs > Games > Chess. *Vs. PC*: you play white, the computer answers after a few seconds ("Thinking ..."). *Network*: the opponent is the chat partner; you play white, the board opens by itself on the other IIgs with black at the bottom. Click a piece, then the target square; promotion is always to a queen. *Resign* ends the game, *Flip* turns the board. **Compare files (since 2.1.90):** select two files in the Explorer, Option-click > *Compare*: lines only in the first file in red with "-", only in the second in green with "+". **Since 2.1.89:** a click on the note in the tray opens the **mini player** above the clock: title, position, progress, buttons Pause/Play, Next, Stop and Player (keys Space, N, S, P; Esc only closes the window). In the big player **O** cycles through levels, the **oscilloscope** (waveform of each channel) and (since 2.1.92) the **spectrum**: 16 bands over three octaves, computed from the pitch and level of the channels. **Since 2.1.97:** the S3M/XM **volume column** is kept completely (as a separate layer next to the patterns), even when the same row has an effect. A "Converting to MOD ..." box with a bar is shown while converting. **Since 2.1.96:** **.S3M** (Scream Tracker 3) and **.XM** (FastTracker 2) files are recognised too and converted to a MOD while loading: the first 8 used channels, the first sample of each instrument (8 or 16 bit, 16 bit uses the high byte), pitch via C2SPD or relative note and finetune, XM patterns with a row count other than 64 are split. Most effects are translated to ProTracker effects (speed, jumps, slides, vibrato, volume incl. volume column, fine slides, retrigger, note off); what MOD cannot do (envelopes, panning slides, global volume) is dropped. The original file is not changed. **Since 2.1.95:** in "Shuffle" mode every piece in the folder plays once before the order is reshuffled. **Since 2.1.94:** view and volume are kept across restarts (GSOS95.NET); sound RAM pages 1-7 are saved while playing, used for samples and written back on stop. **Since 2.1.93:** **S** or the **+Spectrum** button shows the spectrum below the bars (bars then half height); the **View** button cycles like O. Opening the mini player hides the big one. **Since 2.1.92:** the note in the tray is always shown (blue while music plays, grey otherwise); without music a click opens the player. Sound: an instrument without a note only switches the sample at the next note (before, pitch and loop were wrong afterwards); samples are packed more densely into sound RAM (58 instead of 52 KB usable, large tables first, a sample only takes its own pages), so samples need to be reduced far less often; samples over 32 KB are halved instead of cut off; all 32 oscillators are enabled. **Chess since 2.1.97:** five levels: *Novice* (depth 1, every second move random), Easy, Medium, Hard and *Master* (after Hard it searches 4 plies deep; if the 90-second limit is not enough, the Hard move is played - without an accelerator a move can take up to two minutes). **Chess since 2.1.95:** when a pawn reaches the last rank, four buttons appear on the right (Queen, Rook, Bishop, Knight; keys Q R B N, German D T L S, Esc cancels). The computer plays its first moves from a small opening book (12 openings, chosen at random). Threefold repetition and 50 moves without pawn move or capture end the game in a draw. **Chess since 2.1.94:** the move list (last 13 moves) is shown on the right, below it the captured pieces per side (W:/B:, Q R B N P). **Save** (key S) stores the game vs. the computer in *:System:GSOS95.SCHACH, **Load** (key L) brings it back (not in network games). **Chess since 2.1.92:** *Undo* (or key U) takes back your move and the computer's reply (up to 40 plies, only vs. the PC); *Level* switches Easy (1 ply search), Medium (2) and Hard (3, much slower without an accelerator). While music plays the screen saver picks **Flying Windows**, whose speed follows the level. **Since 2.1.87:** above the list the buttons **Up** (one level up) and **Drives** (all drives); folders and drives open with one click, a MOD plays on the second click. Files ending in .MOD and Amiga names like MOD.TITLE are recognised, up to 96 entries per folder and modules up to 1.25 MB. Modules with more than 8 channels (e.g. 28CH) are refused with "Too many channels". The sound is fixed: correct pitch for long samples too, loops without gaps; if not everything fits into the sound chip, only the largest sample is reduced. Five original examples are in MUSIK |
| **Magnifier** (Extras) | shows the area around the mouse pointer four times larger; - switches to 2x, + back |
| **Character map** (Extras) | all characters of the system font. Arrows and Return or a click collect characters in the line below, Delete removes the last one, Apple-C or "Copy" puts the line on the clipboard (paste in the Editor with Apple-V) |
| **Themes** (Extras) | Twelve colour schemes on the left (since 2.1.92 also Sunset, Lavender, Ocean, Midnight), wallpapers on the right (IIgs pictures type $C1, 32 KB, in the folder `*:HINTERGRUND`, up to 11) with a preview. A click applies at once and is remembered. Keyboard: Tab or Left/Right switches the list, Up/Down chooses. "(none)" turns the picture off. Nine examples are included: clouds, tiles and since 2.1.92 stars, sunset, mountains, waves, tartan, marble, wood |
| **Startup check** | If GS/OS95 was not left via Shut Down (switched off, crash), a window appears at the next start: S runs ScanDisk, W loads the last known good settings (saved at the last proper shutdown as `GSOS95.PREFS.OK` and `GSOS95.NET.OK`), A never asks again, Esc continues |
| **Net clock** | Clicking the clock opens Date/Time. The box "Net clock" (or key N) sets the clock over the network at every start (otherwise it happens at the first page load). Only with a network card set up; startup then takes a few seconds longer |
| **Weekly backup** | In Back up drive, A turns on the automatic backup for the selected drive and target. At startup GS/OS95 backs up the drive when the last backup is at least a week old and reports the result. A again turns it off |
| **Packing several files** | Multiple selection (Shift/Apple-click, Ctrl+A) and then File > Compress (ShrinkIt): all selected files and folders go into one archive, folders with their name in front |
| **Properties – Details** | New tab next to General: file and aux type, storage type (seedling, sapling, tree, extended), data and resource fork, blocks used, fragments (counted directly on ProDOS volumes: 1 = contiguous) and access rights |
| **Drives** | properties of each volume: file system, used, free, capacity and a Windows 95 style 3D pie chart. Left/right arrow switch volumes. Buttons for ScanDisk and Defrag |
| **ScanDisk** | reads the real ProDOS volume bitmap and shows it as a grid. Since 2.1.92 the buttons **<** and **>** at the bottom left (or Left/Right) choose the drive; before, it was always the startup drive. Then it walks all folders and files and compares the blocks really in use with the bitmap (see [ScanDisk](#scandisk)) |
| **Disk Defragmenter** | checks first like ScanDisk and then, on an error-free ProDOS volume, moves every fragmented file into one piece of free space and packs the disk so the free space lies at the end (see [ScanDisk](#scandisk)); afterwards the grid shows the new layout |
| **Simulated crashes** | off by default. When on, about once every half hour "Program not responding" appears for the window in front ("End Task" closes simple windows, never Notepad or Paint), and rarely the blue screen. Each crash names a different exception, 24-bit address (bank/address, e.g. `E1/5BD0`) and module. Just for fun |

> **CD Player and accelerator cards:** Apple's High-Speed SCSI card transfers data by **DMA**. With
> accelerators that do not support DMA, the CD Player therefore does not work – for example with the
> **AppleSqueezer GS** while acceleration and memory expansion are on. Workarounds:
> - switch the accelerator off while listening to CDs (on the AppleSqueezer GS, "transparent mode"; DMA
>   then works, but without acceleration and extra memory), or
> - run the SCSI card without DMA: it has a **pseudo-DMA mode** in which the processor moves the data
>   itself. Switch it with the DMA switch (DIP switch 1 on the card; the card's manual says which position is
>   "off"). This should work with any accelerator but has not been tested with GS/OS95 yet. Without DMA, hard
>   disks on this card get somewhat slower.
>
> Older **TransWarp GS** cards are DMA-capable only with the "2B" GAL. Other accelerators (e.g. ZipGS) have
> not been tested yet – please report your experience. The same note is in the built-in help (Start > Help).

![FreeCell](screenshots/en/freecell.png) ![Hearts](screenshots/en/hearts.png) ![Pinball](screenshots/en/pinball.png) ![System Monitor](screenshots/en/sysmon.png) ![Drives](screenshots/en/drives.png) ![ScanDisk](screenshots/en/scandisk.png) ![Defrag](screenshots/en/defrag.png) ![Crash](screenshots/en/crash.png)

#### ScanDisk

![ScanDisk with errors](screenshots/en/scandisk_check.png)

ScanDisk (Tools > ScanDisk or the button in the Drives window) checks ProDOS volumes **read only**.
After the pass over the grid it walks the volume directory and all subfolders, reads every file's
index blocks (large files and files with a resource fork too) and ticks off each block in use. Then
it compares that with the volume bitmap and shows:

- **Checked:** number of folders and files
- **Lost blocks:** marked used but not used by any file (wasted space)
- **Cross-linked blocks:** two files share a block (one of them is damaged)
- **In use but marked free:** dangerous – the block may be overwritten by the next write
- **Entries with wrong block count:** the directory entry does not match the file
- **Invalid block pointers:** pointers past the end of the volume or unreadable blocks

Lines with errors are red. Esc or a click cancels.

**Repair (R):** after a check that found errors, the R key fixes what can be fixed safely and checks
again. Blocks in use but marked free are always marked used. Lost blocks are freed and wrong block
counts corrected only when the volume is otherwise intact (no cross-linked blocks, no invalid
pointers, nothing unknown such as a Pascal area) - otherwise blocks of unread parts could be lost. Since 2.2.5 this also holds for the repair pass itself: if a block cannot be read while repairing, nothing is freed, and a file whose blocks could not all be read keeps its block count. A folder that points to itself is reported as a shared block and no longer makes the repair run forever.
When two files share a block, one of them gets its own copy (both then hold the same content; ScanDisk cannot know which file was right). Invalid pointers are left alone. Restart
afterwards. ScanDisk reports write-protected volumes.

**Defragmenting:** checks first and only continues without errors. Every fragmented file (resource
forks included) is copied into one contiguous free area; only then does the
directory entry point to the new place, and then the old blocks are freed. If the power fails in
between, the file is intact; at most lost blocks remain, which ScanDisk frees with R. Then files with room further front move forward (up to four passes). **Since 2.2.2** it then packs the
disk: each gap, from the front, is filled with the largest file further back that fits; if none fits, the
file after the gap moves back and the gap grows. In the end the files sit at the front and the free space
lies in one piece at the end; only before folders, which are not moved, small gaps can remain. The bar
shows the check up to 50 %, joining up to 75 % and then how much of the disk is already without gaps.
Esc stops between two files. Restart afterwards.

**Backup prompt (since 2.1.84):** before R and before defragmenting GS/OS95 asks whether to back up
the drive first. Y opens "Back up drive", N carries on without a backup, any other key cancels. It asks
once per open window.

![Notepad](screenshots/en/notepad.png) ![Date/Time](screenshots/en/calendar.png) ![Solitaire](screenshots/en/solitaire.png) ![Calculator](screenshots/en/calc.png) ![CD Player](screenshots/en/cdplayer.png)

---

## 11. Other applications

The system extension **GSOS95.INIT** (in `*:System:System.Setup`) gives other GS/OS programs the Win95
look as well:

- **Title bars:** title on the left, maximize and X buttons on the right, gray when inactive.
- **Open and Save dialogs** in Explorer style, with "Look in", Up one level and New Folder. Hold Option to
  get Apple's original dialog.
- **Buttons and check boxes** in Win95 style.

To switch it off, remove the file from System.Setup and restart.

**Desk accessories** (Start > Accessories) open in windows with a Win95 title bar. Keys go to the
accessory you clicked last, and Esc closes it.

**GS/OS mode:** Shut Down > F switches to Apple's Finder.

---

## 12. Keyboard shortcuts

| Where | Key | Effect |
|---|---|---|
| everywhere | Tab | Start menu |
| | Apple-Tab | next window |
| | Esc | close window, menu or dialog |
| | Option-Apple-C / Ctrl-Apple-C | blue screen (boss key) |
| Explorer | Return / Apple-Down | open |
| | Delete / Apple-Up | up one level |
| | Ctrl-N / E / D / P | new folder / rename / delete / properties |
| | Ctrl-X / C / V / A | cut / copy / paste / select all |
| | Ctrl-R / Ctrl-L | refresh / eject |
| | Ctrl-Z | undo rename/move (Recycle Bin too; not copy or delete) |
| | View > Two windows | two Explorer windows one above the other (top/bottom half), to copy by dragging (2.1.86) |
| Text fields | Option-arrow | word by word |
| | Apple-arrow, Ctrl-A / Ctrl-E | start / end |
| Notepad | Apple-S / Apple-N / Esc | save / new / close |
| | Apple-arrow, Option-arrow, Ctrl-D | line/page, word, delete right |
| | Shift-arrows, Apple-A | select |
| | Apple-C / X / V / Z | copy / cut / paste / undo |
| | Apple-F / G / R / P | find / again / replace / print |
| | Apple-E / Apple-M | e-mail template / send |
| FreeCell | N / R / U | new game / restart / undo |
| Hearts | N / Esc | new game / close |
| Pinball | Space / Z, Option / /, Apple / Esc / N | plunger / left / right / pause / new game |
| Spider | Space or D / 1, 2, 4 / U / N | deal / suits / undo / new game |
| Ski Run | arrows / Space / Esc / N | steer / go / pause / new game |
| Browser | Ctrl-R / D / B / S / P | reload / bookmark / bookmarks / save / picture to Paint |
| | Left arrow | back |
| Terminal | Apple-F | colour/gray |
| | Apple-D / Apple-U / Apple-Z | receive / send (XMODEM) / send (ZMODEM) |
| | Apple-Esc, Ctrl-] | hang up |

Start > Help shows the complete list.

![Help](screenshots/en/keys.png)

---

## 13. GS/OS95 files

| File | Contents |
|---|---|
| `*:System:GSOS95` | the program |
| `*:System:Start.GS.OS`, `*:System:Boot95`, `*:System:GSOS95.SPL` | boot screen and progress bar |
| `*:System:System.Setup:GSOS95.INIT` | Win95 look for all programs |
| `*:System:GSOS95.PREFS` | settings, windows, shortcuts |
| `*:System:GSOS95.NET` | network, phone book, home page |
| `*:System:GSOS95.LZ` | bookmarks and history |
| `*:System:GSOS95.BIN` | where Recycle Bin items came from |
| `*:System:GSOS95.MAIL` | e-mail and news account (created by `about:email`) |
| `*:Downloads` | downloaded files |

---

## 14. Known limits and tips

- **Browser:** only small 90s-style JavaScript (no `<script src>`, of the DOM only forms and images, up to four timers), CSS only for bold, centring and text colour, JPEG/PNG only through wsrv.nl. Sites made for vintage computers (FrogFind,
  68k.news, wiby.me) work best.
- **https** needs a CoGS or FujiNet, or else a proxy. **SSH** needs a FujiNet.
- **FTP** does not work with the Wi-Fi modem; uploads do not work with the FujiNet. The **web server** needs the Uthernet II or Marinetti.
- **E-mail/news:** passwords are stored in plain text in `*:System:GSOS95.MAIL` and travel
  unencrypted without a CoGS card.
- **ScanDisk** does not fix invalid pointers; the **Defragmenter** does not move folders.
- **HDMI**: the card's 320 × 240 mode is not used (pictures and display are 320 × 200).
- **Other programs:** radio buttons, scroll bars and menus keep Apple's look.
- **5.25" drives** are only read when opened. An empty drive takes about 20 seconds to report "no disk".
- **Memory:** the browser and Paint allocate extra memory when needed (the browser a whole 64 KB bank),
  so more RAM in the IIgs helps.
- **Start without extensions:** hold Shift while booting.

**License:** GS/OS95 is free software under the GNU General Public License version 3 (file `LICENSE` in
the repository). Apple's files on the image (GS/OS, ProDOS, drivers) are not covered.

Have fun with GS/OS95!
