# GS/OS95 – Benutzerhandbuch

*Version 2.18 · Build 2.4.12 · Erstellt von Marc Golombeck · Lizenz: GPLv3*
*English version: [Manual.md](Manual.md) · Druckfassung mit Bildern (englisch): [GSOS95_User_Manual_Build_v2.4.12.pdf](GSOS95_User_Manual_Build_v2.4.12.pdf)*

GS/OS95 ist eine Oberfläche im Stil von Windows 95 für den Apple IIgs. Sie ersetzt den Finder von GS/OS
und bringt Startmenü, Taskleiste, Explorer, Papierkorb, einen Webbrowser, ein Terminal und eine Reihe
kleiner Programme mit.

![Startbild](screenshots/boot.png)

> **Neu in dieser Version**
> - **2.4.12:** **Neue Programme:** Reversi und Vier gewinnt (gegen den Computer oder zu zweit, Taste 2), 2048, Memory, Sudoku, Breakout, Umrechner, Adressbuch, Weltzeit. Start > Programme hat eine sechste Gruppe **Denkspiele**. **Bestwerte** für Snake, Tetris, 2048, Memory, Flipper und Breakout werden gespeichert. **MOD-Player:** Taste I zeigt, wie das Stück gespielt wird (verkleinert, gestreamt, geteilt), Taste T schaltet das Streamen aus oder an. **Paint:** Das Fenster steht fest (verschoben hing das Programm). **CD-Titel:** Antwortet der Server nicht, wird einmal ein zweiter versucht. Klänge auch in Solitär, Hearts und den neuen Spielen. **Noch mehr Programme:** Sokoban (fünf Level, U nimmt einen Zug zurück) und Galgenmännchen unter Denkspiele; Aufgaben (Liste zum Abhaken), Klavier (eine Oktave, Tasten A–K und W E T Z U oder Maus) und Uhr (Zeiger) unter Werkzeuge. **Adressbuch:** M schreibt eine E-Mail an den gewählten Eintrag. **MOD-Player:** Kästchen „Streamen“ rechts neben − und +. **Gleichnamige Datenträger:** GS/OS95 bietet an, den zweiten umzubenennen (Name + „.2“, nur ProDOS; danach Neustart). Fehler behoben: „Antworten“ auf eine E-Mail zeigte wirren Text, wenn der Editor noch nicht offen war. **Dritte Runde:** Labyrinth (Spiele; alle Punkte fressen, zwei Verfolger, drei Leben), Mahjong (Denkspiele; 84 Steine, H zeigt ein Paar, M mischt den Rest) und Tabelle (Extras; vier Spalten, zwölf Zeilen, Summe je Spalte, wird gespeichert). GS/OS95 belegt dafür eine weitere Speicherbank (64 KB). **Breakout:** vier Mauer-Muster im Wechsel (voll, Schachbrett, Pyramide, Säulen). **Adressbuch:** 48 statt 24 Einträge. **Hardwaretest** (Systemprogramme): 1 Testbilder im Vollbild (Farbbalken, Gitter, Farbflächen), 2 Speichertest über alle freien Bänke, 3 Eingabe (Tastencode, Maus, Joystick), 4 Laufwerk (liest jeden Block, zählt Lesefehler, schreibt nichts). **Drei neue Bildschirmschoner:** Zeichenregen, Feuerwerk, Schneefall (wechseln mit den vier bisherigen). **MOD-Player:** Dateiliste nach dem Alphabet (Ordner zuerst); alle großen Samples werden wieder gestreamt (höchstens vier bis acht Kanäle zugleich) – das klingt besser als verkleinert; die Marken V/S stehen jetzt hinter dem Dateinamen. **Vier gewinnt** denkt zwei Züge voraus und fällt nicht mehr auf Doppeldrohungen herein. Labyrinth und Sokoban bauen das Fenster je Schritt ganz neu auf (am echten System blieb sonst nur ein Teil stehen). **Hardwaretest, Taste 5 „Chips und ROM“:** ROM-Version (01 oder 3) mit Summe über das ganze ROM, gemessener Prozessortakt, Zeilenzähler des Bildchips, laufende Uhr, Test des Klang-RAMs (Taste K, nur ohne Musik) und der Messwert, nach dem der MOD-Player das Streamen begrenzt. Weitere Prüfungen im Hardwaretest: Takt auch im langsamen Modus (schaltet der Rechner auf 1 MHz?), Bildwechsel je Sekunde (50 oder 60), Sondertasten in der Eingabe (S C L K O A), Rahmenfarben bei den Testbildern, Lesetempo des Laufwerks in KB/s. **Fenster im Hintergrund leben weiter:** Task-Manager, MOD-Player, Uhr und Weltzeit werden auch dann aufgefrischt, wenn ein anderes Fenster vorn liegt (reihum, eines je Sekunde). Hardwaretest außerdem: Graustufen-Bild, Speichertest mit Adressmuster und Anzeige „gesamt/frei“, Tonleiter über den Klangchip (T) und Lautsprecher-Test (B). Fehler behoben: Fenster, die sich selbst auffrischen, malten ihre Ränder über das offene Startmenü; das gelbe Schild wurde von einem neu gezeichneten Fenster halb überdeckt; das erste Stück nach dem Start wurde manchmal verkleinert statt gestreamt gespielt. Das gelbe Hinweisschild bleibt jetzt ruhig über den Fenstern stehen (es wird beim Neuaufbau mitgezeichnet). Der MOD-Player prüft schon beim Öffnen, ob gestreamt werden kann.
> - **2.4.11:** **Musik:** Der Absturz „Unclaimed Sound Interrupt 08FF“ beim Spielen großer Stücke (gestreamte Samples, echter Rechner) ist behoben – eine verspätete Meldung des Klangchips wurde an das System weitergereicht statt selbst erledigt. Sehr große Stücke: Der Player misst beim Laden, wie viel dieser Rechner streamen kann, und verkleinert den Rest – ein Stück mit 16 gestreamten Samples ließ den Rechner sonst einfrieren. **Schiffe versenken:** Der Computer schoss bei eingeschaltetem Ton endlos weiter – behoben. **Schach:** roter Rahmen um den König im Schach. **Klänge in den Spielen** (Minesweeper, Solitär, FreeCell, Spider, Schach, Snake, Tetris, Flipper, Abfahrt); der Ton-Schalter in den Einstellungen gilt auch hier.
> - **2.4.10:** **Defragmentieren** verschiebt jetzt auch die Blöcke von **Unterverzeichnissen** – „ausführlich“ (und jede Diskette) wird damit wirklich lückenlos. Bei **DOS-3.3-Disketten** zeigt die Karte schon bei der Rückfrage die echte Belegung. Neues Spiel: **Tetris** (Pfeile schieben und drehen, Leertaste lässt fallen, P Pause). Der Menüpunkt „Weitere Programme“ ist weg: die neuen Programme stehen mit eigenen Symbolen in den Untermenüs – Stoppuhr unter Werkzeuge, Hex-Betrachter und Diskette kopieren unter Systemprogramme, Snake und Tetris unter Spiele, CoGS-Karte unter Extras. Nach einem Lauf, der etwas verschoben hat, **startet GS/OS95 neu** (Meldung, Taste) – GS/OS merkt sich gelesene Blöcke und würde Ordner sonst an der alten Stelle suchen; nach dem Ordnen einer DOS-3.3-Diskette bitte die Diskette neu einlegen. **Musik:** Samples knapp über einer Zweierpotenz werden auf zwei Tabellen des Klangchips verteilt, lange Schleifen leicht gestaucht – Stücke wie MEGAMIX90II (42 KB) passen damit unverändert ins Klang-RAM und werden nicht mehr halbiert (dumpf) oder gestreamt. Das Fenster heißt jetzt **MOD-Player** und trägt ein Notensymbol. **Gleichnamige Datenträger** (zwei Abbilder mit demselben Namen, oder dieselbe Platte über zwei Treiber) werden nur noch einmal angezeigt, mit Hinweis – GS/OS erreicht über den Namen ohnehin nur den ersten. **Task-Manager:** Verlauf der Auslastung (44 Sekunden). **Stoppuhr/Kurzzeitwecker** laufen im Hintergrund und bei geschlossenem Fenster weiter. Im **Editor** stehen schmale Zeichen mittig in ihrer Zelle. Das geöffnete Laufwerk behält im Ordnerbaum sein Symbol. Die Laufleiste der CoGS-Seitenansicht lässt sich ziehen; Reste von Sanduhr und Zeiger (rechter Rand, über Meldungen von GS/OS) sind behoben.
> - **2.4.9:** **Defragmentieren:** auf Festplatten fragt es nach „N“ noch **S = schnell / A = ausführlich**. Ausführlich schiebt alles lückenlos zusammen (auch Dateien über 128 KB) und kann Stunden dauern; rechts in der Statuszeile steht bei beiden eine geschätzte **Restzeit** für den laufenden Schritt. **DOS-3.3-Disketten** (140 KB) werden jetzt ebenfalls defragmentiert – dabei wird die Diskette im Speicher neu angeordnet, geprüft und zurückgeschrieben; ein Abbruch während des Zurückschreibens kann sie beschädigen, also vorher sichern. **Neue Programme** unter Start > Programme > Extras > **Weitere Programme**: Hex-Betrachter (markierte oder aufs Fenster gezogene Datei, mit D die Blöcke eines Laufwerks), Diskette kopieren (auch mit einem Laufwerk), Stoppuhr und Kurzzeitwecker, Snake, CoGS-Karte: Technik (Temperatur, Spannung, Laufzeit, Seriennummer, letzte TLS-Verbindung – je nach Firmware). **Optik** im Schreibtisch-Menü (Wahltaste-Klick auf den freien Schreibtisch): Fensterschatten, drei Mauszeiger, Schreibtisch-Minis (Datum, Uhrzeit, freier Speicher, Musik). Ein Explorer-Fenster, das am linken oder rechten Bildschirmrand losgelassen wird, füllt die Bildschirmhälfte; die Maximieren-Schaltfläche stellt die alte Lage wieder her.
> - **2.4.8:** **Defragmentieren schiebt jetzt wirklich zusammen** (Disketten bis 800K): Lücken werden von vorn geschlossen, indem die Datei dahinter Block für Block nachrückt – auch wenn nirgends mehr Platz am Stück frei ist. Dateien, die danach noch in Stücken liegen, werden über den freien Bereich am Ende zusammengeführt. Am Ende steht alles hintereinander, der freie Platz am Schluss. Die Karte zeigt schon während des Laufs für jedes Kästchen den wahren Zustand (frei, teilweise, belegt). Esc bricht jederzeit ab; nach jedem einzelnen Schreibzugriff ist die Diskette heil. ScanDisk: zweiter Start baut das Fenster sauber neu auf; Legende für die hellgrauen Kästchen („nicht vorhanden“ – die Diskette ist kleiner als die Karte). Miniplayer: der Lautstärkeregler lässt sich anklicken und ziehen. Schach: der letzte Zug des Rechners blinkt ein paar Sekunden als gelber Rahmen und verschwindet dann. Voller Papierkorb mit eigenem Bild, Ausblenden beim Beenden, „Fenster stapeln“ im Schreibtisch-Menü.
> - **2.4.7:** Wer ein Symbol anklickt und gleich danach zieht, zieht es – der Doppelklick zählt erst beim Loslassen ohne Bewegung. **Wahltaste-Klick auf den freien Schreibtisch** öffnet ein Menü: Symbole aufräumen (holt auch Liesmich zurück), Datum und Uhrzeit, Designs, Liesmich. Die Wiedergabeliste der [Musik](#musik) bleibt über den Neustart erhalten. Ein Laufwerk lässt sich auch aus dem Fenster Arbeitsplatz auf den Papierkorb ziehen und wird ausgeworfen. **Autostart:** Liegt im Hauptverzeichnis des Startlaufwerks ein Ordner `AUTOSTART`, öffnet GS/OS95 nach dem Start das erste Textdokument darin im Editor und spielt das erste Musikstück. ScanDisk und Defragmentierung auf Disketten: Ein fehlgeschlagener erster Lesezugriff wurde als Fehler des Datenträgers gezählt (0 Ordner, viele „verlorene“ Blöcke). Jetzt wird bis zu dreimal gelesen; bleibt es dabei, steht „Datenträger nicht lesbar“ mit der Fehlernummer da. Nach dem Reparieren ist der Balken voll, und ohne Änderung heißt es „Kein Fehler mehr, nichts geändert“.
> - **2.4.6:** Fehlerbehebungen. **Liesmich** hat wieder ein eigenes Fenster in der Systemschrift, jetzt mit Rollbalken (Pfeiltasten, Leertaste = eine Seite); die Textdatei `LIESMICH` bleibt auf dem Laufwerk. Das Startbild zeigt wieder die richtige Build-Nummer. Musikfenster: kein grauer Balken mehr rechts neben dem Rahmen. Schach: Die Zeile der geschlagenen Figuren bleibt im Fenster (mehrere Bauern stehen als Zahl, „3P“). ScanDisk/Defragmentierung: Lesen wird dreimal versucht; lässt sich ein ProDOS-Datenträger nicht lesen, steht die Fehlernummer da.
> - **2.4.5:** Schreibtisch: Symbole lassen sich frei verschieben (auf eine freie Stelle ziehen; die Plätze bleiben gespeichert). Der Papierkorb zeigt Papier, sobald etwas darin liegt. **Liesmich** zeigt Version, Urheber, Lizenz und Mitwirkende (seit 2.4.6 im eigenen Fenster; dieselben Angaben stehen in der Textdatei `LIESMICH` im Hauptverzeichnis des Startlaufwerks). [Musik](#musik): Wiedergabeliste über mehrere Ordner – im Musikfenster **L** drücken oder Stücke aus dem Explorer daraufziehen (bis 16 Stücke); neben der Lautstärke steht „Liste 2/5“, ein Klick darauf leert sie; am Stückende geht es nach der Liste weiter. Eine Sprechblase meldet, wenn das Netzwerk verbunden oder getrennt wird. Designs > **Leiste verbergen**: Die Taskleiste verschwindet, wenn die Maus sie verlässt, und kommt am unteren Rand wieder. Zubehörfenster haben den gerasterten Titelverlauf.
> - **2.4.4:** Tipp des Tages ist ab Werk eingeschaltet (abschalten: Kästchen im Fenster oder Designs > Tipps). Fehler behoben: Klickte man auf Start, während dort das gelbe Schild stand, blieb unter dem Menü eine Spalte Hintergrund stehen. Neu: kleines Programmsymbol in jeder Titelleiste und in den Knöpfen der Taskleiste. Explorer: drei Knöpfe in der Menüzeile (Ansicht wechseln, Löschen, Eigenschaften) mit Hinweisschildern; die Menüs lassen sich mit Wahltaste + unterstrichenem Buchstaben öffnen (D, B, A, H); die Statuszeile zeigt die Größe der markierten Dateien. Apfel-Tab: solange die Apfeltaste gehalten wird, steht eine Leiste mit allen Fenstern in der Bildmitte, jedes weitere Tab wählt das nächste, Loslassen holt es nach vorn. Beim Maximieren und Wiederherstellen wandern Rahmen. [Musik](#musik): Spielzeit rechts neben der Lage; wechselt die Jukebox das Stück, während ein anderes Fenster vorn ist, nennt eine Sprechblase über dem Infobereich den Namen; der kleine Spieler über der Note hat einen Lautstärkeregler. Ziehen und Ablegen: beim Ziehen wandert der Umriss eines Symbols mit, das Ziel unter der Maus (Ordner, Laufwerk, Papierkorb) bekommt einen Rahmen; Wahltaste beim Loslassen kopiert statt zu verschieben; eine Datei auf einem Programmfenster abgelegt wird dort geöffnet (Editor: als Text, Musik: spielt); eine Datei auf dem freien Schreibtisch abgelegt wird zur Verknüpfung; wer beim Ziehen auf einem Knopf der Taskleiste verweilt, holt dessen Fenster nach vorn. Auch die Symbole auf dem Schreibtisch lassen sich ziehen: Verknüpfung auf den Papierkorb entfernt sie, Laufwerk auf den Papierkorb wirft es aus, Liesmich auf den Papierkorb nimmt es bis zum nächsten Start vom Schreibtisch. GS/OS95 braucht jetzt 64 KB mehr Speicher (ein weiterer Programmteil).
> - **2.4.2:** Mehr Komfort. Explorer: ruht die Maus auf einem abgeschnittenen Dateinamen, zeigt ein gelbes Schild den ganzen Namen; eine Buchstabentaste springt zum nächsten Eintrag mit diesem Anfang; von einem freien Platz aus lässt sich mit gedrückter Maustaste ein Rahmen um mehrere Symbole aufziehen. Programmfenster öffnen sich wieder dort, wo sie zuletzt standen (bis zum Neustart). [Musik](#musik): dünne Fortschrittslinie unter der Anzeige, ein Klick darauf springt im Stück; das Balken-Spektrum flackert nicht mehr. Die Spur der Rollbalken ist überall gerastert. Neu: **Tipp des Tages** – unter Designs den Schalter „Tipps“ einschalten, dann erscheint nach jedem Start ein Tipp (ab Werk aus).
> - **2.4.1:** Fehler behoben: Verschwand die Sanduhr, blieb manchmal ein Fleck aus Punkten des alten Hintergrunds im Fenster stehen. Musikstücke (.MOD, .S3M, .XM, MOD.name) haben im Explorer ein eigenes Bild mit blauen Noten. [Musik](#musik): der Modus „Alle“ heißt jetzt **Jukebox** – einen Ordner markieren und „Spielen“ wählen spielt in diesem Modus (oder bei „Zufall“) den ganzen Ordner Stück für Stück; neue vierte Ansicht **Punkte**: das Spektrum als Leuchtpunkte in 49 Spalten mit Spitzenanzeige. Rollbalken rollen weiter, solange die Maustaste auf einem Pfeil oder in der Spur gehalten wird (Explorer, Browser, Musikliste, GS Messenger).
> - **2.4.0:** Neues Aussehen der Oberfläche. Titelleisten haben einen gerasterten Farbverlauf (aktiv von der Titelfarbe zu einer helleren, inaktiv von Dunkelgrau zu Grau; passt sich jedem Farbschema an). Fenster klappen mit wandernden Rahmen auf und zu, beim Verkleinern wandert der Rahmen zum Knopf in der Taskleiste und beim Wiederherstellen zurück. Die Musikliste hat einen richtigen Rollbalken mit Pfeilen, Spur und ziehbarem Schieber. Der Standardknopf eines Dialogs (OK, Ja) hat einen schwarzen Rahmen und einen gepunkteten Fokusrahmen. Im Startmenü sind die Kennbuchstaben unterstrichen und als Tasten nutzbar (P, D, Z, E, H, A, B), der Streifen links hat einen Verlauf. Der Knopf des aktiven Fensters in der Taskleiste ist gerastert. Ruht der Mauszeiger kurz auf Start, einem Schnellstart-Symbol, einem Fensterknopf, der Note, dem Netzwerksymbol oder der Uhr, erscheint ein gelbes Schild mit einem Hinweis (über der Uhr das Datum, über einem Fensterknopf der ganze Titel). Unter [Designs](#designs) gibt es vier neue Schalter: Animation, Inhalt ziehen (Fenster beim Verschieben mit Inhalt statt nur als Rahmen – auf einem unbeschleunigten IIgs langsam), Hinweise und Klänge (aus, nur Meldungen, alle: kurze Töne beim Öffnen, Schließen und bei Meldungen).
> - **2.3.1:** Die Pegelanzeige im Musikfenster hat einen gerasterten Farbverlauf von Dunkelgrün bis Rot.
> - **2.3.0:** Große Musikstücke klingen klar: Samples, die nicht in die 64 KB des Klangchips passen, bleiben in voller Qualität im Hauptspeicher und werden beim Spielen stückweise nachgeladen (Streaming, nach dem Vorbild von NinjaTrackerPlus). Hinter „Lautstärke“ steht dann z. B. „S4“ – vier Samples werden gestreamt. Das kostet Rechenzeit; solange ein solches Stück spielt, bleiben die Klänge der Oberfläche stumm. Der Takt kommt jetzt aus dem Klangchip und läuft auch bei 60 Hz gleichmäßig. Kommt dessen Unterbrechung nicht an, spielt der Player wie in 2.2.9 (verkleinerte Samples, Takt am Bildwechsel). Die Pegelanzeige hat fünf Farbstufen. Der Defragmentierer nennt bei einem Abbruch Art, Block und Fehlernummer.
> - **2.2.9:** Musik klingt sauberer. XM-Dateien spielen mit Lautstärke-Hüllkurven, „Note aus“ und den Befehlen der Lautstärkespalte; Gleiten und Arpeggios treffen die richtige Tonhöhe. Schleifen werden beim Laden mit Zwischenwerten in den Klang-Speicher gelegt (weniger Rauschen), kurze Schleifen brummen nicht mehr. Zu große Stücke: Es fehlt kein Instrument mehr – der Klangchip hat nur 64 KB, zu große Samples werden deshalb verkleinert (gemittelt, bis auf 1/128), doppelte und nie gespielte Samples belegen keinen Platz. Bei 50 Hz Bildwechsel läuft der Takt genau; die Lautstärke springt nicht mehr.
> - **2.2.8:** Musik spielt Module mit bis zu 12 Kanälen (MOD-Kennungen 10CH und 12CH, XM und S3M mit mehr als 8 Kanälen); die Balkenanzeige zeigt so viele Säulen, wie das Stück Kanäle hat (1–9, A, B, C). XM klingt nicht mehr schief: Töne außerhalb der drei MOD-Oktaven werden nicht mehr um Oktaven umgeklappt (über fünf Oktaven Umfang), hohe Töne kurzer Wellenformen stimmen, Gleiten und Vibrato sind auf die XM-Tonhöhenrechnung umgerechnet
> - **2.2.7:** Sanduhr überarbeitet: Der Mauszeiger bleibt beweglich, während GS/OS95 arbeitet. Ist es länger als eine halbe Sekunde beschäftigt oder greift es anhaltend auf Laufwerke zu, wird er zur drehenden Sanduhr (blauer Sand) und bleibt es mindestens eine Sekunde, damit nichts flackert. Auch bei ScanDisk, Defragmentieren und anderen langen Arbeiten bleibt die Sanduhr an der Mausposition sichtbar
> - **2.2.6:** Sanduhr: Ist GS/OS95 länger als eine halbe Sekunde beschäftigt (Laden, Kopieren, Netz, Laufwerke abfragen), dreht sich an der Stelle des Mauszeigers eine Sanduhr, bis wieder Eingaben angenommen werden
> - **2.2.5:** ScanDisk-Reparatur sicherer: Ist beim Reparieren ein Block nicht lesbar, gibt R keine Blöcke mehr frei und trägt bei der betroffenen Datei keine falsche Blockzahl ein; ein Ordner, der auf sich selbst verweist, lässt die Reparatur nicht mehr endlos laufen
> - **2.2.4:** Unterstützung der Netzwerkkarte CoGS (Beitrag von Rob Perissi): Systemsteuerung > CoGS, CoGS-Seite im Netzwerk-Dialog, Netzwerkbefehle in der MS-DOS-Eingabeaufforderung, Webseiten über die Karte (CoGS Web), Uhrzeit von der Karte; Strg-N zeigt jetzt den richtigen Browser-Reiter; eine Webseite kann den Browser nicht mehr auf einen about:-Befehl oder ein FTP-Hochladen umleiten
> - **2.2.3:** Mauszeiger hinterlässt beim Neuzeichnen keine Reste mehr (Fehler aus 2.2.1 auf GSSquared/echter Hardware: Bildschnipsel, falsch gezeichnetes Startmenü); geöffnete Programmgruppe im Startmenü verschwindet beim Klick daneben
> - **2.2.2:** GS Messenger sendet und empfängt Dateien; Defragmentieren schiebt die Platte lückenlos zusammen, Balken folgt der Arbeit; Systemsteuerung > Beschleuniger mit allen Einstellungen von AppleSqueezer, ZipGS und (neu) TransWarp GS
> - **2.2.1:** GS Messenger: Verlauf mit 100 Zeilen zum Zurückblättern (Pfeiltasten, Bildlaufleiste), Umbruch an Wortgrenzen, 30 Smileys mit Auswahlknopf, Emojis von PC/Handy werden Bildchen; Smileys gingen unter GSSquared nicht (dort kam der Prozessor im Dezimalmodus an – GS/OS95 schaltet ihn jetzt selbst aus); die blinkende Eingabemarke lässt den Mauszeiger nicht mehr flackern
> - **2.2.0:** Messenger: verbindet sich der eigene Socket 2 der Uthernet II nicht (so in GSSquared), nimmt er Socket 0 – solange teilt er sich die Verbindung mit dem Browser
> - **2.1.99:** Klick auf ein verdecktes Fenster holt es auch dann nach vorn, wenn Minesweeper oben ist; Mauszeiger wird beim Zeichnen nur noch kurz für die Fläche versteckt, die ihn trifft (kein Flackern bei laufender Musik); Messenger zeigt die Anmeldeschritte und Fehlernummern, blinkende Eingabemarke
> - **2.1.98:** Neues Programm [GS Messenger](#gs-messenger): Sofortnachrichten über IRC (irc.libera.chat, Kanal #gsos95) mit Kontaktliste, Status, Gesprächsfenstern, Smileys, Anstupsen und „ist jetzt online“; Musikwiedergabe braucht nur noch gut halb so viel Rechenzeit (bei 2,8 MHz kein Leiern mehr durch verlorene Takte)

<details>
<summary><b>Frühere Änderungen (2.1.47 bis 2.1.97)</b></summary>

- **2.1.97:** S3M/XM: die Lautstärkespalte geht nicht mehr verloren (vorher klangen z. B. INSIDEOUT.S3M zerhackt), Fortschrittsbalken beim Umsetzen, Umsetzen schneller; Schach mit den Stufen Anfänger und Meister; jedes Programm im Startmenü mit eigenem Symbol; Mauszeiger flackert bei Musik nicht mehr; Defragmentieren zeigt die Arbeit in der Karte und meldet „schon defragmentiert“
- **2.1.96:** Musik spielt auch Scream-Tracker-3- (.S3M) und FastTracker-2-Module (.XM): sie werden beim Laden in ein MOD umgesetzt (bis 8 Kanäle, 31 Instrumente)
- **2.1.95:** Schach mit Umwandlungswahl, Eröffnungsbuch und Remis (Wiederholung, 50 Züge); Zufallswiedergabe spielt jedes Stück einmal; Defragmentieren prüft jeden Schreibvorgang; behoben: Absturzgefahr beim Sichern/Laden im Schach und im Fortschrittsbalken von ScanDisk/Defragmentieren (2.1.92–2.1.94); neue Testliste für echte Hardware
- **2.1.94:** ScanDisk liest beliebig viele Ordner (vorher höchstens 192, danach falsche „verlorene Blöcke“), meldet „Nicht alles gelesen“ ehrlich und fragt vor R und Defragmentieren jedes Mal nach einer Sicherung; Player merkt Ansicht und Lautstärke; 1,75 KB mehr Klangspeicher; Schach mit Zugliste, geschlagenen Figuren, Sichern und Laden
- **2.1.93:** Fehler behoben, der bei laufender Musik ScanDisk/Defragmentieren und andere Programme stören konnte (Datenträger beschädigt); Fortschrittsbalken von ScanDisk und Defragmentieren folgt der echten Arbeit; Spektrum zusätzlich zu den Balken (Taste S, Knöpfe Ansicht und +Spektrum); kleiner Player blendet den großen aus; graue Note, wenn nichts spielt
- **2.1.92:** MOD-Klang verbessert (Instrument ohne Note, Klangspeicher dichter gepackt, alle 32 Oszillatoren), Spektrum im Player (Taste O), Live-Anzeige malt nicht mehr in verdeckte Fenster, Note im Infobereich immer da, Schach mit Stufen und Zurück, 4 neue Farbschemata und 7 Hintergrundbilder, Laufwerkswahl in ScanDisk und Defragmentierung
- **2.1.91:** schnellere Live-Anzeige des Players, schnellerer Schachcomputer, Vergleich zeigt nur Änderungen mit Umgebung
- **2.1.90:** Schach (gegen Computer oder übers Netz), Dateien vergleichen (Kontextmenü)
- **2.1.89:** Mini-Player über die Note im Infobereich, Pause, Oszilloskop (Taste O), Bildschirmschoner „Fliegende Fenster“ im Takt der Musik
- **2.1.88:** Musik: Takt aus dem Bildschirm-Interrupt (gleichmäßiges Tempo), Klangchip-Zugriffe gegen Interrupts gesperrt, Lautstärke mit Reserve
- **2.1.87:** Musik klingt richtig (Frequenz, lückenlose Schleifen); Dateiliste mit Hoch/Laufwerke, Ordner per Klick, MOD.xxx-Namen; Selbsttest-Zeilen; Diskettensymbole im Baum; neues Netzwerksymbol; Startmenü-Gruppe schließt sofort; eigene Symbole für Systemprogramme
- **2.1.86:** Absturz beim Defragmentieren behoben; Musik mit allen ProTracker-Effekten, 6/8 Kanälen, Musteransicht und Note im Infobereich; Explorer Ansicht > Zwei Fenster; Uhr per Netz beim Start
- **2.1.85:** Startmenü: Werkzeuge und Systemprogramme getrennt (Gruppen passen auf den Schirm), Musik mit Dateiliste, Pegeln, Lautstärke und Wiedergabeliste, Designs mit Bildliste und Vorschau, Startprüfung nach unsauberem Ende, Editor Apfel-L
- **2.1.84:** Neue Gruppe Extras: Selbsttest, Protokoll-Betrachter, Musik (MOD-Spieler), Lupe, Zeichentabelle, Designs mit Hintergrundbildern; Strg-Z im Explorer; HDMI-Sternenflug und Musikpegel; Sicherungsfrage vor ScanDisk R und Defragmentieren
- **2.1.83:** HDMI-Anzeige mit großer Uhr (Apfel-H), Bildschirmfoto als BMP (Apfel-#), IIgs-Bilder auf HDMI, ScanDisk behebt doppelt benutzte Blöcke, Defragmentieren auch mit Ressourcenzweig und mit Verdichtung, wöchentliche Sicherung, mehrere Dateien in ein ShrinkIt-Archiv, Eigenschaften mit Karte Details
- **2.1.82:** ScanDisk repariert (Taste R), Defragmentieren legt Dateien wirklich zusammen, HDMI-Diashow mit Pfeiltasten, fünf Beispielbilder (Ordner HDMI.BILDER), CDs werden nie mehr zum Formatieren angeboten
- **2.1.81:** Task-Manager (Ctrl-Apfel-Entf), Laufwerk als Abbild sichern, Tempo pro Programm, Suchen mit Apfel-F und im Dateiinhalt, Hilfe erweitert, BMP-Bilder auf HDMI der AppleSqueezer GS Turbo (Versuch)
- **2.1.80:** Absturzprotokoll, schnellere RAM-Sicherung, Schnellstart aus dem RAM-Laufwerk, Dateisuche, SD-Abbilder im Arbeitsplatz, RAM-Laufwerk blockweise auf die SD-Karte sichern, RAM-Laufwerk 224 MB, Tempomessung, Daten-CD-Doppelklick behoben
- **2.1.79:** RAM-Disk-Treiber der AppleSqueezer eingebaut und korrigiert, schaltet sich bei erkannter Karte selbst ein
- **2.1.78:** RAM-Laufwerk beim Herunterfahren sichern und beim Start wiederherstellen
- **2.1.77:** Knopf „Tempo messen“, RAM-Laufwerke mit eigenem Symbol, AppleSqueezer-SD-Karte und -Abbilder im Geräte-Manager, Hinweis beim Beenden
- **2.1.76:** Geräte-Manager, Tempo messen (Taste B), gemeinsame Zwischenablage, Update über das Netz, CD-Hinweis „Schalter 1 oben“
- **2.1.75:** CD-Laufwerke im Arbeitsplatz mit eigenen Symbolen für Daten-CD und Audio-CD
- **2.1.74:** „Info über GS/OS95“ zeigt die aktuelle Build-Nummer
- **2.1.73:** CD-Wiedergabe: Knöpfe werden beim Klicken sichtbar eingedrückt
- **2.1.72:** CD-Wiedergabe: Ersatzbefehle zum Abspielen und Fehleranzeige in der ersten Zeile
- **2.1.71:** Kästchen „merken“: gewähltes Beschleuniger-Tempo bei jedem Start von GS/OS95
- **2.1.70:** Tempo von AppleSqueezer und ZipGS im laufenden Betrieb einstellen (Systemmonitor, Knöpfe - und +)
- **2.1.69:** Systemmonitor erkennt Beschleunigerkarten (AppleSqueezer, ZipGS) mit Tempo und DMA; die CD-Wiedergabe warnt selbst bei Beschleuniger ohne DMA
- **2.1.68:** Hinweis zur CD-Wiedergabe mit Beschleunigerkarten ohne DMA (Handbuch und eingebaute Hilfe)
- **2.1.67:** [Netzwerkumgebung](#netzwerkumgebung), [Schiffe versenken](#schiffe-versenken) gegen den
  Computer oder einen zweiten IIgs, [Ordnerfreigabe](#ordnerfreigabe), ShrinkIt-Archive **packen**,
  Diskettenabbilder auf Diskette schreiben, Medienwiedergabe für WAV-Dateien und Systemklänge
- **2.1.66:** [ScanDisk](#scandisk) prüft wirklich: alle Ordner und Dateien, verlorene und doppelt
  benutzte Blöcke, falsche Blockzahlen; neues Programm [Chat](#chat) für Nachrichten zwischen zwei IIgs
- **2.1.65:** eigene Symbole für alle Spiele im Startmenü; Bluescreen und „Programm reagiert nicht“
  nennen jedes Mal eine andere Ausnahme, 24-Bit-Adresse und Modul; Abfahrt lenkt wieder mit den
  Pfeiltasten, Esc/Klick halten an; achte Codebank (wieder Platz)
- **2.1.64:** [JavaScript](#6-internet-browser) mit Bildwechsel beim Überfahren (`onmouseover`),
  Lauftext in der Statuszeile (`setTimeout`, `window.status`); `<marquee>`, `<blink>`, Tabellen mit
  Rahmen, Bilder neben dem Text; der [Webserver](#webserver) läuft auch über Marinetti, mit frei
  wählbarem Ordner, Besucherzähler, Gästebuch und Statusseite
- **2.1.63:** Start > Ausführen mit Eingabefeld, Fenster schließen per Doppelklick auf das linke Ende der
  Titelleiste, „schnelle Maus“ wirkt sofort, Startbild ohne Streifen auf echter Hardware, Knöpfe in
  Kontrollfeldern gehen wieder (Fehlerbehebungen von Rob Perissi)
- **2.1.62:** [Webserver](#webserver) – der IIgs liefert Seiten aus `*:WEB` ins Netz
- **2.1.61:** [JavaScript](#6-internet-browser) im Browser (`document.write`, `alert`, `onclick`, `onsubmit` …)
- **2.1.60:** ShrinkIt-Archive per Doppelklick entpacken, Flipper mit Fallzielen und Extrakugel
- **2.1.59:** Reiter, Textfarben und Datei-Hochladen im Browser, IRC-Namensliste, FTP über CoGS und Marinetti
- **2.1.57–2.1.58:** Spider, Abfahrt, 3D-Labyrinth, Notizzettel, Termine & Wecker, wissenschaftlicher Rechner,
  Bildbetrachter mit Diashow
- **2.1.48–2.1.56:** FreeCell, Hearts, Flipper, Systemmonitor, ScanDisk, E-Mail, Newsgroups, IRC im mIRC-Stil,
  MS-DOS `CURL`, `WIKI`, `WETTER` und mehr

</details>

---

## Inhalt

1. [Installation und Start](#1-installation-und-start)
2. [Der Schreibtisch](#2-der-schreibtisch)
3. [Explorer: Dateien und Ordner](#3-explorer-dateien-und-ordner)
4. [Systemsteuerung](#4-systemsteuerung)
5. [Netzwerk einrichten](#5-netzwerk-einrichten)
6. [Internet (Browser)](#6-internet-browser)
7. [Terminal, Telnet und SSH](#7-terminal-telnet-und-ssh)
8. [MS-DOS-Eingabeaufforderung](#8-ms-dos-eingabeaufforderung)
9. [Paint](#9-paint)
10. [Weitere Programme](#10-weitere-programme)
11. [Programme anderer Hersteller](#11-programme-anderer-hersteller)
12. [Tastenkürzel](#12-tastenkürzel)
13. [Dateien von GS/OS95](#13-dateien-von-gsos95)
14. [Bekannte Grenzen und Tipps](#14-bekannte-grenzen-und-tipps)

---

## 1. Installation und Start

**Was man braucht**

- einen Apple IIgs (getestet im Emulator GSSquared mit ROM 3) oder einen Emulator wie GSSquared, KEGS, GSplus oder MAME;
- das Festplatten-Image `GSOS95_v2412_System.hdv` (32 MB, ProDOS) aus dem Ordner `image/`.
  Wer eine CoGS-Karte hat, kann Rob Perissis CoGS-Port von GS/OS95 auch direkt aus dem Katalog der Karte starten.

**Einrichten**

- **Emulator:** Image als Startlaufwerk einhängen (Slot 7, Laufwerk 1).
- **Echter IIgs:** Image auf eine Karte für BlueSCSI, CFFA3000, MicroDrive o. Ä. kopieren und davon starten.

Wichtig: Das Image nicht von außen verändern, solange es im Emulator eingehängt ist und das System läuft.
Sonst kann das Dateisystem beschädigt werden.

**Der Start**

Gleich nach dem Einschalten erscheint das Startbild mit Ladebalken. GS/OS lädt Treiber und
Systemerweiterungen, danach übernimmt GS/OS95. Der Balken läuft bis zum Ende weiter, dann steht der
Schreibtisch da. Ordnerfenster, die beim letzten Mal offen waren, öffnen sich wieder.

Kurz nach dem Einschalten spielt ein Startklang (abschaltbar unter Einstellungen > Ton).

**Sprache:** Deutsch oder Englisch, umschaltbar in der Systemsteuerung (Symbol „Deutsch“/„English“).

---

## 2. Der Schreibtisch

![Startmenü](screenshots/startmenu.png)

**Symbole auf dem Schreibtisch**

- **Arbeitsplatz:** alle Laufwerke.
- **Papierkorb:** gelöschte Dateien, wiederherstellbar.
- **Liesmich:** kurze Einführung.
- **Verknüpfungen:** bis zu 6 eigene (siehe unten).

**Taskleiste (unten)**

- **Start-Knopf:** öffnet das Startmenü (auch mit der Tab-Taste).
- **Schnellstartleiste:** Arbeitsplatz, Einstellungen, Ausführen, Minesweeper, Internet, Terminal und
  „Desktop anzeigen“ (minimiert alle Fenster, ein zweiter Klick holt sie zurück).
- **Fensterknöpfe:** ein Knopf je offenem Fenster. Ein Klick holt das Fenster nach vorn, beim aktiven
  Fenster minimiert er es.
- **Netzwerksymbol:** blau heißt verbunden, grau nicht verbunden. Ein Klick öffnet die Netzwerk-Einstellungen.
- **Uhr:** ein Klick öffnet „Datum/Uhrzeit“ mit Monatskalender und Zifferblatt (siehe Abschnitt 10).

**Startmenü**

| Eintrag | Inhalt |
|---|---|
| Programme | Werkzeuge (Rechner, CD-Wiedergabe, Paint, Editor, Notizzettel, Termine), Systemprogramme (MS-DOS, ProDOS, Systemmonitor, Laufwerke, ScanDisk, Defragmentierung, Geräte-Manager, Suchen, Laufwerk sichern, Task-Manager), Internet (Internet, Terminal, Software-Archiv, Nachrichten, Wetter), Spiele (Minesweeper, Solitär), Arbeitsplatz und eigene Programme |
| Dokumente | die 8 zuletzt geöffneten Dateien |
| Zubehör | alle Schreibtischzubehöre (NDAs) aus `*:System:Desk.Accs` |
| Einstellungen | Systemsteuerung |
| Hilfe | Übersicht der Tastenkürzel (about:keys) |
| Ausführen… | Pfad oder Programmname eintippen und mit OK/Return öffnen (`:Volume:Ordner:Name`, `*:` = Startvolume, `/` geht für `:`) |
| Beenden… | Herunterfahren (H), Neu starten (N) oder zum GS/OS-Modus wechseln (F) |

Das Startmenü lässt sich vollständig mit der Tastatur bedienen: Pfeiltasten, Return, Esc.

**Eigene Programme und Verknüpfungen**

Mit Wahltaste-Klick (Option) auf eine Datei öffnet sich ein Kontextmenü. Darin gibt es
**„Ins Startmenü“** (erscheint unter Programme; ein zweites Mal entfernt den Eintrag) und
**„Auf den Desktop“** (legt eine Verknüpfung an). Entf entfernt eine markierte Verknüpfung, die Datei
selbst bleibt erhalten.

**Fenster**

Fenster lassen sich verschieben (Titelleiste), in der Größe ändern (Griff unten rechts), maximieren
(Knopf oder Doppelklick auf die Titelleiste), minimieren und schließen (X, Esc oder Doppelklick auf das
linke Ende der Titelleiste, wo Windows sein Fenstermenü hat). Apfel-Tab holt das
nächste Fenster nach vorn.

**Bildschirmschoner**

Drei Schoner wechseln sich ab: Linienspiel, 3D-Labyrinth (ein Wanderer folgt der rechten Wand durch ein zufälliges Labyrinth) und Sternenfeld. Unter Einstellungen > Anzeige stellt man
„Schoner (Min.)“ auf 1 bis 15 Minuten, 0 schaltet ihn ab. Ab Werk ist er aus.

**Boss-Taste**

Wahl-Apfel-C (oder Strg-Apfel-C) zeigt einen täuschend echten Bluescreen von Windows 95. Jede Taste
führt zurück, es passiert nichts.

![Bluescreen](screenshots/bluescreen.png)

---

## 3. Explorer: Dateien und Ordner

![Explorer](screenshots/explorer.png)

Doppelklick auf **Arbeitsplatz** zeigt die Laufwerke, Doppelklick auf ein Laufwerk oder einen Ordner
öffnet ihn. Bis zu 6 Explorer-Fenster können gleichzeitig offen sein.

**Ansichten (Menü Ansicht)**

- **Symbole oder Details:** Details zeigt Name, Größe und Typ.
- **Sortieren** nach Name, Größe oder Typ; Ordner stehen immer zuerst.
- **Ordnerbaum** links mit Pfad, Nachbarordnern und Laufwerken. Ein Klick wechselt dorthin.

Ansicht und Sortierung werden gemerkt.

**ShrinkIt-Archive entpacken:** Doppelklick auf ein Archiv (`.shk`, `.sdk`, `.bxy`, auch ohne passenden
Dateityp, GS/OS95 erkennt es am Inhalt). Neben dem Archiv entsteht ein Ordner mit seinem Namen, darin
die Dateien mit Unterordnern, Dateityp und Hilfstyp, auch mit Ressourcenzweig. Diskimages werden zu einer
Datei `NAME.PO`. Ein Fenster zeigt den Fortschritt; danach öffnet eine Taste oder ein Klick den neuen
Ordner. Esc bricht ab. Namen werden ProDOS-tauglich gemacht (15 Zeichen, Buchstabe vorn).
Unterstützt: unkomprimiert, LZW/1 und LZW/2 (ShrinkIt, GS/ShrinkIt); alte Squeeze-Archive werden übersprungen.

**ShrinkIt-Archive packen:** Datei oder Ordner markieren, dann Datei > **Komprimieren (ShrinkIt)** (auch im
Kontextmenü). Neben dem Original entsteht `NAME.SHK` (Typ $E0/$8002) mit allen Dateien und Unterordnern,
Dateityp, Zusatztyp, Datum und Ressourcenzweig. Gepackt wird wie bei GS/ShrinkIt mit LZW/2; das Archiv
lässt sich mit ShrinkIt, GS/ShrinkIt, NuLib2 oder CiderPress öffnen. Das Fenster zeigt den Fortschritt und
am Ende, wie viel kleiner es geworden ist. Esc bricht ab.

![Komprimieren](screenshots/shrinkit_pack.png)

**Diskettenabbilder auf Diskette schreiben:** Doppelklick auf ein Abbild mit 140 KB oder 800 KB
(`.po`, `.2mg`, `.dsk`, `.do`). Das Fenster zeigt die passenden Laufwerke (nur Wechselmedien mit derselben
Größe, nie das Laufwerk, auf dem das Abbild liegt). „Schreiben“ warnt zuerst, dass alles auf der Diskette
verloren geht; ein zweites „Schreiben“ beschreibt sie. `.dsk`/`.do` (DOS-3.3-Reihenfolge) werden dabei richtig
umsortiert. So entstehen aus Software aus dem Netz echte Disketten.

![Abbild schreiben](screenshots/disk_image.png)

**Markieren:** Klick, Shift- oder Apfel-Klick für mehrere Objekte, Strg-A für alles. Seit 2.4.2: von einem freien Platz aus mit gedrückter Maustaste einen Rahmen aufziehen – alles darin wird markiert; ein Klick auf einen freien Platz hebt die Auswahl auf. Eine Buchstabentaste springt zum nächsten Eintrag mit diesem Anfangsbuchstaben.

**Bearbeiten**

| Aktion | So geht's |
|---|---|
| Kopieren / Ausschneiden / Einfügen | Strg-C / Strg-X / Strg-V, mit Fortschrittsanzeige und „Abbrechen“ |
| Ziehen und Ablegen | auf einen Ordner, ein anderes Fenster, ein Laufwerk oder den Papierkorb. Gleiches Laufwerk = verschieben, anderes = kopieren, mit Wahltaste immer kopieren. Auf ein Programmfenster: öffnen. Auf den freien Schreibtisch: Verknüpfung |
| Neuer Ordner | Strg-N |
| Umbenennen | Strg-E |
| Löschen (in den Papierkorb) | Strg-D |
| Eigenschaften | Strg-P |
| Duplizieren | Datei > Duplizieren (legt KOPIE.Name an) |
| Suchen | Datei > Suchen… (Ordner samt Unterordnern) |
| Aktualisieren | Strg-R |
| Diskette auswerfen | Strg-L |

![Eigenschaften und Ordnerbaum](screenshots/explorer_tree.png)

**Eigenschaften**

Hier lassen sich Dateityp und Zusatztyp ändern (hexadezimal) und der Schreibschutz setzen. Bei
Textdateien zeigt das Fenster den Anfang des Textes, bei Bildern eine farbige Miniatur.

**Dateien öffnen**

- **Programme** (S16, SYS, EXE) starten per Doppelklick. Nach dem Beenden kehrt man zu GS/OS95 zurück.
- **Textdateien** (TXT, SRC) öffnen sich im Editor (Abschnitt 10).
- **Dokumente** öffnen sich mit ihrem Programm, so wie es in den Symboldateien unter `*:Icons` eingetragen ist.
- **BASIC-Programme** starten über BASIC.SYSTEM.
- **Bilder** im Format $C1, gepackt ($C0/0001) oder Apple Preferred ($C0/0002) erscheinen bildschirmfüllend.
  Taste B öffnet das Bild in Paint.
- **Klangdateien** ($D8) werden abgespielt.
- **WAV-Dateien** (`.wav`, 8 oder 16 Bit, Mono oder Stereo) öffnen die **Medienwiedergabe** mit Abspielen und
  Stopp (Leertaste). Klänge bis 512 KB.

**Papierkorb**

Gelöschte Objekte landen im Papierkorb. „Wiederherstellen“ (Datei-Menü oder Strg-E) legt sie an
ihren alten Platz zurück. „Papierkorb leeren“ zeigt den Fortschritt an. Mit gedrückter Wahltaste wird
ohne Rückfrage geleert.

**Laufwerke**

- **Datenträger** lassen sich im Arbeitsplatz umbenennen, löschen und kopieren: Laufwerk kopieren,
  Ziel markieren, Einfügen.
- **Unformatierte Disketten** werden erkannt und zum Formatieren angeboten.
- **5,25"-Laufwerke** werden erst beim Öffnen gelesen, weil ein leeres Laufwerk sonst lange braucht.
- Optional zeigt der Schreibtisch die Laufwerke rechts an, wie beim Mac: Einstellungen > Anzeige > „Laufwerke zeigen“.

**Systemordner**

Zieht man Kontrollfelder, Zubehör, Schriften, Treiber, Werkzeuge oder Erweiterungen auf den Ordner
System, sortiert GS/OS95 sie auf Wunsch in die passenden Unterordner ein.

---

## 4. Systemsteuerung

![Systemsteuerung](screenshots/settings.png)

Start > Einstellungen oder das Symbol in der Schnellstartleiste.

| Symbol | Einstellungen |
|---|---|
| Anzeige | Desktop- und Randfarbe, Hintergrundmuster (0–4), Bildschirmschoner (Minuten), Laufwerke auf dem Desktop |
| Maus | Doppelklick-Tempo, schnelle Maus (wirkt sofort, ROM 01 und ROM 3) |
| Datum/Uhrzeit | stellt die Systemuhr |
| Ton | Lautstärke, Tonhöhe, Startklang |
| Deutsch / English | Sprache der Oberfläche |
| Netzwerk | Netzwerkkarte, Adressen, Proxy (siehe Abschnitt 5) |
| Weitere… | Apples Kontrollfelder (für Kontrollfelder anderer Hersteller) |
| Beschleuniger | erkannte Karte und alle Einstellungen, die sie im laufenden Betrieb erlaubt (seit 2.2.2, siehe unten) |
| CoGS | Status, WLAN, Laufwerke, Uhr und Netzwerk-Werkzeuge einer CoGS-Karte (seit 2.2.4, siehe unten) |

Bedienung auch mit Pfeiltasten, Return und Esc. Die Werte stehen im Battery-RAM bzw. in
`*:System:GSOS95.PREFS`.

**Beschleuniger (seit 2.2.2):** oben Karte, Tempo mit **-**/**+** (auch Tasten - und +), „Tempo beim Start
einstellen“ und ob DMA möglich ist (wichtig für CD über SCSI); unten der IIgs-Takt (schnell / 1 MHz,
Knopf *Umschalten* oder Taste T). Je nach Karte:
- **AppleSqueezer** (v1, GS, GS Turbo): Tempo in den Stufen ihres Kontrollfelds (GS 3/5/8/10/14 MHz,
  GS Turbo 2,8/7/16/24/48 MHz), Kernversion, Beschleunigung/RAM/XRAM (nur Anzeige), SD-Karte und Zahl der
  eingebundenen Abbilder, beim Turbo Brücke J2 bzw. Notfall-Kern, Knopf *HDMI-Anzeige* (Turbo) und
  *Gespeichertes Tempo* (holt das im Flash gespeicherte Tempo zurück). Beschleunigung, RAM und XRAM
  stehen im Flash der Karte; der Programmer's Guide des Herstellers rät ausdrücklich davon ab, den Flash aus
  eigenen Programmen zu beschreiben (ein Fehler kann die Karte lahmlegen). Diese drei stellt man deshalb
  im AppleSqueezer-CDA ein (Ctrl-Apfel-Esc, seit Kern 15 bzw. 26 in der Karte eingebaut) oder in ihrem
  Kontrollfeld; sie wirken nach Ctrl-Apfel-Reset.
- **ZipGS:** Tempo 6,25–100 %, Kästchen Karte eingeschaltet, Folgt dem IIgs-Takt, Paddle-, Zähler-,
  externe und Lautsprecher-Verzögerung, Sprachkarten-RAM cachen, Verzögerung je Steckplatz 1–7,
  Cachegröße. Die Schalter wirken sofort und werden beim nächsten Start wieder gesetzt.
- **TransWarp GS:** Firmware-Version, Cache, höchstes Tempo; Tempo in den Stufen der Karte, Daten-Cache,
  „Bremsen bei gesperrten Interrupts“ (IRQ-Logik), Knopf *Werte der Karte laden* (Einstellungen ihres
  Kontrollfelds). Die TransWarp GS wird über ihre Firmware erkannt; ungetestet auf echter Hardware.

**CoGS (seit 2.2.4, Beitrag von Rob Perissi):** fünf Seiten wie ein Eigenschaften-Dialog von Windows 95.
Die Karte wird beim Öffnen einer Seite und mit *Neu laden* gefragt.

| Seite | Zeigt / macht |
|---|---|
| Status | Karte, Steckplatz und Firmware, Netz, WLAN-Name und Signal, IP-Adresse, Maske, Gateway, DNS, MAC, freier Kartenspeicher |
| WLAN | die Netze, die die Karte sieht; eines wählen, Passwort eingeben, *Verbinden* – die Karte merkt es sich; *Suchen* sucht neu |
| Laufwerke | die Laufwerksliste der Karte (nur Anzeige) |
| Uhr | Uhr der Karte neben der IIgs-Uhr; *Uhr stellen* übernimmt die Zeit der Karte |
| Tools | Feld *Host:* und Ping, Trace, DNS, Port, IP, Test (DNS, TCP und TLS); *Start* führt das Werkzeug aus |

Mit einer CoGS-Karte zeigt der Netzwerk-Dialog die Adressen der Karte, die Uhr kommt von der Karte, und
http/https-Seiten setzt und zeichnet die Karte selbst (CoGS Web: Stylesheets, JPEG/PNG/GIF, HTTPS auf der Karte).

---

## 5. Netzwerk einrichten

![Netzwerk](screenshots/network.png)

Einstellungen > Netzwerk. Mit den Knöpfen − und + wählt man die Karte:

| Karte | Hinweise |
|---|---|
| **Automatisch** | sucht der Reihe nach CoGS, FujiNet, Marinetti und Uthernet II |
| **Uthernet II** | wird direkt angesprochen, ohne Marinetti. Slot einstellen (Vorgabe 3). DHCP oder feste Adressen. https nur über einen Proxy |
| **CoGS** | bringt WLAN/Kabel, DHCP, DNS und **TLS** selbst mit, https geht direkt |
| **FujiNet** | über den SmartPort. https, **SSH** und **FTP** erledigt die FujiNet selbst |
| **Marinetti** | nutzt den TCP/IP-Stapel von Marinetti 3.0 (liegt auf dem Image), damit jede Karte mit passender Verbindungsschicht: Uthernet I, LANceGS, SLIP/PPP … |
| **WLAN-Modem** | serieller Anschluss (WiModem232, Zimodem, WiFi232), 2400–57600 Baud |

„Testen“ startet die Karte und fragt den Namensdienst. Klappt DHCP nicht, gelten die festen Adressen.

**https ohne CoGS/FujiNet:** Einen Proxy im Heimnetz eintragen, der die Verschlüsselung übernimmt
(z. B. WebOne oder Macproxy), im Feld „HTTPS-Proxy“ oder im Browser mit `about:proxy=192.168.1.10:8080`.

**Uhrzeit aus dem Internet:** Beim ersten Seitenaufruf stellt GS/OS95 die Uhr des IIgs nach einem
Zeitserver. Die Zeitzone ändert man im Browser:

- `about:tz=+1eu` – Mitteleuropa mit Sommerzeit (Vorgabe)
- `about:tz=-5us` – US-Ostküste mit Sommerzeit
- `about:tz=+0` – ohne Sommerzeit
- `about:tz=off` – Zeitabgleich aus

`about:net` zeigt den Netzwerkstatus mit einem Verbindungstest.

**Emulator GSSquared:** Dort eine Karte mit `card = "uthernet2"` einbauen. DHCP antwortet dort nicht,
die festen Adressen funktionieren aber.

---

## 6. Internet (Browser)

![Browser](screenshots/browser.png)

Start > Programme > Internet oder der Globus in der Schnellstartleiste.

**Adresszeile:** Eine Adresse (z. B. `frogfind.com`) oder einen Suchbegriff eintippen und Return drücken.
Links daneben liegen Zurück und Startseite, rechts Neu laden, Merken (Stern), Lesezeichen (Liste) und
Speichern (Diskette).

**Was der Browser kann**

- HTTP mit Weiterleitungen und Cookies, beliebig große Seiten (bis 16 KB Text werden angezeigt).
- Überschriften, Listen, Tabellen, Zitate und vorformatierter Text; Umlaute aus UTF-8, Latin-1 und Windows-1252.
- **Bilder** in der Seite (bis 8): GIF direkt, JPEG/PNG/WebP über den freien Dienst wsrv.nl als kleines GIF (auch von https-Seiten ohne TLS-Karte). Ein Klick zeigt sie groß, Esc überspringt das Laden.
- **Formulare:** Textfelder, Passwortfelder (mit Sternchen), Ankreuz- und Optionsfelder zum Anklicken, Auswahllisten, Knöpfe; GET und POST.
- **JavaScript** (klein, wie in den 90ern): `document.write`, `alert`/`confirm`, `onclick`, `onsubmit`, `onload`, `onmouseover`, `setTimeout`, `javascript:`-Links, Formularfelder lesen und setzen, Bilder austauschen. Siehe unten.
- **Statuszeile:** Zeigt die Maus auf einen Link, steht dessen Adresse unten in der Statuszeile (wie bei Netscape).
- **90er-Extras:** `<marquee>` läuft als Laufschrift durchs Fenster, `<blink>` blinkt, `<table border>` bekommt Rahmenlinien, und `<img align=left>` bzw. `align=right` stellt ein Bild neben den Text, der daneben umbricht.

![Homepage im Stil der 90er](screenshots/browser_retro.png)
- **Datei hochladen:** Ein Feld „Datei“ (`<input type=file>`) nimmt einen Pfad auf dem IIgs auf (z. B. `*:SYSTEM:README`); beim Absenden geht die Datei als `multipart/form-data` an den Server (in Stücken von 1 KB, auch große Dateien).
- **Mehrere Seiten (Reiter):** Strg-T öffnet einen neuen Reiter mit der Startseite, Strg-N wechselt zum nächsten, Strg-W schließt den aktuellen (bis zu drei Reiter). Der Titel zeigt „(2/3)“. Jeder Reiter behält Adresse, Verlauf und Seite.
- **Suchen auf der Seite:** Strg-F (oder `/Wort` in die Adresszeile), Strg-G sucht weiter. Groß-/Kleinschreibung egal.
- **Zurück** kommt sofort aus dem Speicher (die letzten drei Seiten), Bilder werden neu geholt. Strg-R lädt neu. Seiten mit JavaScript-Knöpfen oder -Links werden neu geladen, damit die Skripte wieder bereitstehen.
- Verborgene Teile moderner Seiten (`hidden`, `display:none`, `aria-hidden`) werden weggelassen.
- **Zentrierter Text:** `<center>`, `align="center"` und `text-align:center` bei Absätzen, Blöcken und Überschriften.
- **Lange Seiten:** nach 16 KB Text steht „[Seite gekürzt] Weiterlesen“; der Link lädt den nächsten Teil. Zurück führt wieder zum vorigen Teil.
- **Ladeanzeige:** Schickt der Server die Länge mit, zeigt die Statuszeile Prozent und einen Balken.
- **Fett aus CSS:** `font-weight:bold` und `font-weight:700` in `style` werden fett gezeigt.
- **Textfarben:** `<font color>`, `color="..."` und `style="color:..."` (Namen, `#rgb`, `#rrggbb`) werden in der nächsten der 16 Schreibtischfarben gezeigt; zu helle Farben werden abgedunkelt, damit der Text auf Weiß lesbar bleibt.
- **Kurzformen in der Adresszeile:** `wiki Begriff` öffnet den Wikipedia-Artikel (über den Lesemodus von FrogFind, auch ohne TLS-Karte), `wetter Ort` den Wetterbericht.
- **Adresse einfügen:** Apfel-V in der Adresszeile fügt die Ablage ein (z. B. nach „Adresse kopieren“ oder aus dem Editor).
- **Link-Menü:** Wahltaste + Klick auf einen Link: „Link öffnen“, „Ziel speichern“, „Adresse kopieren“ (im Editor mit Apfel-V einfügen).
- **Downloads:** Alles, was keine Seite ist, landet in `*:Downloads`. Strg-S speichert die aktuelle Seite; das Ziel eines Links speichert das Link-Menü (Wahltaste + Klick).

![Formular im Browser](screenshots/browser_form.png)
- **Protokolle:** `http://`, `https://`, `gopher://`, `ftp://`, `telnet://`, `ssh://`, `irc://`, `pop://`, `pops://`, `news://`, `gemini://` (über den Gemini-Zugang portal.mozz.us).

![Bilder im Browser](screenshots/browser_images.png)

**JavaScript**

![JavaScript im Browser](screenshots/browser_js.png)

Der Browser führt kleine Skripte aus, wie sie Ende der 90er auf Homepages standen: Datum und „zuletzt
geändert“ einsetzen, Begrüßungen, Rechner und Umrechner in Formularen, Eingaben vor dem Absenden prüfen,
Menüs aus `javascript:`-Links. Moderne Seiten mit großen Skript-Bibliotheken laufen nicht; ihr Inhalt
wird wie bisher ohne Skript gezeigt.

- **Beim Laden:** `<script>`-Blöcke laufen der Reihe nach; was `document.write` ausgibt, erscheint an
  dieser Stelle der Seite (auch mit HTML-Tags). `<noscript>` wird dann weggelassen. Skripte aus eigenen
  Dateien (`<script src=...>`) werden nicht geladen.
- **Ereignisse:** `onclick` bei Links und Knöpfen (auch `<input type=button>`, außerhalb eines Formulars),
  `onsubmit` bei Formularen (`return false` hält das Absenden an), `onload` bei `<body>`,
  `href="javascript:..."`, `onmouseover` und `onmouseout` bei Links.
- **Bildwechsel (Rollover):** `document.NAME.src = "bild2.gif"`, `document.images[0].src` oder
  `document.images["NAME"].src` tauscht ein Bild der Seite aus. `var b = new Image(); b.src = "an.gif";`
  lädt ein Bild vorab, damit der Wechsel beim Überfahren sofort geht. Einmal geholte Bilder bleiben im
  Speicher, das Zurückwechseln braucht also kein Netz.
- **Statuszeile und Zeitgeber:** `window.status = "..."` schreibt in die Statuszeile, `defaultStatus` gilt,
  wenn die Maus keinen Link berührt. `setTimeout("code", ms)` bzw. `setTimeout(funktion, ms)`,
  `setInterval` und `clearTimeout`/`clearInterval` (bis vier Zeitgeber) – genug für den klassischen
  Lauftext in der Statuszeile. Zeitgeber laufen, solange der Browser vorn ist. Zwischen zwei Läufen räumt
  der Interpreter seinen Speicher auf, damit solche Seiten lange laufen können.
- **Meldungen:** `alert`, `confirm` und `prompt` zeigen ein Fenster mit OK (und Abbrechen). Return = OK,
  Esc = Abbrechen.
- **Sprache:** `var`, Funktionen (auch rekursiv), `if`/`else`, `for`, `while`, `do`, `switch`, `break`,
  `continue`, `return`, `? :`, `typeof`, `try`; Zahlen mit drei Nachkommastellen (z. B. `7/2` = 3.5,
  bis etwa ±2 Millionen), Texte, Felder (`new Array`, `[1,2,3]`, bis 400 Einträge), Datum (`new Date`).
- **Eingebaut:** `Math` (random, floor, ceil, round, abs, min, max, sqrt, pow, PI), Text-Methoden (length,
  charAt, indexOf, substring, substr, slice, toUpperCase, split, replace …), `parseInt`, `parseFloat`,
  `isNaN`, `escape`, `navigator` (meldet sich als Netscape 4), `document.title`, `document.forms`,
  `location.href` (lädt eine Seite), `history.back()`, `form.submit()`, Feldwerte
  (`document.formular.feld.value`, `checked`).
- **Grenzen:** 16 KB Skripttext je Seite, 30 000 Schritte je Lauf (danach bricht das Skript ab, die Seite
  bleibt). Ein Skript mit Fehler wird übersprungen, der Rest der Seite erscheint normal. JavaScript braucht
  eine freie Speicherbank (64 KB); ist keine frei, werden Skripte nur übersprungen.

**Lesezeichen, Verlauf, Suche**

![Lesezeichen](screenshots/bookmarks.png)

- **Strg-D** (oder der Stern) merkt die Seite. **Strg-B** öffnet die Lesezeichen (`about:lz`). Dort
  gibt es Ordner, `[x]` löscht einen Eintrag, `[Startseite]` macht ihn zur Startseite.
- **Verlauf:** die letzten 20 Seiten unter `about:verlauf`.
- **Suchmaschine:** wählbar auf der Lesezeichenseite: FrogFind, wiby.me oder DuckDuckGo.

**FTP**

![FTP](screenshots/ftp.png)

`ftp://rechner/pfad/` zeigt ein Verzeichnis als Liste: `[Ordner]`, Dateien mit Größe und `[..]` für eine
Ebene höher. Ein Klick auf eine Datei lädt sie nach `*:Downloads`. Ohne Angabe meldet sich GS/OS95 anonym
an; mit `ftp://name:passwort@rechner/` mit Ihrem Zugang (Sonderzeichen als `%xx`, z. B. `@` = `%40`).
FTP geht mit der Uthernet II, der CoGS, der FujiNet und über Marinetti (die Daten laufen über eine zweite Verbindung).

**Hochladen** (Uthernet II, CoGS, Marinetti): Unter jeder Verzeichnisliste steht das Feld „Datei hochladen“. Den Pfad auf
dem IIgs eintragen (z. B. `*:SYSTEM:README`) und „Hochladen“ klicken; die Datei landet unter ihrem
Namen im angezeigten Verzeichnis.

![FTP mit Anmeldung und Hochladen](screenshots/ftp_upload.png)

**Bilder nach Paint:** Strg-P holt das erste Bild der Seite in Paint.

**Eingebaute Seiten**

| Seite | Inhalt |
|---|---|
| `about:start` | Startseite mit Seiten für alte Rechner (ohne https) |
| `about:lz`, `about:verlauf` | Lesezeichen, Verlauf |
| `about:wetter` | Wetter (Ort eintippen, er wird gemerkt; Daten von wttr.in), auch Start > Programme > Internet > Wetter |
| `about:archiv` | Software-Archiv (Asimov), Dateien per Klick laden |
| `about:rss` | Nachrichten aus RSS-/Atom-Feeds |
| `about:bbs` | Mailbox-Telefonbuch fürs Terminal |
| `about:msdos` | MS-DOS-Eingabeaufforderung |
| `about:email` | E-Mail- und News-Konto, Posteingang abrufen, Newsgroups lesen |
| `about:net` | Netzwerkstatus |
| `about:keys` | Tastenkürzel |
| `about:update` | nach neuer Version suchen (GitHub; braucht https, also CoGS, FujiNet oder Proxy) |
| `about:cddb` | Server für CD-Titelnamen |

![Software-Archiv](screenshots/archive.png) ![Nachrichten](screenshots/news.png)

**Tasten:** Pfeiltasten und Leertaste blättern, Pfeil links geht zurück, Strg-R lädt neu, Esc bricht das
Laden ab bzw. schließt das Fenster.

### Webserver

![Webserver](screenshots/webserver.png)

Start > Programme > Internet > Webserver macht den IIgs zu einem kleinen Webserver im eigenen Netz
(mit der **Uthernet II** oder über **Marinetti**, also z. B. auch mit Uthernet I, LANceGS oder im
Emulator). **Starten** (oder S/Return) bringt die Karte ins Netz und lauscht auf Port 80; das Fenster
zeigt die Adresse, z. B. `http://192.168.1.40/`, die man in jeden Browser im selben Netz eintippt.

- Die Seiten liegen im Ordner `*:WEB`. Fehlt er, legt der Server ihn beim ersten Start mit einer
  Beispielseite `INDEX.HTML` an, die man im Editor ändern kann.
- **Anderer Ordner:** Auf die Zeile „Ordner:“ im Fenster klicken, den Pfad eintippen (z. B.
  `/FESTPLATTE/HOMEPAGE` oder `*:WEB`; `/` wird zu `:`) und Return drücken; Esc bricht ab. Der Ordner
  wird in `*:SYSTEM:GSOS95.WEBSRV` gemerkt.
- **Besucherzähler:** Steht in einer `.HTML`-Datei `<!--#counter-->`, setzt der Server dort die
  Besuchernummer ein; `<!--#date-->` wird zu Datum und Uhrzeit. Der Zähler wird beim Anhalten gemerkt.
- **Gästebuch:** `/guestbook` (oder `/gaestebuch`) zeigt ein Formular und die bisherigen Einträge.
  Besucher tragen Namen und Text ein; die Einträge stehen in `GUESTBOOK.TXT` im Seitenordner (HTML,
  sicher umgesetzt).
- **Statusseite:** `/status` zeigt Uhrzeit, Laufzeit, Abrufe, Besucher, gesendete KB, freien Speicher,
  Ordner und Netz.

![Gästebuch des IIgs im Browser](screenshots/webserver_guestbook.png)
- Ein Ordner zeigt seine `INDEX.HTML` (oder `INDEX.HTM`), sonst eine Liste der Dateien mit Größe.
- Dateitypen nach der Endung: `.html`/`.htm`, `.txt`, `.gif`, `.jpg`, `.png`, `.css`, `.js`;
  Textdateien ohne Endung gehen als Text, alles andere als Download.
- Das Fenster zählt die Abrufe und zeigt die letzten fünf (Methode, Pfad, Antwort). Der Server läuft
  weiter, wenn das Fenster zu ist; **Anhalten** beendet ihn.
- Grenzen: eine Verbindung zur selben Zeit, GET und HEAD (POST nur fürs Gästebuch), Pfade nur
  innerhalb des Seitenordners. Während eine Datei verschickt wird, steht die Oberfläche kurz.

### Chat

![Chat](screenshots/chat.png)

Start > Programme > Internet > **Chat** schickt kurze Nachrichten von IIgs zu IIgs im eigenen Netz –
wie WinPopup bei Windows 95. Beim Öffnen geht die Karte ins Netz und wartet auf Port **6502**
(Empfang mit der **Uthernet II** oder über **Marinetti**; Senden geht mit jeder Netzwerkkarte).

- **An:** die Adresse des anderen IIgs (z. B. `192.168.1.41`, auch ein Rechnername). Die eigene
  Adresse steht in der Zeile „Empfang:“.
- **Name:** so erscheinen die eigenen Nachrichten beim anderen (Standard „IIgs“).
- Unten die Nachricht eintippen, **Return** oder **Senden** schickt sie. Pfeil hoch/runter oder ein
  Klick wechseln das Feld.
- Kommt eine Nachricht, springt das Fenster nach vorn und piept – auch wenn es zu war. Ist „An:“
  noch leer, wird die Adresse des Absenders eingetragen, man kann also gleich antworten.
- Gegenstelle und Name werden in `*:SYSTEM:GSOS95.CHAT` gemerkt. Esc schließt das Fenster; der
  Empfang läuft weiter.
- Ist der andere nicht erreichbar, steht das rot im Fenster und der Text bleibt stehen.

### GS Messenger

Start > Programme > Internet > **GS Messenger** (seit 2.1.98) schickt Sofortnachrichten wie ein Messenger
um 2002. Er benutzt IRC: Alle, die gerade im Kanal **#gsos95** auf **irc.libera.chat** sind, stehen in der
Kontaktliste – andere GS/OS95-Rechner ebenso wie Leute mit einem normalen IRC-Programm.

- **Anmelden:** Seit 2.1.99 stehen die Schritte im blauen Kopf (Netzwerk startet, Suche Server, Verbinde); klappt etwas nicht, steht die Meldung mit Fehlernummer rot unter dem Knopf (1 keine Karte, 3 Name unbekannt, 4 abgelehnt, 5 Zeitüberschreitung, 11 Marinetti). Anzeigenamen eintippen (höchstens 16 Zeichen, keine Leerzeichen), Return oder *Anmelden*.
  Ist der Name schon vergeben, wird ein `_` angehängt.
- **Kontaktliste:** Gruppen *Online* und *Nicht online*. Das Männchen zeigt den Status: grün online,
  rot beschäftigt, gelb abwesend, grau nicht mehr da. Pfeile wählen, Doppelklick, Return oder *Nachricht*
  öffnet ein Gespräch.
- **Eigener Status:** Klick auf den blauen Kopf wechselt Online → Beschäftigt → Abwesend.
- **Gespräch:** eigenes Fenster je Kontakt (bis 4). Oben der Verlauf („Daniel sagt:“), unten die Eingabe;
  Return oder *Senden* schickt. Darunter steht „… schreibt gerade eine Nachricht“ bzw. die Uhrzeit der letzten
  Nachricht. Umlaute gehen in beide Richtungen. Lange Nachrichten werden zwischen ganzen Wörtern umbrochen.
- **Verlauf zurückblättern:** jedes Gespräch hebt die letzten 100 Zeilen auf. Pfeil hoch/runter oder die
  Bildlaufleiste rechts im Verlauf blättern (Pfeile: eine Zeile, in die Leiste klicken: eine Seite). Kommt beim
  Zurückblättern eine neue Nachricht, bleibt die Ansicht stehen; eigenes Senden springt wieder nach unten.
- **Dateien senden (seit 2.2.2):** Knopf *Datei…* zeigt im Gespräch eine Dateiliste (Startlaufwerk;
  Ordner mit „:“, Pfeile, Return/zweiter Klick öffnet bzw. bietet an, Entf eine Stufe höher, Esc schließt).
  Der andere sieht „… möchte Ihnen senden: NAME (n KB)“ mit *Annehmen*/*Ablehnen* (Return/J bzw. N/Esc).
  Die Datei geht in Stücken über den IRC-Server (eine Zeile je Sekunde, etwa 11 KB pro Minute), mit
  Fortschritt in Prozent in der Statuszeile; Esc bricht ab. Empfangene Dateien landen in **\*:EMPFANGEN**
  (gleicher Name, sonst mit Ziffer am Ende), Dateityp und Hilfstyp bleiben erhalten; eine Prüfsumme sichert
  den Inhalt. Geht nur zwischen GS-Messenger-Teilnehmern, eine Übertragung zugleich.
- **Smileys:** 30 Bildchen. Der Knopf mit dem Gesicht zwischen *Anstupsen* und *Senden* öffnet eine Auswahl;
  ein Klick setzt das Kürzel ins Eingabefeld. Kürzel: `:-)` `;-)` `:-(` `:-D` `:-P` `:-O` `8-)` `:-S` `:'(`
  `:-@` `:-*` `XD` `:-|` `:-$` `O:-)` `>:-)` `<3` `</3` `(y)` `(n)` `(#)` Sonne `(c)` Kaffee `(f)` Blume
  `(g)` Geschenk `(b)` Bier `(t)` Telefon `(*)` Stern `(8)` Musik `|-)` müde `(^)` Torte. Gesendet wird das
  Kürzel als Text; echte Emojis von PC oder Handy (😀 ❤️ 👍 …) erscheinen als das passende Bildchen.


  | | Bedeutung | Kürzel | | Bedeutung | Kürzel |
  |:---:|---|---|:---:|---|---|
  | <img src="screenshots/en/emo/e01.png" width="18" alt="lächelt"> | lächelt | `:-)` `:)` `=)` | <img src="screenshots/en/emo/e02.png" width="18" alt="zwinkert"> | zwinkert | `;-)` `;)` |
  | <img src="screenshots/en/emo/e03.png" width="18" alt="traurig"> | traurig | `:-(` `:(` | <img src="screenshots/en/emo/e04.png" width="18" alt="grinst"> | grinst | `:-D` `:D` |
  | <img src="screenshots/en/emo/e05.png" width="18" alt="Zunge"> | Zunge | `:-P` `:P` | <img src="screenshots/en/emo/e06.png" width="18" alt="staunt"> | staunt | `:-O` `:O` |
  | <img src="screenshots/en/emo/e07.png" width="18" alt="cool"> | cool | `8-)` `B-)` | <img src="screenshots/en/emo/e08.png" width="18" alt="verwirrt"> | verwirrt | `:-S` `:S` |
  | <img src="screenshots/en/emo/e09.png" width="18" alt="weint"> | weint | `:'(` `;-(` | <img src="screenshots/en/emo/e10.png" width="18" alt="wütend"> | wütend | `:-@` `:@` `>:(` |
  | <img src="screenshots/en/emo/e11.png" width="18" alt="Kuss"> | Kuss | `:-*` `:*` | <img src="screenshots/en/emo/e12.png" width="18" alt="lacht"> | lacht | `XD` `xD` |
  | <img src="screenshots/en/emo/e13.png" width="18" alt="neutral"> | neutral | `:-\|` `:\|` | <img src="screenshots/en/emo/e14.png" width="18" alt="verlegen"> | verlegen | `:-$` `:$` |
  | <img src="screenshots/en/emo/e15.png" width="18" alt="Engel"> | Engel | `O:-)` `O:)` | <img src="screenshots/en/emo/e16.png" width="18" alt="Teufel"> | Teufel | `>:-)` `>:)` `3:)` |
  | <img src="screenshots/en/emo/e17.png" width="18" alt="Herz"> | Herz | `<3` `(l)` | <img src="screenshots/en/emo/e18.png" width="18" alt="gebrochenes Herz"> | gebrochenes Herz | `</3` `(u)` |
  | <img src="screenshots/en/emo/e19.png" width="18" alt="Daumen hoch"> | Daumen hoch | `(y)` | <img src="screenshots/en/emo/e20.png" width="18" alt="Daumen runter"> | Daumen runter | `(n)` |
  | <img src="screenshots/en/emo/e21.png" width="18" alt="Sonne"> | Sonne | `(#)` | <img src="screenshots/en/emo/e22.png" width="18" alt="Kaffee"> | Kaffee | `(c)` |
  | <img src="screenshots/en/emo/e23.png" width="18" alt="Blume"> | Blume | `(f)` `@}->--` | <img src="screenshots/en/emo/e24.png" width="18" alt="Geschenk"> | Geschenk | `(g)` |
  | <img src="screenshots/en/emo/e25.png" width="18" alt="Bier"> | Bier | `(b)` | <img src="screenshots/en/emo/e26.png" width="18" alt="Telefon"> | Telefon | `(t)` |
  | <img src="screenshots/en/emo/e27.png" width="18" alt="Stern"> | Stern | `(*)` | <img src="screenshots/en/emo/e28.png" width="18" alt="Musik"> | Musik | `(8)` |
  | <img src="screenshots/en/emo/e29.png" width="18" alt="müde"> | müde | `\|-)` `I-)` | <img src="screenshots/en/emo/e30.png" width="18" alt="Torte"> | Torte | `(^)` |
- **Anstupsen:** lässt beim anderen das Gesprächsfenster wackeln (nur zwischen GS-Messenger-Teilnehmern;
  ein IRC-Programm zeigt eine CTCP-Meldung).
- Kommt jemand in den Kanal, erscheint unten rechts kurz „… ist jetzt online“ mit einem Ding.
- Das Fenster darf zu sein: man bleibt angemeldet, neue Nachrichten öffnen das Gespräch. *Abmelden* trennt.
- Der Messenger hat seine **eigene Verbindung** (Uthernet II: Socket 2, Marinetti, CoGS); der Browser bleibt
  frei. Mit FujiNet oder WLAN-Modem geht er nicht (nur eine Verbindung). Alles geht unverschlüsselt über Port 6667.

### Netzwerkumgebung

![Netzwerkumgebung](screenshots/network.png)

Start > Programme > Internet > **Netzwerkumgebung** zeigt alle GS/OS95-Rechner im eigenen Netz, wie bei
Windows 95. Beim Öffnen wird der eigene Rechner sichtbar (Chat-Empfang an) und sucht die anderen:

- mit der **Uthernet II** per Rundsendung an alle (Antwort in gut zwei Sekunden),
- mit jeder Karte durch eine Nachfrage an gespeicherte oder eingetragene Adressen (unten „Adresse:“
  eintippen und „Hinzufügen“).

Erreichbare Rechner stehen schwarz, nicht erreichbare grau. Auch wer einem eine Chat-Nachricht schickt,
wird eingetragen. Die Liste steht in `*:SYSTEM:GSOS95.NETZ`.

- **Doppelklick** oder **Chat**: Chat mit diesem Rechner.
- **Ordner**: seine Freigabe (siehe unten).
- **Spiel**: lädt ihn zu Schiffe versenken ein.
- **Suchen**: noch einmal suchen.

### Ordnerfreigabe

![Freigabe](screenshots/share.png)

Läuft auf einem IIgs der [Webserver](#webserver), ist sein Ordner im Netz **freigegeben**. In der
Netzwerkumgebung öffnet „Ordner“ ein Fenster mit diesem Ordner wie im Explorer: Doppelklick auf einen
Ordner öffnet ihn, Rücktaste oder „Nach oben“ geht zurück. Doppelklick auf eine Datei oder „Kopieren“ holt
sie nach `*:Downloads` – mit Dateityp und Zusatztyp, also auch Programme, Bilder und Klänge.

### Schiffe versenken

![Schiffe versenken](screenshots/battleships.png)

Start > Programme > Spiele > **Schiffe versenken** spielt gegen den Computer; aus der Netzwerkumgebung
(„Spiel“) gegen einen zweiten IIgs. Jede Seite hat fünf Schiffe (5, 4, 3, 3 und 2 Felder), zufällig verteilt.
Klick ins rechte Feld schießt: weiß ist Wasser, rot ein Treffer, schwarz ein versenktes Schiff. Nach einem
Treffer darf man noch einmal. Wer eingeladen wird, bekommt das Spiel mit Piepen nach vorn, und der
Einladende beginnt. „Neues Spiel“ startet neu (im Netz mit neuer Einladung).

### Klänge

GS/OS95 hat jetzt Systemklänge: ein Ding für Chat-Nachrichten und Einladungen, Bumm und Platsch bei
Schiffe versenken, ein Tada, wenn ein Archiv gepackt oder eine Diskette geschrieben ist. Sie werden beim
Abspielen erzeugt und brauchen keinen Platz auf der Platte. Ist der Ton in den Einstellungen aus, bleibt es
still.

![Medienwiedergabe](screenshots/media_player.png)

### E-Mail

![Posteingang](screenshots/mail_inbox.png) ![Nachricht](screenshots/mail.png)

1. **Konto eintragen:** Start > Programme > Internet > E-Mail öffnet `about:email`. Dort POP3-Server
   (Abruf), SMTP-Server (Versand), Name, Passwort und Absender-Adresse eintragen und „Speichern“
   klicken. Ports schreibt man hinter den Namen: `mail.example.com:587`. Port 995 (POP3) und 465 (SMTP)
   sind verschlüsselt und brauchen die CoGS-Karte, 110, 25 und 587 sind unverschlüsselt.
2. **Abrufen:** „Posteingang abrufen“. Die neuesten 30 Nachrichten stehen oben, mit Absender, Betreff
   und Datum; ein Klick zeigt die Nachricht. Kodierte Betreffzeilen, quoted-printable, Base64 und
   mehrteilige Nachrichten (Anhänge) werden entschlüsselt; gezeigt wird der Textteil. Ohne about:email
   geht es auch direkt: `pop://name:passwort@server/`.
3. **Schreiben und senden:** im **Editor** Apfel-E drücken. Das fügt die Vorlage ein:

   ```
   An: anna@example.com, bob@example.com
   Betreff: Grüße vom Apple IIgs

   Hallo ...
   ```

   Apfel-M sendet. In der Statuszeile steht „E-Mail gesendet.“ oder der Grund, warum es nicht ging.
   Umlaute werden als UTF-8 verschickt.
4. **Antworten:** unter einer geöffneten Nachricht steht „Antworten“. Der Editor öffnet sich mit
   `An:`, `Betreff: Re: …` und dem Originaltext, jede Zeile mit `> ` zitiert. Text schreiben, Apfel-M.
5. **Anhänge:** stehen unter dem Text als „Anhang: <name>“. Ein Klick speichert die Datei
   (Base64 oder quoted-printable entschlüsselt) in `*:Downloads:`; zu lange Namen werden für ProDOS
   gekürzt.

6. **Anhang senden:** über der Leerzeile eine Zeile `Anhang: *:Downloads:BILD` (Pfad der Datei)
   einfügen. Die Datei geht Base64-kodiert als zweiter Teil der Mail mit. Gibt es die Datei nicht,
   wird nichts gesendet und die Statuszeile sagt es.

![Antwort im Editor](screenshots/mail_reply.png)

![E-Mail im Editor](screenshots/mail_send.png)

### Newsgroups

![Newsgroups](screenshots/newsgroups.png)

In `about:email` den Newsserver (und falls nötig Name und Passwort) eintragen. Start > Programme >
Internet > Newsgroups zeigt die Apple-II-Gruppen (comp.sys.apple2 und andere) und ein Feld für jede
andere Gruppe. Eine Gruppe zeigt die letzten 30 Beiträge, unten führt „Ältere Beiträge“ weiter.
Direkt: `news://server/comp.sys.apple2`.

**Schreiben:** Unter einem Beitrag steht „Antworten“, auf der Seite einer Gruppe „Neuer Beitrag“. Der
Editor öffnet sich mit `Newsgroups:`, `Betreff:` und bei Antworten mit `References:` und dem zitierten
Text. Apfel-M schickt den Beitrag an den Newsserver aus `about:email` (mit Anmeldung, wenn Name und
Passwort eingetragen sind; Port 563 ist verschlüsselt und braucht die CoGS-Karte). Die Statuszeile
meldet „Beitrag gesendet.“ oder z. B. „Der Server erlaubt kein Schreiben.“

![Antwort in einer Newsgroup](screenshots/news_reply.png)

---

## 7. Terminal, Telnet und SSH

![Terminal](screenshots/terminal.png)

Start > Programme > Internet > Terminal öffnet das Mailbox-Telefonbuch (bis 8 Einträge, oder
„Direkt verbinden“). `telnet://rechner:port` geht auch direkt in der Adresszeile.

- **Vollbild mit 80 × 25 Zeichen**, PC-Zeichensatz (CP437) und ANSI-Farben. Apfel-F wechselt zwischen
  Farbe (320er Modus) und scharfen Graustufen (640er Modus).
- ANSI/VT100-Steuerfolgen werden ausgewertet. Als Terminaltyp meldet GS/OS95 „ANSI“ mit 80 × 25 Zeichen.
- **Dateiübertragung:** ZMODEM-Downloads starten von selbst. Apfel-D empfängt mit XMODEM oder YMODEM,
  Apfel-U sendet mit XMODEM, **Apfel-Z sendet mit ZMODEM** (startet beim Gegenüber `rz` von selbst).
  Empfangenes landet in `*:Downloads`; zum Senden einen Namen aus `*:Downloads` oder einen ganzen Pfad
  eintippen.
- **Beenden:** Apfel-Esc oder Strg-].

**SSH** (nur mit FujiNet): `ssh://benutzer@rechner`. Danach fragt das Terminal nach dem Passwort.

![SSH](screenshots/ssh.png)

**IRC:** `irc://rechner/kanal` läuft im Browserfenster, ähnlich wie mIRC. Die Adresszeile ist die Eingabezeile.
Mit `irc://name@rechner/kanal` meldest du dich mit eigenem Namen an (`name:passwort@` schickt zusätzlich ein Passwort),
sonst heißt du GS95 mit vier Ziffern. Ist der Name belegt, wird ein `_` angehängt.

- Jede Zeile beginnt mit der Uhrzeit: `<bob> Text` im Kanal, `* bob winkt` für Aktionen, `*bob*` für private
  Nachrichten, `-bob-` für Hinweise, `<bob:#anderer>` aus einem anderen Kanal.
- Betreten, Verlassen, Gehen, Namenswechsel und Thema werden als Sätze angezeigt, beim Betreten die Namen im Kanal.
- Fett und Farben aus mIRC: Fett wird angezeigt, Farbcodes werden ausgefiltert. Umlaute in UTF-8 und Latin-1.
- Steht dein Name in einer Zeile, ist die ganze Zeile fett.
- **Leute im Kanal:** `/leute` (oder `/nicks`) öffnet rechts ein Fenster mit allen Namen, Betreiber (@) und Stimme (+) zuerst, sonst nach dem Alphabet. Der Browser rückt daneben, die Eingabe bleibt in der Adresszeile. Die Liste folgt Betreten, Verlassen, Gehen, Rauswurf und Namenswechsel. Pfeile oder Klick oben/unten blättern, Esc schließt.
- Befehle: `/join #kanal` (wechselt auch den Kanal für die Eingabe), `/msg name text`, `/me text`,
  `/query name` (Eingaben gehen dann an diese Person), `/leute`, `/part`, `/names`, `/nick name`, `/quit [grund]`;
  alles andere wird so an den Server geschickt (`/topic #kanal :text` → `TOPIC #kanal :text`).
- CTCP VERSION und PING werden beantwortet.

---

## 8. MS-DOS-Eingabeaufforderung

![MS-DOS](screenshots/msdos.png)

Start > Programme > Werkzeuge > MS-DOS. Vollbild wie unter DOS; Laufwerk C: ist das Startlaufwerk.

| Befehl | Wirkung |
|---|---|
| `DIR`, `CD`, `CD ..`, `CD \` | Inhalt zeigen, Ordner wechseln |
| `TYPE datei` | Text seitenweise zeigen (Esc stoppt) |
| `CLS`, `COLOR 1E` | Bildschirm löschen, Farben |
| `DATE`, `TIME`, `MEM`, `VER`, `ECHO` | wie unter DOS |
| `PING [-t] [-n anzahl] rechner` | ICMP-Echo mit CoGS-Karte, sonst Verbindungsaufbau (TCP Port 80) |
| `TRACERT [-h hops] rechner`, `PORTCHK rechner [port]` | Weg zum Rechner, Port-Test mit Zeit (CoGS-Karte) |
| `MYIP`, `NETTEST`, `HELP NET` | eigene und öffentliche Adresse; DNS/TCP/TLS-Test; Liste der Netzwerkbefehle |
| `NSLOOKUP rechner` | Namen auflösen |
| `IPCONFIG [/ALL]`, `WINIPCFG` | Netzwerkkarte, Adressen, DHCP, MAC (CoGS: auch WLAN, Firmware, Kartenspeicher) |
| `FINGER benutzer@rechner` | Finger-Abfrage |
| `WHOIS domain` | Inhaber einer Domain (fragt erst whois.iana.org, dann den zuständigen Server) |
| `DICT wort` | Worterklärung von dict.org (englisch) |
| `CURL adresse` | Webseite als Text, z. B. `CURL example.org` (nur http; HTML ohne Tags, Umlaute umgesetzt, bei Weiterleitung das Ziel) |
| `WETTER ort` | Wetterbericht von wttr.in, z. B. `WETTER Berlin` |
| `WIKI begriff` | Anfang des Wikipedia-Artikels als Text (über FrogFind) |
| `NEWS [name]` | Schlagzeilen eines Feeds: `BBC`, `HEISE`, `TAGESSCHAU`, `SLASHDOT`, `HN` oder eine Adresse; ohne Name tagesschau (mit TLS-Karte) bzw. BBC |
| `TELNET rechner [port]`, `FTP rechner[/pfad]` | öffnet die Verbindung im Terminal bzw. Browser |
| `TIME /SYNC` | Uhr über das Netz stellen |
| `HELP`, `EXIT` | Hilfe, zurück zum Schreibtisch |

Pfeil hoch holt den letzten Befehl zurück. Die Eingabeaufforderung verändert keine Dateien: `DEL`,
`COPY`, `FORMAT` und ähnliche Befehle sind harmlos.

### ProDOS-Eingabe

![ProDOS](screenshots/prodos.png)

Start > Programme > Werkzeuge > ProDOS: dasselbe Vollbild mit dem Bereitschaftszeichen `]`. Pfade
schreibt man wie unter ProDOS mit `/` (`/SYSTEM.DISK/SYSTEM`), relativ zum Präfix.

| Befehl | Wirkung |
|---|---|
| `CAT`, `CATALOG` | Verzeichnis mit Name, Typ (SYS, S16, TXT, DIR …), Blöcken und Datum, darunter freie/belegte Blöcke |
| `PREFIX` | Präfix zeigen; `PREFIX /VOL/ORDNER` oder `PREFIX ORDNER` setzt es |
| `-NAME` | Programm (SYS, S16, EXE) starten; danach kommt GS/OS95 zurück |
| `HOME`, `HELP`, `MSDOS`, `BYE` | Bildschirm löschen, Hilfe, zur MS-DOS-Eingabe, beenden |

Unbekanntes beantwortet sie standesgemäß mit `?SYNTAX ERROR`.

---

## 9. Paint

![Paint](screenshots/paint.png)

Start > Programme > Werkzeuge > Paint. Bild 320 × 200 mit den 16 Farben des Schreibtischs.

**Werkzeuge:** Stift, Pinsel, Radierer, Sprühdose, Linie, Rechteck, gefülltes Rechteck, Füllen,
Ellipse, gefüllte Ellipse, Pipette (danach geht es zum vorigen Werkzeug zurück) und Text.

**Text:** Ins Bild klicken und tippen. Return oder ein Klick setzt den Text, Esc verwirft ihn.

| Taste | Wirkung |
|---|---|
| S | Speichern als $C1-Bild; neue Bilder heißen `*:BILD1`, `*:BILD2` … |
| Z | Rückgängig |
| N | Neues Bild |
| Pfeiltasten | Ausschnitt verschieben |
| Esc | Schließen; bei ungespeichertem Bild erst nachfragen, ein zweites Esc verwirft es |

Bilder öffnen: im Bildbetrachter die Taste B drücken, oder im Browser Strg-P für das Bild einer Webseite.

![Webbild in Paint](screenshots/paint_from_web.png)

---

## 10. Weitere Programme

| Programm | Bedienung |
|---|---|
| **Editor** | Textdateien bis 32000 Zeichen, Umbruch am Fensterrand, Umlaute. Pfeile, Apfel-Pfeile (Zeilenanfang/-ende, Seite), Wahl-Pfeile (Wort), Delete, Strg-D (rechts löschen), Klick setzt den Cursor. **Markieren:** Ziehen mit der Maus, Shift-Klick, Shift mit den Pfeiltasten, Apfel-A alles. **Ablage:** Apfel-C, Apfel-X, Apfel-V. **Suchen:** Apfel-F (groß/klein egal), Apfel-G weitersuchen, Apfel-R alle ersetzen. **Apfel-L** geht zu einer Zeilennummer. **Apfel-Z** macht Tippen oder Löschen rückgängig (nochmal: wiederherstellen). **Apfel-P** druckt auf `.PRINTER`. Apfel-E fügt eine E-Mail-Vorlage ein, Apfel-M sendet. Apfel-S speichert (neue Texte fragen nach dem Pfad), Apfel-N neu, Esc schließt (fragt bei Änderungen). Gespeichert wird mit CR als Zeilenende |
| **Datum/Uhrzeit** | Klick auf die Uhr: Monatskalender (heute blau), Zifferblatt, Datum ausgeschrieben. Pfeile blättern Monate, Pfeil hoch/runter Jahre, H springt zu heute, „Ändern…“ stellt die Uhr |
| **Rechner** | 16 Stellen. Ziffern, `+ - * /`, Return oder `=`, `%`. W Wurzel, Q Quadrat, R 1/x, ! Fakultät, P Pi, N Vorzeichen, Speichertasten. Esc löscht, zweimal Esc schließt. **Wissenschaftlich:** F schaltet die obere Tastenreihe auf sin, cos, tan (Grad), ln, log und x^y um; Tasten S, O, T, L, G, Y, dazu X für e hoch x |
| **Notizzettel** | Start > Programme > Werkzeuge > Notizzettel. Gelber Zettel oben rechts: tippen, Return für eine neue Zeile, Löschtaste. Esc speichert und schließt. Der Text bleibt in `*:SYSTEM:GSOS95.NOTIZ` (gespeichert bei Return, Esc und jede Minute) |
| **Termine & Wecker** | Start > Programme > Werkzeuge > Termine & Wecker. Eine Zeile je Termin: `TT.MM. Text` (Erinnerung am Tag) oder `TT.MM. HH:MM Text` (zu dieser Minute). Unten der Wecker: Strg-W an/aus, Pfeil hoch/runter ±5 Minuten, links/rechts ±1 Stunde. Zur Zeit erscheint ein gelbes Fenster „Erinnerung“ mit Piepton, auch wenn das Termin-Fenster zu ist. Gespeichert in `*:SYSTEM:GSOS95.TERMINE` und `GSOS95.WECKER` |
| **Bildbetrachter** | Doppelklick auf ein Bild ($C0/$C1) im Explorer. Pfeil rechts/runter oder Leertaste: nächstes Bild im Ordner, Pfeil links/hoch: voriges, D: Diashow (alle 5 Sekunden), B: in Paint bearbeiten, Esc oder Klick: zurück |
| **FreeCell** | Start > Programme > Spiele > FreeCell. Die Spielnummern 1–32000 verteilen genau wie unter Windows. Karte anklicken, dann das Ziel; Doppelklick legt in eine freie Zelle. Mehrere Karten wandern auf einmal, soweit Zellen und leere Spalten reichen; sichere Karten gehen von selbst auf die Ablagen. N neues Spiel, R von vorn, U rückgängig |
| **Hearts** | Start > Programme > Spiele > Hearts. Du gegen Westen, Norden und Osten, Regeln wie unter Windows: drei Karten weitergeben (links, rechts, gegenüber, keine), Kreuz 2 spielt aus, Farbe bedienen, Herz erst ausspielen, wenn Herz gefallen ist, im ersten Stich keine Punkte. Herz 1 Punkt, Pik-Dame 13; wer alle 26 holt, „schießt den Mond“ und die anderen bekommen 26. Bei 100 Punkten ist Schluss, Sieger hat die wenigsten. N neues Spiel |
| **Flipper** | Start > Programme > Spiele > Flipper. Ein Tisch mit Kuppel, Abschussrinne, drei Bumpern (100 Punkte), zwei Schleudern und drei Rollbahnen oben (je 500 Punkte; alle drei: 2000 Punkte Bonus und höherer Multiplikator bis x5). Links drei Fallziele (je 750 Punkte; alle drei: 5000 Punkte, sie stehen wieder auf; jedes zweite Mal eine Extrakugel). Außen neben den Rückleitungen liegt je ein Auslauf: Dort geht die Kugel verloren. Während des Spiels bleibt der Mauszeiger außerhalb des Tisches sichtbar; ein Klick hält das Spiel an und geht an das angeklickte Fenster (das X schließt den Flipper). Leertaste halten und loslassen = Abzug (je länger, desto kräftiger), Y oder Wahltaste = linker Flipper, - oder Apfeltaste = rechter Flipper, Esc = Pause, N = neues Spiel. Drei Kugeln, der Rekord bleibt bis zum Ausschalten. |
| **Spider-Solitär** | Start > Programme > Spiele > Spider-Solitär. 104 Karten in zehn Spalten; absteigende Folgen einer Farbe ziehen als Ganzes, jede Karte darf auf eine um eins höhere. Eine fertige Folge König bis As geht von selbst weg, nach acht ist das Spiel gewonnen. Karte anklicken (die Folge ab dort), dann die Zielspalte. „Austeilen“ unten rechts oder Leertaste legt auf jede Spalte eine Karte (keine Spalte darf leer sein). 1, 2 oder 4 wählt die Zahl der Farben, U nimmt den letzten Zug zurück, N startet neu. |
| **Schiffe versenken** | Siehe [Schiffe versenken](#schiffe-versenken). |
| **Abfahrt** | Start > Programme > Spiele > Abfahrt. Ein Skispiel: Pfeil links/rechts lenkt in fünf Stufen, Pfeil runter fährt gerade (am schnellsten). Bäumen und Steinen ausweichen, Stürze kosten Zeit. Ab 2000 m kommt der Yeti – wer gerade fährt, entkommt ihm. Leertaste oder Klick startet, Esc hält an, N neues Spiel. |
| **Solitär** | Klondike wie unter Windows. Karten ziehen, Doppelklick legt ab, Klick auf den Talon zieht. N neues Spiel, U rückgängig, D eine/drei Karten, A alles ablegen |
| **Minesweeper** | 9 × 9 Felder, 10 Minen. Wahltaste-Klick setzt eine Fahne. Smiley = neues Spiel, die Bestzeit wird gemerkt |
| **CD-Wiedergabe** | Audio-CDs in SCSI-CD-Laufwerken (AppleCD SC/150/300/600 und SCSI-2-Laufwerke). Leertaste Wiedergabe/Pause, Pfeile Titel, S Stopp, E Auswerfen, L nächstes Laufwerk, I Titelnamen aus dem Internet (CDDB). Eine neu eingelegte CD spielt von selbst |
| **Nachrichten** | RSS-/Atom-Feeds als Seite (`about:rss`) |
| **Software-Archiv** | Asimov-Archiv durchsuchen und herunterladen (`about:archiv`) |
| **Wetter** | Vorhersage für einen Ort (`about:wetter`) |
| **Systemmonitor** | Start > Programme > Werkzeuge. Prozessor und Takt, Speicher (gesamt, frei, größter Block), Versionen, Uhr, Belegung jeder Speicherbank und die Karten in den Steckplätzen. Darunter die erkannte Beschleunigerkarte: AppleSqueezer (v1, GS, GS Turbo) mit Kernversion, Tempo, RAM/XRAM und ob DMA möglich ist (die Einstellungen werden nur gelesen), ZipGS mit Tempo in Prozent, Cachegröße und DMA. Eine TransWarp GS wird seit 2.2.2 über ihre Firmware erkannt (Version, Tempo, Cache). Die Knöpfe „-“ und „+“ neben der Karte (oder die Tasten - und +) stellen das Tempo sofort um: AppleSqueezer in den Stufen ihres Kontrollfelds (GS 3/5/8/10/14 MHz, nie langsamer als 3 MHz; GS Turbo 2,8/7/16/24/48 MHz), ZipGS in Schritten von 6,25 %. Ein so gestelltes Tempo ist mit „(eingestellt)“ markiert und gilt bis zum Reset; beim Verlassen von GS/OS95 kommt das gespeicherte Tempo zurück. Ist das Kästchen „merken“ angekreuzt, stellt GS/OS95 das gewählte Tempo bei jedem Start wieder ein (nur wenn dieselbe Kartenart steckt); jede Änderung mit „-“/„+“ wird dann gleich mitgemerkt. T schaltet den IIgs-Takt zwischen schnell und 1 MHz. Beschleunigung, RAM und XRAM der AppleSqueezer haben kein Register für den laufenden Betrieb: dafür das Kontrollfeld der Karte und Ctrl-Apfel-Reset. GS/OS95 schreibt nie in den Flash der Karte. Hier sitzt auch der Schalter „Abstürze simulieren“. R misst neu, C zeigt den Absturz-Dialog sofort |
| **Task-Manager** | Ctrl-Apfel-Entf oder Start > Programme > Zubehör > Task-Manager. Liste der offenen Fenster, freier Speicher und Zahl der Fenster. Pfeile wählen, Return oder Entf schließt das gewählte Fenster, Esc schließt den Task-Manager |
| **Laufwerk sichern** | Start > Programme > Zubehör > Laufwerk sichern. Listet die Laufwerke mit Datenträger. Pfeil rechts wählt das Ziel: eine Datei *:ABBILDER:NAME.PO (ProDOS-Abbild, freie Blöcke belegen keinen Platz) oder ein Abbild auf der SD-Karte der AppleSqueezer. Return schreibt das Abbild. Z und danach J spielt das Abbild auf das gewählte Laufwerk zurück (nie auf das Startlaufwerk); danach neu starten |
| **Tempo pro Programm** | Textdatei *:SYSTEM:GSOS95.TEMPO, eine Zeile je Programm: `NAME=MHz` (Dateiname ohne Pfad, Tempo wie 2,8, 7, 16, 24 oder 48). Startet man ein solches Programm, stellt GS/OS95 die AppleSqueezer vorher auf dieses Tempo; zurück in GS/OS95 gilt wieder das gemerkte Tempo. Zeilen mit `;` sind Kommentare; die mitgelieferte Datei enthält nur Beispiele |
| **Bilder auf HDMI** | Versuch, nur AppleSqueezer GS Turbo ab Kern 27 mit Grafikfunktion. Doppelklick auf eine .BMP-Datei (256 Farben, 320 Punkte breit, ab 200 Zeilen, unkomprimiert): das Bild erscheint in voller Farbe am HDMI-Ausgang der Karte, der IIgs-Monitor zeigt weiter den Schreibtisch. Pfeil rechts oder Leertaste zeigt die nächste .BMP im selben Ordner, Pfeil links die vorige (rundum), jede andere Taste schaltet zurück. Beispielbilder: Ordner HDMI.BILDER auf dem Startlaufwerk (Mandelbrot, Plasma, Sonnenuntergang, Farbtafel, Farbrad). Ohne passende Karte kommt eine Meldung |
| **HDMI-Anzeige** | Apfel-H (Schreibtisch oder Explorer) schaltet am HDMI-Ausgang der GS Turbo einen zweiten Bildschirm ein: große Uhr mit Sekunden, Wochentag und Datum, freier Speicher und Zahl der Fenster, sekundengenau nachgeführt. Der IIgs-Monitor läuft normal weiter. Solange sie an ist, öffnen sich IIgs-Bilder (Typ $C1, 32 KB) per Doppelklick auf HDMI; nach dem Bild kehrt die Anzeige zurück. Vor dem Start eines Programms schaltet GS/OS95 sie aus |
| **Bildschirmfoto** | Apfel-# (Apfel-Umschalt-3) speichert den Schreibtisch als `*:FOTO01.BMP`, `FOTO02.BMP` … (320 × 200, 256 Farben aus den 16 IIgs-Paletten). Am PC zu öffnen oder per Doppelklick auf HDMI |
| **HDMI: Sterne und Musik** | Das zweite Apfel-H schaltet die HDMI-Anzeige von der Uhr auf einen Sternenflug (Bildschirmschoner), das dritte schaltet sie aus. Läuft Musik (Extras > Musik), zeigt HDMI vier Pegelsäulen in Regenbogenfarben, eine je Kanal |
| **Selbsttest** (Extras) | Bericht über Build, Speicher, Beschleuniger, Steckplätze und alle Geräte mit Datenträgername; bei CD-Laufwerken, ob die CD als CD-ROM erkannt wird; Hinweis auf ein Absturzprotokoll. M misst zusätzlich RAM-Laufwerk und SD-Karte, S speichert den Bericht als `*:GSOS95.TEST` – die Datei bei Fehlerberichten bitte mitschicken. Pfeile blättern |
| **Protokoll-Betrachter** (Extras) | zeigt `*:SYSTEM:GSOS95.LOG` (Taste 1) oder `GSOS95.ABSTURZ` (Taste 2); K schreibt beides mit dem Selbsttest als `*:FEHLERBERICHT.TXT` |
| **Musik** (Extras) | MOD-Spieler für 4-Kanal-Module (Kennung M.K.) über den Ensoniq-Klangchip. **Links** die Dateiliste: Ordner stehen in [ ], [..] geht eine Stufe höher, ganz oben stehen alle Datentraeger; Klick wählt, ein zweiter Klick oder Return öffnet den Ordner bzw. spielt die MOD. Rechts neben der Liste der Rollbalken (seit 2.4.0): Pfeile eine Zeile, Klick in die Spur eine Seite, der Schieber lässt sich ziehen. **Rechts** ein Pegel je Kanal (grün/gelb/rot), Position/Zeile und Lautstärke (0–8). **Knöpfe:** Spielen, Stopp, Weiter, Modus (Einzeln / Jukebox = der Reihe nach / Zufall, jeweils aus dem angezeigten Ordner; seit 2.4.1: in den Modi Jukebox und Zufall spielt „Spielen“ auf einem markierten Ordner gleich den ganzen Ordner; Ansicht-Knopf: Balken, Oszi, Spektrum, Punkte), - und +. Tasten: Leertaste Stopp, N weiter, M Modus, -/+ Lautstärke, Entf oder Pfeil links eine Stufe höher, Esc hält an und schließt. Doppelklick auf eine .MOD-Datei im Explorer spielt sie ebenfalls. Die Musik läuft weiter, während man arbeitet. **Seit 2.1.86:** alle ProTracker-Effekte (0 Arpeggio, 1/2/3 Tonhöhe gleiten, 4/6 Vibrato, 5/A Lautstärke gleiten, 7 Tremolo, 8 links/rechts, 9 Sample-Versatz (auf 256-Byte-Seiten angenähert), B/D Sprünge, C Lautstärke, F Tempo, E1–EE inkl. Schleife, Wiederanschlag, Abschneiden, Verzögern, Musterpause; E0, E3, EF ohne Wirkung), Feinstimmung, Stereo L R R L, Module mit 4, 6 oder 8 Kanälen (M.K., 6CHN, 8CHN, OCTA …) und alte Soundtracker-Module mit 15 Instrumenten. Passen die Samples nicht in die 64 KB des Klangchips, werden sie beim Laden halbiert oder geviertelt (etwas dumpfer). **P** schaltet die Musteransicht ein: die Noten um die gerade gespielte Zeile wie in einem Tracker (4 Kanäle). Solange Musik spielt, steht im Infobereich unten rechts eine Note; Klick öffnet die Musik. **Schach (seit 2.1.90):** Start > Programme > Spiele > Schach. *Gegen PC*: Sie spielen Weiß, der Computer antwortet nach einigen Sekunden („Denke …“). *Übers Netz*: Gegner ist die Gegenstelle des Chats; Sie spielen Weiß, beim Gegner öffnet sich das Brett von selbst mit Schwarz unten. Figur anklicken, dann das Zielfeld; Umwandlung immer in eine Dame. *Aufgeben* beendet die Partie, *Drehen* dreht das Brett. **Dateien vergleichen (seit 2.1.90):** zwei Dateien im Explorer markieren, Wahltaste-Klick > *Vergleichen*: Zeilen nur in der ersten Datei rot mit „-“, nur in der zweiten grün mit „+“. **Seit 2.1.89:** Klick auf die Note im Infobereich öffnet den **Mini-Player** über der Uhr: Titel, Position, Fortschritt, Knöpfe Pause/Spielen, Weiter, Stopp und Player (Tasten Leertaste, N, S, P; Esc schließt nur das Fenster). Im großen Player schaltet **O** reihum zwischen Pegel, **Oszilloskop** (Wellenform jedes Kanals) und (seit 2.1.92) **Spektrum** um: 16 Bänder über drei Oktaven, berechnet aus Tonhöhe und Pegel der Kanäle. **Seit 2.1.98:** Die Wiedergabe rechnet nur noch gut halb so viel je Takt (Lautstärke nur bei Änderung schreiben, schnellere Teilung mit Merktabelle, schnelleres Malnehmen); bei 2,8 MHz gehen auch bei 8 Kanälen keine Takte mehr verloren, wenn nebenbei gearbeitet wird. **Seit 2.1.97:** Die **Lautstärkespalte** von S3M/XM bleibt vollständig erhalten (als eigene Ebene neben den Mustern), auch wenn in derselben Zeile ein Effekt steht. Beim Umsetzen erscheint ein Fenster „Umsetzen in MOD …“ mit Balken. **Seit 2.1.96:** Auch **.S3M** (Scream Tracker 3) und **.XM** (FastTracker 2) werden erkannt und beim Laden in ein MOD umgesetzt: die ersten 8 benutzten Kanäle, je Instrument das erste Sample (8 oder 16 Bit, bei 16 Bit das obere Byte), Tonhöhen über C2SPD bzw. relative Note und Feinstimmung, XM-Muster mit anderer Zeilenzahl als 64 werden aufgeteilt. Die meisten Effekte werden in ProTracker-Effekte übersetzt (Tempo, Sprünge, Gleiten, Vibrato, Lautstärke inkl. Lautstärkespalte, Feingleiten, Retrigger, Note aus); was MOD nicht kennt (Hüllkurven, Panning-Gleiten, globale Lautstärke), fällt weg. Das Original bleibt unverändert. **Seit 2.1.95:** Im Modus „Zufall“ kommt jedes Stück des Ordners einmal dran, dann wird neu gemischt. **Seit 2.1.94:** Ansicht und Lautstärke bleiben über einen Neustart erhalten (GSOS95.NET); die Klangspeicher-Seiten 1–7 werden beim Abspielen gesichert, für Samples genutzt und beim Stopp zurückgeschrieben. **Seit 2.1.93:** **S** oder der Knopf **+Spektrum** blendet das Spektrum zusätzlich unter den Balken ein (Balken dann halb so hoch); der Knopf **Ansicht** schaltet wie O weiter. Öffnet sich der kleine Player, wird der große ausgeblendet. **Seit 2.1.92:** Die Note im Infobereich ist immer zu sehen (blau, solange Musik spielt, sonst grau); ohne Musik öffnet ein Klick den Player. Klang: Ein Instrument ohne Note wechselt das Sample erst beim nächsten Anschlag (vorher stimmten danach Tonhöhe und Schleife nicht); die Samples werden dichter im Klangspeicher abgelegt (58 statt 52 KB nutzbar, große Tabellen zuerst, ein Sample belegt nur seine Seiten), dadurch müssen viel seltener Samples verkleinert werden; Samples über 32 KB werden halbiert statt abgeschnitten; alle 32 Oszillatoren werden eingeschaltet. **Schach seit 2.1.97:** fünf Stufen: *Anfänger* (Tiefe 1, jeder zweite Zug zufällig), Leicht, Mittel, Schwer und *Meister* (rechnet nach Stufe Schwer noch 4 Halbzüge tief; reicht die Bedenkzeit von 90 Sekunden nicht, gilt der Zug aus Schwer – ohne Beschleuniger dauert ein Zug dann bis zu zwei Minuten). **Schach seit 2.1.95:** Zieht ein Bauer auf die letzte Reihe, erscheinen rechts vier Knöpfe (Dame, Turm, Läufer, Springer; Tasten D T L S, englisch Q R B N, Esc bricht ab). Die ersten Züge spielt der Computer aus einem kleinen Eröffnungsbuch (12 Eröffnungen, zufällig gewählt). Dreifache Stellungswiederholung und 50 Züge ohne Bauernzug und Schlag beenden die Partie remis. **Schach seit 2.1.94:** Rechts steht die Zugliste (letzte 13 Züge, z. B. „3 d1h5 b8d7“), darunter die geschlagenen Figuren je Seite (W:/S:, D T L S B). **Sichern** (Taste S) legt die Partie gegen den PC in *:System:GSOS95.SCHACH ab, **Laden** (Taste L) holt sie zurück (Stellung, Zugliste, Stufe; nicht im Netzspiel). **Schach seit 2.1.92:** *Zurück* (oder Taste U) nimmt den eigenen Zug und die Antwort des Computers zurück (bis 40 Halbzüge, nur gegen den PC); *Stufe* wechselt Leicht (1 Halbzug Suchtiefe), Mittel (2) und Schwer (3, ohne Beschleuniger deutlich langsamer). Läuft Musik, wählt der Bildschirmschoner die **Fliegenden Fenster**, deren Tempo dem Pegel folgt. **Seit 2.1.87:** über der Liste die Knöpfe **Hoch** (eine Stufe höher) und **Laufwerke** (alle Datenträger); Ordner und Laufwerke öffnen mit einem Klick, eine MOD spielt beim zweiten Klick. Erkannt werden Dateien mit der Endung .MOD und Amiga-Namen wie MOD.TITEL, bis 96 Einträge je Ordner und Module bis 1,25 MB. Module mit mehr als 8 Kanälen (z. B. 28CH) werden mit „Zu viele Kanäle“ abgelehnt. Der Klang ist korrigiert: richtige Tonhöhe auch bei langen Samples, Schleifen ohne Lücke; passt nicht alles in den Klangchip, wird nur das größte Sample verkleinert. Fünf eigene Beispiele liegen in MUSIK |
| **Lupe** (Extras) | zeigt die Umgebung des Mauszeigers vierfach vergrößert im Lupenfenster; - schaltet auf zweifach, + zurück |
| **Zeichentabelle** (Extras) | alle Zeichen der Systemschrift. Pfeile und Return oder Klick sammeln Zeichen in der Zeile unten, Entf löscht das letzte, Apfel-C oder „Kopieren“ legt die Zeile in die Ablage (Einfügen im Editor mit Apfel-V) |
| **Designs** (Extras) | Links die zwölf Farbschemata (seit 2.1.92 auch Abendrot, Lavendel, Ozean, Mitternacht), rechts die Hintergrundbilder (IIgs-Bilder Typ $C1, 32 KB, im Ordner `*:HINTERGRUND`, bis 11) mit Vorschau. Ein Klick übernimmt sofort und wird gemerkt. Tastatur: Tab oder Pfeil links/rechts wechselt die Liste, Pfeil hoch/runter wählt. „(kein Bild)“ schaltet das Bild ab. Unter der Vorschau seit 2.4.0 vier Schalter: **Animation** (wandernde Rahmen beim Öffnen, Schließen, Verkleinern), **Inhalt ziehen** (Fenster wird beim Verschieben laufend neu gezeichnet), **Hinweise** (gelbe Schilder über der Taskleiste), **Klänge** (ein Klick wechselt aus / Meldung / alle), seit 2.4.2 **Tipps** (Tipp des Tages nach jedem Start; „Nächster Tipp“ oder Taste N blättert, das Kästchen im Fenster schaltet ihn wieder ab). Neun Beispiele liegen bei: Wolken, Kacheln und seit 2.1.92 Sterne, Abendrot, Berge, Wellen, Karo, Marmor, Holz |
| **Startprüfung** | Wurde GS/OS95 nicht über Beenden verlassen (ausgeschaltet, Absturz), erscheint beim nächsten Start ein Fenster: S startet ScanDisk, W lädt die letzten funktionierenden Einstellungen (beim letzten richtigen Beenden als `GSOS95.PREFS.OK` und `GSOS95.NET.OK` gesichert), A fragt nie wieder, Esc macht weiter |
| **Uhr per Netz** | Klick auf die Uhr öffnet Datum/Uhrzeit. Das Kästchen „Uhr per Netz“ (oder Taste N) stellt die Uhr bei jedem Start über das Netz (wie sonst beim ersten Seitenaufruf). Nur wenn eine Netzwerkkarte eingerichtet ist; der Start dauert dann ein paar Sekunden länger |
| **Wöchentliche Sicherung** | In „Laufwerk sichern“ schaltet A für das gewählte Laufwerk und Ziel die automatische Sicherung ein. Beim Start sichert GS/OS95 das Laufwerk, wenn die letzte Sicherung mindestens eine Woche her ist, und meldet das Ergebnis. Noch einmal A schaltet sie aus |
| **Mehrere Dateien packen** | Mehrfachauswahl (Umschalt-/Apfel-Klick, Strg+A) und dann Datei > Komprimieren (ShrinkIt): alle gewählten Dateien und Ordner kommen in ein Archiv, Ordner mit ihrem Namen davor |
| **Eigenschaften – Details** | Neue Karte neben „Allgemein“: Dateityp und Hilfstyp, Speicherart (Seedling, Sapling, Tree, erweitert), Daten- und Ressourcenzweig, belegte Blöcke, Fragmente (bei ProDOS selbst nachgezählt: 1 = am Stück) und Zugriffsrechte |
| **Laufwerke** | Eigenschaften jedes Laufwerks: Dateisystem, belegt, frei, Kapazität und eine Torte in 3D wie bei Windows 95. Pfeil links/rechts wechselt das Laufwerk. Knöpfe für ScanDisk und Defragmentieren |
| **ScanDisk** | liest die echte ProDOS-Belegungstabelle und zeigt sie als Raster. Seit 2.1.92 wählen die Knöpfe **<** und **>** unten links (oder Pfeil links/rechts) das Laufwerk; vorher war es immer das Startlaufwerk. Seit 2.1.95 liest das Defragmentieren jeden geschriebenen Block zurück und vergleicht ihn; vor dem Umstellen eines Ordnereintrags prüft es, dass der Ordnerblock auf der Platte unverändert ist. Bei einer Abweichung bricht es ab, bevor etwas umgestellt wird, und gibt die schon reservierten Zielblöcke wieder frei. Seit 2.1.94 werden beliebig viele Ordner gelesen; kann ScanDisk etwas nicht lesen, steht „Nicht alles gelesen“ da, und verlorene Blöcke gelten dann als „unsicher“ (kein Fehler, R gibt sie nicht frei). Vor R und Defragmentieren fragt ScanDisk jedes Mal „Vorher sichern?“. Seit 2.1.93 zeigt der Fortschrittsbalken die echte Prüfung (geprüfte Blöcke), beim Defragmentieren Prüfung bis zur Hälfte und Zusammenlegen bis zum Ende. Dann läuft es durch alle Ordner und Dateien und vergleicht, welche Blöcke wirklich benutzt werden, mit der Tabelle (siehe [ScanDisk](#scandisk)) |
| **Defragmentierung** | Laufwerk mit **<** / **>** wählen (seit 2.1.92), prüft zuerst wie ScanDisk und legt dann bei fehlerfreiem ProDOS-Datenträger jede zerstückelte Datei an einem Stück in freien Platz (siehe [ScanDisk](#scandisk)); das Raster zeigt danach die neue Belegung |
| **Simulierte Abstürze** | Standard aus. Eingeschaltet erscheint etwa einmal in der halben Stunde „Programm reagiert nicht“ für das vordere Fenster („Beenden“ schließt einfache Fenster, Editor und Paint nie), selten auch der Bluescreen. Jeder Absturz nennt eine andere Ausnahme, 24-Bit-Adresse (Bank/Adresse, z. B. `E1/5BD0`) und ein anderes Modul. Nur zum Spaß |

> **CD-Wiedergabe und Beschleunigerkarten:** Die Apple High-Speed-SCSI-Karte überträgt mit **DMA**. Mit
> Beschleunigern, die kein DMA können, läuft die CD-Wiedergabe deshalb nicht – zum Beispiel mit dem
> **AppleSqueezer GS**, solange Beschleunigung und Speichererweiterung eingeschaltet sind. Abhilfe:
> - den Beschleuniger zum CD-Hören abschalten (beim AppleSqueezer GS der „transparente Modus“; dann geht
>   DMA, aber ohne Beschleunigung und Zusatzspeicher), oder
> - die SCSI-Karte ohne DMA betreiben: Sie hat dafür einen **Pseudo-DMA-Modus**, in dem der Prozessor die
>   Daten selbst holt. Umgestellt wird mit dem DMA-Schalter (DIP-Schalter 1 der Karte; welche Stellung „aus“
>   ist, steht im Handbuch der Karte). Das sollte mit jedem Beschleuniger gehen, ist mit GS/OS95 aber noch
>   nicht getestet. Ohne DMA wird die Festplatte an dieser Karte etwas langsamer.
>
> Ältere **TransWarp GS** sind erst mit dem GAL „2B“ DMA-fähig. Andere Beschleuniger (z. B. ZipGS) sind noch
> nicht getestet – Erfahrungen bitte melden. Derselbe Hinweis steht in der eingebauten Hilfe (Start > Hilfe).

![FreeCell](screenshots/freecell.png) ![Hearts](screenshots/hearts.png) ![Flipper](screenshots/pinball.png) ![Systemmonitor](screenshots/sysmon.png) ![Laufwerke](screenshots/drives.png) ![ScanDisk](screenshots/scandisk.png) ![Defragmentierung](screenshots/defrag.png) ![Absturz](screenshots/crash.png)

#### ScanDisk

![ScanDisk mit Fehlern](screenshots/scandisk_check.png)

ScanDisk (Werkzeuge > ScanDisk oder der Knopf im Fenster Laufwerke) prüft ProDOS-Laufwerke **nur
lesend**. Nach dem Durchgang über das Raster läuft es durch das Hauptverzeichnis und alle
Unterordner, liest bei jeder Datei die Indexblöcke (auch große Dateien und Dateien mit
Ressourcenzweig) und hakt jeden benutzten Block ab. Danach vergleicht es das mit der
Belegungstabelle und zeigt:

- **Geprüft:** Anzahl der Ordner und Dateien
- **Verlorene Blöcke:** als belegt markiert, aber von keiner Datei benutzt (Platz geht verloren)
- **Doppelt benutzte Blöcke:** zwei Dateien teilen sich einen Block (eine davon ist beschädigt)
- **Benutzt, aber als frei markiert:** gefährlich – der Block kann beim nächsten Schreiben
  überschrieben werden
- **Einträge mit falscher Blockzahl:** der Ordnereintrag stimmt nicht mit der Datei überein
- **Ungültige Blockzeiger:** Verweise hinter das Ende des Laufwerks oder unlesbare Blöcke

Zeilen mit Fehlern sind rot. Esc oder ein Klick bricht ab.

**Reparieren (R):** Nach einer Prüfung mit Fehlern behebt die Taste R, was sich gefahrlos beheben
lässt, und prüft gleich noch einmal. Benutzte, aber als frei markierte Blöcke werden immer als
belegt eingetragen. Verlorene Blöcke werden freigegeben und falsche Blockzahlen eingetragen, aber
nur, wenn der Datenträger sonst heil ist (keine doppelt benutzten Blöcke, keine ungültigen Zeiger,
nichts Unbekanntes wie ein Pascal-Bereich) – sonst könnten Blöcke ungelesener Teile verloren gehen.
Seit 2.2.5 gilt das auch für den Reparaturdurchgang selbst: Ist dabei ein Block nicht lesbar,
wird nichts freigegeben, und eine Datei, deren Blöcke nicht alle lesbar waren, behält ihre
Blockzahl. Ein Ordner, der auf sich selbst verweist, erscheint als doppelt benutzter Block und
lässt die Reparatur nicht mehr endlos laufen.
Teilen sich zwei Dateien einen Block, bekommt eine davon eine eigene Kopie (der Inhalt ist dann
bei beiden gleich; welche Datei vorher recht hatte, kann ScanDisk nicht wissen). Ungültige Zeiger
bleiben. Danach neu starten. Schreibgeschützte Datenträger meldet ScanDisk.

**Defragmentieren:** prüft zuerst; nur ohne Fehler geht es weiter. Jede zerstückelte Datei (auch mit
Ressourcenzweig) wird in einen zusammenhängenden freien Bereich kopiert, erst
danach zeigt der Ordnereintrag auf die neue Stelle, dann werden die alten Blöcke frei. Fällt dabei der
Strom aus, ist die Datei heil; höchstens bleiben verlorene Blöcke, die ScanDisk mit R freigibt. Danach rücken Dateien, für die weiter vorn Platz ist,
nach vorn (bis zu vier Durchgänge). **Seit 2.2.2** schiebt er die Platte danach zusammen: jede Lücke
wird von vorn her mit der größten passenden Datei gefüllt, die weiter hinten liegt; passt keine, rückt die
Datei hinter der Lücke nach hinten und die Lücke wächst. Am Ende liegen die Dateien vorn und der freie
Platz hinten am Stück; nur vor Ordnern, die nicht verschoben werden, können kleine Lücken bleiben.
Der Balken zeigt bis 50 % die Prüfung, bis 75 % das Zusammenlegen und dann, wie weit vorn die Platte
schon lückenlos ist. Esc bricht zwischen zwei Dateien ab. Danach neu starten.

**Sicherungsfrage (seit 2.1.84):** Vor R und vor dem Defragmentieren fragt GS/OS95, ob das Laufwerk
erst gesichert werden soll. J öffnet „Laufwerk sichern“, N macht ohne Sicherung weiter, jede andere
Taste bricht ab. Pro geöffnetem Fenster wird nur einmal gefragt.

![Editor](screenshots/notepad.png) ![Datum/Uhrzeit](screenshots/calendar.png) ![Solitär](screenshots/solitaire.png) ![Rechner](screenshots/calculator.png) ![CD-Wiedergabe](screenshots/cdplayer.png)

---

## 11. Programme anderer Hersteller

Die Systemerweiterung **GSOS95.INIT** (in `*:System:System.Setup`) gibt auch anderen GS/OS-Programmen
den Win95-Stil:

- **Titelleisten:** Titel links, Maximieren- und X-Knopf rechts, inaktive Fenster grau.
- **Öffnen- und Sichern-Dialoge** im Explorer-Stil: „Suchen in“, „Eine Ebene höher“, „Neuer Ordner“.
  Mit gedrückter Wahltaste erscheint Apples Originaldialog.
- **Knöpfe und Ankreuzfelder** im Win95-Stil.

Abschalten: die Datei aus System.Setup entfernen und neu starten.

**Schreibtischzubehör** (Start > Zubehör) öffnet sich in Fenstern mit Win95-Titelleiste. Tasten gehen
an das zuletzt angeklickte Zubehör, Esc schließt es.

**Zum GS/OS-Modus:** Beenden > F wechselt zu Apples Finder.

---

## 12. Tastenkürzel

| Wo | Taste | Wirkung |
|---|---|---|
| überall | Tab | Startmenü |
| | Apfel-Tab | nächstes Fenster |
| | Esc | Fenster, Menü oder Dialog schließen |
| | Wahl-Apfel-C / Strg-Apfel-C | Bluescreen (Boss-Taste) |
| Explorer | Return / Apfel-Pfeil runter | öffnen |
| | Delete / Apfel-Pfeil hoch | eine Ebene höher |
| | Strg-N / E / D / P | neuer Ordner / umbenennen / löschen / Eigenschaften |
| | Strg-X / C / V / A | ausschneiden / kopieren / einfügen / alles |
| | Strg-R / Strg-L | aktualisieren / auswerfen |
| | Strg-Z | Umbenennen/Verschieben rückgängig (auch Papierkorb; nicht Kopieren und Löschen) |
| | Ansicht > Zwei Fenster | zwei Explorer-Fenster untereinander (obere/untere Bildschirmhälfte), zum Kopieren per Ziehen (2.1.86) |
| Textfelder | Wahl-Pfeil | wortweise |
| | Apfel-Pfeil, Strg-A / Strg-E | Anfang / Ende |
| Editor | Apfel-S / Apfel-N / Esc | speichern / neu / schließen |
| | Apfel-Pfeil, Wahl-Pfeil, Strg-D | Zeile/Seite, Wort, rechts löschen |
| | Shift-Pfeile, Apfel-A | markieren |
| | Apfel-C / X / V / Z | kopieren / ausschneiden / einfügen / rückgängig |
| | Apfel-F / G / R / P | suchen / weitersuchen / ersetzen / drucken |
| | Apfel-E / Apfel-M | E-Mail-Vorlage / senden |
| FreeCell | N / R / U | neues Spiel / von vorn / rückgängig |
| Hearts | N / Esc | neues Spiel / schließen |
| Flipper | Leertaste / Y, Wahl / -, Apfel / Esc / N | Abzug / links / rechts / Pause / neues Spiel |
| Spider | Leertaste oder D / 1, 2, 4 / U / N | austeilen / Farben / rückgängig / neues Spiel |
| Abfahrt | Pfeile / Leertaste / Esc / N | lenken / los / Pause / neues Spiel |
| Browser | Strg-R / D / B / S / P | neu laden / merken / Lesezeichen / speichern / Bild nach Paint |
| | Pfeil links | zurück |
| Terminal | Apfel-F | Farbe/Grau |
| | Apfel-D / Apfel-U / Apfel-Z | empfangen / senden (XMODEM) / senden (ZMODEM) |
| | Apfel-Esc, Strg-] | Verbindung beenden |

Die vollständige Liste zeigt Start > Hilfe.

![Hilfe](screenshots/help.png)

---

## 13. Dateien von GS/OS95

| Datei | Inhalt |
|---|---|
| `*:System:GSOS95` | das Programm |
| `*:System:Start.GS.OS`, `*:System:Boot95`, `*:System:GSOS95.SPL` | Startbild und Ladebalken |
| `*:System:System.Setup:GSOS95.INIT` | Win95-Stil für alle Programme |
| `*:System:GSOS95.PREFS` | Einstellungen, Fenster, Verknüpfungen |
| `*:System:GSOS95.NET` | Netzwerk, Telefonbuch, Startseite |
| `*:System:GSOS95.LZ` | Lesezeichen und Verlauf |
| `*:System:GSOS95.BIN` | Herkunft der Dateien im Papierkorb |
| `*:System:GSOS95.MAIL` | E-Mail- und News-Konto (legt `about:email` an) |
| `*:Downloads` | heruntergeladene Dateien |

---

## 14. Bekannte Grenzen und Tipps

- **Browser:** nur kleines JavaScript im Stil der 90er (kein `<script src>`, vom DOM nur Formulare und Bilder, bis vier Zeitgeber), CSS nur für Fett, Zentrieren und Textfarbe, JPEG/PNG nur über wsrv.nl. Seiten für alte Rechner
  (FrogFind, 68k.news, wiby.me) funktionieren am besten.
- **https** braucht eine CoGS oder FujiNet, sonst einen Proxy. **SSH** gibt es nur mit der FujiNet.
- **FTP** geht nicht mit dem WLAN-Modem; Hochladen nicht mit der FujiNet. Der **Webserver** braucht die Uthernet II oder Marinetti.
- **E-Mail/News:** Passwörter stehen im Klartext in `*:System:GSOS95.MAIL` und gehen ohne CoGS
  unverschlüsselt übers Netz.
- **ScanDisk** behebt keine ungültigen Zeiger; **Defragmentieren** verschiebt keine Ordner.
- **HDMI**: der Modus 320 × 240 der Karte wird nicht genutzt (Bilder und Anzeige sind 320 × 200).
- **Andere Programme:** Optionsfelder, Rollbalken und Menüs behalten Apples Aussehen.
- **5,25"-Laufwerke** werden erst beim Öffnen gelesen; ein leeres Laufwerk braucht etwa 20 Sekunden.
- **Speicher:** Browser und Paint holen sich bei Bedarf zusätzlichen Speicher (der Browser eine ganze
  64-KB-Bank). Mehr RAM im IIgs schadet also nicht.
- **Ohne Erweiterungen starten:** Shift beim Start gedrückt halten.

**Lizenz:** GS/OS95 ist freie Software unter der GNU General Public License Version 3 (Datei `LICENSE`
im Repository). Ausgenommen sind die Apple-Dateien auf dem Image (GS/OS, ProDOS, Treiber).

Viel Spaß mit GS/OS95!
