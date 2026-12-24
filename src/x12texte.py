# Texte der Bank X12 (x12str.inc): (Name, Deutsch, Englisch)
T = [
 ('x12_ok', 'OK', 'OK'),
 ('bl_mu', 'Musik: ', 'Music: '),
 ('vl_t', 'Lautstärke', 'Volume'),
 ('bl_n1', 'Netzwerk verbunden', 'Network connected'),
 ('bl_n0', 'Netzwerk getrennt', 'Network disconnected'),
 ('pl_t', 'Liste ', 'List '),
 ('bl_pa', 'Wiedergabeliste: ', 'Playlist: '),
 ('bl_pf', 'Die Liste ist voll (16 Stücke)', 'The list is full (16 pieces)'),
 ('kx_1', 'Symbole aufräumen', 'Tidy up icons'), ('kx_2', 'Datum und Uhrzeit...', 'Date and time...'),
 ('kx_3', 'Designs...', 'Themes...'), ('kx_4', 'Liesmich', 'Readme'), ('kx_5', 'Fenster stapeln', 'Cascade windows'),
 ('sk_lgx', 'nicht vorhanden', 'not on disk'),
 ('dz_r1', 'DOS 3.3: ', 'DOS 3.3: '), ('dz_r1b', ' Dateien, ', ' files, '), ('dz_r1c', ' Blöcke neu. Diskette neu einlegen!', ' blocks new. Reinsert the disk!'),
 ('dz_r2', 'DOS 3.3: schon alles am Stück.', 'DOS 3.3: already contiguous.'),
 ('dz_r3', 'DOS 3.3: Katalog fehlerhaft - nichts geändert.', 'DOS 3.3: catalog damaged - nothing changed.'),
 ('dz_r4', 'Zu wenig Speicher (ca. 320 KB nötig).', 'Not enough memory (about 320 KB needed).'),
 ('dz_r5', 'Schreibfehler! Diskette kann beschädigt sein.', 'Write error! The disk may be damaged.'),
 ('dz_r6', 'Lesefehler - nichts geändert.', 'Read error - nothing changed.'),
 ('dz_r7', 'Abgebrochen - nichts geändert.', 'Cancelled - nothing changed.'),

 ('sj_m0', 'Stoppuhr   (M = Kurzzeitwecker)', 'Stopwatch   (M = timer)'), ('sj_m1', 'Wecker: ', 'Timer: '), ('sj_m1b', ' Min.  (+ / -)', ' min  (+ / -)'),
 ('sj_b0', 'Start', 'Start'), ('sj_b0s', 'Stopp', 'Stop'), ('sj_b1', 'Null', 'Reset'), ('sj_b2', 'Art', 'Mode'), ('sj_end', 'Die Zeit ist abgelaufen', 'Time is up'),
 ('sn_p', 'Punkte: ', 'Score: '), ('sn_s0', 'Leertaste: los', 'Space: start'), ('sn_s1', '', ''), ('sn_s2', 'Pause', 'Paused'), ('sn_s3', 'Aus! Leertaste: neu', 'Game over! Space: new'),
 ('hx_dv', 'Laufwerk ', 'Device '), ('hx_bl', ', Block ', ', block '), ('hx_no', 'Datei hierher ziehen - oder D: Laufwerke', 'Drag a file here - or D: devices'),
 ('hx_er', '  Fehler $', '  Error $'), ('hx_ft', 'Pfeile: Seite/Block  A/E: Anfang/Ende  D: Laufwerk  F: Datei', 'Arrows: page/block  A/E: start/end  D: device  F: file'),

 ('dc_src', 'Quelle: ', 'Source: '), ('dc_dst', 'Ziel:   ', 'Target: '), ('dc_bk', ' Blöcke)', ' blocks)'), ('dc_none', 'Kein Diskettenlaufwerk mit Diskette gefunden.', 'No floppy drive with a disk found.'),
 ('dc_hint', 'Pfeile links/rechts: Quelle, hoch/runter: Ziel, Return', 'Arrows left/right: source, up/down: target, Return'),
 ('dc_s0', '', ''), ('dc_s1', 'Das Ziel wird ganz überschrieben. Sicher? J / N', 'The target will be overwritten. Sure? Y / N'),
 ('dc_s2', 'Lese die Quelle ...  (Esc bricht ab)', 'Reading the source ...  (Esc cancels)'), ('dc_s3', 'Schreibe auf das Ziel ...', 'Writing to the target ...'),
 ('dc_s4', 'Bitte ZIEL-Diskette einlegen, dann eine Taste.', 'Insert the TARGET disk, then press a key.'),
 ('dc_s5', 'Bitte QUELL-Diskette einlegen, dann eine Taste.', 'Insert the SOURCE disk, then press a key.'),
 ('dc_s6', 'Fertig. Ziel einmal auswerfen und neu einlegen.', 'Done. Eject and reinsert the target once.'),
 ('dc_s7', 'Fehler $', 'Error $'), ('dc_s8', 'Abgebrochen. Das Ziel ist unvollständig!', 'Cancelled. The target is incomplete!'),
 ('kx_6', 'Fensterschatten', 'Window shadows'), ('kx_7', 'Zeiger wechseln', 'Change pointer'), ('kx_8', 'Schreibtisch-Minis', 'Desktop minis'),
 ('mn_d1', 'So', 'Sun'), ('mn_d2', 'Mo', 'Mon'), ('mn_d3', 'Di', 'Tue'), ('mn_d4', 'Mi', 'Wed'), ('mn_d5', 'Do', 'Thu'), ('mn_d6', 'Fr', 'Fri'), ('mn_d7', 'Sa', 'Sat'),
 ('mn_fr', 'frei: ', 'free: '), ('mn_mu', 'Musik läuft', 'Music playing'), ('mn_nm', 'keine Musik', 'no music'),

 ('ci_no', 'Keine CoGS-Karte gefunden.', 'No CoGS card found.'), ('ci_fw', 'Firmware ', 'Firmware '), ('ci_pr', ', Protokoll ', ', protocol '),
 ('ci_te', 'Temperatur ', 'Temperature '), ('ci_gc', ' Grad C', ' deg C'), ('ci_vo', '   Spannung ', '   Supply '),
 ('ci_up', 'Laufzeit: ', 'Uptime: '), ('ci_dy', ' Tage ', ' days '), ('ci_ck', 'Takt ', 'Clock '), ('ci_mh', ' MHz   Neustart: ', ' MHz   last reset: '),
 ('ci_r0', 'normal', 'normal'), ('ci_r1', 'Wachhund', 'watchdog'), ('ci_sn', 'Seriennummer ', 'Serial '),
 ('ci_tl', 'Letzte TLS-Verbindung: ', 'Last TLS session: '), ('ci_v1', ', geprüft', ', verified'), ('ci_v0', ', NICHT geprüft', ', NOT verified'),
 ('ci_old', 'Diese Firmware liefert keine weiteren Angaben.', 'This firmware reports nothing more.'), ('ci_ht', 'R: neu abfragen   Esc: schließen', 'R: refresh   Esc: close'),
 ('tt_tn', 'Nächster', 'Next'), ('tt_tp', 'Punkte', 'Score'), ('tt_tl', 'Reihen', 'Lines'), ('tt_tv', 'Stufe', 'Level'),
 ('tt_s0', 'Leertaste', 'Space'), ('tt_s2', 'Pause', 'Paused'), ('tt_s3', 'Aus!', 'Game over'),
 ('vd_msg', 'Zwei Datenträger heißen gleich - nur der erste wird angezeigt', 'Two volumes share a name - only the first is shown'),
 ('cp_t', 'CPU ', 'CPU '), ('cp_p', ' %', ' %'),
 ('dx_rb1', 'Der Datenträger wurde neu geordnet.', 'The volume has been rearranged.'),
 ('dx_rb2', 'GS/OS muss jetzt neu starten, sonst liest es', 'GS/OS has to restart now, or it would read'),
 ('dx_rb3', 'Ordner an der alten Stelle.  Taste: Neustart', 'folders at their old place.  Key: restart'),
 ('dx_q2', 'S = schnell, A = ausführlich (dauert Stunden)', 'Q = quick, T = thorough (takes hours)'),
 ('bl_ej', 'Dieses Laufwerk lässt sich nicht auswerfen', 'This drive cannot be ejected'),
 ('sx_sel', 'markiert: ', 'selected: '), ('sx_kb', ' KB', ' KB'), ('sx_by', ' Bytes', ' bytes'),
]

# 2.4.6: Liesmich-Fenster (Art 70): Zeilen aus mkreadme.py, Tabelle in rdtab.inc
import importlib.util as _iu
_sp = _iu.spec_from_file_location('mkreadme_', 'mkreadme.py'); _m = _iu.module_from_spec(_sp); _m.__name__ = 'mkreadme_'; _sp.loader.exec_module(_m)
_de = _m.DE.rstrip('\n').split('\n'); _en = _m.EN.rstrip('\n').split('\n')
_n = max(len(_de), len(_en)); _de += [''] * (_n - len(_de)); _en += [''] * (_n - len(_en))
for _i in range(_n):
    T.append(('rd_%d' % _i, _de[_i] or ' ', _en[_i] or ' '))
open('rdtab.inc', 'w').write('; erzeugt von x12texte.py - nicht von Hand aendern\nRD_N = %d\nrd_tab: .addr %s\nrd_tab_en: .addr %s\n' % (_n, ', '.join('rd_%d' % i for i in range(_n)), ', '.join('rd_%d_en' % i for i in range(_n))))
