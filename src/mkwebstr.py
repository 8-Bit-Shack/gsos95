# Erzeugt webstr.inc: Texte fuer Netzwerk und Browser (Laengenbyte + Text)
# Umlaute -> eigene Zeichennummern $80..$86 (siehe font_ext in assets.py)
UML = {'ä': 0x80, 'ö': 0x81, 'ü': 0x82, 'Ä': 0x83, 'Ö': 0x84, 'Ü': 0x85, 'ß': 0x86}
S = [  # Name, Deutsch, Englisch
 ('slot',   'Slot der Netzwerkkarte:', 'Network card slot:'),
 ('dhcp',   'Adresse automatisch (DHCP)', 'Get address automatically (DHCP)'),
 ('ip',     'IP-Adresse:', 'IP address:'),
 ('mask',   'Subnetzmaske:', 'Subnet mask:'),
 ('gw',     'Gateway:', 'Gateway:'),
 ('dns',    'DNS-Server:', 'DNS server:'),
 ('test',   'Testen', 'Test'),
 ('testing','Teste die Verbindung...', 'Testing the connection...'),
 ('nocard', 'Keine Netzwerkkarte in Slot ', 'No network card in slot '),
 ('cardok', 'Karte bereit, IP ', 'Card ready, IP '),
 ('dhcpok', ' (DHCP)', ' (DHCP)'),
 ('dhcpno', ' (fest)', ' (fixed)'),
 ('dnsok',  'Namensdienst antwortet: ', 'DNS answers: '),
 ('dnsbad', 'Der Namensdienst antwortet nicht.', 'The DNS server does not answer.'),
 ('badip',  'Bitte eine gültige Adresse eingeben.', 'Please enter a valid address.'),
 ('saved',  'Gespeichert.', 'Saved.'),
 ('net',    'Netzwerk', 'Network'),
 ('inet',   'Internet', 'Internet'),
 # Browser
 ('ready',  'Fertig', 'Done'),
 ('fnd',    'Gefunden in Zeile ', 'Found in line '),
 ('lm1',    'Link öffnen', 'Open link'),
 ('more',   'Weiterlesen', 'Read on'),
 ('lm2',    'Ziel speichern', 'Save target'),
 ('lm3',    'Adresse kopieren', 'Copy address'),
 ('lmc',    'Adresse kopiert (im Editor: Apfel-V)', 'Address copied (paste in Notepad: Apple-V)'),
 ('nfnd',   'Nicht gefunden (Strg-F: neue Suche)', 'Not found (Ctrl-F: new search)'),
 ('start',  'Netzwerk wird gestartet...', 'Starting the network...'),
 ('look',   'Suche ', 'Looking up '),
 ('conn',   'Verbinde mit ', 'Connecting to '),
 ('load',   'Lade... ', 'Loading... '),
 ('bytes',  ' Bytes', ' bytes'),
 ('fmt',    'Seite wird aufbereitet...', 'Formatting the page...'),
 ('e_card', 'Keine Netzwerkkarte gefunden (Einstellungen > Netzwerk).', 'No network card found (Settings > Network).'),
 ('e_dns',  'Der Name wurde nicht gefunden: ', 'Name not found: '),
 ('e_conn', 'Der Server lehnt die Verbindung ab.', 'The server refused the connection.'),
 ('e_time', 'Der Server antwortet nicht (Zeitüberschreitung).', 'The server does not respond (time-out).'),
 ('e_abrt', 'Abgebrochen.', 'Cancelled.'),
 ('e_mem',  'Nicht genug Speicher.', 'Not enough memory.'),
 ('e_url',  'Diese Adresse kann ich nicht öffnen.', 'Cannot open this address.'),
 ('e_ssh',  'SSH geht nur mit der FujiNet-Karte.', 'SSH needs the FujiNet card.'),
 ('e_tls',  'HTTPS (verschlüsselt) geht mit CoGS oder FujiNet, sonst über einen Proxy (about:proxy=rechner:port).', 'HTTPS (encrypted) works with CoGS or FujiNet, otherwise through a proxy (about:proxy=host:port).'),
 ('e_mari', 'Marinetti ist nicht geladen oder nicht verbunden.', 'Marinetti is not loaded or not connected.'),
 ('e_mdm',  'Das WLAN-Modem antwortet nicht (Anschluss, Baudrate?).', 'The WiFi modem does not answer (port, baud rate?).'),
 ('card',   'Karte:', 'Card:'),
 ('proxy',  'HTTPS-Proxy:', 'HTTPS proxy:'),
 ('cweb',   'CoGS Web', 'CoGS Web'),
 ('dns2',   'DNS 2:', 'DNS 2:'),
 ('cgslot', 'CoGS-Karte in Slot ', 'CoGS card in slot '),
 ('cgnet',  'Netz: ', 'Network: '),
 ('cgfail', 'Die Karte nimmt das nicht an.', 'The card did not take that.'),
 ('c_auto', 'Automatisch', 'Automatic'),
 ('c_w5',   'Uthernet II', 'Uthernet II'),
 ('c_cogs', 'CoGS', 'CoGS'),
 ('c_fuji', 'FujiNet', 'FujiNet'),
 ('c_mari', 'Marinetti', 'Marinetti'),
 ('c_mdm',  'WLAN-Modem', 'WiFi modem'),
 ('c_none', 'keine', 'none'),
 ('slot2',  'Slot', 'Slot'),
 ('port',   'Port', 'Port'),
 ('baud',   'Baudrate:', 'Baud rate:'),
 ('adrcard','Die Adresse stellt die Karte ein.', 'The card sets the address.'),
 ('adrmari','Die Adressen stellt Marinetti ein.', 'Marinetti sets the addresses.'),
 ('adrmdm', 'Port 1 = Drucker, 2 = Modem', 'Port 1 = printer, 2 = modem'),
 ('fujiok', 'FujiNet bereit (WLAN)', 'FujiNet ready (Wi-Fi)'),
 ('mariok', 'Marinetti verbunden, IP ', 'Marinetti connected, IP '),
 ('mdmok',  'WLAN-Modem antwortet', 'WiFi modem answers'),
 ('nofuji', 'Keine FujiNet am SmartPort gefunden.', 'No FujiNet found on the SmartPort.'),
 ('nomari', 'Marinetti: nicht geladen/verbunden.', 'Marinetti: not loaded/connected.'),
 ('nomdm',  'Das Modem antwortet nicht.', 'The modem does not answer.'),
 ('nocard2','Keine Netzwerkkarte gefunden.', 'No network card found.'),
 ('dnscard','Namen löst die Karte auf.', 'The card resolves names.'),
 ('nstitle','Netzwerkstatus', 'Network status'),
 ('nsoff',  'Nicht verbunden', 'Not connected'),
 ('nsip',   'IP-Adresse: ', 'IP address: '),
 ('nsdns',  'DNS-Server: ', 'DNS server: '),
 ('nscard', 'Verbindung über: ', 'Connected via: '),
 ('nstls',  'HTTPS: auf der Karte', 'HTTPS: on the card'),
 ('nsprox', 'HTTPS: über Proxy ', 'HTTPS: through proxy '),
 ('nsnotls','HTTPS: Proxy nötig (about:proxy=rechner:port)', 'HTTPS: needs a proxy (about:proxy=host:port)'),
  ('nstest', 'Verbindungstest frogfind.com: ', 'Connection test frogfind.com: '),
 ('nsok',   'erreichbar in ', 'reachable in '),
 ('nsms',   ' ms', ' ms'),
 ('nsfail', 'keine Verbindung', 'no connection'),
 ('nsset',  'Ändern: Einstellungen > Netzwerk oder Klick auf das Netzwerksymbol neben der Uhr.', 'Change: Settings > Network, or click the network icon next to the clock.'),
 ('e_link', 'Die CoGS-Karte hat keine Netzverbindung (WLAN/Kabel prüfen).', 'The CoGS card has no network link (check Wi-Fi/cable).'),
 ('e_tlsf', 'Die verschlüsselte Verbindung kam nicht zustande.', 'The encrypted connection could not be set up.'),
 ('e_cert', 'Das Zertifikat der Seite ist ungültig: ', 'The certificate of this site is not valid: '),
 ('cogsok', 'CoGS-Karte bereit, IP ', 'CoGS card ready, IP '),
 ('cwifi', ' (WLAN)', ' (Wi-Fi)'),
 ('cwire', ' (Kabel)', ' (wired)'),
 ('e_http', 'Fehler vom Server: ', 'Server error: '),
 ('e_type', 'Diese Art von Datei kann ich nicht anzeigen: ', 'Cannot show this kind of file: '),
 ('e_redir','Zu viele Weiterleitungen.', 'Too many redirects.'),
 ('e_redsch','Weiterleitung auf diese Art von Adresse gesperrt.', 'Redirect to this kind of address blocked.'),
 ('e_empty','Der Server hat nichts geschickt.', 'The server sent nothing.'),
 ('cut',    '[Seite gekürzt]', '[Page cut]'),
 ('img',    '[Bild]', '[Image]'),
 ('send',   'Senden', 'Submit'),
 ('gsrch',  'Gopher-Suche', 'Gopher search'),
 ('imgld',  'Lade Bild ', 'Loading image '),
 ('tnon',   '[Verbunden. Eingabe in der Adresszeile, Return sendet.]', '[Connected. Type in the address bar, Return sends.]'),
 ('tnoff',  '[Verbindung beendet]', '[Connection closed]'),
 ('gifbad', 'Das GIF-Bild konnte nicht gelesen werden (zu gro\xdf oder besch\xe4digt).', 'The GIF image could not be read (too large or damaged).'),
 ('dl',     'Speichere... KB: ', 'Saving... KB: '),
 ('dlok',   'Datei gespeichert', 'File saved'),
 ('dlkb',   ' KB', ' KB'),
 ('dlerr',  'Die Datei konnte nicht gespeichert werden (Startvolume voll oder schreibgesch\xfctzt?).', 'The file could not be saved (startup volume full or locked?).'),
 ('dlhint', 'Der Browser speichert alles, was keine Textseite ist, im Ordner Downloads des Startvolumes.', 'The browser saves everything that is not a text page in the Downloads folder of the startup volume.'),
 ('favok',  'Zu den Lesezeichen hinzugef\xfcgt (Strg-B zeigt sie)', 'Added to bookmarks (Ctrl-B shows them)'),
 ('favno',  'Diese Seite kann nicht gemerkt werden', 'This page cannot be bookmarked'),
 ('fav',    'Favoriten', 'Favorites'),
 ('fhome',  'als Startseite', 'make home page'),
 ('fdel',   'entfernen', 'remove'),
 ('fnone',  '(noch keine - Stern oder Strg-D merkt die aktuelle Seite)', '(none yet - the star or Ctrl-D bookmarks the current page)'),
 ('fhelp',  'Stern/Strg-D merkt eine Seite, Liste/Strg-B zeigt diese Liste.', 'Star/Ctrl-D bookmarks a page, List/Ctrl-B shows this list.'),
 ('fhis',   'Startseite: ', 'Home page: '),
 ('fstd',   'Standard-Startseite verwenden', 'Use the standard start page'),
 ('fdef',   'Standard (about:start)', 'standard (about:start)'),
 ('fprox',  'HTTPS-Proxy ohne TLS-Karte (about:proxy=rechner:port): ', 'HTTPS proxy without a TLS card (about:proxy=host:port): '),
 ('fnopx',  'keiner', 'none'),
 ('ftzoff', 'aus', 'off'),
 ('term',   'Terminal', 'Terminal'),
 ('cdp',    'CD-Wiedergabe', 'CD Player'),
 ('arc',    'Software-Archiv', 'Software Archive'),
 ('news',   'Nachrichten', 'News'),
 ('calc',   'Rechner', 'Calculator'),
 ('dos',    'MS-DOS', 'MS-DOS'),
 ('paint',  'Paint', 'Paint'),
 ('edit',   'Editor', 'Notepad'),
 ('wx',     'Wetter', 'Weather'),
 ('wsrv',   'Webserver', 'Web Server'),
 ('chat',   'Chat', 'Chat'),
 ('msn',    'GS Messenger', 'GS Messenger'),
 ('netz',   'Netzwerkumgebung', 'Network Places'),
 ('ship',   'Schiffe versenken', 'Battleships'),
 ('chess',  'Schach', 'Chess'),
 ('prodos', 'ProDOS', 'ProDOS'),
 ('mon',    'Systemmonitor', 'System Monitor'),
 ('dm',     'Geräte-Manager', 'Device Manager'),
 ('find',   'Suchen', 'Find'),
 ('imgb',   'Laufwerk sichern', 'Back up drive'),
 ('task',   'Task-Manager', 'Task Manager'),
 ('drv',    'Laufwerke', 'Drives'),
 ('scan',   'ScanDisk', 'ScanDisk'),
 ('defrag', 'Defragmentierung', 'Disk Defragmenter'),
 ('mail',   'E-Mail', 'E-Mail'),
 ('ngrp',   'Newsgroups', 'Newsgroups'),
 ('fcell',  'FreeCell', 'FreeCell'),
 ('hearts', 'Hearts', 'Hearts'),
 ('pinball', 'Flipper', 'Pinball'),
 ('spider', 'Spider-Solitär', 'Spider Solitaire'),
 ('note', 'Notizzettel', 'Sticky Note'),
 ('appt', 'Termine & Wecker', 'Calendar & Alarm'),
 ('ski', 'Abfahrt', 'Ski Run'),
 ('gtools', 'Werkzeuge', 'Tools'),
 ('gsys',   'Systemprogramme', 'System Tools'),
 ('ginet',  'Internet', 'Internet'),
 ('ggames', 'Spiele', 'Games'),
 ('gext',   'Extras', 'Extras'),
 ('selft',  'Selbsttest', 'Self test'),
 ('logv',   'Protokoll', 'Log viewer'),
 ('music',  'Musik (MOD)', 'Music (MOD)'),
 ('lupe',   'Lupe', 'Magnifier'),
 ('ztab',   'Zeichentabelle', 'Character map'),
 ('dsgn',   'Designs', 'Themes'),
 ('swatch', 'Stoppuhr', 'Stopwatch'),
 ('hexv',   'Hex-Betrachter', 'Hex viewer'),
 ('dcopy',  'Diskette kopieren', 'Copy disk'),
 ('snake',  'Snake', 'Snake'),
 ('tetris', 'Tetris', 'Tetris'),
 ('rev', 'Reversi', 'Reversi'), ('c4', 'Vier gewinnt', 'Connect Four'),
 ('wz', 'Weltzeit', 'World time'), ('ab', 'Adressbuch', 'Address book'), ('uv', 'Umrechner', 'Converter'), ('sud', 'Sudoku', 'Sudoku'), ('hw', 'Hardwaretest', 'Hardware test'), ('kk', 'Tabelle', 'Table'), ('mj', 'Mahjong', 'Mahjong'), ('ly', 'Labyrinth', 'Maze'), ('sok', 'Sokoban', 'Sokoban'), ('hg', 'Galgenmännchen', 'Hangman'), ('td', 'Aufgaben', 'Tasks'), ('pn', 'Klavier', 'Piano'), ('ck', 'Uhr', 'Clock'), ('bo', 'Breakout', 'Breakout'), ('n2', '2048', '2048'), ('mem', 'Memory', 'Memory'), ('gbrain', 'Denkspiele', 'Brain games'),
 ('cogst',  'CoGS-Karte', 'CoGS card'),
 ('mine',   'Minesweeper', 'Minesweeper'),
 ('sol',    'Solitär', 'Solitaire'),
 ('bbtit',  'Mailbox-Telefonbuch', 'BBS phone book'),
 ('bbhelp', 'Ein Klick auf eine Mailbox verbindet (Telnet, Vollbild-Terminal). Apfel-F: Farbe/Grau, Apfel-Esc oder Strg-]: Ende.', 'Click a BBS to connect (Telnet, full-screen terminal). Apple-F: colour/gray, Apple-Esc or Ctrl-]: quit.'),
 ('bbchg',  'ändern', 'edit'),
 ('bbdel',  'löschen', 'delete'),
 ('bbnone', '(keine Einträge)', '(no entries)'),
 ('bbdir',  'Direkt verbinden', 'Connect directly'),
 ('bbhost', 'Rechner:', 'Host:'),
 ('bbport', 'Port:', 'Port:'),
 ('bbgo',   'Verbinden', 'Connect'),
 ('bbnew',  'Neue Mailbox', 'New BBS'),
 ('bbedit', 'Mailbox ändern', 'Edit BBS'),
 ('bbname', 'Name:', 'Name:'),
 ('bbsave', 'Speichern', 'Save'),
 ('fvt',    'Telnet-Terminal (Apfel-F, about:vt=farbe, about:vt=grau): ', 'Telnet terminal (Apple-F, about:vt=color, about:vt=gray): '),
 ('fvtc',   'Farbe', 'colour'),
 ('fvtg',   'Graustufen, scharf', 'grayscale, sharp'),
 ('vthelp', 'GS/OS95-Terminal ANSI 80x25 - Apfel-F: Farbe/Grau, Apfel-D/U: Datei empfangen/senden (ZMODEM kommt von selbst), Apfel-Esc oder Strg-]: Ende', 'GS/OS95 terminal ANSI 80x25 - Apple-F: colour/gray, Apple-D/U: receive/send a file (ZMODEM starts by itself), Apple-Esc or Ctrl-]: quit'),
 ('vtend',  '[Verbindung beendet - bitte eine Taste druecken]', '[Connection closed - press any key]'),
 ('ftz',    'Uhrzeit per Internet, Zeitzone (about:tz=+1eu, -5us, +0, off): ', 'Clock via Internet, time zone (about:tz=+1eu, -5us, +0, off): '),
 ('link',   '[Link]', '[Link]'),
 ('nolink', 'Diese Art von Link wird nicht unterstützt.', 'This kind of link is not supported.'),
 ('err',    'Die Seite konnte nicht geladen werden', 'The page could not be loaded'),
 ('uptitle','GS/OS95-Update', 'GS/OS95 update'),
 ('upinst', 'Installiert: ', 'Installed: '),
 ('upavail','Verfügbar: ', 'Available: '),
 ('upnew',  '<b>Eine neue Version ist da!</b>', '<b>A new version is available!</b>'),
 ('upcur',  'Sie haben die neueste Version.', 'You have the latest version.'),
 ('upbad',  'Die Versionsdatei ist unvollständig (Zeile 1: Build, z.B. 2.1.29).', 'The version file is incomplete (line 1: build, e.g. 2.1.29).'),
 ('upa1',   '</p><p><a href="', '</p><p><a href="'),
 ('upa2',   '">', '">'),
 ('upa3',   '</a></p><p>', '</a></p><p>'),
 ('uphow',  'Das neue Festplatten-Image am PC herunterladen und wie gewohnt auf das Laufwerk bzw. die Karte übertragen. Vorher *:System:GSOS95.PREFS, GSOS95.NET und GSOS95.LZ sichern (Einstellungen, Telefonbuch, Lesezeichen).', 'Download the new hard disk image on a PC and copy it to the drive or card as usual. Back up *:System:GSOS95.PREFS, GSOS95.NET and GSOS95.LZ first (settings, phone book, bookmarks).'),
 ('cdtit',  'CD-Titelnamen', 'CD track names'),
 ('cdsrv',  'Server: ', 'Server: '),
 ('cdml',   'E-Mail (an den Server): ', 'E-mail (sent to the server): '),
 ('cddef',  'freedb.dbpoweramp.com (Standard)', 'freedb.dbpoweramp.com (default)'),
 ('cdnone', '(keine)', '(none)'),
 ('cdhelp', 'Die CD-Wiedergabe holt Künstler, Album und Titelnamen über CDDB (HTTP): Taste I oder Klick auf die erste Zeile der Anzeige, automatisch wenn das Netzwerk schon läuft. ', 'The CD Player looks up artist, album and track names via CDDB (HTTP): key I or a click on the first line of the display, automatically when the network is already running. '),
 ('cdhelp2','Ändern: about:cddb=rechner (leer = Standard), about:cddbmail=name@rechner. gnudb.gnudb.org verlangt eine echte E-Mail-Adresse.', 'Change: about:cddb=host (empty = default), about:cddbmail=name@host. gnudb.gnudb.org requires a real e-mail address.'),
 ('upnourl','Noch keine Update-Adresse eingetragen. In die Adresszeile tippen: about:update=https://raw.githubusercontent.com/8-Bit-Shack/gsos95/main/GSOS95-VERSION.txt', 'No update address set yet. Type into the address bar: about:update=https://raw.githubusercontent.com/8-Bit-Shack/gsos95/main/GSOS95-VERSION.txt'),
 ('upsrc',  'Quelle: ', 'Source: '),
 ('nsupd',  '<br><a href="about:update">Nach Updates suchen</a> &middot; <a href="about:keys">Tastenkürzel</a>', '<br><a href="about:update">Check for updates</a> &middot; <a href="about:keys">Keyboard shortcuts</a>'),
]
out = []
def enc(t):
    b = []
    for ch in t:
        if ch in UML: b.append(UML[ch])
        else:
            assert 32 <= ord(ch) < 127, ch
            b.append(ord(ch))
    assert len(b) < 256
    return b
for name, de, en in S:
    for lab, t in (('ws_' + name, de), ('ws_' + name + '_en', en)):
        b = enc(t)
        out.append('%s: .byte %d,%s' % (lab, len(b), ','.join('$%02X' % x for x in b)))
BUILD = open('BUILD').read().strip()
VERNAME = 'v2.18.0'
# Standard-Adresse der Versionsdatei (leer = erst per about:update=... eintragen)
UPDATE_URL = 'https://raw.githubusercontent.com/8-Bit-Shack/gsos95/main/GSOS95-VERSION.txt'
bn = [int(x) for x in BUILD.split('.')]
out.append('UPD_B1 = %d' % bn[0])
out.append('UPD_B2 = %d' % bn[1])
out.append('UPD_B3 = %d' % bn[2])
for lab, t in (('ws_bld', BUILD + ' (' + VERNAME + ')'), ('ws_updef', UPDATE_URL)):
    b = enc(t)
    out.append('%s: .byte %d%s' % (lab, len(b), ''.join(',$%02X' % x for x in b)))
open('webstr.inc', 'w').write('\n'.join(out) + '\n')
open('GSOS95-VERSION.txt', 'w').write(BUILD + '\nGS/OS95 ' + VERNAME + '\nhttps://github.com/8-Bit-Shack/gsos95\n')
print(len(S), 'Texte')

# ---------------- webdata.inc: Tabellen fuer den HTML-Leser und die Startseite ----------------
A = dict(BLK1=1, P=2, H=3, BR=4, HR=5, PRE=6, A=7, B=8, UL=9, OL=10, LI=11, TR=12, TD=13,
         TITLE=14, SKIP=15, IMG=16, BQ=17, FORM=18, INPUT=19, BUTTON=20, SELECT=21, OPTION=22, TEXTAREA=23, TABLE=24)
TAGS = {
 'BLK1': 'div section article header footer nav main aside center address figure figcaption '
         'dl fieldset details summary caption legend dt frameset noscript hgroup',
 'P': 'p', 'H': 'h1 h2 h3 h4 h5 h6', 'BR': 'br', 'HR': 'hr', 'PRE': 'pre listing xmp plaintext',
 'A': 'a', 'B': 'b strong', 'UL': 'ul menu dir', 'OL': 'ol', 'LI': 'li', 'TR': 'tr', 'TD': 'td th',
 'TITLE': 'title', 'SKIP': 'script style svg template noembed object datalist math',
 'IMG': 'img', 'BQ': 'blockquote dd', 'FORM': 'form', 'INPUT': 'input', 'BUTTON': 'button', 'SELECT': 'select', 'OPTION': 'option', 'TEXTAREA': 'textarea', 'TABLE': 'table',
}
d = []
for act, names in TAGS.items():
    for n in names.split():
        assert len(n) <= 10
        d.append('  .byte %d,"%s",%d' % (len(n), n, A[act]))
d.append('  .byte 0')
lines = ['; erzeugt von mkwebstr.py', 'w_tags:'] + d
for k, v in A.items():
    lines.append('A_%s = %d' % (k, v))
ENT = {'amp': '&', 'lt': '<', 'gt': '>', 'quot': '"', 'apos': "'", 'nbsp': ' ',
       'auml': 0x80, 'ouml': 0x81, 'uuml': 0x82, 'Auml': 0x83, 'Ouml': 0x84, 'Uuml': 0x85, 'szlig': 0x86,
       'copy': 'c', 'reg': 'R', 'ndash': '-', 'mdash': '-', 'minus': '-', 'hellip': '.', 'laquo': '"', 'raquo': '"',
       'bull': 0x87, 'middot': 0x87, 'euro': 'E', 'eacute': 'e', 'egrave': 'e', 'ecirc': 'e', 'Eacute': 'E',
       'aacute': 'a', 'agrave': 'a', 'acirc': 'a', 'iacute': 'i', 'oacute': 'o', 'uacute': 'u', 'ccedil': 'c',
       'ntilde': 'n', 'oslash': 'o', 'aring': 'a', 'ldquo': '"', 'rdquo': '"', 'bdquo': '"', 'lsquo': "'",
       'rsquo': "'", 'sbquo': "'", 'trade': 'T', 'deg': 'o', 'times': 'x', 'shy': 0, 'zwnj': 0, 'zwj': 0,
       'lrm': 0, 'rlm': 0, 'thinsp': ' ', 'ensp': ' ', 'emsp': ' ', 'iexcl': '!', 'iquest': '?',
       'sect': 'S', 'para': 'P', 'plusmn': '+', 'larr': '<', 'rarr': '>', 'uarr': '^', 'darr': 'v',
       'pound': 'L', 'yen': 'Y', 'cent': 'c'}
lines.append('w_ents:')
for k, v in ENT.items():
    val = v if isinstance(v, int) else ord(v)
    lines.append('  .byte %d,"%s",$%02X' % (len(k), k, val))
lines.append('  .byte 0')
L1 = (" !cL?Y|S\"ca\"-\x00R-o+23'uP\x87,1o\"????"
      "AAAA\x83AACEEEEIIII" "DNOOOO\x84xOUUU\x85YP\x86"
      "aaaa\x80aaceeeeiiii" "dnoooo\x81/ouuu\x82ypy")
assert len(L1) == 96, len(L1)
lines.append('w_lat1:')
lines.append('  .byte ' + ','.join('$%02X' % ord(c) for c in L1))
CP = "E\x00'f\".++^%S<O\x00Z\x00\x00''\"\"\x87--~Ts>o\x00zY"
assert len(CP) == 32, len(CP)
lines.append('w_cp:')
lines.append('  .byte ' + ','.join('$%02X' % ord(c) for c in CP))

START_DE = """<title>GS/OS95 Internet</title>
<h1>Willkommen im Internet</h1>
<p>Dieser Browser zeigt einfache Webseiten &uuml;ber HTTP. Geben Sie oben eine Adresse ein
(z.B. <i>frogfind.com</i>) oder einfach einen Suchbegriff - dann sucht FrogFind f&uuml;r Sie.</p>
<h2>Seiten f&uuml;r alte Rechner (ohne https)</h2>
<ul>
<li><a href="http://frogfind.com/">FrogFind</a> - Suchmaschine, die moderne Seiten lesbar macht
<li><a href="http://68k.news/">68k.news</a> - Nachrichten im Kleinformat
<li><a href="http://info.cern.ch/hypertext/WWW/TheProject.html">Die erste Webseite</a> (CERN, 1991)
<li><a href="http://textfiles.com/">textfiles.com</a> - Texte aus der Mailbox-Zeit
<li><a href="http://wiby.me/">wiby.me</a> - Suchmaschine f&uuml;r schlichte, klassische Seiten
<li><a href="http://theoldnet.com/">TheOldNet</a> - das Web der 90er f&uuml;r alte Browser
<li><a href="http://neverssl.com/">NeverSSL</a> - Testseite, garantiert unverschl&uuml;sselt
<li><a href="gopher://gopher.floodgap.com/">Floodgap</a> - der Einstieg ins Gopher-Netz
<li><a href="telnet://bbs.electronicchicken.com/">Electronic Chicken</a> - Mailbox mit ANSI-Grafik (Telnet)
<li><a href="telnet://cqbbs.ddns.net:6502/">Captain's Quarters</a> - Apple-II-Mailbox (Telnet)
<li><a href="about:lz">Meine Lesezeichen</a>
</ul>
<h2>Bedienung</h2>
<ul>
<li>Blauer Text ist ein Link: einmal anklicken.
<li>Pfeiltasten und Leertaste bl&auml;ttern, Pfeil links geht zur&uuml;ck.
<li>Tippen springt in die Adresszeile, Return l&auml;dt. Strg-R l&auml;dt neu.
<li>Auch gopher://, telnet://rechner (Vollbild-Terminal, Apfel-Esc oder Strg-] beendet) und irc://rechner/kanal (Eingabe in der Adresszeile).
<li>Kn&ouml;pfe oben rechts: neu laden, Lesezeichen setzen (Strg-D), Lesezeichen (Strg-B), speichern (Strg-S). Strg-P holt ein Bild der Seite in Paint.
<li>Strg-F sucht auf der Seite (oder &quot;/Wort&quot; in die Adresszeile), Strg-G sucht weiter. Wahltaste + Klick auf einen Link speichert das Ziel nach Downloads. Zur&uuml;ck kommt ohne neues Laden aus dem Speicher.
<li>Formulare: Feld anklicken, tippen, Return oder Knopf schickt ab.
<li>GIF-Bilder stehen in der Seite (anklicken vergr&ouml;&szlig;ert), andere Dateien landen im Ordner Downloads.
<li>Esc schlie&szlig;t das Fenster, w&auml;hrend des Ladens bricht Esc ab.
<li>Slot und Adressen: Einstellungen &gt; Netzwerk.
</ul>
<hr>
<p>Mit der CoGS-Karte &ouml;ffnet der Browser auch verschl&uuml;sselte Seiten (https://), mit der Uthernet II &uuml;ber einen Proxy im Heimnetz (about:proxy=rechner:port).</p>
"""
START_EN = """<title>GS/OS95 Internet</title>
<h1>Welcome to the Internet</h1>
<p>This browser shows simple web pages over HTTP. Type an address above
(e.g. <i>frogfind.com</i>) or just a search term - FrogFind will search for you.</p>
<h2>Sites for vintage computers (no https)</h2>
<ul>
<li><a href="http://frogfind.com/">FrogFind</a> - a search engine that makes modern pages readable
<li><a href="http://68k.news/">68k.news</a> - news in a small format
<li><a href="http://info.cern.ch/hypertext/WWW/TheProject.html">The first web page</a> (CERN, 1991)
<li><a href="http://textfiles.com/">textfiles.com</a> - texts from the BBS era
<li><a href="http://wiby.me/">wiby.me</a> - a search engine for plain, classic pages
<li><a href="http://theoldnet.com/">TheOldNet</a> - the 90s web for old browsers
<li><a href="http://neverssl.com/">NeverSSL</a> - test page, guaranteed unencrypted
<li><a href="gopher://gopher.floodgap.com/">Floodgap</a> - the gateway to Gopherspace
<li><a href="telnet://bbs.electronicchicken.com/">Electronic Chicken</a> - a BBS with ANSI art (Telnet)
<li><a href="telnet://cqbbs.ddns.net:6502/">Captain's Quarters</a> - an Apple II BBS (Telnet)
<li><a href="about:lz">My bookmarks</a>
</ul>
<h2>How to use it</h2>
<ul>
<li>Blue text is a link: click it once.
<li>Arrow keys and space scroll, left arrow goes back.
<li>Typing jumps to the address bar, Return loads. Ctrl-R reloads.
<li>gopher://, telnet://host (full-screen terminal, Apple-Esc or Ctrl-] ends it) and irc://host/channel (type into the address bar) work too.
<li>Buttons at the top right: reload, bookmark (Ctrl-D), bookmarks (Ctrl-B), save (Ctrl-S). Ctrl-P opens a picture of the page in Paint.
<li>Ctrl-F finds text on the page (or type &quot;/word&quot; into the address bar), Ctrl-G finds the next one. Option-click on a link saves its target to Downloads. Back comes from memory without loading again.
<li>Forms: click a field, type, then Return or the button submits.
<li>GIF images appear in the page (click to enlarge); other files go to the Downloads folder.
<li>Esc closes the window; while loading, Esc cancels.
<li>Slot and addresses: Settings &gt; Network.
</ul>
<hr>
<p>With the CoGS card the browser also opens encrypted pages (https://); with the Uthernet II through a proxy on your network (about:proxy=host:port).</p>
"""
# With a CoGS card the start page begins with the card's own part
# (COGS_DE, COGS_EN, in cwstart.inc, XCODE11) and goes on with GS/OS95's page from
# its first <h2> (the labels w_start_s, w_start_en_s)
def bytes_of(lab, b):
    lines.append(lab + ':')
    for i in range(0, len(b), 24):
        lines.append('  .byte ' + ','.join('$%02X' % x for x in b[i:i + 24]))
for lab, txt in (('w_start', START_DE), ('w_start_en', START_EN)):
    b = txt.encode('latin-1')
    assert 0 not in b
    k = b.index(b'<h2>')
    bytes_of(lab, b[:k])
    bytes_of(lab + '_s', b[k:])
    lines.append('  .byte 0')
open('webdata.inc', 'w').write('\n'.join(lines) + '\n')
print('webdata.inc', len(lines))

COGS_DE = """<title>GS/OS95 Internet</title>
<h1>Willkommen im Internet</h1>
<p>Dieser Browser arbeitet mit der Browser-Engine von CoGS Web. Die CoGS-Karte holt jede Seite, setzt sie und zeichnet sie samt Bildern. Geben Sie oben eine Adresse ein
(z.B. <i>a2cogs.com</i>) oder einfach einen Suchbegriff - dann sucht FrogFind f&uuml;r Sie.</p>
<h2>Sichere Seiten (https)</h2>
<p>Seiten mit https:// &ouml;ffnen sich direkt, ohne Proxy. Die Karte verschl&uuml;sselt selbst (TLS 1.2) und pr&uuml;ft das Zertifikat jeder Seite. Sie liest auch Stylesheets sowie JPEG-, PNG- und GIF-Bilder.</p>
<p>F&uuml;r noch mehr Komfort starten Sie den vollst&auml;ndigen Browser CoGS Web: im Startmen&uuml; unter Programme &gt; Internet, vom Desktop oder mit dem Zahnrad neben Start. Er nutzt den ganzen Bildschirm und zeigt mehr Farben.</p>
<p>Ein Klick auf CoGS Web rechts in der Statuszeile zeigt nur Text, ein zweiter stellt zur&uuml;ck. Ein Textfeld einer Seite wird in der Adresszeile ausgef&uuml;llt. <a href="about:engine">Startseite von CoGS Web</a></p>
"""
COGS_EN = """<title>GS/OS95 Internet</title>
<h1>Welcome to the Internet</h1>
<p>This browser is powered by the CoGS Web browser engine. The CoGS card fetches each page, lays it out and draws it with its pictures. Type an address above
(e.g. <i>a2cogs.com</i>) or just a search term - FrogFind will search for you.</p>
<h2>Secure pages (https)</h2>
<p>Pages on https:// open as they are, with no proxy. The card does the encryption (TLS 1.2) and checks each site's certificate. It reads style sheets and JPEG, PNG and GIF pictures as well.</p>
<p>For an enhanced browsing experience, open the full CoGS Web browser from the Start menu under Programs &gt; Internet, from the desktop, or with the gear next to Start. It uses the whole screen and shows more colors.</p>
<p>Click CoGS Web at the right of the status line for text only, and again to go back. A text field of a page is typed in the address line. <a href="about:engine">CoGS Web home page</a></p>
"""
cl = ['; generated by mkwebstr.py: the start page\'s part for a CoGS card (cwwin.inc)']
# cw_q_: the same without the paragraph about the program CoGS Web, for a disk that does not have it
def _noprog(t):
    p = [x for x in t.split('\n') if 'Programme &gt; Internet' not in x and 'Programs &gt; Internet' not in x]
    assert len(p) == len(t.split('\n')) - 1
    return '\n'.join(p)
for lab, txt in (('cw_p_de', COGS_DE), ('cw_p_en', COGS_EN), ('cw_q_de', _noprog(COGS_DE)), ('cw_q_en', _noprog(COGS_EN))):
    b = txt.encode('latin-1')
    assert 0 not in b
    cl.append(lab + ':')
    for i in range(0, len(b), 24):
        cl.append('  .byte ' + ','.join('$%02X' % x for x in b[i:i + 24]))
    cl.append('  .byte 0')
open('cwstart.inc', 'w').write('\n'.join(cl) + '\n')
print('cwstart.inc', len(COGS_DE), len(COGS_EN))

# ---------------- keyhtml.inc: Hilfeseite Tastenkuerzel (about:keys, liegt in XCODE8) ----------------
KEYS_DE = """<title>Tastenk&uuml;rzel</title>
<h1>GS/OS95 - Tastenk&uuml;rzel</h1>
<h2>Schreibtisch und Fenster</h2>
<ul>
<li>Tab: Startmen&uuml; &ouml;ffnen, Pfeiltasten und Return w&auml;hlen, Esc schlie&szlig;t.
<li>Apfel-Tab: n&auml;chstes Fenster nach vorn.
<li>Esc: vorderstes Fenster schlie&szlig;en.
<li>Beenden-Dialog: H herunterfahren, N neu starten, F zum GS/OS-Finder.
</ul>
<h2>Explorer</h2>
<ul>
<li>Pfeiltasten: Auswahl bewegen. Return oder Apfel-Pfeil runter: &ouml;ffnen.
<li>Delete oder Apfel-Pfeil hoch: eine Ebene h&ouml;her, der Ordner, aus dem man kommt, bleibt markiert.
<li>Strg-N neuer Ordner, Strg-E umbenennen, Strg-D l&ouml;schen, Strg-P Eigenschaften.
<li>Strg-X ausschneiden, Strg-C kopieren, Strg-V einf&uuml;gen, Strg-A alles markieren.
<li>Strg-R aktualisieren, Strg-L Diskette auswerfen, Strg-Z r&uuml;ckg&auml;ngig (Umbenennen, Verschieben).
<li>Shift- oder Apfel-Klick: mehrere Objekte markieren.
<li>Wahltaste beim Klick auf &quot;Papierkorb leeren&quot;: ohne R&uuml;ckfrage leeren. Esc oder Apfel-Punkt bricht ab.
<li>Objekte auf den Ordner System ziehen: Kontrollfelder, Zubeh&ouml;r, Schriften, Treiber, Werkzeuge und Erweiterungen werden auf Wunsch in die passenden Unterordner einsortiert.
<li>Doppelklick auf eine Klangdatei spielt sie ab (AIFF 8 Bit oder Rohdaten).
</ul>
<h2>Eingabefelder</h2>
<ul>
<li>Pfeil links/rechts: Cursor. Wahltaste-Pfeil: wortweise. Apfel-Pfeil oder Strg-A/Strg-E: Anfang/Ende.
<li>Delete l&ouml;scht vor dem Cursor, Strg-D (in Formularen) dahinter.
</ul>
<h2>Internet</h2>
<ul>
<li>Pfeiltasten und Leertaste bl&auml;ttern, Pfeil links geht zur&uuml;ck.
<li>Strg-R neu laden, Strg-D Lesezeichen setzen, Strg-B Lesezeichen, Strg-S speichern, Strg-P Bild nach Paint, Strg-F suchen, Strg-G weitersuchen.
<li>Esc schlie&szlig;t das Fenster, w&auml;hrend des Ladens bricht Esc ab.
<li>Terminal: Apfel-F Farbe/Grau, Apfel-Esc oder Strg-] beendet.
<li>Dateien im Terminal: ZMODEM-Downloads starten von selbst; Apfel-D empf&auml;ngt mit XMODEM/YMODEM, Apfel-U sendet mit XMODEM. Alles landet in *:Downloads.
<li><a href="about:archiv">Software-Archiv</a> (Asimov, anderer Spiegel: about:archiv=Adresse) &middot; <a href="about:rss">Nachrichten</a> (RSS/Atom-Feeds werden als Seite gezeigt)
<li><a href="about:net">Netzwerkstatus</a> &middot; <a href="about:update">Nach Updates suchen</a>
</ul>
<h2>Minesweeper</h2>
<ul><li>Wahltaste + Klick setzt eine Fahne.</ul>
<h2>Rechner</h2>
<ul><li>Ziffern, Komma/Punkt, + - * / (auch :), Return oder = rechnet, % Prozent, Delete l&ouml;scht die letzte Ziffer.
<li>W Wurzel, Q x hoch 2, R 1/x, ! Fakult&auml;t, P Pi, N Vorzeichen. Esc l&ouml;scht, zweimal Esc schlie&szlig;t.</ul>
<h2>Solit&auml;r</h2>
<ul><li>Karten mit der Maus ziehen, Doppelklick legt eine Karte auf den Zielstapel, Klick auf den Talon zieht.
<li>N neues Spiel, U oder Strg-Z r&uuml;ckg&auml;ngig, D eine/drei Karten ziehen, A alles M&ouml;gliche ablegen, Leertaste Talon, Esc schlie&szlig;t.</ul>
<h2>CD-Wiedergabe</h2>
<ul><li>Leertaste Wiedergabe/Pause, Eingabetaste Wiedergabe, Pfeil links/rechts Titel zur&uuml;ck/weiter.
<li>S Stopp, E Auswerfen, L n&auml;chstes Laufwerk, I Titelnamen aus dem Internet (<a href="about:cddb">about:cddb</a>), Esc schlie&szlig;t (die CD spielt weiter).</ul>
<p><b>Beschleuniger:</b> Die Apple High-Speed-SCSI-Karte &uuml;bertr&auml;gt mit DMA. Mit Beschleunigern ohne DMA, etwa dem AppleSqueezer GS bei eingeschalteter Beschleunigung, l&auml;uft die CD-Wiedergabe darum nicht. Abhilfe: den Beschleuniger f&uuml;r die CD abschalten (beim AppleSqueezer der transparente Modus) oder auf der SCSI-Karte DMA abschalten: DIP-Schalter 1 auf offen (nach oben). Das ist auf echter Hardware best&auml;tigt; die Karte ist dann etwas langsamer, f&uuml;r CD-Audio und CD-ROM reicht es. &Auml;ltere TransWarp GS brauchen f&uuml;r DMA den GAL &bdquo;2B&ldquo;. Andere Beschleuniger sind noch nicht getestet. GS/OS95 erkennt AppleSqueezer und ZipGS selbst: Der Systemmonitor zeigt Karte, Tempo und ob DMA m&ouml;glich ist, und die CD-Wiedergabe warnt in der Anzeige (&bdquo;DMA aus: SCSI-Schalter 1 oben&ldquo;), wenn ein Beschleuniger ohne DMA und eine SCSI-Karte zusammen stecken. Eine TransWarp GS erkennt seit 2.2.2 Systemsteuerung &gt; Beschleuniger.</p>
<p><b>Tempo im laufenden Betrieb:</b> Im Systemmonitor stellen die Kn&ouml;pfe &bdquo;-&ldquo; und &bdquo;+&ldquo; (oder die Tasten - und +) das Tempo sofort um: beim AppleSqueezer in den Stufen des Kontrollfelds (GS 3 bis 14 MHz, GS Turbo 2,8 bis 48 MHz), beim ZipGS in Schritten von 6,25 %. T schaltet den IIgs-Takt zwischen schnell und 1 MHz. Beim Verlassen von GS/OS95 kommt das gespeicherte Tempo zur&uuml;ck. Mit dem K&auml;stchen &bdquo;merken&ldquo; stellt GS/OS95 das gew&auml;hlte Tempo bei jedem Start wieder ein (nur f&uuml;r dieselbe Kartenart). Beschleunigung, RAM und XRAM der AppleSqueezer lassen sich nur im Kontrollfeld der Karte und mit Ctrl-Apfel-Reset &auml;ndern; GS/OS95 schreibt nie in ihren Flash.</p>
<p><b>Tempo messen:</b> Im Systemmonitor misst der Knopf &bdquo;Tempo messen&ldquo; (oder die Taste B) eine Sekunde lang, wie schnell der Rechner wirklich rechnet (&bdquo;gemessen 7,9 MHz&ldquo;).</p>
<p><b>Ger&auml;te-Manager</b> (Start &gt; Programme &gt; Systemprogramme): Steckpl&auml;tze mit Kartenart oder &bdquo;interner Anschluss&ldquo;, Beschleuniger mit DMA, alle GS/OS-Ger&auml;te mit Art und Steckplatz, bei SCSI-Ger&auml;ten die Kennung des Laufwerks. Pfeile/Leertaste bl&auml;ttern, R liest neu ein. Ger&auml;te ohne GS/OS-Treiber erscheinen nicht.</p>
<p><b>RAM-Laufwerk der AppleSqueezer:</b> GS/OS95 bringt den RAM-Disk-Treiber der AppleSqueezer in korrigierter Fassung mit (SYSTEM:DRIVERS:ASRAMDISK). Findet GS/OS95 beim Start eine AppleSqueezer GS mit Kern 7 oder neuer, schaltet es den Treiber ein; nach dem n&auml;chsten Neustart erscheint das RAM-Laufwerk (32 MB, beim ersten Mal als :AppleSqueezer formatiert). Ohne Karte bleibt der Treiber aus. Im AppleSqueezer-Kontrollfeld muss die eingebaute RAM eingeschaltet sein. Der Inhalt &uuml;bersteht einen Reset, nicht das Ausschalten.</p>
<p><b>RAM-Laufwerk sichern:</b> Ist an (im Ger&auml;te-Manager schaltet A aus und ein). Beim Herunterfahren sichert GS/OS95 das RAM-Laufwerk, beim n&auml;chsten Start spielt es die Sicherung zur&uuml;ck, wenn das RAM-Laufwerk leer ist (ein unformatiertes wird vorher formatiert). S sichert sofort. Ziel: Gibt es auf der SD-Karte der AppleSqueezer die Datei RAMDISK.PO (am Mac anlegen mit src/tools/mksdimage.py), wird Block f&uuml;r Block dorthin kopiert, bei ProDOS nur die belegten Bl&ouml;cke. Sonst werden die Dateien nach *:RAM.SICHERUNG kopiert, nur Neues und Ge&auml;ndertes; ist zu wenig Platz, wird nicht gesichert. Ein leeres RAM-Laufwerk &uuml;berschreibt nie eine Sicherung. Wer ohne Herunterfahren ausschaltet, verliert die &Auml;nderungen seit der letzten Sicherung.</p>
<p><b>AppleSqueezer:</b> GS/OS95 schaltet die Treiber f&uuml;r RAM-Laufwerk und SD-Karte selbst ein, wenn es die Karte findet (wirksam nach dem Neustart). G im Ger&auml;te-Manager w&auml;hlt 32 MB (ProDOS) oder 224 MB (HFS; nur blockweise auf ein 224-MB-Abbild sicherbar). M misst das Tempo von RAM-Laufwerk und SD-Karte und zeigt, wie lange eine Sicherung dauert. Q schaltet den Schnellstart ein: GS/OS95 legt eine Kopie von sich auf das RAM-Laufwerk, Programme kehren dann schneller zur&uuml;ck.</p>
<p><b>Protokoll:</b> Wichtige Ereignisse (Start, Ende, Datentr&auml;gerwechsel, CDs, Meldungen) stehen in *:SYSTEM:GSOS95.LOG. Endet eine Sitzung ohne Herunterfahren, hei&szlig;t sie beim n&auml;chsten Start GSOS95.ABSTURZ; der Ger&auml;te-Manager weist darauf hin.</p>
<p><b>Suchen:</b> Start &gt; Programme &gt; Systemprogramme &gt; Suchen oder Apfel-F. Teil eines Namens eingeben, Return sucht auf allen Laufwerken (ohne 5,25 Zoll), Esc bricht ab. Beginnt die Eingabe mit #, wird im Inhalt von Text- und Quelltextdateien gesucht. Return auf einem Treffer &ouml;ffnet seinen Ordner.</p>
<p><b>Task-Manager:</b> Ctrl-Apfel-Entf oder Start &gt; Programme &gt; Systemprogramme &gt; Task-Manager. Zeigt die offenen Fenster und den freien Speicher; Return oder Entf schlie&szlig;t das gew&auml;hlte Fenster.</p>
<p><b>Laufwerk sichern:</b> Start &gt; Programme &gt; Systemprogramme &gt; Laufwerk sichern. Laufwerk w&auml;hlen, Pfeil rechts w&auml;hlt das Ziel (Datei *:ABBILDER:NAME.PO oder ein Abbild auf der SD-Karte der AppleSqueezer), Return schreibt das Abbild. Z und dann J spielt ein Abbild zur&uuml;ck (nie auf das Startlaufwerk); danach neu starten.</p>
<p><b>Tempo pro Programm:</b> In der Textdatei *:SYSTEM:GSOS95.TEMPO stehen Zeilen wie <tt>APPLEWORKS.GS=7</tt> (Name des Programms, Tempo in MHz, etwa 2,8 oder 48). Beim Starten eines solchen Programms stellt GS/OS95 die AppleSqueezer auf dieses Tempo; nach der R&uuml;ckkehr gilt wieder das gemerkte Tempo. Zeilen mit ; sind Kommentare.</p>
<p><b>ScanDisk und Defragmentieren:</b> Start &gt; Programme &gt; Systemprogramme. ScanDisk pr&uuml;ft bei ProDOS alle Ordner, Dateien und die Belegungstabelle. Findet es Fehler, behebt R sie: als frei markierte, aber benutzte Bl&ouml;cke werden belegt; teilen sich zwei Dateien einen Block, bekommt eine davon eine Kopie; verlorene Bl&ouml;cke werden freigegeben und falsche Blockzahlen eingetragen, wenn der Datentr&auml;ger sonst heil ist. Ung&uuml;ltige Zeiger bleiben. Defragmentieren pr&uuml;ft zuerst und legt dann zerst&uuml;ckelte Dateien (auch mit Ressourcenzweig) an einem St&uuml;ck in freien Platz und r&uuml;ckt sie nach vorn, so dass der freie Platz hinten zusammenkommt; Ordner bleiben, wo sie sind. Die Datei bleibt dabei immer lesbar. Esc bricht zwischen zwei Dateien ab. Danach neu starten. Vor R und vor dem Defragmentieren fragt GS/OS95, ob erst gesichert werden soll: J &ouml;ffnet Laufwerk sichern, N macht ohne Sicherung weiter.</p>
<p><b>HDMI-Anzeige:</b> Apfel-H auf dem Schreibtisch zeigt am HDMI-Ausgang der AppleSqueezer GS Turbo eine gro&szlig;e Uhr mit Datum, freiem Speicher und Zahl der Fenster, w&auml;hrend der IIgs-Monitor normal weiterl&auml;uft. Ist sie an, &ouml;ffnen sich auch IIgs-Bilder (Typ $C1) auf HDMI. Apfel-H schaltet sie wieder aus.</p>
<p><b>Bildschirmfoto:</b> Apfel-# (Apfel-Umschalt-3) speichert den Schreibtisch als *:FOTO01.BMP, FOTO02.BMP ... mit 256 Farben; am PC zu &ouml;ffnen oder per Doppelklick auf HDMI.</p>
<p><b>Mehrere Dateien packen:</b> Mit Umschalt-/Apfel-Klick oder Strg+A mehrere Eintr&auml;ge w&auml;hlen, dann Datei &gt; Komprimieren (ShrinkIt): alles kommt in ein Archiv.</p>
<p><b>Eigenschaften:</b> Die Karte Details zeigt Dateityp, Hilfstyp, Speicherart, Datenzweig und Ressourcenzweig, belegte Bl&ouml;cke, Fragmente (wie zerst&uuml;ckelt die Datei auf dem Datentr&auml;ger liegt) und die Zugriffsrechte.</p>
<p><b>W&ouml;chentliche Sicherung:</b> In Laufwerk sichern schaltet A f&uuml;r das gew&auml;hlte Laufwerk und Ziel eine automatische Sicherung ein: beim Start sichert GS/OS95 das Laufwerk, wenn die letzte Sicherung eine Woche her ist. Noch einmal A schaltet sie aus.</p>
<p><b>Bilder auf HDMI (Versuch):</b> Mit einer AppleSqueezer GS Turbo ab Kern 27 zeigt ein Doppelklick auf eine .BMP-Datei (256 Farben, 320 Punkte breit, 200 Zeilen, unkomprimiert) das Bild in voller Farbe am HDMI-Ausgang der Karte. Der Monitor des IIgs zeigt weiter den Schreibtisch. Pfeil rechts oder Leertaste zeigt das n&auml;chste Bild im Ordner, Pfeil links das vorige, jede andere Taste schaltet zur&uuml;ck. Beispielbilder liegen im Ordner HDMI.BILDER.</p>
<p><b>Gemeinsame Zwischenablage:</b> In der Netzwerkumgebung einen Rechner w&auml;hlen und &bdquo;Ablage&ldquo; klicken: der Text der Ablage (im Editor kopiert, bis 200 Zeichen) geht an den anderen IIgs und liegt dort sofort in dessen Ablage.</p>
<p><b>Extras</b> (Start &gt; Programme &gt; Extras, neu in 2.1.84):</p>
<ul><li><b>Selbsttest:</b> Bericht &uuml;ber Build, Speicher, Beschleuniger, Steckpl&auml;tze und Ger&auml;te (auch ob die CD als CD-ROM erkannt wird). M misst RAM-Laufwerk und SD-Karte, S speichert als *:GSOS95.TEST.
<li><b>Protokoll-Betrachter:</b> zeigt *:SYSTEM:GSOS95.LOG (Taste 1) oder GSOS95.ABSTURZ (Taste 2). K schreibt beides zusammen mit dem Selbsttest als *:FEHLERBERICHT.TXT.
<li><b>Musik:</b> spielt 4-Kanal-MOD-Dateien (M.K.) &uuml;ber den Ensoniq-Klangchip. Links eine Dateiliste: Ordner in [ ], [..] geht h&ouml;her, ganz oben alle Datentr&auml;ger; Klick w&auml;hlt, zweiter Klick oder Return &ouml;ffnet/spielt. Rechts Pegel je Kanal, Position und Lautst&auml;rke. Kn&ouml;pfe Spielen, Stopp, Weiter, Modus (Einzeln/Alle/Zufall), - und +. Tasten: Leertaste Stopp, N weiter, M Modus, -/+ Lautst&auml;rke, Entf eine Stufe h&ouml;her. Alle ProTracker-Effekte, Feinstimmung, Stereo, 4/6/8 Kan&auml;le und alte 15-Instrumente-Module; zu gro&szlig;e Module werden beim Laden verkleinert. P zeigt die Noten wie ein Tracker. Solange Musik spielt, steht unten rechts eine Note; Klick &ouml;ffnet die Musik.
<li><b>Lupe:</b> vergr&ouml;&szlig;ert die Umgebung des Mauszeigers vierfach im Lupenfenster; - schaltet auf zweifach, + wieder auf vierfach.
<li><b>Zeichentabelle:</b> alle Zeichen der Schrift. Pfeile und Return oder Klick sammeln Zeichen, Entf l&ouml;scht, Apfel-C oder &bdquo;Kopieren&ldquo; legt sie in die Ablage (zum Einf&uuml;gen im Editor).
<li><b>Designs:</b> links die Farbschemata, rechts die Hintergrundbilder (IIgs-Bilder, Typ $C1, im Ordner *:HINTERGRUND, bis 11) mit Vorschau. Klick w&auml;hlt sofort; mit der Tastatur wechselt Tab (oder Pfeil links/rechts) die Liste, Pfeil hoch/runter w&auml;hlt. &bdquo;(kein Bild)&ldquo; schaltet das Bild ab.</ul><p><b>Startpr&uuml;fung (2.1.85):</b> wurde GS/OS95 nicht &uuml;ber Beenden verlassen (z. B. ausgeschaltet), fragt es beim n&auml;chsten Start: S ScanDisk, W letzte funktionierende Einstellungen (vom letzten richtigen Beenden), A nicht mehr fragen, Esc weiter.</p><p><b>Editor:</b> Apfel-L geht zu einer Zeilennummer.</p><p><b>Explorer:</b> Ansicht &gt; Zwei Fenster legt zwei Explorer-Fenster untereinander (zum Kopieren per Ziehen).</p><p><b>Uhr:</b> Klick auf die Uhr, K&auml;stchen &bdquo;Uhr per Netz&ldquo; (oder N): die Uhr wird bei jedem Start &uuml;ber das Netz gestellt.</p><p><b>Startmen&uuml;:</b> Programme ist geteilt in Werkzeuge (Rechner, CD, Paint, Editor, Notizzettel, Termine) und Systemprogramme (MS-DOS, ProDOS, Systemmonitor, Laufwerke, ScanDisk, Defragmentierung, Ger&auml;te-Manager, Suchen, Laufwerk sichern, Task-Manager).</p>
<p><b>R&uuml;ckg&auml;ngig im Explorer:</b> Strg-Z nimmt das letzte Umbenennen, Verschieben (auf demselben Laufwerk) oder Verschieben in den Papierkorb zur&uuml;ck, auch wenn mehrere Dateien auf einmal bewegt wurden. Kopieren und L&ouml;schen lassen sich nicht zur&uuml;cknehmen.</p>
<p><b>HDMI: Sterne und Musik:</b> Das zweite Apfel-H schaltet die HDMI-Anzeige von der Uhr auf einen Sternenflug um (Bildschirmschoner), das dritte schaltet sie aus. L&auml;uft Musik, zeigt HDMI vier Pegels&auml;ulen in Regenbogenfarben, eine je Kanal.</p>
<p><b>Update:</b> Auf dem Mac im Ordner gsos95 <code>python3 src/tools/updateserver.py</code> starten. In der Netzwerkumgebung erscheint dann &bdquo;Update-Server&ldquo;; dessen Ordner zeigt &bdquo;Neuer Build verf&uuml;gbar&ldquo; und den Knopf Update (oder Taste U). GS/OS95 l&auml;dt das Programm, legt das alte als SYSTEM:GSOS95.ALT ab und setzt das neue ein; danach neu starten.</p>
"""
KEYS_EN = """<title>Keyboard shortcuts</title>
<h1>GS/OS95 - Keyboard shortcuts</h1>
<h2>Desktop and windows</h2>
<ul>
<li>Tab: open the Start menu, choose with the arrow keys and Return, Esc closes it.
<li>Apple-Tab: bring the next window to the front.
<li>Esc: close the front window.
<li>Shut Down dialog: H shut down, N restart, F switch to the GS/OS Finder.
</ul>
<h2>Explorer</h2>
<ul>
<li>Arrow keys: move the selection. Return or Apple-Down: open.
<li>Delete or Apple-Up: go up one level; the folder you came from stays selected.
<li>Ctrl-N new folder, Ctrl-E rename, Ctrl-D delete, Ctrl-P properties.
<li>Ctrl-X cut, Ctrl-C copy, Ctrl-V paste, Ctrl-A select all.
<li>Ctrl-R refresh, Ctrl-L eject disk, Ctrl-Z undo (rename, move).
<li>Shift- or Apple-click: select several items.
<li>Option while choosing &quot;Empty Recycle Bin&quot;: empty without asking. Esc or Apple-period cancels.
<li>Drag items onto the System folder: control panels, desk accessories, fonts, drivers, tools and extensions are sorted into the matching subfolders if you agree.
<li>Double-click a sound file to play it (8-bit AIFF or raw samples).
</ul>
<h2>Text fields</h2>
<ul>
<li>Left/right arrow: cursor. Option-arrow: word by word. Apple-arrow or Ctrl-A/Ctrl-E: start/end.
<li>Delete removes the character before the cursor, Ctrl-D (in forms) the one after it.
</ul>
<h2>Internet</h2>
<ul>
<li>Arrow keys and space scroll, left arrow goes back.
<li>Ctrl-R reload, Ctrl-D bookmark, Ctrl-B bookmarks, Ctrl-S save, Ctrl-P picture to Paint, Ctrl-F find, Ctrl-G find next.
<li>Esc closes the window; while loading, Esc cancels.
<li>Terminal: Apple-F colour/gray, Apple-Esc or Ctrl-] quits.
<li>Files in the terminal: ZMODEM downloads start by themselves; Apple-D receives with XMODEM/YMODEM, Apple-U sends with XMODEM. Everything goes to *:Downloads.
<li><a href="about:archiv">Software Archive</a> (Asimov; other mirror: about:archiv=address) &middot; <a href="about:rss">News</a> (RSS/Atom feeds are shown as a page)
<li><a href="about:net">Network status</a> &middot; <a href="about:update">Check for updates</a>
</ul>
<h2>Minesweeper</h2>
<ul><li>Option-click places a flag.</ul>
<h2>Calculator</h2>
<ul><li>Digits, comma/period, + - * / (also :), Return or = calculates, % percent, Delete removes the last digit.
<li>W square root, Q square, R 1/x, ! factorial, P pi, N sign. Esc clears, Esc twice closes.</ul>
<h2>Solitaire</h2>
<ul><li>Drag cards with the mouse, double-click sends a card to a foundation, click the stock to draw.
<li>N new game, U or Ctrl-Z undo, D draw one/three, A move everything possible to the foundations, space draws, Esc closes.</ul>
<h2>CD Player</h2>
<ul><li>Space play/pause, Return play, left/right arrow previous/next track.
<li>S stop, E eject, L next drive, I track names from the Internet (<a href="about:cddb">about:cddb</a>), Esc closes (the CD keeps playing).</ul>
<p><b>Accelerators:</b> Apple's High-Speed SCSI card transfers by DMA. With accelerators that do not support DMA, such as the AppleSqueezer GS with acceleration on, the CD Player therefore does not work. Workaround: switch the accelerator off for the CD (on the AppleSqueezer, transparent mode) or turn DMA off on the SCSI card: DIP switch 1 open (up). This is confirmed on real hardware; the card is a little slower then, which is fine for CD audio and CD-ROM. Older TransWarp GS cards need the "2B" GAL for DMA. Other accelerators have not been tested yet. GS/OS95 detects the AppleSqueezer and ZipGS itself: the System Monitor shows the card, its speed and whether DMA is possible, and the CD Player warns in its display ("Turn off DMA: SCSI switch 1 up") when an accelerator without DMA and a SCSI card are installed together. Since 2.2.2 Control Panel &gt; Accelerator also detects a TransWarp GS.</p>
<p><b>Speed while running:</b> In the System Monitor the "-" and "+" buttons (or the - and + keys) change the speed at once: on the AppleSqueezer in the steps of its control panel (GS 3 to 14 MHz, GS Turbo 2.8 to 48 MHz), on the ZipGS in 6.25 % steps. T switches the IIgs clock between fast and 1 MHz. When you leave GS/OS95 the stored speed comes back. With the "keep" box ticked GS/OS95 sets the chosen speed again every time it starts (only for the same kind of card). The AppleSqueezer's acceleration, RAM and XRAM can only be changed in the card's control panel followed by Ctrl-Apple-Reset; GS/OS95 never writes its flash.</p>
<p><b>Measure speed:</b> In the System Monitor, the "Measure" button (or key B) measures for one second how fast the computer really runs ("measured 7.9 MHz").</p>
<p><b>Device Manager</b> (Start &gt; Programs &gt; System Tools): slots with the kind of card or "internal port", the accelerator with DMA, all GS/OS devices with type and slot, and the drive's identification for SCSI devices. Arrows/Space scroll, R rescans. Devices without a GS/OS driver do not appear.</p>
<p><b>AppleSqueezer RAM disk:</b> GS/OS95 comes with a fixed version of the AppleSqueezer RAM disk driver (SYSTEM:DRIVERS:ASRAMDISK). When GS/OS95 finds an AppleSqueezer GS with core 7 or newer at start-up, it switches the driver on; the RAM disk (32 MB, formatted as :AppleSqueezer the first time) appears after the next restart. Without the card the driver stays off. Built-in RAM must be on in the AppleSqueezer control panel. The contents survive a reset, not switching off.</p>
<p><b>Back up the RAM disk:</b> On by default (key A in the Device Manager turns it off and on). When shutting down GS/OS95 backs up the RAM disk; at the next start it restores the backup if the RAM disk is empty (an unformatted one is formatted first). Key S backs up at once. Target: if the AppleSqueezer SD card holds the file RAMDISK.PO (create it on the Mac with src/tools/mksdimage.py), the RAM disk is copied there block by block, for ProDOS only the blocks in use. Otherwise the files go to *:RAM.SICHERUNG, only new and changed ones; without enough room nothing is backed up. An empty RAM disk never overwrites a backup. Switching off without shutting down loses the changes since the last backup.</p>
<p><b>AppleSqueezer:</b> GS/OS95 switches on the drivers for the RAM disk and the SD card itself when it finds the card (they work after a restart). Key G in the Device Manager chooses 32 MB (ProDOS) or 224 MB (HFS; can only be backed up block by block to a 224 MB image). Key M measures the RAM disk and SD card speed and shows how long a backup takes. Key Q turns on fast start: GS/OS95 keeps a copy of itself on the RAM disk, so programs return faster.</p>
<p><b>Log:</b> Important events (start, end, disk changes, CDs, messages) go to *:SYSTEM:GSOS95.LOG. If a session ends without shutting down, it is renamed GSOS95.ABSTURZ at the next start and the Device Manager points to it.</p>
<p><b>Find:</b> Start &gt; Programs &gt; System Tools &gt; Find, or Apple-F. Type part of a name, Return searches all drives (not 5.25 inch), Esc stops. Input starting with # searches the contents of text and source files. Return on a hit opens its folder.</p>
<p><b>Task Manager:</b> Ctrl-Apple-Delete or Start &gt; Programs &gt; System Tools &gt; Task Manager. Shows the open windows and free memory; Return or Delete closes the selected window.</p>
<p><b>Back up a drive:</b> Start &gt; Programs &gt; System Tools &gt; Back up drive. Choose a drive, Right arrow picks the target (file *:ABBILDER:NAME.PO or an image on the AppleSqueezer SD card), Return writes the image. Z then Y restores an image (never onto the startup drive); restart afterwards.</p>
<p><b>Speed per program:</b> The text file *:SYSTEM:GSOS95.TEMPO holds lines like <tt>APPLEWORKS.GS=7</tt> (program name, speed in MHz, such as 2.8 or 48). When such a program starts, GS/OS95 sets the AppleSqueezer to that speed; after returning the stored speed applies again. Lines starting with ; are comments.</p>
<p><b>ScanDisk and Disk Defragmenter:</b> Start &gt; Programs &gt; System Tools. On ProDOS volumes ScanDisk checks all folders, files and the volume bitmap. If it finds errors, R repairs them: blocks in use but marked free are marked used; when two files share a block, one of them gets a copy; lost blocks are freed and wrong block counts corrected when the volume is otherwise intact. Invalid pointers are left alone. The defragmenter checks first, then moves fragmented files (resource forks too) into one piece of free space and towards the front so that free space gathers at the end; folders stay where they are. The file stays readable at every moment. Esc stops between two files. Restart afterwards. Before R and before defragmenting GS/OS95 asks whether to back up first: Y opens Back up drive, N carries on without a backup.</p>
<p><b>HDMI display:</b> Apple-H on the desktop shows a large clock with date, free memory and window count on the AppleSqueezer GS Turbo HDMI output while the IIgs monitor carries on as usual. While it is on, IIgs pictures (type $C1) open on HDMI too. Apple-H turns it off again.</p>
<p><b>Screenshot:</b> Apple-# (Apple-Shift-3) saves the desktop as *:FOTO01.BMP, FOTO02.BMP ... with 256 colours; open it on a PC or double-click it for HDMI.</p>
<p><b>Packing several files:</b> select several entries with Shift/Apple-click or Ctrl+A, then File &gt; Compress (ShrinkIt): everything goes into one archive.</p>
<p><b>Properties:</b> the Details tab shows file type, aux type, storage type, data and resource fork, blocks used, fragments (how scattered the file is on the disk) and access rights.</p>
<p><b>Weekly backup:</b> in Back up drive, A turns on an automatic backup for the selected drive and target: at startup GS/OS95 backs up the drive when the last backup is a week old. A again turns it off.</p>
<p><b>Pictures on HDMI (experimental):</b> With an AppleSqueezer GS Turbo from core 27, double-clicking a .BMP file (256 colours, 320 pixels wide, 200 lines, uncompressed) shows the picture in full colour on the card's HDMI output. The IIgs monitor keeps showing the desktop. Right arrow or Space shows the next picture in the folder, Left arrow the previous one, any other key switches back. Sample pictures are in the HDMI.BILDER folder.</p>
<p><b>Shared clipboard:</b> In Network Neighborhood pick a computer and click "Clipbrd": the clipboard text (copied in the Editor, up to 200 characters) goes to the other IIgs and is in its clipboard at once.</p>
<p><b>Extras</b> (Start &gt; Programs &gt; Extras, new in 2.1.84):</p>
<ul><li><b>Self test:</b> report on build, memory, accelerator, slots and devices (including whether the CD is seen as CD-ROM). M measures RAM disk and SD card, S saves it as *:GSOS95.TEST.
<li><b>Log viewer:</b> shows *:SYSTEM:GSOS95.LOG (key 1) or GSOS95.ABSTURZ (key 2). K writes both together with the self test as *:FEHLERBERICHT.TXT.
<li><b>Music:</b> plays 4-channel MOD files (M.K.) on the Ensoniq sound chip. On the left a file list: folders in [ ], [..] goes up, at the top all drives; click selects, a second click or Return opens/plays. On the right a level per channel, position and volume. Buttons Play, Stop, Next, Mode (Single/All/Shuffle), - and +. Keys: Space stop, N next, M mode, -/+ volume, Delete one level up. All ProTracker effects, finetune, stereo, 4/6/8 channels and old 15-instrument modules; modules that are too big are reduced when loading. P shows the notes like a tracker. While music plays, a note sits at the bottom right; click it to open Music.
<li><b>Magnifier:</b> shows the area around the mouse pointer four times larger in its window; - switches to 2x, + back to 4x.
<li><b>Character map:</b> all characters of the font. Arrows and Return or a click collect characters, Delete removes, Apple-C or "Copy" puts them on the clipboard (to paste in the Editor).
<li><b>Themes:</b> colour schemes on the left, wallpapers on the right (IIgs pictures, type $C1, in the folder *:HINTERGRUND, up to 11) with a preview. A click applies at once; on the keyboard Tab (or Left/Right) switches the list, Up/Down chooses. "(none)" turns the picture off.</ul><p><b>Startup check (2.1.85):</b> if GS/OS95 was not left via Shut Down (e.g. switched off), the next start asks: S ScanDisk, W last known good settings (from the last proper shutdown), A do not ask again, Esc continue.</p><p><b>Editor:</b> Apple-L goes to a line number.</p><p><b>Explorer:</b> View &gt; Two windows puts two Explorer windows one above the other (to copy by dragging).</p><p><b>Clock:</b> click the clock, tick "Net clock" (or N): the clock is set over the network at every start.</p><p><b>Start menu:</b> Programs is split into Tools (Calculator, CD, Paint, Editor, Sticky note, Appointments) and System Tools (MS-DOS, ProDOS, System Monitor, Drives, ScanDisk, Defragmenter, Device Manager, Find, Back up drive, Task Manager).</p>
<p><b>Undo in Explorer:</b> Ctrl-Z undoes the last rename, move (on the same drive) or move to the Recycle Bin, even when several files were moved at once. Copying and deleting cannot be undone.</p>
<p><b>HDMI: stars and music:</b> a second Apple-H switches the HDMI display from the clock to a star field (screen saver), a third turns it off. While music plays, HDMI shows four level bars in rainbow colours, one per channel.</p>
<p><b>Update:</b> On the Mac, run <code>python3 src/tools/updateserver.py</code> in the gsos95 folder. Network Neighborhood then shows "Update-Server"; its folder says "New build available" and offers the Update button (or key U). GS/OS95 downloads the program, keeps the old one as SYSTEM:GSOS95.ALT and puts the new one in place; restart afterwards.</p>
"""
kl = ['; erzeugt von mkwebstr.py: about:keys']
for lab, txt in (('w_keys', KEYS_DE), ('w_keys_en', KEYS_EN)):
    b = txt.encode('latin-1')
    assert 0 not in b
    kl.append(lab + ':')
    for i in range(0, len(b), 24):
        kl.append('  .byte ' + ','.join('$%02X' % x for x in b[i:i + 24]))
    kl.append('  .byte 0')
open('keyhtml.inc', 'w').write('\n'.join(kl) + '\n')
print('keyhtml.inc', len(KEYS_DE) + len(KEYS_EN))

# ---------------- dosstr.inc: Texte der MS-DOS-Eingabeaufforderung (XCODE3, Zeichensatz CP437) ----------------
DOS = [
 ('BANNER', '\r\nGS/OS95 MS-DOS-Eingabeaufforderung\r\n(C) GS/OS95-Projekt 1995-2026. HELP zeigt die Befehle.\r\n\r\n',
            '\r\nGS/OS95 MS-DOS Prompt\r\n(C) GS/OS95 project 1995-2026. HELP lists the commands.\r\n\r\n'),
 ('VER',    '\r\nGS/OS95 [Version %s]\r\n' % VERNAME[1:], '\r\nGS/OS95 [Version %s]\r\n' % VERNAME[1:]),
 ('BAD',    'Befehl oder Dateiname nicht gefunden.\r\n', 'Bad command or file name\r\n'),
 ('BADDIR', 'Ungültiges Verzeichnis\r\n', 'Invalid directory\r\n'),
 ('NOFILE', 'Datei nicht gefunden\r\n', 'File not found\r\n'),
 ('NEEDP',  'Erforderlicher Parameter fehlt\r\n', 'Required parameter missing\r\n'),
 ('DENY',   'Zugriff verweigert - hier werden keine Dateien verändert.\r\n', 'Access denied - this prompt never changes files.\r\n'),
 ('DRV',    'Nicht bereit beim Lesen von Laufwerk ', 'Not ready reading drive '),
 ('WIN',    'GS/OS95 läuft bereits.\r\n', 'GS/OS95 is already running.\r\n'),
 ('FMT',    'Lieber nicht - Ihre Daten bleiben, wo sie sind.\r\n', 'Better not - your data stays where it is.\r\n'),
 ('MORE',   '-- Fortsetzung (Esc = Abbruch) --', '-- More (Esc = stop) --'),
 ('VOL',    ' Datenträger in Laufwerk C: ist ', ' Volume in drive C is '),
 ('DIROF',  ' Verzeichnis von C:', ' Directory of C:'),
 ('DIRTAG', '<DIR>        ', '<DIR>        '),
 ('FILES',  ' Datei(en)', ' file(s)'),
 ('BYTES',  ' Bytes', ' bytes'),
 ('DIRS',   ' Verzeichnis(se)', ' dir(s)'),
 ('DATE',   'Aktuelles Datum: ', 'Current date is '),
 ('TIME',   'Aktuelle Uhrzeit: ', 'Current time is '),
 ('MEM1',   ' Bytes konventioneller Speicher (wie immer)\r\n', ' bytes conventional memory (as always)\r\n'),
 ('MEM2',   ' Bytes frei\r\n', ' bytes free\r\n'),
 ('WDAY',   'SoMoDiMiDoFrSa', 'SuMoTuWeThFrSa'),
 ('HELP1',  'CD      Verzeichnis wechseln (CD .. / CD \\)\r\nCLS     Bildschirm löschen\r\nCOLOR   Farben, z.B. COLOR 1E\r\nDATE    Datum anzeigen\r\nDIR     Dateien auflisten\r\nECHO    Text ausgeben\r\nEXIT    Eingabeaufforderung beenden\r\n',
            'CD      change directory (CD .. / CD \\)\r\nCLS     clear the screen\r\nCOLOR   colours, e.g. COLOR 1E\r\nDATE    show the date\r\nDIR     list files\r\nECHO    print text\r\nEXIT    quit the prompt\r\n'),
 ('HELP2',  'MEM     freien Speicher anzeigen\r\nTIME    Uhrzeit anzeigen\r\nTYPE    Textdatei anzeigen\r\nVER     Version anzeigen\r\n',
            'MEM     show free memory\r\nTIME    show the time\r\nTYPE    show a text file\r\nVER     show the version\r\n'),
 ('HELP3',  'IPCONFIG  Netzwerkkarte und Adressen\r\nPING      Rechner erreichbar? (TCP-Port 80)\r\nNSLOOKUP  Adresse eines Namens\r\nFINGER    benutzer@rechner abfragen\r\n',
            'IPCONFIG  network card and addresses\r\nPING      is a host reachable? (TCP port 80)\r\nNSLOOKUP  address of a name\r\nFINGER    query user@host\r\n'),
 ('HELP4',  'WHOIS     wem gehört eine Domain?\r\nDICT      Wort im Wörterbuch (dict.org)\r\n',
            'WHOIS     who owns a domain?\r\nDICT      look up a word (dict.org)\r\n'),
 ('HELP5',  'CURL      Webseite als Text\r\nWETTER    Wetterbericht, z.B. WETTER Berlin\r\nWIKI      Wikipedia-Artikel, z.B. WIKI Apple IIgs\r\nNEWS      Schlagzeilen (NEWS BBC, HEISE, adresse)\r\n',
            'CURL      web page as text\r\nWEATHER   weather report, e.g. WEATHER London\r\nWIKI      Wikipedia article, e.g. WIKI Apple IIgs\r\nNEWS      headlines (NEWS BBC, HEISE, address)\r\n'),
 ('HELP6',  'TELNET    rechner [port] im Terminal\r\nFTP       rechner[/pfad] im Browser\r\nTIME /SYNC  Uhr über das Netz stellen\r\nPfeil hoch holt den letzten Befehl zurück. Mehr: HELP NET\r\n',
            'TELNET    host [port] in the terminal\r\nFTP       host[/path] in the browser\r\nTIME /SYNC  set the clock from the network\r\nUp arrow recalls the last command. More: HELP NET\r\n'),
 ('SYNC',   'Uhr gestellt.\r\n', 'Clock set.\r\n'),
 ('NOTLS',  'https braucht eine Karte mit TLS (CoGS, FujiNet).\r\n', 'https needs a card with TLS (CoGS, FujiNet).\r\n'),
 ('REDIR',  'Weitergeleitet nach:', 'Redirected to:'),
 ('NONET',  'Keine Netzwerkkarte gefunden.\r\n', 'No network card found.\r\n'),
 ('NOMAT',  'Kein Eintrag gefunden.\r\n', 'No match found.\r\n'),
 ('NDNS',   'Rechner nicht gefunden.\r\n', 'Host not found.\r\n'),
 ('NCONN',  'Verbindung abgelehnt.\r\n', 'Connection refused.\r\n'),
 ('NTIME',  'Zeitüberschreitung.\r\n', 'Request timed out.\r\n'),
 ('NABRT',  'Abgebrochen.\r\n', 'Cancelled.\r\n'),
 ('NOTH',   'Netzwerkfehler ', 'Network error '),
 ('PING1',  'Ping wird ausgeführt für ', 'Pinging '),
 ('PING2',  ' (TCP-Port 80):\r\n\r\n', ' (TCP port 80):\r\n\r\n'),
 ('PREP',   'Antwort von ', 'Reply from '),
 ('PTIM',   ': Zeit=', ': time='),
 ('PMS',    'ms\r\n', 'ms\r\n'),
 ('NSL1',   'Name:     ', 'Name:     '),
 ('NSL2',   'Adresse:  ', 'Address:  '),
 ('NSLC',   'Die Karte löst Namen selbst auf - keine Adresse abrufbar.\r\n', 'The card resolves names itself - no address available.\r\n'),
 ('IPC0',   '\r\nGS/OS95-IP-Konfiguration\r\n\r\n', '\r\nGS/OS95 IP Configuration\r\n\r\n'),
 ('IPC1',   '   Netzwerkkarte . . . : ', '   Network card. . . . : '),
 ('IPC2',   '   IP-Adresse. . . . . : ', '   IP Address. . . . . : '),
 ('IPC3',   '   Subnetzmaske. . . . : ', '   Subnet Mask . . . . : '),
 ('IPC4',   '   Standardgateway . . : ', '   Default Gateway . . : '),
 ('IPC5',   '   DNS-Server. . . . . : ', '   DNS Server. . . . . : '),
 ('IPC6',   '   DHCP. . . . . . . . : ', '   DHCP. . . . . . . . : '),
 ('IPC7',   '   Physische Adresse . : ', '   Physical Address. . : '),
 ('IPCK',   '(von der Karte verwaltet)', '(managed by the card)'),
 ('JA',     'Ja\r\n', 'Yes\r\n'),
 ('NEIN',   'Nein\r\n', 'No\r\n'),
 ('PBAN',   '\r\nGS/OS95 ProDOS-Eingabe\r\nCAT, PREFIX, -PROGRAMM, BYE. HELP zeigt mehr.\r\n\r\n',
            '\r\nGS/OS95 ProDOS prompt\r\nCAT, PREFIX, -PROGRAM, BYE. HELP shows more.\r\n\r\n'),
 ('PSYN',   '\r\n?SYNTAX ERROR\r\n', '\r\n?SYNTAX ERROR\r\n'),
 ('PPATH',  '\r\nPATH NOT FOUND\r\n', '\r\nPATH NOT FOUND\r\n'),
 ('PTYPE',  '\r\nFILE TYPE MISMATCH\r\n', '\r\nFILE TYPE MISMATCH\r\n'),
 ('PHDR',   '\r\n NAME            TYPE  BLOCKS  MODIFIED\r\n\r\n', '\r\n NAME            TYPE  BLOCKS  MODIFIED\r\n\r\n'),
 ('PFREE',  '\r\nBLOCKS FREE:', '\r\nBLOCKS FREE:'),
 ('PUSED',  '   BLOCKS USED:', '   BLOCKS USED:'),
 ('PTOT',   '   TOTAL BLOCKS:', '   TOTAL BLOCKS:'),
 ('PHELP',  'CAT, CATALOG  Verzeichnis zeigen\r\nPREFIX [/VOL/ORDNER]  Präfix zeigen/setzen\r\n-NAME   Programm (SYS, S16) starten\r\nBYE     ProDOS-Eingabe beenden\r\nMSDOS   zur MS-DOS-Eingabeaufforderung\r\n',
            'CAT, CATALOG  list the directory\r\nPREFIX [/VOL/DIR]  show/set the prefix\r\n-NAME   run a program (SYS, S16)\r\nBYE     quit the ProDOS prompt\r\nMSDOS   switch to the MS-DOS prompt\r\n'),
 ('PTYPS',  'BADBINDIRTXTBASVARSYSS16EXEPICPNTSRCNDACDATOLFNTINTCMDAWPADBASPPAS',
            'BADBINDIRTXTBASVARSYSS16EXEPICPNTSRCNDACDATOLFNTINTCMDAWPADBASPPAS'),
 ('PMON',   'JANFEBMARAPRMAYJUNJULAUGSEPOCTNOVDEC', 'JANFEBMARAPRMAYJUNJULAUGSEPOCTNOVDEC'),
 ('CARDS',  '?|Uthernet II|CoGS|FujiNet|Marinetti|WLAN-Modem', '?|Uthernet II|CoGS|FujiNet|Marinetti|WiFi modem'),
]
X2N = ()                                  # (frueher: lange Texte in XCODE2)
DOS = [d for d in DOS if d[0] not in X2N] + [d for d in DOS if d[0] in X2N]
dl = ['DS_X2 = %d' % (len(DOS) - len(X2N))]
d2 = []
pg = []
for i, (k, de, en) in enumerate(DOS):
    dl.append('DS_%s = %d' % (k, i))
for k, de, en in DOS:
    for suf, t in (('de', de), ('en', en)):
        b = t.encode('cp437')
        assert len(b) < 256, k
        (d2 if k in X2N else dl).append('ds_%s_%s: .byte %d%s' % (k.lower(), suf, len(b), ''.join(',$%02X' % x for x in b)))
dl.append('ds_de: .addr ' + ', '.join('ds_%s_de' % k.lower() for k, _, _ in DOS))
dl.append('ds_en: .addr ' + ', '.join('ds_%s_en' % k.lower() for k, _, _ in DOS))
for lab, t in (('dos_pg', '<title>MS-DOS-Eingabeaufforderung</title><h1>MS-DOS-Eingabeaufforderung</h1><p>Die Eingabeaufforderung wurde beendet. <a href="about:msdos">Neu starten</a></p>'),
               ('dos_pg_en', '<title>MS-DOS Prompt</title><h1>MS-DOS Prompt</h1><p>The prompt has ended. <a href="about:msdos">Start again</a></p>')):
    pg.append('%s: .byte %s,0' % (lab, ','.join('$%02X' % x for x in t.encode('latin-1'))))
open('dosstr.inc', 'w').write('\n'.join(dl) + '\n')
open('dospg.inc', 'w').write('\n'.join(pg) + '\n')
open('dosstr2.inc', 'w').write('\n'.join(d2) + '\n')
print('dosstr.inc', sum(len(d) + len(e) for _, d, e in DOS))

# ---------------- doscstr.inc: the CoGS card's network tools in the MS-DOS prompt (doscogs.inc, bank X11) ----------------
# CS_ numbers start at $100: c_msg prints those from its own bank and hands the rest to d_msg
CDOS = [
 ('HELP',   'TRACERT   Weg zu einem Rechner (-h Abschnitte)\r\nPORTCHK   TCP-Port offen? PORTCHK rechner port\r\nMYIP      öffentliche Adresse dieses Netzes\r\nNETTEST   DNS, TCP und TLS prüfen\r\nMit CoGS-Karte: PING -t, PING -n anzahl, IPCONFIG /ALL\r\n',
            'TRACERT   route to a host (-h hops)\r\nPORTCHK   is a TCP port open? PORTCHK host port\r\nMYIP      public address of this network\r\nNETTEST   check DNS, TCP and TLS\r\nWith a CoGS card: PING -t, PING -n count, IPCONFIG /ALL\r\n'),
 ('NLINK',  'Die Karte hat keine Netzwerkverbindung.\r\n', 'The card is not on a network.\r\n'),
 ('NTLS',   'TLS-Handshake fehlgeschlagen.\r\n', 'TLS handshake failed.\r\n'),
 ('NCERT',  'Zertifikat ungültig.\r\n', 'Certificate not valid.\r\n'),
 ('NEEDCG', 'Dieser Befehl braucht die CoGS-Karte.\r\n', 'This command needs the CoGS card.\r\n'),
 ('OLDFW',  'Die Firmware der Karte kennt diesen Befehl nicht.\r\n', "The card's firmware does not have this command.\r\n"),
 ('PMSTCP', 'ms (TCP-Port 80)\r\n', 'ms (TCP port 80)\r\n'),
 ('PST1',   '\r\nPing-Statistik für ', '\r\nPing statistics for '),
 ('PST2',   ':\r\n    Pakete: Gesendet = ', ':\r\n    Packets: Sent = '),
 ('PST3',   ', Empfangen = ', ', Received = '),
 ('PST4',   ', Verloren = ', ', Lost = '),
 ('PST5',   '% Verlust),\r\n', '% loss),\r\n'),
 ('PST6',   'Ca. Zeitangaben in Millisek.:\r\n    Minimum = ', 'Approximate round trip times in milli-seconds:\r\n    Minimum = '),
 ('PST7',   'ms, Maximum = ', 'ms, Maximum = '),
 ('PST8',   'ms, Mittelwert = ', 'ms, Average = '),
 ('TRC1',   'Routenverfolgung zu ', 'Tracing route to '),
 ('TRC2',   '\r\nüber maximal ', '\r\nover a maximum of '),
 ('TRC3',   ' Abschnitte:\r\n\r\n', ' hops:\r\n\r\n'),
 ('TRC4',   '     *     Zeitüberschreitung der Anforderung.\r\n', '     *     Request timed out.\r\n'),
 ('TRC5',   '\r\nAblaufverfolgung beendet.\r\n', '\r\nTrace complete.\r\n'),
 ('TRCMS',  ' ms  ', ' ms  '),
 ('NSLS',   'Server:   ', 'Server:   '),
 ('PORT',   'Port ', 'Port '),
 ('PC1',    ' auf ', ' at '),
 ('PC2',    ' ist offen (', ' is open ('),
 ('PC3',    ' ms)\r\n', ' ms)\r\n'),
 ('PC4',    ' ist geschlossen (Verbindung abgelehnt).\r\n', ' is closed (connection refused).\r\n'),
 ('PC5',    ' antwortet nicht (gefiltert oder Zeitüberschreitung).\r\n', ' did not answer (filtered or timed out).\r\n'),
 ('MIP1',   '   Adresse im LAN. . . : ', '   LAN Address . . . . : '),
 ('MIP2',   '   Öffentliche Adresse : ', '   Public Address. . . : '),
 ('MIPF',   '(nicht ermittelt)\r\n', '(lookup failed)\r\n'),
 ('NT0',    '\r\nVerbindungstest mit example.com\r\n\r\n', '\r\nConnection test with example.com\r\n\r\n'),
 ('NT1',    '   DNS . . . . . . . . : ', '   DNS . . . . . . . . : '),
 ('NT2',    '   TCP, Port 80. . . . : ', '   TCP, port 80. . . . : '),
 ('NT3',    '   TLS, Port 443 . . . : ', '   TLS, port 443 . . . : '),
 ('NTOK',   'in Ordnung', 'OK'),
 ('NTNA',   'mit dieser Karte nicht möglich\r\n', 'not available with this card\r\n'),
 ('NTCRT',  ', Zertifikat geprüft\r\n', ', certificate checked\r\n'),
 ('MS',     ' ms\r\n', ' ms\r\n'),
 ('IPCS',   'CoGS in Slot ', 'CoGS in slot '),
 ('IPCF',   ', Firmware ', ', firmware '),
 ('IPC8',   '   Verbindung. . . . . : ', '   Connection. . . . . : '),
 ('IPCW',   'WLAN "', 'Wi-Fi "'),
 ('IPCE',   'Kabel (Ethernet)\r\n', 'Ethernet\r\n'),
 ('DBM',    ' dBm\r\n', ' dBm\r\n'),
 ('IPC9',   '   DNS-Server. . . . . : ', '   DNS Servers . . . . : '),
 ('IPCM',   '   Marinetti-Adresse GS: ', '   Marinetti GS Address: '),
 ('IPCH',   '   Kartenspeicher frei : ', '   Card Memory Free. . : '),
 ('KB',     ' KB\r\n', ' KB\r\n'),
 ('IPCO',   '   Offene Verbindungen : ', '   Open Connections. . : '),
]
cl = ['; erzeugt von mkwebstr.py - nicht von Hand aendern']
for i, (k, de, en) in enumerate(CDOS):
    cl.append('CS_%s = %d' % (k, 0x100 + i))
for k, de, en in CDOS:
    for suf, t in (('de', de), ('en', en)):
        b = t.encode('cp437')
        assert len(b) < 256, k
        cl.append('cs_%s_%s: .byte %d%s' % (k.lower(), suf, len(b), ''.join(',$%02X' % x for x in b)))
cl.append('cs_de: .addr ' + ', '.join('cs_%s_de' % k.lower() for k, _, _ in CDOS))
cl.append('cs_en: .addr ' + ', '.join('cs_%s_en' % k.lower() for k, _, _ in CDOS))
open('doscstr.inc', 'w').write('\n'.join(cl) + '\n')
print('doscstr.inc', sum(len(d) + len(e) for _, d, e in CDOS))
