# GS/OS95 Build 2.2.2

**A Windows 95 style desktop for the Apple IIgs** – now with its own instant messenger, a real disk defragmenter and full accelerator control.

## Download

| File | What it is |
|---|---|
| `GSOS95_v2.2.2.zip` | Everything below in one archive |
| `GSOS95_v2202_System.hdv` | Ready-to-boot 32 MB ProDOS hard disk image (GS/OS, Marinetti, GS/OS95) |
| `GSOS95_User_Manual_Build_v2.2.2.pdf` | Illustrated English user manual (97 pages) |

Mount the image as the boot drive (slot 7, drive 1) in GSSquared, KEGS, GSplus or MAME, or copy it to a BlueSCSI, CFFA3000 or MicroDrive card on a real Apple IIgs.

## What's new since 2.1.96

### GS Messenger (new program)
- Instant messages in early-2000s style over IRC (irc.libera.chat, channel #gsos95): contact list with online, busy and away, up to four conversations, "is typing", nudges and "has signed in" pop-ups.
- 100 lines of history per conversation with scroll bar and arrow keys; long messages wrap at word boundaries.
- **30 smileys** with a picker button; emoji from PCs and phones arrive as pictures.
- **File transfer** between IIgs (2.2.2): Accept/Decline, progress in percent, checksum; received files land in `*:EMPFANGEN` with file type and aux type.
- Uses its own connection (Uthernet II, CoGS, Marinetti), so the browser stays free.

### Control Panel > Accelerator (2.2.2)
- Shows and sets the AppleSqueezer (v1, GS, GS Turbo), ZipGS and – new – TransWarp GS: speed, speed at startup, DMA status, IIgs clock.
- Every ZipGS switch (delays, cache, slot delays) and the TransWarp data cache and IRQ logic.
- GS/OS95 never writes the AppleSqueezer's flash.

### Disk Defragmenter
- Now packs the disk after joining files: the files move to the front and all free space ends up in one piece at the end. The progress bar follows the real work.

### More
- Chess levels Novice and Master; unique Start menu icons.
- S3M/XM modules keep their volume column; music playback needs about half the CPU time.
- Smoother pointer while music plays and the caret blinks.
- The System Monitor and the built-in help point to the new Accelerator page and the System Tools group.

## Notes
- The TransWarp GS support, the FujiNet and the Wi-Fi modem drivers have not been tested on real hardware yet. Reports are very welcome.
- Back up a drive before repairing it with ScanDisk or defragmenting it (GS/OS95 offers to do this for you).
- Do not change the image from outside while it is mounted in a running emulator.

## License
GS/OS95 is free software under the GNU General Public License v3. The disk image also contains parts of Apple's GS/OS, which remain the property of their owners and are not covered by the GPLv3.

Full documentation: [README](README.md) · [User Manual](docs/Manual.md) · [Benutzerhandbuch](docs/Handbuch.md)
