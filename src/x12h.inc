; Kopie von x10h.inc fuer Bank X11 (Praefix uC_/yC_)
; ================================================================
; 2.1.83: Kopie der X5-Hilfsroutinen fuer die nach X8 verlegten
; Laufwerke/ScanDisk/Defragmentieren (drv.inc, scan.inc). Namen uC_/yC_.
; ================================================================
; ---------- GS/OS-Aufruf: A = Nummer, X = Parameterblock in dieser Bank ----------
yC_gsos:
        STAL CYBN
        phk
        phk
        pla
        and #$00FF
        pha
        phx
        LDAL CYBN
        pha
        CALL bz_io              ; 2.2.7: Zugriff zaehlen (Sanduhr)
        jsl $E100B0
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        rts

; ---------- Textpuffer CUBT (Laengenbyte + Zeichen) ----------
uC_clr: lda #0
        sep #$20
        STAL CUBT
        rep #$20
        rts
uC_ch:  phx
        and #$00FF
        pha
        LDAL CUBT
        and #$00FF
        cmp #96
        bcs @x
        inc a
        sep #$20
        STAL CUBT
        rep #$20
        tax
        pla
        sep #$20
        STALX CUBT
        rep #$20
        plx
        rts
@x:     pla
        plx
        rts
; Text A (Laengenbyte + Zeichen, diese Bank) anhaengen
uC_s:   phx
        phy
        jsr yC_kb
        lda [LP2]
        and #$00FF
        STAL CYBSN
        ldy #1
@l:     tya
        dec a
        CMPL CYBSN
        bcs @e
        lda [LP2],y
        jsr uC_ch
        iny
        bra @l
@e:     ply
        plx
        rts
; Deutsch A / Englisch X
uC_sl:  ldy LANG
        beq @d
        txa
@d:     jmp uC_s
; Zahl A (16 Bit) mit mindestens X Stellen
uC_num: pha
        txa
        STAL CYBND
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
        CMPL CYBND
        bcs @o
        lda #0
        pha
        inx
        bra @z
@o:     pla
        clc
        adc #'0'
        jsr uC_ch
        dex
        bne @o
        rts
; Zahl A mit Tausenderpunkt (Deutsch) bzw. Komma (Englisch)
uC_numt:
        cmp #1000
        bcs @g
        ldx #0
        jmp uC_num
@g:     ldx #1000
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #0
        jsr uC_num
        lda #'.'
        ldx LANG
        beq @p
        lda #','
@p:     jsr uC_ch
        pla
        ldx #3
        jmp uC_num
uC_draw:
        lda #CUBT
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_s2
        rts
uC_wid: lda #CUBT
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_w2
        rts
; Puffer zentriert um X-Mitte A
uC_ctr: pha
        jsr uC_wid
        lsr
        eor #$FFFF
        sec
        adc 1,s
        sta SX
        pla
        jmp uC_draw
; Text A/X (Deutsch/Englisch) an SX = X5TX, SY = Y in Farbe BLACK
uC_at:  pha
        phx
        jsr uC_clr
        plx
        pla
        jsr uC_sl
        lda #BLACK
        CALL setcolor
        jmp uC_draw

; ---------- Zeichnen ----------
; Rechteck RX.. in Farbe A
yC_fill:
        CALL setcolor
        CALL fillrect
        rts
; Knopf an RX.. : A = 0 oben, 1 gedrueckt
yC_bev: pha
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
; Knopf mit Aufschrift CUBT an RX..
yC_btn: lda #0
        jsr yC_bev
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
        jmp uC_ctr
; eingelassener Rahmen um RX..
yC_sunk:
        lda #DKGRAY
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        rts
; Kaestchen an RX/RY (9x9), A = 1 angekreuzt
yC_chk: pha
        lda #9
        sta RW
        sta RH
        lda #WHITE
        jsr yC_fill
        jsr yC_sunk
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
yC_bg:  sec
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
        jmp yC_fill

; ---------- Fenster ----------
; Fenster der Art A vorhanden? C=1, A = Nummer
yC_find:
        STAL CYBFK
        lda #0
        STAL CYBFI
@l:     LDAL CYBFI
        cmp NWIN
        bcs @no
        CALL recaddr
        sta PB
        lda (PB)
        CMPL CYBFK
        beq @y
        INCL CYBFI
        bra @l
@y:     LDAL CYBFI
        sec
        rts
@no:    clc
        rts
; Fenster Art A, Breite X, Hoehe Y oeffnen (oder nach vorn holen), mittig
yC_open:
        STAL CYBFK
        txa
        STAL CYBW
        tya
        STAL CYBH
        LDAL CYBFK
        jsr yC_find
        bcc @new
        pha
        CALL win_unmin
        pla
        CALL win_front
        CALL redraw_all
        clc
        rts
@new:   LDAL CYBFK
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
        SBCL CYBW
        lsr
        ldy #R_X
        sta (PB),y
        lda #186                ; ueber der Taskleiste mittig
        sec
        SBCL CYBH
        bpl @y0
        lda #0
@y0:    lsr
@y:     ldy #R_Y
        sta (PB),y
        LDAL CYBW
        ldy #R_W
        sta (PB),y
        LDAL CYBH
        ldy #R_H
        sta (PB),y
        lda NWIN
        dec a
        CALL win_load
        CALL redraw_all
        clc
        rts
yC_close:
        CALL close_win
        rts

; ---------- Zufall (Xorshift, 16 Bit) ----------
yC_rnd: LDAL CYBRS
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
        STAL CYBRS
        ply
        rts
; Zufallszahl 0..A-1
yC_rndn:
        pha
        jsr yC_rnd
        plx
        CALL gdiv
        lda GMR
        rts


yC_kb:  sta LP2                 ; LP2 = A in dieser Bank
        phk
        phk
        pla
        and #$00FF
        sta LP2+2
        rts
yC_tok: .byte 2,79,75
yC_kb_s: .byte 3," KB"
CYBN:    .res 2
CYBSN:   .res 2
CYBND:   .res 2
CYBFK:   .res 2
CYBFI:   .res 2
CYBW:    .res 2
CYBH:    .res 2
CYBRS:   .res 2
CUBT:    .res 100
