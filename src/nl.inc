; ================================================================
; GS/OS95: "Leute im Kanal" (Fensterart 41), Bank X6
; Zeigt die IRC-Teilnehmerliste (gepflegt in X4, x4nl.inc) rechts neben
; dem Browser. Pfeile blaettern, Klick oben/unten blaettert seitenweise,
; Esc schliesst. Wird bei jeder Aenderung der Liste neu gezeichnet.
; ================================================================
NLKIND = 41
NL_W   = 96
NL_H   = 150
NL_X   = 222
NL_VL  = 13                     ; sichtbare Zeilen

xf_nl_open:
        lda #0
        STAL QNLTOP
        lda #NL_X
        STAL X6PX
        lda #14
        STAL X6PY
        lda #NLKIND
        ldx #NL_W
        ldy #NL_H
        jsr x6_open
        lda #$FFFF
        STAL X6PX
        STAL X6PY
        lda #21                 ; Browser schmaler daneben, Eingabe bleibt dort
        jsr x6_find
        bcc @r
        pha
        CALL recaddr
        sta PB
        lda #0
        ldy #R_MAXI
        sta (PB),y
        ldy #R_X
        lda (PB),y
        ldy #R_W
        clc
        adc (PB),y
        cmp #NL_X-1
        bcc @f
        lda #NL_X-2
        ldy #R_X
        sec
        sbc (PB),y
        ldy #R_W
        sta (PB),y
@f:     pla
        CALL win_front
        CALL redraw_all
@r:     rtl

; Liste geaendert: nur das Fenster neu zeichnen (wenn offen)
xf_nl_ref:
        lda #NLKIND
        jsr x6_find
        bcc @r
        CALL recaddr
        sta PB
        ldy #R_X
        lda (PB),y
        sta KL
        ldy #R_W
        clc
        adc (PB),y
        sta KR
        ldy #R_Y
        lda (PB),y
        sta KT
        ldy #R_H
        clc
        adc (PB),y
        sta KB
        CALL redraw_rect
        stz KL                  ; Taskleiste (Knopf mit der Anzahl)
        lda #320
        sta KR
        lda #186
        sta KT
        lda #200
        sta KB
        CALL redraw_rect
@r:     rtl

nlw_on:  lda TNON                ; IRC-Verbindung im Browser? C=1 ja
        cmp #2
        bne @n
        lda #21
        jsr x6_find
        rts
@n:     clc
        rts

nlw_title:
        lda #nl_ttl
        ldx #nl_ttl_en
        jsr t6_sl
        jsr nlw_on
        bcc @r
        lda #' '
        jsr t6_ch
        lda #'('
        jsr t6_ch
        lda NLN
        ldx #1
        jsr t6_num
        lda #')'
        jsr t6_ch
@r:     rts

nlw_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #NL_W-4
        sta RW
        lda #NL_H-16
        sta RH
        lda #WHITE
        jsr x6_fill
        jsr nlw_on
        bcs @on
        jsr t6_clr
        lda #nl_off
        ldx #nl_off_en
        jsr t6_sl
        lda #WX+5
        sta SX
        lda #WY+18
        sta SY
        lda #DKGRAY
        CALL setcolor
        jmp t6_draw
@on:    LDAL QNLTOP             ; nicht hinter das Ende blaettern
        clc
        adc #NL_VL
        cmp NLN
        bcc @ok
        beq @ok
        lda NLN
        sec
        sbc #NL_VL
        bpl @t
        lda #0
@t:     STAL QNLTOP
@ok:    lda #0
        STAL QNLR
@l:     LDAL QNLR
        cmp #NL_VL
        bcs @e
        clc
        ADCL QNLTOP
        cmp NLN
        bcs @e
        asl
        asl
        asl
        asl
        clc
        adc #NLB
        sta PDST
        lda NWB
        sta PDST+2
        LDAL QNLR
        ldx #10
        CALL gmul
        clc
        adc #WY+16
        sta SY
        lda #WX+5
        sta SX
        lda #BLACK
        CALL setcolor
        JSLF xf_ui_s2
        INCL QNLR
        bra @l
@e:     rts

nlw_click:
        lda MY                  ; obere Haelfte: zurueck, untere: weiter
        sec
        sbc DYO
        sec
        sbc #WY+14
        bmi @r
        cmp #(NL_H-16)/2
        bcc @up
        LDAL QNLTOP
        clc
        adc #NL_VL
        bra @set
@up:    LDAL QNLTOP
        sec
        sbc #NL_VL
        bpl @set
        lda #0
@set:   STAL QNLTOP
        CALL redraw_win
@r:     rts

nlw_key: lda KEYC
        cmp #$1B
        bne @k1
        CALL close_win
        rts
@k1:    cmp #$0B                ; hoch
        bne @k2
        LDAL QNLTOP
        beq @r
        dec a
        bra @set
@k2:    cmp #$0A                ; runter
        bne @r
        LDAL QNLTOP
        inc a
@set:   STAL QNLTOP
        CALL redraw_win
@r:     rts

QNLTOP: .res 2
QNLR:   .res 2
