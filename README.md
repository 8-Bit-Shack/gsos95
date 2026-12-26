<div align="center">

# GS/OS95

### A Windows 95 style desktop for the Apple IIgs

*Start menu · Taskbar · Explorer · Recycle Bin · Web browser with JavaScript · GS Messenger · Web server · Chat · Network Neighborhood · FTP · Telnet & SSH · IRC · E-mail · MS-DOS prompt · Notepad · Paint · Music · Chess · CoGS card · Solitaire · Pinball · CD Player · ScanDisk & Defrag*

![Platform](https://img.shields.io/badge/platform-Apple%20IIgs-6e5494)
![CPU](https://img.shields.io/badge/CPU-WDC%2065C816-blue)
![OS](https://img.shields.io/badge/runs%20on-GS%2FOS-informational)
![Build](https://img.shields.io/badge/build-2.4.12-brightgreen)
![Assembler](https://img.shields.io/badge/assembler-ca65-orange)
![UI](https://img.shields.io/badge/UI-English%20%7C%20Deutsch-lightgrey)
![Network](https://img.shields.io/badge/network-Uthernet%20II%20%7C%20CoGS%20%7C%20FujiNet%20%7C%20Marinetti%20%7C%20Wi--Fi%20modem-9cf)
[![License: GPL v3](https://img.shields.io/badge/license-GPLv3-blue.svg)](LICENSE)

<img src="docs/screenshots/boot.png" width="720" alt="GS/OS95 boot screen">

*What if Redmond had shipped Windows 95 for the Apple IIgs in 1995?*

**[📖 User Manual](docs/Manual.md)** · **[📕 User Manual (PDF)](docs/GSOS95_User_Manual_Build_v2.4.12.pdf)** · **[📖 Benutzerhandbuch](docs/Handbuch.md)** · **[📜 Version history](docs/README_EN.txt)** · **[💾 Disk image](image/)** · **[⚖️ GPLv3](LICENSE)**

</div>

---

## Table of contents

- [What is GS/OS95?](#what-is-gsos95)
- [Highlights](#highlights)
- [Screenshots](#screenshots)
- [Getting started](#getting-started)
  - [What you need](#what-you-need)
  - [Running it in an emulator](#running-it-in-an-emulator)
  - [Running it on a real Apple IIgs](#running-it-on-a-real-apple-iigs)
  - [First steps](#first-steps)
- [Feature tour](#feature-tour)
  - [Desktop and taskbar](#desktop-and-taskbar)
  - [Explorer](#explorer)
  - [Control Panel](#control-panel)
  - [Win95 look for other applications: GSOS95.INIT](#win95-look-for-other-applications-gsos95init)
  - [Networking](#networking)
  - [Web browser](#web-browser)
  - [Web server](#web-server)
  - [GS Messenger](#gs-messenger)
  - [Chat](#chat)
  - [Terminal, Telnet, SSH and IRC](#terminal-telnet-ssh-and-irc)
  - [MS-DOS prompt](#ms-dos-prompt)
  - [Paint](#paint)
  - [System tools](#system-tools)
  - [Extras and Music](#extras-and-music)
  - [Games and accessories](#games-and-accessories)
  - [CD Player](#cd-player)
  - [Screen savers and the boss key](#screen-savers-and-the-boss-key)
- [Keyboard reference](#keyboard-reference)
- [Files on the disk](#files-on-the-disk)
- [How it works](#how-it-works)
  - [Boot chain](#boot-chain)
  - [Program layout](#program-layout)
  - [Network stack](#network-stack)
  - [Rendering](#rendering)
- [Building from source](#building-from-source)
- [Test suite](#test-suite)
- [Source code map](#source-code-map)
- [Version history](#version-history)
- [Known limits](#known-limits)
- [Roadmap and ideas](#roadmap-and-ideas)
- [FAQ](#faq)
- [Contributing](#contributing)
- [Credits](#credits)
- [License](#license)
- [A note on Apple files](#a-note-on-apple-files)

---

## What is GS/OS95?

GS/OS95 replaces the Finder of GS/OS with a complete 1995-style desktop. You get a Start menu, a
taskbar with a clock and a quick-launch bar, and Explorer windows with a folder tree. Deleted files go
to a Recycle Bin that remembers where they came from, and you can put shortcuts on the desktop. It
feels like Windows 95 running on 16-bit Apple hardware.

It also brings the IIgs online, and since Build 2.1.98 it brings its own instant messenger. GS/OS95 drives five kinds of network hardware itself and includes a web
browser, FTP and Gopher clients, a full-screen ANSI terminal with ZMODEM, SSH, IRC, an RSS reader, a
weather forecast and access to the Asimov software archive. Your Apple IIgs can download software from
the Internet and write it straight to its own disks.

Everything is written in **65816 assembly** for a stock 2.8 MHz Apple IIgs: more than 170,000 lines of
hand-written source, assembled into eleven code segments of up to 64 KB each (about 1.1 MB in all). It sits on top of GS/OS and
the Apple IIgs Toolbox, so desk accessories, control panels and ordinary GS/OS applications keep
working. With the companion system extension **GSOS95.INIT**, those applications get the Win95 look as
well.

Development and testing happen in the [GSSquared](https://github.com/jawaidbazyar2/gssquared)
emulator. A purpose-built 65816 test emulator runs more than 200 scripted test sessions against every
build, with simulated network cards, servers and disks. Tests on real hardware are under way, and
community members such as Rob Perissi have already sent fixes found on real machines.

GS/OS95 is free software under the [GNU General Public License v3](LICENSE).

---

## Highlights

| | |
|---|---|
| 🪟 **Real Win95 desktop** | Start menu with cascading submenus and program icons, taskbar buttons, minimize/maximize/close, Apple-Tab bar with all open windows, context menus, desktop shortcuts, free icon placement, a desktop menu |
| ✨ **Win95 look (new in 2.4)** | Gradient title bars with program icons, window shadows, docking at the screen edges, an hourglass while busy, tooltips, a Tip of the day, hide-the-taskbar, Autostart folder; background windows (Task Manager, MOD Player, Clock) keep refreshing |
| 🧠 **Brain games (new in 2.4.12)** | Chess, Reversi, Connect Four, 2048, Memory, Sudoku, Sokoban, Hangman and Mahjong in their own Start menu group, best scores saved |
| 🗂️ **Explorer** | Icon and detail views, folder tree, toolbar buttons with tooltips, sorting, six resizable windows, drag & drop with outline and drop targets, multi-select, copy/move with progress, find, properties with previews |
| 🗑️ **Recycle Bin** | With restore to the original location |
| 🎨 **System-wide theme** | GSOS95.INIT restyles title bars, buttons, check boxes and Open/Save dialogs of *all* GS/OS applications |
| 🌐 **Web browser** | HTTP/HTTPS, inline GIFs (also beside the text), tables with borders, `<marquee>` and `<blink>`, forms with file upload, text colours, tabs, cookies, downloads, bookmarks with folders, history, choice of search engine |
| ⚡ **JavaScript** | A small 90s-style interpreter: `document.write`, `alert`/`confirm`, `onclick`, `onsubmit`, `onload`, image rollovers with `onmouseover`, `setTimeout` scrollers in the status bar, `javascript:` links, form fields, `Math`, dates |
| 🛰️ **Web server** | Serve any folder from your IIgs to any browser on the network (Uthernet II or Marinetti), with visitor counter, guestbook and status page |
| 💬 **GS Messenger** | Instant messages in early-2000s style over IRC (irc.libera.chat, #gsos95): contact list with online/busy/away, up to four conversations with 100 lines of history, word wrap, 30 smileys with a picker (emoji from PCs and phones become pictures too), nudges, "is typing", "has signed in" pop-ups and **file transfer** between IIgs (new in 2.2.2) |
| 📨 **Chat** | WinPopup-style messages between two IIgs on the network; the window pops up with a ding when a message arrives |
| 🖧 **Network Neighborhood** | Finds other GS/OS95 machines (UDP broadcast on the Uthernet II, or by asking known addresses); chat, open their shared folder or invite them to a game |
| 📁 **Shared folders** | Browse the web-server folder of another IIgs like in the Explorer and copy files with file type and aux type |
| 📦 **ShrinkIt** | Double-click `.shk`, `.sdk` and `.bxy` archives to unpack them, disk images included; File > Compress creates real LZW/2 `.shk` archives (NufxLib-compatible) |
| 💾 **Disk images** | Double-click a 140 KB/800 KB `.po`, `.2mg`, `.dsk` or `.do` image to write it to a real floppy |
| 🔊 **Sounds** | System sounds (ding, boom, splash, ta-da) and a media player for WAV files |
| 📡 **Five network options** | Uthernet II, CoGS, FujiNet, Marinetti (any link layer) and Wi-Fi modems, with drivers written from scratch |
| 🖥️ **Terminal** | 80×25 ANSI/VT100 with the CP437 character set, BBS phone book, ZMODEM (both ways)/XMODEM/YMODEM, SSH, IRC in mIRC style with a nick list |
| 📂 **FTP & Gopher** | Directory listings as clickable pages, downloads to `*:Downloads`, login with `ftp://user:pw@host/`, uploads |
| ⌨️ **MS-DOS prompt** | `DIR`, `TYPE`, `PING`, `NSLOOKUP`, `IPCONFIG`, `FINGER`, `WHOIS`, `DICT`, `CURL`, `WIKI`, `NEWS`, `WEATHER` and friends |
| 📝 **Notepad** | Word wrap, selection with mouse and Shift-arrows, clipboard, find & replace, undo, printing |
| ✉️ **E-mail** | POP3 inbox and messages (quoted-printable, Base64, multipart), sending via SMTP with AUTH LOGIN, TLS with CoGS |
| 📰 **Newsgroups** | NNTP reader for comp.sys.apple2 and friends: overview, articles, login |
| 🧰 **System tools** | System Monitor, drive properties with a 3D pie chart, **ScanDisk** (walks every folder and file, finds and repairs lost, cross-linked and wrongly marked blocks), a real **Disk Defragmenter** (joins fragmented files and, new in 2.2.2, packs the disk so all free space lies at the end), Device Manager, Task Manager, Find, drive backups as disk images, start-up check after a crash; since 2.4.9 quick or thorough defragmenting with time left, DOS 3.3 disks and subdirectories; Hex viewer, Copy disk and a **Hardware test** (test patterns, memory, input, drive, ROM and chips) |
| 📶 **CoGS card** | Full support for the CoGS Wi-Fi card (contributed by Rob Perissi, new in 2.2.4): Control Panel > CoGS with status, Wi-Fi networks, drives, clock and network tools; web pages laid out and drawn by the card's own engine (style sheets, JPEG/PNG, HTTPS); `TRACERT`, `PORTCHK`, `MYIP`, `NETTEST` in the MS-DOS prompt; the clock comes from the card |
| 🚀 **Accelerators** | Control Panel > Accelerator (new in 2.2.2) shows and sets AppleSqueezer (v1, GS, GS Turbo), ZipGS and TransWarp GS: speed, startup speed, ZipGS switches and slot delays, TransWarp cache; HDMI output on the AppleSqueezer GS Turbo |
| 🎵 **Music** | A tracker player for Amiga MODs and, since 2.1.96, Scream Tracker 3 (`.S3M`) and FastTracker 2 (`.XM`) modules, with pattern view, spectrum and a mini player; since 2.4.12 the MOD Player streams all large samples (check box Stream, key I shows how a tune is played) |
| 🧩 **Extras** | Self test, log viewer, magnifier, character map and colour themes |
| ⌨️ **ProDOS prompt** | `]` prompt with `CAT`, `PREFIX`, `-PROGRAM`, `BYE` |
| 📅 **Date/Time** | Click the clock for a month calendar and an analog clock face |
| 🖌️ **Paint** | 12 tools including ellipses, fill, colour picker and text; grab pictures from web pages |
| 🃏 **Games** | Solitaire (Klondike, with the famous bouncing cards), FreeCell (Microsoft's deals #1–32000), Hearts against three computer players, Spider Solitaire, Pinball, a SkiFree-style ski run, Minesweeper, Battleships (against the computer or a second IIgs) and **Chess** with five levels, opening book, promotion choice and save/load; plus **Snake**, **Tetris**, **Breakout** and **Maze**, with sounds and best scores |
| 📝 **Accessories** | Sticky Note, Appointments & Alarm with reminders, scientific Calculator, picture viewer with slide show; Stopwatch and timer, World time, Address book (writes e-mails), Converter, Tasks, Piano, Clock and a Table with column sums |
| 💿 **CD Player** | Audio CDs on SCSI CD-ROM drives, track names from CDDB |
| 💙 **Boss key** | A pixel-perfect Windows 95 blue screen on Option-Apple-C, and optional (off by default) simulated crashes |

---

## Screenshots

### New in Build 2.4.x (English interface)

| | | |
|:---:|:---:|:---:|
| <img src="docs/screenshots/en/start_brain.png" width="280"><br>**The new group Brain games** | <img src="docs/screenshots/en/reversi.png" width="280"><br>**Reversi** | <img src="docs/screenshots/en/sudoku.png" width="280"><br>**Sudoku** |
| <img src="docs/screenshots/en/mahjong.png" width="280"><br>**Mahjong** | <img src="docs/screenshots/en/n2048.png" width="280"><br>**2048** | <img src="docs/screenshots/en/breakout.png" width="280"><br>**Breakout** |
| <img src="docs/screenshots/en/tetris.png" width="280"><br>**Tetris** | <img src="docs/screenshots/en/worldtime.png" width="280"><br>**World time** | <img src="docs/screenshots/en/hwtest.png" width="280"><br>**Hardware test** |
| <img src="docs/screenshots/en/apptab.png" width="280"><br>**Apple-Tab: all open windows** | <img src="docs/screenshots/en/explorer.png" width="280"><br>**Explorer with toolbar and window shadow** | <img src="docs/screenshots/en/taskmgr_load.png" width="280"><br>**Task Manager with load history** |
| <img src="docs/screenshots/en/defrag.png" width="280"><br>**Disk Defragmenter: quick or thorough** | <img src="docs/screenshots/en/piano.png" width="280"><br>**Piano** | <img src="docs/screenshots/en/maze.png" width="280"><br>**Maze** |

### New in Build 2.2.x (English interface)

| | | |
|:---:|:---:|:---:|
| <img src="docs/screenshots/en/cogs_status.png" width="280"><br>**Control Panel > CoGS (2.2.4)** | <img src="docs/screenshots/en/cogs_wifi.png" width="280"><br>**Joining a Wi-Fi network** | <img src="docs/screenshots/en/cogs_web.png" width="280"><br>**A page drawn by the CoGS card** |
| <img src="docs/screenshots/en/messenger.png" width="280"><br>**GS Messenger: smileys and word wrap** | <img src="docs/screenshots/en/messenger_smileys.png" width="280"><br>**The smiley picker (30 smileys)** | <img src="docs/screenshots/en/messenger_file.png" width="280"><br>**Accepting a file (2.2.2)** |
| <img src="docs/screenshots/en/messenger_contacts.png" width="280"><br>**Contact list with status** | <img src="docs/screenshots/en/accelerator.png" width="280"><br>**Control Panel > Accelerator (2.2.2)** | <img src="docs/screenshots/en/accelerator_zip.png" width="280"><br>**Every ZipGS switch** |
| <img src="docs/screenshots/en/defrag.png" width="280"><br>**Disk Defragmenter** | <img src="docs/screenshots/en/chess.png" width="280"><br>**Chess** | <img src="docs/screenshots/en/start_internet.png" width="280"><br>**Start menu: Internet** |

> All screenshots show the English user interface; German is one click away in the Control Panel.

### Desktop

| | | |
|:---:|:---:|:---:|
| <img src="docs/screenshots/en/start_tools.png" width="280"><br>**Start menu with submenus** | <img src="docs/screenshots/en/mycomp.png" width="280"><br>**Explorer with folder tree** | <img src="docs/screenshots/en/details.png" width="280"><br>**Details view** |
| <img src="docs/screenshots/en/ctrl.png" width="280"><br>**Control Panel** | <img src="docs/screenshots/en/network.png" width="280"><br>**Network settings** | <img src="docs/screenshots/en/keys.png" width="280"><br>**Built-in help** |

### Internet

| | | |
|:---:|:---:|:---:|
| <img src="docs/screenshots/en/web.png" width="280"><br>**Web browser start page** | <img src="docs/screenshots/en/browser_images.png" width="280"><br>**GIF images inline** | <img src="docs/screenshots/en/bookmarks.png" width="280"><br>**Bookmarks with folders** |
| <img src="docs/screenshots/en/ftp.png" width="280"><br>**FTP directory listing** | <img src="docs/screenshots/en/archive.png" width="280"><br>**Asimov software archive** | <img src="docs/screenshots/en/news.png" width="280"><br>**RSS news** |
| <img src="docs/screenshots/en/bbsbook.png" width="280"><br>**BBS phone book for the ANSI terminal** | <img src="docs/screenshots/en/ssh.png" width="280"><br>**SSH over FujiNet** | <img src="docs/screenshots/en/msdos.png" width="280"><br>**MS-DOS prompt with FINGER** |
| <img src="docs/screenshots/en/mail_inbox.png" width="280"><br>**E-mail inbox (POP3)** | <img src="docs/screenshots/en/mail.png" width="280"><br>**Reading a message** | <img src="docs/screenshots/en/newsgroups.png" width="280"><br>**comp.sys.apple2 over NNTP** |
| <img src="docs/screenshots/en/browser_js.png" width="280"><br>**JavaScript on a 90s home page** | <img src="docs/screenshots/en/webserver.png" width="280"><br>**Web server on the IIgs** | <img src="docs/screenshots/en/mail_settings.png" width="280"><br>**Forms: the e-mail account page** |
| <img src="docs/screenshots/en/mail_reply.png" width="280"><br>**Replying to an e-mail** | <img src="docs/screenshots/en/mail_settings.png" width="280"><br>**about:email: e-mail and newsgroups** | <img src="docs/screenshots/en/ftp_upload.png" width="280"><br>**FTP with login and upload** |
| <img src="docs/screenshots/en/browser_retro.png" width="280"><br>**Marquee, blink, framed table, picture beside the text** | <img src="docs/screenshots/en/webserver_log.png" width="280"><br>**Web server log: guestbook requests** | |

### Programs

| | | |
|:---:|:---:|:---:|
| <img src="docs/screenshots/en/paint.png" width="280"><br>**Paint** | <img src="docs/screenshots/en/props.png" width="280"><br>**Properties with a picture preview** | <img src="docs/screenshots/en/solitaire.png" width="280"><br>**Solitaire** |
| <img src="docs/screenshots/en/notepad.png" width="280"><br>**Notepad** | <img src="docs/screenshots/en/calendar.png" width="280"><br>**Date/Time with calendar** | <img src="docs/screenshots/en/calc.png" width="280"><br>**Calculator** |
| <img src="docs/screenshots/en/cdplayer.png" width="280"><br>**CD Player** | <img src="docs/screenshots/en/screensaver.png" width="280"><br>**Mystify-style screen saver** | <img src="docs/screenshots/en/freecell.png" width="280"><br>**FreeCell, game #1** |
| <img src="docs/screenshots/en/hearts.png" width="280"><br>**Hearts** | <img src="docs/screenshots/en/pinball.png" width="280"><br>**Pinball** | <img src="docs/screenshots/en/mail_send.png" width="280"><br>**Writing an e-mail in Notepad** | |
| <img src="docs/screenshots/en/sysmon.png" width="280"><br>**System Monitor** | <img src="docs/screenshots/en/drives.png" width="280"><br>**Drive properties with pie chart** | <img src="docs/screenshots/en/scandisk.png" width="280"><br>**ScanDisk** |
| <img src="docs/screenshots/en/defrag.png" width="280"><br>**Disk Defragmenter** | <img src="docs/screenshots/en/prodos.png" width="280"><br>**ProDOS prompt** | <img src="docs/screenshots/en/crash.png" width="280"><br>**"Program not responding" (opt-in)** |

<div align="center">
<img src="docs/screenshots/en/bsod.png" width="480"><br>
<b>The boss key. Nothing actually crashes. 😉</b>
</div>

---

## Getting started

### What you need

| | Minimum | Notes |
|---|---|---|
| Computer | Apple IIgs, or an emulator | Developed and tested with GSSquared (ROM 3) |
| Memory | a few MB recommended | the browser takes an extra 64 KB bank, Paint about 72 KB |
| Storage | a 32 MB hard disk or image | the image is a ProDOS volume with GS/OS already installed |
| Network (optional) | one of the cards below | see [Networking](#networking) |
| CD-ROM (optional) | Apple or SCSI-2 CD-ROM drive | for the CD Player (with Apple's High-Speed SCSI card the accelerator must support DMA, see [CD Player](#cd-player)) |

The disk image ships ready to boot. It contains GS/OS with Apple's bug fixes, Marinetti 3.0, the
GS/OS95 desktop, the system extension and the boot screen.

### Running it in an emulator

1. Download [`image/GSOS95_v2412_System.hdv`](image/).
2. Mount it as a hard disk in **slot 7, drive 1** and boot.

**GSSquared** (recommended). For networking, add an Uthernet II card to your configuration:

```toml
[[cards]]
card = "uthernet2"
```

GSSquared answers no DHCP requests, so set fixed addresses in *Settings > Network*. The defaults with
DNS `1.1.1.1` work. Use GSSquared 1.0 or newer: earlier versions dropped packets when the card's buffer
was full.

**KEGS / GSplus / MAME** boot the image as well. For networking there, use Marinetti with the emulator's
link layer, or the Wi-Fi modem emulation of GSplus/KEGS.

> ⚠️ Do not modify the image from outside while it is mounted in a running emulator. That can damage
> the file system.

### Running it on a real Apple IIgs

Copy the image to a mass-storage device such as BlueSCSI, CFFA3000 or MicroDrive/Turbo and boot from
it. For networking, install one of the supported cards.

The FujiNet and the Wi-Fi modem drivers were developed against simulators built from the firmware
sources. Reports from real hardware are very welcome.

### First steps

1. After power-on, the boot screen with clouds and a progress bar appears right away. GS/OS loads its
   drivers, then GS/OS95 takes over and the bar runs to the end.
2. The desktop appears. Press **Tab** or click **Start**.
3. Switch the language under *Start > Settings*, using the "Deutsch"/"English" icon.
4. Open *My Computer* to browse your drives, or click the globe in the quick-launch bar to go online.
5. *Start > Help* lists all keyboard shortcuts.

---

## Feature tour

### Desktop and taskbar

- **Start menu**: Programs (grouped into Tools, System Tools, Internet, Games and Extras, plus My
  Computer and your own programs), Documents (last 8 files), Accessories (all NDAs), Settings, Help, Run… and Shut Down….
  It can be used fully from the keyboard, and long submenus scroll.
- **Taskbar**: one button per window, plus desk accessories. Clicking the active button minimizes its
  window.
- **Quick-launch bar**: My Computer, Settings, Run, Minesweeper, Internet, Terminal and Show Desktop.
- **System tray**: a network status icon (blue means connected) and a clock. Click the clock for a
  Date/Time window with a month calendar and an analog clock face.
- **Windows**: move, resize with the grip, maximize (button or double-click on the title bar),
  minimize, close. Apple-Tab brings the next window to the front, and Esc closes the front window.
- **Desktop**: My Computer, Recycle Bin, Readme, up to six shortcuts, optional drive icons (Mac style),
  five background patterns and a custom desktop colour.
- **Context menus**: Option-click an item for Open, Cut, Copy, Delete, Rename, Properties, Send to
  desktop and Add to Start menu. Option-click empty space for Paste, New Folder, Refresh and View.
- **Session memory**: open folder windows, with their size and position, come back after a restart.
- **Start-up chime**: a short chord after power-on, which you can switch off.

### Explorer

- **Views**: large icons, or details with name, size and type. Sort by name, size or type, with folders
  always first.
- **Folder tree** on the left: the path, sibling folders at every level and all drives. A click goes
  there.
- **Up to six windows**; folders with up to 400 entries.
- **Selection**: Shift-click, Apple-click, Ctrl-A.
- **Drag & drop** onto folders, windows, drives or the Recycle Bin. On the same drive this moves the
  items; onto another drive it copies them.
- **Cut, copy and paste** of up to 16 items at once, with a progress dialog and Cancel.
- **File operations**: new folder, rename, duplicate, delete, find (recursive), lock and unlock, and
  changing the file type and auxiliary type.
- **Properties** show the first lines of text files and colour thumbnails of pictures.
- **Recycle Bin** remembers where its last 16 items came from and restores them. Emptying it shows
  progress, and Option skips the question.
- **Opening files**:
  - Programs (S16, SYS, EXE) and BASIC programs run, and you return to GS/OS95 when they quit.
  - Documents open with their application via the Finder icon files (`*:Icons`), using the Message
    Center just like Apple's Finder.
  - Pictures (`$C1`, PackBytes `$C0/0001`, Apple Preferred `$C0/0002`) open in a full-screen viewer.
  - Sounds (`$D8`, 8-bit AIFF or raw) play.
- **Volumes**: rename, erase, copy a whole disk block by block, and format unformatted disks. 5.25"
  drives are only read on demand, because an empty drive takes 20 seconds to answer.
- **System folder helper**: items dropped onto *System* can be sorted into CDevs, Desk.Accs, Fonts,
  Drivers, Tools, FSTs and System.Setup.

### Control Panel

| Panel | Settings |
|---|---|
| Display | desktop and border colour, background pattern, screen saver delay, drives on the desktop |
| Mouse | double-click speed, fast mouse |
| Date/Time | sets the IIgs clock |
| Sound | volume, pitch, start-up chime |
| Language | English or German, switched instantly |
| Network | card, slot, DHCP or fixed addresses, DNS, HTTPS proxy, Test button |
| More… | Apple's control panels for third-party CDevs |
| Accelerator | the accelerator card and every setting it allows while running (new in 2.2.2, see below) |
| CoGS | status, Wi-Fi, drives, clock and network tools of a CoGS card (new in 2.2.4, see below) |

Settings live in Battery RAM and in `*:System:GSOS95.PREFS` / `GSOS95.NET`.

**Accelerator** (new in 2.2.2) shows the card at the top with its speed (**-**/**+**), "Set this speed at
startup" and whether DMA is possible (important for CDs on a SCSI card); at the bottom the IIgs clock
(Toggle or T). Per card:

- **AppleSqueezer** (v1, GS, GS Turbo): speed in the steps of its control panel (GS 3/5/8/10/14 MHz,
  GS Turbo 2.8/7/16/24/48 MHz), core version, acceleration/RAM/XRAM (shown only), SD card and number of
  images, jumper J2 or factory core on the Turbo, *HDMI display* and *Stored speed*. Acceleration, RAM and
  XRAM live in the card's flash; GS/OS95 never writes it (use the card's CDA or control panel and
  Ctrl-Apple-Reset).
- **ZipGS**: speed 6.25–100 %, card on/off, follow IIgs clock, paddle, counter, external and speaker
  delay, cache language card, delay per slot 1–7, cache size. The switches work at once and are set again
  at the next start.
- **TransWarp GS**: firmware version, cache and top speed; speed steps, data cache, "slow down while
  interrupts are off" and *Load card defaults*. Found through its firmware jump table; not yet tested on
  real hardware.

<img src="docs/screenshots/en/accelerator.png" width="480" alt="Control Panel > Accelerator">

**CoGS** (new in 2.2.4, by Rob Perissi) has five pages in the style of a Windows 95 property sheet:
*Status* (card, firmware, Wi-Fi name and signal, addresses, MAC, free memory), *Wi-Fi* (networks with
signal bars; pick one, type the password, *Connect*, the card keeps it), *Drives* (the card's mount table),
*Clock* (card and IIgs clock side by side, *Set clock*) and *Tools* (ping, trace, DNS, port check, public
address and a DNS/TCP/TLS connection test). With a CoGS card the Network dialog shows the card's own
addresses and network, and the clock is taken from the card.

<img src="docs/screenshots/en/cogs_tools.png" width="480" alt="Control Panel > CoGS, Tools page">

### Win95 look for other applications: GSOS95.INIT

The system extension `*:System:System.Setup:GSOS95.INIT` patches the Toolbox at boot. It stays active
in every application, including Apple's own Finder:

- **Title bars**: title on the left, maximize and X buttons on the right, gray when inactive. This works
  in 320 and 640 mode with the closest colours of the current palette.
- **Open and Save dialogs** (Standard File: `SFGetFile2`/`SFPutFile2` and the older calls) are
  replaced by Explorer-style dialogs with "Look in", Up, New Folder, "Replace file?" and type-ahead.
  Hold Option to get Apple's original. Programs with customized dialogs keep theirs.
- **Push buttons and check boxes** in Win95 style. Only the drawing is replaced; hit-testing and keyboard
  handling stay Apple's.

Remove the file from System.Setup to switch it off.

### Networking

GS/OS95 brings its **own drivers** and does not need Marinetti, though it can use it.

| Card | Connection | http | https | SSH | FTP | Notes |
|---|---|:---:|:---:|:---:|:---:|---|
| **Uthernet II** (WIZnet W5100) | slot card, Ethernet | ✅ | via proxy | – | ✅ | driven directly; DHCP, DNS, SNTP; FTP uses a second hardware socket |
| **CoGS** | slot card, Wi-Fi | ✅ | ✅ | – | ✅ | the card does TLS itself; pages can be laid out by the card (CoGS Web); the clock comes from the card |
| **FujiNet** | SmartPort | ✅ | ✅ | ✅ | ✅ | `N:TCP`, `N:HTTPS`, `N:SSH`, `N:FTP` devices |
| **Marinetti 3.0** | any link layer | ✅ | via proxy | – | – | Uthernet I, LANceGS, SLIP/PPP, MacIP, emulators |
| **Wi-Fi modem** | serial port | ✅ | via proxy | – | – | WiModem232, Zimodem, WiFi232, GSplus/KEGS modem; 2400–57600 baud |

- **Automatic** detection tries CoGS, FujiNet, Marinetti and Uthernet II in turn.
- **HTTPS without a TLS-capable card** works through a proxy on your LAN, such as
  [WebOne](https://github.com/atauenis/webone) or [Macproxy](https://github.com/rdmark/macproxy). Set
  it in *Settings > Network* or with `about:proxy=host:port`.
- **Clock sync**: the IIgs clock is set from the Internet on the first page load, using SNTP or the
  Time protocol (a CoGS card is asked for its own clock instead), with time zones and DST rules (`about:tz=+1eu`, `about:tz=-5us`, `about:tz=off`).
- **Status**: `about:net` shows card, IP, DNS and a connection test with its round-trip time. The tray
  icon shows the link state.

### Web browser

**Rendering**
- HTTP/1.0 with redirects, chunked transfer and cookies.
- Pages of any size are streamed; up to 16 KB of text is shown per page.
- Headings, paragraphs, lists, block quotes, tables with measured columns, `<pre>` and rules.
- UTF-8, Latin-1 and Windows-1252 with HTML entities. Scripts and styles are skipped.
- **Inline images** (up to 8 per page), mapped to the 16 desktop colours. GIFs are loaded directly;
  JPEG, PNG and WebP are fetched through the free wsrv.nl service as small GIFs (160 x 100), even from
  https sites without a TLS card. Click one to view it full size.
- Hidden parts of a page are left out: the `hidden` attribute, `style="display:none"` and
  `aria-hidden="true"` (menus, pop-ups and screen-reader-only text of modern sites).
- **Find on page**: Ctrl-F (or type `/word` into the address bar), Ctrl-G finds the next match.
- **Back is instant**: the last three pages are kept in memory; images are fetched again.
- **Centred text**: `<center>`, `align="center"` and `text-align:center` on paragraphs, divs and headings.
- **Long pages**: after 16 KB of text a *Read on* link loads the next part of the page.
- **Progress**: while loading, the status bar shows percent and a bar when the server sends the length.
- **Link menu**: Option-click on a link offers *Open link*, *Save target* and *Copy address* (paste in
  Notepad with Apple-V).
- **Status bar**: pointing at a link shows its address, as in Netscape.
- **90s extras**: `<marquee>` scrolls, `<blink>` blinks, `<table border>` gets grid lines, and
  `<img align=left>` / `align=right` puts a picture beside the text, which flows around it.

![A 90s home page: marquee, picture beside the text, framed table, scrolling status text](docs/screenshots/en/browser_retro.png)

**Forms:** text fields with a real cursor, password fields (shown as stars), hidden fields, check
boxes and radio buttons you can click, buttons, `<select>` and `<textarea>`; GET and POST.

**JavaScript (90s style):** `<script>` blocks run while the page loads and `document.write` output appears
in place; `alert`/`confirm`/`prompt` open a message window; `onclick` (links and buttons, also
`type=button`), `onsubmit` (`return false` stops sending), `<body onload>` and `javascript:` links work.
Scripts can read and set form fields, load pages (`location.href`, `history.back()`) and use `Math`, dates,
strings and arrays. Image rollovers work: `onmouseover`/`onmouseout` on links, `document.NAME.src`,
`document.images[n].src` and `new Image()` to preload. `window.status` and `defaultStatus` write to the
status bar, and `setTimeout`/`setInterval`/`clearTimeout` (up to four timers) drive the classic
scrolling status text. Long-running pages clean up their memory between timer runs. Numbers are fixed
point with three decimals. No external `<script src>` files. A script with an error is skipped; the
rest of the page shows as before.

![JavaScript in the browser](docs/screenshots/en/browser_js.png)

**Protocols:** `http`, `https`, `gopher`, `ftp`, `telnet`, `ssh`, `irc`.

**Bookmarks and history**
- Ctrl-D bookmarks the page into a folder, and `about:lz` manages bookmarks.
- Any bookmark can become the home page.
- The last 20 pages are listed at `about:verlauf`.
- The search engine is your choice: FrogFind (which makes modern sites readable), wiby.me or the
  DuckDuckGo HTML version.

**Downloads:** anything that is not a page goes to `*:Downloads` with a ProDOS file type derived from
its extension (`.shk`, `.bxy`, `.2mg`, `.gif`, `.txt`, `.s16` …). Ctrl-S saves the current page,
Option-click on a link opens a menu to save its target.

**FTP:** `ftp://host/path/` shows a directory as a page with folders, sizes and an up link. Click a file
to download it. It parses Unix, DOS/IIS and plain name listings.

**Picture to Paint:** Ctrl-P opens the page's first picture in Paint.

**Built-in pages**

| Page | What it does |
|---|---|
| `about:start` | start page with sites that work without https |
| `about:lz` | bookmarks, folders, search engine |
| `about:verlauf` | history |
| `about:wetter` | weather for a town (data from wttr.in) |
| `about:archiv` | the Asimov Apple II archive as a browsable list |
| `about:rss` | RSS/Atom news feeds, including a "without https" section |
| `about:bbs` | BBS phone book |
| `about:msdos` | MS-DOS prompt |
| `about:net` | network status |
| `about:keys` | keyboard shortcuts |
| `about:update` | checks GitHub for a new GS/OS95 version (needs https: CoGS, FujiNet or a proxy) |
| `about:cddb` | CD track name server settings |
| `about:proxy=…`, `about:tz=…` | proxy and time zone |

### Web server

*Start > Programs > Internet > Web Server* serves a folder of your IIgs to every browser on the
network, on port 80, over the Uthernet II or over Marinetti (any link layer it supports).

- **Folder of your choice**: click the folder line in the window and type a path (`*:WEB`,
  `/HD/HOMEPAGE` …); it is kept in `*:System:GSOS95.WEBSRV`. A missing folder is created with a sample
  page.
- `INDEX.HTML` (or `.HTM`) for folders, otherwise a folder listing; the content type follows the
  extension.
- **Visitor counter**: `<!--#counter-->` in an `.HTM(L)` file becomes the visitor number,
  `<!--#date-->` the date and time.
- **Guestbook** at `/guestbook` (or `/gaestebuch`): visitors leave their name and a message, stored in
  `GUESTBOOK.TXT` in the folder.
- **Status page** at `/status`: time, uptime, requests, visitors, bytes sent, free memory, folder and
  network.
- The window shows the address, the number of requests and the last five requests.

### GS Messenger

*Start > Programs > Internet > GS Messenger* is an instant messenger in the style of the early 2000s.
It runs over IRC: everyone in channel **#gsos95** on **irc.libera.chat** is a contact, whether they use
another IIgs or an ordinary IRC program.

<img src="docs/screenshots/en/messenger.png" width="480" alt="GS Messenger conversation">

- **Signing in**: display name (up to 16 characters), Return. The header shows the steps (starting
  network, finding server, connecting); errors appear in red with a number. A taken name gets a `_`.
- **Contacts**: groups *Online* and *Not online*; the figure shows green online, red busy, yellow away,
  gray gone. Click the header to change your own status.
- **Conversations**: one window per contact, up to four. 100 lines of history per conversation with
  scroll bar and arrow keys; long messages wrap at word boundaries; umlauts both ways; "is typing" and
  the time of the last message; **Nudge** shakes the other window.
- **30 smileys**: type `:-)` `;-)` `:-(` `:-D` `:-P` `:-O` `8-)` `:-S` `:'(` `:-@` `:-*` `XD` `:-|` `:-$`
  `O:-)` `>:-)` `<3` `</3` `(y)` `(n)` `(#)` `(c)` `(f)` `(g)` `(b)` `(t)` `(*)` `(8)` `|-)` `(^)`, or pick one
  with the face button. They are sent as text; real emoji from PCs and phones arrive as the matching
  picture. The full table with pictures is in the [User Manual](docs/GSOS95_User_Manual_Build_v2.4.12.pdf).
- **File transfer** (new in 2.2.2): *File…* lists the startup disk; the other side sees "wants to send
  you" with *Accept*/*Decline*. The file travels as CTCP `GSFILE` lines (Base64, 192 bytes per line, one
  line per second, about 11 KB per minute) with a checksum and arrives in `*:EMPFANGEN` with its file type
  and aux type. One transfer at a time, GS Messenger users only.
- **Pop-ups**: "has signed in" at the bottom right with a ding. Closing the window keeps you signed in;
  a new message opens its conversation.
- **Connection**: its own socket (Uthernet II socket 2, Marinetti, CoGS), so the browser stays free; if
  socket 2 fails (GSSquared) it shares socket 0. Not with the FujiNet or Wi-Fi modem. Plain text over
  port 6667.

### Chat

*Start > Programs > Internet > Chat* sends short messages between two IIgs on the network, like WinPopup
on Windows 95. Each message is one short TCP connection to port 6502 of the other machine
(`GSOS95-CHAT` CR reply address CR name CR text CR).

- Receiving needs the Uthernet II (socket 3) or Marinetti; sending works with every network card.
- Fields **To:** (address or host name) and **Name:**; type the message at the bottom and press Return.
  Both fields are kept in `*:System:GSOS95.CHAT`.
- An incoming message brings the window to the front (even if it was closed) and dings. If "To:" is
  empty, the sender's address is filled in so you can answer at once.

### Network Neighborhood, shared folders and Battleships

*Start > Programs > Internet > Network Places* opens the Network Neighborhood, which lists the GS/OS95 machines on the network. With the
Uthernet II it sends `GSOS95-WER` CR name CR features CR as a UDP broadcast to port 6502 (socket 1, shared
with DHCP/DNS/FTP data); every GS/OS95 with chat receiving on answers `GSOS95-HIER` CR name CR features CR.
With any card it asks saved addresses the same way over TCP port 6502. The list is kept in
`*:System:GSOS95.NETZ`.

- **Chat**, **Folder** (the other machine's web-server folder, listed with `GET /path/?gs95` as
  `D|F type aux length name` lines and copied to `*:Downloads` with type and aux type) and **Game**.
- **Battleships** over the same short TCP messages: `GSOS95-SPIEL` CR name CR command CR with E (invite),
  J (accept), S*xy* (shot), R*xyr* (result: 0 water, 1 hit, 2 sunk, 3 all sunk) and A (give up).

### Terminal, Telnet, SSH and IRC

- **Full-screen terminal** with 80 × 25 characters, the PC character set (CP437 box and block
  graphics) and 16 ANSI colours.
  - Colour mode (320 pixels, 4-pixel font) or sharp grayscale mode (640 pixels, 8×8 font); Apple-F
    switches.
  - ANSI/VT100: cursor addressing, erase, scroll regions, insert/delete, save/restore and cursor
    position reports.
  - Telnet negotiation (terminal type ANSI, window size 80×25, character mode).
- **BBS phone book** with up to 8 entries, plus "connect directly". It comes pre-filled with Captain's
  Quarters and Electronic Chicken.
- **File transfer**: ZMODEM downloads start automatically. XMODEM (128/1K, CRC/checksum) and YMODEM
  batch receive with Apple-D, XMODEM send with Apple-U, **ZMODEM send with Apple-Z** (sends `rz`, then
  the file in 512-byte data packets with CRC-16).
- **SSH** through the FujiNet: `ssh://user@host`. The password prompt appears in the terminal.
- **IRC**: `irc://[nick[:password]@]host/channel` in the browser window, mIRC style: timestamps, `<nick>`,
  `* actions`, private messages and notices, joins/parts as sentences, names list, mIRC bold (colours
  filtered), UTF-8, your nickname highlighted, CTCP VERSION/PING answered. Commands `/join` (switches the
  input channel), `/msg`, `/me`, `/query`, `/part`, `/names`, `/nick`, `/quit`; others go to the server as is.

### MS-DOS prompt

A full-screen `C:\>` prompt where drive C: is the boot volume. It is just for fun: it never changes
anything on disk.

| Command | |
|---|---|
| `DIR`, `CD`, `CD ..`, `CD \` | browse the disk |
| `TYPE file` | page through a text file |
| `CLS`, `COLOR 1E`, `ECHO` | screen |
| `DATE`, `TIME`, `MEM`, `VER` | system info, DOS style |
| `PING [-t] [-n count] host` | ICMP echo with a CoGS card; otherwise four TCP connects to port 80 with timings |
| `TRACERT [-h hops] host`, `PORTCHK host [port]` | route to a host, timed port check (CoGS card) |
| `MYIP`, `NETTEST` | local and public address; DNS, TCP and TLS test |
| `NSLOOKUP host` | DNS lookup |
| `IPCONFIG [/ALL]`, `WINIPCFG` | card, IP, mask, gateway, DNS, DHCP, MAC (with a CoGS card also Wi-Fi, firmware and free card memory) |
| `FINGER user@host` | the classic finger protocol |
| `WHOIS domain` | who owns a domain (IANA referral, then the registry) |
| `DICT word` | dictionary lookup on dict.org |
| `CURL address` | fetch a web page as plain text |
| `WEATHER place` | weather report from wttr.in (also `WETTER`) |
| `WIKI term`, `NEWS [feed]` | Wikipedia summary, feed headlines |
| `TELNET`, `FTP`, `TIME /SYNC` | open a connection, set the clock |
| `HELP`, `EXIT` | help, back to the desktop |

### ProDOS prompt

*Start > Programs > Tools > ProDOS* opens the same full-screen terminal with an Applesoft-style `]`
prompt. Paths are written the ProDOS way (`/SYSTEM.DISK/SYSTEM`) and are relative to the prefix.

| Command | |
|---|---|
| `CAT`, `CATALOG` | directory with name, type (`SYS`, `S16`, `TXT`, `DIR` …), blocks and date, plus blocks free/used/total |
| `PREFIX`, `PREFIX /VOL/DIR`, `PREFIX DIR` | show or set the prefix |
| `-NAME` | run a `SYS`, `S16` or `EXE` program (GS/OS95 comes back when it quits) |
| `HOME`, `HELP`, `MSDOS`, `BYE` | clear, help, switch to the MS-DOS prompt, quit |

Unknown commands answer `?SYNTAX ERROR`, of course.

### Paint

320 × 200 pixels in the 16 desktop colours, saved as standard `$C1` super hi-res pictures.

| Tools | Keys |
|---|---|
| pen, brush, eraser, spray can | **S** save |
| line, rectangle, filled rectangle | **Z** undo |
| ellipse, filled ellipse | **N** new picture |
| flood fill | arrows scroll the view |
| colour picker | **Esc** close (asks if unsaved) |
| text | |

Open any picture from the picture viewer with **B**, or grab a web picture with **Ctrl-P** in the
browser.

### Notepad

A small text editor for TXT and SRC files (double-click in the Explorer, or *Start > Programs > Tools >
Notepad*):

- Files up to 32,000 characters, word wrap at the window edge, resizable window.
- LF and CR LF line endings are converted to ProDOS CR on load.
- Mac Roman and Latin-1 umlauts are displayed, and umlauts can be typed on the keyboard.
- Keys: arrows, Apple-arrows (line start/end, page up/down), Option-arrows (word), Delete, Ctrl-D,
  and a click to place the cursor.
- Scrolling moves the screen with the 65816 block-move instruction.
- Apple-S saves; new texts ask for a path in the status bar. Apple-N starts a new text. Esc closes and
  asks first if there are unsaved changes.
- **Selection**: drag with the mouse, Shift-click, Shift with any cursor key, Apple-A for everything.
  Typing replaces the selection.
- **Clipboard**: Apple-C, Apple-X, Apple-V (up to 32,000 characters).
- **Find and replace**: Apple-F finds (case-insensitive), Apple-G finds again, Apple-R replaces all.
- **Undo**: Apple-Z undoes the last typing or deleting group; pressing it again redoes.
- **Print**: Apple-P sends the text to `.PRINTER` (CR LF line endings, form feed at the end).
- **E-mail**: Apple-E inserts a template (`To:`, `Subject:`, empty line), Apple-M sends the text.
- Text is drawn with a fast path that writes the glyph bytes straight into screen memory.

### E-mail and newsgroups

The browser speaks two more protocols:

- **`pop://name:password@server/`** shows the inbox (newest first, with sender, subject and date),
  **`pop://…/3`** shows message 3. Encoded subjects (`=?UTF-8?Q?…?=`, `?B?`), quoted-printable,
  Base64 and multipart messages (the text part is shown, HTML parts are rendered) are decoded.
  **`pops://`** connects with TLS on port 995 through a CoGS card. Special characters in the password
  are written as `%xx` (`@` = `%40`).
- **`about:email`** keeps your account (POP3 server, SMTP server, name, password, sender address,
  news server and news login) in `*:System:GSOS95.MAIL` and offers *Get mail* and *Read newsgroups*.
  *Start > Programs > Internet > E-Mail* opens it.
- **Replying and attachments**: a message page has a *Reply* link. It opens Notepad with `To:`,
  `Subject: Re: …` and the original text quoted with `> `; Apple-M sends it. Attachments are listed
  under the text; clicking one saves it (Base64 or quoted-printable decoded) to `*:Downloads:`.
- **Sending attachments**: add a header line `Attach: *:Downloads:PICTURE` (or `Anhang:`) above the
  empty line. The file goes out Base64-encoded as a second MIME part.
- **Sending**: write the mail in Notepad (Apple-E inserts `To:` and `Subject:`), then Apple-M. GS/OS95
  speaks SMTP with `EHLO`, `AUTH LOGIN` (if a name is set), several recipients separated by commas,
  UTF-8 for umlauts and an RFC 2047 encoded subject. Port 465 is encrypted with the CoGS card;
  ports 25 and 587 are plain.
- **`news://server/`** lists the Apple II groups; **`news://server/comp.sys.apple2`** shows the last
  30 articles (XOVER) with a link to older ones; clicking an article shows it. `news://name:pw@…`
  logs in with `AUTHINFO`. *Start > Programs > Internet > Newsgroups* goes to the news server from
  `about:email`.
- **Posting**: an article page has *Reply*, a group page has *New article*. Notepad opens with
  `Newsgroups:`, `Subject:` and (for replies) `References:` and the quoted text; Apple-M posts it with
  NNTP `POST` to the news server from `about:email` (with `AUTHINFO` if a news login is set; port 563
  is encrypted with the CoGS card).

### System tools

*Start > Programs > System Tools* has:

- **MS-DOS** and **ProDOS** prompts (see above).
- **System Monitor**: processor speed (and a one-second measurement of the real speed), total/free memory
  and largest block, versions, the clock, a map of all memory banks and the cards in slots 1–7. It shows
  the accelerator card with **-**/**+** for its speed and the switch for simulated crashes (**C** shows
  the crash dialog right away, **R** reads again).
- **Drives**: properties of each volume with file system, used/free/capacity and a Windows 95 style
  3D pie chart; `<` and `>` switch volumes.
- **ScanDisk** walks the volume directory and every subfolder, follows each file's index blocks
  (sapling, tree and extended files with resource forks) and compares the blocks in use with the volume
  bitmap. It reports lost blocks, cross-linked blocks, blocks in use but marked free, wrong block counts
  and invalid pointers. **R** repairs what can be fixed safely (cross-linked blocks get their own copy)
  and checks again.
- **Disk Defragmenter**: checks first, then copies every fragmented file (resource forks too) into one
  piece of free space, switches the directory entry only after the copy is verified and then frees the
  old blocks, so a power cut never loses a file. **New in 2.2.2:** it then packs the disk: each gap is
  filled with the largest file from further back that fits, otherwise the file after the gap moves back.
  In the end the files sit at the front and the free space lies in one piece at the end. The progress bar
  follows the real work (check to 50 %, joining to 75 %, then packing).
- Before repairing or defragmenting, GS/OS95 offers to back up the drive first.
- **Device Manager**, **Find** (all drives, Apple-F on the desktop), **Back up drive** (whole volumes
  as `.PO` images, weekly backup) and **Task Manager** (Ctrl-Apple-Delete).
- **Start-up check**: after a crash or a power cut, GS/OS95 offers ScanDisk or the last good settings.

### Extras and Music

*Start > Programs > Extras* holds the **Self test**, the **Log viewer** (`*:System:GSOS95.LOG`), the
**Magnifier**, a **Character map**, colour **Themes** and **Music**: a player for Amiga MOD modules
(4 channels on the Ensoniq chip) that also plays Scream Tracker 3 (`.S3M`) and FastTracker 2 (`.XM`)
modules by converting them in memory while loading. It has a pattern view, a spectrum, shuffle and a
mini player that keeps playing while you work.

### Simulated crashes

Off by default. When switched on in the System Monitor, about once every half hour a "Program not
responding" dialog appears for the window in front (*End Task* closes simple windows; Notepad and Paint
are never closed), and once in a while you get the blue screen. Each crash names a different exception,
24-bit address (bank/address, e.g. `E1/5BD0`) and module, as the real thing did. Purely for the 1995
experience – nothing really crashes.

### Games and accessories

Every game has its own icon in *Start > Programs > Games*.

![Games in the Start menu](docs/screenshots/en/start_games.png)

- **FreeCell**: game numbers 1–32000 deal exactly like Windows (Microsoft's random number
  generator). Click a card, then where it goes; double-click puts a card in a free cell. Several cards
  move at once as far as free cells and empty columns allow, and safe cards go to the foundations by
  themselves. N new game, R restart, U undo.
- **Hearts**: you against West, North and East, with the Windows rules: pass three cards (left,
  right, across, none), the 2 of clubs leads, follow suit, no hearts until hearts are broken, no
  points in the first trick. Hearts 1 point, queen of spades 13, all 26 shoots the moon. The game
  ends at 100 points. N new game.
- **Pinball**: one table with a dome, launch lane, three bumpers, two slingshots, three rollover lanes
  (all three lit: bonus and a higher multiplier, up to x5) and two flippers, three balls and a high
  score. Hold and release Space for the plunger; Z or Option for the left flipper, / or Apple for the
  right one; Esc pauses. The ball is real 8.8 fixed-point physics in three sub-steps per frame,
  timed by the system ticks, so the game runs at the same speed even if a frame is dropped.
- **Solitaire**: Klondike as in Windows. Drag cards, double-click to a foundation, draw one or three,
  undo, score and timer, and the bouncing-card victory animation.
- **Minesweeper**: 9 × 9 with 10 mines and a safe first click. Smiley button, mine counter, timer and
  saved best time.
- **Spider Solitaire** (1, 2 or 4 suits), **Ski Run** (watch out for the yeti after 2000 m) and
  **Battleships** against the computer or a second IIgs on the network.
- **Chess**: against the computer on five levels (Novice to Master), against a second player or a
  second IIgs. Opening book, promotion choice, draws by repetition and the 50-move rule, move list,
  captured pieces, undo, save and load.
- **Calculator**: 16 digits, percent, square root, square, 1/x, factorial, pi and memory keys.
- **Desk accessories** (NDAs) run in windows with a Win95 frame and get keyboard focus correctly.

### CD Player

Plays audio CDs on SCSI CD-ROM drives. It supports Apple's AppleCD SC, SC Plus and CD 150 with their
own commands, and AppleCD 300/600 and other SCSI-2 drives through the standard audio commands. Features:

- Track buttons, time display, play/pause/stop, previous/next track and eject.
- An inserted CD starts playing by itself (AutoPlay).
- Artist, album and track names come from **CDDB** over HTTP.

The patched SCSI CD driver on the image adds SCSI-2 "no disc" handling and fixes a hang after a disc
change.

> **Accelerators:** Apple's High-Speed SCSI card uses **DMA**. With accelerators that do not support DMA –
> for example the **AppleSqueezer GS** with acceleration and memory expansion on – the CD Player does not
> work. Switch the accelerator off for CD playback (AppleSqueezer GS: transparent mode) or run the SCSI
> card in its pseudo-DMA mode without DMA (DMA DIP switch 1 on the card; should work, not yet tested with
> GS/OS95). Older TransWarp GS cards need the "2B" GAL for
> DMA. Other accelerators have not been tested yet.

### Screen savers and the boss key

- Three screen savers, **Mystify-style lines**, a **3D maze** and a **Starfield**, take turns after 1–15 minutes
  (off by default).
- **Option-Apple-C** (or Ctrl-Apple-C in emulators without an Option key) shows a Windows 95 style
  "fatal exception 0E" blue screen. Any key brings the desktop back.

---

## Keyboard reference

| Context | Key | Action |
|---|---|---|
| Notepad | Apple-S / Apple-N / Esc | save / new / close |
| | Apple-arrows, Option-arrows, Ctrl-D | line & page, word, delete right |
| | Shift-arrows, Apple-A | select |
| | Apple-C / Apple-X / Apple-V / Apple-Z | copy / cut / paste / undo |
| | Apple-F / Apple-G / Apple-R / Apple-P | find / again / replace / print |
| | Apple-E / Apple-M | e-mail template / send |
| Everywhere | Tab | Start menu |
| | Apple-Tab | next window |
| | Esc | close window, menu, dialog or desk accessory |
| | Option-Apple-C, Ctrl-Apple-C | boss key |
| Explorer | Return, Apple-Down | open |
| | Delete, Apple-Up | parent folder |
| | Ctrl-N / Ctrl-E / Ctrl-D / Ctrl-P | new folder / rename / delete / properties |
| | Ctrl-X / Ctrl-C / Ctrl-V / Ctrl-A | cut / copy / paste / select all |
| | Ctrl-R / Ctrl-L | refresh / eject |
| Text fields | Option-arrow | word left/right |
| | Apple-arrow, Ctrl-A / Ctrl-E | start / end |
| Browser | Ctrl-R / Ctrl-D / Ctrl-B / Ctrl-S / Ctrl-P | reload / bookmark / bookmarks / save / picture to Paint |
| | Left arrow, space, arrows | back, page, scroll |
| Terminal | Apple-F | colour / grayscale |
| | Apple-D / Apple-U / Apple-Z | receive / send (XMODEM) / send (ZMODEM) |
| | Apple-Esc, Ctrl-] | hang up |
| Solitaire | N, U, D, A | new, undo, draw 1/3, auto-move |
| FreeCell | N, R, U | new game, restart, undo |
| Hearts | N, Esc | new game, close |
| Pinball | Space (hold/release), Z or Option, / or Apple, Esc, N | plunger, left flipper, right flipper, pause, new game |
| Spider | Space or D, 1/2/4, U, N | deal, suits, undo, new game |
| Ski Run | arrows, Space, Esc, N | steer, go, pause, new game |
| System Monitor | C, R, -, +, T | crash dialog, measure again, accelerator slower/faster, IIgs clock |
| Control Panel > Accelerator | -, +, T | slower, faster, IIgs clock |
| GS Messenger | Return, Esc, Up/Down | send, close conversation, scroll the history |
| Chess | U, S, L, Q/R/B/N | undo, save, load, promotion piece |
| Music | Space, N, M, O, S, P, - + | stop, next, mode, view, spectrum, pattern view, volume |
| Desktop | Apple-F, Ctrl-Apple-Delete | Find, Task Manager |
| Drives | Left/Right | previous/next volume |
| CD Player | space, S, E, L, I | play/pause, stop, eject, next drive, track names |

---

## Files on the disk

| Path | Purpose |
|---|---|
| `*:System:GSOS95` | the desktop application (OMF load file, about 1.1 MB) |
| `*:System:Start.GS.OS` | GS/OS loader with the GS/OS95 boot screen |
| `*:System:Boot95`, `*:System:GSOS95.SPL` | boot picture shown right after power-on, progress bar |
| `*:System:System.Setup:GSOS95.INIT` | Win95 look for all applications |
| `*:System:System.Setup:SPLASH95` | keeps the boot picture on screen while extensions load |
| `*:System:GSOS95.PREFS` | settings, windows, view options |
| `*:System:GSOS95.NET` | network settings, BBS phone book, home page |
| `*:System:GSOS95.LZ` | bookmarks and history |
| `*:System:GSOS95.LNK` | desktop shortcuts |
| `*:System:GSOS95.BIN` | Recycle Bin origins |
| `*:System:GSOS95.MAIL` | e-mail and news account (created by `about:email`) |
| `*:System:GSOS95.LOG`, `GSOS95.ABSTURZ` | event log, log of the session before a crash |
| `*:System:GSOS95.SCHACH` | saved chess game |
| `*:Downloads` | downloaded files |
| `*:EMPFANGEN` | files received in the GS Messenger |

---

## How it works

### Boot chain

```
power-on ─▶ PRODOS ─▶ *:System:Boot95          boot picture on screen immediately
                     ─▶ Start.GS.OS (patched)   picture kept, progress bar drawn
                         ─▶ GS/OS, drivers, System.Setup
                             ├─ SPLASH95        temporary init: keeps the picture during init loading
                             └─ GSOS95.INIT     permanent init: system-wide Win95 look
                         ─▶ *:System:GSOS95      the desktop; takes over the progress bar seamlessly
```

The progress bar is handed over without flicker. GS/OS95 detects the boot picture's palette and the
bar's frame and continues from the exact position.

### Program layout

GS/OS95 is a single GS/OS application (`S16`) made of thirteen OMF segments:

| Segment | Size | Contents |
|---|---|---|
| 1 Main | 62 KB incl. BSS | event loop, windows, Explorer core, desktop, Toolbox glue |
| 2 GFX + XCODE | 64 KB | icons, fonts, sprites, Finder functions, documents |
| 3 XCODE2 | 63 KB | web browser, HTML engine, Start menu, UI strings |
| 4 XCODE3 | 58 KB | network drivers, terminal, ZMODEM, calculator, Solitaire, CD Player |
| 5 XCODE4 | 62 KB | MS-DOS prompt, SSH, Paint, FTP, bookmarks, Notepad, calendar, blue screen, screen savers |
| 6 XCODE5 | 60 KB | System Monitor, accelerator detection, Self test, Log viewer, Compare, Character map, Magnifier, Themes, Explorer undo, simulated crashes, e-mail and news, Pinball |
| 7 XCODE6 | 57 KB | Control Panel > Accelerator, web server, chat, Network Neighborhood, shared folders, Battleships, Sticky Note, Appointments, picture viewer |
| 8 XCODE7 | 63 KB | JavaScript, browser extras, ShrinkIt packing, disk image writer, sounds, Device Manager, RAM disk backup, event log, Find |
| 9 XCODE8 | 63 KB | Back up drive, HDMI output, Disk Defragmenter, ScanDisk and its repair, drives, Properties with Details, chess engine and window |
| 10 XCODE9 | 64 KB | help, FreeCell, Hearts, Spider Solitaire, start-up check, music player, mini player |
| 11 XCODE10 | 59 KB | GS Messenger and file transfer, S3M/XM converter, chess opening book, Task Manager, Start menu icons, AppleSqueezer driver switch |
| 12 XCODE11 | 48 KB | CoGS card: driver, Settings > CoGS, network tools of the MS-DOS prompt, CoGS Web in the Internet window |
| 13 Stack | 16 KB | direct page and stack |

Code in a code bank runs with the data bank pointing at the main bank; its own variables are reached
with 24-bit addresses (`LDAL`, `STAL` … macros in `app.s`). The linker lists those operands like far
calls, so the loader fixes all three address bytes wherever GS/OS puts the segment. Code in different
banks calls each other through generated far-call tables (`JSLF xf_…`) and trampolines (`CALL`). The
build checks every far call (`farcheck.py`) and every short branch distance.

### Network stack

The network layer exposes one small API (`net_start`, `resolve`, `tcp_open`, `tcp_write`,
`tcp_readall`, `tcp_close`) with one driver per card:

- **W5100**: talks to the WIZnet chip's registers directly, does DHCP and DNS over UDP, and uses
  socket 0 for TCP. Socket 1 serves UDP and the FTP data connection.
- **CoGS**: a command interface to the card's Raspberry Pi Pico 2 W, with TLS on the card. The card
  sends the frames of all sockets through one queue, so the driver (`cogsdrv.inc`) keeps what comes
  for a socket nobody is reading (up to 12 KB) and hands it over when that socket is read.
- **FujiNet**: SmartPort `NETWORK` device calls (`N:TCP://`, `N:HTTPS://`, `N:SSH://`, `N:FTP://`).
- **Marinetti**: TCP/IP Toolset (tool `$36`) calls.
- **Modem**: Hayes `ATDT host:port`, with `NO CARRIER` as the end of data.

### Rendering

GS/OS95 draws its own UI directly into super hi-res memory. It uses fast routines for text, icons and
lines, and an off-screen buffer for window redraws so windows update without flicker. QuickDraw II
and the Window Manager are still started for desk accessories and the Toolbox.

---

## Building from source

**Requirements:** Python 3 (Pillow only for regenerating the boot picture) and [cc65](https://github.com/cc65/cc65)
(`ca65`, `ld65`).

```sh
git clone https://github.com/8-Bit-Shack/gsos95.git
cd gsos95/src
export CC65_BIN=/path/to/cc65/bin   # directory containing ca65 and ld65

python3 mkwebstr.py                 # browser strings (after changing src/BUILD)
sh buildapp.sh                      # -> GSOS95.S16 (the application SYSTEM:GSOS95)
sh mkboot61.sh                      # boot screen, BOOT95, START.GS.OS, GSOS95.SPL, SPLASH95
```

`buildapp.sh` checks far calls (`farcheck.py`), generates the assets, assembles `app.s` and links the
eleven code segments with `mkomf2.py`. The linker runs once per bank with shifted base addresses, and the
differences between those links yield the relocation table. If a branch is out of range, run
`python3 tools/fixbr.py`.

**Updating the disk image** (always start from a copy of the current image):

```sh
cp ../image/GSOS95_v*_System.hdv new.hdv
python3 update_app.py new.hdv GSOS95.S16
python3 tools/update_file.py new.hdv SYSTEM/START.GS.OS sys/START.GS.OS.95
python3 tools/update_file.py new.hdv SYSTEM/GSOS95.SPL sys/GSOS95.SPL
python3 tools/update_file.py new.hdv SYSTEM/BOOT95 boot95x/BOOT95
python3 tools/update_file.py new.hdv SYSTEM/SYSTEM.SETUP/SPLASH95 init95/SPLASH95
python3 tools/update_file.py new.hdv SYSTEM/SYSTEM.SETUP/GSOS95.INIT init95/GSOS95.INIT
python3 tools/inactive.py new.hdv   # Mr.Apple and DeskMaker inactive
python3 tools/checkimg.py new.hdv   # image = current build, right build number
python3 fsck.py new.hdv             # consistency check of the ProDOS volume
```

`tools/pdtool.py` is a small ProDOS library for reading and writing files, including tree files, inside
`.hdv`/`.po`/`.2mg` images.

---

## Test suite

`src/t3.py` and `src/emu.py` implement a 65816 CPU emulator with a high-level simulation of the
Toolbox and GS/OS calls GS/OS95 uses. The real build loads into it, and test scripts drive it with
mouse and keyboard events, inspect memory and render screenshots.

Simulated hardware:

| Simulator | Simulates |
|---|---|
| `w5100sim.py` | Uthernet II with scripted TCP/UDP servers (HTTP, DNS, DHCP, FTP …) |
| `cogssim.py` | CoGS card including TLS |
| `fujisim.py` | FujiNet SmartPort device incl. HTTPS, SSH and FTP |
| `marisim.py` | Marinetti TCP/IP Toolset |
| `modemsim.py` | Hayes Wi-Fi modem |
| `cdsim.py` | SCSI CD-ROM drive |

Before running tests, build once: `sh buildapp.sh` writes `app.lbl` (used by almost every test) and
`python3 init95/mkinit.py` writes `init95/init95.lbl` (for `ti*.py`). `tearly.py` takes an image path
(argument or `GSOS95_IMG`) and otherwise uses the newest image in `../image`. The tests print
`ALLES OK` (or `OK`). `t1.py` … `t69.py` are older one-off scripts from early development (some need
files of an old build such as `gs95.lbl` or `/tmp/quack.rsrc`) and are not part of the suite.

There are 81 test scripts in the suite. Some examples:

```sh
cd src
python3 tw1.py      # browser basics over Uthernet II
python3 tftp.py     # FTP with a fake FTP server: login, LIST, CWD, RETR, errors
python3 tlz.py      # bookmarks, folders, history, search engine, weather
python3 tpaint.py   # Paint tools
python3 tsol.py     # Solitaire
python3 tdosnet.py  # MS-DOS network commands
python3 tmail.py    # POP3, NNTP and SMTP against fake servers
python3 tfc.py      # FreeCell: Microsoft deal #1, moves, auto-play, win
python3 tmail.py    # POP3, SMTP, NNTP incl. posting, reply, attachments in both directions
python3 tbrw.py     # Browser: find, forms (password/check box/radio), Back from memory, hidden parts, JPEG via wsrv.nl
python3 tjs1.py     # JavaScript: document.write, functions, loops, arrays, strings
python3 tjs2.py     # JavaScript: onload, onclick, alert/confirm, javascript: links, onsubmit
python3 tjs3.py     # JavaScript: 63 single cases from testpages/js_faelle.txt
python3 tjs4.py     # JavaScript: window.status, timers, rollover with preloading, memory clean-up
python3 tbro.py     # Browser: marquee, blink, table borders, images beside the text
python3 trun.py     # Start > Run: typing, OK, message (from Rob Perissi's port)
python3 tmouse.py   # Settings > Mouse: fast mouse on ROM 01 and ROM 3 (from Rob Perissi's port)
python3 ttbar.py    # double-click on the left end of a title bar closes the window
python3 tws.py      # Web server: *:WEB, index page, listing, redirect, files, 404/501, HEAD
python3 tws2.py     # Web server: visitor counter, date, status page, guestbook (POST), choosing the folder
python3 twsm.py     # Web server over Marinetti
python3 tpb.py      # Pinball: plunger, flippers, bumpers, ball stays on the table, speed
python3 thc.py      # Hearts: deal, passing, rules, 13 tricks, scoring
python3 tx5.py      # System Monitor, drives, ScanDisk on a real ProDOS bitmap, Defrag, crash dialog
python3 tsd.py      # ScanDisk check on the real image, then with lost/cross-linked/free-marked blocks
python3 tchat.py    # Chat over the Uthernet II: receive on port 6502, send, window pops up
python3 tchatm.py   # Chat over Marinetti
python3 tnetz.py    # Network Neighborhood: broadcast, answers, TCP probe, chat from the list
python3 tsv.py      # Battleships against the computer
python3 tsvn.py     # Battleships over the network (simulated opponent)
python3 tfr.py      # shared folders: raw listing from the web server, browsing, copying with file type
python3 tshk.py     # ShrinkIt packing, checked with nufx.py (NufxLib algorithms) and its CRCs
python3 tdimg.py    # writing .po (800 KB) and .dsk (140 KB, DOS order) images to a disk
python3 tsnd.py     # media player: WAV 8/16 bit, mono/stereo
python3 twx.py      # ZMODEM/XMODEM/YMODEM both ways with a fake BBS
GSOS95_IMG=../image/GSOS95_v2412_System.hdv python3 tearly.py   # boot path inside the image
```

Every test prints `ok …` lines and finishes with `ALLES OK` (German for "all OK") or `FEHLER` ("error").

---

## Source code map

<details>
<summary><b>Desktop and Explorer</b></summary>

| File | Contents |
|---|---|
| `app.s` | main program: start-up, event loop, includes everything |
| `windows.s` | window stack, moving, taskbar |
| `geom.s` | resizing, scroll bars, maximize |
| `finder.s`, `ext.s`, `x3ext.inc` | Explorer functions: menus, folders, rename, Recycle Bin |
| `tree.s` | folder tree |
| `listview.s` | details view and sorting |
| `dragdrop.s`, `multisel.s` | drag & drop, multi-select |
| `prog.s` | copy/move progress dialog |
| `preview.s` | text preview in Properties |
| `docs.s` | opening documents, picture viewer |
| `icons.s` | Finder icon files (`$CA`) |
| `links.s`, `plist.s` | desktop shortcuts, Start menu lists |
| `startsub.s` | Start menu submenus |
| `x5.s` | XCODE5: dispatch for window kinds 29–33, text and drawing helpers |
| `mon.inc`, `drv.inc`, `scan.inc` | System Monitor, drive properties with pie chart, ScanDisk/Defrag |
| `fc.inc`, `hc.inc`, `pb.inc` + `pbgeom.inc` (from `mkpb.py`), `crash.inc` | FreeCell, Hearts, Pinball, simulated crashes |
| `x5net.inc`, `x5mail.inc`, `x5reply.inc`, `x5ftp.inc` | POP3/NNTP pages, e-mail account, SMTP and NNTP posting, attachments, reply, FTP login/upload |
| `pro.inc`, `zsend.inc` | ProDOS prompt, ZMODEM upload |
| `mkx5str.py`, `x5texte.py` | XCODE5 strings (German/English) |
| `settings.s` | Control Panel |
| `desk.s`, `wdef.s` | desk accessories and their Win95 frame |
| `more.s` | BASIC programs, volume copy, formatting |
| `snd.s`, `ssv.inc` | start-up chime, screen savers |
| `deskpat.s` | desktop patterns |
| `mines.s` | Minesweeper |
| `bsod.inc` | blue screen |

</details>

<details>
<summary><b>Internet</b></summary>

| File | Contents |
|---|---|
| `web.s` | browser window, page loading, keys |
| `url.inc` | URL parsing, HTTP request and header |
| `html.inc` | HTML to formatted text |
| `img.inc`, `gif.inc` | inline images, GIF decoder |
| `forms.inc`, `lineed.inc` | forms, text field editor |
| `wsrv.inc` | web server on socket 2 of the Uthernet II or over Marinetti: folder choice, counter, guestbook, status page (XCODE6) |
| `chat.inc` | chat between two IIgs: socket 3 of the Uthernet II or Marinetti listen on port 6502, sending over the TCP layer (XCODE6) |
| `sdiag.inc` | ScanDisk check: directory walk, block map, comparison with the volume bitmap (XCODE7) |
| `netz.inc` | Network Neighborhood: UDP broadcast on socket 1, TCP probes, list window (XCODE6) |
| `sv.inc` | Battleships against the computer or over the network (XCODE6) |
| `fr.inc` | shared folders: listing and copying from another IIgs's web server (XCODE6) |
| `shk.inc` | ShrinkIt packing: NuFX v3 records, RLE + LZW/2 like NufxLib, CRC-16 (XCODE7) |
| `dimg.inc` | writing disk images to floppies, DOS-order reordering (XCODE7) |
| `snd7.inc` | system sounds and the WAV media player (XCODE7) |
| `js.inc` … `js6.inc` | JavaScript: lexer and values, arithmetic, statements, objects, built-ins, browser glue and message window (XCODE7) |
| `js7.inc` | JavaScript: status bar, timers, `onmouseover`/`onmouseout`, image rollovers and preloading, heap clean-up (XCODE7) |
| `bro.inc` | browser: marquee, blink, table borders, images beside the text (XCODE7) |
| `x7.s` | eighth code bank: text helpers, includes the JavaScript files and `bro.inc` |
| `cookie.inc`, `proxy.inc` | cookies, HTTPS proxy |
| `dl.inc` | downloads |
| `fav.inc`, `lz.inc` | about: pages, bookmarks, history, search, weather |
| `gopher.inc`, `ftp.inc` | Gopher, FTP |
| `pfilt.inc` | Asimov archive and RSS filters |
| `term.inc`, `vt.inc`, `xfer.inc`, `bbs.inc` | Telnet/IRC, ANSI terminal, file transfer, phone book |
| `ssh.inc` | SSH |
| `net.s` | network API and Uthernet II driver |
| `cogs.inc`, `fujinet.inc`, `mari.inc`, `modem.inc` | other card drivers (CoGS: slot search and entries here, the driver itself in `cogsdrv.inc`, XCODE11) |
| `netdlg.inc`, `ntp.inc` | network dialog, clock sync |

</details>

<details>
<summary><b>Programs</b></summary>

| File | Contents |
|---|---|
| `dos.inc`, `dosnet.inc` | MS-DOS prompt |
| `paint.inc` | Paint |
| `calc.inc` | Calculator |
| `sol.inc` | Solitaire |
| `cd.inc`, `cddb.inc` | CD Player, CDDB |
| `ed.inc` | Notepad |
| `cal.inc` | Date/Time with calendar |

</details>

<details>
<summary><b>System tools, Extras and Messenger (Build 2.1.76 and later)</b></summary>

| File | Contents |
|---|---|
| `acc.inc`, `acw.inc` | accelerator detection; Control Panel > Accelerator (XCODE5, XCODE6) |
| `st.inc`, `lg.inc`, `cmp.inc`, `zt.inc`, `lu.inc`, `ds.inc`, `un.inc` | Self test, Log viewer, Compare, Character map, Magnifier, Themes, Explorer undo (XCODE5) |
| `dm.inc`, `rdsave.inc`, `log.inc`, `fs.inc`, `qs.inc` | Device Manager, RAM disk backup, event log, Find, quick start (XCODE7) |
| `drvimg.inc`, `bk.inc`, `df.inc`, `scan8.inc`, `drv8.inc`, `pt.inc` | Back up drive, block backup, Disk Defragmenter, ScanDisk, drives, Properties (XCODE8) |
| `hd.inc`, `hm.inc`, `tp.inc` | AppleSqueezer HDMI output, speed per program (XCODE8) |
| `sce.inc`, `scu.inc`, `scbook.inc` | chess engine, chess window, opening book (XCODE8, XCODE10) |
| `rb.inc`, `mu.inc`, `mm.inc`, `sp.inc` | start-up check, music player, mini player, Spider Solitaire (XCODE9) |
| `msn.inc`, `msemo.inc`, `mft.inc` | GS Messenger, its 30 smileys (from `tools/mkemo.py`), file transfer (XCODE10) |
| `cv.inc`, `mufd.inc`, `qm.inc`, `qk.inc`, `asrv.inc` | S3M/XM converter, playback helpers, Task Manager, Start menu icons, AppleSqueezer driver switch (XCODE10) |
| `cogsdrv.inc`, `doscogs.inc`, `cogspanel.inc`, `cwwin.inc` | CoGS card: driver, MS-DOS prompt tools, Settings > CoGS, pages from the card's engine (XCODE11) |
| `mkcogsimg.py`, `cogsicon.py` | make an image for owners of a CoGS card from the release image |

</details>

<details>
<summary><b>Boot, system extension, tools</b></summary>

| File | Contents |
|---|---|
| `boot95x/boot95x.s` | `*:System:Boot95`, the picture right after power-on |
| `boot95/boot95.s`, `boot95/early.s`, `boot95/mksplash.py` | boot screen inside Start.GS.OS, picture generator |
| `init95/init95.s`, `sf95.s`, `ctl95.s` | GSOS95.INIT: title bars, Open/Save dialogs, controls |
| `init95/spl95.s` | SPLASH95 temporary init |
| `mkomf2.py` | OMF linker with SUPER relocations |
| `mkboot61.sh`, `tools/*.py` | boot files, ProDOS image tools, system file patching |
| `assets.py`, `mkicons.py`, `font*.py` | icons, fonts and sprites |
| `mkwebstr.py` | browser and help strings (German/English) |

</details>

---

## Version history

| Version | Highlights |
|---|---|
| **2.0** | Desk accessories, drag & drop, volume rename/erase, custom file icons |
| **2.3–2.4** | Documents open with their application, details view, multi-select, find, Control Panel, BASIC launch, volume copy |
| **2.5** | Resizable windows, six windows, progress dialogs, context menus, desktop shortcuts, Start submenus, start-up chime, screen saver, new boot picture |
| **2.6** | Minimize, Show Desktop, folder tree, Win95 Minesweeper, picture viewer for APF |
| **2.7–2.9** | GSOS95.INIT: Win95 title bars, Open/Save dialogs, buttons and check boxes for all applications |
| **2.10** | Internet: Uthernet II and CoGS drivers, web browser, Gopher, Telnet, IRC, HTTPS, clock sync |
| **2.11** | Full-screen ANSI terminal, BBS phone book |
| **2.12–2.13** | FujiNet, Marinetti and Wi-Fi modem support, network tray icon, cookies |
| **2.14** | Text cursor editing, sound playback, help page, update check, new boot screen by Daniel |
| **2.15–2.16** | CD Player with CDDB track names |
| **2.17** | Apple's GS/OS bug fixes integrated, instant boot picture |
| **2.4.10** | Defragmenter moves subdirectory blocks (`dx_mdirs` marks them in the owner map, `dx_dmove`: copy, then parent entry, chain links, header pointers of all entries, parent pointers of child directories, then free). DOS 3.3: the map shows the VTOC allocation at the question (`dz_peek`). Tetris as window kind 76. The 2.4.9 launcher window is gone: the new programs are regular Start menu entries with 9x9 icons 40–45 drawn from bank X12 (`xf_ss_kicon12`). Tests: tdfs4 (nested and multi-block directories, reachable after every third write), ttet. Forced restart after a defragmenter run that moved blocks (`dx_after`/`dx_reboot`, no file writes before OSShutdown). Music: samples split over two DOC tables (`xf_mu_split`, A plays 2^k-9 bytes, swap, B plays the rest once) and compressed loops (`tl_squeeze`) before streaming/halving; independent check `tmega.py` (DOC simulation `tools/docsim.c` against a plain ProTracker renderer `tools/modcmp.py`). Volumes sharing a name are listed once (`xf_ui_vdup`). Task Manager load history (`cp_tick`, `xf_ui_cpug`), stopwatch/timer run in the background, editor centres narrow glyphs in their cell (`cell_off`), tree keeps the icon of the opened drive (`tb_selfk`), CoGS page scroll bar draggable (`cw_drag`), hourglass/pointer leftovers (`bz_overase`, `bz_same`). |
| **2.4.11** | Music: a late sound-chip interrupt from one of the player's own oscillators (channel no longer streaming, e.g. timer and stream interrupt pending together and the tick started a new note first) was passed on to the Sound Tool Set and stopped the machine with "Unclaimed Sound Interrupt 08FF" on real hardware (present since streaming, 2.3.0). `xf_st_irq` now claims it and only switches off that oscillator's interrupt; "nothing pending" is claimed too; foreign oscillators still go to the old vector. Tests: `tmuirq.py` 3b, endurance run `tmustress.py`. Streaming budget: `st_cal` measures at load time how many bytes go into the sound RAM in 50 ms and allows only that many streamed samples and simultaneously streaming channels (`STMAX`, about 40 % of the CPU); the rest is reduced as without streaming (a 390 KB S3M with 16 streamed samples froze real hardware). Battleships: the computer's turn evaluated the sound call's return value instead of the shot result and kept firing with sound on (`sv_tick`). Chess: red frame around the king's square in check/mate (`xf_ui_scfr`, `sc_frame`). Game sounds without touching the games: `gs_run` watches their state variables (Minesweeper, Solitaire, FreeCell, Spider, Chess, Snake, Tetris, Pinball, downhill) and plays the system sounds; new short sound 7 (tick). Tests `tgsnd.py`, `tmustress.py` (SLOW=n simulates a slow sound chip access), `tchess.py`. |
| **2.4.12** | New programs in X12 (window kinds 71, 78-83): Reversi and Connect Four against the computer or for two players (`bg_*`), 2048 (`n2_*`), Memory (`me_*`), Sudoku with six verified puzzles reshuffled on every start (`su_*`), Breakout (`bo_*`), unit converter (`uv_*`, 32-bit fixed point), address book (`ab_*`, `*:System:ADRESSEN.DAT`), world time (`wz_*`). Best scores in `*:System:GSOS95.HSC` (`hs_tick`). Start menu: sixth group Brain games (a group holds 13 entries at most). Sounds for Solitaire, Hearts and the new games. MOD Player: I shows how the tune is played, T switches streaming (kept in GSOS95.UI2), status marks V/S; streaming budget relaxed (`STMAXS` = 4 x (STMAX + 1) samples, `STMAXC` = STMAX + 2 channels) after 2.4.11 reduced too much. Paint: the window no longer moves (it draws at fixed screen positions; dragging left the canvas behind and hung). CDDB: if the configured server does not answer, the second one is tried once (`cd_fb`). Tests `tbrett.py`, `tneu.py`, `tneu2.py`, `tneu3.py`, `tpaintd.py`. | Second round: window kinds 84-88 in X12 - Sokoban (`ko_*`, levels checked by a solver in `tools/soklv.py`), Hangman (`hg_*`), Tasks (`td_*`, `*:System:AUFGABEN.DAT`), Piano (`kv_*`, system sound Ding at 13 pitches via `FXFRQ`), Clock (`uh_*`, sine table). Start-menu icons `mk_all` moved to bank X3 (`mkicons.inc`) because X12 is full (about 250 bytes left). Address book key M opens the editor with To:/Subject: (`mr_eadr`); `xf_ed_text` now keeps PDST across `ed_mem` (reply into a closed editor showed garbage). MOD Player check box Stream (`xf_ui_stbox`). Same-named volumes: `vd_ask` renames the second ProDOS volume by rewriting the name in block 2, then restarts. Tests `tneu4.py`, `tvdren.py`. | Third round: **fourteenth code bank X13** (segment 14 `CODE13`, `x13.s`, `ui13.inc`, helpers `x13h.inc` = `x12h.inc` with `uD_`/`yD_`, texts `x13texte.py`; `mkomf2.py`, the `JSLF`/`FXSEG` macros (`FXN`), `farcheck.py` and the test loader extended; direct page/stack is now segment 15). Kinds 84-88 moved there from X12, new: 89 Maze (`ly_*`, partial redraw via `LYPART`), 90 Mahjong (`mj_*`), 91 Table (`kk_*`, 32-bit hundredths, `*:System:TABELLE.DAT`). `tools/addprog.py` registers a program (g9 tables, `wincont`, title, Start menu). Tests `tx12.py` (X13 ping), `tneu5.py`, `tneu6.py`, `tneu7.py`. | Breakout wall patterns (`bo_pt`, `BOLV`); address book `AB_MAX` = 48. | Fourth round (X13): kind 92 Hardware test (`hw_*`: patterns via `sx_begin`/`sx_end`, memory test with `NewHandle` 64 KB `$C018` per tick, paddles via `$C070/$C064`, `DRead` 32 blocks per tick); screen savers `xf_ss_rain`, `xf_ss_fire`, `xf_ss_snow` (`xf_ss_pick` now cycles 0-6); `xf_mu_sort` sorts the MOD Player list (called from `mu_scan`); streaming: `STMAXS` = 31, `STMAXC` = max(4, STMAX + 2); Connect Four `c4_think` (two-ply search with `c4_w1`); Maze/Sokoban use `redraw_win` only - partial drawing does not survive the buffered redraw of the real system. Tests `tneu8.py`, `tssv.py`, `tbrett.py` (six games against a double-threat player). | Hardware test page 5 (`hw_chips`, `hw_doc`, `hw_d5`): ROM version from `$FF:FB59`, word sum over `$FE/$FC..$FF`, speed from 20000-cycle loops over 30 ticks (25 on PAL, `$C02B` bit 4), `$C02E` line counter, DOC RAM pattern test through the Sound GLU, `STCB`/`STMAXC`. | `lv_tick` (ui12.inc) refreshes background windows of kinds 54, 57, 88, 83 with `redraw_rect`, one per second; test `tlive.py`. |
| **2.4.9** | Defragmenter: owner map (one word per block, built once per compaction round) replaces the per-gap index scan; tree files move block by block (master index, sub-indexes, data); only changed bitmap blocks are written; on volumes over 1600 blocks a second question quick/thorough (`xf_ui_skkey`), thorough = always slide first (`xf_ui_dfpre`); time left from visited files (passes) or moved blocks (compaction). DOS 3.3 (`dz_*`): whole disk into memory, new layout built and verified file by file, only changed blocks written. Bank X12 window kinds 71–77 behind one dispatcher (`xf_u12_*`): launcher, hex viewer, stopwatch/timer, Snake, disk copy, CoGS details (STATUS extension, CARD_INFO, TLS_INFO per CoGS SDK 1.0). Looks: window shadows (`xf_ui_shadow`), pointer designs (`CURSPRV`), desktop minis, Explorer snaps to a screen half (`xf_ui_dragend`); settings in GSOS95.UI2. Tests: tdfs3 (20 MB, tree files, blocks above 32768), tdos33, tapps, thex, tdc, tci, tvis2. |
| **2.4.8** | Defragmenter compacts (bank X12, `xf_ui_dfslide`): for volumes up to 1600 blocks `df_comp` first slides the file behind a gap forward block by block (bitmap, data, pointer, then free – consistent after every write, batches of 32 blocks with one index write). Up to six further rounds (`xf_ui_dfagain`); files still fragmented are joined through the free tail (`dx_gather`: whole file to the tail, clearing a window behind a piece, or parking the small front piece). Fix: the "directory block seen" table is cleared before each round. The map shows free/partly/used per cell live (`dx_state`). ScanDisk redraws on a second Start and has a legend for cells beyond the disk. Mini player volume slider can be dragged. Chess: last computer move as a blinking yellow frame. Own full-bin picture, fade-out on shutdown, cascade windows. Tests: tdfs (800K, power-loss snapshot after each of ~1300 writes, map check), tdfs2 (random 140K disks, Esc and write-error cases), tchb, tfade. |
| **2.4.7** | Desktop and comfort (all in bank X12). A second click that turns into a drag is a drag, not a double-click: the double-click on icons and Explorer entries counts on release without movement (`xf_ui_dbl`). Option-click on the free desktop opens a menu: tidy up icons (also brings Readme back), date and time, themes, Readme (`xf_ui_dkctx`). The playlist survives a restart (`*:System:GSOS95.PLS`). A drive can be dragged from the My Computer window onto the Recycle Bin to eject it. Autostart: if the boot volume has a folder `AUTOSTART`, the first text document in it opens in the editor and the first piece of music plays after start (`au_run`). Small settings files share `cf_load`/`cf_save`. ScanDisk/Defragmenter on floppies: the first block read of the check could fail and was counted as an "invalid block pointer" (0 folders, 0 files, all used blocks "lost"); reads are now tried three times, a remaining read error is shown as "cannot read the disk: $xxxx" (`SDRE`), the bar is full after a repair and zero changes read "no errors left, nothing changed". Bank X8: tables and variables moved to the front, because addresses loaded as values must stay below $FF00 for the second link. |
| **2.4.6** | Fixes. Readme is a window of its own again (kind 70, system font, scroll bar; lines from `mkreadme.py` via `rdtab.inc`) - the editor's fixed-width font looked odd; the text files `LIESMICH`/`README` stay on the disk. The boot screen showed the old build number: the image is now built with `mkboot61.sh` and checked with `tools/checkimg.py` again. Music window: the "List n/m" area reached 8 pixels past the window frame. Chess: the line of captured pieces could run past the window (several pawns are now written as a number, "3P"). ScanDisk/Defragmenter: a block read is tried three times and a ProDOS volume that cannot be read shows the GS/OS error number instead of "ProDOS volumes only". |
| **2.4.5** | Desktop: icons can be placed freely (drag to an empty spot; offsets per icon in `*:System:GSOS95.ICO`), the Recycle Bin shows paper when something is in it, Readme opens the text file `*:LIESMICH` / `*:README` in the editor (version, creator, licence, credits; generated by `mkreadme.py`; the built-in window remains as a fallback). Music: playlist across folders (up to 16 pieces; press L in the music window or drop music files on it; "List n/m" next to the volume, a click on it clears the list; the end of a piece continues with the list even in single mode). Balloon when the network connects or disconnects. Designs > Hide taskbar: the taskbar disappears three quarters of a second after the mouse has left it and returns at the bottom edge or with an open menu (LKF bit 3). Accessory windows get the dithered title gradient (not testable in the emulator). All of it lives in bank X12 (ui12.inc). |
| **2.4.4** | Thirteenth code bank (XCODE12, OMF segment 13 "CODE12", stack segment now 14; x12.s, ui12.inc, helpers x12h.inc, texts x12texte.py) - GS/OS95 needs 64 KB more RAM. In it: a small program icon in every title bar and taskbar button; three buttons in the Explorer's menu row (change view, delete, properties) with tooltips; underlined access letters in the menu row, opened with Option + letter; status line shows the size of the selection; Apple-Tab shows a selection bar with the icons of all windows while the Apple key is held; a balloon over the tray names the next piece when the Jukebox moves on and the music window is not in front; volume slider in the small player over the note; playing time (m:ss) in the music window. Also: frames zoom between the old and the new area on maximise and restore. Fixed: when Start was clicked while its tooltip was showing, a column of the desktop stayed visible under the menu (the tooltip is now removed before the input draws anything, and its area is restored on whole bytes). Drag and drop moved into the new bank and extended: icon outline instead of a frame, target frame, Option copies, drop on a program window opens the file, drop on the desktop makes a shortcut, taskbar buttons bring their window forward while dragging; desktop icons can be dragged onto the Recycle Bin (shortcut: remove, drive: eject, Readme: hidden until restart). Tip of the day is on by default (the stored switch is inverted: bit set = off). 2.4.3 was not released. |
| **2.4.2** | Comfort. Explorer: a yellow label shows the full name when the pointer rests on a truncated one; a letter key jumps to the next entry starting with it; dragging from an empty cell draws a selection frame and marks every icon whose centre lies inside; a click on an empty cell clears a multiple selection. Program windows (kinds 23 and up) reopen where they were closed, until restart. Music: thin progress line under the display, a click on it continues at that position; the bar spectrum no longer clears its area on every frame. Scroll bar tracks of Explorer, browser and GS Messenger dithered like the new bar. Tip of the day (window kind 69, eight tips, off by default; Designs > Tips or the box in the window). OK in the network dialogs is a default button. |
| **2.4.1** | Hourglass: when the hourglass that lies over the picture while a click is processed was painted over, patches of the old background stayed behind wherever the new content had the same colour as the hourglass (white window over the white of the hourglass); it is now removed row by row, all or nothing, at its own position, and it no longer paints into the window animation. Music modules (.MOD, .S3M, .XM, MOD.name) have their own icon and type name in the Explorer. Music player: mode "All" is now called Jukebox, and Play on a marked folder in Jukebox or Shuffle mode enters it and plays it piece after piece; fourth view "Pixels": spectrum in 49 columns over five octaves as luminous dots with peak hold (computed from pitch, level and overtones of the channels - the IIgs cannot sample its own mixed output, so it is not a true FFT). Scroll bars repeat while the mouse button is held on an arrow or the track (Explorer, browser, music list, GS Messenger): after 0.4 s, then 15 times a second. |
| **2.4.0** | Look and feel (look.inc, bank X11). Title bars with a dithered gradient: base colour on the left, in quarter steps (ordered 2 x 2 dither) to a partner colour on the right - active: the standard colour closest to the brightened title colour of the scheme (xf_tgpick, chosen again with every colour scheme), inactive: dark grey to the window grey. Window animation: seven XOR frames, one video frame each, grow from the mouse pointer when a window opens, shrink to its centre when it closes and travel to and from the taskbar button on minimise and restore. Music list with a real scroll bar (arrows one line, track one page, thumb draggable; generic component xf_sb_draw / xf_sb_click). Default buttons with a black outer frame and a dotted focus rectangle (OK in Run, input and settings dialogs, message boxes, Yes in confirmations). Start menu: underlined access letters, working as keys while the menu is open; stripe with a gradient from black to the title colour. Active taskbar button dithered grey/white. Tooltips: the pointer resting 0.6 s on Start, a quick-launch icon, a window button (full title), the note, the network icon or the clock (date written out) shows a yellow label. Greyed entries are embossed. Designs has four new switches: animation, drag windows with their contents, tooltips and the sound scheme (off / messages / all: short generated sounds for opening, closing and messages); stored in GSOS95.NET (offsets 2020 and 2021). |
| **2.3.1** | Level bars and spectrum: dithered gradient - nine zones, every second one a checkerboard of the two neighbouring colours (mu_fill2: colour byte with two nibbles, drawn row by row with the nibbles swapped on odd rows). |
| **2.3.0** | Music: tick from the sound chip and streaming of large samples, modelled on NinjaTrackerPlus. Timer: oscillator 30 runs free over page 0 (filled with $80, silent) with interrupt enable, frequency = 2 x tempo - (tempo + 64) / 128 (249 = 50 Hz); the sound interrupt vector $E1002C is redirected to xf_mu_dt (old vector kept and chained for foreign oscillators, restored on stop). The heartbeat stays as fallback: MUDTC is reloaded by every timer interrupt and counted down per frame; at 0 the heartbeat counts ticks itself again. Both tick entries save and restore the sound GLU state ($C03C mode bits, $C03E/$C03F). Streaming (must.inc, bank X11): only if the timer interrupt has arrived at least once (MUDTOK, probed while loading). Samples of 32760 bytes and more, then the largest one each time the plan does not fit, stay in main memory (SASTR) instead of being shrunk; each channel gets a 2-page buffer at the top of the sound RAM; oscillators A/B play the two halves in swap mode with interrupts, the interrupt (xf_st_irq/st_poll) refills the half that just finished with the next 256 bytes (auto-increment), loops run in the source, the end is padded with zeros and the last oscillator set to one-shot; xf_st_all re-checks every tick. While a streamed song plays, GS/OS95's own sounds stay silent; otherwise xf_mu_dtoff releases the vector for FFStartSound and xm_tick re-arms the timer. Player shows "S n" (n samples streamed) after the volume. Level bars: five steps (dark green, green, yellow, orange, red); streamed notes drive the bars too. Defragmenter: the abort message now shows cause, block and GS/OS error (S write, L read, V verify, E entry changed). Tests tmutim.py, tmustr.py (new), tmuirq.py, tcv.py, tmufx.py adapted. |
| **2.2.9** | Music quality. XM: volume envelopes (converter appends 31 x 16-byte heads + 31 x 326-byte per-tick curves behind the volume plane, MUENP; player xf_mu_env: sustain, loop, key-off, fadeout, quarter-step volume), key-off as $FE in the volume plane (the effect of the cell is kept; 2.2.8 lost it when the cell also had an effect), volume-column slides ($7x/$8x per tick, $9x/$Ax once) and volume-column tone portamento, linear-frequency slides computed per tick from the running period (finetune byte bit 6, xf_mu_lin), tone portamento keeps the sounding instrument's scale, instrument per channel carried across pattern borders, vibrato phase as in FT2. MOD/all: loop tables stretched with interpolation in eighths (xf_mu_lerp) instead of repeating single points; short loops stored 2/4/8... times (power of two) - 2.2.8 used the largest multiple, whose passes were unequal and buzzed; samples shrink up to 1/128 (MU_HFMAX = 7) instead of 1/4, so no instrument is dropped any more, the oscillator resolution is raised accordingly (mu_szr/mu_fdiv) and shrunk data is averaged (xf_mu_avg); duplicate and never-played samples take no sound RAM (xf_mu_dup1/2); E9x before the first note no longer divides by zero; master volume for $C03C comes from Battery RAM $1E instead of reading the register back; with a 50 Hz frame rate ($C02B bit 4) the tick counter uses 250 instead of 300 (exactly one tick per frame at tempo 125). Tests tmulin.py (new), tcv.py, tmudoc.py, mktracker.py extended. |
| **2.2.8** | Up to 12 channels: MU_MC = 12 (oscillators 6..29), mu_sigs knows 10CH/12CH, CV_MAXCH = 12, cv_nch/cv_tags write 10CH/12CH, bar tables for 10 and 12 channels, labels 1-9/A/B/C; sound-file playback moved to Sound Tool generator 1. XM pitch: a first pass over the patterns (ZXPRE) finds the smallest period per instrument, xm_kcalc derives an octave shift k (0..3) so that all its notes are >= 113, cv_pxm computes base * frac >> (14 + octave - k) and folds only above 4095 (CVFMX); the sample's finetune byte carries $80 (wide periods) and k << 4. Player: SAOC/MUWIDE from that byte, mu_pclmp allows 4095, mu_fdiv shifts k less (rest by doubling the result), loop period >= $8000 uses 3 fraction bits, loops <= 128 bytes are written as the largest multiple <= 256 into the 256-byte table (mu_lmul) so high notes no longer hit the 320 limit. xm_scale converts 1xx/2xx/3xx/4xy (linear: xx * 237 * P >> 16). RBBUF aliases MUNM. tools/cvref.py and tools/modref.py mirror everything (tcv.py compares byte for byte); test tmu12.py. |
| **2.2.7** | busy.inc reworked: heartbeat 30 Hz; after 0.1 s without bz_ok the task moves the pointer itself from the mouse firmware screen holes ($047C/$057C, $04FC/$05FC), used only after xf_bz_cal saw them agree with the Event Manager position at two places (BZHOK). Hourglass when BZT >= BZTH (threshold follows the usual main-loop pass time BZTYP, so a steadily slow loop keeps the arrow) or after BZIOW ticks of GS/OS calls (bz_io before every jsl $E100A8/$E100B0 counts them; 3 per pass = busy); BZHOLD keeps it for at least 1 s. While key_wrap/click keep the pointer hidden (BZWRAP) the task overlays the hourglass (bz_over) and restores the background only where its own pixels are still there. Screen addresses are computed ($2000 + line * 160), never taken from linetab, which points into the offscreen buffer during redraw_rect. Sand is colour 13. Test tbusy.py. |
| **2.2.6** | Busy hourglass (busy.inc, bank X6): a heartbeat task (10 Hz) counts BZT; mainloop and every loop that waits for input reset it via bz_ok (CALL bz_ok after GetNextEvent). After 0.5 s without a reset the task draws one of four hourglass frames (tools/mkbusy.py, bzspr.inc) into the pointer box from savebuf; skipped while CURLK (cur_show/cur_hide running), OFFON, CURNDA, VTON, SHUT, pointer hidden or Super Hi-Res off. bz_ok/cur_show restore the arrow; tools_down removes the task (xf_bz_down) before Quit. Test tbusy.py. |
| **2.2.5** | ScanDisk repair: sk_cmp frees lost blocks only if this pass read the whole tree (SKEP/SKED/SKUNK = 0), and a block count is only corrected if no block of that file failed to read (SKEP0); xl_run (df_walk mode 1) skips a directory block it has already claimed, so a folder pointing to itself or a looping block chain ends; t3.BADREAD simulates read errors; test tsdrep.py (2.2.4 hangs on it). |
| **2.2.4** | CoGS card support by Rob Perissi merged (pull request #2): code bank X11, driver `cogsdrv.inc` keeps frames of other sockets, Settings > CoGS, CoGS page in Settings > Network, MS-DOS network tools, CoGS Web in the Internet window, clock from the card, Device Manager names the card; browser tab fix (Ctrl-N to tab 2/3 showed tab 1); HTTP redirects only to http/https (a redirect to about: ran the command, to ftp://...?put= uploaded a file), test tredir.py. Image: no GSOS95.LAUF/log from the build machine, CoGS.Web and the CoGS control panel included. |
| **2.2.3** | redraw_rect hides the pointer again on every redraw (the 2.2.1 rr_curhit shortcut left pointer debris on GSSquared/real hardware); only the Messenger caret blink (RRCH=1 from ms_bfld) may leave a pointer outside the field; redraw_menu also clears an open program group (xf_s2_off, KR=320), test tmenu2.py. |
| **2.2.2** | Messenger file transfer (mft.inc, CTCP GSFILE O/A/D/C/B/E, base64 192 bytes per line, one line per second, checksum, *:EMPFANGEN, test tmft.py); Defragment compaction pass (df_comp: file list in the handle, fill each hole with the largest fitting file from behind, else move the file after the hole back; progress 50-75-100 %, test tdf.py); Control Panel > Accelerator (acw.inc in X6, kind 67): TransWarp GS via firmware jump table $BC:FF00, ZipGS switches $C059/$C05C, AppleSqueezer SD/image/J2 info; asrv.inc moved X8 → X10; test tacw.py. |
| **2.2.1** | GS Messenger: history MC_HN=100 lines per conversation with scroll offset MCSC/count MCHC, scroll bar + arrow keys; word wrap (ms_wrap); 30 smileys from tools/mkemo.py → msemo.inc (shortcuts + UTF-8 emoji, ms_emo), picker button; `cld` after every GS/OS/toolbox call and at the main loop (GSSquared delivered decimal mode, which broke ADC-based parsing); caret blink redraws only the input field (ms_bfld), redraw_rect hides the pointer only if it intersects (rr_curhit); emulator Open never reuses a refnum. Tests tblink.py, tmsn.py. |
| **2.2.0** | Messenger: if the W5100 connect on socket 2 fails (GSSquared), retry on socket 0 (MSSOCK); test tmsn.py with S2FAIL=1. |
| **2.1.99** | fillrect and text output (ui_s2) hide the pointer only around the single area that intersects it (fr_curhit), mu_direct no longer hides it; Minesweeper (kind 20) no longer treated as a modal dialog when clicking other windows (test tfront.py); Messenger: sign-in steps and NERR shown, blinking caret, header/field layout. |
| **2.1.98** | GS Messenger (msn.inc, bank X10): IRC-based instant messenger on its own connection (W5100 socket 2 / Marinetti MRIP2 / CoGS socket 2, net layer swapped to a private 64 KB bank), CAP away-notify, WHO for status and GS detection, CTCP NUDGE/TYPING, toast pop-up; test tmsn.py with a mock IRC server. Playback engine: volume writes cached, register-based multiply, DP-based 32/16 division plus a 64-entry frequency cache (mufd.inc in X10) - average tick cost about halved, worst row tick down from 14840 to ~7700 instructions. |
| **2.1.97** | S3M/XM volume column kept as a separate volume layer read by the engine (verified byte for byte against tools/cvref.py and tick for tick against modref on real modules), conversion progress box and faster sample loops; chess levels Novice/Master (depth 4 with time limit); unique Start menu icons (bank X10); Task Manager moved to bank X10; pointer no longer hidden for every live update; Defragmenter live map and "already defragmented" message. |
| **2.1.96** | The music player plays Scream Tracker 3 (.S3M) and FastTracker 2 (.XM) modules: a converter in bank X10 turns them into a MOD in memory while loading (first 8 channels, first sample per instrument, periods from C2SPD / relative note + finetune, XM patterns split into 64-row chunks, effect translation incl. volume column). Verified byte for byte against a Python reference converter (tools/cvref.py) and tick for tick against the playback reference. Fixed: channel sample-rate scale was not reset on a new piece. |
| **2.1.95** | Fixed wrong branch distances that executed a random instruction on real hardware (chess save/load, ScanDisk/Defragmenter progress bar); the build now checks every `bxx *+N`. Defragmenter verifies every write and the directory block before switching an entry. New code bank X10 (segment 11). Chess: promotion choice, opening book, draws by repetition and 50-move rule. Shuffle plays every piece once. Interrupt audit with music running during 20 tests. Hardware checklist (docs/Hardware-Testliste.md). |
| **2.1.94** | ScanDisk folder queue is now a ring buffer (before, ScanDisk stopped reading after 192 folders and reported their blocks as lost); "not everything read" is reported honestly and lost blocks are then not counted as errors; backup question before every repair/defragmentation. Player remembers view and volume; DOC pages 1-7 are saved while playing and used for samples. Chess: move list, captured pieces, save/load. |
| **2.1.93** | Important fix: the MOD player's interrupt tick changed a program pointer (PSRC) without restoring it; with music playing, ScanDisk, repair and the defragmenter could report false errors and write a directory block to the wrong place. ScanDisk and Defragmenter progress bars now follow the real work. Spectrum can be shown below the level bars (key S, +Spectrum button), View button, mini player hides the big player, grey tray note when idle. |
| **2.1.92** | Better MOD sound: an instrument number without a note no longer switches the playing sample's pitch and loop data; sound RAM is packed densely (largest tables first, a sample only occupies the pages up to its stop byte, 58 KB usable) so samples are rarely halved or dropped; samples over 32 KB are halved instead of truncated; all 32 DOC oscillators enabled like NinjaTrackerPlus. Spectrum view (key O), live display only draws when the player is on top, tray note always visible as a player launcher, no black line above the clock. Chess: undo (U) and three levels. Four new colour schemes and seven new wallpapers. ScanDisk and Defragmenter: choose the drive with < and >. |
| **2.1.91** | Optimisations: the music player's live display draws directly into its window and only what changed (about 18,000 instead of 180,000 instructions per update, 7.5 times a second - the desktop no longer slows down while music plays). Chess: evaluation kept up to date with every move (piece-square table), quiescence search generates captures only, sorts them by victim value and stops after 4 plies: 30-45 % faster in quiet positions, and tactical positions that took 96 million instructions (over two minutes) now take 2.6 million. Compare: unchanged lines are summarised as "..." with one line of context, so large files fit. |
| **2.1.90** | **Chess** (Start > Programs > Games): against the computer (alpha-beta search 2 plies + captures, about 3-9 s per move on a stock IIgs) or over the network against a second IIgs, using the chat transport ("GSOS95-ZUG" messages to port 6502, opponent = chat partner); click a piece, then the target; castling, en passant, promotion to queen; check, mate and stalemate detection; Resign, Flip. Move generator verified with perft against reference counts. **Compare files**: select two files in the Explorer, context menu > Compare: text files line by line like diff (longest common subsequence, up to 250 lines / 32 KB each), "-" red only in A, "+" green only in B; binary files byte by byte. |
| **2.1.89** | Mini player: a click on the note in the tray opens a small window above the clock with title, position, progress bar and Pause/Next/Stop/Player (Space, N, S, P; Esc closes, the music keeps playing). Pause in the music engine (tick stops, all oscillators muted). Oscilloscope in the player (key O): reads the sound chip's current sample of each oscillator and draws the waveform per channel. New screen saver "Flying Windows"; while music plays it is chosen automatically and its speed follows the level of the first four channels. Fix: the player's live display stood still with the interrupt tick of 2.1.88. |
| **2.1.88** | Music player timing and sound: the tick now comes from the 60 Hz VBL interrupt (Heartbeat task) instead of polling, so the tempo stays even while the desktop draws; sound-chip accesses are locked against interrupts (the Sound Tool Set's interrupt handler could otherwise hit between register number and value); per-channel volume has headroom (max 192 instead of 255). If no interrupt arrives for 0.5 s the player falls back to polling. |
| **2.1.87** | Music player sound fixed: the sound chip's frequency was too high for samples of 512 bytes or more (now computed with the right resolution per table size and rounded), loops run without gaps or clicks (two oscillators per channel in swap mode; the loop is resampled to the chip's table size), samples that do not fit are reduced one by one instead of all at once. File list: "Up" and "Drives" buttons, folders and drives open with one click, *:MUSIK is resolved so Up works, Amiga names MOD.xxx are shown, up to 96 entries, modules up to 1.25 MB; modules with more than 8 channels (e.g. 28CH) get a clear message. Self test: every line starts at the left edge again. Explorer tree: floppy drives get a small floppy icon (and a large one in the right pane). Taskbar: new network icon (two computers). Start menu: a group (e.g. System Tools) disappears at once when a program is started; System Tools and Extras have their own icons (monitor, ScanDisk, defrag, device manager, find, backup, task manager, music, magnifier). |
| **2.1.86** | **Fix:** Disk Defragmenter crashed with "System memory was damaged" ($0681) as soon as it started working (DRead parameter block 2 bytes too short; the transfer count overwrote the buffer handle); ScanDisk and drive diagnostics had the same gap. Music player: all ProTracker effects (0–F, E0–EF), finetune, stereo, 4/6/8 channels, old 15-instrument Soundtracker modules, large modules reduced automatically; pattern view (P); note icon in the taskbar tray while music plays. Explorer: View > Two windows (one above the other). Clock: "Net clock" sets the time over the network at every start. |
| **2.1.85** | Start menu: Programs split into Tools and System Tools; group lists can no longer run off the top of the screen (items could not be clicked and the menu did not close). Music player rebuilt: file list with folders and all drives, per-channel level meters, position, volume, buttons Play/Stop/Next, play modes Single/All/Shuffle; four more original demo MODs in MUSIK. Themes: clickable wallpaper list with preview. Startup check after an improper shutdown (ScanDisk, last known good settings). Editor: Apple-L go to line. New code bank X9 (games and help page moved there for room). |
| **2.1.84** | New Start menu group Extras: Self test (report on build, memory, accelerator, slots and devices incl. whether the CD is seen as CD-ROM; saves *:GSOS95.TEST), Log viewer (GSOS95.LOG / GSOS95.ABSTURZ, writes *:FEHLERBERICHT.TXT), Music (4-channel MOD player on the Ensoniq DOC, keeps playing in the background, files in *:MUSIK, double-click .MOD), Magnifier (4x/2x around the pointer), Character map (collect characters, copy to clipboard), Themes (8 colour schemes, wallpapers from IIgs $C1 pictures in *:HINTERGRUND, converted to desktop colours). Explorer Ctrl-Z undoes rename and moves (also to the Recycle Bin). HDMI: second Apple-H = star field screen saver; music shows four rainbow level bars. ScanDisk R and the Defragmenter first ask whether to back up the drive. |
| **2.1.83** | HDMI second screen on the AppleSqueezer GS Turbo (Apple-H): large clock, date, free memory, window count; IIgs pictures ($C1) open on HDMI while it is on. Screenshot of the desktop as 256-colour BMP (Apple-#). ScanDisk R also fixes cross-linked blocks (one file gets its own copy). Defragmenter handles extended files and compacts files towards the front. Weekly automatic backup in Back up drive (A). Several selected files/folders into one ShrinkIt archive. Properties get a Details tab with storage type, forks, blocks, fragment count and access. Drives/ScanDisk/Defragmenter moved from bank X5 to X8 (X5 had 0.1 KB left, now 9 KB). |
| **2.1.82** | ScanDisk repairs: after a check, R marks used-but-free blocks as used and, when the volume is otherwise intact, frees lost blocks and corrects wrong block counts, then checks again. The Disk Defragmenter now really works: after an error-free check it copies each fragmented sapling/tree file into one contiguous free area, switches the directory entry, then frees the old blocks (a power failure leaves at most lost blocks). HDMI picture viewer becomes a slide show: Right arrow/Space and Left arrow step through the .BMP files of the folder. Five 320×200 sample pictures in HDMI.BILDER (generated by `src/tools/mkbmpdemo.py`). An unreadable CD is never offered for formatting, also when the CD driver does not report the CD-ROM device ID (for example another CD driver): GS/OS95 asks the drive itself (SCSI INQUIRY) and shows "GS/OS cannot read this data CD" instead; Format in My Computer refuses CDs. New tool `src/tools/add_dir.py`. |
| **2.1.81** | Task Manager (Ctrl-Apple-Delete or Accessories): lists open windows and free memory, closes a window. Back up drive (Accessories): writes a drive as a ProDOS image file *:ABBILDER:NAME.PO (sparse) or onto an AppleSqueezer SD card image, and restores it (never onto the startup drive). Speed per program: *:SYSTEM:GSOS95.TEMPO with lines `NAME=MHz` sets the AppleSqueezer speed before a program starts. Find opens with Apple-F; a leading # searches inside text and source files. The help moved to the ninth code bank and covers the new features. Experimental: 256-colour BMP pictures on the HDMI output of the AppleSqueezer GS Turbo (core 27). |
| **2.1.80** | Crash log: GS/OS95 writes rare events (start, end, disk changes, CDs, messages, program launches) to *:SYSTEM:GSOS95.LOG, each line closed at once; if a session ends without shutting down, the log becomes SYSTEM:GSOS95.ABSTURZ and the Device Manager says so. RAM disk backup now only copies new and changed files and removes deleted ones (copies keep the original date). Fast start (Device Manager, key Q): GS/OS95 keeps a copy of itself on the RAM disk; the new start program SYSTEM:START (START95) launches that copy when it matches, so returning from other programs is fast. Find (Start > Programs > Accessories > Find): searches all drives for names containing the typed text, Return opens the folder. AppleSqueezer SD card images (.ASSDDEVICEx) show as "SD card image" in My Computer; the Device Manager warns when ASSDDriver is missing. RAM disk backup to the SD card: create RAMDISK.PO on the card (`src/tools/mksdimage.py`), GS/OS95 then copies the RAM disk block by block into that image when shutting down and back at start-up; RAM disk size 32 MB (ProDOS) or 224 MB (HFS, key G); speed measurement (key M) with estimated backup times. ASSDDriver and the 224 MB driver ship inactive and are switched on when a suitable card is found; backup is now on by default and an unformatted RAM disk is formatted before restoring. Data CDs: double-click never opens the CD Player any more; a drive answering on two SCSI numbers is listed once; small CD/RAM icons in the folder tree. |
| **2.1.79** | AppleSqueezer RAM disk: the card's RAM disk driver (DRIVER.A from the AppleSqueezer disk) was disassembled, rebuilt and fixed: transfers across the 16 MB boundary no longer land on block 0, no reads/writes past the end of the 32 MB, no phantom device without the card, the start-up task only formats an unformatted disk. It sits inactive as SYSTEM:DRIVERS:ASRAMDISK; GS/OS95 switches it on when an AppleSqueezer (core 7 or newer) is found and tells you to restart, and switches it off again without the card. The Device Manager shows the state. |
| **2.1.78** | RAM disk backup: when turned on (Device Manager, key A) GS/OS95 copies the RAM disk to *:RAM.SICHERUNG when shutting down and restores it at start-up if the RAM disk is empty; key S backs up at once; an empty RAM disk never overwrites a backup, and a failed backup keeps the previous one. CD-ROM: a data CD that is still spinning up is no longer mistaken for an audio CD (the table of contents is checked, no auto-play, it is read again a few seconds later). Device Manager: slots 14/15 shown as 6/7, type $0002 as "drive (firmware)", size and volume name for every drive. Close box: the cross is centred |
| **2.1.77** | System Monitor: "Measure" button for the speed test; RAM disks (device ID $000E, e.g. the AppleSqueezer RAM disk) get their own icon in My Computer; Device Manager shows the AppleSqueezer SD card, its mounted images (name, size, state) and a note on the card's RAM disk, plus the size of every RAM disk; the shut-down dialog reminds you that RAM disk contents are lost when switching off |
| **2.1.76** | Device Manager (slots incl. "internal port", accelerator and DMA, all GS/OS devices with type, slot and the SCSI drive identification); System Monitor measures the real speed (key B); shared clipboard between two IIgs (Network Neighborhood, "Clipbrd", up to 200 characters); updates over the network: `src/tools/updateserver.py` on a Mac shows up as "Update-Server", its shared folder offers "Update" when a newer build is available (old program kept as SYSTEM:GSOS95.ALT); CD Player hint now "Turn off DMA: SCSI switch 1 up" (confirmed on real hardware) |
| **2.1.75** | My Computer always shows CD-ROM drives: a data CD as a drive with a CD icon, an audio CD as "Audio CD" with a music CD icon (double-click opens the CD Player), an empty drive as "CD drive"; before, a drive without a readable data CD was missing |
| **2.1.74** | "About GS/OS95" (Explorer and Help) shows the current build number, generated from BUILD at every build, instead of the old fixed "Version 2.18.0" |
| **2.1.73** | CD Player: buttons and track buttons show a short pressed animation when clicked |
| **2.1.72** | CD Player: if a drive or driver rejects PLAY AUDIO MSF ($47), it now also tries it via DStatus, then PLAY AUDIO TRACK/INDEX ($48) and PLAY AUDIO(10) with LBA ($45); if everything fails, the first line shows the error code, the SCSI command and the sense data (e.g. "Error $0027 on $47, Sense 05/24/00"); space between vendor and product name ("MATSHITA CD-ROM CR-8004") |
| **2.1.71** | "Keep" box in the System Monitor: the chosen accelerator speed is set again every time GS/OS95 starts (only for the same kind of card; GS never below 3 MHz) |
| **2.1.70** | Accelerator speed while running: the System Monitor's "-"/"+" buttons (or keys) switch the AppleSqueezer through its control-panel speed steps via its speed register and the ZipGS in 6.25 % steps; T toggles the IIgs clock; the stored speed is restored when GS/OS95 quits; the card's flash is never written |
| **2.1.69** | System Monitor detects accelerator cards (AppleSqueezer, AppleSqueezer GS / GS Turbo with core version, speed, RAM/XRAM and DMA; ZipGS with speed, cache and DMA); the CD Player warns by itself when an accelerator without DMA and a SCSI card are installed together; about 2.7 KB more room in the main code bank (rarely used dialogs moved to a far bank) |
| **2.1.68** | Note on the CD Player with accelerators without DMA (AppleSqueezer GS) in the docs and the built-in help |
| **2.1.67** | Network Neighborhood (UDP broadcast and TCP probes on port 6502), shared folders from another IIgs's web server (copied with file type), Battleships against the computer or a second IIgs, File > Compress (ShrinkIt, LZW/2, NufxLib-compatible), writing 140 KB/800 KB disk images to floppies, system sounds and a WAV media player |
| **2.1.66** | ScanDisk really checks the disk: it walks every folder and file, follows the index blocks and compares the blocks in use with the volume bitmap (lost, cross-linked, in use but marked free, wrong block counts, invalid pointers); new Chat program for WinPopup-style messages between two IIgs (Uthernet II or Marinetti, port 6502) |
| **2.1.65** | Eighth code bank (XCODE7) with JavaScript and the browser extras, so there is room again; own Start menu icons for every game; the blue screen and the "not responding" dialog show a different exception, 24-bit address and module each time; Ski Run steers with the arrow keys and stops with Esc or a click again (keys now come from the event queue), Pinball's Esc works too and its ball can no longer slip through the top left corner |
| **2.1.64** | JavaScript rollovers (`onmouseover`/`onmouseout`, `img.src`, `new Image()`), `window.status`, `setTimeout`/`setInterval`; link addresses in the status bar; `<marquee>`, `<blink>`, table borders, images beside the text; web server over Marinetti with a folder of your choice, visitor counter, guestbook and status page; fixes: tables no longer centre the rest of the page, the web server no longer rejects `/` after a request for `/..` |
| **2.1.63** | Fixes from [Rob Perissi's CoGS port](https://github.com/rperissi/gsos95-cogs): boot picture without stripes on real hardware, fast mouse at once (ROM 01/3), GSOS95.INIT control IDs, Start > Run text field, CoGS card in any slot, Mr.Apple/DeskMaker inactive, close by double-clicking the left end of a title bar, Finder icons for shortcuts |
| **2.1.62** | Web server on the IIgs (Uthernet II, port 80, folder `*:WEB`, index pages, folder listings, request log) |
| **2.1.61** | Small 90s-style JavaScript in the browser: `document.write`, `alert`/`confirm`, `onclick`, `onsubmit`, `onload`, `javascript:` links, form fields, `Math`, dates; boot screen shows the right build number again |
| **2.1.60** | Extract ShrinkIt archives (.shk/.sdk/.bxy) by double-click; Pinball with drop targets, extra ball and outlanes, pointer and close box work during play |
| **2.1.59** | Browser text colours, tabs (Ctrl-T/N/W) and file upload in forms; IRC nick list window (`/nicks`); FTP over CoGS and Marinetti |
| **2.1.58** | Sticky Note, Appointments & Alarm with reminders, scientific calculator (sin, cos, tan, ln, log, e^x, x^y), picture viewer with slide show; seventh code bank (XCODE6) |
| **2.1.57** | Spider Solitaire, Ski Run, 3D maze screen saver; MS-DOS `WIKI`, `NEWS`, `TELNET`, `FTP`, `TIME /SYNC`; `CURL https://` with a TLS card |
| **2.1.56** | MS-DOS `CURL` (web page as text) and `WEATHER`/`WETTER`; address bar shortcuts `wiki term` and `weather place` |
| **2.1.55** | IRC in mIRC style: timestamps, actions, private messages, mIRC bold/colours, UTF-8, highlight, CTCP, `/me` `/query` `/part`, nickname and password in the address |
| **2.1.54** | Browser: Apple-V pastes into the address bar, CSS bold, `gemini://` via a gateway; MS-DOS `WHOIS` and `DICT`; network fix for servers that greet first |
| **2.1.53** | Browser: centred text, *Read on* for long pages, percent progress bar, link menu (open / save / copy address) |
| **2.1.52** | Browser: find on page, password fields, clickable check boxes and radio buttons, instant Back, hidden elements left out, JPEG/PNG via wsrv.nl, Option-click saves a link |
| **2.1.51** | Pinball |
| **2.1.50** | Posting to newsgroups (reply and new article), sending e-mail attachments |
| **2.1.49** | Hearts, e-mail reply with quoting, saving attachments, test plan for real hardware ([docs/Testplan.md](docs/Testplan.md)) |
| **2.1.47–2.1.48** | Notepad (selection, clipboard, find/replace, undo, print, faster drawing), Date/Time calendar; FreeCell, System Monitor, drive properties with pie chart, ScanDisk and Defrag, ProDOS prompt, opt-in simulated crashes, e-mail (POP3/SMTP), newsgroups (NNTP), FTP login and upload, ZMODEM upload |
| **2.18** | Software archive, ZMODEM/XMODEM/YMODEM, RSS news, Calculator, Solitaire; builds 2.1.40–2.1.45 added the MS-DOS prompt, Paint, SSH, Mystify, blue screen, FTP, bookmarks with folders, history, weather, DOS network commands and a SUPER relocations tried and reverted (2.1.46) |

The full history is in [docs/README_EN.txt](docs/README_EN.txt) (English) and
[docs/LIESMICH.txt](docs/LIESMICH.txt) (German).

---

## Known limits

- JavaScript is a small 90s-style subset (no external `<script src>`, no DOM beyond forms and images, up to
  four timers; numbers have three decimals). There is no CSS beyond colours, bold, hiding and centring;
  JPEG/PNG need the wsrv.nl service. Sites made for vintage computers work best: FrogFind, 68k.news,
  wiby.me, textfiles.com.
- HTTPS needs a CoGS or FujiNet card, or else a proxy. SSH needs a FujiNet. FTP uploads and the GS Messenger need the
  Uthernet II, CoGS or Marinetti; the web server and receiving chat messages need the Uthernet II or
  Marinetti (a CoGS card does not accept incoming connections).
- The GS Messenger talks unencrypted over port 6667 and sends files only to other GS Messenger users, one
  at a time, at about 11 KB per minute.
- E-mail and news passwords are stored in plain text in `*:System:GSOS95.MAIL`, and without a CoGS
  card they travel unencrypted.
- ScanDisk checks ProDOS volumes only and leaves invalid block pointers alone. The Disk Defragmenter does
  not move folders, so small gaps can stay in front of them. Back up before repairing or defragmenting.
- TransWarp GS support and the FujiNet and Wi-Fi modem drivers have not been tested on real hardware yet.
- In other applications, radio buttons, scroll bars and menus keep Apple's look.
- 5.25" drives are not listed in the Open/Save dialogs, and an empty 5.25" drive takes about 20 seconds
  to answer.

---

## Roadmap and ideas

- Network drives in the Explorer
- Group conversations in the GS Messenger
- More testing on real hardware (see [docs/Testplan.md](docs/Testplan.md) and
  [docs/Hardware-Testliste.md](docs/Hardware-Testliste.md))

---

## FAQ

**Does it replace GS/OS?**
No. GS/OS95 is a GS/OS application that replaces the *Finder*. GS/OS, the Toolbox, desk accessories,
control panels and applications all keep working. *Shut Down > GS/OS mode* switches to Apple's Finder.

**Will my applications still work?**
Yes. Applications start from the Explorer and you return to GS/OS95 when they quit. ProDOS 8 programs
(SYS) work too.

**Is it slow on a 2.8 MHz machine?**
GS/OS95 draws its UI with its own optimized routines instead of QuickDraw. The start-up time is mostly
GS/OS loading; GS/OS95's own initialization takes about half a second.

**Why German?**
GS/OS95 started as a German project. All UI text exists in both languages and the switch is instant.
The source comments are in German.

**Can I use only the Win95 look without the desktop?**
Probably. `GSOS95.INIT` is a standalone system extension: copy it into `*:System:System.Setup`. It was
developed with the system files on this image; other setups are untested.

---

## Contributing

Bug reports, test results from real hardware and pull requests are welcome. Please:

- Run the relevant `src/t*.py` tests before submitting.
- Keep new features in a code bank with free space (XCODE6 and XCODE3 currently have the most room; the main bank, the graphics bank, XCODE8 and XCODE9 are full).
- By contributing you agree that your code is released under the GPLv3, like the rest of the project.
- Describe your emulator or hardware setup in bug reports (machine, ROM, RAM, cards).

---

## Credits

- **Marc Golombeck**: creator of GS/OS95
- **Daniel**: boot screen design
- **Rob Perissi**: CoGS card support in GS/OS95 (driver, Control Panel > CoGS, MS-DOS network tools, CoGS Web in the Internet window, Build 2.2.4), the [CoGS port of GS/OS95](https://github.com/rperissi/gsos95-cogs) and fixes found on real
  hardware (boot picture, fast mouse, GSOS95.INIT control IDs, Start > Run, CoGS slot search, title bar close)
- **luma.core**: 8×8 PC font (MIT license)
- Thanks to the authors of GSSquared, Marinetti, FujiNet, CoGS and the Apple II community

---

## License

Copyright © Marc A. Golombeck and contributors.

GS/OS95 is free software: you can redistribute it and/or modify it under the terms of the
**GNU General Public License** as published by the Free Software Foundation, either **version 3** of the
License, or (at your option) any later version.

GS/OS95 is distributed in the hope that it will be useful, but **without any warranty**; without even the
implied warranty of merchantability or fitness for a particular purpose. See the [LICENSE](LICENSE) file for
the full text.

Forks and ports (such as the CoGS port) are welcome; they carry the same license. The 8×8 PC font from
luma.core is MIT-licensed, which is compatible with the GPLv3.

---

## A note on Apple files

The disk image contains parts of Apple's GS/OS. The folders `src/sys*` and `src/drv` contain Apple
files (ProDOS, START.GS.OS, the SCSI CD driver), as originals or patched, that the build needs. These
files remain the property of their respective owners and are not covered by the GPLv3.

<div align="center">
<br>
<i>Made with ❤️ and 65816 assembly.</i>
</div>
