; Kopie von x10h.inc fuer Bank X11 (Praefix uB_/yB_)
; ================================================================
; 2.1.83: Kopie der X5-Hilfsroutinen fuer die nach X8 verlegten
; Laufwerke/ScanDisk/Defragmentieren (drv.inc, scan.inc). Namen uB_/yB_.
; ================================================================
; ---------- GS/OS-Aufruf: A = Nummer, X = Parameterblock in dieser Bank ----------
yB_gsos:
        STAL YBN
        phk
        phk
        pla
        and #$00FF
        pha
        phx
        LDAL YBN
        pha
        CALL bz_io              ; 2.2.7: Zugriff zaehlen (Sanduhr)
        jsl $E100B0
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        rts

; ---------- Textpuffer UBT (Laengenbyte + Zeichen) ----------
uB_clr: lda #0
        sep #$20
        STAL UBT
        rep #$20
        rts
uB_ch:  phx
        and #$00FF
        pha
        LDAL UBT
        and #$00FF
        cmp #96
        bcs @x
        inc a
        sep #$20
        STAL UBT
        rep #$20
        tax
        pla
        sep #$20
        STALX UBT
        rep #$20
        plx
        rts
@x:     pla
        plx
        rts
; Text A (Laengenbyte + Zeichen, diese Bank) anhaengen
uB_s:   phx
        phy
        jsr yB_kb
        lda [LP2]
        and #$00FF
        STAL YBSN
        ldy #1
@l:     tya
        dec a
        CMPL YBSN
        bcs @e
        lda [LP2],y
        jsr uB_ch
        iny
        bra @l
@e:     ply
        plx
        rts
; Deutsch A / Englisch X
uB_sl:  ldy LANG
        beq @d
        txa
@d:     jmp uB_s
; Zahl A (16 Bit) mit mindestens X Stellen
uB_num: pha
        txa
        STAL YBND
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
        CMPL YBND
        bcs @o
        lda #0
        pha
        inx
        bra @z
@o:     pla
        clc
        adc #'0'
        jsr uB_ch
        dex
        bne @o
        rts
; Zahl A mit Tausenderpunkt (Deutsch) bzw. Komma (Englisch)
uB_numt:
        cmp #1000
        bcs @g
        ldx #0
        jmp uB_num
@g:     ldx #1000
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #0
        jsr uB_num
        lda #'.'
        ldx LANG
        beq @p
        lda #','
@p:     jsr uB_ch
        pla
        ldx #3
        jmp uB_num
uB_draw:
        lda #UBT
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_s2
        rts
uB_wid: lda #UBT
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_w2
        rts
; Puffer zentriert um X-Mitte A
uB_ctr: pha
        jsr uB_wid
        lsr
        eor #$FFFF
        sec
        adc 1,s
        sta SX
        pla
        jmp uB_draw
; Text A/X (Deutsch/Englisch) an SX = X5TX, SY = Y in Farbe BLACK
uB_at:  pha
        phx
        jsr uB_clr
        plx
        pla
        jsr uB_sl
        lda #BLACK
        CALL setcolor
        jmp uB_draw

; ---------- Zeichnen ----------
; Rechteck RX.. in Farbe A
yB_fill:
        CALL setcolor
        CALL fillrect
        rts
; Knopf an RX.. : A = 0 oben, 1 gedrueckt
yB_bev: pha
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
; Knopf mit Aufschrift UBT an RX..
yB_btn: lda #0
        jsr yB_bev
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
        jmp uB_ctr
; eingelassener Rahmen um RX..
yB_sunk:
        lda #DKGRAY
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        rts
; Kaestchen an RX/RY (9x9), A = 1 angekreuzt
yB_chk: pha
        lda #9
        sta RW
        sta RH
        lda #WHITE
        jsr yB_fill
        jsr yB_sunk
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
yB_bg:  sec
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
        jmp yB_fill

; ---------- Fenster ----------
; Fenster der Art A vorhanden? C=1, A = Nummer
yB_find:
        STAL YBFK
        lda #0
        STAL YBFI
@l:     LDAL YBFI
        cmp NWIN
        bcs @no
        CALL recaddr
        sta PB
        lda (PB)
        CMPL YBFK
        beq @y
        INCL YBFI
        bra @l
@y:     LDAL YBFI
        sec
        rts
@no:    clc
        rts
; Fenster Art A, Breite X, Hoehe Y oeffnen (oder nach vorn holen), mittig
yB_open:
        STAL YBFK
        txa
        STAL YBW
        tya
        STAL YBH
        LDAL YBFK
        jsr yB_find
        bcc @new
        pha
        CALL win_unmin
        pla
        CALL win_front
        CALL redraw_all
        clc
        rts
@new:   LDAL YBFK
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
        SBCL YBW
        lsr
        ldy #R_X
        sta (PB),y
        lda #186                ; ueber der Taskleiste mittig
        sec
        SBCL YBH
        bpl @y0
        lda #0
@y0:    lsr
@y:     ldy #R_Y
        sta (PB),y
        LDAL YBW
        ldy #R_W
        sta (PB),y
        LDAL YBH
        ldy #R_H
        sta (PB),y
        lda NWIN
        dec a
        CALL win_load
        CALL redraw_all
        clc
        rts
yB_close:
        CALL close_win
        rts

; ---------- Zufall (Xorshift, 16 Bit) ----------
yB_rnd: LDAL YBRS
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
        STAL YBRS
        ply
        rts
; Zufallszahl 0..A-1
yB_rndn:
        pha
        jsr yB_rnd
        plx
        CALL gdiv
        lda GMR
        rts


yB_kb:  sta LP2                 ; LP2 = A in dieser Bank
        phk
        phk
        pla
        and #$00FF
        sta LP2+2
        rts
yB_tok: .byte 2,79,75
yB_kb_s: .byte 3," KB"
YBN:    .res 2
YBSN:   .res 2
YBND:   .res 2
YBFK:   .res 2
YBFI:   .res 2
YBW:    .res 2
YBH:    .res 2
YBRS:   .res 2
UBT:    .res 100
