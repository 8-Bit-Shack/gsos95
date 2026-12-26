; ================================================================
; GS/OS95: vierzehnte Codebank (XCODE13, Segment 14 "CODE13"), 2.4.12
; Programme, fuer die in X12 kein Platz mehr war: Sokoban, Galgenmaennchen,
; Aufgaben, Klavier, Uhr (Fensterarten 84..88, ui13.inc) und was danach kommt.
; Hilfsroutinen uD_/yD_ (x13h.inc, aus x12h.inc erzeugt: tools/mkx13h.py).
; Wie X5..X12: Datenbank = Hauptbank, eigene Variablen mit LDAL/STAL.
; ================================================================
        .segment "XCODE13"
FARMODE .set 13

; Probe fuer Tests: A + 3 (zeigt, dass Bank X13 geladen und erreichbar ist)
xf_x13_ping:
        inc a
        inc a
        inc a
        rtl

        .include "ui13.inc"
        .include "x13h.inc"
        .include "x13str.inc"

FARMODE .set 0
        .segment "CODE"
