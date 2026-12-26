# GS/OS95 User System Manual

## 1. About GS/OS95

GS/OS95 version 2.18.0 (Build v2.4.12) is a Windows-95-style desktop for the Apple IIgs that replaces the standard GS/OS desktop. It gives you a Start menu, a taskbar, Explorer windows, a Recycle Bin and a Control Panel. On top come a web browser with tabs and JavaScript (with a CoGS card the card itself lays out and draws the pages), a small web server, chat, the GS Messenger with smileys and a Network Neighborhood for several IIgs, e-mail and newsgroups, a terminal for Telnet, SSH, IRC and BBSes, MS-DOS and ProDOS prompts, Notepad, Paint, a scientific Calculator, a CD Player, a music player for Amiga MOD, S3M and XM files, system tools such as ScanDisk with repair, a real Disk Defragmenter, a Device Manager and drive backups, and 21 games from Solitaire and Chess to Tetris, Sudoku and Mahjong. GS/OS95 was created by Marc Golombeck.

The user interface is available in English and German. This manual describes the English interface of Build v2.4.12.

### What you need

| Item | Requirement |
| --- | --- |
| Computer | An Apple IIgs, or an emulator such as GSSquared, KEGS, GSplus or MAME (developed and tested with GSSquared and ROM 3) |
| Disk image | GSOS95_v2410_System.hdv, a 32 MB ProDOS hard disk image |
| Boot drive | In an emulator, mount the image as slot 7, drive 1. On a real IIgs, copy it to a BlueSCSI, CFFA3000, MicroDrive or similar card |
| Network (optional) | Uthernet II, CoGS, FujiNet, a WiFi modem, or any card supported by Marinetti |
| Emulator (optional) | GSSquared 1.0 or newer; older versions drop network packets on long pages |

### Files on the system disk

| File | Purpose |
| --- | --- |
| SYSTEM:GSOS95 | The GS/OS95 desktop program |
| SYSTEM:START.GS.OS | Shows the GS/OS95 boot screen while GS/OS loads |
| SYSTEM:GSOS95.SPL | The boot screen picture (32 KB, type $C1) |
| SYSTEM:BOOT95 | Shows the boot screen right after power-on |
| SYSTEM:SYSTEM.SETUP:SPLASH95 | Small system extension that keeps the boot screen visible while GS/OS loads |
| SYSTEM:GSOS95.LZ | Browser bookmarks, folders and history |
| SYSTEM:GSOS95.MAIL | E-mail and news account (created by about:email) |
| SYSTEM:GSOS95.NOTIZ | The text of the Sticky Note |
| SYSTEM:GSOS95.TERMINE, GSOS95.WECKER | Appointments and alarm time |
| SYSTEM:SYSTEM.SETUP:GSOS95.INIT | System extension that gives all programs Win95-style windows, buttons and Open/Save dialogs |
| SYSTEM:SYSTEM.SETUP:TCPIP | Marinetti 3.0b11 TCP/IP stack (only needed for Marinetti network cards) |
| SYSTEM:GSOS95.PREFS | Your desktop settings |
| SYSTEM:GSOS95.NET | Network settings, home page and BBS phone book (2 KB) |
| SYSTEM:GSOS95.BIN | Where Recycle Bin items came from (last 16 items) |
| Downloads folder | Files downloaded by the browser |
| WEB folder (\*:WEB) | Pages of the web server; created with a sample INDEX.HTML on first start |
| SYSTEM:GSOS95.WEBSRV | The web server folder, if you chose another one |
| SYSTEM:GSOS95.CHAT | Chat partner and your chat name |
| SYSTEM:GSOS95.NETZ | The computers in the Network Neighborhood |
| SYSTEM:GSOS95.LOG, GSOS95.ABSTURZ | Event log; kept as GSOS95.ABSTURZ after a session that did not shut down |
| SYSTEM:GSOS95.PREFS.OK, GSOS95.NET.OK | Last known good settings, saved at every proper shutdown |
| SYSTEM:GSOS95.TEMPO | Speed per program for the AppleSqueezer (examples only) |
| SYSTEM:GSOS95.SCHACH | Saved chess game |
| SYSTEM:GSOS95.ICO | Where you placed the desktop icons |
| SYSTEM:GSOS95.PLS | The music playlist |
| SYSTEM:GSOS95.UI2 | Window shadows, mouse pointer and desktop minis |
| README (LIESMICH) | Version, creator, licence and credits as a text file in the root of the boot volume |
| AUTOSTART folder | Optional: a text document and a piece of music in it open after start-up |
| SYSTEM:DRIVERS:ASRAMDISK | Fixed AppleSqueezer RAM disk driver; switched on when the card is found |
| MUSIK folder | Example music modules |
| HINTERGRUND folder | Wallpapers ($C1 pictures) for Themes |
| HDMI.BILDER folder | Sample BMP pictures for the AppleSqueezer GS Turbo HDMI output |

### About the pictures

Most pictures in this manual are real screenshots of Build v2.4.12 at the IIgs Super Hi-Res resolution of 320 × 200 pixels. They were taken by running the GS/OS95 program from the disk image in the project's own 65816 test emulator, so file names, drive names and the clock show test data. Four pictures are drawn from the GS/OS95 source files instead, because those screens need parts of GS/OS that the test emulator does not provide: the copy progress window, the desk accessory window, the Explorer-style Open dialog and the terminal. Their captions say "illustration".

> **Important for emulator users:** do not change the disk image from outside (for example with a disk-image tool) while it is mounted and the system is running. This can damage the file system.

## 2. Getting started

### Starting the computer

1. Mount GSOS95_v2410_System.hdv as slot 7, drive 1, and start the IIgs.
1. The GS/OS95 boot screen appears right after power-on. It shows clouds, the window logo, "GS/OS 95", "Created by Marc Golombeck", the build number and a loading bar. The bar slows down as it fills while GS/OS loads, and continues without a break when GS/OS95 takes over. The picture was designed by Daniel and is stored in \*:System:GSOS95.SPL; if that file is missing, the older boot screen with the blue gradient is shown.
1. A short start-up chord plays (you can switch it off in Settings > Sound).
1. The desktop appears. Folder windows that were open when you last shut down are opened again.

If you hold **Shift** during start-up, GS/OS starts without system extensions and desk accessories ("No Inits/DAs").

<img src="/home/claude/gs95render/figs225/f001.png" />

*Figure 0: The boot screen of Build v2.4.12, designed by Daniel (loading bar still empty).*

### First look at the desktop

The desktop shows **My Computer**, the **Recycle Bin** and a **Readme** note on the left. The taskbar runs along the bottom of the screen. Double-click **Readme** for version, creator, licence and credits in a window of its own (arrow keys scroll, Space goes down one page).

After every start a **Tip of the day** appears. Switch it off with the box in its window or under **Extras > Themes > Tips**.

<img src="/home/claude/shots2410/desktop.png" />

*Figure 0: The desktop and the taskbar.*

### Using the keyboard

You can use GS/OS95 completely without a mouse.

| Key | Action |
| --- | --- |
| Tab | Open the Start menu |
| Arrow keys | Move the selection in menus, lists and windows |
| Return | Open the selected item or confirm a dialog |
| Esc | Close the dialog, menu, window or desk accessory |
| Apple-Tab | Switch to the next window |

**Start > Help** opens a page that lists all keyboard shortcuts (about:keys).

<img src="/home/claude/gs95render/figs225/f003.png" />

*Figure 0: Start > Help shows all keyboard shortcuts.*

### Editing text fields

Text fields, such as the browser address bar and web forms, have a real cursor.

| Key | Action |
| --- | --- |
| Left / Right arrow | Move the cursor one character |
| Option-Left / Option-Right | Move the cursor one word |
| Apple-Left / Apple-Right, Ctrl-A / Ctrl-E | Jump to the start / end of the field |
| Delete | Delete the character before the cursor |
| Ctrl-D (web forms) | Delete the character after the cursor |

### Autostart

If the root of the boot volume has a folder named **AUTOSTART**, GS/OS95 opens the first text document in it in Notepad and plays the first piece of music in it after start-up.

### Shutting down

1. Choose **Start > Shut Down...**.
1. Click **Shut down**, **Restart** or **Switch to GS/OS mode**, or press **H**, **N** or **F**. **Cancel** or Esc returns to the desktop.
1. After **Shut down**, the screen says "It's now safe to turn off your computer." Press a key or click to restart.

The screen fades out when you shut down. **Switch to GS/OS mode** leaves GS/OS95 and starts the standard GS/OS desktop. The GSOS95.INIT extension stays active there.

<img src="/home/claude/gs95render/figs225/f004.png" />

*Figure 0: The Shut Down dialog.*

<img src="/home/claude/gs95render/figs225/f005.png" />

*Figure 0: The screen after shutting down.*

## 3. The desktop

### Taskbar

The taskbar at the bottom of the screen has four parts:

- **Start button** on the left opens the Start menu (also with Tab).
- **Quick-launch bar** next to it starts common items with one click.
- **Window buttons** in the middle, one for each open window and desk accessory. Click a button to bring its window to the front. Click the button of the active window to minimize it.
- **Tray** on the right with the network icon and the clock.

Every window button shows the small icon of its program; the button of the active window is dithered. When the pointer rests on Start, a quick-launch icon, a window button, the note, the network icon or the clock, a yellow label appears (the date over the clock, the full title over a window button). Balloons over the tray report when the network connects or disconnects and name the next piece when the music moves on. With **Extras > Themes > Hide taskbar** the taskbar disappears when the mouse leaves it and comes back at the bottom edge.

| Quick-launch icon | Opens |
| --- | --- |
| Computer | My Computer |
| Control panel | Settings |
| Window with arrow | Run... |
| Mine | Minesweeper |
| Globe | Internet (web browser) |
| Terminal | BBS phone book and terminal |
| Desktop | Show Desktop: minimizes all folder windows; click again to bring them back |

In the tray, the network icon is **blue** when a network connection is up and **gray** when it is not. Click it to open Settings > Network. Click the clock to open Date/Time with a month calendar and a clock face (see chapter 6).

### Windows

Since Build 2.4.0 GS/OS95 has a new look. Title bars have a dithered gradient: active windows from the title colour to a brighter one, inactive windows from dark grey to grey. Every title bar shows the small icon of its program. Windows open and close with travelling frames, and a minimised window travels to its taskbar button and back. The default button of a dialog (OK, Yes) has a black frame and a dotted focus rectangle.

- **Apple-Tab** switches windows: while the Apple key is held, a bar with the icons of all windows appears; every further Tab selects the next one, and releasing the Apple key brings it to the front.
- An Explorer window released at the left or right screen edge fills that half of the screen; the maximize button restores the old position.
- Program windows reopen where they were last closed, until the next restart.
- While GS/OS95 is busy for more than half a second (loading, copying, network, drives), the mouse pointer becomes a turning hourglass with blue sand. The pointer keeps moving all the time.

<img src="/home/claude/shots2410/feat/apptab.png" />

*Figure 0: Apple-Tab: the bar with all open windows.*

### Start menu

| Item | What it does |
| --- | --- |
| Programs > | The groups Tools, System Tools, Internet, Games, Extras and Brain games, then My Computer and your own programs |
| Documents > | The last 8 documents you opened |
| Accessories > | All desk accessories in \*:System:Desk.Accs |
| Settings | Opens the Control Panel |
| Help | Shows all keyboard shortcuts (about:keys) |
| Run... | Type a path or a program name into the text field and press Return or OK |
| Shut Down... | Shut down, restart or switch to GS/OS mode |

Use the arrow keys to move through the menu. Right arrow opens a submenu, left arrow closes it. A group closes at once when a program starts. A submenu with more than 14 lines scrolls: an arrow appears at its edge; move the mouse to the edge or use the arrow keys.

The **Programs** submenu is grouped. A group opens when you move the mouse over it or press the right arrow.

| Group | Programs |
| --- | --- |
| Tools | Calculator, CD Player, Paint, Notepad, Sticky Note, Calendar & Alarm, Stopwatch, World time, Address book, Converter, Tasks, Piano, Clock |
| System Tools | MS-DOS, ProDOS, System Monitor, Drives, ScanDisk, Disk Defragmenter, Device Manager, Find, Back up drive, Task Manager, Hex viewer, Copy disk, Hardware test |
| Internet | Internet, Terminal, E-Mail, Newsgroups, Software Archive, News, Weather, Web Server, Chat, Network Places, GS Messenger, CoGS Web |
| Games | Minesweeper, Solitaire, FreeCell, Hearts, Pinball, Spider Solitaire, Ski Run, Battleships, Snake, Tetris, Breakout, Maze |
| Extras | Self test, Log viewer, Music (MOD), Magnifier, Character map, Themes, CoGS card, Table |
| Brain games | Chess, Reversi, Connect Four, 2048, Memory, Sudoku, Sokoban, Hangman, Mahjong (since Build 2.4.12) |

You can add up to 12 programs to **Programs**. To add one, Option-click its icon and choose **Add to Start menu**. Choose it again to remove the program. A group holds at most 13 entries, so it always fits on the screen.

<img src="/home/claude/shots2412/start_tools.png" />

*Figure 0: The Start menu with Programs > Tools open, now with thirteen programs.*

<img src="/home/claude/shots2412/start_systools.png" />

*Figure 0: Programs > System Tools, now ending with the Hardware test.*

<img src="/home/claude/gs95render/figs225/f008.png" />

*Figure 0: Start > Run with its text field.*

### Desktop menu

Option-click a free spot on the desktop for the desktop menu:

| Item | Effect |
| --- | --- |
| Tidy up icons | Puts the desktop icons back in their column (and brings Readme back) |
| Date and time... | Opens Date/Time |
| Themes... | Opens Themes |
| Readme | Opens the Readme window |
| Cascade windows | Stacks all open windows from the top left |
| Window shadows | Draws a shadow under every window |
| Change pointer | Switches between three mouse pointers |
| Desktop minis | Shows small boxes with date, time, free memory and the music that plays |

<img src="/home/claude/shots2410/deskmenu.png" />

*Figure 0: The desktop menu, opened with Option-click on the free desktop.*

Desktop icons can be placed freely: drag one to an empty spot, and GS/OS95 remembers the place. The Recycle Bin shows paper as soon as something is in it.

### Desktop shortcuts

You can place up to 6 shortcuts on the desktop.

1. Option-click a file or folder in an Explorer window.
1. Choose **Send to desktop**.

You can also drop a file from an Explorer window on the free desktop to make a shortcut. Shortcuts show the same Finder icons as the file itself (from the icon files in \*:Icons). Double-click a shortcut to open its file or folder. Select a shortcut and press **Del** to remove it; the file itself stays where it is.

### Drives on the desktop

Turn on **Settings > Display > Show drives** to show up to 5 drives in the right-hand column of the desktop. This setting is off by default.

- Double-click a drive to open it. An empty or unformatted drive opens My Computer instead.
- A newly inserted 3.5" disk appears by itself.
- 5.25" drives are shown as "5.25" A" and "5.25" B" without being read.
### Desktop pattern

Choose a background pattern under **Settings > Display > Pattern**: 0 none, 1 dots, 2 checks, 3 diagonal, 4 bricks.

## 4. Working with files

### My Computer and Explorer windows

Double-click **My Computer** to see all drives. Double-click a drive or folder to open it in an Explorer window. You can have up to 6 Explorer windows open at once.

Each Explorer window has a title bar, a menu bar (File, Edit, View, Help), the folder tree on the left, the file area and a status bar that counts the objects.

| Title-bar control | Action |
| --- | --- |
| Minimize (_) | Hide the window; it stays on the taskbar |
| Maximize (square) | Fill the screen; click again to restore. Double-clicking the title bar does the same |
| Close (X) | Close the window. Double-clicking the left end of the title bar also closes it |
| Drag the title bar | Move the window |
| Drag the grip at the bottom right | Resize the window |

| Key | Action |
| --- | --- |
| Apple-Down | Open the selected folder, drive or file |
| Apple-Up or Delete | Go up one level (**View > Up One Level**); the folder you came from stays selected |

Window size, position and view are remembered. Windows that are open when you shut down or start a program are opened again later.

<img src="/home/claude/gs95render/figs225/f009.png" />

*Figure 0: My Computer with the folder tree.*

### Explorer comfort

- Three buttons in the menu row change the view, delete the selection and show its properties; each has a tooltip. The menus open with Option and the underlined letter (F, E, V, H).
- The status line shows the size of the selected files.
- When the pointer rests on a truncated file name, a yellow label shows the full name.
- A letter key jumps to the next entry that starts with it.
- Drag from an empty spot to draw a frame around several icons; a click on an empty spot clears the selection.
- Music modules (.MOD, .S3M, .XM, MOD.name) have their own icon with blue notes.

<img src="/home/claude/shots2410/feat/explorer.png" />

*Figure 0: An Explorer window with the buttons in the menu row and a tooltip.*

### Views and sorting

- **View > Large Icons** shows icons in a grid.
- **View > Details** shows a list with Name, Size (KB) and Type.
- **View > Arrange by Name / Size / Type** sorts the window. Folders always come first.
- **View > Two windows** puts two Explorer windows one above the other, so you can copy by dragging from one to the other.
- **View > Folder tree** turns the tree on or off. The tree shows the path to the current folder, its sibling folders and the other drives. Click an entry to go there. In Details view the tree appears when the window is wide enough, for example when maximized.

A folder can hold up to 400 entries. Long names are shortened with "..". Floppy drives have their own icons in the tree.

<img src="/home/claude/gs95render/figs225/f010.png" />

*Figure 0: View > Two windows: two Explorer windows one above the other.*

<img src="/home/claude/gs95render/figs225/f011.png" />

*Figure 0: Details view with Name, Size and Type.*

### Selecting items

- Click to select one item.
- Shift-click or Apple-click to add items to the selection.
- **Ctrl+A** selects everything in the window.
### Copy, move and delete

| Action | How |
| --- | --- |
| Cut / Copy / Paste | **Edit** menu, or Ctrl+X / Ctrl+C / Ctrl+V |
| Move or copy by mouse | Drag items onto a folder, another window, a drive in My Computer, or the Recycle Bin. Same drive = move, other drive = copy |
| New folder | **File > New Folder** (Ctrl+N) |
| Rename | **File > Rename** (Ctrl+E) |
| Duplicate | **File > Duplicate** makes a copy in the same folder |
| Delete | **File > Delete** (Ctrl+D); the item goes to the Recycle Bin |
| Refresh | **View > Refresh** (Ctrl+R) |
| Undo | **Ctrl+Z** undoes the last rename, move on the same drive or move to the Recycle Bin, even for several files at once. Copying and deleting cannot be undone |

When you drop items onto the **System** folder, GS/OS95 offers to sort control panels, desk accessories, fonts, drivers, tools, FSTs and system extensions into the matching folders (CDevs, Desk.Accs, Fonts, Drivers, Tools, FSTs, System.Setup). **No** puts them directly into System.

The clipboard and drag-and-drop handle up to 16 items at once. During copying, a progress window shows the file name, a bar and "n of m". Click **Cancel**, or press Esc or Apple-period, to stop; a half-copied file is removed.

<img src="/home/claude/gs95render/figs225/f012.png" />

*Figure 0: Option-click on a file opens the context menu.*

<img src="/home/claude/gs95render/figs225/f013.png" />

*Figure 0: Copy progress window (illustration).*

### Drag and drop

While you drag, the outline of the icon follows the mouse and the target under it (folder, drive, Recycle Bin) gets a frame. Holding **Option** when you release copies instead of moving. A file dropped on a program window opens there (Notepad: as text, Music: it plays); a file dropped on the free desktop becomes a shortcut. Drag a drive from the My Computer window onto the Recycle Bin to eject it. A double-click only counts when the mouse does not move, so clicking an icon and dragging it right away always drags.

### Extracting ShrinkIt archives

Double-click a ShrinkIt archive (.shk, .sdk or .bxy) to unpack it. GS/OS95 recognises an archive by its content, so the file type does not have to be right. A folder with the archive's name appears next to it.

- Files keep their subfolders, file type and aux type, including resource forks.
- Disk images inside the archive become a file NAME.PO.
- A window shows the progress; afterwards a key or a click opens the new folder. **Esc** cancels.
- Names are made ProDOS-safe (15 characters, starting with a letter).
- Supported: uncompressed, LZW/1 and LZW/2 (ShrinkIt and GS/ShrinkIt). Old Squeeze archives are skipped.
### Creating ShrinkIt archives

Select one or more files or folders and choose **File > Compress (ShrinkIt)**, also in the context menu. Several selected items go into one archive, folders with their name in front. NAME.SHK appears next to it with all files and subfolders, file type, aux type, dates and resource forks. Compression is LZW/2 like GS/ShrinkIt, so ShrinkIt, GS/ShrinkIt, NuLib2 and CiderPress can open the archive. The window shows the progress and at the end how much smaller it got. **Esc** cancels.

<img src="/home/claude/gs95render/figs225/f014.png" />

*Figure 0: Four files packed into PAKET.SHK, from 83 KB down to 20 KB.*

### Writing disk images to floppies

Double-click a 140 KB or 800 KB disk image (.po, .2mg, .dsk or .do). The window lists the matching drives: removable disks of the same size only, never the drive the image is on. **Write** first warns that everything on the disk will be lost; a second **Write** writes it. Images in DOS 3.3 order (.dsk, .do) are reordered correctly. This turns software from the net into real disks.

<img src="/home/claude/gs95render/figs225/f015.png" />

*Figure 0: An 800 KB image written to a 3.5" disk.*

### Comparing two files

Select two files and Option-click one of them, then choose **Compare**. A window lists the differences like diff: lines only in the first file in red with "-", lines only in the second in green with "+", each with a little context. Binary files are compared byte by byte; identical files are reported as such.

### Context menu

Option-click an item for **Open, Cut, Copy, Delete, Rename, Send to desktop, Add to Start menu** and **Properties**. Option-click an empty area for **Paste, New Folder, Refresh** and **View**.

### Properties

Select an item and choose **File > Properties** (Ctrl+P). The dialog shows name, type, size and modification date.

- Tick **Locked** to write-protect the file.
- Click **Change** to set a new file type and auxiliary type in hex, for example C1/0002.
- For text files, the first lines of the file are shown.
- For pictures (\\$C1, packed \\$C0/0001 and Apple Preferred Format \\$C0/0002), a colour thumbnail is shown.
- The **Details** tab shows file type and aux type, storage type (seedling, sapling, tree, extended), data and resource fork, blocks used, fragments (1 = in one piece) and access rights.

<img src="/home/claude/gs95render/figs225/f016.png" />

*Figure 0: Properties of a Super Hi-Res picture with its colour thumbnail.*

<img src="/home/claude/gs95render/figs225/f017.png" />

*Figure 0: The Details tab of Properties: a fragmented file.*

### Finding files

In an Explorer window, **File > Find...** searches the current folder and its subfolders; **File > Find Next** goes to the next match.

**Find** (Start > Programs > System Tools > Find, or **Apple-F** on the desktop) searches all drives except 5.25" ones. Type part of a name and press Return; Esc stops. Input starting with **#** searches inside text and source files. Return on a hit opens its folder.

<img src="/home/claude/shots2410/find.png" />

*Figure 0: The Find window.*

### Volumes with the same name

GS/OS reaches a volume by its name, so when two volumes share a name (two disk images called MODULES, or one disk seen through two drivers), only the first can be used. Since Build 2.4.10 My Computer lists such a volume only once and shows a hint once per session. Since Build 2.4.12 GS/OS95 offers to rename the second volume (its name plus ".2", ProDOS volumes only) and restarts afterwards; answer No to keep both names.

### Recycle Bin

Deleted items go to the Recycle Bin on the startup disk (hidden folder RECYCLED).

- **File > Restore** (Ctrl+E, also in the context menu) puts selected items back where they came from. GS/OS95 remembers the origin of the last 16 items; others go to the top level of the startup disk.
- **File > Empty Recycle Bin** deletes everything in it permanently. A progress window shows "Deleting:", the name and "x of y". Press Esc or Apple-period, or click **Cancel**, to stop. Hold **Option** to empty the bin without the confirmation question.

<img src="/home/claude/gs95render/figs225/f019.png" />

*Figure 0: The Recycle Bin (empty).*

### Disks

These actions work on drives in My Computer:

| Action | How |
| --- | --- |
| Rename a disk | Select it and press Ctrl+E |
| Erase a disk | **File > Erase Disk...** (Ctrl+D). The startup disk is protected |
| Copy a whole disk | Copy the drive, select another drive of the same size, then Paste. All data on the target is replaced |
| Format a new disk | Double-click an unformatted 3.5" disk or hard disk; GS/OS95 offers to format it as ProDOS |
| Eject | **File > Eject** (Ctrl+L) |

**RAM disks** get their own icon in My Computer, and so do disk images on the AppleSqueezer SD card. An unreadable CD is never offered for formatting.

**CD-ROM drives** always appear in My Computer: a data CD as a drive with a CD icon, an audio CD as "Audio CD" with a music CD icon (double-click opens the CD Player), and an empty drive as "CD drive".

5.25" drives are only read when you open them. An empty 5.25" drive takes about 20 seconds to report that no disk is inserted.

**Screenshot:** Apple-# (Apple-Shift-3) saves the desktop as \*:FOTO01.BMP, FOTO02.BMP and so on (320 × 200, 256 colours), to open on a PC.

## 5. Programs and accessories

### Starting programs

Double-click a program (types S16 and SYS) to start it. When you quit the program, you return to the GS/OS95 desktop. You can also use **Start > Run...**: type a path such as \*:SYSTEM:GSOS95 or just a program name into the text field and press Return. \*: stands for the start volume, and / works instead of :.

- **Documents** open with their program. GS/OS95 reads the icon files in \*:Icons to find the right program and passes the document to it. If the program is not in its usual place, GS/OS95 searches the top level and first folder level of all drives.
- **File > Print** sends a document to its program for printing.
- **BASIC programs** start with a double-click through BASIC.SYSTEM on the startup disk. The path can be at most 64 characters long.
- **ProDOS 8 programs** (type SYS) start normally.
- Program files larger than 128 KB are handled as ProDOS "tree" files.

GS/OS95 shows its own icons for text, pictures, AppleWorks documents, fonts, sounds, desk accessories, control panels, system extensions, drivers, BASIC programs and binary files. **Properties** shows the type in plain words.

### Playing sounds

Double-click a sound file (type $D8) to play it. Music modules (.MOD, .S3M, .XM) play in the Music player (chapter 8). WAV files (.wav, 8 or 16 bit, mono or stereo, up to 512 KB) open the **Media Player** with Play and Stop (Space). GS/OS95 plays system sounds (rSoundSample resources, for example in \*:System:Sounds), 8-bit mono AIFF files at their own sample rate, and raw sound data at 11 kHz.

GS/OS95 also has its own system sounds: a ding for chat messages and invitations, boom and splash in Battleships, and a ta-da when an archive is packed or a disk is written. They are made while playing and take no disk space. With sound off in Settings they stay silent.

<img src="/home/claude/gs95render/figs225/f020.png" />

*Figure 0: The Media Player playing a WAV file.*

### Picture viewer

Double-click a picture, or select it and press Return, to view it full screen. Supported formats: Super Hi-Res \\$C1, packed \\$C0/0001 and Apple Preferred Format \\$C0/0002 with one palette per line. Right arrow, down arrow or Space shows the next picture in the folder, left or up arrow the previous one. **D** starts a slide show (a new picture every 5 seconds), **B** opens the picture in Paint, and Esc or a click returns to the desktop.

### Desk accessories

**Start > Accessories** lists all desk accessories (NDAs) in \*:System:Desk.Accs. Click one to open it. Control panels from other vendors open through the **Control Panels** accessory, or through **Settings > More...**.

- Accessories open in windows with a Win95 title bar. The **X** button or **Esc** closes them.
- Each open accessory gets a taskbar button with its name.
- Keys, including Apple-Z/X/C/V, go to the accessory you opened or clicked last. While an accessory has the keyboard, GS/OS95 windows show a gray title bar. Click a GS/OS95 window to take the keyboard back.
- The normal system arrow is used when the mouse is over an accessory.
- An accessory window whose title bar sticks out past the screen edge keeps the standard frame until it is fully on screen again.

<img src="/home/claude/gs95render/figs225/f021.png" />

*Figure 0: A desk accessory with a Win95 title bar, holding the keyboard focus (illustration).*

## 6. Tools and System Tools

The programs in this chapter are in **Start > Programs > Tools** (Calculator, CD Player, Paint, Notepad, Sticky Note, Appointments & Alarm) and **Start > Programs > System Tools** (MS-DOS, ProDOS, System Monitor, Drives, ScanDisk, Disk Defragmenter, Device Manager, Find, Back up drive, Task Manager).

### Notepad

Notepad edits text files of up to 32,000 characters with word wrap at the window edge. It also opens when you double-click a text file.

| Key | Action |
| --- | --- |
| Arrows, Apple-arrows, Option-arrows | Move by character, to line start/end or by page, by word |
| Shift-arrows, Shift-click, drag, Apple-A | Select text |
| Apple-C / Apple-X / Apple-V | Copy / cut / paste |
| Apple-Z | Undo typing or deleting (again: redo) |
| Apple-F / Apple-G / Apple-R | Find (ignores case) / find again / replace all |
| Apple-P | Print to the printer port |
| Apple-E / Apple-M | Insert an e-mail template / send it (see chapter 12) |
| Apple-S / Apple-N / Esc | Save / new text / close (asks if changed) |
| Delete / Ctrl-D | Delete left / right |

<img src="/home/claude/shots2410/notepad.png" />

*Figure 0: Notepad with a new text.*

### Sticky Note

A yellow note at the top right of the screen. Type, press Return for a new line, and Esc to save and close. The text is kept in \*:System:GSOS95.NOTIZ and saved on Return, on Esc and every minute.

<img src="/home/claude/shots2410/sticky.png" />

*Figure 0: The Sticky Note.*

### Appointments & Alarm

Write one appointment per line: "DD.MM. text" reminds you on that day, "DD.MM. HH:MM text" at that minute. At the time a yellow **Reminder** window appears with a beep, even when the appointments window is closed.

The alarm clock is at the bottom: **Ctrl-W** switches it on or off, up and down arrow change it by 5 minutes, left and right arrow by one hour. Appointments and alarm are saved in \*:System:GSOS95.TERMINE and GSOS95.WECKER.

<img src="/home/claude/shots2410/appts.png" />

*Figure 0: Appointments & Alarm.*

### Date/Time

Click the clock in the taskbar to open a month calendar (today in blue), a clock face and the full date. The arrow keys change the month, up and down arrow the year, **H** jumps back to today, and **Change...** sets the clock. Tick **Net clock** (or press N) to set the clock over the network at every start; this needs a network card and makes the start a few seconds longer.

<img src="/home/claude/gs95render/figs225/f025.png" />

*Figure 0: Date/Time with the month calendar and the clock face.*

### Calculator

The Calculator works with 16 digits (12 are shown). It has the four basic operations, percent, square root, square, 1/x, factorial n! (up to 999!), pi, sign change, and the memory keys MC, MR, M+ and M-. Use the mouse or the keyboard.

Press **F** for the scientific functions: the top row then shows sin, cos, tan (in degrees), ln, log and x^y.

| Key | Action |
| --- | --- |
| Digits, comma or period | Enter a number |
| + - \* / (also :) | Operation |
| Return or = | Calculate |
| % | Percent |
| Delete | Remove the last digit |
| W / Q / R | Square root / square / 1/x |
| ! / P / N | Factorial / pi / change sign |
| F | Switch the scientific row on or off |
| S / O / T / L / G / Y / X | sin / cos / tan / ln / log / x^y / e^x |
| Esc | Clear; press twice to close |

<img src="/home/claude/shots2410/calc.png" />

*Figure 0: The Calculator.*

<img src="/home/claude/gs95render/figs225/f027.png" />

*Figure 0: The scientific row, switched on with F.*

### Paint

Paint draws Super Hi-Res pictures with 16 colours. Choose a tool on the left and a colour at the bottom. Since Build 2.4.12 the Paint window fills the whole screen (drawing area 284 × 144) and cannot be moved.

| Tools |  |
| --- | --- |
| Drawing | Pen, brush, eraser, spray can |
| Shapes | Line, rectangle, filled rectangle, ellipse, filled ellipse |
| Colour | Fill, colour picker (returns to the previous tool afterwards) |
| Text | Click, type, then press Return or click to place it; Esc cancels |

| Key | Action |
| --- | --- |
| S | Save as a $C1 picture; new pictures are named \*:BILD1, \*:BILD2 and so on |
| Z | Undo |
| N | New picture |
| Arrow keys | Move the view |
| Esc | Close; if the picture is unsaved, Paint asks first and a second Esc discards it |

Press **B** in the picture viewer to open the picture shown in Paint. In the browser, **Ctrl-P** opens the first picture of the page in Paint.

<img src="/home/claude/shots2410/paint.png" />

*Figure 0: Paint with the tools on the left and the 16 colours at the bottom.*

### CD Player

The CD Player plays audio CDs in a SCSI CD-ROM drive. It supports the AppleCD SC, SC Plus and CD 150, and the AppleCD 300, 300e, 300 Plus, 600 and other SCSI-2 drives. GS/OS95 detects the command set by itself. The sound comes from the drive's headphone jack or audio outputs. If the track-name server does not answer, GS/OS95 tries a second server once (since Build 2.4.12).

The display shows the track, the time in the track and its length, the total time, the state and the drive name. Below are the buttons previous, play, pause, stop, next and eject, and one button per track (data tracks are gray).

| Key | Action |
| --- | --- |
| Space | Play / pause |
| Return | Play |
| Left / Right arrow | Previous / next track |
| S | Stop |
| E | Eject |
| L | Next CD drive |
| I | Get artist, album and track names from the Internet |
| Esc | Close the window; the CD keeps playing |

When you insert an audio CD, the CD Player opens and starts playing, like AutoPlay. Double-clicking an "Audio CD" or an empty "CD drive" in My Computer opens it too. Buttons briefly show as pressed when you click them.

Track names come from a CDDB server over HTTP. When the network is already running, GS/OS95 looks them up for every new CD by itself; names are remembered for the same CD. The default server is freedb.dbpoweramp.com. Change it in the browser with about:cddb=host; gnudb.gnudb.org needs a real e-mail address, set with about:cddbmail=name@host. about:cddb shows the settings.

If a drive rejects the usual play command, GS/OS95 tries other ones by itself. If nothing works, the first line shows the error, for example "Error $0027 on $47, Sense 05/24/00". Please report that line.

> **CD Player and accelerator cards:** Apple's High-Speed SCSI card uses DMA. With accelerators that cannot do DMA, such as the AppleSqueezer GS with acceleration on, the CD Player does not work; it warns by itself ("Turn off DMA: SCSI switch 1 up"). Turn DMA off on the SCSI card with DIP switch 1 open (up); this is confirmed on real hardware, and the card is only a little slower. Or switch the accelerator off while listening (AppleSqueezer: transparent mode). Older TransWarp GS cards need the "2B" GAL for DMA.

<img src="/home/claude/gs95render/figs225/f029.png" />

*Figure 0: The CD Player playing track 1 of 5.*

### MS-DOS prompt

**MS-DOS** (or about:msdos in the browser) opens a full-screen prompt like in MS-DOS. Drive C: is the startup disk. Up arrow recalls the last command.

| Command | Action |
| --- | --- |
| DIR, CD, CD .., CD \\ | List and change folders |
| TYPE file | Show a text file page by page; Esc stops |
| CLS, COLOR 1E | Clear the screen, set colours |
| DATE, TIME, MEM, VER, ECHO | As in DOS |
| PING [-t] [-n count] host, NSLOOKUP host | Ping a host (with a CoGS card a real ICMP echo, otherwise a connection to port 80), look up a name |
| IPCONFIG [/ALL] (also WINIPCFG) | Card, addresses, DHCP and MAC |
| TRACERT [-h hops] host | Route to a host, one hop per line (CoGS card) |
| PORTCHK host [port] (also TCPING) | Time a connection to a port (CoGS card) |
| MYIP, NETTEST | Local and public address; DNS, TCP and TLS test (any card) |
| HELP NET | List the network commands; Esc or Ctrl-C stops a running one |
| FINGER user@host, WHOIS domain, DICT word | Finger query, domain owner, definition from dict.org |
| CURL address | A web page as text (https needs a TLS card) |
| WEATHER place (also WETTER) | Weather report from wttr.in |
| WIKI term | Start of the Wikipedia article as text |
| NEWS name | Headlines of BBC, HEISE, TAGESSCHAU, SLASHDOT, HN or any feed address |
| TELNET host port, FTP host/path | Open the connection in the terminal or browser |
| TIME /SYNC | Set the clock from the network |
| HELP, EXIT | List commands, back to the desktop |

<img src="/home/claude/gs95render/figs225/f030.png" />

*Figure 0: IPCONFIG /ALL with a CoGS card.*

The prompt never changes files: DEL, COPY, FORMAT and similar commands are harmless. Without a CoGS card PING measures a TCP connection, because the other network cards do not support ICMP; a CoGS card sends a real ICMP echo.

<img src="/home/claude/shots2410/msdos.png" />

*Figure 0: The MS-DOS prompt after DIR.*

### ProDOS prompt

**ProDOS** opens the same full screen with the ] prompt. Paths are written the ProDOS way with "/" and are relative to the prefix.

| Command | Action |
| --- | --- |
| CAT, CATALOG | Directory with name, type, blocks and date, then blocks free, used and total |
| PREFIX | Show the prefix; PREFIX /VOL/DIR or PREFIX DIR sets it |
| -NAME | Run a program (SYS, S16, EXE); GS/OS95 comes back afterwards |
| HOME, HELP, MSDOS, BYE | Clear, help, switch to the MS-DOS prompt, quit |

Anything else gets the proper answer: ?SYNTAX ERROR.

<img src="/home/claude/shots2410/prodos.png" />

*Figure 0: The ProDOS prompt after CAT.*

### System Monitor

Shows the processor and its speed, memory (total, free, largest block), versions, the clock, the use of every memory bank and the cards in the slots. **R** reads the values again; the **Measure** button (or **B**) measures for one second how fast the IIgs really runs, for example "measured 7.9 MHz".

Below that is the **accelerator card**: the AppleSqueezer (v1, GS, GS Turbo) with core version, speed, RAM/XRAM and DMA, or the ZipGS with speed in percent, cache and DMA. A TransWarp GS is shown in the Accelerator page of the Control Panel (see section 9).

| Control | Action |
| --- | --- |
| **-** and **+** (buttons or keys) | Change the speed at once (the same as in Control Panel > Accelerator): the AppleSqueezer in its control-panel steps (GS 3–14 MHz, never below 3 MHz; GS Turbo 2.8–48 MHz), the ZipGS in 6.25 % steps |
| **keep** | Set the chosen speed again every time GS/OS95 starts (same kind of card only) |
| **T** | Switch the IIgs clock between fast and 1 MHz |

When you leave GS/OS95, the stored speed of the card comes back. The AppleSqueezer's acceleration, RAM and XRAM cannot be switched while running; use the card's control panel. GS/OS95 never writes the card's flash. The switch **Simulate random crashes** is here as well (see below); **C** shows the crash dialog right away.

<img src="/home/claude/shots2410/sysmon.png" />

*Figure 0: The System Monitor, here without an accelerator card.*

### Drives, ScanDisk and Disk Defragmenter

- **Drives** shows the properties of each volume: file system, used and free space, capacity and a Windows 95 style 3D pie chart. Left and right arrow switch volumes; buttons start ScanDisk and the Defragmenter.
- **ScanDisk** checks ProDOS volumes. The **<** and **>** buttons (or Left/Right) choose the drive. It walks all folders and files (large files and resource forks too), ticks off every block in use and compares that with the volume bitmap. It reports lost blocks, cross-linked blocks, blocks in use but marked free, entries with a wrong block count and invalid block pointers; lines with errors are red. A progress bar shows how far it is.
- **Repair (R):** after a check that found errors, R fixes what can be fixed safely and checks again. Blocks in use but marked free are always marked used. When two files share a block, one of them gets its own copy. Reads are tried up to three times; if that fails too, "Cannot read the disk" with the error number is shown. Lost blocks are freed and wrong block counts corrected only when the volume is otherwise intact. Since Build 2.2.5 R frees no blocks if any block could not be read during that pass, never changes the block count of a file with a read error, and stops on a folder that points to itself. Invalid pointers are left alone. Restart afterwards. Write-protected volumes are reported.
- **Disk Defragmenter** checks first and only continues on an error-free ProDOS volume. Every fragmented file (resource forks too) is copied into one piece of free space; only then does the directory entry point to the new place and the old blocks are freed, so the file stays readable at every moment. Then files move forward where there is room. Since Build 2.4.8 it really compacts: gaps are closed from the front by moving the file behind them forward block by block, even when there is no contiguous free space anywhere, and files still in pieces are joined using the free area at the end. On hard disks (over 1600 blocks) it asks after N: **Q = quick** or **T = thorough**; thorough compacts everything without gaps, files over 128 KB too, and may take hours. Both show an estimated time left for the current step at the right of the status line. **DOS 3.3 disks** (140 KB) can be defragmented too: the disk is rearranged in memory, checked and written back; an interruption while writing back can damage it, so back it up first. The map shows the true state of every cell (free, partly used, used) while it runs, and Esc stops at any time; the disk is consistent after every single write. Since Build 2.4.10 it also moves the blocks of subdirectories, so a thorough run (and every floppy) really ends without gaps; for a DOS 3.3 disk the map shows the true allocation as soon as the question appears. After a run that moved anything, GS/OS95 shows a message and **restarts** after a key press, because GS/OS keeps blocks it has read in memory and would otherwise look for folders at their old place; after rearranging a DOS 3.3 disk, eject and reinsert it. Before that, since Build 2.2.2, it packed the disk this way: each gap, from the front, is filled with the largest file from further back that fits; if none fits, the file after the gap moves back and the gap grows. In the end the files sit at the front and the free space lies in one piece at the end; only before folders, which are not moved, small gaps can stay. The progress bar shows the check up to 50 %, joining files up to 75 %, and then how much of the disk is already without gaps. Every write is verified. Esc stops between two files. Restart afterwards.
- **Back up first:** before R and before defragmenting, GS/OS95 asks whether to back up the drive. **Y** opens Back up drive, **N** goes on without a backup, any other key cancels.

<img src="/home/claude/shots2410/drives.png" />

*Figure 0: Drives with the 3D pie chart.*

<img src="/home/claude/gs95render/figs225/f035.png" />

*Figure 0: ScanDisk found errors on a test disk and asks about a backup before repairing.*

<img src="/home/claude/gs95render/figs225/f036.png" />

*Figure 0: After repair (R): no errors left.*

<img src="/home/claude/shots2410/defrag.png" />

*Figure 0: The Disk Defragmenter at work, with the map of the disk.*

### Device Manager

Lists the slots with the kind of card (a CoGS card by name) or "internal port", the accelerator and whether DMA is possible, fast start and RAM disk state, and every GS/OS device with type, slot and, for SCSI devices, the drive's identification. Arrows or Space scroll, **R** scans again. Devices without a GS/OS driver do not appear.

<img src="/home/claude/shots2410/devmgr.png" />

*Figure 0: The Device Manager.*

### Task Manager

**Ctrl-Apple-Delete** or System Tools > Task Manager lists the open windows, free memory and the window count, and since Build 2.4.10 a load history of the last 44 seconds. The arrows select a window, Return or Delete closes it, Esc closes the Task Manager.

Since Build 2.4.12 the Task Manager, the MOD Player, the Clock and World time keep refreshing while another window is in front (in turn, one window per second).

<img src="/home/claude/shots2410/taskmgr_load.png" />

*Figure 0: The Task Manager with four open windows and the load history: the peaks come from starting programs, the plateau from Tetris.*

### Hardware test

**System Tools > Hardware test** (since Build 2.4.12) checks the machine. Press a number to choose a test, Esc goes back.

| Key | Test |
| --- | --- |
| 1 Screen | Full-screen test patterns: colour bars, grid, solid colours, greyscale and border colours; a key shows the next one |
| 2 Memory | Tests every free 64 KB bank with the patterns $55AA, $AA55 and an address pattern, then frees everything; shows total and free memory |
| 3 Input | Key codes with the modifier keys (S C L K O A), mouse, joystick and its buttons |
| 4 Drive | Reads every block of a drive (+ / − choose it, Return starts), counts read errors and shows the speed in KB/s. Nothing is written |
| 5 Chips and ROM | ROM version (01 or 3) with a checksum, measured speed in fast and slow mode, frames per second (50 or 60), the video chip's line counter, the clock, a test of the 64 KB sound RAM (K, only without music), a scale through the sound chip (T) and a speaker test (B) |

<img src="/home/claude/shots2412/hwtest.png" />

*Figure 0: The Hardware test menu.*

<img src="/home/claude/shots2412/hwchips.png" />

*Figure 0: Hardware test, page 5 "Chips and ROM" (in the test emulator, which has no sound RAM).*

### Back up drive

Lists the drives with a volume. The right arrow chooses the target: a file \*:ABBILDER:NAME.PO (a ProDOS image in which free blocks take no space) or an image on the AppleSqueezer SD card. Return writes the image. **Z** followed by **Y** restores the image onto the selected drive (never the startup drive); restart afterwards. **A** turns on a weekly automatic backup for the selected drive and target: at start-up GS/OS95 backs up the drive when the last backup is a week old and reports the result.

<img src="/home/claude/shots2410/backup.png" />

*Figure 0: Back up drive with a file as target.*

### RAM disk and AppleSqueezer

- **RAM disks** get their own icon. When shutting down, GS/OS95 backs up the RAM disk (on by default, key **A** in the Device Manager): block by block to RAMDISK.PO on the AppleSqueezer SD card if that file exists, otherwise only new and changed files to \*:RAM.SICHERUNG. At the next start the backup comes back if the RAM disk is empty. **S** backs up at once. An empty RAM disk never overwrites a backup; switching off without shutting down loses the changes since the last backup. The Shut Down dialog reminds you of this.
- **AppleSqueezer GS** (core 7 or newer): GS/OS95 ships a fixed version of the card's RAM disk driver and switches it and the SD card driver on when it finds the card; the 32 MB RAM disk appears after the next restart. In the Device Manager, **G** chooses 32 MB (ProDOS) or 224 MB (HFS), **M** measures RAM disk and SD card speed, and **Q** turns on fast start, which keeps a copy of GS/OS95 on the RAM disk so programs return faster.
- **Speed per program:** the text file \*:SYSTEM:GSOS95.TEMPO holds lines like APPLEWORKS.GS=7 (program name and MHz). When such a program starts, GS/OS95 first sets the AppleSqueezer to that speed. Lines starting with ; are comments.
- **HDMI** (AppleSqueezer GS Turbo, core 27 or newer, experimental): **Apple-H** shows a large clock with date, free memory and window count on the card's HDMI output while the IIgs monitor carries on; a second Apple-H shows a star field, a third turns it off. While music plays, HDMI shows four level bars. Double-clicking a .BMP picture (256 colours, 320 pixels wide) or, while the display is on, a \\$C1 picture shows it on HDMI; the arrow keys or Space step through the folder. Sample pictures are in HDMI.BILDER.
### Startup check

If GS/OS95 was not left through Shut Down (switched off or crashed), a window appears at the next start: **S** runs ScanDisk, **W** loads the last known good settings from the last proper shutdown, **A** never asks again, Esc continues. Important events go to the log \*:SYSTEM:GSOS95.LOG; after a session without shutdown it is kept as GSOS95.ABSTURZ.

<img src="/home/claude/gs95render/figs225/f041.png" />

*Figure 0: The startup check after the IIgs was switched off without shutting down.*

### Simulated crashes

Off by default; switch it on in the System Monitor. Then, about once every half hour, "Program not responding" appears for the window in front. **End Task** closes simple windows, never Notepad or Paint. Rarely you get the blue screen instead. Each crash names a different exception, 24-bit address (for example E1/5BD0) and module. Just for fun.

<img src="/home/claude/gs95render/figs225/f042.png" />

*Figure 0: "Program not responding", a simulated crash.*

### Boss key

Press **Option-Apple-C** (or **Ctrl-Apple-C** in emulators without an Option key) to show a Windows 95 style blue screen. Nothing actually crashes: press any key or click to get the desktop back.

<img src="/home/claude/gs95render/figs225/f043.png" />

*Figure 0: The blue screen shown by the boss key.*

## 7. Games

The action and card games are in **Start > Programs > Games**; since Build 2.4.12 the thinking games are in their own group **Brain games**. Since Build 2.4.11 most games play sounds (Minesweeper, Solitaire, FreeCell, Hearts, Spider, Chess, Snake, Tetris, Pinball, Ski Run and the new games); the sound switch in the settings applies to them too.

<img src="/home/claude/shots2412/start_games.png" />

*Figure 0: The Games group in the Start menu, now with Breakout and Maze; every game has its own icon.*

### Solitaire

Klondike as in Windows. Drag cards with the mouse; a double-click sends a card to a foundation, and a click on the stock draws. You can draw one or three cards. Undo, score and time (with a time bonus) are included, and the cards bounce when you win.

| Key | Action |
| --- | --- |
| N | New game |
| U or Ctrl-Z | Undo |
| D | Draw one / three cards |
| A | Move everything possible to the foundations |
| Space | Draw from the stock |
| Esc | Close |

<img src="/home/claude/shots2410/solitaire.png" />

*Figure 0: Solitaire.*

### FreeCell

Game numbers 1 to 32000 deal exactly as in Windows. Click a card, then its destination; a double-click puts it in a free cell. Several cards move at once as far as free cells and empty columns allow, and safe cards go to the foundations by themselves. **N** new game, **R** restart, **U** undo.

<img src="/home/claude/shots2410/freecell.png" />

*Figure 0: FreeCell, deal #23456.*

### Hearts

You play against West, North and East with the Windows rules. Pass three cards (left, right, across, none); the 2 of clubs leads; follow suit; no hearts are led until hearts are broken; no points in the first trick. Each heart counts 1 point, the queen of spades 13. Taking all 26 points shoots the moon, and everybody else gets 26. The game ends at 100 points; the lowest score wins. **N** starts a new game.

<img src="/home/claude/shots2410/hearts.png" />

*Figure 0: Hearts against three computer players.*

### Spider Solitaire

104 cards in ten columns. Same-suit descending runs move as a whole, and any card goes on one rank higher. A complete run from king to ace leaves by itself; eight runs win. Click a card (the run from there), then the target column. **Deal** (bottom right) or Space puts one card on every column; no column may be empty. **1**, **2** or **4** picks the number of suits, **U** undoes, **N** starts over.

<img src="/home/claude/shots2410/spider.png" />

*Figure 0: Spider Solitaire.*

### Pinball

One table with a dome, a launch lane, three bumpers (100 points), two slingshots and three rollover lanes at the top (500 points each). All three lanes give 2000 bonus points and raise the multiplier, up to x5. On the left are three drop targets (750 points each); knock down all three for 5000 points, and every second time for an extra ball. An outlane beside each return lane drains the ball. You have three balls; the high score stays until you switch off.

During play the mouse pointer stays visible outside the table. A click pauses the game and goes to the window you clicked; the **X** closes Pinball.

| Key | Action |
| --- | --- |
| Space (hold and release) | Plunger; holding longer shoots harder |
| Z or Option | Left flipper |
| / or Apple | Right flipper |
| Esc / N | Pause / new game |

<img src="/home/claude/gs95render/figs225/f049.png" />

*Figure 0: Pinball with the three drop targets on the left.*

### Ski Run

A SkiFree-style downhill run. Left and right arrow steer in five steps, down arrow goes straight (fastest). Avoid trees and rocks; falls cost time. After 2000 m the yeti comes, so go straight to escape. Space or a click starts, **Esc** or a click pauses, **N** starts a new game.

<img src="/home/claude/gs95render/figs225/f050.png" />

*Figure 0: Ski Run.*

### Minesweeper

Start Minesweeper from the quick-launch bar or **Start > Programs > Games**. The board has 9 × 9 cells and 10 mines.

- Click a cell to uncover it. The first click never hits a mine, and empty areas open by themselves.
- **Option-click** (or Apple-click) places a flag.
- The left counter shows mines minus flags; the right counter shows seconds.
- Click the **smiley** to start a new game. Your best time is saved.
- Minesweeper has its own taskbar button and can be minimized. Esc closes it.

<img src="/home/claude/shots2410/mines.png" />

*Figure 0: Minesweeper.*

### Battleships

**Start > Programs > Games > Battleships** plays against the computer. From the Network Neighborhood (**Game**) you play against a second IIgs. Each side has five ships (5, 4, 3, 3 and 2 cells), placed at random. Click the right grid to fire: white is water, red a hit, black a sunk ship. After a hit you fire again. An invited player gets the game brought to the front with a beep, and the inviting player starts. **New game** starts over.

<img src="/home/claude/shots2410/battleships.png" />

*Figure 0: Battleships against the computer.*

### Chess

**Start > Programs > Brain games > Chess.** **Vs. PC**: you play white and the computer answers after a few seconds ("Thinking ..."); it opens with moves from a small book of 12 openings. **Network**: the opponent is your chat partner; the board opens by itself on the other IIgs with black at the bottom. Click a piece, then the target square. When a pawn reaches the last rank, choose Queen, Rook, Bishop or Knight (Q R B N). Threefold repetition and 50 moves without a pawn move or capture end in a draw. Since Build 2.4.11 a red frame marks a king in check.

| Button or key | Action |
| --- | --- |
| Undo (U) | Take back your move and the computer's reply (up to 40 half-moves, only against the PC) |
| Last move | The computer's last move blinks as a yellow frame for a few seconds |
| Level | Novice, Easy, Medium, Hard or Master. Novice plays every second move at random; Master thinks one half-move deeper within a time limit. Hard and Master are much slower without an accelerator |
| Save (S) / Load (L) | Store the game in \*:System:GSOS95.SCHACH and bring it back (not in network games) |
| Flip / Resign | Turn the board / give up |

The move list (last 13 moves) and the captured pieces are shown on the right.

<img src="/home/claude/shots2410/chess.png" />

*Figure 0: Chess against the computer.*

### Snake and Tetris

**Snake** (Games): eat, grow and do not bite yourself. The arrows steer, Space starts and pauses.

**Tetris** (Games, Build 2.4.10): a 10 × 18 field with the seven classic pieces. The arrows move and rotate, Space drops, P pauses. Clearing 1, 2, 3 or 4 rows gives 40, 100, 300 or 1200 points times the level; every 10 rows the level goes up.

Since Build 2.4.12 GS/OS95 keeps the **best scores** of Snake, Tetris, 2048, Memory, Pinball and Breakout in \*:System:GSOS95.HSC.

<img src="/home/claude/shots2410/tetris.png" />

*Figure 0: Tetris.*

### Breakout and Maze

**Breakout** (Games, Build 2.4.12): move the paddle with the mouse or the arrows, Space launches the ball. Four wall patterns take turns: full, checkerboard, pyramid and columns.

**Maze** (Games, Build 2.4.12): eat all the dots in the maze while two chasers hunt you; the arrows steer. You have three lives, and every round gets a little faster.

<img src="/home/claude/shots2412/breakout.png" />

*Figure 0: Breakout.*

<img src="/home/claude/shots2412/maze.png" />

*Figure 0: Maze.*

### Brain games

The group **Start > Programs > Brain games** (Build 2.4.12) holds Chess and eight more thinking games.

<img src="/home/claude/shots2412/start_brain.png" />

*Figure 0: The Brain games group.*

| Game | How to play |
| --- | --- |
| Reversi | Click a square to place a disc and turn the opponent's discs. N starts a new game, 2 switches to two players at one IIgs |
| Connect Four | You are red: click a column. The computer looks two moves ahead and sees double threats. N new game, 2 two players |
| 2048 | The arrow keys slide all tiles; equal tiles merge. N new game |
| Memory | Turn two cards at a time and find the pairs with as few tries as possible |
| Sudoku | Six puzzles, shuffled each time. 1–9 sets a digit, 0 clears it; wrong digits turn red. N new puzzle |
| Sokoban | Push all boxes onto the marked squares in five levels. Arrows move, U takes a move back, R restarts, N/P next and previous level |
| Hangman | Type letters to find the word (20 words per language); seven mistakes and the game is lost. Return starts a new word |
| Mahjong | 84 tiles: remove free pairs of equal tiles. H shows a pair, M shuffles the rest, N deals anew. Not every deal can be solved |

<img src="/home/claude/shots2412/reversi.png" />

*Figure 0: Reversi.*

<img src="/home/claude/shots2412/connect4.png" />

*Figure 0: Connect Four.*

<img src="/home/claude/shots2412/n2048.png" />

*Figure 0: 2048.*

<img src="/home/claude/shots2412/sudoku.png" />

*Figure 0: Sudoku.*

<img src="/home/claude/shots2412/sokoban.png" />

*Figure 0: Sokoban.*

<img src="/home/claude/shots2412/mahjong.png" />

*Figure 0: Mahjong.*

## 8. Extras

The **Start > Programs > Extras** group holds tools for testing and for fun.

<img src="/home/claude/shots2412/start_extras.png" />

*Figure 0: The Extras group.*

### Self test

A report on the build, memory, accelerator, slots and all devices with their volume names; for CD drives whether the CD is recognised as CD-ROM. **M** also measures RAM disk and SD card, **S** saves the report as \*:GSOS95.TEST. Please attach it to bug reports.

<img src="/home/claude/shots2410/selftest.png" />

*Figure 0: The self test report (in the test emulator).*

### Log viewer

Shows \*:SYSTEM:GSOS95.LOG (key 1) or GSOS95.ABSTURZ (key 2). **K** writes both together with the self test into \*:FEHLERBERICHT.TXT, ready to send.

### Music

A player for Amiga music modules on the Ensoniq sound chip. It plays in the background while you work.

- **Formats:** MOD with 4, 6 or 8 channels (M.K., 6CHN, 8CHN, OCTA, old 15-instrument modules) and all ProTracker effects; **S3M** (Scream Tracker 3) and **XM** (FastTracker 2) are converted to a MOD while loading (up to 8 channels, first sample per instrument; envelopes and panning are dropped). Modules up to 1.25 MB; if the samples do not fit into the sound chip's memory they are reduced.
- **File list** on the left: **Up** and **Drives** above it, folders and drives open with one click, a module plays on the second click. Double-clicking a .MOD in Explorer plays it too. Examples are in MUSIK.
- **Display** on the right: a level per channel, position and volume. **O** or **View** cycles through levels, oscilloscope and spectrum; **S** or **+Spectrum** adds the spectrum below the bars; **P** shows the pattern view like a tracker.
- **Buttons and keys:** Play, Stop (Space), Next (N), Mode (M: Single, All, Shuffle; Shuffle plays every piece once), - and + for the volume. View and volume are remembered.
- While music plays, a blue note sits in the tray; click it for the **mini player** above the clock (Pause/Play, Next, Stop, Player). The screen saver then shows Flying Windows, which follow the music.

<img src="/home/claude/gs95render/figs225/f056.png" />

*Figure 0: Music playing a module with the level bars.*

### Music since Build 2.2.8

Since Build 2.4.10 the window is called **MOD Player** and carries a note icon. Samples just above a power of two are spread over two sound-chip tables and long loops are slightly compressed, so tunes like MEGAMIX90II (42 KB) fit into the sound RAM unchanged instead of being halved or streamed.

- **Up to 12 channels:** MOD files with 10CH and 12CH tags and XM/S3M files with more than 8 channels play with one level bar per channel (1–9, A, B, C).
- **Better sound:** XM volume envelopes, key-off and volume-column commands; slides and arpeggios hit the right pitch; loops are interpolated. Samples that do not fit the sound chip's 64 KB stay in main memory and are streamed to the chip while playing ("S4" after Volume = four samples are streamed); the tick comes from the sound chip.
- **Jukebox:** mark a folder and choose Play; in Jukebox or Shuffle mode the whole folder plays piece after piece.
- **Playlist:** press **L** in the music window or drop pieces from the Explorer on it (up to 16, across folders). "List 2/5" appears next to the volume; a click on it clears the list. The list survives a restart.
- **Views:** bars, spectrum, oscilloscope and **Pixels** (the spectrum as luminous dots in 49 columns with peak hold). A thin progress line under the display shows the position; a click on it seeks. The playing time is shown next to it.
- The small player over the tray note has a volume slider you can click and drag.

<img src="/home/claude/shots2412/music.png" />

*Figure 0: The MOD Player with the level bars and the Stream check box.*

**Since Build 2.4.11 and 2.4.12:**

- The crash "Unclaimed Sound Interrupt 08FF" with large tunes on real hardware is fixed.
- All large samples are streamed (four to eight channels at a time at most), which sounds better than shrinking them. The check box **Stream** right of − and + (or key **T**) switches streaming off and on; it takes effect with the next tune. The player checks on opening whether streaming works on this machine.
- Key **I** shows a balloon with how the tune is played ("n reduced, n streamed, n split" or "Fits into the sound RAM unchanged") and the reason when samples had to be reduced.
- The file list is sorted alphabetically, folders first. The marks V (reduced) and S (streamed) follow the file name.

### Small programs

Since Build 2.4.9 GS/OS95 has grown many small programs. Each sits in its Start menu group with an icon of its own:

| Program | Where | What it does |
| --- | --- | --- |
| Stopwatch | Tools | A stopwatch with Start, Stop and Reset; M switches to a countdown timer (+ / - set the minutes) that rings when the time is up. Both keep running in the background and with the window closed |
| Hex viewer | System Tools | Shows the selected file, or one dragged onto the window, in hex and ASCII; D shows the blocks of a drive. Arrows page, A/E jump to start and end |
| Copy disk | System Tools | Copies a floppy to another one, also with a single drive (insert source and target in turn) |
| World time | Tools | The time in eight cities from Los Angeles to Sydney; + and − set your own zone, which is remembered |
| Address book | Tools | Up to 48 entries in \*:System:ADRESSEN.DAT. N new, Return edit (Return moves to the next field, Esc finishes), Del delete, M writes an e-mail to the selected entry |
| Converter | Tools | Type a number (digits, point, minus; C clears) and see it converted at once: kilometres and miles, metres and feet, centimetres and inches, kilograms and pounds, litres and US gallons, °C and °F |
| Tasks | Tools | A to-do list with 10 entries in \*:System:AUFGABEN.DAT. N new, Return edit, Space ticks off, Del removes finished tasks |
| Piano | Tools | One octave on the sound chip: keys A–K and W E T Z U, or click the keys |
| Clock | Tools | An analogue clock with hands |
| Snake, Tetris, Breakout, Maze | Games | See chapter 7 |
| Table | Extras | Four columns and twelve rows with a sum per column, saved in \*:System:TABELLE.DAT. Arrows move, typing or Return writes, Del clears |
| CoGS card | Extras | Temperature, supply voltage, uptime, serial number and the last TLS session of a CoGS card, depending on its firmware |

<img src="/home/claude/shots2410/hexv.png" />

*Figure 0: The Hex viewer showing the blocks of a drive.*

<img src="/home/claude/shots2410/swatch.png" />

*Figure 0: The Stopwatch.*

<img src="/home/claude/shots2412/worldtime.png" />

*Figure 0: World time.*

<img src="/home/claude/shots2412/addrbook.png" />

*Figure 0: The Address book.*

<img src="/home/claude/shots2412/piano.png" />

*Figure 0: The Piano.*

<img src="/home/claude/shots2412/clock.png" />

*Figure 0: The Clock.*

<img src="/home/claude/shots2412/table.png" />

*Figure 0: The Table with a sum per column.*

### Magnifier

Shows the area around the mouse pointer four times larger; **-** switches to 2x, **+** back to 4x.

### Character map

All characters of the system font. Arrows and Return or a click collect characters in the line below, Delete removes the last one, Apple-C or **Copy** puts the line on the clipboard (paste it in Notepad with Apple-V).

<img src="/home/claude/shots2410/charmap.png" />

*Figure 0: The Character map.*

### Themes

Twelve colour schemes on the left, wallpapers on the right (IIgs pictures, type \\$C1, in the folder \*:HINTERGRUND, up to 11) with a preview. A click applies at once and is remembered. Tab or Left/Right switches the list, Up/Down chooses, "(none)" turns the picture off. Nine wallpapers are included, from clouds and tiles to marble and wood.

<img src="/home/claude/shots2410/themes.png" />

*Figure 0: Themes with the colour schemes, the wallpapers and the switches.*

<img src="/home/claude/gs95render/figs225/f059.png" />

*Figure 0: The desktop with the tiles wallpaper.*

## 9. Settings (Control Panel)

Open the Control Panel with **Start > Settings**, the quick-launch icon, or by clicking the clock or network icon. Every page can be used with the arrow keys, Return and Esc.

<img src="/home/claude/shots2410/ctrl.png" />

*Figure 0: The Control Panel, with the CoGS icon.*

| Page | Settings |
| --- | --- |
| Display | Desktop colour, border colour, Pattern (0–4), Saver (minutes), Show drives |
| Mouse | Double-click speed (slow to fast), Fast mouse (takes effect at once) |
| Date/Time | Day, month, year, hour and minute of the system clock |
| Sound | Volume, pitch, Startup sound on/off |
| Language | Switches the interface between English and Deutsch |
| Network | Network card and addresses (see section 11) |
| More... | Opens the standard control panels for third-party control panels |
| Accelerator | The accelerator card found and every setting it allows while running (since Build 2.2.2, see below) |
| CoGS | Status, Wi-Fi, drives, clock and network tools of a CoGS card (since Build 2.2.4, see below) |

Display, mouse, clock and sound values are stored in battery RAM. Desktop options such as pattern and "Show drives" are stored in GSOS95.PREFS.

### Accelerator

**Control Panel > Accelerator** shows the accelerator card that GS/OS95 found and all the settings it can change while the computer runs. At the top are the card, its speed with the **-** and **+** buttons (or the - and + keys), the check box **Set this speed at startup** and whether DMA is possible, which matters for CDs on a SCSI card. At the bottom is the IIgs clock: **Toggle** (or T) switches between fast (2.8 MHz) and slow (1 MHz).

<img src="/home/claude/gs95render/figs225/f061.png" />

*Figure 0: The Accelerator page with an AppleSqueezer GS Turbo.*

| Card | What you see and set |
| --- | --- |
| **AppleSqueezer** (v1, GS, GS Turbo) | Speed in the steps of its control panel (GS 3/5/8/10/14 MHz, GS Turbo 2.8/7/16/24/48 MHz), core version, acceleration, RAM and XRAM (shown only), SD card and number of images on it; on the GS Turbo also jumper J2 or "Factory core running" and the **HDMI display** button. **Stored speed** brings back the speed saved in the card's flash; **Update core...** opens the standard control panels, where the card's own control panel lives |
| **ZipGS** | Speed from 6.25 to 100 %, Card enabled, Follow IIgs clock, Paddle, Counter, External and Speaker delay, Cache language card, delay per slot 1–7, cache size. The switches work at once and are set again at the next start |
| **TransWarp GS** | Firmware version, cache, highest speed; speed in the card's steps, Data cache, Slow down while interrupts are off, and **Load card defaults** (the values from its own control panel). The TransWarp GS is found through its firmware; it has not been tested on real hardware yet |

<img src="/home/claude/gs95render/figs225/f062.png" />

*Figure 0: The same page with a ZipGS: every switch of the card.*

The AppleSqueezer keeps acceleration, RAM and XRAM in its flash memory. Its maker advises strongly against writing the flash from other programs, because a mistake can disable the card, so GS/OS95 never does. Change these three in the AppleSqueezer CDA (Ctrl-Apple-Esc, built into the card since core 15 or 26) or in its control panel; they take effect after Ctrl-Apple-Reset. Without an accelerator the page shows "no accelerator found".

### CoGS card

**Control Panel > CoGS** (since Build 2.2.4, contributed by Rob Perissi) shows everything about a CoGS network card on five pages in the style of a Windows 95 property sheet. The card is asked when a page opens and when you click **Refresh**. Without a CoGS card the page says so.

| Page | What it shows and does |
| --- | --- |
| Status | The card, its slot and firmware, the network, Wi-Fi name and signal, IP address, subnet mask, gateway, DNS servers, MAC address and free memory on the card |
| Wi-Fi | The networks the card sees, with lock and signal bars. Pick one, type the password (**Show** displays it) and click **Connect**; the card keeps it. **Scan** looks again |
| Drives | The card's mount table: one row per drive with the address of its disk image (read only) |
| Clock | The card's clock next to the IIgs clock and whether it is set at start-up; **Set clock** copies the card's time to the IIgs |
| Tools | A host field and the network tools **Ping**, **Trace**, **DNS**, **Port**, **My IP** and **Test** (DNS, TCP and TLS in one go); **Run** starts the selected tool |

<img src="/home/claude/gs95render/figs225/f063.png" />

*Figure 0: Control Panel > CoGS: the Status page.*

<img src="/home/claude/gs95render/figs225/f064.png" />

*Figure 0: The Wi-Fi page: pick a network and type its password.*

<img src="/home/claude/gs95render/figs225/f065.png" />

*Figure 0: The Clock page: the card's clock next to the IIgs clock.*

<img src="/home/claude/gs95render/figs225/f066.png" />

*Figure 0: The Tools page after a connection test.*

### Screen saver

The screen saver starts after 1 to 15 minutes without input. It changes between a star field, Mystify-style moving lines, a 3D maze and, since Build 2.4.12, character rain, fireworks and snowfall; while music plays it shows Flying Windows. Set the time under **Display > Saver (min)**. 0 turns it off; this is the default. Press a key or move the mouse to return.

<img src="/home/claude/gs95render/figs225/f067.png" />

*Figure 0: The screen saver with Mystify-style lines.*

### Themes switches

**Extras > Themes** has, besides colour schemes and wallpapers, these switches:

| Switch | Effect |
| --- | --- |
| Animation | Travelling frames when windows open, close, minimise and restore |
| Full drag | Windows move with their contents instead of a frame (slow on an unaccelerated IIgs) |
| Tooltips | Yellow labels over buttons, icons and truncated names |
| Sounds | Off, notices, or all: short tones on opening, closing and messages |
| Tips | Tip of the day after every start |
| Hide taskbar | The taskbar disappears until the mouse reaches the bottom edge |

### Language

The Language page switches GS/OS95 between English and German. The Open and Save dialogs of other programs follow the same language.

<img src="/home/claude/gs95render/figs225/f068.png" />

*Figure 0: The Display page.*

## 10. Win95 look for all programs (GSOS95.INIT)

The system extension GSOS95.INIT in \*:System:System.Setup gives every GS/OS program a Win95 look. It loads when GS/OS starts and stays active in other programs and after **Switch to GS/OS mode**.

| Element | What changes |
| --- | --- |
| Title bars | Title on the left, Maximize and X buttons on the right; inactive windows are gray |
| Push buttons | Gray 3D face, black frame on the default button, sunken when pressed, gray text when inactive |
| Check boxes | White sunken box with a black check mark; gray when inactive |
| Open and Save dialogs | Explorer-style dialogs for every program that uses the standard Open/Save dialogs |
| Close by double-click | Double-clicking the left end of a title bar closes the window |

Restyled controls keep their control IDs, so programs find them as before. It works in 320 and 640 mode and picks the closest colours of the current palette. With a 4-colour palette, title bars are black and buttons get plain black frames.

### Open and Save dialogs

- **Look in** shows the current folder. Click the box to see all drives (My Computer). The button next to it goes up one level.
- The list shows folders first, then files, in alphabetical order.
- **File name**, **Open** or **Save**, and **Cancel** work as in Windows 95.
- When saving you can create a **New Folder**, and you are asked "Replace file?" before a file is overwritten.

| Key | Action |
| --- | --- |
| Arrow keys | Select an entry |
| Return | Open the folder or confirm |
| Esc or Apple-period | Cancel |
| Apple-Up | Go up one level |
| A letter | Jump to the next entry starting with it |

When saving, the first key you type replaces the suggested name. Hold **Option** while a program opens the dialog to get the standard dialog instead. Programs with their own customised dialogs, such as ShrinkIt, keep them.

<img src="/home/claude/gs95render/figs225/f069.png" />

*Figure 0: The Explorer-style Open dialog inside another program (illustration).*

### Turning it off

Move GSOS95.INIT out of System.Setup and restart.

## 11. Networking

GS/OS95 connects to the Internet through six card choices. Open **Settings > Network**, pick the card with the **–** and **+** buttons, and click **Test**.

| Card | How it connects | HTTPS |
| --- | --- | --- |
| Automatic (default) | Tries CoGS, FujiNet, Marinetti (if already connected), Uthernet II, then Marinetti with its own connect | Depends on the card found |
| Uthernet II | Driven directly (WIZnet W5100), DHCP or fixed addresses; default slot 3 | Through a proxy |
| CoGS | Driven directly in any slot except 6; the card brings WiFi/cable, DHCP, DNS and TLS | On the card |
| FujiNet | SmartPort device "NETWORK"; the FujiNet resolves names | On the FujiNet, no proxy needed |
| Marinetti | Uses the Marinetti TCP/IP stack, so any card with a link layer works: Uthernet I, LANceGS, Uthernet II, SLIP/PPP, MacIP, emulators | Through a proxy |
| WiFi modem | WiModem232, Zimodem, WiFi232 or an emulator's virtual modem on port 1 (printer) or 2 (modem), 2400–57600 baud | Through a proxy |

<img src="/home/claude/gs95render/figs225/f070.png" />

*Figure 0: Settings > Network with the card set to Automatic.*

### Network dialog fields

- **Slot** or **Port** of the card; **Baud** rate for the WiFi modem.
- **Get address automatically (DHCP)**, or fixed **IP address**, **Subnet mask**, **Gateway** and **DNS server**. These fields are used only for Automatic and Uthernet II. If DHCP fails, the fixed addresses are used.
- **HTTPS proxy** (host:port) for cards without their own encryption.
- **Test** starts the card and reports, for example, "FujiNet ready", "Marinetti connected" with the IP address, "WiFi modem answers" or "no card".
- With a **CoGS** card (since Build 2.2.4) the dialog shows the card's own addresses, the slot, whether it uses Wi-Fi or cable and the network name. Wi-Fi and the card's other settings are in **Control Panel > CoGS**.

<img src="/home/claude/gs95render/figs225/f071.png" />

*Figure 0: The Network dialog with a CoGS card.*

Settings are stored in \*:System:GSOS95.NET.

Some services need a particular card: FTP works with the Uthernet II, the CoGS, the FujiNet and through Marinetti (uploads not with the FujiNet), and SSH only with the FujiNet, which does the encryption. Encrypted e-mail and news ports need the CoGS. Other cards show a hint.

### Setting up Marinetti

Marinetti 3.0b11 is already installed on the disk image. Set it up once:

1. Open **Settings > More...** and then the **TCP/IP** control panel.
1. Choose your link layer (for example Uthernet, Uthernet II, PPP, SLIP or MacIP) and click **Configure**.
1. In GS/OS95, choose **Marinetti** or **Automatic** as the card.

If you do not need Marinetti, move TCPIP out of System.Setup.

### WiFi modem tips

- GS/OS95 dials ATDThost:port and hangs up with +++ and ATH. The end of a page is detected at "NO CARRIER".
- At high baud rates, turn on hardware flow control in the modem.
- The serial port you use must not be set to AppleTalk in the control panel.
### Network status

- The **network icon** in the tray is blue when connected and gray when not. Click it to open the Network dialog.
- Type about:net in the browser to see the card, IP address, DNS server, how HTTPS is handled, and a connection test to frogfind.com with the time in milliseconds.
### Checking for updates

Type about:update in the browser to check whether a newer GS/OS95 version is available. GS/OS95 loads a small version file from the GitHub repository and shows the result with a link to the download. The page about:net links to the check as well.

Enter the address of the version file once, for example:

about:update=https://raw.githubusercontent.com/NAME/REPO/main/GSOS95-VERSION.txt

The address is stored in GSOS95.NET. Because GitHub uses HTTPS, the check needs a CoGS or FujiNet card, or an HTTPS proxy.

### Updates over the network

On a Mac or PC in the gsos95 folder, run python3 src/tools/updateserver.py. The Network Neighborhood then shows "Update-Server"; when a newer build is offered, its folder says so and **Update** (key U) downloads it. The old program is kept as SYSTEM:GSOS95.ALT; restart afterwards. Only the program is replaced, not the startup files.

### Clock via the Internet

On the first page load after start-up, GS/OS95 sets the IIgs clock from the Internet. A CoGS card is asked for its own clock (since Build 2.2.4), following the card's own setting for automatic time. The Uthernet II asks pool.ntp.org (SNTP). FujiNet, Marinetti and the WiFi modem ask time.nist.gov (Time service, TCP port 37).

The default time zone is Central Europe (UTC+1 with daylight saving time). Change it in the browser address bar:

| Command | Effect |
| --- | --- |
| about:tz=+1eu | UTC+1 with EU daylight saving time |
| about:tz=-5us | UTC−5 with US daylight saving time |
| about:tz=+0 | UTC, no daylight saving time |
| about:tz=off | Do not set the clock |

### Using an emulator

In GSSquared 1.0 or newer, add the Uthernet II with card = "uthernet2". DHCP does not answer there, so the fixed addresses (DNS 1.1.1.1) are used, and the clock always follows the host computer.

FujiNet and the WiFi modem have been tested against simulators, not yet on real hardware.

## 12. Internet browser

Open the browser with the globe in the quick-launch bar or **Start > Programs > Internet**. It runs in its own window with a taskbar button and can be moved, resized, maximized and minimized. The start page links to sites that work without HTTPS: FrogFind, 68k.news, the first web page at CERN, textfiles.com, wiby.me, TheOldNet, NeverSSL, Floodgap (Gopher) and your bookmarks.

The **Start > Programs > Internet** group also opens the Terminal, E-Mail, Newsgroups, the Software Archive, News, Weather, the Web Server, Chat, Network Places and the GS Messenger directly.

<img src="/home/claude/shots2410/start_internet.png" />

*Figure 0: The Internet group in the Start menu, from the web browser to the GS Messenger and CoGS Web.*

<img src="/home/claude/gs95render/figs225/f073.png" />

*Figure 0: The browser with its start page.*

### Pages drawn by a CoGS card

With a CoGS card in the IIgs (since Build 2.2.4), http and https pages are laid out and drawn by the card's own browser engine, the one the CoGS Web program uses: style sheets, JPEG, PNG and GIF pictures and HTTPS with certificate checks on the card. The page appears in GS/OS95's Internet window, and the status bar says "CoGS Web". Links, forms, scrolling, downloads, the address bar, bookmarks and history work as usual; Esc stops loading. about: pages, Gopher, Telnet, IRC and FTP stay GS/OS95's own, and so does every page on a computer without a CoGS card. The disk image also has Rob Perissi's CoGS Web program with a desktop shortcut.

<img src="/home/claude/gs95render/figs225/f074.png" />

*Figure 0: A page laid out and drawn by the CoGS card in the Internet window.*

### Toolbar

| Control | Action |
| --- | --- |
| Back arrow | Previous page; the scroll position is restored |
| House | Home page |
| Address bar | Type an address (for example frogfind.com) or a search term; FrogFind searches for you |
| Reload | Load the page again; the scroll position is kept |
| Star | Add the page to the bookmarks (Ctrl-D) |
| List | Show the bookmarks (Ctrl-B or about:lz) |
| Disk | Save the current page unchanged (Ctrl-S) |

### Keys

| Key | Action |
| --- | --- |
| Up/Down arrow, Space | Scroll |
| Left arrow | Back |
| Ctrl-R | Reload |
| Typing | Jumps into the address bar; Return loads |
| Apple-V | Paste an address into the address bar |
| Ctrl-T / Ctrl-N / Ctrl-W | New tab / next tab / close tab (up to three tabs) |
| Ctrl-F / Ctrl-G | Find on the page / find again (also /word in the address bar) |
| Ctrl-P | Open the first picture of the page in Paint |
| Esc | Cancel loading, skip images, or close the window |

### What pages can show

- HTTP/1.0 with redirects (only to other http and https addresses) and chunked transfer. Up to 16 KB of text is shown at a time; then the page ends with "[Page cut] Read on", which loads the next part. When the server sends the length, the status bar shows the progress in percent.
- Bold headings, paragraphs, lists, indented quotes, tables with measured columns (up to 8 columns and 16 tables per page), <pre> text and rules.
- Umlauts from UTF-8, Latin-1 and Windows-1252, and HTML entities. Styles are hidden (scripts run, see JavaScript below), and so are hidden parts of modern pages (hidden, display:none, aria-hidden).
- Centred text, bold from CSS (font-weight:bold or 700) and text colours (font color, color= and style="color:"), shown in the nearest of the 16 desktop colours. Very light colours are darkened so the text stays readable.
- Blue underlined links; one click follows them. The page title appears in the title bar and taskbar.
- **Images** (up to 8 per page) load after the text and appear in place, up to 120 pixels high, in the 16 desktop colours. GIFs load directly; JPEG, PNG and WebP come through the free wsrv.nl service as small GIFs, even from HTTPS sites without a TLS card. Click an image to see it full size.
- **Tabs**: up to three, each with its own address, history and page. The title shows the tab number, for example "(2/3)".
- **Back** is instant for the last three pages, which are kept in memory.
- **90s extras**: <marquee> scrolls, <blink> blinks, <table border> gets grid lines, and <img align=left> or align=right puts a picture beside the text. The status bar shows the address of the link under the pointer.
- **Address bar shortcuts**: "wiki term" opens the Wikipedia article through FrogFind's reader, "weather place" the weather report.
- **Link menu**: Option-click a link for Open link, Save target and Copy address.
### JavaScript

The browser runs small scripts as found on late-90s home pages: the date and "last modified", greetings, calculators and converters in forms, checks before a form is sent, and menus made of javascript: links. Modern sites with large script libraries do not run; their content is shown without scripts as before.

<img src="/home/claude/gs95render/figs225/f075.png" />

*Figure 0: A 90s-style page with JavaScript.*

| Part | What works |
| --- | --- |
| While loading | <script> blocks run in order; what document.write outputs appears at that spot (HTML tags included). <noscript> is then left out. Scripts in separate files (<script src=...>) are not loaded |
| Events | onclick on links and buttons (also input type=button outside a form), onsubmit on forms (return false stops sending), onload on <body>, onmouseover and onmouseout on links, href="javascript:..." |
| Rollovers | document.NAME.src, document.images[n].src and new Image() swap and preload pictures; pictures fetched once stay in memory |
| Status bar and timers | window.status and defaultStatus; setTimeout, setInterval, clearTimeout and clearInterval (up to four timers) for the classic scrolling status text. Timers run while the browser is the front window |
| Messages | alert, confirm and prompt show a window with OK (and Cancel). Return = OK, Esc = Cancel |
| Language | var, functions (recursive too), if/else, for, while, do, switch, break, continue, return, ? :, typeof, try; numbers with three decimals (7/2 = 3.5, up to about ±2 million), strings, arrays (up to 400 entries), dates |
| Built in | Math (random, floor, ceil, round, abs, min, max, sqrt, pow, PI), string methods (length, charAt, indexOf, substring, substr, slice, toUpperCase, split, replace ...), parseInt, parseFloat, isNaN, escape, navigator, document.title, document.forms, location.href, history.back(), form.submit(), field values and check boxes |

Limits: 16 KB of script text per page and 30,000 steps per run; then the script stops and the page stays. A script with an error is skipped and the rest of the page appears normally. JavaScript needs a free 64 KB memory bank; if none is free, scripts are simply skipped.

### Forms

Text fields, password fields (shown as stars), hidden fields, clickable check boxes and radio buttons, buttons, <select> lists (a click switches to the next choice) and <textarea> (as a one-line field) are supported. Click a field and type; Delete erases. Return or a button sends the form (GET or POST). Esc leaves the field.

A file field (input type=file) takes a path on the IIgs, for example \*:SYSTEM:README. The file is sent as multipart/form-data in 1 KB pieces, so large files work too.

### Downloads and saving

Everything that is not a text page is saved in \*:Downloads:, of any size. The file type is set from the extension (.shk, .bxy, .zip, .2mg, .gif, .txt, .s16, .sys), otherwise \\$06. Names are made ProDOS-friendly: spaces, %20, "_" and "-" become periods, and long names are cut to 15 characters but keep their extension, so "Lode Runner (1983).dsk" becomes Lode.Runner.dsk.

### Bookmarks, history and search

- **Bookmarks**: Ctrl-D adds the current page. about:lz manages them in folders; [x] deletes an entry and [Home] makes it the start page. Bookmarks are stored in \*:System:GSOS95.LZ; older favorites were taken over automatically.
- **History**: about:verlauf lists the last 20 pages.

<img src="/home/claude/gs95render/figs225/f076.png" />

*Figure 0: The bookmarks page (about:lz).*

- **Search engine**: a search term in the address bar goes to FrogFind, wiby.me or DuckDuckGo, whichever you select.
### Cookies

- Session cookies (up to 16) are kept in memory and sent back to the same host, or to subdomains for Domain= cookies. Log-ins, forums and search sites that need cookies work. Cookies are gone when you quit.
### HTTPS

CoGS and FujiNet encrypt HTTPS on the card. For Uthernet II, Marinetti and the WiFi modem, use a proxy on your home network that does the encryption, such as WebOne or Macproxy on a PC or Raspberry Pi. Enter it in **Settings > Network > HTTPS proxy**, or type about:proxy=192.168.1.10:8080. about:proxy= turns the proxy off.

Error pages explain the cause: no card, unknown name, server refused, time-out, HTTP error, or invalid certificate.

### Gopher and Gemini

- **Gopher**: gopher://host/ shows menus, text files, search (type 7) and GIF images (type g); files are saved.
- **Gemini**: gemini:// addresses open through the portal.mozz.us gateway.
### IRC

irc://host/channel runs in the browser window, a little like mIRC. The address bar is the input line and Return sends. irc://name@host/channel logs in with your own nickname (name:password@ also sends a password); otherwise you are GS95 plus four digits. If the nickname is taken, a "_" is added.

- Every line starts with the time: <bob> text in the channel, \* bob waves for actions, \*bob\* for private messages, -bob- for notices.
- Joins, parts, quits, nick changes and topics are shown as sentences. mIRC bold is shown, colour codes are filtered out, and lines that mention your nickname are bold.
- **/nicks** opens a list of everyone in the channel on the right: operators (@) and voiced users (+) first, then alphabetical. Esc closes it.
- Commands: /join #channel, /msg nick text, /me text, /query nick, /nicks, /part, /names, /nick name, /quit [reason]. Anything else is sent as it is. CTCP VERSION and PING are answered.
### FTP

ftp://host/path/ lists a directory as links: [folder] entries, files with their size, and [..] for the folder above. Click a file to download it to \*:Downloads. Without a name the login is anonymous; ftp://name:password@host/ logs in with your account (special characters as %xx, for example @ as %40). FTP works with the Uthernet II, the CoGS, the FujiNet and through Marinetti.

**Uploading** (Uthernet II, CoGS, Marinetti): below every directory listing there is an "Upload a file" field. Type the path on the IIgs and click **Upload**; the file goes into the directory shown.

### Software Archive

**Start > Programs > Internet > Software Archive** (about:archiv) opens the Asimov Apple II archive on the mirror mirrors.apple2.org.za as a plain list: folders in bold, files below, ".." on top. Click a file to download it to \*:Downloads. Write disk images to a disk afterwards by double-clicking them (see chapter 4). Use another mirror with about:archiv=address; about:archiv= restores the default.

### News

**Start > Programs > Internet > News** (about:rss) shows RSS and Atom feeds as a page: the feed name and, for each item, the title, date, up to 200 characters of text and "Read more". The page lists several feeds, including a section "Without https" (BBC News, Slashdot, OSnews, TechTinkering). Type the address of any other feed and bookmark it with Ctrl-D. Most feeds use HTTPS, which needs a CoGS or FujiNet card or a proxy.

### Weather

**Start > Programs > Internet > Weather** (about:wetter) shows a forecast from wttr.in. Type your town once; it is remembered.

### Web Server

**Start > Programs > Internet > Web Server** turns the IIgs into a small web server on your home network. It works with the **Uthernet II** or over **Marinetti**, so also with an Uthernet I, a LANceGS or in an emulator.

<img src="/home/claude/gs95render/figs225/f077.png" />

*Figure 0: The Web Server window.*

1. Click **Start** (or press S or Return). The card comes online and listens on port 80.
1. The window shows the address, for example http://192.168.1.40/. Type it into any browser on the same network.
1. **Stop** ends the server. Closing the window keeps it running.
- Pages live in the folder \*:WEB. If it is missing, the server creates it on first start with a sample INDEX.HTML that you can change in Notepad.
- **Another folder**: click the "Folder:" line, type the path (for example /HARDDISK/HOMEPAGE) and press Return. It is kept in \*:SYSTEM:GSOS95.WEBSRV.
- **Visitor counter**: <!--#counter--> in an .HTML file becomes the visitor number, <!--#date--> the date and time.
- **Guestbook**: /guestbook shows a form and the entries so far; they are kept in GUESTBOOK.TXT in the page folder.
- **Status page**: /status shows time, uptime, requests, visitors, KB sent, free memory, folder and network.
- A folder shows its INDEX.HTML (or INDEX.HTM), otherwise a list of its files with sizes.
- Content types by extension: .html/.htm, .txt, .gif, .jpg, .png, .css, .js. Text files without an extension go out as text, everything else as a download.
- The window counts the requests and shows the last five (method, path, status).
- Limits: one connection at a time, GET and HEAD (POST only for the guestbook), paths only inside the page folder. While a file is being sent, the desktop pauses briefly.
### Chat

**Start > Programs > Internet > Chat** sends short messages from IIgs to IIgs on your network, like WinPopup on Windows 95. When it opens, the card goes online and waits on port 6502. Receiving needs the Uthernet II or Marinetti; sending works with every network card.

<img src="/home/claude/gs95render/figs225/f078.png" />

*Figure 0: A chat between two IIgs.*

- **To**: the other IIgs's address (a host name works too). Your own address is in the "Receiving:" line.
- **Name**: how your messages appear on the other side (default "IIgs").
- Type at the bottom; **Return** or **Send** sends. Up/down arrow or a click switch fields.
- An incoming message brings the window to the front with a beep, even if it was closed. An empty "To:" gets the sender's address, so you can reply at once.
- If the other side cannot be reached, a red line says so and your text stays. **Esc** closes the window; receiving goes on.
### Network Neighborhood

**Start > Programs > Internet > Network Places** opens the Network Neighborhood. It shows every GS/OS95 computer on your network. Opening it makes your own machine visible and looks for the others: with the Uthernet II by a broadcast (answers within about two seconds), with any card by asking saved addresses. Type an address at "Address:" and click **Add** to add one by hand.

<img src="/home/claude/gs95render/figs225/f079.png" />

*Figure 0: The Network Neighborhood with five known computers.*

Reachable computers are black, unreachable ones gray; anyone who chats with you is added too.

<img src="/home/claude/gs95render/figs225/f080.png" />

*Figure 0: Text from Anna arrived in the shared clipboard.*

| Button | Action |
| --- | --- |
| Double-click or **Chat** | Chat with that computer |
| **Folder** | Open its shared folder |
| **Game** | Invite it to Battleships or Chess |
| **Clipbrd** | Send your clipboard text (up to 200 characters) to that IIgs; it is in its clipboard at once |
| **Search** | Look again |

### Shared folders

When the Web Server runs on a IIgs, its folder is shared on the network. **Folder** in the Network Neighborhood opens it like an Explorer window: double-click a folder to open it, Backspace or **Up** goes back. Double-click a file or click **Copy** to fetch it to \*:Downloads with its file type and aux type, so programs, pictures and sounds work too.

<img src="/home/claude/gs95render/figs225/f081.png" />

*Figure 0: The shared folder of another IIgs.*

### GS Messenger

**Start > Programs > Internet > GS Messenger** sends instant messages in the style of an early-2000s messenger. It runs over IRC on the server irc.libera.chat in the channel #gsos95, so it reaches every GS/OS95 user on the Internet, not only your home network. Everyone in the channel is a contact: other GS/OS95 computers as well as people with an ordinary IRC program.

The Messenger uses its own connection, so the browser keeps working at the same time. It works with the Uthernet II, the CoGS and Marinetti; the FujiNet and the WiFi modem have only one connection and cannot be used. If the second connection cannot be opened (for example in GSSquared), it shares the browser's connection. Everything goes unencrypted over port 6667.

<img src="/home/claude/gs95render/figs225/f082.png" />

*Figure 0: GS Messenger before signing in.*

1. Type your **Display name** (up to 16 characters, no spaces; the default is IIgs plus three digits) and press Return or click **Sign in**. The blue header shows the steps: Starting network, Finding server.., Connecting... If something fails, the message appears in red under the button. If the name is taken, a "_" is added.
1. The contact list shows your name and status at the top, then the groups **Online** and **Not online**. The figure in front of each name shows the status: green online, red busy, yellow away, gray gone.
1. Click the blue header to switch your own status: Online, Busy, Away.
1. Choose a contact with the arrow keys or the mouse; double-click, Return or **Message** opens a conversation. **Sign out** ends the connection.

<img src="/home/claude/gs95render/figs225/f083.png" />

*Figure 0: The contact list: Daniel online, Anna away.*

You can close the window and stay signed in: a new message opens its conversation by itself. When someone joins the channel, a small "has signed in" note pops up at the bottom right of the screen with a ding.

**Conversations**

Every contact gets its own conversation window, up to four at a time. The history shows "Daniel says:" and the text; type at the bottom and press **Return** or click **Send**. Below the history it says "Daniel is typing a message." or when the last message came in. Umlauts work in both directions, and long messages are wrapped between whole words.

<img src="/home/claude/gs95render/figs225/f084.png" />

*Figure 0: A conversation with smileys. Long lines wrap at word boundaries; Daniel is typing.*

- **Scrolling back**: each conversation keeps its last 100 lines. The Up and Down arrows or the scroll bar at the right of the history scroll (arrows one line, a click in the bar one page). A new message does not move the view while you read further up; sending your own message jumps back to the end.
- **Nudge** shakes the other person's conversation window and shows "... sent you a nudge." in red (GS Messenger users only; an IRC program shows a CTCP message).
- **Esc** closes the conversation window.

**Sending files**

The **File...** button sends a file to another GS Messenger user (Build 2.2.2 and later).

1. Click **File...**. The conversation shows the files of the startup disk; folders end in ":". Use the arrows, then Return or a second click opens a folder or offers the file. Delete goes up one level, Esc closes the list.
1. The other person sees "Marc wants to send you: NAME (n KB)" with **Accept** and **Decline** (Return or Y, N or Esc). Your window shows "Waiting for accept of: NAME".
1. The file travels in pieces through the IRC server, one line per second, about 11 KB per minute. The status line shows the progress in percent; Esc stops the transfer.
1. Received files go to **\*:EMPFANGEN** with their name (a digit is added if the name exists), file type and auxiliary type. A checksum protects the content; a damaged file is deleted and reported.

<img src="/home/claude/gs95render/figs225/f085.png" />

*Figure 0: Choosing a file to send.*

<img src="/home/claude/gs95render/figs225/f086.png" />

*Figure 0: Daniel offers a picture: Accept or Decline.*

<img src="/home/claude/gs95render/figs225/f087.png" />

*Figure 0: The history after a transfer in each direction.*

Only one transfer runs at a time, and only between GS Messenger users.

**Smileys**

The GS Messenger knows **30 smileys**. Type the shortcut in your message, or click the button with the face between **Nudge** and **File...**: it opens a picker, and a click puts the shortcut into the input field. The conversation window shows the picture in received and in your own messages. The text goes out as typed, so people with an IRC program see the characters. Real emoji from PCs and phones, such as a smiling face, a heart or a thumbs up, arrive as the matching picture.

<img src="/home/claude/gs95render/figs225/f088.png" />

*Figure 0: The smiley picker.*

| Smiley | Type | Meaning |
| --- | --- | --- |
| ![](/home/claude/gs95render/figs225/f089.png) | :-), :), =) | Smile |
| ![](/home/claude/gs95render/figs225/f090.png) | ;-), ;) | Wink |
| ![](/home/claude/gs95render/figs225/f091.png) | :-(, :( | Sad |
| ![](/home/claude/gs95render/figs225/f092.png) | :-D, :D | Big grin |
| ![](/home/claude/gs95render/figs225/f093.png) | :-P, :P | Tongue out |
| ![](/home/claude/gs95render/figs225/f094.png) | :-O, :O | Surprised |
| ![](/home/claude/gs95render/figs225/f095.png) | 8-), B-) | Cool |
| ![](/home/claude/gs95render/figs225/f096.png) | :-S, :S | Confused |
| ![](/home/claude/gs95render/figs225/f097.png) | :'(, ;-( | Crying |
| ![](/home/claude/gs95render/figs225/f098.png) | :-@, :@, >:( | Angry |
| ![](/home/claude/gs95render/figs225/f099.png) | :-\*, :\* | Kiss |
| ![](/home/claude/gs95render/figs225/f100.png) | XD, xD | Laughing |
| ![](/home/claude/gs95render/figs225/f101.png) | :-\|, :\| | Neutral |
| ![](/home/claude/gs95render/figs225/f102.png) | :-$, :$ | Embarrassed |
| ![](/home/claude/gs95render/figs225/f103.png) | O:-), O:) | Angel |
| ![](/home/claude/gs95render/figs225/f104.png) | >:-), >:), 3:) | Devil |
| ![](/home/claude/gs95render/figs225/f105.png) | <3, (l) | Heart |
| ![](/home/claude/gs95render/figs225/f106.png) | </3, (u) | Broken heart |
| ![](/home/claude/gs95render/figs225/f107.png) | (y) | Thumbs up |
| ![](/home/claude/gs95render/figs225/f108.png) | (n) | Thumbs down |
| ![](/home/claude/gs95render/figs225/f109.png) | (#) | Sun |
| ![](/home/claude/gs95render/figs225/f110.png) | (c) | Coffee |
| ![](/home/claude/gs95render/figs225/f111.png) | (f), @}->-- | Flower |
| ![](/home/claude/gs95render/figs225/f112.png) | (g) | Gift |
| ![](/home/claude/gs95render/figs225/f113.png) | (b) | Beer |
| ![](/home/claude/gs95render/figs225/f114.png) | (t) | Telephone |
| ![](/home/claude/gs95render/figs225/f115.png) | (\*) | Star |
| ![](/home/claude/gs95render/figs225/f116.png) | (8) | Music |
| ![](/home/claude/gs95render/figs225/f117.png) | \|-), I-) | Sleepy |
| ![](/home/claude/gs95render/figs225/f118.png) | (^) | Cake |

The nose "-" is optional where two forms are shown. XD only counts at the start of a word. Other combinations stay plain text.

**Error messages when signing in**

| Message | Meaning |
| --- | --- |
| No network card. | No supported network card was found |
| Card: one connection | The card cannot open a second connection (FujiNet, WiFi modem) |
| Not enough memory | The Messenger needs a free 64 KB memory bank |
| Server not reached. | irc.libera.chat did not answer |
| Connection lost. | The connection was closed; sign in again |

### E-mail

1. **Set up the account**: **Start > Programs > Internet > E-Mail** opens about:email. Enter the POP3 server (incoming), the SMTP server (outgoing), user name, password and your address, then click **Save**. Ports go after the name, for example mail.example.com:587. Ports 995 (POP3) and 465 (SMTP) are encrypted and need the CoGS card; 110, 25 and 587 are plain.
1. **Get mail**: **Get mail** shows the newest 30 messages with sender, subject and date; click one to read it. Encoded subjects, quoted-printable, Base64 and multipart messages are decoded. It also works directly with pop://name:password@server/.
1. **Write and send**: in Notepad, **Apple-E** inserts a template with To: and Subject: lines. **Apple-M** sends it; the status bar says "E-mail sent." or why it failed.
1. **Reply**: an open message has a **Reply** link. Notepad opens with To:, Subject: Re: and the original text quoted with "> ".
1. **Attachments**: received attachments are listed under the text; a click saves the file to \*:Downloads. To send one, add a line "Attach: \*:Downloads:PICTURE" above the empty line.

<img src="/home/claude/gs95render/figs225/f119.png" />

*Figure 0: The E-mail and newsgroups page (about:email) with the account fields.*

### Newsgroups

Enter the news server (and a login if needed) in about:email. **Start > Programs > Internet > Newsgroups** lists the Apple II groups, such as comp.sys.apple2, and has a field for any other group. A group shows its last 30 articles; **Older articles** goes further back. Directly: news://server/comp.sys.apple2.

To post, use **Reply** under an article or **New article** on a group page. Notepad opens with Newsgroups:, Subject: and, for replies, References: and the quoted text. **Apple-M** posts it.

### about: commands

| Command | Effect |
| --- | --- |
| about:start | Start page |
| about:lz | Bookmarks |
| about:verlauf | History of the last 20 pages |
| about:archiv | Software Archive (about:archiv=address sets the mirror) |
| about:rss | News feeds |
| about:wetter | Weather |
| about:msdos | MS-DOS prompt |
| about:email | E-mail and news account, get mail, newsgroups |
| about:cddb | CD track-name settings (about:cddb=host, about:cddbmail=address) |
| about:net | Network status and connection test |
| about:bbs | BBS phone book |
| about:keys | All keyboard shortcuts (also Start > Help) |
| about:update | Check for a newer GS/OS95 version |
| about:update=address | Set the address of the version file |
| about:proxy=host:port | Set the HTTPS proxy (about:proxy= turns it off) |
| about:tz=... | Set the time zone (see section 11) |
| about:vt=color / about:vt=gray | Terminal look |

## 13. Terminal for BBSes

Telnet and SSH connections run in a full-screen terminal with 80 × 25 characters and the PC character set (CP437) with box and block graphics, as ANSI bulletin board systems expect.

### Phone book

Open the terminal with its quick-launch icon or **Start > Programs > Terminal**. This opens the BBS phone book (about:bbs).

- The list shows name, host and port of up to 8 entries. Captain's Quarters and Electronic Chicken are preset.
- Add, edit and delete entries. They are stored in GSOS95.NET.
- **Connect directly** takes a host and port without saving an entry.
- You can also type telnet://host[:port] in the browser address bar or click a telnet:// link.
- **SSH** works through the FujiNet: type ssh://user@host, then the password. The FujiNet does the encryption; other cards cannot use SSH.

<img src="/home/claude/gs95render/figs225/f120.png" />

*Figure 0: The BBS phone book with the two preset BBSes.*

### Using the terminal

- Keys go straight to the BBS. Arrow keys are sent as ESC [ A..D, Delete as backspace, Return as CR.
- **Apple-Esc** or **Ctrl-]** hangs up and returns to the desktop. If the BBS ends the call, a message appears; press a key to return.
- GS/OS95 reports terminal type "ANSI" and a size of 80 × 25 and switches to character mode.
- ANSI/VT100 support includes cursor positioning, erase, scroll region, insert/delete lines and characters, save/restore cursor, cursor position report, bold, underline, inverse and colours.
### Transferring files

| Direction | How |
| --- | --- |
| Download with ZMODEM | Starts by itself when the BBS sends (CRC-16 and CRC-32, several files, name from the sender) |
| Download with XMODEM or YMODEM | Press **Apple-D**; type a name or leave it empty to use the sender's name |
| Upload with XMODEM-CRC | Press **Apple-U** and give a file in \*:Downloads or a full path |
| Upload with ZMODEM | Press **Apple-Z**; GS/OS95 starts rz on the other side by itself |
| Cancel | Esc |

Received files go to \*:Downloads; the size is shown in KB while the transfer runs.

### Colour or grayscale

**Apple-F** switches the look; your choice is remembered. You can also type about:vt=color or about:vt=gray.

| Look | Mode | Font |
| --- | --- | --- |
| Colour (default) | 320 mode with the 16 ANSI colours | 4 pixels wide |
| Grayscale | 640 mode, colours shown as four brightness levels | Sharp 8 × 8 |

<img src="/home/claude/gs95render/figs225/f121.png" />

*Figure 0: The terminal in grayscale mode (illustration; not the exact PC font).*

IRC is not shown in the terminal; it stays in the browser window.

## 14. Reference

### Keyboard shortcuts

| Where | Key | Action |
| --- | --- | --- |
| Desktop | Tab | Start menu |
| Desktop | Apple-Tab | Next window |
| Everywhere | Esc | Close dialog, menu, window or accessory |
| Explorer | Ctrl+A | Select all |
| Explorer | Ctrl+N | New folder |
| Explorer | Ctrl+E | Rename (in the Recycle Bin: Restore) |
| Explorer | Ctrl+P | Properties |
| Explorer | Ctrl+X / C / V | Cut / Copy / Paste |
| Explorer | Ctrl+D | Delete (move to Recycle Bin) |
| Explorer | Apple-Down | Open the selected item |
| Explorer | Apple-Up or Delete | Up one level |
| Text fields | Option-arrow | Move one word |
| Text fields | Apple-arrow or Ctrl-A / Ctrl-E | Start / end of the field |
| Explorer | Ctrl+R | Refresh |
| Explorer | Ctrl+Z | Undo rename or move |
| Desktop | Apple-F | Find on all drives |
| Anywhere | Apple-Tab (hold Apple) | Switch windows with the window bar |
| Desktop | Option-click on a free spot | Desktop menu |
| Explorer | Option + F / E / V / H | Open a menu |
| Explorer | Letter key | Jump to the next entry with that letter |
| Music | L | Add the marked piece or folder to the playlist |
| Hex viewer | Arrows / A / E / D / F | Page / start / end / drive / file |
| Snake | Arrows / Space | Steer / start or pause |
| Tetris | Arrows / Space / P | Move and rotate / drop / pause |
| MOD Player | I / T | How the tune is played / streaming on or off |
| 2048 | Arrows / N | Slide / new game |
| Sokoban | Arrows / U / R | Move / undo / restart level |
| Mahjong | H / M / N | Hint / shuffle / new deal |
| Anywhere | Ctrl-Apple-Delete | Task Manager |
| Desktop | Apple-H | HDMI display (AppleSqueezer GS Turbo) |
| Desktop | Apple-# | Screenshot as BMP |
| My Computer | Ctrl+D | Erase disk |
| My Computer | Ctrl+L | Eject |
| Copying | Esc or Apple-period | Cancel |
| Browser | Ctrl-D / Ctrl-B / Ctrl-S / Ctrl-R | Add bookmark / Bookmarks / Save page / Reload |
| Browser | Ctrl-P | Open the first picture of the page in Paint |
| Browser | Ctrl-T / Ctrl-N / Ctrl-W | New tab / next tab / close tab |
| Browser | Ctrl-F / Ctrl-G | Find on page / find again |
| Browser | Option-click on a link | Link menu: open, save target, copy address |
| Terminal | Apple-F | Colour or grayscale |
| Terminal | Apple-Esc or Ctrl-] | Hang up |
| Terminal | Apple-D / Apple-U / Apple-Z | Receive (XMODEM/YMODEM) / send (XMODEM) / send (ZMODEM) |
| Shut Down dialog | H / N / F | Shut down / restart / switch to GS/OS mode |
| Anywhere | Option-Apple-C or Ctrl-Apple-C | Boss key (blue screen) |
| Picture viewer | Arrows, Space / D / B | Next or previous picture / slide show / open in Paint |
| Minesweeper | Option-click | Place a flag |
| Calculator | F / Esc / Esc Esc | Scientific row / clear / close |
| Notepad | Apple-S / N / F / G / R / P | Save / new / find / again / replace / print |
| Notepad | Apple-E / Apple-M | E-mail template / send e-mail or news article |
| Date/Time | Arrows / H | Change month or year / today |
| Appointments & Alarm | Ctrl-W / arrows | Alarm on-off / change alarm time |
| FreeCell | N / R / U | New game / restart / undo |
| Hearts | N | New game |
| Spider Solitaire | Space or D / 1, 2, 4 / U / N | Deal / suits / undo / new game |
| Pinball | Space / Z or Option / slash or Apple / Esc / N | Plunger / left / right flipper / pause / new game |
| Ski Run | Arrows / Space / Esc / N | Steer / start / pause / new game |
| Solitaire | N / U / D / A | New game / undo / draw 1 or 3 / move all to foundations |
| CD Player | Space / S / E / I | Play-pause / stop / eject / track names |
| System Monitor | - / + / T / R / C | Accelerator slower / faster / IIgs clock / measure again / crash dialog |
| Paint | S / Z / N | Save / undo / new picture |
| Chess | U / S / L / Q R B N | Undo / save / load / promotion piece |
| GS Messenger | Return / Esc / Up, Down | Send / close conversation / scroll the history |
| Control Panel > Accelerator | - / + / T | Slower / faster / IIgs clock |
| Music | Space / N / M / O / S / P / - + | Stop / next / mode / view / spectrum / pattern view / volume |
| ScanDisk | Left/Right / R | Choose drive / repair |
| Back up drive | Right / Return / Z / A | Target / write / restore / weekly backup |
| Open/Save dialogs | Apple-Up | Up one level |

### Files GS/OS95 keeps

| File | Contents |
| --- | --- |
| \*:System:GSOS95.PREFS | View and sort settings, open windows, shortcuts, Start-menu programs, pattern, Show drives |
| \*:System:GSOS95.NET | Card choice, addresses, proxy, home page, BBS phone book, update and CDDB settings |
| \*:System:GSOS95.LZ | Browser bookmarks, folders and history |
| \*:System:GSOS95.MAIL | E-mail and news account |
| \*:System:GSOS95.NOTIZ | Sticky Note text |
| \*:System:GSOS95.TERMINE, GSOS95.WECKER | Appointments and alarm time |
| \*:System:GSOS95.BIN | Origin of the last 16 items in the Recycle Bin |
| RECYCLED (hidden folder on the startup disk) | Recycle Bin contents |
| \*:Downloads: | Browser, FTP, Software Archive and terminal downloads |
| \*:BILD1, \*:BILD2 ... | New pictures saved in Paint |
| \*:WEB | Pages served by the Web Server (another folder in \*:System:GSOS95.WEBSRV) |
| \*:System:GSOS95.CHAT, GSOS95.NETZ | Chat partner and name; computers in the Network Neighborhood |
| \*:System:GSOS95.LOG, GSOS95.ABSTURZ | Event log, crash log |
| \*:System:GSOS95.SCHACH | Saved chess game |
| \*:System:GSOS95.HSC | Best scores of the games, World time zone |
| \*:System:ADRESSEN.DAT, AUFGABEN.DAT, TABELLE.DAT | Address book, Tasks, Table |
| \*:EMPFANGEN | Files received in the GS Messenger |
| \*:System:GSOS95.ICO, GSOS95.PLS, GSOS95.UI2 | Desktop icon places, music playlist, looks from the desktop menu |
| \*:GSOS95.TEST, \*:FEHLERBERICHT.TXT | Self test report, error report |
| \*:ABBILDER:NAME.PO | Drive backups |
| \*:RAM.SICHERUNG | RAM disk backup (files) |
| \*:FOTO01.BMP ... | Screenshots |
| Battery RAM | Colours, mouse, clock and sound settings |

### Known limits

- Radio buttons, scroll bars and menus of other programs keep their standard look.
- Customised Open/Save dialogs of a program keep their own look.
- 5.25" drives are not listed in the Open/Save dialogs.
- The folder tree has no separate expand/collapse; clicking navigates.
- Third-party Finder extensions are not supported.
- The browser runs only small 90s-style JavaScript (no script files) and has no own TLS on the IIgs. CSS is used only for bold, centring, text colour and hidden elements. JPEG, PNG and WebP come only through wsrv.nl. Sites made for vintage computers (FrogFind, 68k.news, wiby.me) work best.
- The GS Messenger needs a Uthernet II, CoGS or Marinetti, sends files only to other GS Messenger users, one at a time and at about 11 KB per minute, and talks unencrypted.
- The TransWarp GS support has not been tested on real hardware yet.
- SSH works only with the FujiNet. FTP does not work with the WiFi modem, and FTP uploads do not work with the FujiNet.
- E-mail and news passwords are stored in plain text in \*:System:GSOS95.MAIL and travel unencrypted without a CoGS card.
- The Disk Defragmenter does not move extended files (files with a resource fork) block by block, and DOS 3.3 disks are not safe against a power cut while they are written back.
- The browser and Paint take extra memory when needed (the browser a whole 64 KB bank), so more RAM in the IIgs helps.
- The MS-DOS prompt only reads; it does not delete, copy or format.
- The CD Player and the FujiNet and WiFi modem drivers have not yet been tested on real hardware.
- A CoGS card does not accept incoming connections, so the Web Server, receiving chat messages and the Network Neighborhood's answers need the Uthernet II or Marinetti.
- The Web Server serves one connection at a time. The Network Neighborhood finds other computers by broadcast only with the Uthernet II; with other cards, add them by address.
- ScanDisk does not fix invalid block pointers. Back up before repairing or defragmenting.
- HDMI output needs an AppleSqueezer GS Turbo (core 27 or newer) and uses 320 × 200 only.
- Not yet available: network drives in Explorer.
### Troubleshooting

| Problem | What to do |
| --- | --- |
| An empty 5.25" drive is slow | It takes about 20 seconds to report "no disk". Insert a disk or open another drive |
| Long pages have gaps in an emulator | Use GSSquared 1.0 or newer |
| No network in GSSquared | DHCP does not answer there; use the fixed addresses (DNS 1.1.1.1) |
| HTTPS pages fail | Use CoGS or FujiNet, or set an HTTPS proxy |
| WiFi modem drops characters | Turn on hardware flow control; make sure the port is not set to AppleTalk |
| Crashes with an AppleSqueezer | With 13 MB enabled, the 3.5" disk driver can crash (not caused by GS/OS95). 8 MB runs stable |
| CD Player silent with an accelerator | Turn DMA off on the SCSI card (DIP switch 1 up), or switch the accelerator off (see CD Player) |
| GS/OS95 was switched off without shutting down | Use the startup check: S runs ScanDisk, W loads the last good settings |
| You need the standard Open dialog | Hold Option while the program opens it |
| Disk image damaged | Never change a mounted image from outside while the system runs |

## 15. Fun facts and Easter eggs

GS/OS95 takes its 1995 role seriously, and a few things in it are there just for fun.

- **The boss key**: Option-Apple-C shows a perfect Windows 95 blue screen. Your boss will never know it is an Apple IIgs.
- **Simulated crashes**: switch them on in the System Monitor and, about once every half hour, a window stops responding. **End Task** never closes Notepad or Paint, so no work is lost.
- **The Disk Defragmenter** started as a pure show. Since Build 2.1.82 it really joins your files, and it still looks just like 1995 doing it.
- **Chess at 2.8 MHz**: the chess computer searches up to three half-moves deep on a stock 65816, so on Hard an accelerator is a good idea.
- **Tracker music**: the Ensoniq chip plays Amiga MODs, and S3M and XM modules are turned into MODs while loading.
- **The yeti**: in Ski Run, after 2000 m the yeti comes after you. Go straight down to escape.
- **?SYNTAX ERROR**: the ProDOS prompt answers anything it does not know exactly the way an Apple II should.
- **A harmless DOS**: DEL, COPY and FORMAT at the MS-DOS prompt change nothing. Try FORMAT C: without fear.
- **The same deals as Windows**: FreeCell game numbers 1 to 32000 deal exactly the cards Windows deals.
- **Bouncing cards**: win a game of Solitaire and the cards bounce off the screen, as they should.
- **Marcrosoft**: look closely at the top right of the boot screen.
- **The start-up chord** is a rising C major chord (C, E, G, C) sampled at 11 kHz.
- **The About box** sums up the project in one line: "Pixels, nostalgia, 65816 assembly."
- **80 columns in 320 pixels**: the colour terminal uses a font only 4 pixels wide, drawn just for GS/OS95.
- **Netscape inside**: ask a page for navigator.appName and the IIgs claims to be Netscape 4, so 90s scripts feel right at home.
- **Battleships over Ethernet**: two IIgs can sink each other's fleets across the living room, with boom and splash generated on the fly and played by the Ensoniq chip.
- **A server from 1987**: with the Web Server, any PC, tablet or phone on your network can browse pages straight off your Apple IIgs.
- **All in assembly**: the program SYSTEM:GSOS95 is written entirely in 65816 assembly and has grown to about 1.4 MB in fourteen code segments.
## 16. The story of GS/OS95

GS/OS95 grew from a Start menu into a complete 1995 desktop in a few weeks. These are the milestones.

| Version | Highlights |
| --- | --- |
| 2.0 | Desk accessories in the Start menu, drag and drop, own icons for many file types |
| 2.3 | Complete desktop replacement: icon files, opening documents with their program, Details view, multiple selection |
| 2.4 | Own Control Panel in Win95 style, copying whole disks, BASIC programs by double-click |
| 2.5 | Resizable windows, Start menu with Programs and Documents, start-up chord, star-field screen saver |
| 2.5.1 | The GS/OS95 boot screen appears while GS/OS loads |
| 2.5.7 | Folder tree in Explorer windows |
| 2.5.8 | Minesweeper and the clickable clock |
| 2.6 | Minimize, Show Desktop, desktop patterns, picture thumbnails, picture viewer |
| 2.7 | GSOS95.INIT: Win95 title bars for all programs |
| 2.8 | Explorer-style Open and Save dialogs for all programs |
| 2.9 | Win95 buttons and check boxes everywhere, drives on the desktop |
| 2.10 | Internet: Uthernet II and CoGS, the web browser, Gopher, Telnet and IRC |
| 2.11 | Full-screen ANSI terminal and BBS phone book (Build 2.1.26) |
| 2.12 | Every network card: Marinetti, FujiNet and WiFi modem (Build 2.1.27) |
| 2.13 | Clock via the Internet for all cards, HTTPS proxy, cookies (Build 2.1.28) |
| 2.14 | New boot screen by Daniel, keyboard help, update check, sounds (Build 2.1.29) |
| 2.15 and 2.16 | CD Player with track names from the Internet |
| 2.17 | Many system bug fixes on the disk image |
| 2.18 | Software Archive, News, Calculator, Solitaire, grouped Start menu |
| Build 2.1.40 to 2.1.46 | MS-DOS prompt, new boot screen layout, Paint, SSH, blue screen, FTP, Weather, bookmarks |
| Build 2.1.47 to 2.1.50 | Notepad, e-mail and newsgroups, FTP upload, System Monitor, ScanDisk, Defragmenter, ProDOS prompt, FreeCell, Hearts |
| Build 2.1.51 to 2.1.55 | Pinball, browser images in JPEG and PNG, find on page, link menu, Gemini, IRC in mIRC style |
| Build 2.1.56 to 2.1.59 | CURL, WIKI and NEWS at the DOS prompt, Spider Solitaire, Ski Run, 3D maze, Sticky Note, Appointments & Alarm, scientific Calculator, browser tabs and text colours |
| Build 2.1.60 | ShrinkIt archives unpack with a double-click; Pinball gets drop targets, extra balls and outlanes |
| Build 2.1.61 | 90s-style JavaScript in the browser |
| Build 2.1.62 | Web Server: the IIgs serves \*:WEB on port 80 |
| Build 2.1.63 | Fixes from Rob Perissi's CoGS port: clean boot picture on real hardware, fast mouse at once, text field in Start > Run, CoGS in any slot but 6, close by double-click, Finder icons on shortcuts |
| Build 2.1.64 | JavaScript rollovers and timers, <marquee> and <blink>; Web Server 2.0 with Marinetti, guestbook, counter and status page |
| Build 2.1.65 | Eighth code bank; own Start menu icons for every game |
| Build 2.1.66 | ScanDisk really checks the disk; Chat between two IIgs |
| Build 2.1.67 | Network Neighborhood, shared folders, Battleships, ShrinkIt packing, writing disk images, system sounds and Media Player |
| Build 2.1.68 to 2.1.73 | Accelerator cards in the System Monitor with speed control (AppleSqueezer, ZipGS); CD Player fallbacks and error line |
| Build 2.1.74 and 2.1.75 | About box with the build number; CD-ROM drives with their own icons in My Computer |
| Build 2.1.76 to 2.1.81 | Device Manager, speed measurement, shared clipboard, network updates, RAM disk backup and the AppleSqueezer RAM disk driver, Find, Task Manager, Back up drive |
| Build 2.1.82 and 2.1.83 | ScanDisk repairs, the Disk Defragmenter really joins files, HDMI display and screenshots, weekly backup, Properties with Details |
| Build 2.1.84 to 2.1.89 | Extras group: Self test, Log viewer, Music, Magnifier, Character map, Themes; System Tools group; startup check; Two windows; mini player and Flying Windows |
| Build 2.1.90 to 2.1.95 | Chess and Compare; spectrum and better MOD sound; ScanDisk and Defragmenter with drive choice and progress bars; chess promotion, opening book and save |
| Build 2.1.96 | Music plays S3M and XM modules |
| Build 2.1.97 to 2.2.0 | GS Messenger with contacts, status, nudges and smileys; chess levels Novice and Master; Defragmenter live map; music playback needs half the CPU time |
| Build 2.2.1 | GS Messenger: 100-line history with scroll bar, word wrap, 30 smileys with a picker, emoji from PCs and phones |
| Build 2.2.2 | GS Messenger sends files; the Disk Defragmenter packs the disk without gaps; Control Panel > Accelerator for AppleSqueezer, ZipGS and TransWarp GS |
| Build 2.2.3 | No more pointer debris when windows redraw; an open Start menu group closes on a click beside it |
| Build 2.2.4 | CoGS card support by Rob Perissi: Control Panel > CoGS, network tools in the MS-DOS prompt, pages drawn by the card, clock from the card; safer browser redirects |
| Build 2.2.5 | Safer ScanDisk repair: no blocks freed after a read error, no endless loop on a folder that points to itself |
| Build 2.2.6 and 2.2.7 | A turning hourglass while GS/OS95 is busy; the pointer keeps moving |
| Build 2.2.8 to 2.3.1 | Music with up to 12 channels, XM envelopes, sample streaming, tick from the sound chip, gradient level bars |
| Build 2.4.0 to 2.4.2 | New look: title gradients, window animation, tooltips, sounds, Jukebox, Pixels view, Explorer comfort, Tip of the day |
| Build 2.4.4 to 2.4.7 | Thirteenth code bank: program icons in title bars, Apple-Tab, Explorer buttons, drag and drop with outlines, free desktop icons, playlist, desktop menu, Autostart |
| Build 2.4.8 | The Disk Defragmenter really compacts floppies, live map, chess last move, fade-out on shutdown |
| Build 2.4.9 | Quick or thorough defragmenting of hard disks with time left, DOS 3.3 disks, Hex viewer, Copy disk, Stopwatch, Snake, CoGS card details, window shadows, pointers, desktop minis, docking windows |
| Build 2.4.10 | Defragmenting moves subdirectories and restarts afterwards, Tetris, new programs in the Start menu groups, MOD Player with shared samples, volumes with the same name listed once, Task Manager load history |
| Build 2.4.11 | No more sound-interrupt crash with large tunes, sounds in the games, red frame for the king in check |
| Build 2.4.12 | Fourteenth code bank; group Brain games; Reversi, Connect Four, 2048, Memory, Sudoku, Sokoban, Hangman, Mahjong, Breakout, Maze; World time, Address book, Converter, Tasks, Piano, Clock, Table, Hardware test; best scores; three new screen savers; MOD Player streams all large samples; background windows stay alive |

## 17. Credits

| Who or what | Contribution |
| --- | --- |
| Marc Golombeck | Idea, design and programming of GS/OS95 |
| Daniel | Design of the boot screen |
| Rob Perissi | CoGS card support: driver, Control Panel > CoGS, MS-DOS network tools and CoGS Web in the Internet window (Build 2.2.4); fixes from his CoGS port (Build 2.1.63) |
| luma.core | 8 × 8 PC font of the terminal (MIT licence) |
| Marinetti 3.0b11 | TCP/IP stack for cards without their own driver |
| GSSquared | Emulator used for development and testing |
| FrogFind, wiby.me, wsrv.nl, wttr.in | Search, image conversion and weather services used by the browser |
| mirrors.apple2.org.za | Mirror of the Asimov Apple II archive |
| freedb.dbpoweramp.com, gnudb.org | CD track names |
| portal.mozz.us, dict.org | Gemini gateway and dictionary service |

GS/OS95 lives on GitHub at github.com/8-Bit-Shack/gsos95, where about:update looks for new versions. It is free software under the GNU General Public License, version 3.

> **Thank you** to everyone who keeps the Apple IIgs alive. Have fun with GS/OS95!
