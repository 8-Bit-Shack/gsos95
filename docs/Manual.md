# GS/OS95 – User Manual

*Version 2.18 · Build 2.1.63 · Created by Marc Golombeck · License: GPLv3*
*Deutsche Fassung: [Handbuch.md](Handbuch.md)*

GS/OS95 is a Windows 95 style desktop for the Apple IIgs. It replaces the GS/OS Finder and brings a
Start menu, taskbar, Explorer, Recycle Bin, a web browser, a terminal and a handful of small programs.

![Boot screen](screenshots/boot.png)

> The screenshots show the German user interface. Switch to English in Settings (the "Deutsch"/"English" icon).

> **New since build 2.1.47 (selection)**
> - **2.1.63:** Start > Run with a text field, close a window by double-clicking the left end of its title
>   bar, "fast mouse" takes effect at once, boot picture without stripes on real hardware, buttons in
>   control panels work again (fixes by Rob Perissi)
> - **2.1.62:** [Web server](#web-server) – the IIgs serves pages from `*:WEB` to your network
> - **2.1.61:** [JavaScript](#6-internet-web-browser) in the browser (`document.write`, `alert`, `onclick`, `onsubmit` …)
> - **2.1.60:** unpack ShrinkIt archives by double-click, Pinball with drop targets and extra ball
> - **2.1.59:** tabs, text colours and file upload in the browser, IRC nick list, FTP over CoGS and Marinetti
> - **2.1.57–2.1.58:** Spider, Ski Run, 3D maze, Sticky Note, Appointments & Alarm, scientific calculator,
>   picture viewer with slide show
> - **2.1.48–2.1.56:** FreeCell, Hearts, Pinball, System Monitor, ScanDisk, e-mail, newsgroups, IRC in mIRC style,
>   MS-DOS `CURL`, `WIKI`, `WEATHER` and more

---

## Contents

1. [Installing and starting](#1-installing-and-starting)
2. [The desktop](#2-the-desktop)
3. [Explorer: files and folders](#3-explorer-files-and-folders)
4. [Settings](#4-settings)
5. [Setting up the network](#5-setting-up-the-network)
6. [Internet (web browser)](#6-internet-web-browser)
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
- The hard disk image `GSOS95_v2163_System.hdv` (32 MB, ProDOS) from the `image/` folder.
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

![Start menu](screenshots/startmenu.png)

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
| Programs | Tools (Calculator, CD Player, MS-DOS, Paint, Notepad), Internet (Internet, Terminal, Software Archive, News, Weather), Games (Minesweeper, Solitaire), My Computer and your own programs |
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

![Blue screen](screenshots/bluescreen.png)

---

## 3. Explorer: files and folders

![Explorer](screenshots/explorer.png)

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

![Properties and folder tree](screenshots/explorer_tree.png)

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

![Settings](screenshots/settings.png)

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

The arrow keys, Return and Esc work in the control panel too. Values are kept in Battery RAM and in
`*:System:GSOS95.PREFS`.

---

## 5. Setting up the network

![Network](screenshots/network.png)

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

![Browser](screenshots/browser.png)

Open Start > Programs > Internet, or click the globe in the quick-launch bar.

**Address bar:** type an address (e.g. `frogfind.com`) or a search term and press Return. On the left are
Back and Home; on the right are Reload, Bookmark (star), Bookmarks (list) and Save (disk).

**Features**

- HTTP with redirects and cookies. Pages of any size load; up to 16 KB of text is shown.
- Headings, lists, tables, quotes and preformatted text. UTF-8, Latin-1 and Windows-1252 characters.
- **Images** in pages (up to 8): GIF directly, JPEG/PNG/WebP through the free wsrv.nl service as small GIFs (even from https sites without a TLS card). Click one to see it full size; Esc skips loading.
- **Forms:** text fields, password fields (stars), clickable check boxes and radio buttons, pop-ups and buttons; GET and POST.
- **JavaScript** (small, 90s style): `document.write`, `alert`/`confirm`, `onclick`, `onsubmit`, `onload`, `javascript:` links, reading and setting form fields. See below.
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

![Form in the browser](screenshots/browser_form.png)
- **Protocols:** `http://`, `https://`, `gopher://`, `ftp://`, `telnet://`, `ssh://`, `irc://`, `pop://`, `pops://`, `news://`, `gemini://` (through the portal.mozz.us Gemini gateway).

![Images in the browser](screenshots/browser_images.png)

**JavaScript**

![JavaScript in the browser](screenshots/browser_js.png)

The browser runs small scripts as found on late-90s home pages: inserting the date and "last modified",
greetings, calculators and converters in forms, checking input before sending, menus made of
`javascript:` links. Modern sites with large script libraries do not run; their content is shown without
scripts as before.

- **While loading:** `<script>` blocks run in order; whatever `document.write` outputs appears at that
  spot in the page (HTML tags included). `<noscript>` is then left out. Scripts from separate files
  (`<script src=...>`) are not loaded.
- **Events:** `onclick` on links and buttons (also `<input type=button>`, even outside a form),
  `onsubmit` on forms (`return false` stops sending), `onload` on `<body>`, `href="javascript:..."`.
  Mouse-over (`onmouseover`) and timers (`setTimeout`) are not available.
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

![Bookmarks](screenshots/bookmarks.png)

- **Ctrl-D** (or the star) bookmarks the page and **Ctrl-B** shows your bookmarks (`about:lz`). They can
  be sorted into folders; `[x]` deletes one and `[Home]` makes it the home page.
- **History:** the last 20 pages, at `about:verlauf`.
- **Search engine:** choose FrogFind, wiby.me or DuckDuckGo on the bookmarks page.

**FTP**

![FTP](screenshots/ftp.png)

`ftp://host/path/` lists a directory: `[folders]`, files with their size, and `[..]` to go up. Click a
file to download it to `*:Downloads`. Without a name the login is anonymous; `ftp://name:password@host/`
logs in with your account (special characters as `%xx`, e.g. `@` = `%40`). FTP works with the
Uthernet II, the CoGS, the FujiNet and through Marinetti (data runs over a second connection).

**Uploading** (Uthernet II, CoGS, Marinetti): below every directory listing there is an "Upload a file" field. Type the
path on the IIgs (e.g. `*:SYSTEM:README`) and click "Upload"; the file goes into the directory shown.

![FTP with login and upload](screenshots/ftp_upload.png)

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

![Software archive](screenshots/archive.png) ![News](screenshots/news.png)

**Keys:** the arrow keys and space scroll, the left arrow goes back, Ctrl-R reloads. Esc cancels
loading or closes the window.

### Web server

![Web server](screenshots/webserver.png)

Start > Programs > Internet > Web Server turns the IIgs into a small web server on your network
(**Uthernet II** only). **Start** (or S/Return) brings the card online and listens on port 80; the
window shows the address, e.g. `http://192.168.1.40/`, to type into any browser on the same network.

- Pages live in the folder `*:WEB`. If it is missing, the server creates it on first start with a
  sample `INDEX.HTML` that you can change in Notepad.
- A folder shows its `INDEX.HTML` (or `INDEX.HTM`), otherwise a list of its files with sizes.
- Content types by extension: `.html`/`.htm`, `.txt`, `.gif`, `.jpg`, `.png`, `.css`, `.js`; text files
  without an extension go out as text, everything else as a download.
- The window counts requests and shows the last five (method, path, status). The server keeps running
  when the window is closed; **Stop** ends it.
- Limits: one connection at a time, GET and HEAD only, paths only inside `*:WEB`. While a file is being
  sent, the desktop pauses briefly.

### E-mail

![Inbox](screenshots/mail_inbox.png) ![Message](screenshots/mail.png)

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

![Reply in Notepad](screenshots/mail_reply.png)

![E-mail in Notepad](screenshots/mail_send.png)

### Newsgroups

![Newsgroups](screenshots/newsgroups.png)

Enter the news server (and a login if needed) in `about:email`. Start > Programs > Internet >
Newsgroups lists the Apple II groups (comp.sys.apple2 and others) and has a field for any other group.
A group shows its last 30 articles; "Older articles" at the bottom goes further back. Directly:
`news://server/comp.sys.apple2`.

**Posting:** an article has *Reply*, a group page has *New article*. Notepad opens with `Newsgroups:`,
`Subject:` and, for replies, `References:` and the quoted text. Apple-M posts it to the news server
from `about:email` (with a login if name and password are set; port 563 is encrypted and needs the
CoGS card). The status bar says "Article posted." or e.g. "The server does not allow posting."

![Reply in a newsgroup](screenshots/news_reply.png)

---

## 7. Terminal, Telnet and SSH

![Terminal](screenshots/terminal.png)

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

![SSH](screenshots/ssh.png)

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

![MS-DOS](screenshots/msdos.png)

Start > Programs > Tools > MS-DOS opens a full-screen prompt like DOS. Drive C: is the boot volume.

| Command | Effect |
|---|---|
| `DIR`, `CD`, `CD ..`, `CD \` | list a folder, change folders |
| `TYPE file` | show a text file page by page (Esc stops) |
| `CLS`, `COLOR 1E` | clear the screen, set colours |
| `DATE`, `TIME`, `MEM`, `VER`, `ECHO` | as in DOS |
| `PING host` | times a connection (TCP port 80) |
| `NSLOOKUP host` | resolves a name |
| `IPCONFIG`, `WINIPCFG` | network card, addresses, DHCP, MAC |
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

![ProDOS](screenshots/prodos.png)

Start > Programs > Tools > ProDOS: the same full screen with a `]` prompt. Paths are written the ProDOS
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

![Paint](screenshots/paint.png)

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

![Web picture in Paint](screenshots/paint_from_web.png)

---

## 10. More programs

| Program | Use |
|---|---|
| **Notepad** | Text files up to 32,000 characters, word wrap at the window edge, umlauts. Arrows, Apple-arrows (line start/end, page), Option-arrows (word), Delete, Ctrl-D (delete right), click to place the cursor. **Select:** drag with the mouse, Shift-click, Shift with the arrows, Apple-A for all. **Clipboard:** Apple-C, Apple-X, Apple-V. **Find:** Apple-F (case-insensitive), Apple-G again, Apple-R replace all. **Apple-Z** undoes typing or deleting (again: redo). **Apple-P** prints to `.PRINTER`. Apple-E inserts an e-mail template, Apple-M sends it. Apple-S saves (new texts ask for a path), Apple-N new, Esc closes (asks if changed). Lines end with CR |
| **Date/Time** | Click the clock: month calendar (today in blue), clock face, full date. Arrows change month, up/down change year, H jumps to today, "Change…" sets the clock |
| **Calculator** | 16 digits. Digits, `+ - * /`, Return or `=`, `%`. W square root, Q square, R 1/x, ! factorial, P pi, N sign, memory keys. Esc clears, Esc twice closes. **Scientific:** F switches the top row to sin, cos, tan (degrees), ln, log and x^y; keys S, O, T, L, G, Y, and X for e to the x |
| **Sticky Note** | Start > Programs > Tools > Sticky Note. A yellow note at the top right: type, Return for a new line, Delete. Esc saves and closes. The text is kept in `*:SYSTEM:GSOS95.NOTIZ` (saved on Return, Esc and every minute) |
| **Appointments & Alarm** | Start > Programs > Tools > Appointments & Alarm. One line per appointment: `DD.MM. text` (reminder on that day) or `DD.MM. HH:MM text` (at that minute). The alarm is at the bottom: Ctrl-W on/off, up/down arrow ±5 minutes, left/right ±1 hour. At the time a yellow *Reminder* window appears with a beep, even if the appointments window is closed. Saved in `*:SYSTEM:GSOS95.TERMINE` and `GSOS95.WECKER` |
| **Picture viewer** | Double-click a picture ($C0/$C1) in Explorer. Right/down arrow or Space: next picture in the folder, left/up: previous, D: slide show (every 5 seconds), B: edit in Paint, Esc or click: back |
| **FreeCell** | Start > Programs > Games > FreeCell. Game numbers 1–32000 deal exactly as in Windows. Click a card, then its destination; a double-click puts it in a free cell. Several cards move at once as far as free cells and empty columns allow; safe cards go to the foundations by themselves. N new game, R restart, U undo |
| **Hearts** | Start > Programs > Games > Hearts. You against West, North and East with the Windows rules: pass three cards (left, right, across, none), the 2 of clubs leads, follow suit, no hearts led until hearts are broken, no points in the first trick. Hearts 1 point, queen of spades 13; taking all 26 shoots the moon and everybody else gets 26. The game ends at 100 points, lowest score wins. N new game |
| **Pinball** | Start > Programs > Games > Pinball. One table with a dome, launch lane, three bumpers (100 points), two slingshots and three rollover lanes at the top (500 points each; all three: 2000 bonus and a higher multiplier up to x5). Three drop targets on the left (750 each; all three: 5000 points and they pop up again; every second time an extra ball). An outlane beside each return lane drains the ball. During play the mouse pointer stays visible outside the table; a click pauses the game and goes to the window you clicked (the X closes Pinball). Hold and release Space = plunger (longer is stronger), Z or Option = left flipper, / or Apple = right flipper, Esc = pause, N = new game. Three balls; the high score stays until you switch off. |
| **Spider Solitaire** | Start > Programs > Games > Spider Solitaire. 104 cards in ten columns; same-suit descending runs move as a whole, any card goes on one rank higher. A complete king-to-ace run leaves by itself; eight of them win. Click a card (the run from there), then the target column. *Deal* (bottom right) or Space puts one card on every column (none may be empty). 1, 2 or 4 picks the number of suits, U undoes, N starts over. |
| **Ski Run** | Start > Programs > Games > Ski Run. A SkiFree-style game: left/right arrows steer in five steps, down arrow goes straight (fastest). Avoid trees and rocks; falls cost time. After 2000 m the yeti comes – go straight to escape. Space or click starts, Esc pauses, N new game. |
| **Solitaire** | Klondike as in Windows. Drag cards, double-click sends a card to a foundation, click the stock to draw. N new game, U undo, D draw one/three, A move everything possible |
| **Minesweeper** | 9 × 9 cells, 10 mines. Option-click places a flag. The smiley starts a new game; the best time is saved |
| **CD Player** | audio CDs in SCSI CD-ROM drives (AppleCD SC/150/300/600 and SCSI-2 drives). Space play/pause, arrows change track, S stop, E eject, L next drive, I track names from the Internet (CDDB). An inserted audio CD plays by itself |
| **News** | RSS/Atom feeds as a page (`about:rss`) |
| **Software Archive** | browse and download the Asimov archive (`about:archiv`) |
| **Weather** | forecast for a town (`about:wetter`) |
| **System Monitor** | Start > Programs > Tools. Processor and speed, memory (total, free, largest block), versions, clock, the use of every memory bank and the cards in the slots. The switch "Simulate random crashes" is here too. R measures again, C shows the crash dialog now |
| **Drives** | properties of each volume: file system, used, free, capacity and a Windows 95 style 3D pie chart. Left/right arrow switch volumes. Buttons for ScanDisk and Defrag |
| **ScanDisk** | reads the real ProDOS volume bitmap (read only), shows it as a grid and checks it area by area; at the end it compares the free blocks with GS/OS |
| **Disk Defragmenter** | shows the same grid and moves the areas to the front like Windows 95 – only as a show, nothing on the disk is moved |
| **Simulated crashes** | off by default. When on, about once every half hour "Program not responding" appears for the window in front ("End Task" closes simple windows, never Notepad or Paint), and rarely the blue screen. Just for fun |

![FreeCell](screenshots/freecell.png) ![Hearts](screenshots/hearts.png) ![Pinball](screenshots/pinball.png) ![System Monitor](screenshots/sysmon.png) ![Drives](screenshots/drives.png) ![ScanDisk](screenshots/scandisk.png) ![Defrag](screenshots/defrag.png) ![Crash](screenshots/crash.png)

![Notepad](screenshots/notepad.png) ![Date/Time](screenshots/calendar.png) ![Solitaire](screenshots/solitaire.png) ![Calculator](screenshots/calculator.png) ![CD Player](screenshots/cdplayer.png)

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

![Help](screenshots/help.png)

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

- **Browser:** only small 90s-style JavaScript (no `onmouseover`, timers or `<script src>`), CSS only for bold, centring and text colour, JPEG/PNG only through wsrv.nl. Sites made for vintage computers (FrogFind,
  68k.news, wiby.me) work best.
- **https** needs a CoGS or FujiNet, or else a proxy. **SSH** needs a FujiNet.
- **FTP** does not work with the Wi-Fi modem; uploads do not work with the FujiNet. The **web server** needs the Uthernet II.
- **E-mail/news:** passwords are stored in plain text in `*:System:GSOS95.MAIL` and travel
  unencrypted without a CoGS card.
- **ScanDisk and the Defragmenter** only look; they never repair or move anything.
- **Other programs:** radio buttons, scroll bars and menus keep Apple's look.
- **5.25" drives** are only read when opened. An empty drive takes about 20 seconds to report "no disk".
- **Memory:** the browser and Paint allocate extra memory when needed (the browser a whole 64 KB bank),
  so more RAM in the IIgs helps.
- **Start without extensions:** hold Shift while booting.

**License:** GS/OS95 is free software under the GNU General Public License version 3 (file `LICENSE` in
the repository). Apple's files on the image (GS/OS, ProDOS, drivers) are not covered.

Have fun with GS/OS95!
