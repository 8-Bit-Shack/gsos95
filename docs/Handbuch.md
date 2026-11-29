# GS/OS95 – Benutzerhandbuch

*Version 2.18 · Build 2.1.63 · Erstellt von Marc Golombeck · Lizenz: GPLv3*
*English version: [Manual.md](Manual.md)*

GS/OS95 ist eine Oberfläche im Stil von Windows 95 für den Apple IIgs. Sie ersetzt den Finder von GS/OS
und bringt Startmenü, Taskleiste, Explorer, Papierkorb, einen Webbrowser, ein Terminal und eine Reihe
kleiner Programme mit.

![Startbild](screenshots/boot.png)

> **Neu seit Build 2.1.47 (Auswahl)**
> - **2.1.63:** Start > Ausführen mit Eingabefeld, Fenster schließen per Doppelklick auf das linke Ende der
>   Titelleiste, „schnelle Maus“ wirkt sofort, Startbild ohne Streifen auf echter Hardware, Knöpfe in
>   Kontrollfeldern gehen wieder (Fehlerbehebungen von Rob Perissi)
> - **2.1.62:** [Webserver](#webserver) – der IIgs liefert Seiten aus `*:WEB` ins Netz
> - **2.1.61:** [JavaScript](#6-internet-browser) im Browser (`document.write`, `alert`, `onclick`, `onsubmit` …)
> - **2.1.60:** ShrinkIt-Archive per Doppelklick entpacken, Flipper mit Fallzielen und Extrakugel
> - **2.1.59:** Reiter, Textfarben und Datei-Hochladen im Browser, IRC-Namensliste, FTP über CoGS und Marinetti
> - **2.1.57–2.1.58:** Spider, Abfahrt, 3D-Labyrinth, Notizzettel, Termine & Wecker, wissenschaftlicher Rechner,
>   Bildbetrachter mit Diashow
> - **2.1.48–2.1.56:** FreeCell, Hearts, Flipper, Systemmonitor, ScanDisk, E-Mail, Newsgroups, IRC im mIRC-Stil,
>   MS-DOS `CURL`, `WIKI`, `WETTER` und mehr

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
- das Festplatten-Image `GSOS95_v2163_System.hdv` (32 MB, ProDOS) aus dem Ordner `image/`.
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
| Programme | Werkzeuge (Rechner, CD-Wiedergabe, MS-DOS, Paint, Editor), Internet (Internet, Terminal, Software-Archiv, Nachrichten, Wetter), Spiele (Minesweeper, Solitär), Arbeitsplatz und eigene Programme |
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

**Markieren:** Klick, Shift- oder Apfel-Klick für mehrere Objekte, Strg-A für alles.

**Bearbeiten**

| Aktion | So geht's |
|---|---|
| Kopieren / Ausschneiden / Einfügen | Strg-C / Strg-X / Strg-V, mit Fortschrittsanzeige und „Abbrechen“ |
| Ziehen und Ablegen | auf einen Ordner, ein anderes Fenster, ein Laufwerk oder den Papierkorb. Gleiches Laufwerk = verschieben, anderes = kopieren |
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

Bedienung auch mit Pfeiltasten, Return und Esc. Die Werte stehen im Battery-RAM bzw. in
`*:System:GSOS95.PREFS`.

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
- **JavaScript** (klein, wie in den 90ern): `document.write`, `alert`/`confirm`, `onclick`, `onsubmit`, `onload`, `javascript:`-Links, Formularfelder lesen und setzen. Siehe unten.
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
  `href="javascript:..."`. Maus-Überfahren (`onmouseover`) und Zeitgeber (`setTimeout`) gibt es nicht.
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
(nur mit der **Uthernet II**). **Starten** (oder S/Return) bringt die Karte ins Netz und lauscht auf
Port 80; das Fenster zeigt die Adresse, z. B. `http://192.168.1.40/`, die man in jeden Browser im
selben Netz eintippt.

- Die Seiten liegen im Ordner `*:WEB`. Fehlt er, legt der Server ihn beim ersten Start mit einer
  Beispielseite `INDEX.HTML` an, die man im Editor ändern kann.
- Ein Ordner zeigt seine `INDEX.HTML` (oder `INDEX.HTM`), sonst eine Liste der Dateien mit Größe.
- Dateitypen nach der Endung: `.html`/`.htm`, `.txt`, `.gif`, `.jpg`, `.png`, `.css`, `.js`;
  Textdateien ohne Endung gehen als Text, alles andere als Download.
- Das Fenster zählt die Abrufe und zeigt die letzten fünf (Methode, Pfad, Antwort). Der Server läuft
  weiter, wenn das Fenster zu ist; **Anhalten** beendet ihn.
- Grenzen: eine Verbindung zur selben Zeit, nur GET und HEAD, Pfade nur innerhalb von `*:WEB`. Während
  eine Datei verschickt wird, steht die Oberfläche kurz.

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
| `PING rechner` | misst den Verbindungsaufbau (TCP Port 80) |
| `NSLOOKUP rechner` | Namen auflösen |
| `IPCONFIG`, `WINIPCFG` | Netzwerkkarte, Adressen, DHCP, MAC |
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
| **Editor** | Textdateien bis 32000 Zeichen, Umbruch am Fensterrand, Umlaute. Pfeile, Apfel-Pfeile (Zeilenanfang/-ende, Seite), Wahl-Pfeile (Wort), Delete, Strg-D (rechts löschen), Klick setzt den Cursor. **Markieren:** Ziehen mit der Maus, Shift-Klick, Shift mit den Pfeiltasten, Apfel-A alles. **Ablage:** Apfel-C, Apfel-X, Apfel-V. **Suchen:** Apfel-F (groß/klein egal), Apfel-G weitersuchen, Apfel-R alle ersetzen. **Apfel-Z** macht Tippen oder Löschen rückgängig (nochmal: wiederherstellen). **Apfel-P** druckt auf `.PRINTER`. Apfel-E fügt eine E-Mail-Vorlage ein, Apfel-M sendet. Apfel-S speichert (neue Texte fragen nach dem Pfad), Apfel-N neu, Esc schließt (fragt bei Änderungen). Gespeichert wird mit CR als Zeilenende |
| **Datum/Uhrzeit** | Klick auf die Uhr: Monatskalender (heute blau), Zifferblatt, Datum ausgeschrieben. Pfeile blättern Monate, Pfeil hoch/runter Jahre, H springt zu heute, „Ändern…“ stellt die Uhr |
| **Rechner** | 16 Stellen. Ziffern, `+ - * /`, Return oder `=`, `%`. W Wurzel, Q Quadrat, R 1/x, ! Fakultät, P Pi, N Vorzeichen, Speichertasten. Esc löscht, zweimal Esc schließt. **Wissenschaftlich:** F schaltet die obere Tastenreihe auf sin, cos, tan (Grad), ln, log und x^y um; Tasten S, O, T, L, G, Y, dazu X für e hoch x |
| **Notizzettel** | Start > Programme > Werkzeuge > Notizzettel. Gelber Zettel oben rechts: tippen, Return für eine neue Zeile, Löschtaste. Esc speichert und schließt. Der Text bleibt in `*:SYSTEM:GSOS95.NOTIZ` (gespeichert bei Return, Esc und jede Minute) |
| **Termine & Wecker** | Start > Programme > Werkzeuge > Termine & Wecker. Eine Zeile je Termin: `TT.MM. Text` (Erinnerung am Tag) oder `TT.MM. HH:MM Text` (zu dieser Minute). Unten der Wecker: Strg-W an/aus, Pfeil hoch/runter ±5 Minuten, links/rechts ±1 Stunde. Zur Zeit erscheint ein gelbes Fenster „Erinnerung“ mit Piepton, auch wenn das Termin-Fenster zu ist. Gespeichert in `*:SYSTEM:GSOS95.TERMINE` und `GSOS95.WECKER` |
| **Bildbetrachter** | Doppelklick auf ein Bild ($C0/$C1) im Explorer. Pfeil rechts/runter oder Leertaste: nächstes Bild im Ordner, Pfeil links/hoch: voriges, D: Diashow (alle 5 Sekunden), B: in Paint bearbeiten, Esc oder Klick: zurück |
| **FreeCell** | Start > Programme > Spiele > FreeCell. Die Spielnummern 1–32000 verteilen genau wie unter Windows. Karte anklicken, dann das Ziel; Doppelklick legt in eine freie Zelle. Mehrere Karten wandern auf einmal, soweit Zellen und leere Spalten reichen; sichere Karten gehen von selbst auf die Ablagen. N neues Spiel, R von vorn, U rückgängig |
| **Hearts** | Start > Programme > Spiele > Hearts. Du gegen Westen, Norden und Osten, Regeln wie unter Windows: drei Karten weitergeben (links, rechts, gegenüber, keine), Kreuz 2 spielt aus, Farbe bedienen, Herz erst ausspielen, wenn Herz gefallen ist, im ersten Stich keine Punkte. Herz 1 Punkt, Pik-Dame 13; wer alle 26 holt, „schießt den Mond“ und die anderen bekommen 26. Bei 100 Punkten ist Schluss, Sieger hat die wenigsten. N neues Spiel |
| **Flipper** | Start > Programme > Spiele > Flipper. Ein Tisch mit Kuppel, Abschussrinne, drei Bumpern (100 Punkte), zwei Schleudern und drei Rollbahnen oben (je 500 Punkte; alle drei: 2000 Punkte Bonus und höherer Multiplikator bis x5). Links drei Fallziele (je 750 Punkte; alle drei: 5000 Punkte, sie stehen wieder auf; jedes zweite Mal eine Extrakugel). Außen neben den Rückleitungen liegt je ein Auslauf: Dort geht die Kugel verloren. Während des Spiels bleibt der Mauszeiger außerhalb des Tisches sichtbar; ein Klick hält das Spiel an und geht an das angeklickte Fenster (das X schließt den Flipper). Leertaste halten und loslassen = Abzug (je länger, desto kräftiger), Y oder Wahltaste = linker Flipper, - oder Apfeltaste = rechter Flipper, Esc = Pause, N = neues Spiel. Drei Kugeln, der Rekord bleibt bis zum Ausschalten. |
| **Spider-Solitär** | Start > Programme > Spiele > Spider-Solitär. 104 Karten in zehn Spalten; absteigende Folgen einer Farbe ziehen als Ganzes, jede Karte darf auf eine um eins höhere. Eine fertige Folge König bis As geht von selbst weg, nach acht ist das Spiel gewonnen. Karte anklicken (die Folge ab dort), dann die Zielspalte. „Austeilen“ unten rechts oder Leertaste legt auf jede Spalte eine Karte (keine Spalte darf leer sein). 1, 2 oder 4 wählt die Zahl der Farben, U nimmt den letzten Zug zurück, N startet neu. |
| **Abfahrt** | Start > Programme > Spiele > Abfahrt. Ein Skispiel: Pfeil links/rechts lenkt in fünf Stufen, Pfeil runter fährt gerade (am schnellsten). Bäumen und Steinen ausweichen, Stürze kosten Zeit. Ab 2000 m kommt der Yeti – wer gerade fährt, entkommt ihm. Leertaste oder Klick startet, Esc hält an, N neues Spiel. |
| **Solitär** | Klondike wie unter Windows. Karten ziehen, Doppelklick legt ab, Klick auf den Talon zieht. N neues Spiel, U rückgängig, D eine/drei Karten, A alles ablegen |
| **Minesweeper** | 9 × 9 Felder, 10 Minen. Wahltaste-Klick setzt eine Fahne. Smiley = neues Spiel, die Bestzeit wird gemerkt |
| **CD-Wiedergabe** | Audio-CDs in SCSI-CD-Laufwerken (AppleCD SC/150/300/600 und SCSI-2-Laufwerke). Leertaste Wiedergabe/Pause, Pfeile Titel, S Stopp, E Auswerfen, L nächstes Laufwerk, I Titelnamen aus dem Internet (CDDB). Eine neu eingelegte CD spielt von selbst |
| **Nachrichten** | RSS-/Atom-Feeds als Seite (`about:rss`) |
| **Software-Archiv** | Asimov-Archiv durchsuchen und herunterladen (`about:archiv`) |
| **Wetter** | Vorhersage für einen Ort (`about:wetter`) |
| **Systemmonitor** | Start > Programme > Werkzeuge. Prozessor und Takt, Speicher (gesamt, frei, größter Block), Versionen, Uhr, Belegung jeder Speicherbank und die Karten in den Steckplätzen. Hier sitzt auch der Schalter „Zufällige Abstürze simulieren“. R misst neu, C zeigt den Absturz-Dialog sofort |
| **Laufwerke** | Eigenschaften jedes Laufwerks: Dateisystem, belegt, frei, Kapazität und eine Torte in 3D wie bei Windows 95. Pfeil links/rechts wechselt das Laufwerk. Knöpfe für ScanDisk und Defragmentieren |
| **ScanDisk** | liest die echte ProDOS-Belegungstabelle (nur lesen), zeigt sie als Raster und prüft Bereich für Bereich; am Ende vergleicht es die freien Blöcke mit GS/OS |
| **Defragmentierung** | zeigt dasselbe Raster und lässt die Bereiche nach vorn wandern wie unter Windows 95 – nur als Vorführung, auf dem Datenträger wird nichts verschoben |
| **Simulierte Abstürze** | Standard aus. Eingeschaltet erscheint etwa einmal in der halben Stunde „Programm reagiert nicht“ für das vordere Fenster („Beenden“ schließt einfache Fenster, Editor und Paint nie), selten auch der Bluescreen. Nur zum Spaß |

![FreeCell](screenshots/freecell.png) ![Hearts](screenshots/hearts.png) ![Flipper](screenshots/pinball.png) ![Systemmonitor](screenshots/sysmon.png) ![Laufwerke](screenshots/drives.png) ![ScanDisk](screenshots/scandisk.png) ![Defragmentierung](screenshots/defrag.png) ![Absturz](screenshots/crash.png)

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

- **Browser:** nur kleines JavaScript im Stil der 90er (kein `onmouseover`, keine Zeitgeber, kein `<script src>`), CSS nur für Fett, Zentrieren und Textfarbe, JPEG/PNG nur über wsrv.nl. Seiten für alte Rechner
  (FrogFind, 68k.news, wiby.me) funktionieren am besten.
- **https** braucht eine CoGS oder FujiNet, sonst einen Proxy. **SSH** gibt es nur mit der FujiNet.
- **FTP** geht nicht mit dem WLAN-Modem; Hochladen nicht mit der FujiNet. Der **Webserver** braucht die Uthernet II.
- **E-Mail/News:** Passwörter stehen im Klartext in `*:System:GSOS95.MAIL` und gehen ohne CoGS
  unverschlüsselt übers Netz.
- **ScanDisk und Defragmentierung** schauen nur; sie reparieren und verschieben nichts.
- **Andere Programme:** Optionsfelder, Rollbalken und Menüs behalten Apples Aussehen.
- **5,25"-Laufwerke** werden erst beim Öffnen gelesen; ein leeres Laufwerk braucht etwa 20 Sekunden.
- **Speicher:** Browser und Paint holen sich bei Bedarf zusätzlichen Speicher (der Browser eine ganze
  64-KB-Bank). Mehr RAM im IIgs schadet also nicht.
- **Ohne Erweiterungen starten:** Shift beim Start gedrückt halten.

**Lizenz:** GS/OS95 ist freie Software unter der GNU General Public License Version 3 (Datei `LICENSE`
im Repository). Ausgenommen sind die Apple-Dateien auf dem Image (GS/OS, ProDOS, Treiber).

Viel Spaß mit GS/OS95!
