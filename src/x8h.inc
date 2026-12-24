; ================================================================
; 2.1.83: Kopie der X5-Hilfsroutinen fuer die nach X8 verlegten
; Laufwerke/ScanDisk/Defragmentieren (drv.inc, scan.inc). Namen u8_/y8_.
; ================================================================
; ---------- GS/OS-Aufruf: A = Nummer, X = Parameterblock in dieser Bank ----------
y8_gsos:
        STAL Y8N
        phk
        phk
        pla
        and #$00FF
        pha
        phx
        LDAL Y8N
        pha
        CALL bz_io              ; 2.2.7: Zugriff zaehlen (Sanduhr)
        jsl $E100B0
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        rts

; ---------- Textpuffer U8T (Laengenbyte + Zeichen) ----------
u8_clr: lda #0
        sep #$20
        STAL U8T
        rep #$20
        rts
u8_ch:  phx
        and #$00FF
        pha
        LDAL U8T
        and #$00FF
        cmp #96
        bcs @x
        inc a
        sep #$20
        STAL U8T
        rep #$20
        tax
        pla
        sep #$20
        STALX U8T
        rep #$20
        plx
        rts
@x:     pla
        plx
        rts
; Text A (Laengenbyte + Zeichen, diese Bank) anhaengen
u8_s:   phx
        phy
        jsr y8_kb
        lda [LP2]
        and #$00FF
        STAL Y8SN
        ldy #1
@l:     tya
        dec a
        CMPL Y8SN
        bcs @e
        lda [LP2],y
        jsr u8_ch
        iny
        bra @l
@e:     ply
        plx
        rts
; Deutsch A / Englisch X
u8_sl:  ldy LANG
        beq @d
        txa
@d:     jmp u8_s
; Zahl A (16 Bit) mit mindestens X Stellen
u8_num: pha
        txa
        STAL Y8ND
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
        CMPL Y8ND
        bcs @o
        lda #0
        pha
        inx
        bra @z
@o:     pla
        clc
        adc #'0'
        jsr u8_ch
        dex
        bne @o
        rts
; Zahl A mit Tausenderpunkt (Deutsch) bzw. Komma (Englisch)
u8_numt:
        cmp #1000
        bcs @g
        ldx #0
        jmp u8_num
@g:     ldx #1000
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #0
        jsr u8_num
        lda #'.'
        ldx LANG
        beq @p
        lda #','
@p:     jsr u8_ch
        pla
        ldx #3
        jmp u8_num
u8_draw:
        lda #U8T
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_s2
        rts
u8_wid: lda #U8T
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_w2
        rts
; Puffer zentriert um X-Mitte A
u8_ctr: pha
        jsr u8_wid
        lsr
        eor #$FFFF
        sec
        adc 1,s
        sta SX
        pla
        jmp u8_draw
; Text A/X (Deutsch/Englisch) an SX = X5TX, SY = Y in Farbe BLACK
u8_at:  pha
        phx
        jsr u8_clr
        plx
        pla
        jsr u8_sl
        lda #BLACK
        CALL setcolor
        jmp u8_draw

; ---------- Zeichnen ----------
; Rechteck RX.. in Farbe A
y8_fill:
        CALL setcolor
        CALL fillrect
        rts
; Knopf an RX.. : A = 0 oben, 1 gedrueckt
y8_bev: pha
        lda #GRAY
        CALL setcolor
        CALL fillrect
        pla
        bne @dn
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        bra @b
@dn:    lda #BLACK
        sta C1
        lda #WHITE
        sta C2
@b:     CALL bevel
        rts
; Knopf mit Aufschrift U8T an RX..
y8_btn: lda #0
        jsr y8_bev
        lda RY
        clc
        adc #3
        sta SY
        lda RW
        lsr
        clc
        adc RX
        pha
        lda #BLACK
        CALL setcolor
        pla
        jmp u8_ctr
; eingelassener Rahmen um RX..
y8_sunk:
        lda #DKGRAY
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        rts
; Kaestchen an RX/RY (9x9), A = 1 angekreuzt
y8_chk: pha
        lda #9
        sta RW
        sta RH
        lda #WHITE
        jsr y8_fill
        jsr y8_sunk
        pla
        beq @r
        lda #BLACK
        CALL setcolor
        lda RX                  ; Haken aus kurzen Strichen
        clc
        adc #2
        sta RX
        lda RY
        clc
        adc #4
        sta RY
        lda #2
        sta RW
        lda #2
        sta RH
        CALL fillrect
        inc RX
        inc RX
        inc RY
        CALL fillrect
        inc RX
        inc RX
        dec RY
        dec RY
        CALL fillrect
        inc RX
        dec RY
        CALL fillrect
@r:     rts
; Fensterhintergrund grau: A = Breite, X = Hoehe des Fensters
y8_bg:  sec
        sbc #4
        sta RW
        txa
        sec
        sbc #17
        sta RH
        lda #WX+2
        sta RX
        lda #WY+15
        sta RY
        lda #GRAY
        jmp y8_fill

; ---------- Fenster ----------
; Fenster der Art A vorhanden? C=1, A = Nummer
y8_find:
        STAL Y8FK
        lda #0
        STAL Y8FI
@l:     LDAL Y8FI
        cmp NWIN
        bcs @no
        CALL recaddr
        sta PB
        lda (PB)
        CMPL Y8FK
        beq @y
        INCL Y8FI
        bra @l
@y:     LDAL Y8FI
        sec
        rts
@no:    clc
        rts
; Fenster Art A, Breite X, Hoehe Y oeffnen (oder nach vorn holen), mittig
y8_open:
        STAL Y8FK
        txa
        STAL Y8W
        tya
        STAL Y8H
        LDAL Y8FK
        jsr y8_find
        bcc @new
        pha
        CALL win_unmin
        pla
        CALL win_front
        CALL redraw_all
        clc
        rts
@new:   LDAL Y8FK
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
        lda #320
        sec
        SBCL Y8W
        lsr
        ldy #R_X
        sta (PB),y
        lda #186                ; ueber der Taskleiste mittig
        sec
        SBCL Y8H
        bpl @y0
        lda #0
@y0:    lsr
@y:     ldy #R_Y
        sta (PB),y
        LDAL Y8W
        ldy #R_W
        sta (PB),y
        LDAL Y8H
        ldy #R_H
        sta (PB),y
        lda NWIN
        dec a
        CALL win_load
        CALL redraw_all
        clc
        rts
y8_close:
        CALL close_win
        rts

; ---------- Zufall (Xorshift, 16 Bit) ----------
y8_rnd: LDAL Y8RS
        bne @g
        lda $E0C02E             ; Startwert: Bildzeile
        eor #$5A3C
        ora #1
@g:     pha
        asl
        asl
        asl
        asl
        asl
        asl
        asl
        eor 1,s
        sta 1,s
        xba
        and #$00FF
        lsr
        eor 1,s
        sta 1,s
        xba
        and #$FF00
        eor 1,s
        STAL Y8RS
        ply
        rts
; Zufallszahl 0..A-1
y8_rndn:
        pha
        jsr y8_rnd
        plx
        CALL gdiv
        lda GMR
        rts


y8_kb:  sta LP2                 ; LP2 = A in dieser Bank
        phk
        phk
        pla
        and #$00FF
        sta LP2+2
        rts
y8_tok: .byte 2,79,75
y8_kb_s: .byte 3," KB"
Y8N:    .res 2
Y8SN:   .res 2
Y8ND:   .res 2
Y8FK:   .res 2
Y8FI:   .res 2
Y8W:    .res 2
Y8H:    .res 2
Y8RS:   .res 2
U8T:    .res 100
