# GS/OS95 – Testliste für echte Hardware

Stand: Version 2.2.3

Diese Liste sammelt, was der Emulator der automatischen Tests **nicht** abbildet: Klang, echtes Timing, echte Laufwerke und Karten, Lader und Speicherverteilung von GS/OS. Die automatischen Tests (über 140 Stück) prüfen Logik, Bildschirminhalt und Dateisystem. Ob etwas auf einem echten IIgs richtig *klingt*, *aussieht* oder *schnell genug* ist, zeigt nur die Hardware.

**Vorher:** Teste immer mit einer **Kopie** deines Images. Das gilt besonders für ScanDisk-Reparatur, Defragmentieren und Dateioperationen.

Rückmeldung am besten so: Nummer, Ergebnis (OK / Fehler), was du gesehen oder gehört hast, und dazu Rechner, Karten, RAM und Emulator bzw. echtes Gerät.

## 1. Start und Speicher

| Nr | Was tun | Erwartet | Hinweis |
|---|---|---|---|
| H1.1 | GS/OS95 starten mit 1,125 MB, 4 MB und 8 MB RAM (soweit vorhanden) | startet, Schreibtisch erscheint | Seit 2.1.95 gibt es eine zusätzliche Code-Bank (Segment 11). GS/OS95 braucht dafür 64 KB mehr Speicher. Wenn es mit wenig RAM nicht mehr startet, bitte melden. |
| H1.2 | Hilfe > Info | Version 2.2.3 | |
| H1.3 | Schach öffnen, Musik öffnen, ScanDisk öffnen | alle drei Fenster gehen auf | Prüft, dass alle Code-Bänke (auch die neue) geladen und richtig verschoben werden. |
| H1.4 | Neu starten aus GS/OS95 heraus | sauberer Neustart | |

## 2. Musik (MOD-Player)

| Nr | Was tun | Erwartet | Hinweis |
|---|---|---|---|
| H2.1 | Ein 4-Kanal-Modul spielen (z. B. Echoing) | alle vier Spuren hörbar, keine Aussetzer | |
| H2.2 | Ein großes Modul spielen (z. B. Red Sector) | alle Spuren hörbar, Tonhöhen stimmen | große Samples: seit 2.1.92 dichter gepackt, seit 2.1.94 1,75 KB mehr Platz |
| H2.3 | Ein 6- und ein 8-Kanal-Modul | alle Kanäle hörbar | |
| H2.4 | Mit Stereokarte: Kanäle 1/4 links, 2/3 rechts? | Amiga-Stereo | Ohne Karte: Mono, alles gemischt |
| H2.5 | Musik läuft, gleichzeitig Dateien kopieren, Explorer, Editor, Webserver | kein Absturz, Musik läuft weiter | Hier saß der Fehler, der am 5.12. dein Image beschädigt hat (seit 2.1.93 behoben). |
| H2.6 | Musik stoppen, danach Systemklänge (Start, Fehlerton) | Systemklänge unverändert | seit 2.1.94 werden DOC-Seiten 1–7 gesichert und zurückgeschrieben |
| H2.7 | Tempo/Gleichlauf: 2–3 Minuten hören | gleichmäßig, kein Leiern | Takt über den Heartbeat-Interrupt |
| H2.8 | Knackser beim Notenanschlag? | möglichst wenig | Rückmeldung hilft für den weichen Anschlag (2.1.96) |
| H2.9 | Modus „Zufall“, mehrmals „Weiter“ | jedes Stück einmal, dann neu gemischt | seit 2.1.95 |
| H2.11 | Ein .S3M- und ein .XM-Modul spielen (z. B. von modarchive.org) | Tonhöhen und Tempo stimmen, alle Kanäle hörbar (höchstens 8) | seit 2.1.96; Laden dauert etwas länger (Umsetzen im Speicher). Bitte melden, welches Modul falsch klingt |
| H2.12 | 2,8 MHz: 8-Kanal-Modul (z. B. INSIDEOUT.S3M) spielen, nebenbei Programme öffnen | Tempo bleibt gleichmäßig | seit 2.1.98 halb so viel Rechenzeit je Takt |
| H2.10 | Spektrum (S / +Spektrum), Oszilloskop (O) | Anzeige bewegt sich mit der Musik | |

## 3. ScanDisk und Defragmentieren (nur auf einer Kopie!)

| Nr | Was tun | Erwartet | Hinweis |
|---|---|---|---|
| H3.1 | ScanDisk auf einer großen Platte mit vielen Ordnern | Ordner- und Dateizahl stimmen, keine falschen Fehler | |
| H3.2 | ScanDisk mit < > auf andere Laufwerke umschalten | richtiges Laufwerk im Titel | |
| H3.3 | Fortschrittsbalken beobachten | wächst gleichmäßig | 2.1.92–2.1.94 hatten hier einen Sprungfehler, der auf echter Hardware abstürzen konnte (seit 2.1.95 behoben) |
| H3.4 | Defragmentieren einer Kopie, danach ScanDisk | keine Fehler, alle Dateien lesbar | seit 2.1.95 wird jeder Schreibvorgang zurückgelesen und verglichen |
| H3.5 | Defragmentieren mit Musik im Hintergrund | wie H3.4 | |

## 4. Laufwerke und Karten

| Nr | Was tun | Erwartet |
|---|---|---|
| H4.1 | 3,5"-Diskette und 5,25"-Diskette einlegen, Inhalt anzeigen | richtige Symbole, Inhalt lesbar |
| H4.2 | Festplatte (CFFA, SCSI, BlueSCSI o. ä.) | alle Partitionen erscheinen |
| H4.3 | CD-ROM (wenn vorhanden) | CD-Symbol, Inhalt lesbar |
| H4.4 | Beschleuniger: ZipGS oder AppleSqueezer | wird erkannt, Tempo einstellbar |
| H4.5 | Netzwerk: Uthernet II, Webbrowser, FTP, Chat | Verbindung klappt |

## 5. Bild, Eingabe, Uhr

| Nr | Was tun | Erwartet |
|---|---|---|
| H5.1 | Alle Farbschemata und Hintergrundbilder durchschalten | Farben stimmen, Bilder ordentlich gerastert |
| H5.2 | Fenster übereinander schieben, verkleinern | keine Reste, keine Übermalungen |
| H5.3 | Maus: Doppelklick, Ziehen | reagiert zuverlässig |
| H5.4 | Uhr in der Taskleiste | geht richtig, auch nach einer Stunde |
| H5.5 | Bildschirmschoner | startet und endet sauber |

## 6. Schach

| Nr | Was tun | Erwartet |
|---|---|---|
| H6.1 | Partie auf Stufe Schwer | Computer antwortet (ohne Beschleuniger deutlich langsamer) |
| H6.2 | Bauer auf die letzte Reihe | Auswahl Dame/Turm/Läufer/Springer |
| H6.3 | Sichern, Zurück, Laden | Stellung wie gesichert |
| H6.4 | Eröffnung: 1. e4, 1. d4 | Computer antwortet sofort aus dem Buch |

## 7. Neu in 2.2.2

| Nr | Was tun | Erwartet |
|---|---|---|
| H7.1 | GS Messenger, zwei Rechner: *Datei…*, kleine Datei (5–20 KB) wählen, beim anderen *Annehmen* | Fortschritt in %, Datei liegt in *:EMPFANGEN, öffnet sich wie das Original |
| H7.2 | Dasselbe, beim anderen *Ablehnen*; dann während der Übertragung Esc | „Abgelehnt“ bzw. „Übertragung beendet“, halbe Datei beim Empfänger gelöscht |
| H7.3 | Defragmentieren auf einer Kopie der Platte (Sicherung!), danach ScanDisk | Karte: belegt vorn, frei hinten am Stück; ScanDisk fehlerfrei; Dateien öffnen sich |
| H7.4 | Defragmentieren beobachten | Balken läuft bis zum Ende mit der Plattenaktivität mit |
| H7.5 | Systemsteuerung > Beschleuniger mit AppleSqueezer | Karte, Kern, Tempo, SD-Karte richtig; -/+ ändert das Tempo; *Gespeichertes Tempo* stellt zurück |
| H7.6 | … mit ZipGS: Kästchen umschalten, neu starten | Einstellungen bleiben, Karte verhält sich danach (z. B. Paddle-Verzögerung) |
| H7.7 | … mit TransWarp GS (falls vorhanden) | Karte erkannt mit Version und Cache, -/+ ändert das Tempo, Daten-Cache/IRQ-Logik schalten |

## 8. Neu in 2.2.3

| Nr. | Prüfung | Erwartet | Ergebnis |
|---|---|---|---|
| H8.1 | Mauszeiger über Fenster, Startmenü und Knöpfen bewegen, dabei Fenster öffnen/schließen | keine Zeigerreste oder Bildschnipsel, Startmenü sauber | |
| H8.2 | Start > Programme > Werkzeuge öffnen, dann neben das Menü klicken | alle drei Spalten verschwinden | |
| H8.3 | GS Messenger: Eingabemarke blinkt, Zeiger steht woanders | Zeiger flackert nicht | |
| H8.4 | Knöpfe und Schließkreuze in ScanDisk, Explorer, Systemsteuerung anklicken | reagieren beim ersten Klick | |

## 9. Neu in 2.2.5

| Nr. | Prüfung | Erwartet | Ergebnis |
|---|---|---|---|
| H9.1 | ScanDisk auf einer Kopie einer beschädigten Platte, R | Reparatur endet; meldet sie Lesefehler, sind danach keine Dateien kaputt | |
| H9.2 | Unsauber beenden (Reset), neu starten | Frage „nicht richtig beendet“ erscheint | |
