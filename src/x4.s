; ================================================================
; GS/OS95: fuenfte Codebank (XCODE4, Segment 5 "CODE4")
; Platz fuer groessere Programme. Aufrufe von aussen mit JSLF xf_...,
; Hauptbank-Routinen mit CALL (Sprungstellen tp_ in tramp.s).
; Enthaelt: MS-DOS-Eingabeaufforderung (dos.inc), SSH ueber FujiNet (ssh.inc),
;           Bildschirmschoner Linienspiel (ssv.inc), Paint (paint.inc),
;           Bluescreen Wahl-Apfel-C (bsod.inc)
; ================================================================
        .segment "XCODE4"
FARMODE .set 4

; ---------- kleine Helfer dieser Bank ----------
x4_put: pha                     ; Zeichen A ins Vollbild-Terminal
        lda PNCAP               ; CoGS-Fenster, Seite Tools: der Text eines Befehls geht dorthin
        bne @pn
        pla
        JSLF xf_vt_put
        rts
@pn:    pla
        JSLF xf_pn_out
        rts
x4_cur: JSLF xf_vt_cur          ; Cursor an (A=1) / aus (A=0)
        rts
x4_nl:  lda #13
        jsr x4_put
        lda #10
        jmp x4_put
x4_kb:  sta LP2                 ; LP2 = A in dieser Bank
        phk
        phk
        pla
        and #$00FF
        sta LP2+2
        rts

; Fensterarten 27 (Datum/Uhrzeit), 28 (Editor), ab 29 in der Bank X5
xf_x4_draw:
        lda WIN
        cmp #29
        bcc @x4
        JSLF xf_x5_draw
        rtl
@x4:    cmp #28
        beq @e
        jsr xf_cal_draw
        rtl
@e:     jsr xf_ed_draw
        rtl
xf_x4_click:
        lda WIN
        cmp #29
        bcc @x4
        JSLF xf_x5_click
        rtl
@x4:    cmp #28
        beq @e
        jmp xf_cal_click
@e:     jmp xf_ed_click
xf_x4_key:
        lda WIN
        cmp #29
        bcc @x4
        JSLF xf_x5_key
        rtl
@x4:    cmp #28
        beq @e
        jmp xf_cal_key
@e:     jmp xf_ed_key

        .include "dos.inc"
        .include "ssh.inc"
        .include "ssv.inc"
        .include "ssmz.inc"
        .include "ssfw.inc"             ; 2.1.89: Fliegende Fenster
        .include "paint.inc"
        .include "bsod.inc"
        .include "lz.inc"
        .include "ftp.inc"
        .include "cal.inc"
        .include "ed.inc"
        .include "x4web.inc"
        .include "x4irc.inc"
        .include "x4nl.inc"
        .include "x4tab.inc"
        .include "deskpat.s"
        .include "run.inc"
        .include "cwrun.inc"

FARMODE .set 0
        .segment "CODE"
