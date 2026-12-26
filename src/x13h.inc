; erzeugt aus x12h.inc (uC_/yC_ -> uD_/yD_): Hilfsroutinen der Bank X13
; Kopie von x10h.inc fuer Bank X11 (Praefix uD_/yD_)
; ================================================================
; 2.1.83: Kopie der X5-Hilfsroutinen fuer die nach X8 verlegten
; Laufwerke/ScanDisk/Defragmentieren (drv.inc, scan.inc). Namen uD_/yD_.
; ================================================================
; ---------- GS/OS-Aufruf: A = Nummer, X = Parameterblock in dieser Bank ----------
yD_gsos:
        STAL DYBN
        phk
        phk
        pla
        and #$00FF
        pha
        phx
        LDAL DYBN
        pha
        CALL bz_io              ; 2.2.7: Zugriff zaehlen (Sanduhr)
        jsl $E100B0
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        rts

; ---------- Textpuffer DUBT (Laengenbyte + Zeichen) ----------
uD_clr: lda #0
        sep #$20
        STAL DUBT
        rep #$20
        rts
uD_ch:  phx
        and #$00FF
        pha
        LDAL DUBT
        and #$00FF
        cmp #96
        bcs @x
        inc a
        sep #$20
        STAL DUBT
        rep #$20
        tax
        pla
        sep #$20
        STALX DUBT
        rep #$20
        plx
        rts
@x:     pla
        plx
        rts
; Text A (Laengenbyte + Zeichen, diese Bank) anhaengen
uD_s:   phx
        phy
        jsr yD_kb
        lda [LP2]
        and #$00FF
        STAL DYBSN
        ldy #1
@l:     tya
        dec a
        CMPL DYBSN
        bcs @e
        lda [LP2],y
        jsr uD_ch
        iny
        bra @l
@e:     ply
        plx
        rts
; Deutsch A / Englisch X
uD_sl:  ldy LANG
        beq @d
        txa
@d:     jmp uD_s
; Zahl A (16 Bit) mit mindestens X Stellen
uD_num: pha
        txa
        STAL DYBND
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
        CMPL DYBND
        bcs @o
        lda #0
        pha
        inx
        bra @z
@o:     pla
        clc
        adc #'0'
        jsr uD_ch
        dex
        bne @o
        rts
; Zahl A mit Tausenderpunkt (Deutsch) bzw. Komma (Englisch)
uD_numt:
        cmp #1000
        bcs @g
        ldx #0
        jmp uD_num
@g:     ldx #1000
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #0
        jsr uD_num
        lda #'.'
        ldx LANG
        beq @p
        lda #','
@p:     jsr uD_ch
        pla
        ldx #3
        jmp uD_num
uD_draw:
        lda #DUBT
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_s2
        rts
uD_wid: lda #DUBT
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_w2
        rts
; Puffer zentriert um X-Mitte A
uD_ctr: pha
        jsr uD_wid
        lsr
        eor #$FFFF
        sec
        adc 1,s
        sta SX
        pla
        jmp uD_draw
; Text A/X (Deutsch/Englisch) an SX = X5TX, SY = Y in Farbe BLACK
uD_at:  pha
        phx
        jsr uD_clr
        plx
        pla
        jsr uD_sl
        lda #BLACK
        CALL setcolor
        jmp uD_draw

; ---------- Zeichnen ----------
; Rechteck RX.. in Farbe A
yD_fill:
        CALL setcolor
        CALL fillrect
        rts
; Knopf an RX.. : A = 0 oben, 1 gedrueckt
yD_bev: pha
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
; Knopf mit Aufschrift DUBT an RX..
yD_btn: lda #0
        jsr yD_bev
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
        jmp uD_ctr
; eingelassener Rahmen um RX..
yD_sunk:
        lda #DKGRAY
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        rts
; Kaestchen an RX/RY (9x9), A = 1 angekreuzt
yD_chk: pha
        lda #9
        sta RW
        sta RH
        lda #WHITE
        jsr yD_fill
        jsr yD_sunk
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
yD_bg:  sec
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
        jmp yD_fill

; ---------- Fenster ----------
; Fenster der Art A vorhanden? C=1, A = Nummer
yD_find:
        STAL DYBFK
        lda #0
        STAL DYBFI
@l:     LDAL DYBFI
        cmp NWIN
        bcs @no
        CALL recaddr
        sta PB
        lda (PB)
        CMPL DYBFK
        beq @y
        INCL DYBFI
        bra @l
@y:     LDAL DYBFI
        sec
        rts
@no:    clc
        rts
; Fenster Art A, Breite X, Hoehe Y oeffnen (oder nach vorn holen), mittig
yD_open:
        STAL DYBFK
        txa
        STAL DYBW
        tya
        STAL DYBH
        LDAL DYBFK
        jsr yD_find
        bcc @new
        pha
        CALL win_unmin
        pla
        CALL win_front
        CALL redraw_all
        clc
        rts
@new:   LDAL DYBFK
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
        SBCL DYBW
        lsr
        ldy #R_X
        sta (PB),y
        lda #186                ; ueber der Taskleiste mittig
        sec
        SBCL DYBH
        bpl @y0
        lda #0
@y0:    lsr
@y:     ldy #R_Y
        sta (PB),y
        LDAL DYBW
        ldy #R_W
        sta (PB),y
        LDAL DYBH
        ldy #R_H
        sta (PB),y
        lda NWIN
        dec a
        CALL win_load
        CALL redraw_all
        clc
        rts
yD_close:
        CALL close_win
        rts

; ---------- Zufall (Xorshift, 16 Bit) ----------
yD_rnd: LDAL DYBRS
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
        STAL DYBRS
        ply
        rts
; Zufallszahl 0..A-1
yD_rndn:
        pha
        jsr yD_rnd
        plx
        CALL gdiv
        lda GMR
        rts


yD_kb:  sta LP2                 ; LP2 = A in dieser Bank
        phk
        phk
        pla
        and #$00FF
        sta LP2+2
        rts
yD_tok: .byte 2,79,75
yD_kb_s: .byte 3," KB"
DYBN:    .res 2
DYBSN:   .res 2
DYBND:   .res 2
DYBFK:   .res 2
DYBFI:   .res 2
DYBW:    .res 2
DYBH:    .res 2
DYBRS:   .res 2
DUBT:    .res 100
