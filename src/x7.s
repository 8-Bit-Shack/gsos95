; ================================================================
; GS/OS95: achte Codebank (XCODE7, Segment 8 "CODE7")
; Enthaelt: JavaScript (js*.inc) und die Browser-Extras (bro.inc).
; Wie X5/X6: Datenbank = Hauptbank, eigene Variablen mit LDAL/STAL ...
; Texthelfer t7_* wie t6_* in x6.s (Puffer T7 dort, ueber lange Adressen).
; ================================================================
        .segment "XCODE7"
FARMODE .set 7

x7_kb:  sta LP2                 ; LP2 = A in dieser Bank
        phk
        phk
        pla
        and #$00FF
        sta LP2+2
        rts

; ---------- Textpuffer (T7 in Bank X6) ----------
t7_clr: lda #0
        sep #$20
        STAL T7
        rep #$20
        rts
t7_ch:  phx
        and #$00FF
        pha
        LDAL T7
        and #$00FF
        cmp #96
        bcs @x
        inc a
        sep #$20
        STAL T7
        rep #$20
        tax
        pla
        sep #$20
        STALX T7
        rep #$20
        plx
        rts
@x:     pla
        plx
        rts
t7_s:   phx
        phy
        jsr x7_kb
        lda [LP2]
        and #$00FF
        STAL X7SN
        ldy #1
@l:     tya
        dec a
        CMPL X7SN
        bcs @e
        lda [LP2],y
        jsr t7_ch
        iny
        bra @l
@e:     ply
        plx
        rts
t7_sl:  ldy LANG
        beq @d
        txa
@d:     jmp t7_s
t7_draw:
        lda #T7
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_s2
        rts
x7_fill:
        CALL setcolor
        CALL fillrect
        rts


        .include "js.inc"
        .include "js2.inc"
        .include "js3.inc"
        .include "js4.inc"
        .include "js5.inc"
        .include "js6.inc"
        .include "js7.inc"
        .include "bro.inc"
        .include "sdiag.inc"
        .include "shk.inc"
        .include "dimg.inc"
        .include "snd7.inc"
        .include "x7str.inc"
        .include "mainx.inc"
        .include "dm.inc"
        .include "rdsave.inc"
        .include "log.inc"
        .include "qs.inc"
        .include "fs.inc"

; ---------- Variablen dieser Bank ----------
X7SN:   .res 2
T7:     .res 100

FARMODE .set 0
        .segment "CODE"
