; 2.1.95: Kopie von x9h.inc fuer Bank X10 (Praefix uA_/yA_)
; ================================================================
; 2.1.83: Kopie der X5-Hilfsroutinen fuer die nach X8 verlegten
; Laufwerke/ScanDisk/Defragmentieren (drv.inc, scan.inc). Namen uA_/yA_.
; ================================================================
; ---------- GS/OS-Aufruf: A = Nummer, X = Parameterblock in dieser Bank ----------
yA_gsos:
        STAL YAN
        phk
        phk
        pla
        and #$00FF
        pha
        phx
        LDAL YAN
        pha
        CALL bz_io              ; 2.2.7: Zugriff zaehlen (Sanduhr)
        jsl $E100B0
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        rts

; ---------- Textpuffer UAT (Laengenbyte + Zeichen) ----------
uA_clr: lda #0
        sep #$20
        STAL UAT
        rep #$20
        rts
uA_ch:  phx
        and #$00FF
        pha
        LDAL UAT
        and #$00FF
        cmp #96
        bcs @x
        inc a
        sep #$20
        STAL UAT
        rep #$20
        tax
        pla
        sep #$20
        STALX UAT
        rep #$20
        plx
        rts
@x:     pla
        plx
        rts
; Text A (Laengenbyte + Zeichen, diese Bank) anhaengen
uA_s:   phx
        phy
        jsr yA_kb
        lda [LP2]
        and #$00FF
        STAL YASN
        ldy #1
@l:     tya
        dec a
        CMPL YASN
        bcs @e
        lda [LP2],y
        jsr uA_ch
        iny
        bra @l
@e:     ply
        plx
        rts
; Deutsch A / Englisch X
uA_sl:  ldy LANG
        beq @d
        txa
@d:     jmp uA_s
; Zahl A (16 Bit) mit mindestens X Stellen
uA_num: pha
        txa
        STAL YAND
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
        CMPL YAND
        bcs @o
        lda #0
        pha
        inx
        bra @z
@o:     pla
        clc
        adc #'0'
        jsr uA_ch
        dex
        bne @o
        rts
; Zahl A mit Tausenderpunkt (Deutsch) bzw. Komma (Englisch)
uA_numt:
        cmp #1000
        bcs @g
        ldx #0
        jmp uA_num
@g:     ldx #1000
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #0
        jsr uA_num
        lda #'.'
        ldx LANG
        beq @p
        lda #','
@p:     jsr uA_ch
        pla
        ldx #3
        jmp uA_num
uA_draw:
        lda #UAT
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_s2
        rts
uA_wid: lda #UAT
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_w2
        rts
; Puffer zentriert um X-Mitte A
uA_ctr: pha
        jsr uA_wid
        lsr
        eor #$FFFF
        sec
        adc 1,s
        sta SX
        pla
        jmp uA_draw
; Text A/X (Deutsch/Englisch) an SX = X5TX, SY = Y in Farbe BLACK
uA_at:  pha
        phx
        jsr uA_clr
        plx
        pla
        jsr uA_sl
        lda #BLACK
        CALL setcolor
        jmp uA_draw

; ---------- Zeichnen ----------
; Rechteck RX.. in Farbe A
yA_fill:
        CALL setcolor
        CALL fillrect
        rts
; Knopf an RX.. : A = 0 oben, 1 gedrueckt
yA_bev: pha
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
; Knopf mit Aufschrift UAT an RX..
yA_btn: lda #0
        jsr yA_bev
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
        jmp uA_ctr
; eingelassener Rahmen um RX..
yA_sunk:
        lda #DKGRAY
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        rts
; Kaestchen an RX/RY (9x9), A = 1 angekreuzt
yA_chk: pha
        lda #9
        sta RW
        sta RH
        lda #WHITE
        jsr yA_fill
        jsr yA_sunk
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
yA_bg:  sec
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
        jmp yA_fill

; ---------- Fenster ----------
; Fenster der Art A vorhanden? C=1, A = Nummer
yA_find:
        STAL YAFK
        lda #0
        STAL YAFI
@l:     LDAL YAFI
        cmp NWIN
        bcs @no
        CALL recaddr
        sta PB
        lda (PB)
        CMPL YAFK
        beq @y
        INCL YAFI
        bra @l
@y:     LDAL YAFI
        sec
        rts
@no:    clc
        rts
; Fenster Art A, Breite X, Hoehe Y oeffnen (oder nach vorn holen), mittig
yA_open:
        STAL YAFK
        txa
        STAL YAW
        tya
        STAL YAH
        LDAL YAFK
        jsr yA_find
        bcc @new
        pha
        CALL win_unmin
        pla
        CALL win_front
        CALL redraw_all
        clc
        rts
@new:   LDAL YAFK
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
        SBCL YAW
        lsr
        ldy #R_X
        sta (PB),y
        lda #186                ; ueber der Taskleiste mittig
        sec
        SBCL YAH
        bpl @y0
        lda #0
@y0:    lsr
@y:     ldy #R_Y
        sta (PB),y
        LDAL YAW
        ldy #R_W
        sta (PB),y
        LDAL YAH
        ldy #R_H
        sta (PB),y
        lda NWIN
        dec a
        CALL win_load
        CALL redraw_all
        clc
        rts
yA_close:
        CALL close_win
        rts

; ---------- Zufall (Xorshift, 16 Bit) ----------
yA_rnd: LDAL YARS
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
        STAL YARS
        ply
        rts
; Zufallszahl 0..A-1
yA_rndn:
        pha
        jsr yA_rnd
        plx
        CALL gdiv
        lda GMR
        rts


yA_kb:  sta LP2                 ; LP2 = A in dieser Bank
        phk
        phk
        pla
        and #$00FF
        sta LP2+2
        rts
yA_tok: .byte 2,79,75
yA_kb_s: .byte 3," KB"
YAN:    .res 2
YASN:   .res 2
YAND:   .res 2
YAFK:   .res 2
YAFI:   .res 2
YAW:    .res 2
YAH:    .res 2
YARS:   .res 2
UAT:    .res 100
