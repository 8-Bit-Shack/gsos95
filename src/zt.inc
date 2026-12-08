; ================================================================
; GS/OS95 2.1.84: Zeichentabelle (Fensterart 59, Bank X5)
; Alle Zeichen des Systemzeichensatzes (32-126 und die Umlaute $80-$87)
; im Raster. Klick oder Return nimmt das Zeichen in die Zeile "Zu
; kopieren", Tasten werden direkt angehaengt, Entf loescht das letzte,
; Knopf "Kopieren" bzw. Apfel-C legt die Zeile in die Ablage des Editors
; (Apfel-V im Editor fuegt ein).
; ================================================================
ZTKIND = 59
ZT_W   = 270
ZT_H   = 160
ZT_CW  = 16
ZT_CH  = 13
ZT_X0  = WX+7
ZT_Y0  = WY+17
ZT_N   = 104                    ; 96 + 8

xf_zt_open:
        lda #0
        STAL ZTSEL
        STAL ZTS
        lda #ZTKIND
        ldx #ZT_W
        ldy #ZT_H
        jsr x5_open
        rtl

; Index -> Zeichen
zt_chr: cmp #96
        bcs @u
        clc
        adc #32
        rts
@u:     sec
        sbc #96
        clc
        adc #$80
        rts

zt_draw:
        lda #ZT_W
        ldx #ZT_H
        jsr x5_bg
        lda #0
        STAL ZTI
@l:     LDAL ZTI
        cmp #ZT_N
        bcc *+5
        jmp @tx
        jsr zt_cell             ; RX/RY der Zelle
        LDAL ZTI
        CMPL ZTSEL
        bne @w
        lda #NAVY
        bra @f
@w:     lda #WHITE
@f:     jsr x5_fill
        jsr x5_sunk
        jsr t5_clr
        LDAL ZTI
        jsr zt_chr
        jsr t5_ch
        lda RX
        clc
        adc #5
        sta SX
        lda RY
        clc
        adc #2
        sta SY
        LDAL ZTI
        CMPL ZTSEL
        bne @b
        lda #WHITE
        bra @c
@b:     lda #BLACK
@c:     CALL setcolor
        jsr t5_draw
        INCL ZTI
        jmp @l
@tx:    lda #WX+7               ; Zeile "Zu kopieren"
        sta SX
        lda #WY+ZT_H-38
        sta SY
        jsr t5_clr
        lda #zt_tk
        ldx #zt_tk_en
        jsr t5_sl
        ldx #0
@s:     txa
        CMPL ZTS
        bcs @sd
        phx
        LDALX ZTS+2
        jsr t5_ch
        plx
        inx
        bra @s
@sd:    lda #BLACK
        CALL setcolor
        jsr t5_draw
        lda #WX+ZT_W-80         ; Knopf Kopieren
        sta RX
        lda #WY+ZT_H-22
        sta RY
        lda #70
        sta RW
        lda #15
        sta RH
        jsr t5_clr
        lda #zt_tc
        ldx #zt_tc_en
        jsr t5_sl
        jsr x5_btn
        lda #WX+7               ; Hinweis
        sta SX
        lda #WY+ZT_H-19
        sta SY
        jsr t5_clr
        LDAL ZTMSG
        beq @h
        lda #zt_tok
        ldx #zt_tok_en
        bra @hs
@h:     lda #zt_th
        ldx #zt_th_en
@hs:    jsr t5_sl
        lda #DKGRAY
        CALL setcolor
        jmp t5_draw
; RX/RY/RW/RH der Zelle ZTI
zt_cell:
        LDAL ZTI
        and #$000F
        ldx #ZT_CW
        CALL gmul
        clc
        adc #ZT_X0
        sta RX
        LDAL ZTI
        lsr
        lsr
        lsr
        lsr
        ldx #ZT_CH
        CALL gmul
        clc
        adc #ZT_Y0
        sta RY
        lda #ZT_CW-1
        sta RW
        lda #ZT_CH-1
        sta RH
        rts

zt_click:
        lda #0
        STAL ZTI
@l:     LDAL ZTI
        cmp #ZT_N
        bcs @b
        jsr zt_cell
        CALL inrect
        bcs @hit
        INCL ZTI
        bra @l
@hit:   LDAL ZTI
        STAL ZTSEL
        jsr zt_add
        bra @rd
@b:     lda #WX+ZT_W-80
        sta RX
        lda #WY+ZT_H-22
        sta RY
        lda #70
        sta RW
        lda #15
        sta RH
        CALL inrect
        bcc @r
        jsr zt_copy
@rd:    CALL redraw_win
@r:     rts

; gewaehltes Zeichen anhaengen
zt_add: LDAL ZTSEL
        jsr zt_chr
zt_put: pha
        LDAL ZTS
        cmp #30
        bcs @x
        tax
        pla
        sep #$20
        STALX ZTS+2
        rep #$20
        INCL ZTS
        lda #0
        STAL ZTMSG
        rts
@x:     pla
        rts

zt_key: lda EVREC+14            ; Apfel-C: kopieren
        and #$0100
        beq @k
        lda KEYC
        ora #$20
        cmp #'c'
        bne @r
        jsr zt_copy
        bra @rd
@k:     lda KEYC
        cmp #$1B
        bne @1
        jmp g9_esc
@1:     cmp #$15                ; Pfeile
        bne @2
        LDAL ZTSEL
        inc a
        cmp #ZT_N
        bcs @rd
        bra @s
@2:     cmp #$08
        bne @3
        LDAL ZTSEL
        beq @rd
        dec a
        bra @s
@3:     cmp #$0A
        bne @4
        LDAL ZTSEL
        clc
        adc #16
        cmp #ZT_N
        bcs @rd
        bra @s
@4:     cmp #$0B
        bne @5
        LDAL ZTSEL
        sec
        sbc #16
        bcc @rd
@s:     STAL ZTSEL
        bra @rd
@5:     cmp #$0D
        bne @6
        jsr zt_add
        bra @rd
@6:     cmp #$7F                ; Entf: letztes weg
        bne @7
        LDAL ZTS
        beq @rd
        dec a
        STAL ZTS
        bra @rd
@7:     cmp #32                 ; Zeichen direkt
        bcc @rd
        jsr zt_put
@rd:    CALL redraw_win
@r:     rts

; Zeile in die Ablage des Editors (EDCH/EDCLEN, wie der Browser)
zt_copy:
        LDAL ZTS
        bne *+5
        jmp @r
        lda EDCH
        ora EDCH+2
        beq @n
        lda EDCH+2
        pha
        lda EDCH
        pha
        TOOL $1002
        stz EDCH
        stz EDCH+2
@n:     stz EDCLEN
        pha
        pha
        pea $0000
        LDAL ZTS
        pha
        lda USERID
        pha
        pea $C018
        pea $0000
        pea $0000
        TOOL $0902
        pla
        sta EDCH
        pla
        sta EDCH+2
        bcs @r
        lda EDCH
        sta PSRC
        lda EDCH+2
        sta PSRC+2
        ldy #2
        lda [PSRC],y
        tax
        lda [PSRC]
        sta PSRC
        stx PSRC+2
        ldy #0
@c:     tya
        CMPL ZTS
        bcs @d
        tyx
        LDALX ZTS+2
        sep #$20
        sta [PSRC],y
        rep #$20
        iny
        bra @c
@d:     LDAL ZTS
        sta EDCLEN
        lda #1
        STAL ZTMSG
@r:     rts

ZTSEL:  .res 2
ZTI:    .res 2
ZTMSG:  .res 2
ZTS:    .res 34
