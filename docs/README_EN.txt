GS/OS95 v2.18.0 - a Windows-95-style desktop for the Apple IIgs
Created by Marc Golombeck
================================================================

GS/OS95 replaces the Finder of GS/OS (System 6.0.4) with a desktop in the
style of 1995: Start menu, taskbar, Explorer windows, Recycle Bin.
It has been tested in the GSSquared emulator (Apple IIgs ROM 3). The user
interface is available in German and English (switch it in Settings).

LICENSE: GS/OS95 is free software under the GNU GPL version 3 (file
LICENSE). Apple's files on the image (GS/OS, ProDOS, drivers) are not
covered.

FILES
  GSOS95_System.hdv   32 MB ProDOS hard disk image: System 6.0.4 with
                      GS/OS95 as start program. Mount it as the boot
                      drive (slot 7, drive 1).
  LIESMICH.txt        full German manual and version history
  README_EN.txt       this file

FIRST STEPS
  Boot from the image. The GS/OS95 boot screen appears and the desktop
  follows. Tab opens the Start menu, the arrow keys and Return work
  everywhere, Esc closes dialogs, menus and desk accessories.

FEATURES
  - Explorer windows: icon and details view, folder tree on the left
    (View > Folder tree, also in details view when the window is wide),
    sorting, resize, maximize, minimize, up to six windows, drag and drop,
    copy/cut/paste with progress dialog.
  - Properties dialog with a preview of the first lines of text files
    and a colour thumbnail of pictures ($C1, packed $C0/0001, APF $C0/0002).
  - Picture viewer for the same formats (double-click or Return).
  - Recycle Bin on the boot volume with Restore (File menu, Ctrl+E).
  - Start menu with Programs and Documents submenus, Run, Settings, Help.
  - Taskbar with window buttons, clock (click it to set date and time)
    and a quick-launch bar: My Computer, Settings, Run, Minesweeper,
    Show Desktop.
  - Desktop patterns (Settings > Display > Pattern 0-4).
  - Desktop shortcuts; context menu with Option-click.
  - Drives on the desktop (Settings > Display > "Show drives", off by
    default): all drives appear in the right column like on a Mac;
    double-click opens them, a newly inserted 3.5" disk appears by itself.
    5.25" drives are shown without being read.
  - Desk accessories (NDAs) open in windows with a Win95 title bar; the
    X button or Esc closes them. Keys, including Apple-Z/X/C/V, go to the
    accessory you opened or clicked last (GS/OS95 windows then show a grey
    title bar); the system arrow is used over them.
  - Settings: display, mouse, date/time, sound, screen saver, language.
  - Minesweeper (own taskbar button, can be minimized): 9x9 cells,
    10 mines, smiley button, mine counter and
    timer, best time is saved. Option-click places a flag.
  - Launches programs and returns to the desktop afterwards.
  - NEW in 2.7.0: system extension GSOS95.INIT (in SYSTEM:SYSTEM.SETUP).
    It gives the windows of ALL programs a Win95 title bar - also in
    Apple's Finder and in other GS/OS applications: title on the left,
    maximize and X buttons on the right, grey (or white) when inactive.
    Works in 320 and 640 mode and picks the closest colours of the
    current palette (with Apple's 4-colour Finder palette the bar is
    black). To switch it off, move the file out of System.Setup and restart.
  - NEW in 2.8.0: Open and Save dialogs in Explorer style for all
    programs that use Apple's Standard File (SFGetFile2/SFPutFile2 and
    the older SFGetFile/SFPutFile): "Look in" with Up button, list with
    folders first, file name field, Open/Save and Cancel, New Folder
    (Save), "Replace file?" question. Click the "Look in" box to see all
    drives (My Computer). Keys: arrows, Return, Esc, Apple-Up, typing a
    letter jumps to the next matching entry. Language follows GS/OS95.
    Hold Option while the dialog is called to get Apple's original.
    Customized dialogs (e.g. in ShrinkIt) stay Apple's.
  - NEW in 2.9.0: push buttons of all programs in Win95 style (grey 3D
    face, black frame on the default button, sunken when pressed, grey
    text when inactive) - also in Apple's own dialogs such as Standard
    File. With only 4 colours they get plain black frames.
  - NEW in 2.9.2: check boxes of all programs in Win95 style (white sunken
    box with a black check mark, grey when inactive).
  - 2.9.3: stability fixes in GSOS95.INIT (checks that the Window Manager
    is running; clears its work memory at startup).
  - 2.9.4: ProDOS 8 programs launch again (GS/OS reported "system error
    $0201"): GSOS95.INIT no longer keeps a locked block in bank 0 and is
    no longer loaded into special memory.

  - NEW in 2.10.0: Internet with the Uthernet II card (WIZnet W5100),
    driven directly (no Marinetti needed). Settings > Network: card slot
    (default 3), DHCP or fixed IP address, subnet mask, gateway and DNS
    server; "Test" starts the card and asks the DNS server. Stored in
    *:System:GSOS95.NET. If DHCP fails, the fixed addresses are used.
  - NEW in 2.10.0: web browser "Internet" (globe in the quick-launch bar,
    or Start > Programs > Internet). Address bar (an address or a search
    term - FrogFind searches for you); Back and Home on the left; reload,
    bookmark (star), favorites (list) and save (disk) on the right.
    HTTP/1.0 with redirects and chunked transfer; pages of any size are
    read in pieces, up to 16 KB of text is shown per page. Headings,
    lists, quotes, tables with measured columns, <pre>, rules, UTF-8 /
    Latin-1 / Windows-1252 umlauts, entities. Blue links, one click
    follows them. GIF images in a page (up to 8) are fetched after the
    text and shown in place (up to 120 pixels high, mapped to the 16
    desktop colours); Esc skips them, a click shows an image full size.
    Forms: text fields, hidden fields, check boxes, buttons, <select>
    (a click switches to the next choice), <textarea>; GET and POST.
    Downloads of everything that is not a text page go to *:Downloads:
    (any size, file type from the extension); the save button (Ctrl-S)
    stores the current page unchanged. Favorites: star (Ctrl-D) adds,
    list (Ctrl-B or about:fav) shows them; one can become the home page.
    Gopher (menus, text, search, files). Telnet (telnet://host[:port])
    and IRC (irc://host[:port]/channel): received text scrolls in the
    window, the address bar is the input line, Return sends; IRC logs in
    by itself, answers PING, joins the channel; /msg, /join, /nick, /quit
    etc. are sent as IRC commands. HTTPS with the CoGS card (the card does
    the encryption); with the Uthernet II through a proxy on your network
    (e.g. WebOne, Macproxy): about:proxy=host:port.
    Keys: arrows and space scroll, left arrow = back, Ctrl-R reloads,
    Esc closes (or cancels loading). Back restores the scroll position.
    Start page with sites for vintage computers.
    Clock via the Internet: on the first page load after starting, the
    Uthernet II asks a time server (pool.ntp.org, SNTP) and sets the IIgs
    clock. Default is Central Europe (UTC+1 with daylight saving time);
    change it with about:tz=+1eu (EU DST), about:tz=-5us (US DST),
    about:tz=+0 (no DST), or turn it off with about:tz=off. Time zone and
    proxy are shown on the favorites page.
    Not yet: own TLS on the IIgs, JPEG/PNG,
    images beside text.
  - NEW in 2.11.0: full-screen terminal for Telnet (BBSes): 80 x 25
    characters with the PC character set (CP437, box and block
    graphics). Two looks, Apple-F switches (remembered; also
    about:vt=color / about:vt=gray): colour (default, 320 mode with the
    16 ANSI colours and a 4-pixel-wide font) or sharp grayscale (640
    mode, 8x8 font, colours as four brightness levels).
    ANSI/VT100 sequences: cursor positioning, erase, scroll region,
    insert/delete lines and characters, save/restore cursor, cursor
    position report, bold/underline/inverse, colours. Keys go straight
    to the remote side (arrows as ESC [ A..D); Apple-Esc or Ctrl-] ends
    the connection. Telnet negotiation reports terminal type "ANSI" and
    a size of 80 x 25. IRC stays in the browser window. Fonts: 8x8 PC
    font from luma.core (MIT licence), 4x8 font drawn for GS/OS95.
    Phone book (about:bbs): name, host and port, add/edit/delete up to
    8 entries (kept in GSOS95.NET, now 1.5 KB), "connect directly" with
    host and port. Start > Programs > Terminal and a new quick-launch
    icon open it. Boot and start screens: smoother blue gradient (16
    shades mixed in a 2x2 pattern, 60 steps) and the build number
    ("Build v2.1.26", file BUILD); image GSOS95_v2126_System.hdv.
  - NEW in 2.10.0: CoGS network card, driven directly (registers at
    $C080+n*16, ID $A2). GS/OS95 looks for a CoGS first, then for an
    Uthernet II. Marinetti is not needed for these two cards.
    In the GSSquared emulator (1.0 or newer) add a card with
    card = "uthernet2"; DHCP does not answer there, the fixed addresses
    (DNS 1.1.1.1) work, and the clock always follows the Mac. Tested in
    GSSquared 1.x: FrogFind, 68k.news, textfiles.com (repeatedly, with
    images), saving. GSSquared up to 0.11 drops receive packets when the
    card's buffer is full (fixed in 1.0.0, issue #172), so long pages get
    gaps there.

  - NEW in 2.12.0: every network card. Settings > Network has a card
    choice (- and + buttons): Automatic, Uthernet II, CoGS, FujiNet,
    Marinetti, WiFi modem. "Automatic" tries CoGS, FujiNet on the
    SmartPort, Marinetti (if already connected), Uthernet II directly,
    and finally Marinetti with its own connect. Stored in GSOS95.NET
    (now 2 KB; older files are still read).
  - Marinetti (TCP/IP tool set, TCPIP extension): GS/OS95 uses its
    connection, name lookup and TCP, so every card with a link layer
    works: Uthernet I (CS8900A), LANceGS, Uthernet II, SLIP/PPP, MacIP
    and the emulators. Marinetti 3.0b11 is installed on the image (TCPIP
    in System.Setup, TCP/IP control panel, TOOL054, link layers in
    System:TCPIP); pick the link layer once in the TCP/IP control panel.
  - FujiNet on the SmartPort: the "NETWORK" device is driven through the
    SmartPort firmware (FWEntry). http, Gopher, Telnet and IRC use
    N:TCP://; https is encrypted by the FujiNet itself (N:HTTPS://, also
    POST forms) - no proxy needed.
  - WiFi modem on the serial port (WiModem232, Zimodem, WiFi232, the
    GSplus/KEGS virtual modem): port 1 (printer) or 2 (modem), 2400 to
    57600 baud, "ATDThost:port", hang-up with "+++" / "ATH", end of data
    at "NO CARRIER". https through a proxy.
  - Network icon in the taskbar tray next to the clock (blue =
    connected, gray = not); a click opens Settings > Network.
  - New page about:net (network status: card, IP, DNS, how https works).
  - FujiNet and the WiFi modem were tested against simulators built from
    the firmware source and the Hayes behaviour, not yet on real hardware.

  - NEW in 2.13.0: clock via the Internet also with FujiNet, Marinetti
    and the WiFi modem (NIST Time service, TCP port 37); HTTPS proxy
    field in Settings > Network; session cookies in the browser (up to
    16, sent back to the same host or the Domain= domain); about:net
    shows a connection test to frogfind.com with the time in ms.

  - NEW in 2.14.0: text fields with a real cursor (arrows, Option-arrow
    by word, Apple-arrow / Ctrl-A / Ctrl-E start and end); Explorer
    Apple-Down opens, Apple-Up / Delete go up and keep the folder you came
    from selected; emptying the Recycle Bin shows progress and can be
    cancelled (Option skips the question); items dropped on the System
    folder can be sorted into CDevs, Desk.Accs, Fonts, Drivers, Tools,
    FSTs and System.Setup; double-clicking a sound file ($D8) plays it
    (system sounds with rSoundSample, 8-bit mono AIFF or raw at 11 kHz); Start > Help shows all keyboard
    shortcuts (about:keys); long Start submenus scroll, up to 12 programs;
    about:update checks a version file in the GitHub repository
    (set once with about:update=https://raw.githubusercontent.com/NAME/
    REPO/main/GSOS95-VERSION.txt; https needs CoGS/FujiNet or the proxy);
    new boot screen designed by Daniel (*:System:GSOS95.SPL, with credits,
    build number and progress bar; the small temporary init SPLASH95 adds
    the picture above the credits as soon as GS/OS is ready, colours first,
    then row by row without flicker).

  - NEW in 2.15.0: CD Player (Start > Programs > CD Player) for audio CDs
    in a SCSI CD-ROM drive: AppleCD SC / SC Plus / CD 150 (Apple's own
    audio commands) and AppleCD 300 / 300e / 300 Plus / 600 and other
    SCSI-2 drives (detected automatically). Display with track, time,
    track length, total time, state and drive name; buttons previous,
    play, pause, stop, next, eject and one button per track. Keys: space
    play/pause, Return play, left/right arrow, S stop, E eject, L next
    drive, Esc closes (the CD keeps playing). Inserting an audio CD opens
    the player and starts playing (like AutoPlay). Sound comes from the
    drive's headphone jack / audio outputs. SCSICD.DRIVER is now Brutal
    Deluxe's driver (Apple's driver plus SCSI-2 audio) in its latest
    build from August 2026 (from the BlueSCSI disk), whose command
    lookup tries the next table entry for commands listed more than once
    (e.g. $1B start/stop/eject, $A5).
    Build 2.1.31 also patches the driver for SCSI-2 drives: "no disc" is
    reported with the standard code $3A, which Apple's driver did not know
    (it only knew the Apple drives' $B0). Ejecting returned an I/O error
    instead of "offline", and after a disc change the driver could loop
    forever waiting for the drive (hang). GS/OS95 also checks CD drives
    itself once per second with TEST UNIT READY. Not yet tested on real
    hardware.

  - NEW in 2.16.0: the CD Player shows artist, album and track names from
    the Internet (CDDB over HTTP): key I or a click on the top line of the
    display; automatic for each new CD when the network is already
    running. Default server freedb.dbpoweramp.com; change it in the
    browser with about:cddb=host, set an e-mail address (needed by
    gnudb.gnudb.org) with about:cddbmail=name@host; about:cddb shows the
    settings. About 3.6 KB more room in the main code bank.

  - NEW in 2.17.0: the bug fixes of System 6.1 (Build 22): GS.OS,
    GS.OS.Dev, Start.GS.OS, P8, Error.Msg, Finder, Tool.Setup, TS2, TS3,
    Resource.Mgr, Sys.Resources, tools 14/15/16/18/20/23/27/28/34,
    Pro.FST and the 3.5", 5.25", SCSI, modem and printer drivers. Not
    taken: 6.1's looks (the 6.1 tools are fixed to the "Standard" look of
    6.0.1, Battery RAM is not touched), languages, Phoenix screen,
    Video640, Japanese. The SCSI CD driver stays the patched Brutal Deluxe
    one. Not yet started on real hardware or in GSSquared; the previous
    image GSOS95_v2132_System.hdv still has the 6.0.4 system files.
    Start-up picture at once: 6.1's PRODOS runs *:System:Phoenix before
    GS/OS; in GS/OS95 that file holds the start-up picture itself and
    shows it right after power-on. As a fallback (build 2.1.36),
    Start.GS.OS also loads the picture itself as its very first step,
    so it appears before the progress bar even where the Phoenix path
    does not run. The progress bar slows down as it fills instead of
    running full after 16 seconds.

  - NEW in 2.18.0: Software Archive (Start > Programs, about:archiv): the
    Asimov archive (mirror mirrors.apple2.org.za) as a plain list -
    folders in bold, files below, ".." on top; works with Apache, nginx
    and custom index pages. Clicking a file downloads it to *:Downloads
    (write disk images to a disk with DiskMaker). Other mirror:
    about:archiv=address. Downloads keep sensible names: long names are
    cut to 15 characters but keep their extension (and so their type).
    File transfer in the terminal: ZMODEM downloads start by themselves;
    Apple-D receives with XMODEM (128/1K, CRC or checksum) or YMODEM
    batch, Apple-U sends with XMODEM-CRC; Esc cancels; everything goes to
    *:Downloads. No ZMODEM upload yet.
    News (Start > Programs, about:rss): RSS and Atom feeds are shown as a
    page with the feed name and, per item, title, date, text (200
    characters, no pictures) and "Read more". Most feeds are https, which
    needs a CoGS or FujiNet card or a proxy.
    Tidier Start menu: Programs shows the groups Tools (Calculator, CD
    Player), Internet (Internet, Terminal, Software Archive, News) and
    Games (Minesweeper, Solitaire), then My Computer and your own
    programs, all with icons. New Calculator (16 digits, %, square root,
    square, 1/x, n!, pi, memory) and Solitaire (Klondike like Windows:
    drag cards, double-click, draw one or three, undo, score and time,
    bouncing cards when you win).
    No traces of System 6.1 left on the image: the start-up picture file
    is now called *:System:Boot95 instead of *:System:Phoenix (PRODOS
    still loads it right after power-on; Start.GS.OS loads the picture
    itself as a fallback), and Finder/Tool.Setup messages name GS/OS95.
    Build 2.1.39: in Solitaire an ace can be dragged or double-clicked
    onto an empty foundation, and dragging stacks leaves no traces. The
    browser start page lists more sites that work without https
    (wiby.me, TheOldNet, NeverSSL). News (about:rss) has a new
    "Without https" section: BBC News, Slashdot, OSnews, TechTinkering
    (not yet checked on real hardware).
    Build 2.1.40: an MS-DOS prompt (Start > Programs > Tools > MS-DOS, or
    about:msdos in the browser). Full screen like DOS, drive C: is the
    boot volume. Commands: DIR, CD (CD .., CD \), TYPE (paged, Esc
    stops), CLS, COLOR 1E, DATE, TIME, MEM, VER, ECHO, HELP, EXIT; up
    arrow recalls the last command. Read-only: DEL, COPY, FORMAT and
    friends change nothing.
    Build 2.1.41: start-up picture with clouds down to the bottom, text
    and progress bar in front of them; the very bottom fades to one colour
    so the system extension icons stay invisible. The progress bar
    continues seamlessly when GS/OS95 takes over.
    Build 2.1.42: a fifth code segment (64 KB of new room) with:
    Paint (Start > Programs > Tools > Paint; pen, brush, eraser, spray,
    line, rectangle, filled rectangle, fill, 16 colours; S saves a $C1
    picture, new ones as *:BILD1, *:BILD2 ...; Z undo, N new, arrows
    move the view; B in the picture viewer opens the picture in Paint),
    SSH through the FujiNet (ssh://user@host, then the password),
    a second screen saver (Mystify-style lines, alternating with the
    starfield), and a Windows 95 style blue screen on Option-Apple-C
    (boss key; any key returns, nothing actually crashes).
    Build 2.1.43: Paint gains ellipse, filled ellipse, colour picker
    (returns to the previous tool) and text (type at the click point;
    Return or a click places it, Esc cancels). Esc asks first when the
    picture is unsaved (a second Esc discards). The blue screen also
    opens with Ctrl-Apple-C (for emulators without an Option key).
    Build 2.1.44: internet pack. MS-DOS prompt gains PING, NSLOOKUP,
    IPCONFIG (also WINIPCFG) and FINGER user@host (PING times a TCP
    connect to port 80; the cards have no ICMP). FTP in the browser:
    ftp://host/path/ lists the directory as links ([folder], files with
    size, [..] up); clicking a file downloads it to *:Downloads. Anonymous
    login; works with the Uthernet II (second socket for data) and the
    FujiNet (N:FTP://), other cards show a hint. Weather: Start > Programs >
    Internet > Weather (about:wetter), town remembered, forecast from
    wttr.in. Bookmarks with folders (Ctrl-D, about:lz; [Home] sets the start page), history of the last
    20 pages (about:verlauf), selectable search engine (FrogFind, wiby.me,
    DuckDuckGo); old favourites are migrated (*:System:GSOS95.LZ).
    Ctrl-P in the browser opens the page's (first) picture in Paint.
    Build 2.1.45: faster start-up. SYSTEM:GSOS95 shrinks from 428 KB to
    278 KB: its ~23,000 relocation entries are now stored as compact SUPER
    records (about 1 byte instead of 7-8 per entry). No functional change.
    Build 2.1.46: fix. With 2.1.45 GS/OS95 no longer found the network card
    under real GS/OS (GSSquared showed 0.0.0.0 everywhere). The cause is the
    compact relocation format; the load file is back to the classic form.
    Build 2.2.2: GS Messenger file transfer, Defragment packs the disk, Control
      Panel > Accelerator (AppleSqueezer, ZipGS, TransWarp GS).
    Build 2.2.1: GS Messenger: scrollable 100-line history, word wrap, 30 smileys
      with a picker, emoji shown as pictures, decimal-mode fix (GSSquared),
      caret blink no longer makes the pointer flicker.
    Build 2.2.0: Messenger falls back to socket 0 if socket 2 fails.
    Build 2.1.99: clicking a covered window brings it to front even with
    Minesweeper on top; pointer only hidden per drawn area (no flicker);
    Messenger shows sign-in steps and error numbers.
    Build 2.1.98: new GS Messenger (IRC #gsos95 on irc.libera.chat,
    contact list, status, conversations, smileys, nudge, sign-in pop-up,
    own connection). Music playback needs about half the CPU time.
    Build 2.1.97: S3M/XM volume column kept (separate layer), progress
    bar while converting; chess levels Novice and Master; every Start
    menu program has its own icon; no pointer flicker while music plays;
    Defragmenter shows its work in the map.
    Build 2.1.96: Music also plays .S3M (Scream Tracker 3) and .XM
    (FastTracker 2), converted to a MOD while loading (up to 8 channels,
    first sample per instrument, most effects translated; envelopes and
    panning are dropped). The file itself is not changed.
    Build 2.1.95: fixed wrong branch distances (chess save/load in
    2.1.94, ScanDisk/Defragmenter progress bar in 2.1.92-2.1.94) that
    executed a random instruction on real hardware; the build now checks
    this. Defragmenter verifies every write. Chess promotion choice,
    opening book, draws. Shuffle plays every piece once. New code bank
    (segment 11, 64 KB more memory). Hardware checklist added.
    Build 2.1.94: ScanDisk folder queue is a ring (before, it stopped
    after 192 folders and reported their blocks as lost), honest "not
    everything read" message, backup question before every repair or
    defragmentation; player remembers view and volume; 1.75 KB more
    sound RAM; chess move list, captured pieces, save/load.
    Build 2.1.93: important fix - the MOD player's interrupt tick
    changed a program pointer; with music playing, ScanDisk, repair and
    defragmenting could report false errors and write a directory block
    to the wrong place. Real progress bars in ScanDisk/Defragmenter,
    spectrum in addition to the bars (key S, +Spectrum button), mini
    player hides the big player, grey tray note when idle.
    Build 2.1.92: better MOD sound (instrument without note no longer
    detunes, denser sound RAM so samples are rarely reduced or dropped,
    all 32 oscillators enabled), spectrum view (key O), live display no
    longer paints over covering windows, tray note always shown, chess
    undo and levels, 4 colour schemes and 7 wallpapers more, drive
    selection in ScanDisk and Defragmenter.
    Build 2.1.91: faster music live display, faster chess search,
    compare shows only changes with context.
    Build 2.1.90: Chess (vs. computer or over the network via the chat
    partner), Compare two files (Explorer context menu, diff-like).
    Build 2.1.89: mini player from the tray note (pause/next/stop),
    oscilloscope in the player (key O), screen saver "Flying Windows"
    that follows the music, live display fixed.
    Build 2.1.88: music tick from the VBL interrupt (even tempo while the
    desktop draws), sound-chip accesses locked against interrupts, volume
    headroom.
    Build 2.1.87: music player sound fixed (frequency was octaves too high
    for samples of 512 bytes or more; gapless loops with oscillator pairs
    in swap mode); file list with Up/Drives buttons, one-click folders,
    MOD.xxx names, up to 1.25 MB; self test lines start at the left again;
    floppy icons in the Explorer tree; new tray network icon; Start menu
    groups close at once when a program starts; own icons for System Tools.
    Build 2.1.86: fix for the Disk Defragmenter crash ("System memory was
    damaged", $0681); music player with all ProTracker effects, 6/8
    channels, pattern view and a tray note; Explorer View > Two windows;
    "Net clock" sets the clock over the network at every start.
    Build 2.1.85: Programs split into Tools and System Tools (long group
    lists ran off the screen and could not be clicked); music player with
    file list, drives, level meters, volume and Single/All/Shuffle; four
    more demo MODs; clickable wallpaper list with preview; startup check
    after an improper shutdown; Apple-L in the Editor; code bank X9.
    Build 2.1.84: new Start menu group Extras with Self test (report,
    saved as *:GSOS95.TEST), Log viewer (writes *:FEHLERBERICHT.TXT),
    Music (4-channel MOD player on the Ensoniq chip, plays in the
    background, files in *:MUSIK), Magnifier, Character map and Themes
    (colour schemes, wallpapers from $C1 pictures in *:HINTERGRUND);
    Ctrl-Z in Explorer undoes rename and moves; HDMI star field screen
    saver (second Apple-H) and music level bars; ScanDisk R and the
    defragmenter offer a backup first.
    Build 2.1.83: HDMI second screen with a large clock (Apple-H), IIgs
    pictures on HDMI, desktop screenshot as BMP (Apple-#), ScanDisk fixes
    cross-linked blocks, defragmenter with resource forks and compaction,
    weekly automatic backup, several files into one ShrinkIt archive,
    Properties with a Details tab (storage, forks, fragments, access).
    Build 2.1.82: ScanDisk repairs (R), the Disk Defragmenter really joins
    fragmented files (copy, switch the entry, free the old blocks); HDMI
    picture slide show (arrow keys, Space), five sample
    pictures in HDMI.BILDER; an unreadable CD is never offered for
    formatting, even when the CD driver does not report a CD-ROM device
    (GS/OS95 checks the drive with SCSI INQUIRY).
    Build 2.1.81: Task Manager (Ctrl-Apple-Delete) lists open windows and
    free memory and closes a window; Back up drive (Accessories) writes a
    drive as a sparse ProDOS image *:ABBILDER:NAME.PO or onto an
    AppleSqueezer SD card image and restores it (never onto the startup
    drive); speed per program via *:SYSTEM:GSOS95.TEMPO (NAME=MHz); Find
    with Apple-F and # for searching inside text files; help extended and
    moved to the ninth code bank; experimental 256-colour BMP viewer on the
    AppleSqueezer GS Turbo HDMI output (core 27).
    Build 2.1.80: crash log (*:SYSTEM:GSOS95.LOG, kept as
    SYSTEM:GSOS95.ABSTURZ after a session that did not shut down), RAM
    disk backup copies only new and changed files and removes deleted
    ones, fast start from the RAM disk (Device Manager, key Q; new start
    program SYSTEM:START), Find (Start > Programs > Accessories > Find),
    AppleSqueezer SD card images marked in My Computer, RAM disk backup
    block by block to RAMDISK.PO on the SD card (src/tools/mksdimage.py),
    RAM disk 32 MB or 224 MB (key G), speed measurement (key M), ASSDDriver
    shipped and switched on with the card, backup on by default, data CD
    double-click fixed, duplicate CD drive hidden, small icons in the tree.
    Build 2.1.79: AppleSqueezer RAM disk driver. The driver from the
    AppleSqueezer disk (RAM.DRIVER/DRIVER.A) was disassembled, rebuilt and
    fixed (source in src/asram). It is on the image, inactive, as
    SYSTEM:DRIVERS:ASRAMDISK. When GS/OS95 finds an AppleSqueezer GS (core
    7 or newer) at start-up it switches the driver on and tells you that
    the RAM disk (32 MB, :AppleSqueezer) appears after the next restart.
    Without the card it is switched off again. The Device Manager shows
    the state. Fixed: transfers across the 16 MB boundary were written to
    block 0, no check for the end of the 32 MB, device without the card,
    formatting after any start-up error.
    Build 2.1.78: RAM disk backup: turn it on in the Device Manager (key
    A). When shutting down, GS/OS95 copies the RAM disk to *:RAM.SICHERUNG
    (the previous backup is kept as RAM.SICHERUNG.ALT until the copy
    succeeds); at the next start the contents come back if the RAM disk is
    empty. Key S backs up at once. An empty RAM disk never overwrites a
    backup. Switching off without shutting down loses the changes since
    the last backup. Every backup copies everything. CD-ROM: a data CD
    still spinning up is no longer taken for an audio CD (table of contents
    checked, no auto-play, read again a few seconds later). Device Manager:
    slots 14/15 shown as 6/7, type $0002 as "drive (firmware)", size and
    volume name for every drive. Close box: cross centred.
    Build 2.1.77: System Monitor "Measure" button; RAM disks (including
    the AppleSqueezer RAM disk created by the card's own driver in its
    224 MB window) get their own icon in My Computer - GS/OS95 does not add
    a second driver, as two drivers would overwrite each other's data;
    Device Manager shows the AppleSqueezer SD card, its images (name, size,
    state) and a RAM disk note, plus the size of every RAM disk; the
    shut-down dialog reminds you that RAM disks are lost when switching off.
    Build 2.1.76: Device Manager (slots incl. "internal port", accelerator
    and DMA, all GS/OS devices with type, slot and SCSI identification);
    System Monitor key B measures the real speed; shared clipboard between
    two IIgs (Network Neighborhood, "Clipbrd", up to 200 characters);
    network updates: run "python3 src/tools/updateserver.py" on a Mac in
    the gsos95 folder, open "Update-Server" in Network Neighborhood and
    click "Update" (key U) when a newer build is offered; the old program
    stays as SYSTEM:GSOS95.ALT; restart afterwards. Only the program is
    replaced, not the startup files. CD Player hint: "Turn off DMA: SCSI
    switch 1 up" (confirmed on real hardware).
    Build 2.1.75: My Computer always shows CD-ROM drives: a data CD as a
    drive with a CD icon, an audio CD as "Audio CD" with a music CD icon
    (double-click opens the CD Player), an empty drive as "CD drive".
    Build 2.1.74: "About GS/OS95" (Explorer and Help) now shows the
    current build number instead of the old fixed "Version 2.18.0".
    Build 2.1.73: CD Player: buttons and track buttons briefly show as
    pressed when clicked, so you can see the click arrived.
    Build 2.1.72: CD Player: if a drive or driver rejects PLAY AUDIO MSF
    ($47), GS/OS95 also tries it via DStatus, then PLAY AUDIO TRACK/INDEX
    ($48) and PLAY AUDIO(10) ($45). If nothing works, the first line shows
    the error, e.g. "Error $0027 on $47, Sense 05/24/00" (GS/OS error, SCSI
    command, sense key/ASC/ASCQ). Please report that line. The drive name
    now has a space: "MATSHITA CD-ROM CR-8004".
    Build 2.1.71: "keep" box in the System Monitor next to "-"/"+": the
    chosen speed is set again every time GS/OS95 starts (only for the same
    kind of card; GS never below 3 MHz). Leaving GS/OS95 still restores the
    speed from the card's control panel.
    Build 2.1.70: speed while running. In the System Monitor the "-" and
    "+" buttons (or keys) change the speed at once: the AppleSqueezer in its
    control-panel steps (GS 3-14 MHz, never below 3 MHz; GS Turbo 2.8-48
    MHz) via its speed register, the ZipGS in 6.25 % steps. T toggles the
    IIgs clock between fast and 1 MHz. The stored speed is restored when
    you leave GS/OS95. The AppleSqueezer's acceleration, RAM and XRAM
    cannot be switched while running (no register): use the card's
    control panel and Ctrl-Apple-Reset. GS/OS95 never writes its flash.
    Build 2.1.69: the System Monitor shows the accelerator card: the
    AppleSqueezer (v1, GS, GS Turbo) with core version, speed, RAM/XRAM and
    DMA (its settings are only read from flash, never written) and the
    ZipGS with speed in percent, cache and DMA. A TransWarp GS cannot be
    detected. The CD Player warns by itself ("No DMA: set SCSI to
    pseudo-DMA") when an accelerator without DMA and a SCSI card are
    installed together. Rarely used dialogs moved to a far code bank,
    freeing about 2.7 KB in the main bank.
    Build 2.1.68: note on the CD Player: Apple's High-Speed SCSI card uses
    DMA, so with accelerators without DMA (e.g. the AppleSqueezer GS with
    acceleration on) the CD Player does not work. Switch the accelerator off
    for CDs (AppleSqueezer: transparent mode) or run the SCSI card in its
    pseudo-DMA mode without DMA (DMA switch 1 on the card; should work, not
    yet tested). Older TransWarp GS cards need the "2B"
    GAL for DMA. Also in the built-in help.
    Build 2.1.67: Network Neighborhood (Start > Programs > Internet) lists
    the other GS/OS95 machines on your network (broadcast with the
    Uthernet II, otherwise by asking entered addresses); from there chat,
    open their shared folder (the web-server folder, copied to *:Downloads
    with file type) or play Battleships, which also plays against the
    computer. File > Compress (ShrinkIt) packs files and folders into
    NAME.SHK (LZW/2 like GS/ShrinkIt). Double-click a 140 KB/800 KB disk
    image (.po, .2mg, .dsk, .do) to write it to a real floppy. New system
    sounds and a media player for WAV files.
    Build 2.1.66: ScanDisk really checks the disk (read only): it walks all
    folders and files (large files and resource forks too), ticks off every
    block in use and compares that with the volume bitmap. It reports lost
    blocks, cross-linked blocks, blocks in use but marked free, entries with
    a wrong block count and invalid block pointers; lines with errors are
    red, nothing is repaired. New: Chat (Start > Programs > Internet > Chat)
    sends short messages from IIgs to IIgs on your network, like WinPopup.
    Receiving on port 6502 needs the Uthernet II or Marinetti, sending works
    with every card. An incoming message brings the window to the front with
    a beep; an empty "To:" gets the sender's address. Partner and name are
    kept in *:SYSTEM:GSOS95.CHAT.
    Build 2.1.65: every game has its own Start menu icon (FreeCell, Hearts,
    Pinball, Spider, Ski Run). The blue screen and "Program not responding"
    name a different exception, 24-bit address (bank/address, e.g. E1/5BD0)
    and module each time. Eighth code bank: JavaScript and the browser
    extras moved there, so there is room for new programs again. Ski Run
    steers with the arrow keys again and Esc or a click pauses it (keys now
    come from the event queue). Pinball: Esc works and the ball no longer
    slips through the top left corner.
    Build 2.1.64: JavaScript image rollovers (onmouseover/onmouseout on
    links, document.NAME.src, document.images[n].src, new Image() to
    preload), window.status and defaultStatus, setTimeout/setInterval/
    clearTimeout (up to 4 timers, e.g. scrolling status text); the
    interpreter cleans up its memory between runs. The status bar shows the
    address of the link under the pointer. <marquee> scrolls, <blink>
    blinks, <table border> gets grid lines, <img align=left|right> sits
    beside the text. Web server 2.0: also over Marinetti, folder of your
    choice (click the "Folder:" line, kept in *:SYSTEM:GSOS95.WEBSRV),
    <!--#counter--> and <!--#date--> in HTML files, guestbook at
    /guestbook (entries in GUESTBOOK.TXT), status page /status. Fixes:
    a table no longer centres the rest of the page; the web server no
    longer answers "/" with 404 after a request for "/..".
    Build 2.1.63: fixes from Rob Perissi's CoGS port (thanks!): boot picture
    without colored stripes on real hardware, fast mouse takes effect at once
    (ROM 01 and ROM 3), GSOS95.INIT keeps control IDs of restyled controls,
    Start > Run has a text field, CoGS card found in any slot but 6,
    Mr.Apple and DeskMaker inactive on the image, double-click on the left
    end of a title bar closes the window, desktop shortcuts show Finder icons.
    Build 2.1.62: web server (Start > Programs > Internet > Web Server,
    Uthernet II only): the IIgs serves *:WEB on port 80 (INDEX.HTML, folder
    listings, pictures, text). *:WEB is created with a sample page on first
    start. The window shows the address, request count and the last five
    requests.
    Build 2.1.61: small 90s-style JavaScript in the browser: <script> with
    document.write, alert/confirm/prompt, onclick on links and buttons,
    onsubmit (form checks), onload, javascript: links, reading and setting
    form fields, location.href, history.back(), Math, dates, strings and
    arrays. Numbers have three decimals. <noscript> is then left out.
    The boot screen shows the right build number again (the 2.1.60 image
    still said 2.1.59).
    Build 2.1.60: double-click a ShrinkIt archive (.shk, .sdk, .bxy) in
    Explorer to extract it (LZW/1, LZW/2, resource forks, disk images as
    NAME.PO). Pinball: drop targets with bonus and extra ball, outlanes,
    mouse pointer stays visible, the X closes it during play.
    Build 2.1.59: browser text colours (font color, color=, style color),
    tabs (Ctrl-T new, Ctrl-N next, Ctrl-W close, up to three), file upload
    in forms (input type=file). IRC: /nicks shows the people in the channel
    next to the browser. FTP also with the CoGS and through Marinetti.
    Build 2.1.58: Sticky Note, Appointments & Alarm (reminders with a beep),
    scientific calculator (F: sin, cos, tan, ln, log, x^y, X = e^x),
    picture viewer with arrows and slide show (D).
    Build 2.1.57: Spider Solitaire, Ski Run (with yeti), 3D maze screen
    saver. MS-DOS: WIKI, NEWS, TELNET, FTP, TIME /SYNC; CURL does https
    with a TLS card.
    Build 2.1.56: MS-DOS CURL (web page as text) and WEATHER/WETTER
    (wttr.in). Address bar shortcuts "wiki term" (Wikipedia through
    FrogFind's reader) and "weather place".
    Build 2.1.55: IRC in mIRC style: timestamps, /me actions, private
    messages, notices, joins/parts as sentences, names list, mIRC bold
    (colours filtered), UTF-8, highlight of your nickname, CTCP VERSION/PING.
    New /me, /query, /part, /names; /join switches channel.
    irc://nick:password@host logs in with your own nickname.
    Build 2.1.54: Apple-V pastes into the browser address bar, CSS bold
    (font-weight:bold/700), gemini:// through the portal.mozz.us gateway.
    MS-DOS prompt: WHOIS domain and DICT word. Fix: requests to servers that
    send a greeting first were sent cut short.
    Build 2.1.53: browser centred text, "Read on" for long pages, percent
    progress bar, link menu (Option-click: open, save, copy address).
    Build 2.1.52: browser find on page (Ctrl-F, Ctrl-G), password fields,
    clickable check boxes and radio buttons, instant Back from memory,
    hidden elements left out, JPEG/PNG/WebP via wsrv.nl as GIF,
    Option-click saves a link target.
    Build 2.1.51: Pinball (dome, launch lane, three bumpers, two slingshots,
    rollover lanes with bonus multiplier, two flippers, three balls, high
    score). Space = plunger, Z/Option = left, //Apple = right, Esc = pause.
    Build 2.1.50: posting to newsgroups ("Reply" under an article, "New
    article" on a group page, Apple-M posts via NNTP). Sending e-mail
    attachments: a line "Attach: path" above the empty line.
    Build 2.1.49: Hearts against three computer players (Windows rules,
    passing, shooting the moon, game ends at 100). E-mail: "Reply" opens
    Notepad with To:, Subject: Re: ... and the quoted text; attachments are
    listed under the text and saved to *:Downloads: with a click. Test plan
    for real hardware and GSSquared in docs/Testplan.md.
    Build 2.1.48: Notepad gains selection (mouse, Shift-click, Shift-arrows,
    Apple-A), clipboard (Apple-C/X/V), find/replace (Apple-F/G/R), undo
    (Apple-Z), printing (Apple-P) and faster drawing; Apple-E inserts an
    e-mail template and Apple-M sends it. E-mail: about:email keeps the
    account in *:System:GSOS95.MAIL; POP3 inbox (pop://, pops:// with CoGS)
    with quoted-printable, Base64 and multipart decoding; SMTP sending with
    AUTH LOGIN. Newsgroups over NNTP (news://server/comp.sys.apple2).
    FTP logins (ftp://user:pw@host/, also FujiNet) and uploads (Uthernet
    II). ZMODEM upload in the terminal (Apple-Z). New tools: System
    Monitor, Drives (properties with a 3D pie chart), ScanDisk (reads the
    real volume bitmap) and Disk Defragmenter (a show only), ProDOS prompt
    (CAT, PREFIX, -PROGRAM, BYE). FreeCell with Windows' game numbers.
    Optional simulated crashes (off by default, switch in the System
    Monitor). The program has a sixth code segment (XCODE5).
    Build 2.1.47: Notepad (Start > Programs > Tools > Notepad, double-click
    on text files): up to 32,000 characters, word wrap, umlauts, Apple-S
    saves, Esc asks if changed. Clicking the clock opens Date/Time with a
    month calendar and a clock face. about:update now checks GitHub
    (8-Bit-Shack/gsos95).

KNOWN LIMITS
  - Radio buttons, scroll bars and menus of other programs
    keep their Apple look.
    Customized Standard File dialogs of a program stay Apple's.
  - 5.25" drives are not listed in the Open/Save dialogs.
  - The folder tree shows the path, sibling folders and other drives;
    clicking navigates (there is no separate expand/collapse).
  - 5.25" drives are only read when you open them (an empty drive takes
    about 20 seconds to report "no disk").
  - Versions 2.5.3 to 2.5.5 had a crash bug - please do not use them.
  - E-mail/news passwords are stored in plain text; without a CoGS card
    they travel unencrypted.

GS/OS95 itself is the file SYSTEM:GSOS95; SYSTEM:START.GS.OS carries the
new boot screen.
