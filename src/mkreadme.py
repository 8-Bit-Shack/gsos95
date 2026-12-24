# 2.4.5: Liesmich-Dateien fuer das Image (Version aus BUILD), Mac Roman, CR
import sys
import os
B = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'BUILD')).read().strip()
DE = """GS/OS95 - Version %s

Eine Oberfläche im Stil von 1995
für GS/OS auf dem Apple IIgs.

Erfinder und Autor:
  Marc A. Golombeck

Copyright (c) Marc A. Golombeck
und Mitwirkende. GS/OS95 ist freie
Software unter der GNU General
Public License, Version 3 oder
neuer. Es gibt KEINE Gewährleistung.
Der volle Text steht in der Datei
LICENSE des Projekts.

Mitwirkende:
- Daniel: Startbild
- Rob Perissi: CoGS-Karte, CoGS-
  Portierung, Korrekturen auf echter
  Hardware
- luma.core: 8x8-PC-Schrift
  (MIT-Lizenz)
Dank an die Autoren von GSSquared,
Marinetti, FujiNet und CoGS und an
die Apple-II-Gemeinde.

Apple, Apple IIgs und GS/OS sind
Marken von Apple Inc. GS/OS95 ist
kein Produkt von Apple oder
Microsoft und mit keinem der beiden
verbunden.

Bedienung:
- Symbole zweimal anklicken zum
  Öffnen
- Tab = Startmenü, Pfeile + Return,
  Esc = zu
- Datei/Bearbeiten: Ordner, Löschen,
  Kopieren
- Ziehen und Ablegen: Dateien auf
  Ordner, Laufwerke, Papierkorb,
  Programmfenster, Schreibtisch
- Sprache: Start > Einstellungen
- Hilfe: Start > Hilfe
""" % B
EN = """GS/OS95 - Version %s

A 1995-style desktop for GS/OS
on the Apple IIgs.

Creator and author:
  Marc A. Golombeck

Copyright (c) Marc A. Golombeck and
contributors. GS/OS95 is free
software under the GNU General
Public License, version 3 or later.
There is NO warranty. The full text
is in the LICENSE file of the
project.

Contributors:
- Daniel: boot screen
- Rob Perissi: CoGS card, CoGS port,
  fixes found on real hardware
- luma.core: 8x8 PC font
  (MIT license)
Thanks to the authors of GSSquared,
Marinetti, FujiNet and CoGS and to
the Apple II community.

Apple, Apple IIgs and GS/OS are
trademarks of Apple Inc. GS/OS95 is
not a product of Apple or Microsoft
and is not affiliated with either.

How to use it:
- Double-click icons to open them
- Tab = Start menu, arrows + Return,
  Esc = close
- File/Edit menus: folders, delete,
  copy
- Drag and drop: files onto folders,
  drives, the Recycle Bin, program
  windows, the desktop
- Language: Start > Settings
- Help: Start > Help
""" % B
if __name__ == '__main__':
    for name, t in (('LIESMICH', DE), ('README', EN)):
        open(sys.argv[1] + '/' + name, 'wb').write(t.replace('\n', '\r').encode('mac_roman'))
