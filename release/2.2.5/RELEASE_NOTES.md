# GS/OS95 Build 2.2.5

**A Windows 95 style desktop for the Apple IIgs, written in 65816 assembly.**
This release brings full support for the **CoGS** Wi-Fi card, contributed by Rob Perissi, and makes ScanDisk's repair safer.

![Control Panel > CoGS](https://raw.githubusercontent.com/8-Bit-Shack/gsos95/main/docs/screenshots/en/cogs_status.png)

## Download

| File | What it is |
|---|---|
| `GSOS95_v2.2.5.zip` | Everything in one archive: disk image, manual, quick start, screenshots, license |
| `GSOS95_v2205_System.hdv` | Ready-to-boot 32 MB ProDOS hard disk image with GS/OS, Marinetti and GS/OS95 |
| `GSOS95_User_Manual_Build_v2.2.5.pdf` | Illustrated English user manual (104 pages) |

**Quick start:** mount `GSOS95_v2205_System.hdv` as the boot drive (slot 7, drive 1) in GSSquared, KEGS, GSplus or MAME, or copy it to a BlueSCSI, CFFA3000 or MicroDrive card on a real Apple IIgs. Press Tab for the Start menu.

## What's new since 2.2.2

### CoGS card support (Build 2.2.4, by Rob Perissi)
- **Control Panel > CoGS** with five pages: *Status* (card, firmware, Wi-Fi signal, addresses, MAC, free memory), *Wi-Fi* (pick a network, type the password, connect), *Drives* (the card's mount table), *Clock* (card and IIgs clock side by side) and *Tools* (ping, trace, DNS, port check, public IP and a DNS/TCP/TLS test).
- **Web pages drawn by the card:** with a CoGS card, http and https pages in the Internet window are laid out and drawn by the card's own engine, with style sheets, JPEG, PNG and GIF pictures and HTTPS checked on the card.
- **MS-DOS prompt:** real ICMP `PING`, plus `TRACERT`, `PORTCHK`, `MYIP`, `NETTEST`, `IPCONFIG /ALL` and `HELP NET`.
- The IIgs clock is set from the card, the Network dialog shows the card's own addresses, and the Device Manager names the card.
- The image includes the CoGS Web program and the CoGS control panel.

### Safer and smoother
- **ScanDisk repair (2.2.5):** after a read error, R frees no blocks and changes no block counts; a folder that points to itself no longer makes the repair run forever.
- **Browser:** redirects only go to http and https addresses (a page could redirect to an about: command or an FTP upload before); Ctrl-N shows the right tab.
- **Pointer (2.2.3):** no more pointer debris when windows redraw on GSSquared and real hardware; an open Start menu group closes on a click beside it.
- The System Monitor and the built-in help point to Control Panel > Accelerator and the System Tools group.

### Still in the 2.2 series
GS Messenger with 30 smileys and file transfer · Control Panel > Accelerator for AppleSqueezer, ZipGS and TransWarp GS · a Disk Defragmenter that packs the disk · Chess with five levels · a MOD, S3M and XM music player.

## Notes
- The CoGS support was tested against a simulated card and by Rob on his hardware. TransWarp GS, FujiNet and Wi-Fi modem support have not been tested on real hardware yet. Reports are very welcome.
- A CoGS card does not accept incoming connections: the web server and receiving chat messages need a Uthernet II or Marinetti.
- Back up a drive before repairing it with ScanDisk or defragmenting it (GS/OS95 offers to do this).

## Thanks
Rob Perissi for the CoGS card and its support in GS/OS95, Daniel for the boot screen, and the Apple II community for testing.

## License
GS/OS95 is free software under the GNU General Public License v3. The disk image also contains parts of Apple's GS/OS, which remain the property of their owners and are not covered by the GPLv3.
