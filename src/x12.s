; ================================================================
; GS/OS95: dreizehnte Codebank (XCODE12, Segment 13 "CODE12"), 2.4.4
; Oberflaeche: Symbole im Startmenue und in den Titelleisten, Papierkorb-Bild,
; Symbolleiste des Explorers, Sprechblasen, Taskleiste ausblenden (ui12.inc).
; Hilfsroutinen uC_/yC_ (x12h.inc). Wie X5..X11: Datenbank = Hauptbank,
; eigene Variablen mit LDAL/STAL.
; ================================================================
        .segment "XCODE12"
FARMODE .set 12

; Probe fuer Tests: A + 2 (zeigt, dass Bank X12 geladen und erreichbar ist)
xf_x12_ping:
        inc a
        inc a
        rtl

        .include "ui12.inc"
        .include "x12h.inc"
        .include "x12str.inc"

FARMODE .set 0
        .segment "CODE"
