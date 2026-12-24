; ================================================================
; GS/OS95: zwoelfte Codebank (XCODE11, Segment 12 "CODE11")
; Die CoGS-Karte (Rob Perissi): Netzwerkbefehle der MS-DOS-Eingabe-
; aufforderung, Systemsteuerung > CoGS, CoGS Web im Internet-Fenster.
; Hilfsroutinen uB_/yB_ (x11h.inc).
; Wie X5..X10: Datenbank = Hauptbank, eigene Variablen mit LDAL/STAL.
; ================================================================
        .segment "XCODE11"
FARMODE .set 11

x11_bank:
        phk
        phk
        pla
        and #$00FF
        rts

; Probe fuer Tests: A + 1 (zeigt, dass Bank X11 geladen und erreichbar ist)
xf_x11_ping:
        inc a
        rtl

        .include "cogsdrv.inc"          ; der Treiber der Karte (Rahmen, Sockets)
        .include "doscogs.inc"          ; Netzwerkbefehle der Karte in der MS-DOS-Eingabeaufforderung
        .include "cogspanel.inc"        ; Systemsteuerung > CoGS (Fensterart 68)
        .include "cwwin.inc"            ; Internet-Fenster: Seiten von der Engine der Karte (CoGS Web)
        .include "must.inc"             ; 2.3.0: Musik - grosse Samples streamen
        .include "look.inc"             ; 2.4.0: Aussehen (Titelverlauf, Animation, Tooltips)
        .include "x11h.inc"
        .include "x11str.inc"

FARMODE .set 0
        .segment "CODE"
