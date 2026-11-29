# GS/OS95 – Testplan für echte Hardware und GSSquared

Stand: Version 2.1.63. Im Emulator der Entwicklung (t3.py) laufen alle Tests durch. Manches lässt sich dort aber nicht prüfen: das echte Laden der sechs Code-Segmente durch den GS/OS-Loader, echtes Timing, echte Uthernet-II-Karten und echte Laufwerke. Diese Liste ist für einen Durchgang unter **GSSquared** und, wenn möglich, auf einem **echten Apple IIgs** (ROM 01 und ROM 3) gedacht.

Pro Punkt: ✅ geht, ❌ geht nicht (bitte Bildschirmfoto und kurz notieren, was passiert ist), ➖ nicht geprüft.

## 1. Start und Speicher

| # | Prüfung | Erwartung | GSSquared | Echter GS |
|---|---|---|---|---|
| 1.1 | Kaltstart vom Image | Startbild mit Balken und „Build v2.1.63“, keine bunten Streifen (ROM 01 und ROM 3) (frühes Bild und Startbild), danach Desktop ohne Hänger | | |
| 1.2 | Start mit nur 1,125 MB RAM | Meldung „zu wenig Speicher“ oder Start ohne Abbruch, kein Absturz | | |
| 1.3 | Start mit 4 MB / 8 MB | Desktop, Systemmonitor zeigt den Speicher richtig | | |
| 1.4 | Hilfe > Info | Version 2.1.63 | | |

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
