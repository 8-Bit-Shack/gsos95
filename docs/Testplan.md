# GS/OS95 – Testplan für echte Hardware und GSSquared

Stand: Version 2.4.10. Im Emulator der Entwicklung (t3.py) laufen alle Tests durch. Manches lässt sich dort aber nicht prüfen: das echte Laden der sechs Code-Segmente durch den GS/OS-Loader, echtes Timing, echte Uthernet-II-Karten und echte Laufwerke. Diese Liste ist für einen Durchgang unter **GSSquared** und, wenn möglich, auf einem **echten Apple IIgs** (ROM 01 und ROM 3) gedacht.

Pro Punkt: ✅ geht, ❌ geht nicht (bitte Bildschirmfoto und kurz notieren, was passiert ist), ➖ nicht geprüft.

## 1. Start und Speicher

| # | Prüfung | Erwartung | GSSquared | Echter GS |
|---|---|---|---|---|
| 1.1 | Kaltstart vom Image | Startbild mit Balken und „Build v2.4.10“, keine bunten Streifen (ROM 01 und ROM 3) (frühes Bild und Startbild), danach Desktop ohne Hänger | | |
| 1.2 | Start mit nur 1,125 MB RAM | Meldung „zu wenig Speicher“ oder Start ohne Abbruch, kein Absturz | | |
| 1.3 | Start mit 4 MB / 8 MB | Desktop, Systemmonitor zeigt den Speicher richtig | | |
| 1.4 | Hilfe > Info | Version 2.4.10 | | |

## 2. Sechstes Code-Segment (X5)

Seit 2.1.48 hat das Programm ein sechstes Code-Segment mit über 32 KB. Hier stecken FreeCell, Hearts, Systemmonitor, Laufwerke, ScanDisk, E-Mail-Antworten und Anhänge. Wenn der Loader das Segment falsch lädt oder verschiebt, stürzen genau diese Programme ab.

| # | Prüfung | Erwartung | GSSquared | Echter GS |
|---|---|---|---|---|
| 2.1 | Spiele > FreeCell, eine Karte ziehen, U | Karten richtig gezeichnet, Rückgängig geht | | |
| 2.2 | Spiele > Hearts, drei Karten weitergeben, eine Runde spielen | Gegner spielen selbst, Punkte am Ende | | |
| 2.2a | Spiele > Flipper: Leertaste halten/loslassen, Y/Wahl und -/Apfel | Kugel läuft flüssig, Flipper reagieren sofort, Tempo wie ein echter Flipper | | |
| 2.2b | Flipper: Esc während des Spiels, danach Leertaste | Pause, dann geht es an derselben Stelle weiter | | |
| 2.3 | Werkzeuge > Systemmonitor | Speicher, Banken, Slots, Uhrzeit | | |
| 2.4 | Werkzeuge > Laufwerke | alle Volumes mit Größe | | |
| 2.5 | Werkzeuge > ScanDisk, dann Esc | Blockkarte läuft, Esc bricht ab | | |
| 2.6 | Systemmonitor: simulierte Abstürze einschalten, ein paar Minuten warten | „Programm reagiert nicht“ erscheint, Beenden geht | | |
| 2.7 | Mehrere dieser Fenster gleichzeitig offen | kein Absturz beim Umschalten | | |

## 3. Netzwerk (Uthernet II)

| # | Prüfung | Erwartung | GSSquared | Echter GS |
|---|---|---|---|---|
| 3.1 | Karte im eingestellten Slot (Vorgabe 3) | Systemmonitor zeigt Uthernet im richtigen Slot | | |
| 3.2 | DHCP | Adresse in Internet > Einstellungen | | |
| 3.3 | Web: eine einfache Seite laden | Seite wird angezeigt | | |
| 3.3a | Strg-F, Wort, Return; dann Strg-G | Seite springt zum Treffer, Statuszeile „Gefunden in Zeile …“ | | |
| 3.3b | Link anklicken, dann Zurück | Vorige Seite sofort da, ohne Ladezeit | | |
| 3.3c | Seite mit JPEG-Bildern (z. B. eine Nachrichtenseite) | Bilder erscheinen als kleine GIFs (über wsrv.nl) | | |
| 3.3e | Lange Seite (z. B. ein Wikipedia-Artikel über FrogFind), unten „Weiterlesen“ | nächster Teil erscheint, Zurück bringt Teil 1 | | |
| 3.3f | Browser: Apfel-V in der Adresszeile; `gemini://geminiprotocol.net/` | Adresse eingefügt; Gemini-Seite über portal.mozz.us (ohne TLS-Karte evtl. nur mit CoGS) | | |
| 3.3g | `irc://meinname@irc.libera.chat/#apple2` (bzw. ein IRC-Netz ohne TLS-Zwang), dann `/me winkt`, `/msg`, `/join`, `/part` | Uhrzeit, Namensliste, Aktionen, Umlaute; eigener Name in einer Zeile fett | | |
| 3.3h | Adresszeile: `wiki Apple IIgs`, `wetter Berlin` | Wikipedia-Artikel über FrogFind, Wetterbericht | | |
| 3.3f | Wahltaste + Klick auf einen Link | Menü mit drei Einträgen, Maus markiert, Klick führt aus | | |
| 3.3g | Größere Seite laden | Statuszeile zeigt Prozent und Balken | | |
| 3.3d | Anmeldeformular mit Passwort, Ankreuz- und Optionsfeldern | Sternchen, Kästchen lassen sich anklicken, Absenden geht | | |
| 3.4 | Nachrichten, Wetter | Inhalte erscheinen | | |
| 3.5 | E-Mail abrufen (POP3) | Liste der Nachrichten | | |
| 3.6 | E-Mail: Nachricht öffnen, „Antworten“ | Editor mit An:, Betreff: Re: …, zitiertem Text mit „> “ | | |
| 3.7 | E-Mail mit Anhang: Anhang anklicken | Datei liegt danach in Downloads | | |
| 3.8 | E-Mail senden aus dem Editor (Apfel-M) | Nachricht kommt an | | |
| 3.9 | Newsgroups: Gruppe öffnen, Artikel lesen | Artikel erscheint | | |
| 3.9a | Newsgroups: „Antworten“ unter einem Artikel, Text schreiben, Apfel-M | „Beitrag gesendet.“, Beitrag erscheint in der Gruppe | | |
| 3.9b | E-Mail mit Zeile `Anhang: *:Downloads:DATEI` senden | Anhang kommt beim Empfänger an und lässt sich öffnen | | |
| 3.10 | FTP: Datei hochladen | Datei auf dem Server, Größe stimmt | | |
| 3.11 | Terminal: Telnet zu einer BBS, ZMODEM senden (Apfel-Z) | Übertragung läuft durch, BBS bestätigt | | |

## 4. Kommandozeile

| # | Prüfung | Erwartung | GSSquared | Echter GS |
|---|---|---|---|---|
| 4.1 | MS-DOS: DIR, CD, MEM | Ausgabe korrekt, MEM zeigt freien Speicher | | |
| 4.2 | ProDOS: CAT, PREFIX, -PROGRAMM | Programm startet, Rückkehr zum Desktop | | |
| 4.3 | Lange Ausgaben (DIR in großem Ordner) | blättert sauber, kein Müll auf dem Schirm | | |
| 4.4 | MS-DOS: `WHOIS apple.com`, `DICT computer` | Antwort des Registers bzw. Erklärung ohne Statuszeilen | | |
| 4.5 | MS-DOS: `CURL frogfind.com`, `CURL example.org`, `WETTER Berlin` | Text ohne Tags, Umlaute; Wetter mit °C | | |
| 4.6 | MS-DOS: `WIKI Apple IIgs`, `NEWS`, `NEWS HEISE` (TLS-Karte), `TELNET bbs.fozztexx.com`, `TIME /SYNC` | Artikelanfang, Schlagzeilen, Terminal öffnet, Uhr stimmt | | |
| 4.8 | Zubehör: Notizzettel (Neustart: Text noch da), Termine mit heutiger Uhrzeit + 1 Minute, Wecker, Rechner F: sin 30 = 0,5, Diashow in einem Ordner mit Bildern | Text bleibt, Erinnerung mit Piepton, Ergebnisse stimmen, Bilder wechseln | | |
| 4.50 | 2.1.80 **Start nach dem Update** (neues SYSTEM:START) | GS/OS95 startet wie bisher | | |
| 4.51 | 2.1.80 **Protokoll**: GS/OS95 starten, CD einlegen, über Beenden herunterfahren, wieder starten | SYSTEM:GSOS95.LOG mit START, Datenträger, CD, ENDE; keine ABSTURZ-Datei | | |
| 4.52 | 2.1.80 **Ausschalten ohne Beenden**, dann starten | SYSTEM:GSOS95.ABSTURZ vorhanden, Geräte-Manager meldet „Letzter Lauf ohne Beenden“ | | |
| 4.53 | 2.1.80 **CD-Wechsel-Absturz nachstellen**, danach GSOS95.ABSTURZ ansehen | letzte Zeile zeigt, wobei es hing (bitte schicken) | | |
| 4.54 | 2.1.80 **RAM-Sicherung zweimal** (S im Geräte-Manager), dazwischen eine Datei ändern und eine löschen | zweites Sichern deutlich schneller, Gelöschtes fehlt in RAM.SICHERUNG | | |
| 4.55 | 2.1.80 **Schnellstart**: Geräte-Manager, Q; dann ein Programm starten und beenden; Ctrl-Apple-Reset | Kopie GSOS95.SCHNELL auf dem RAM-Laufwerk, Rückkehr schneller; nach Reset startet GS/OS95 vom RAM-Laufwerk | | |
| 4.56 | 2.1.80 **Suchen**: Start > Programme > Zubehör > Suchen, Teil eines Namens, Return; Treffer, Return | Treffer auf allen Laufwerken, Explorer öffnet den Ordner | | |
| 4.57 | 2.1.80 **SD-Abbilder** (ASSDDriver auf dem Startlaufwerk) | Arbeitsplatz-Details: „SD-Abbild“; ohne Treiber Hinweis im Geräte-Manager | | |
| 4.58 | 2.1.80 **SD-Sicherung einrichten**: am Mac `python3 src/tools/mksdimage.py /Volumes/KARTE`, Karte in die AppleSqueezer, starten | Geräte-Manager: „Ziel: blockweise aufs SD-Abbild, 32 MB“ | | |
| 4.59 | 2.1.80 **Messung**: Geräte-Manager, M | KB/s für RAM, SD lesen, SD schreiben und Dauer für 32/224 MB (bitte mitteilen) | | |
| 4.60 | 2.1.80 **SD-Sicherung**: Dateien aufs RAM-Laufwerk, Herunterfahren, aus- und einschalten | Inhalt des RAM-Laufwerks wieder da, Name unverändert | | |
| 4.61 | 2.1.80 **224 MB**: Geräte-Manager, G, Neustart; mit RAMDISK.PO zu 224 MB sichern | RAM-Laufwerk 224 MB (HFS), Sicherung und Rückspielen dauern laut Messung | | |
| 4.62 | 2.1.80 **Daten-CD** Doppelklick rechts und links im Baum | Explorer zeigt die Dateien oder Meldung „kann GS/OS nicht lesen“, nie die CD-Wiedergabe; CD300 nur einmal | | |
| 4.63 | 2.1.80 **Einstellungen merken**: Systemmonitor „merken“ und „Abstürze simulieren“ ankreuzen, aus- und einschalten | beide noch angekreuzt, Tempo wie gemerkt | | |
| 4.64 | 2.1.80 **Geräte-Manager** mit CFFA und AppleSqueezer-SD | leere CFFA-Plätze in einer Zeile, Slot-5-Laufwerke „(SD-Karte)“, mit ASSDDriver alle SD-Abbilder; Systemmonitor zeigt das Tempo der AppleSqueezer | | |
| 4.65 | 2.1.81 **Task-Manager**: drei Fenster öffnen, Ctrl-Apfel-Entf, eines wählen, Entf | Liste der Fenster, freier Speicher; gewähltes Fenster geschlossen | | |
| 4.66 | 2.1.81 **Laufwerk sichern**: Zubehör > Laufwerk sichern, eine Diskette oder CFFA-Partition wählen, Return | *:ABBILDER:NAME.PO entsteht, lässt sich mit Ciderpress o. Ä. öffnen | | |
| 4.67 | 2.1.81 **Laufwerk zurückspielen** auf eine Testdiskette (Z, J), neu starten | Inhalt wie im Abbild; Startlaufwerk wird abgelehnt | | |
| 4.68 | 2.1.81 **Tempo pro Programm**: in SYSTEM:GSOS95.TEMPO eine Zeile ohne ; (z. B. Programmname=2,8), Programm starten | Programm läuft mit 2,8 MHz, nach der Rückkehr Tempo wie vorher | | |
| 4.69 | 2.1.81 **Apfel-F** auf dem Schreibtisch, dann `#Wort` | Suchen öffnet sich; Treffer in Textdateien mit dem Wort | | |
| 4.70 | 2.1.81 **Hilfe** > Inhalt: Abschnitte Task-Manager, Laufwerk sichern, Tempo pro Programm, Bilder auf HDMI | Texte vollständig, keine abgeschnittenen Zeilen | | |
| 4.71 | 2.1.81 **HDMI-Bild** (nur GS Turbo, Kern 27, Monitor am HDMI): Doppelklick auf eine 320×200-BMP mit 256 Farben | Bild farbig am HDMI, Taste schaltet zurück; ohne Karte Meldung | | |
| 4.72 | 2.1.82 **HDMI-Diashow**: HDMI.BILDER öffnen, MANDEL.BMP doppelklicken, Pfeil rechts/links, Leertaste, Esc | Bilder wechseln rundum, Esc zurück zum Schreibtisch | | |
| 4.73 | 2.1.82 **Daten-CD unter 6.0.4**, die GS/OS nicht lesen kann, einlegen | Meldung „Diese Daten-CD kann GS/OS nicht lesen“, kein Formatieren-Dialog; Formatieren im Arbeitsplatz lehnt die CD ab | | |
| 4.74 | 2.1.82 **ScanDisk R** auf einer Testdiskette mit Fehlern (z. B. mit Block Warden einen benutzten Block als frei markieren) | „Repariert: N Änderungen“, zweite Prüfung ohne Fehler; Dateien lesbar | | |
| 4.75 | 2.1.82 **Defragmentieren** einer Kopie des Startlaufwerks (vorher sichern!), danach neu starten, ScanDisk | „Dateien: N zusammengelegt“, ScanDisk fehlerfrei, Programme starten wie vorher | | |
| 4.76 | 2.1.83 **Apfel-H** (GS Turbo, Monitor am HDMI) | Uhr läuft sekundengenau, Datum, Speicher; Apfel-H aus | | |
| 4.77 | 2.1.83 **Apfel-#** auf dem Schreibtisch, dann FOTO01.BMP doppelklicken (HDMI) | Foto gespeichert, Meldung mit Namen; am PC farbrichtig | | |
| 4.78 | 2.1.83 IIgs-Bild ($C1) doppelklicken, während die HDMI-Anzeige an ist | Bild auf HDMI, Taste: zurück zur Uhr | | |
| 4.79 | 2.1.83 **ScanDisk R** mit zwei Dateien auf demselben Block (Testdiskette) | eine Datei bekommt eine Kopie, zweite Prüfung ohne Doppelbelegung | | |
| 4.80 | 2.1.83 **Defragmentieren** einer Kopie mit GS/OS-Programmen (Ressourcenzweig) | Programme starten danach, freier Platz hinten | | |
| 4.81 | 2.1.83 **Laufwerk sichern A**, Datum eine Woche vorstellen, neu starten | Sicherung beim Start, Meldung | | |
| 4.82 | 2.1.83 Zwei Dateien und einen Ordner wählen, Komprimieren | ein .SHK mit allem, ShrinkIt GS entpackt es | | |
| 4.83 | 2.1.83 Eigenschaften > Details einer zerstückelten Datei | Fragmente > 1; nach Defragmentieren 1 | | |
| 4.84 | 2.1.84 **Selbsttest** (Extras), M, S | Bericht vollständig, CD-Zeile sagt „CD-ROM“ bei eingelegter CD; *:GSOS95.TEST lesbar | | |
| 4.85 | 2.1.84 **Protokoll-Betrachter**: 1, 2, K | LOG und ABSTURZ sichtbar; *:FEHLERBERICHT.TXT entsteht | | |
| 4.86 | 2.1.84 **Musik**: GSOS95.MOD in MUSIK, Return; danach Explorer bedienen; Leertaste | Melodie in richtiger Tonhöhe und gleichmäßigem Tempo, spielt beim Arbeiten weiter, hält an; keine Störgeräusche | | |
| 4.87 | 2.1.84 **Musik** mit einem fremden MOD (z. B. aus dem Netz, M.K., < 64 KB Samples) | spielt erkennbar; Effekte außer A–F fehlen | | |
| 4.88 | 2.1.84 **Lupe**: Maus über Symbole bewegen, -, + | Bild folgt flüssig, kein Flackern außerhalb des Fensters | | |
| 4.89 | 2.1.84 **Zeichentabelle**: Zeichen sammeln, Kopieren, im Editor Apfel-V | Zeichen kommen an | | |
| 4.90 | 2.1.84 **Designs**: Schemata durchschalten; Hintergrund WOLKEN/KACHELN; Neustart | Farben sofort und nach Neustart; Bild ohne Streifen, Symbole lesbar; „kein Bild“ wieder Standard | | |
| 4.91 | 2.1.84 **Strg-Z** nach Umbenennen, nach Verschieben von drei Dateien, nach Papierkorb | jeweils alles wieder wie vorher | | |
| 4.92 | 2.1.84 **Apfel-H** zweimal (GS Turbo), Musik einschalten | Sternenflug; mit Musik Pegelsäulen; drittes Apfel-H aus | | |
| 4.93 | 2.1.84 **ScanDisk R** / **Defragmentieren**: J, N, andere Taste | J öffnet Laufwerk sichern, N läuft, andere Taste bricht ab | | |
| 4.94 | 2.1.85 **Startmenü** > Programme > Systemprogramme > Task-Manager anklicken; Maus wegbewegen, daneben klicken | Liste passt auf den Schirm, Task-Manager öffnet, Menü schließt | | |
| 4.95 | 2.1.85 **Musik**: [..] bis zur Datenträgerliste, anderes Laufwerk/Ordner mit MOD öffnen | Liste zeigt Ordner und MODs, MOD spielt | | |
| 4.96 | 2.1.85 **Musik**: Pegel, Position, - / +, Modus Alle und Zufall, Weiter | Säulen bewegen sich im Takt, Lautstärke hörbar, nach Stückende folgt das nächste | | |
| 4.97 | 2.1.85 **Beispiel-MODs** MORGEN, NACHTFAHRT, REGENTAG, PIXELPARTY | klingen sauber (Tonhöhe, Tempo) | | |
| 4.98 | 2.1.85 **Designs**: Bild anklicken, Vorschau, Schließen | Vorschau zeigt das Bild, Schreibtisch danach mit Bild | | |
| 4.99 | 2.1.85 **Startprüfung**: GS/OS95 ausschalten ohne Beenden, neu starten; S, W, A | Fenster erscheint; S öffnet ScanDisk; W stellt alte Einstellungen her; A fragt nie wieder | | |
| 4.100 | 2.1.85 **Editor** Apfel-L, Zahl, Return | Schreibmarke am Anfang der Zeile, Statuszeile zeigt sie | | |
| 4.101 | 2.1.86 **Defragmentieren** auf einem zerstückelten Laufwerk bis zum Ende | kein Absturz; danach ScanDisk ohne Fehler | | |
| 4.102 | 2.1.86 **Musik**: fremde MODs mit Arpeggio/Vibrato/Gleiten, ein 8-Kanal-Modul, ein großes Modul | klingen richtig; großes Modul spielt (etwas dumpfer) | | |
| 4.103 | 2.1.86 **Musik** P (Musteransicht), Note im Infobereich anklicken | Noten laufen mit; Klick öffnet die Musik | | |
| 4.104 | 2.1.86 **Explorer** Ansicht > Zwei Fenster, Datei von oben nach unten ziehen | zwei Fenster untereinander, Kopieren klappt | | |
| 4.105 | 2.1.86 **Uhr per Netz** einschalten, neu starten | Uhr stimmt nach dem Start | | |
| 4.106 | 2.1.87 **Musik** Klang: ein bekanntes 4-Kanal-Modul mit langen Samples und Schleifen | Tonhöhe stimmt, Schleifen ohne Knacken/Lücke | | |
| 4.107 | 2.1.87 **Musik** Knöpfe Hoch/Laufwerke, Unterordner auf einem zweiten Laufwerk, Datei MOD.xxx | alle Laufwerke sichtbar, Ordner per Klick, MOD.xxx spielt | | |
| 4.108 | 2.1.87 **Musik** Modul mit 28 Kanälen | Meldung „Zu viele Kanäle“, kein Absturz | | |
| 4.109 | 2.1.87 **Selbsttest** öffnen | jede Zeile beginnt links | | |
| 4.110 | 2.1.87 **Explorer** mit 3,5-Zoll-Laufwerk | kleines Diskettensymbol links, großes rechts | | |
| 4.111 | 2.1.87 Startmenü > Systemprogramme > Laufwerke | Menü verschwindet ganz, bevor das Programm erscheint | | |
| 4.112 | 2.1.87 Startmenü > Systemprogramme | jedes Programm hat ein eigenes Symbol | | |
| 4.113 | 2.1.88 **Musik** spielen, dabei Fenster verschieben, Musteransicht (P) an | Tempo bleibt gleichmäßig | | |
| 4.114 | 2.1.88 **Musik** spielen und Systemklänge auslösen (z. B. Fehlerton) | keine Knackser, keine falschen Töne | | |
| 4.115 | 2.1.88 Musik spielen, dann ein Programm starten und zurückkehren | kein Absturz (Takt abgemeldet) | | |
| 4.116 | 2.1.89 Musik spielen, Note im Infobereich anklicken | Mini-Player rechts unten; Pause stummt, Spielen setzt fort | | |
| 4.117 | 2.1.89 Player: Taste O | Wellenform je Kanal bewegt sich zur Musik | | |
| 4.118 | 2.1.89 Musik spielen, Bildschirmschoner abwarten | Fliegende Fenster, Tempo folgt der Musik | | |
| 4.119 | 2.1.89 Player: Pegel und Position | bewegen sich während des Spielens | | |
| 4.120 | 2.1.90 Start > Programme > Spiele > Schach, e2-e4 ziehen | „Denke …“, nach einigen Sekunden antwortet Schwarz | | |
| 4.121 | 2.1.90 Schach übers Netz (zwei IIgs, Chat-Gegenstelle eingetragen) | Brett öffnet sich beim Gegner, Züge kommen an | | |
| 4.122 | 2.1.90 Schach: Rochade, en passant, Umwandlung, Matt | regelgerecht, Matt wird erkannt | | |
| 4.123 | 2.1.90 Explorer: zwei Textdateien markieren, Wahltaste-Klick > Vergleichen | Unterschiede rot/grün, Zusammenfassung | | |
| 4.124 | 2.1.91 Musik spielen, dabei Fenster verschieben und Menüs öffnen | Oberfläche flüssig, Pegel bewegen sich | | |
| 4.125 | 2.1.91 Schach gegen PC, 10 Züge | Antwort meist nach wenigen Sekunden | | |
| 4.126 | 2.1.91 Vergleichen großer Textdateien mit wenigen Änderungen | nur Änderungen mit „...“ dazwischen | | |
| 4.127 | 2.1.92 Musik: Red Sector und andere große Module | alle Spuren hörbar, Tonhöhen stimmen, keine abgeschnittenen Samples | | |
| 4.128 | 2.1.92 Musik spielt, anderes Fenster über den Player legen | keine Balken im fremden Fenster oder auf dem Hintergrund | | |
| 4.129 | 2.1.92 Player: Taste O dreimal | Pegel → Oszilloskop → Spektrum → Pegel | | |
| 4.130 | 2.1.92 Infobereich ohne Musik | Note schwarz sichtbar, Klick öffnet den Player; keine schwarze Linie über der Uhr | | |
| 4.131 | 2.1.92 Schach: zwei Züge, dann Zurück; Stufe Schwer | Stellung wie vorher; Computer denkt länger | | |
| 4.132 | 2.1.92 Designs: neue Schemata und Bilder | Abendrot … Mitternacht, Bilder Sterne … Holz | | |
| 4.133 | 2.1.92 ScanDisk/Defragmentieren: > drücken | anderes Laufwerk im Titel, Prüfung läuft dort | | |
| 4.134 | 2.1.93 **Musik spielen**, dabei ScanDisk prüfen, R, Defragmentieren (auf einer Kopie!) | keine falschen Fehler, Datenträger danach heil | | |
| 4.135 | 2.1.93 ScanDisk und Defragmentieren auf einer großen Platte | Balken wächst gleichmäßig mit der Arbeit, nicht vorher voll | | |
| 4.136 | 2.1.93 Player: Knöpfe Ansicht und +Spektrum, Taste S | Balken/Oszi/Spektrum; Balken oben, Spektrum unten | | |
| 4.137 | 2.1.93 Großer Player offen, Note anklicken | kleiner Player erscheint, großer verschwindet; Position wird sauber neu geschrieben | | |
| 4.138 | 2.1.94 ScanDisk auf einer Platte mit über 200 Ordnern | alle Ordner gezählt, keine falschen verlorenen Blöcke | | |
| 4.139 | 2.1.94 R oder Defragmentieren zweimal hintereinander | beide Male „Vorher sichern?“ | | |
| 4.140 | 2.1.94 Player: Spektrum an, GS/OS95 neu starten, Player öffnen | Ansicht und Lautstärke wie vorher | | |
| 4.141 | 2.1.94 Musik abspielen, stoppen, danach Systemklänge | Systemklänge unverändert | | |
| 4.142 | 2.1.94 Schach: Züge spielen, Sichern, Zurück, Laden | Zugliste, geschlagene Figuren; nach Laden Stellung wie gesichert | | |
| 4.143 | 2.1.95 Schach: Bauer nach b8 | Knöpfe Dame/Turm/Läufer/Springer; gewählte Figur steht da | | |
| 4.170 | 2.1.99 Musik spielt, Mauszeiger über dem Player bewegen | Zeiger flackert nicht | | |
| 4.171 | 2.1.99 Musikplayer und Minesweeper offen, Minesweeper vorn, auf den Player klicken | Player kommt nach vorn | | |
| 4.160 | 2.1.98 GS Messenger: anmelden, zweiter Rechner oder IRC-Programm in #gsos95 | Kontakt erscheint, Hinweis „ist jetzt online“ | | |
| 4.161 | 2.1.98 Messenger: Nachricht hin und her, Smiley, Umlaut, Anstupsen | Verlauf richtig, Fenster wackelt | | |
| 4.162 | 2.1.98 Messenger angemeldet, nebenbei im Browser eine Seite laden | beides geht | | |
| 4.150 | 2.1.97 Schach: Stufe Anfänger und Meister | Anfänger antwortet sofort, oft zufällig; Meister denkt länger (höchstens ~2 Min.) | | |
| 4.151 | 2.1.97 INSIDEOUT.S3M / A2NDPM.S3M spielen | Fortschrittsbalken beim Laden, Lautstärken stimmen, nichts zerhackt | | |
| 4.152 | 2.1.97 Startmenü > Programme, alle Gruppen | jedes Programm hat ein eigenes Symbol | | |
| 4.144 | 2.1.95 Schach: Springer hin und her (3x) | Remis durch Wiederholung | | |
| 4.145 | 2.1.95 Schach: 1. e4 | Computer antwortet sofort mit einem Buchzug | | |
| 4.146 | 2.1.95 Musik Zufall, mehrmals Weiter | jedes Stück einmal, dann neu | | |
| 4.147 | 2.1.95 Defragmentieren einer Kopie | danach ScanDisk fehlerfrei | | |
| 4.148 | 2.1.95 siehe Hardware-Testliste.md | | | |
| 4.45 | 2.1.79 **RAM-Disk-Treiber einschalten** (AppleSqueezer GS, Kern 7+, eingebaute RAM an): Start von GS/OS95 | Meldung „Treiber für das RAM-Laufwerk ist eingeschaltet“; Geräte-Manager: „Treiber eingeschaltet, nach Neustart da“ | | |
| 4.46 | 2.1.79 **Neustart** danach | Arbeitsplatz zeigt das RAM-Laufwerk (beim ersten Mal wird es als :AppleSqueezer formatiert, 32 MB); keine Meldung mehr | | |
| 4.47 | 2.1.79 **Große Datei** (mehrere MB, z. B. Abbild) aufs RAM-Laufwerk kopieren, bis es über halb voll ist, dann Dateien öffnen und Katalog ansehen | alles lesbar, Verzeichnis heil (Fehler des Originals: Daten über 16 MB landeten auf Block 0) | | |
| 4.48 | 2.1.79 **Ctrl-Apple-Reset** und Neustart | Inhalt des RAM-Laufwerks noch da, nicht neu formatiert | | |
| 4.49 | 2.1.79 **Ohne AppleSqueezer** vom selben Abbild starten | keine Meldung, kein RAM-Laufwerk, Geräte-Manager: „nur mit AppleSqueezer GS“ | | |
| 4.43 | 2.1.78 **Daten-CD einlegen** (CD-Wiedergabe geschlossen) | keine Wiedergabe startet, kein Absturz; im Arbeitsplatz erst „Daten-CD“, nach wenigen Sekunden der Datenträger | | |
| 4.44 | 2.1.78 **Geräte-Manager auf echter Hardware** | Steckplätze 1–7, Laufwerke mit Größe und Datenträgername | | |
| 4.41 | 2.1.78 **RAM-Laufwerk sichern**: Geräte-Manager, A (an), Dateien aufs RAM-Laufwerk, Herunterfahren, aus- und einschalten | beim Herunterfahren Fortschrittsfenster, *:RAM.SICHERUNG enthält die Dateien; nach dem Einschalten liegen sie wieder auf dem RAM-Laufwerk | | |
| 4.42 | 2.1.78 **Sicherung ohne Daten**: RAM-Laufwerk leer lassen, Herunterfahren | vorhandene Sicherung bleibt unverändert | | |
| 4.39 | 2.1.77 **RAM-Laufwerk der AppleSqueezer**: Treiber der Karte aktiv, Arbeitsplatz öffnen, Geräte-Manager öffnen, GS/OS95 beenden | RAM-Laufwerk mit grünem Speicherchip-Symbol; Geräte-Manager: SD-Karte, Abbilder, Größe des RAM-Laufwerks; Beenden-Dialog zeigt den Hinweis zum Ausschalten | | |
| 4.40 | 2.1.77 **Knopf Tempo messen** im Systemmonitor | misst wie Taste B | | |
| 4.35 | 2.1.76 **Geräte-Manager**: Start > Programme > Zubehör > Geräte-Manager | Steckplätze stimmen (SCSI-Karte, Uthernet, interner Anschluss), CD-ROM mit Kennung „MATSHITA CD-ROM CR-8004“, Beschleuniger mit DMA-Hinweis | | |
| 4.36 | 2.1.76 **Tempo messen**: Systemmonitor, Taste B, mit und ohne Beschleuniger | Wert plausibel (normal etwa 2,5, langsam etwa 1, AppleSqueezer passend zur Stufe) | | |
| 4.37 | 2.1.76 **Zwischenablage teilen**: zwei IIgs, im Editor Text kopieren, Netzwerkumgebung > anderer Rechner > Ablage; dort im Editor einfügen | Text kommt an, Meldung „Ablage erhalten von …“ und Ding | | |
| 4.38 | 2.1.76 **Update**: auf dem Mac updateserver.py starten, Netzwerkumgebung > Suchen > Update-Server > Ordner > Update; neu starten | „Installiert. Bitte neu starten.“, danach neuer Build im Startbild und unter Info, SYSTEM:GSOS95.ALT vorhanden | | |
| 4.34 | 2.1.75 **CD im Arbeitsplatz**: Arbeitsplatz öffnen ohne CD, mit Audio-CD, mit Daten-CD; Audio-CD doppelklicken | „CD-Laufwerk“ (Laufwerkssymbol), „Audio-CD“ (Musik-CD-Symbol), Datenträgername mit CD-Symbol; Doppelklick auf Audio-CD öffnet die CD-Wiedergabe. Anzahl der CD-Einträge notieren (sollte 1 sein) | | |
| 4.33 | 2.1.74 **Info über GS/OS95**: im Explorer und über Hilfe öffnen | zeigt „GS/OS95  Build 2.1.74“, dieselbe Nummer wie das Startbild | | |
| 4.32 | 2.1.73 **CD-Knöpfe**: jeden der sechs Knöpfe und einen Titelknopf anklicken | Knopf wird kurz eingedrückt gezeigt, dann die Aktion | | |
| 4.31 | 2.1.72 **CD abspielen mit Matshita CR-8004** (und anderen Laufwerken): Titel anklicken, Knopf Wiedergabe, Eingabetaste | Musik läuft (Kopfhörerbuchse/Audio-Ausgang des Laufwerks); falls nicht: Text der gelben ersten Zeile notieren | | |
| 4.30 | 2.1.71 **Tempo merken**: im Systemmonitor „merken“ ankreuzen, Tempo ändern, GS/OS95 über Finder verlassen und neu starten; dann Kästchen aus und noch einmal neu starten | nach dem Neustart wieder das gemerkte Tempo (Anzeige „(eingestellt)“), im Finder das Tempo aus dem Kontrollfeld; ohne Häkchen keine Änderung beim Start | | |
| 4.29 | 2.1.70 **Tempo im laufenden Betrieb**: AppleSqueezer GS/Turbo im Systemmonitor mit „-“/„+“ durch alle Stufen, dabei z. B. Flipper oder Diashow laufen lassen; ZipGS ebenso; T drücken; danach GS/OS95 verlassen (Finder) | Tempo ändert sich sofort und spürbar, Anzeige „(eingestellt)“, GS nie unter 3 MHz, kein Hänger; nach dem Verlassen wieder das Tempo aus dem Kontrollfeld | | |
| 4.26 | 2.1.69 **Beschleuniger im Systemmonitor**: mit AppleSqueezer GS (Beschleunigung an/aus, XRAM an/aus, Tempo im Kontrollfeld ändern), mit ZipGS, ohne Karte | Name, Kern, Tempo, RAM/XRAM und DMA stimmen mit dem Kontrollfeld überein; ohne Karte „keiner erkannt“; kein Hänger, Einstellungen der Karte unverändert | | |
| 4.27 | 2.1.69 **CD-Wiedergabe warnt**: High-Speed-SCSI-Karte + AppleSqueezer mit Beschleunigung, CD-Wiedergabe öffnen; dann transparenter Modus | erste Zeile gelb „Ohne DMA: SCSI auf Pseudo-DMA“; im transparenten Modus keine Warnung | | |
| 4.28 | 2.1.69 **Verschobene Dialoge**: Beenden-Dialog, Hilfe > Info, Eigenschaften einer Datei, Zubehör-Liste (NDAs), Löschen-Rückfrage (Ja/Nein, Tasten J/N/Esc) | sehen aus wie vorher, alle Knöpfe und Tasten gehen | | |
| 4.25 | 2.1.68 **CD-Wiedergabe mit Beschleuniger** (Apple High-Speed-SCSI-Karte + CD-Laufwerk): mit AppleSqueezer GS (Beschleunigung an, dann transparenter Modus), mit der SCSI-Karte im Pseudo-DMA-Modus (DMA-Schalter 1 aus) und Beschleuniger an, mit ZipGS / TransWarp GS falls vorhanden | Ergebnis je Karte notieren (läuft / hängt / kein Laufwerk); Hinweis in Start > Hilfe unten unter „CD-Wiedergabe“ sichtbar | | |
| 4.19 | 2.1.67 **Netzwerkumgebung**: zwei IIgs (oder GSSquared) im selben Netz, auf beiden Netzwerkumgebung öffnen; einmal Uthernet II (Rundsendung), einmal Marinetti (Adresse eintragen, Hinzufügen) | der andere erscheint mit Namen, nach dem Schließen grau, „Suchen“ findet ihn wieder; Chat per Doppelklick | | |
| 4.20 | 2.1.67 **Ordnerfreigabe**: auf A den Webserver starten, auf B Netzwerkumgebung > A > Ordner; Unterordner öffnen, ein Programm (S16) und ein Bild kopieren, dann starten/öffnen | Liste mit Größen, Kopie in *:Downloads mit richtigem Typ, Programm läuft | | |
| 4.21 | 2.1.67 **Schiffe versenken**: gegen den Computer bis zum Ende; dann A lädt B ein (Spiel), abwechselnd schießen, einer gibt mit „Neues Spiel“ auf | Treffer/Wasser/versenkt richtig, Fenster bei B springt auf, Ende erkannt | | |
| 4.22 | 2.1.67 **ShrinkIt packen**: einen Ordner mit Unterordnern und einer Datei mit Ressourcenzweig komprimieren; das .SHK mit GS/ShrinkIt oder NuLib2/CiderPress prüfen und mit GS/OS95 wieder entpacken | keine CRC-Fehler, Dateien gleich, Typ/Zusatztyp/Ressourcen erhalten | | |
| 4.23 | 2.1.67 **Abbild schreiben**: ein .po (800 KB) auf eine 3,5"-Diskette und ein .dsk (140 KB) auf eine 5,25"-Diskette schreiben, danach booten bzw. katalogisieren; einmal mit schreibgeschützter Diskette | Disketten laufen, Warnung vor dem Schreiben, Schreibfehler wird gemeldet | | |
| 4.24 | 2.1.67 **Klänge**: Chat-Nachricht empfangen, Spiel spielen, Archiv packen; eine WAV-Datei (8 Bit Mono und 16 Bit Stereo) per Doppelklick | Ding/Bumm/Platsch/Tada hörbar (nicht zu laut), WAV in richtiger Tonhöhe, Leertaste stoppt | | |
| 4.17 | 2.1.66 **ScanDisk**: Systemlaufwerk prüfen (Werkzeuge > ScanDisk, Starten); dann eine Diskette oder ein Image, das ein anderes Programm als beschädigt meldet; Esc während der Prüfung | sauberes Laufwerk: „keine Fehler“, Ordner/Dateien gezählt, Dauer erträglich (32-MB-Laufwerk); beschädigtes: rote Zeilen mit sinnvollen Zahlen; Esc bricht ab; danach ist auf dem Laufwerk nichts geändert | | |
| 4.18 | 2.1.66 **Chat zwischen zwei IIgs** (zwei echte Rechner oder zwei GSSquared im selben Netz): Chat auf beiden öffnen, bei einem die Adresse des anderen eintragen, hin und her schreiben; beim Empfänger das Fenster vorher schließen; einmal mit Uthernet II, einmal über Marinetti; falsche Adresse | Nachricht kommt an, Fenster springt nach vorn und piept, Antwortadresse steht bei „An:“; Umlaute? (erwartet: wie getippt); falsche Adresse: rote Meldung nach einigen Sekunden, Text bleibt | | |
| 4.16 | 2.1.65: **Laden der neun Segmente** durch den GS/OS-Loader (Start überhaupt, dann eine Seite mit JavaScript, Bluescreen mit Wahl-Apfel-C zweimal, Startmenü > Spiele) | startet normal, Skripte laufen, jeder Bluescreen nennt andere Adresse/Modul, eigene Spielsymbole | | |
| 4.14 | 2.1.64 Browser/JavaScript: Seite mit Rollover-Knöpfen (`onmouseover` + `new Image()`), Lauftext in der Statuszeile (`setTimeout`), `<marquee>`, `<blink>`, `<table border=1>`, `<img align=left>`; Maus über normale Links | Bild wechselt ohne Nachladen, Statuszeile läuft und zeigt Linkziele, Laufschrift ruckelt nicht stark, Rahmen sitzen auf den Spalten, Text fließt neben dem Bild | | |
| 4.15 | 2.1.64 Webserver 2.0: über Marinetti (Uthernet I/LANceGS oder Emulator) starten; Ordner ändern (Klick auf „Ordner:“); `/status`, `/guestbook` mit Eintrag von PC/Handy; Seite mit `<!--#counter-->`; Anhalten und neu starten | Seiten kommen über Marinetti, neuer Ordner gilt und bleibt nach Neustart, Eintrag erscheint (Umlaute, `<` sicher), Zähler zählt weiter | | |
| 4.13 | 2.1.63 (von Rob Perissi): Einstellungen > Maus „schnelle Maus“ an/aus auf ROM 01 und ROM 3; Kontrollfeld (Apple-Menü) Knöpfe Öffnen/Hilfe; Ankreuzfeld in einem Kontrollfeld; Start > Ausführen mit `*:SYSTEM:FINDER` und einem falschen Namen; CoGS in Slot 7 | Maus sofort schneller/langsamer, Knöpfe reagieren, Häkchen wechselt, Programm startet bzw. Meldung in ~1 s, Karte gefunden | | |
| 4.12 | 2.1.62 Webserver: starten, Adresse aus dem Fenster in einem Browser am PC/Handy öffnen; Ordnerliste, Bild, Textdatei; zwei Abrufe kurz hintereinander; dabei im IIgs-Browser surfen | Beispielseite erscheint, Liste und Dateien kommen vollständig an, Protokoll im Fenster, Surfen geht weiter | | |
| 4.11 | 2.1.61 JavaScript: alte Homepage mit Datum per `document.write`, ein Formular mit `onclick`-Rechner und `onsubmit`-Prüfung, ein `javascript:alert(...)`-Link, `confirm` mit Esc; eine Schleife mit 1000 Durchläufen (Dauer messen) | Text erscheint an der richtigen Stelle, Ergebnis im Feld, Meldungsfenster mit OK/Abbrechen, Bildschirm danach wie vorher; Zurück und weitere Klicks gehen | | |
| 4.10 | 2.1.60: echtes `.shk` aus dem Netz (z. B. von Asimov) und eine `.sdk` per Doppelklick entpacken; Flipper: Fallziele, Auslauf, Mauszeiger, X während des Spiels | Dateien öffnen sich, Typen stimmen, Ressourcenzweige da; Fallziele fallen, Kugel kann außen verloren gehen, X schließt | | |
| 4.9 | Browser 2.1.59: Seite mit farbigem Text (z. B. `<font color=red>`), Strg-T/Strg-N/Strg-W, Formular mit Datei-Feld (Pfad `*:SYSTEM:README`), IRC `/leute`, FTP mit CoGS bzw. Marinetti (Liste, Laden, Hochladen) | Farben lesbar, Reiter wechseln mit Titel (k/n), Datei kommt beim Server an, Namensliste neben dem Browser, FTP wie mit der Uthernet II | | |
| 4.7 | Spiele: Spider (ein Spiel bis zum Austeilen), Abfahrt (Tempo, Tasten), Schoner 3D-Labyrinth | flüssig, Pfeiltasten reagieren, Labyrinth bewegt sich | | |

## 5. Editor und Paint

| # | Prüfung | Erwartung | GSSquared | Echter GS |
|---|---|---|---|---|
| 5.1 | Editor: Text tippen mit Umlauten, speichern, wieder öffnen | Umlaute bleiben erhalten | | |
| 5.2 | Editor: Apfel-E (Mail-Vorlage) | Vorlage mit An:/Betreff: | | |
| 5.3 | Paint: zeichnen, speichern, laden | Bild bleibt gleich | | |

## 6. Timing

| # | Prüfung | Erwartung | GSSquared | Echter GS |
|---|---|---|---|---|
| 6.1 | Doppelklick auf Symbole | wird bei normaler Geschwindigkeit erkannt | | |
| 6.2 | Uhr in der Taskleiste | geht richtig, auch nach 10 Minuten | | |
| 6.3 | Hearts: Tempo der Computerzüge | gut zu verfolgen, nicht zu langsam | | |
| 6.4 | Minesweeper-Zeit | zählt Sekunden richtig | | |

## Rückmeldung

Am hilfreichsten sind: Nummer des Punkts, Bildschirmfoto, GSSquared-Version oder ROM-Version des echten GS, RAM-Größe, Slot der Uthernet-Karte. Für GSSquared-eigene Fehler gibt es die Vorlage `docs/GSSQUARED_BUGREPORT.txt`.
