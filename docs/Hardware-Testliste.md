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

## 10. Neu in 2.2.6 und 2.2.7

| Nr. | Prüfung | Erwartet | Ergebnis |
|---|---|---|---|
| H10.1 | Großen Ordner öffnen, Dateien kopieren, Laufwerke abfragen | nach einer halben Sekunde dreht sich eine Sanduhr am Zeiger, danach wieder der Pfeil | |
| H10.2 | Fenster ziehen, Menü offen halten, Dialog offen lassen | keine Sanduhr, solange GS/OS95 auf Eingaben wartet | |
| H10.3 | Programm starten (z. B. MODZap) und zurückkehren | kein Absturz, Sanduhr erscheint im fremden Programm nicht | |
| H10.5 | Maus bewegen, während ein großer Ordner lädt oder kopiert wird | Zeiger folgt der Maus, nach 0,4 s als Sanduhr; keine Reste | |
| H10.6 | ScanDisk und Defragmentieren laufen lassen, Maus bewegen | Sanduhr (blauer Sand) bleibt an der Mausposition sichtbar, keine Farbfehler, kein Schreibfehler | |
| H10.7 | Ordner öffnen, Fenster wechseln, MOD spielen lassen | Sanduhr flackert nicht; bei kurzen Aufgaben bleibt der Pfeil | |
| H10.4 | Ctrl-Apfel-Esc während einer langen Arbeit | Textmenü bleibt sauber, danach Sanduhr bzw. Pfeil | |

## 11. Neu in 2.2.8

| Nr. | Prüfung | Erwartet | Ergebnis |
|---|---|---|---|
| H11.1 | XM oder MOD mit 10 oder 12 Kanälen spielen | alle Stimmen hörbar, so viele Säulen wie Kanäle (1–9, A, B, C) | |
| H11.2 | MOD mit 4, 6, 8 Kanälen | Anzeige und Klang wie bisher | |
| H11.3 | Während ein 12-Kanal-Stück spielt, eine Klangdatei im Explorer abspielen | beides hörbar, kein Knacken | |
| H11.5 | XM mit großem Tonumfang (z. B. ein Chiptune mit kurzen Wellenformen) | Melodie in der richtigen Oktave, hohe Töne nicht zu tief, Gleiten trifft den Zielton | |
| H11.4 | Nach einem unsauberen Ende neu starten, dann Musik öffnen | Frage „nicht richtig beendet“ kommt, Dateiliste im Player normal | |

## 12. Neu in 2.2.9 (Musik)

| Nr. | Prüfung | Erwartet | Ergebnis |
|---|---|---|---|
| H12.1 | XM mit Hüllkurven spielen (z. B. ein Chiptune) | Töne klingen nach „Note aus“ leise aus, kein Dauerton mit voller Lautstärke | |
| H12.2 | MOD mit kurzen Schleifen (Chip-Samples, 14–126 Bytes) | sauberer Ton ohne Brummen darunter | |
| H12.3 | Großes MOD (über 200 KB Samples) | alle Instrumente da (keins fehlt), Klang dumpfer als am Amiga, aber ohne Kratzen | |
| H12.4 | Altes Soundtracker-MOD mit 15 Instrumenten und doppelten Samples | Hauptstimme klar | |
| H12.5 | Lautstärke während der Musik | gleichmäßig, kein Springen, kein Übersteuern | |
| H12.6 | IIgs auf 50 Hz, Stück mit Tempo 125 | Takt gleichmäßig, richtige Geschwindigkeit | |
| H12.7 | IIgs auf 60 Hz, schnelle Arpeggios | leichtes Zittern möglich (Takt hängt am Bildwechsel) – bekannt | |

## 13. Neu in 2.3.0 (Takt aus dem Klangchip, Streaming)

| Nr. | Prüfung | Erwartet | Ergebnis |
|---|---|---|---|
| H13.1 | Großes MOD laden (über 64 KB Samples) | hinter „Lautstärke 8/8“ steht „S“ und eine Zahl; Klang klar, nicht dumpf | |
| H13.2 | Dasselbe Stück länger laufen lassen | keine Knackser, keine hängenden oder abgeschnittenen Töne | |
| H13.3 | Kleines MOD (passt ganz in den Klangchip) | kein „S“, Klang wie bisher | |
| H13.4 | Schnelle Arpeggios bei 60 Hz | gleichmäßig, kein Zittern | |
| H13.5 | Gestreamtes Stück: Pause, Weiter, Stück wechseln, Stopp | alles reagiert, kein Nachklingen | |
| H13.6 | Gestreamtes Stück läuft, Fenster bedienen | Oberfläche bleibt bedienbar (langsamer ist erlaubt), Klick-Klänge bleiben stumm | |
| H13.7 | Stück ohne „S“ läuft, Klick-Klang/Klangdatei abspielen | beides hörbar, Musik läuft weiter | |
| H13.8 | Programm starten und zurück, während Musik lief | kein Absturz, Musik aus, Klänge des Programms normal | |
| H13.9 | Unbeschleunigter IIgs (2,8 MHz), gestreamtes Stück | spielt; wie stark die Oberfläche bremst, notieren | |
| H13.10 | Pegelanzeige | gerasterter Farbverlauf von dunkelgrün bis rot, auch bei gestreamten Stimmen | |
| H13.11 | Defragmentieren bricht ab | Meldung nennt Art (S/L/V/E), Block und Fehlernummer | |

## 14. Neu in 2.4.0 (Aussehen)

| Nr. | Prüfung | Erwartet | Ergebnis |
|---|---|---|---|
| H14.1 | Fenster öffnen, zweites öffnen | aktive Titelleiste mit Verlauf zur helleren Farbe, inaktive von Dunkelgrau zu Grau; Titel gut lesbar | |
| H14.2 | Designs: alle zwölf Farbschemata durchklicken | Verlauf passt zu jedem Schema, Vorschau zeigt ihn | |
| H14.3 | Fenster öffnen, schließen, verkleinern, über die Taskleiste zurückholen | Rahmen wandern flüssig (etwa eine Achtelsekunde), keine Reste auf dem Bild, auch über dem Mauszeiger nicht | |
| H14.4 | Dasselbe bei 2,8 MHz und mit laufender Musik | Animation stört nicht; Zeit notieren, wenn sie zäh wirkt | |
| H14.5 | Musik: Ordner mit vielen Stücken | Rollbalken: Pfeile eine Zeile, Spur eine Seite, Schieber ziehen (dunkler Schieber folgt der Maus, Liste springt beim Loslassen) | |
| H14.6 | Start > Ausführen, Meldung, Löschen bestätigen | OK bzw. Ja mit schwarzem Rahmen und gepunktetem Rahmen innen | |
| H14.7 | Startmenü öffnen (Tab), Buchstaben P, D, Z, E, H, A, B | unterstrichene Buchstaben, Taste wählt den Eintrag | |
| H14.8 | Maus auf Start, Schnellstart-Symbole, Fensterknopf, Note, Netzwerk, Uhr ruhen lassen | nach gut einer halben Sekunde gelbes Schild; verschwindet bei Bewegung, Klick oder Taste ohne Reste | |
| H14.9 | Designs: „Inhalt ziehen“ ein, Fenster verschieben | Fenster folgt der Maus mit Inhalt; Geschwindigkeit notieren (IIgs ohne und mit Beschleuniger) | |
| H14.10 | Designs: „Klänge“ auf alle, Fenster öffnen/schließen, Meldung auslösen | kurzer Ton aufwärts, abwärts, tiefer Ton bei Meldung; mit laufender Musik: Musik läuft weiter | |
| H14.11 | Designs: Schalter ändern, neu starten | Schalter bleiben erhalten | |

## 15. Neu in 2.4.1

| Nr. | Prüfung | Erwartet | Ergebnis |
|---|---|---|---|
| H15.1 | Fenster per Doppelklick öffnen, während die Sanduhr erscheint (langsames Laufwerk, große Ordner), mehrfach | nach dem Verschwinden der Sanduhr keine Punktreste im Fenster | |
| H15.2 | Explorer: Ordner mit MOD-, S3M- und XM-Dateien, Symbol- und Detailansicht | Musikstücke mit Notenbild, Typ „Musikstück“ | |
| H15.3 | Musik: Modus auf Jukebox, Ordner markieren, „Spielen“ | Ordner öffnet sich, erstes Stück spielt, nach dem Ende folgt das nächste | |
| H15.4 | Musik: Ansicht bis „Punkte“ weiterschalten, Stück spielen | Spektrum aus Leuchtpunkten, grün/gelb/rot, weiße Spitzen sinken; Musik läuft ohne Stocken (auch bei 2,8 MHz prüfen) | |
| H15.5 | Explorer, Browser, Musikliste, GS Messenger: Maustaste auf dem Pfeil des Rollbalkens halten | nach kurzer Pause rollt die Liste laufend, beim Loslassen steht sie | |

## 16. Neu in 2.4.2

| Nr. | Prüfung | Erwartet | Ergebnis |
|---|---|---|---|
| H16.1 | Explorer, Symbolansicht: Maus auf einem Namen mit „...“ ruhen lassen | gelbes Schild mit dem ganzen Namen unter dem Zeiger; weg bei Bewegung, ohne Reste | |
| H16.2 | Explorer: Buchstabentasten | Auswahl springt zum nächsten Eintrag mit diesem Anfang, Fenster rollt mit | |
| H16.3 | Explorer: von einem freien Platz aus Rahmen aufziehen | Rahmen folgt der Maus, danach sind die Symbole darin markiert; Klick auf freien Platz hebt auf | |
| H16.4 | Musik, Designs o. ä. verschieben, schließen, neu öffnen | Fenster erscheint an der letzten Stelle | |
| H16.5 | Musik: Stück spielen, auf die dünne Linie unter der Anzeige klicken | Linie wächst mit dem Stück; Klick springt dorthin, auch zurück, ohne zum nächsten Stück zu wechseln | |
| H16.6 | Musik: Ansicht Spektrum (Balken) | kein Flackern mehr | |
| H16.7 | Designs > Tipps einschalten, neu starten | Tipp erscheint sofort und nach dem Start; Kästchen im Fenster schaltet ab | |

## 17. Neu in 2.4.4

| Nr. | Prüfung | Erwartet | Ergebnis |
|---|---|---|---|
| H17.1 | Start von der Festplatte auf dem echten IIgs | startet wie bisher (ein Programmteil mehr, 64 KB mehr Speicher); freien Speicher unter Info notieren | |
| H17.2 | Maus auf Start ruhen lassen, dann klicken (mehrmals, verschiedene Stellen) | Startmenü ohne Pixelreste | |
| H17.3 | Fenster öffnen | kleines Symbol links in der Titelleiste und im Knopf der Taskleiste | |
| H17.4 | Explorer: die drei Knöpfe rechts in der Menüzeile | Ansicht wechselt, Löschen fragt nach, Eigenschaften öffnet; Schild über jedem Knopf | |
| H17.5 | Explorer: Wahltaste + D, B, A, H | das Menü klappt auf, Pfeile und Return wählen | |
| H17.6 | Explorer: Datei markieren, weitere mit Apfel-Klick | Statuszeile „markiert: n KB“, Summe bei mehreren | |
| H17.7 | Apfeltaste halten, Tab mehrmals, loslassen; Esc | Leiste mit Symbolen und Titel, gewähltes Fenster kommt nach vorn; Esc bricht ab | |
| H17.8 | Fenster maximieren und wiederherstellen | Rahmen wandern zwischen beiden Größen | |
| H17.9 | Musik im Modus Jukebox, anderes Fenster vorn, Stückende abwarten | Sprechblase mit dem Namen, verschwindet nach vier Sekunden oder bei Klick | |
| H17.10 | Klick auf die Note: kleiner Spieler | Lautstärkeregler, Klick setzt die Stufe hörbar | |
| H17.11 | Musikfenster | Spielzeit läuft, steht in der Pause | |
| H17.12 | Datei im Explorer ziehen | Umriss wandert mit, Ordner/Laufwerk/Papierkorb unter der Maus bekommen einen Rahmen, keine Reste | |
| H17.13 | Datei mit Wahltaste auf einen Ordner desselben Laufwerks | wird kopiert, nicht verschoben | |
| H17.14 | Datei auf das Musikfenster, Textdatei auf den Editor | spielt bzw. wird geöffnet | |
| H17.15 | Datei ziehen, auf einem Knopf der Taskleiste verweilen | Fenster kommt nach vorn, Ablegen dort möglich | |
| H17.16 | Verknüpfung vom Schreibtisch auf den Papierkorb | Verknüpfung ist weg | |
| H17.17 | Laufwerk (Diskette, CD) vom Schreibtisch auf den Papierkorb | wird ausgeworfen; bei einer Festplatte Hinweis „lässt sich nicht auswerfen“ | |
| H17.18 | Liesmich auf den Papierkorb | Symbol verschwindet, nach Neustart wieder da | |

## 18. Neu in 2.4.5

| Nr. | Prüfung | Erwartet | Ergebnis |
|---|---|---|---|
| H18.1 | Symbol auf dem Schreibtisch auf eine freie Stelle ziehen, neu starten | liegt dort, auch nach dem Neustart; Klick und Doppelklick wirken am neuen Platz | |
| H18.2 | Datei löschen, Papierkorb ansehen; Papierkorb leeren | Papier schaut heraus; nach dem Leeren wieder leer | |
| H18.3 | Doppelklick auf Liesmich | Fenster in der Systemschrift mit Rollbalken: aktuelle Version, Urheber, Lizenz | |
| H18.4 | Musik: in zwei Ordnern je ein Stück mit L aufnehmen, Stückende abwarten | „Liste n/m“, es folgt das nächste Stück der Liste; Klick auf die Anzeige leert | |
| H18.5 | Musikdateien aus dem Explorer auf das Musikfenster ziehen | kommen auf die Liste; spielt nichts, beginnt das erste | |
| H18.6 | Netzwerkkarte verbinden bzw. Kabel ziehen | Sprechblase „Netzwerk verbunden“ / „getrennt“ | |
| H18.7 | Designs > Leiste verbergen | Leiste verschwindet, kommt am unteren Rand und bei offenem Startmenü; Uhr und Netzwerksymbol zeichnen nicht in den Hintergrund | |
| H18.8 | Zubehörfenster (NDA) öffnen | Titelleiste mit Verlauf, Name lesbar, kein Bildfehler (im Emulator nicht geprüft) | |
| H18.9 | Startbild beim Einschalten | zeigt die Build-Nummer dieser Version | |
| H18.10 | Defragmentierung / ScanDisk mit einer ProDOS-Diskette (5,25 und 3,5 Zoll) | echtes Raster statt „Belegung geschätzt“; sonst Fehlernummer notieren | |
| H18.11 | Schach: viele Figuren schlagen lassen oder Stand laden | Zeilen „W:“/„S:“ bleiben im Fenster | |

## 19. Neu in 2.4.7

| Nr. | Prüfung | Erwartet | Ergebnis |
|---|---|---|---|
| H19.1 | Symbol anklicken und sofort ziehen (Schreibtisch und Explorer) | wird gezogen, nicht geöffnet; Doppelklick öffnet weiterhin | |
| H19.2 | Wahltaste-Klick auf den freien Schreibtisch | Menü mit vier Zeilen; Symbole aufräumen setzt alle Plätze zurück; Klick daneben oder Taste schließt | |
| H19.3 | Wiedergabeliste füllen, neu starten, Stück spielen | „Liste n/m“ ist wieder da | |
| H19.4 | Arbeitsplatz: Diskette oder CD auf den Papierkorb ziehen | wird ausgeworfen; bei Festplatte Fehlermeldung | |
| H19.5 | Ordner AUTOSTART mit einem Text und einem Musikstück anlegen, neu starten | Editor mit dem Text, Musik spielt | |
| H19.6 | ScanDisk und Defragmentierung mit einer ProDOS-Diskette, mehrmals Start | echte Zahlen (Ordner, Dateien), keine Scheinfehler; sonst „nicht lesbar: $xxxx“ notieren | |


## 20. Neu in 2.4.8

| Nr. | Prüfung | Erwartet | Ergebnis |
|---|---|---|---|
| H20.1 | Kopie einer fast vollen, zerstückelten ProDOS-Diskette defragmentieren | am Ende alles Belegte hintereinander (dunkelblau), frei nur am Schluss; ScanDisk danach fehlerfrei; Dauer notieren | |
| H20.2 | Dabei die Karte beobachten | teilweise gefüllte Kästchen sofort sichtbar, nicht erst am Ende | |
| H20.3 | Defragmentieren mit Esc abbrechen, danach ScanDisk | keine Fehler, alle Dateien lesbar | |
| H20.4 | ScanDisk: nach dem Ergebnis noch einmal Start | Fenster wird sauber neu aufgebaut; bei Disketten Legende „nicht vorhanden“ | |
| H20.5 | Miniplayer: Lautstärkeregler anklicken und ziehen | Lautstärke folgt | |
| H20.6 | Schach: Zug des Rechners | gelber Rahmen blinkt einige Sekunden, dann weg | |
| H20.7 | Etwas in den Papierkorb legen; Beenden | eigenes Bild für den vollen Papierkorb; Bild blendet aus | |

## 21. Neu in 2.4.9

| Nr. | Prüfung | Erwartet | Ergebnis |
|---|---|---|---|
| H21.1 | Defragmentieren einer Festplatten-Partition (Kopie!), „A = ausführlich“ | Frage S/A erscheint; am Ende alles Belegte hintereinander; ScanDisk danach fehlerfrei; Dauer und angezeigte Restzeit notieren | |
| H21.2 | Dasselbe mit „S = schnell“ | wie bisher; Restzeit wird angezeigt | |
| H21.3 | DOS-3.3-Diskette (Kopie!) im Laufwerksfenster wählen, Defragmentieren | Diskette steht zur Wahl; Meldung „DOS 3.3: n Dateien, m Blöcke neu geschrieben“; alle Programme laufen danach; unter DOS 3.3 zeigt CATALOG dieselben Dateien | |
| H21.4 | Hex-Betrachter: Datei markieren, öffnen; D für Laufwerke | Inhalt stimmt; Blättern ohne Absturz; bei leerem Laufwerk Fehlernummer | |
| H21.5 | Diskette kopieren mit zwei Laufwerken und mit einem (Wechsel) | Kopie startet und ist inhaltsgleich; Aufforderungen zum Wechseln erscheinen; Zahl der Wechsel notieren | |
| H21.6 | Stoppuhr 1 Minute gegen eine echte Uhr; Wecker 1 Minute | Abweichung unter 1 s; drei Töne und Sprechblase | |
| H21.7 | Snake | flüssig spielbar; Geschwindigkeit notieren | |
| H21.8 | CoGS-Karte: Technik (mit Karte) | Angaben plausibel; mit älterer Firmware nur die Grundzeile; danach laufen Browser und Messenger weiter | |
| H21.9 | Fensterschatten ein, Fenster verschieben, schließen, „mit Inhalt ziehen“ | keine Schattenreste | |
| H21.10 | Zeiger wechseln, dann etwas Langes starten (Sanduhr) | Sanduhr sitzt richtig auf jedem Zeiger | |
| H21.11 | Schreibtisch-Minis eine Stunde laufen lassen | Uhrzeit stimmt, kein Flackern, Spiele und Musik ungestört | |
| H21.12 | Explorer am linken und rechten Rand loslassen | halber Bildschirm; Maximieren stellt zurück | |

## 22. Neu in 2.4.10

| Nr. | Prüfung | Erwartet | Ergebnis |
|---|---|---|---|
| H22.1 | Kopie einer Diskette/Partition mit Unterverzeichnissen defragmentieren (ausführlich) | keine Lücke mehr vor dem letzten belegten Block; alle Ordner und Dateien erreichbar; ScanDisk fehlerfrei; nach Neustart lädt alles | |
| H22.2 | DOS-3.3-Diskette, Defragmentieren, Return | Karte zeigt schon bei der Rückfrage die echte Belegung (280 Kästchen) | |
| H22.3 | Tetris | spielbar, Geschwindigkeit steigt mit der Stufe; Tempo notieren | |
| H22.4 | Kopie einer Partition defragmentieren, bis etwas verschoben wurde | Meldung „Der Datenträger wurde neu geordnet“, nach Tastendruck Neustart; danach alle Ordner da, keine GS/OS-Meldung „may be damaged“ | |
| H22.5 | MEGAMIX90II.MOD spielen | klingt klar (nicht dumpf), kein Stottern; Becken und Snare vergleichen mit einem anderen Player | |
| H22.6 | Zwei Abbilder mit demselben Datenträgernamen einhängen, Arbeitsplatz öffnen | der Name erscheint nur einmal, Hinweis-Blase einmal je Sitzung | |
| H22.7 | Task-Manager offen lassen, dabei eine große Datei kopieren | Verlauf steigt beim Kopieren, fällt im Leerlauf; Leerlaufwert notieren | |
| H22.8 | Stoppuhr starten, anderes Fenster davor, Fenster schließen, wieder öffnen | Anzeige läuft hinten sekundenweise weiter; nach dem Öffnen stimmt die Zeit | |
| H22.9 | CoGS-Seite: Schieber der Laufleiste ziehen | Seite folgt | |
| H22.10 | GS/OS-Meldung provozieren (Diskette beim Lesen auswerfen), Maus bewegen | keine Zeiger- oder Sanduhrspuren auf der Meldung, danach sauberes Bild | |
| H22.11 | Textdatei im Editor | schmale Buchstaben (i, l) stehen mittig, Spalten bleiben gerade | |
| H22.12 | (2.4.11) Großes Stück mit gestreamten Samples (A2NDREALITY.S3M) ganz durchspielen, danach die Jukebox eine Stunde laufen lassen | kein „Unclaimed Sound Interrupt 08FF“, kein Hänger | |
| H22.13 | (2.4.11) Schiffe versenken gegen den Computer, Ton an | nach einem Fehlschuss des Computers ist man selbst dran | |
| H22.14 | (2.4.11) Schach: Schach bieten | roter Rahmen um das Feld des Königs, verschwindet nach dem nächsten Zug | |
| H22.15 | (2.4.11) Klänge in Minesweeper, Snake, Tetris, Flipper, Abfahrt, Schach | Klang zum Ereignis; Spiel stockt dabei nicht spürbar; Ton aus in den Einstellungen schaltet sie ab | |
| H22.16 | (2.4.12) A2NDREALITY.S3M: Taste I im MOD-Player, dann durchspielen | Blase nennt verkleinert/gestreamt; kein Einfrieren; Klang notieren | |
| H22.17 | (2.4.12) Breakout und Snake am echten Rechner | flüssig genug? Schritte je Sekunde notieren | |
| H22.18 | (2.4.12) Paint: am Titel ziehen | Fenster bleibt stehen, Zeichnen geht weiter | |
| H22.19 | (2.4.12) Reversi, Vier gewinnt, 2048, Memory, Sudoku, Umrechner, Adressbuch, Weltzeit je einmal öffnen und bedienen | kein Bildfehler, Eingaben wirken | |
| H22.20 | (2.4.12) Klavier: Tasten A S D F G H J K und W E T Z U | Töne in der richtigen Reihenfolge, Verzögerung je Ton notieren | |
| H22.21 | (2.4.12) Sokoban: Level 1 lösen, U, R, N | flüssig, keine Reste beim Schieben | |
| H22.22 | (2.4.12) Uhr eine Stunde offen lassen | Zeiger folgen der Uhr in der Taskleiste | |
| H22.23 | (2.4.12) Zwei ProDOS-Datenträger gleichen Namens einhängen (Kopie!), Arbeitsplatz öffnen | Frage erscheint; nach „Umbenennen“ Neustart, danach beide sichtbar, Inhalt unverändert | |
| H22.24 | (2.4.12) MOD-Player: Kästchen Streamen an/aus, Stück neu starten | Anzeige S… bzw. S- in der Zeile Lautstärke | |
| H22.25 | (2.4.12) Start mit der neuen Bank: freien Speicher im Systemmonitor notieren, alle Programme einmal öffnen | Start ohne Fehlermeldung; Sokoban, Galgenmännchen, Aufgaben, Klavier, Uhr laufen (sie liegen in der neuen Bank) | |
| H22.26 | (2.4.12) Labyrinth spielen | Schritte flüssig, keine Reste hinter Figur und Verfolgern, Pause wenn ein anderes Fenster vorn liegt | |
| H22.27 | (2.4.12) Mahjong: Paare wegnehmen, H, M | nur freie Steine wählbar, H färbt ein Paar gelb | |
| H22.28 | (2.4.12) Tabelle: Zahlen mit Komma eingeben, schließen, öffnen | Summen stimmen, Inhalt bleibt | |
| H22.29 | (2.4.12) Hardwaretest 1: Testbilder am CRT | Farbbalken sauber getrennt, Gitter gerade, Flächen ohne Flecken | |
| H22.30 | (2.4.12) Hardwaretest 2: Speicher ganz durchlaufen lassen | Zahl der Bänke passt zum freien Speicher, 0 Fehler, danach läuft alles weiter | |
| H22.31 | (2.4.12) Hardwaretest 3: Joystick bewegen, Knöpfe drücken | Werte folgen dem Hebel (0–255), Knöpfe 0/1 | |
| H22.32 | (2.4.12) Hardwaretest 4: eine Diskette und eine Festplatte lesen | läuft bis zum letzten Block, 0 Fehler bei gutem Datenträger | |
| H22.33 | (2.4.12) Bildschirmschoner (1 Minute einstellen, siebenmal abwarten) | Zeichenregen, Feuerwerk, Schneefall erscheinen im Wechsel, Taste beendet | |
| H22.34 | (2.4.12) Große S3M mit „Streamen“ an und aus | an: voller Klang (Verzögerungen notieren), aus: dumpfer | |
| H22.35 | (2.4.12) Hardwaretest 5: Werte notieren | ROM-Version stimmt mit dem Rechner, Summe notieren; Takt etwa 2,8 MHz (ohne Beschleuniger); Zeilenzähler „ja“; Uhr läuft | |
| H22.36 | (2.4.12) Hardwaretest 5, Taste K (Musik aus) | Klang-RAM: 0 Fehler; danach spielt der MOD-Player wieder normal | |
| H22.37 | (2.4.12) Hardwaretest 5 nach dem Laden eines großen S3M | Zeile „Streamen“: Bytes in 3 Bildern und Kanäle notieren | |
