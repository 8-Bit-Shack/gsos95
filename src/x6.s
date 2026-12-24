; ================================================================
; GS/OS95: siebte Codebank (XCODE6, Segment 7 "CODE6")
; Enthaelt: Notizzettel (38) und weiteres Zubehoer.
; Wie X5: Datenbank = Hauptbank, eigene Variablen mit LDAL/STAL ...
; Fensterarten ab X6K0 kommen ueber x5.s (xf_x5_draw ...) hierher.
; ================================================================
        .segment "XCODE6"
FARMODE .set 6

X6K0 = 38                       ; erste Fensterart dieser Bank

x6_kb:  sta LP2                 ; LP2 = A in dieser Bank
        phk
        phk
        pla
        and #$00FF
        sta LP2+2
        rts

; ---------- Einspruenge ----------
xf_x6_draw:
        lda WIN
        sec
        sbc #X6K0
        asl
        tax
        jsr (x6_dtab,x)
        rtl
xf_x6_click:
        lda WIN
        sec
        sbc #X6K0
        asl
        tax
        jsr (x6_ctab,x)
        rtl
xf_x6_key:
        lda WIN
        sec
        sbc #X6K0
        asl
        tax
        jsr (x6_ktab,x)
        rtl
xf_x6_title:
        jsr t6_clr
        lda WIN
        sec
        sbc #X6K0
        asl
        tax
        jsr (x6_ttab,x)
        jsr t6_draw
        rtl
; jede Minute
xf_x6_tick:
        jsr nz_tick
        jsr tm_tick
        rtl

x6_dtab: .addr nz_draw, tm_draw, tq_draw, nlw_draw, sxw_draw, wsw_draw, chw_draw, nbw_draw, svw_draw, frw_draw, shw_draw, diw_draw, mpw_draw, dmw_draw
x6_ctab: .addr nz_click, tm_click, tq_click, nlw_click, sxw_click, wsw_click, chw_click, nbw_click, svw_click, frw_click, shw_click, diw_click, mpw_click, dmw_click
x6_ktab: .addr nz_key, tm_key, tq_key, nlw_key, sxw_key, wsw_key, chw_key, nbw_key, svw_key, frw_key, shw_key, diw_key, mpw_key, dmw_key
x6_ttab: .addr nz_title, tm_title, tq_title, nlw_title, sxw_title, wsw_title, chw_title, nbw_title, svw_title, frw_title, shw_title, diw_title, mpw_title, dmw_title

; ---------- Textpuffer T6 ----------
t6_clr: lda #0
        sep #$20
        STAL T6
        rep #$20
        rts
t6_ch:  phx
        and #$00FF
        pha
        LDAL T6
        and #$00FF
        cmp #96
        bcs @x
        inc a
        sep #$20
        STAL T6
        rep #$20
        tax
        pla
        sep #$20
        STALX T6
        rep #$20
        plx
        rts
@x:     pla
        plx
        rts
t6_s:   phx
        phy
        jsr x6_kb
        lda [LP2]
        and #$00FF
        STAL X6SN
        ldy #1
@l:     tya
        dec a
        CMPL X6SN
        bcs @e
        lda [LP2],y
        jsr t6_ch
        iny
        bra @l
@e:     ply
        plx
        rts
t6_sl:  ldy LANG
        beq @d
        txa
@d:     jmp t6_s
t6_num: pha
        txa
        STAL X6ND
        pla
        ldx #0
@d:     phx
        ldx #10
        CALL gdiv
        plx
        lda GMR
        pha
        inx
        lda GMC
        bne @d
@z:     txa
        CMPL X6ND
        bcs @o
        lda #0
        pha
        inx
        bra @z
@o:     pla
        clc
        adc #'0'
        jsr t6_ch
        dex
        bne @o
        rts
t6_draw:
        lda #T6
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_s2
        rts
x6_fill:
        CALL setcolor
        CALL fillrect
        rts

; ---------- Fenster ----------
x6_find:
        STAL X6FK
        lda #0
        STAL X6FI
@l:     LDAL X6FI
        cmp NWIN
        bcs @no
        CALL recaddr
        sta PB
        lda (PB)
        CMPL X6FK
        beq @y
        INCL X6FI
        bra @l
@y:     LDAL X6FI
        sec
        rts
@no:    clc
        rts
; Art A, Breite X, Hoehe Y; Lage: X6PX/X6PY ($FFFF = mittig)
x6_open:
        STAL X6FK
        txa
        STAL X6W
        tya
        STAL X6H
        LDAL X6FK
        jsr x6_find
        bcc @new
        pha
        CALL win_unmin
        pla
        CALL win_front
        CALL redraw_all
        clc
        rts
@new:   LDAL X6FK
        CALL win_open
        bcc @o
        lda #8
        CALL show_msg_nr
        CALL redraw_all
        sec
        rts
@o:     lda NWIN
        dec a
        CALL recaddr
        sta PB
        LDAL X6PX
        cmp #$FFFF
        bne @x
        lda #320
        sec
        SBCL X6W
        lsr
@x:     ldy #R_X
        sta (PB),y
        LDAL X6PY
        cmp #$FFFF
        bne @y
        lda #186
        sec
        SBCL X6H
        bpl @y0
        lda #0
@y0:    lsr
@y:     ldy #R_Y
        sta (PB),y
        LDAL X6W
        ldy #R_W
        sta (PB),y
        LDAL X6H
        ldy #R_H
        sta (PB),y
        lda NWIN
        dec a
        CALL win_load
        CALL redraw_all
        clc
        rts

; ---------- GS/OS: A = Nummer, X = Parameterblock in dieser Bank ----------
x6_gsos:
        STAL X6N
        phk
        phk
        pla
        and #$00FF
        pha
        phx
        LDAL X6N
        pha
        CALL bz_io              ; 2.2.7: Zugriff zaehlen (Sanduhr)
        jsl $E100B0
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        rts
; Datei X6FP (Pfad, Klasse-1-Zeichenkette) mit X6FB (Puffer), X6FL Bytes
; schreiben (anlegen, oeffnen, schreiben, Ende setzen, schliessen). C=1 Fehler
x6_fsave:
        lda #3                  ; Create (Fehler egal)
        STAL X6PB
        LDAL X6FP
        STAL X6PB+2
        jsr x6_bank4
        lda #$00C3
        STAL X6PB+6
        lda #$0004
        STAL X6PB+8
        lda #$2001
        ldx #X6PB
        jsr x6_gsos
        jsr x6_fopen
        bcc *+3
        rts
        lda #4                  ; Write
        STAL X6PB
        LDAL X6RF
        STAL X6PB+2
        LDAL X6FB
        STAL X6PB+4
        jsr x6_bank6
        LDAL X6FL
        STAL X6PB+8
        lda #0
        STAL X6PB+10
        lda #$2013
        ldx #X6PB
        jsr x6_gsos
        lda #3                  ; SetEOF
        STAL X6PB
        LDAL X6RF
        STAL X6PB+2
        lda #0
        STAL X6PB+4
        STAL X6PB+8
        LDAL X6FL
        STAL X6PB+6
        lda #$2018
        ldx #X6PB
        jsr x6_gsos
        jmp x6_fclose
; Datei X6FP nach X6FB lesen, hoechstens X6FL Bytes -> X6FL = gelesen. C=1 Fehler
x6_fload:
        jsr x6_fopen
        bcc *+3
        rts
        lda #4                  ; Read
        STAL X6PB
        LDAL X6RF
        STAL X6PB+2
        LDAL X6FB
        STAL X6PB+4
        jsr x6_bank6
        LDAL X6FL
        STAL X6PB+8
        lda #0
        STAL X6PB+10
        STAL X6PB+12
        lda #$2012
        ldx #X6PB
        jsr x6_gsos
        LDAL X6PB+12
        STAL X6FL
        jsr x6_fclose
        clc
        rts
x6_fopen:
        lda #2                  ; Open: +2 Ref, +4 Pfad
        STAL X6PB
        LDAL X6FP
        STAL X6PB+4
        jsr x6_bank6
        lda #$2010
        ldx #X6PB
        jsr x6_gsos
        bcs @r
        LDAL X6PB+2
        STAL X6RF
@r:     rts
x6_fclose:
        lda #1
        STAL X6PB
        LDAL X6RF
        STAL X6PB+2
        lda #$2014
        ldx #X6PB
        jsr x6_gsos
        clc
        rts
x6_bank4:
        phk
        phk
        pla
        and #$00FF
        STAL X6PB+4
        rts
x6_bank6:
        phk
        phk
        pla
        and #$00FF
        STAL X6PB+6
        rts

        .include "x6str.inc"
        .include "nz.inc"
        .include "tm.inc"
        .include "pv.inc"
        .include "x6up.inc"
        .include "nl.inc"
        .include "x3ext.inc"
        .include "sx.inc"
        .include "wsrv.inc"
        .include "chat.inc"
        .include "netz.inc"
        .include "sv.inc"
        .include "sc6.inc"              ; 2.1.90: Schach (Netz)
        .include "fr.inc"
        .include "acw.inc"              ; 2.2.2: Systemsteuerung > Beschleuniger
        .include "busy.inc"             ; 2.2.6: Sanduhr
; Fenster der Bank X7 (Komprimieren)
shw_draw:  JSLF xf_shw_draw
        rts
shw_click: JSLF xf_shw_click
        rts
shw_key:   JSLF xf_shw_key
        rts
shw_title: lda #sh_ttl
        ldx #sh_ttl_en
        jmp t6_sl
diw_draw:  JSLF xf_diw_draw
        rts
diw_click: JSLF xf_diw_click
        rts
diw_key:   JSLF xf_diw_key
        rts
diw_title: lda #di_ttl
        ldx #di_ttl_en
        jmp t6_sl
mpw_draw:  JSLF xf_mpw_draw
        rts
mpw_click: JSLF xf_mpw_click
        rts
mpw_key:   JSLF xf_mpw_key
        rts
mpw_title: lda #mp_ttl
        ldx #mp_ttl_en
        jmp t6_sl
dmw_draw:  JSLF xf_dmw_draw
        rts
dmw_click: JSLF xf_dmw_click
        rts
dmw_key:   JSLF xf_dmw_key
        rts
dmw_title: lda #dm_ttl
        ldx #dm_ttl_en
        jmp t6_sl
xf_x6open: jsr x6_open
        rtl

; ---------- Variablen dieser Bank ----------
X6N:    .res 2
X6SN:   .res 2
X6ND:   .res 2
X6FK:   .res 2
X6FI:   .res 2
X6W:    .res 2
X6H:    .res 2
X6PX:   .word $FFFF
X6PY:   .word $FFFF
X6FP:   .res 2
X6FB:   .res 2
X6FL:   .res 2
X6RF:   .res 2
X6PB:   .res 16
T6:     .res 100

        .include "un.inc"

FARMODE .set 0
        .segment "CODE"
