; ================================================================
; GS/OS95 2.1.84: Lupe (Fensterart 58, Bank X5)
; Zeigt die Umgebung des Mauszeigers vierfach vergroessert. Solange die
; Lupe das vorderste Fenster ist, wird sie bei jeder Mausbewegung im
; Durchlauf der Hauptschleife (xf_x5_frame) direkt in den Bildschirm
; ($E1:2000, 320er Modus) gezeichnet. + / - wechselt 4- und 2-fach.
; ================================================================
LUKIND = 58
LU_W   = 166
LU_H   = 112
LU_AW  = 152                    ; Bildflaeche (Punkte)
LU_AH  = 88

xf_lu_open:
        lda #4
        STAL LUZ
        lda #$FFFF
        STAL LUMX
        lda #LUKIND
        ldx #LU_W
        ldy #LU_H
        jsr x5_open
        rtl

lu_draw:
        lda #LU_W
        ldx #LU_H
        jsr x5_bg
        lda #WX+6
        sta RX
        lda #WY+15
        sta RY
        lda #LU_AW+2
        sta RW
        lda #LU_AH+2
        sta RH
        lda #BLACK
        jsr x5_fill
        lda #WX+6
        sta SX
        lda #WY+LU_H-12
        sta SY
        jsr t5_clr
        lda #lu_th
        ldx #lu_th_en
        jsr t5_sl
        LDAL LUZ
        clc
        adc #'0'
        jsr t5_ch
        lda #'x'
        jsr t5_ch
        lda #DKGRAY
        CALL setcolor
        jsr t5_draw
        lda #$FFFF              ; beim naechsten Durchlauf neu
        STAL LUMX
        rts

lu_key: lda KEYC
        cmp #$1B
        bne @1
        jmp g9_esc
@1:     cmp #'+'
        beq @p
        cmp #'='
        bne @2
@p:     lda #4
        bra @s
@2:     cmp #'-'
        bne @r
        lda #2
@s:     STAL LUZ
@rd:    CALL redraw_win
@r:     rts

; ---------- je Durchlauf der Hauptschleife ----------
xf_lu_tick:
        lda NWIN                ; vorderstes Fenster die Lupe?
        beq @r
        dec a
        CALL recaddr
        sta PB
        lda (PB)
        cmp #LUKIND
        bne @r
        lda MX                  ; Maus bewegt?
        CMPL LUMX
        bne @go
        lda MY
        CMPL LUMY
        beq @r
@go:    lda MX
        STAL LUMX
        lda MY
        STAL LUMY
        ldy #R_X                ; Bildflaeche absolut (gerade x)
        lda (PB),y
        clc
        adc #7
        and #$FFFE
        STAL LUDX
        ldy #R_Y
        lda (PB),y
        clc
        adc #16
        STAL LUDY
        jsr lu_zoom
@r:     rtl

; Quelle: (LU_AW/LUZ) x (LU_AH/LUZ) um die Maus, Ziel: LUDX/LUDY
lu_zoom:
        LDAL LUZ
        tax
        lda #LU_AW
        CALL gdiv
        lda GMC
        STAL LUSW               ; Breite der Quelle (Punkte)
        LDAL LUZ
        tax
        lda #LU_AH
        CALL gdiv
        lda GMC
        STAL LUSH
        lsr                     ; Quelle oben links, im Bildschirm halten
        eor #$FFFF
        sec
        adc MY
        bpl *+5
        lda #0
        STAL LUSY
        clc
        ADCL LUSH
        cmp #200
        bcc @y
        lda #200
        sec
        SBCL LUSH
        STAL LUSY
@y:     LDAL LUSW
        lsr
        eor #$FFFF
        sec
        adc MX
        bpl *+5
        lda #0
        STAL LUSX
        clc
        ADCL LUSW
        cmp #320
        bcc @x
        lda #320
        sec
        SBCL LUSW
        STAL LUSX
@x:     lda #0
        STAL LUR                ; Zielzeile
@row:   LDAL LUR
        cmp #LU_AH
        bcc *+3
        rts
        LDAL LUZ                ; Quellzeile = LUSY + LUR / LUZ
        tax
        LDAL LUR
        CALL gdiv
        lda GMC
        clc
        ADCL LUSY
        ldx #160
        CALL gmul
        STAL LUSA               ; Quellzeile im Bildschirm
        LDAL LUDY
        clc
        ADCL LUR
        cmp #186                ; nicht in die Taskleiste
        bcc *+3
        rts
        ldx #160
        CALL gmul
        STAL LUT
        LDAL LUDX
        lsr
        clc
        ADCL LUT
        STAL LUDA               ; Zielbyte
        lda #0
        STAL LUI
@px:    LDAL LUI
        CMPL LUSW
        bcs @nr
        clc                     ; Punkt (LUSX + LUI) der Quellzeile
        ADCL LUSX
        pha
        lsr
        clc
        ADCL LUSA
        tax
        lda $E12000,x
        tay
        pla
        lsr
        tya
        bcs @lo
        lsr                     ; gerade x: oberes Halbbyte
        lsr
        lsr
        lsr
@lo:    and #$000F
        tax
        LDALX lu_dup            ; Halbbyte verdoppelt (zwei Punkte)
        and #$00FF
        STAL LUT
        LDAL LUDA
        tax
        LDAL LUZ
        cmp #4
        bcc @b1
        LDAL LUT                ; vierfach: zwei Bytes
        xba
        ORAL LUT
        sta $E12000,x
        inx
        inx
        bra @wd
@b1:    LDAL LUT                ; zweifach: ein Byte
        sep #$20
        sta $E12000,x
        rep #$20
        inx
@wd:    txa
        STAL LUDA
        INCL LUI
        bra @px
@nr:    INCL LUR
        jmp @row
lu_dup: .byte $00,$11,$22,$33,$44,$55,$66,$77,$88,$99,$AA,$BB,$CC,$DD,$EE,$FF

LUZ:    .res 2
LUMX:   .res 2
LUMY:   .res 2
LUDX:   .res 2
LUDY:   .res 2
LUSW:   .res 2
LUSH:   .res 2
LUSX:   .res 2
LUSY:   .res 2
LUR:    .res 2
LUSA:   .res 2
LUDA:   .res 2
LUI:    .res 2
LUK:    .res 2
LUT:    .res 2
