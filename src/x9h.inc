; ================================================================
; 2.1.83: Kopie der X5-Hilfsroutinen fuer die nach X8 verlegten
; Laufwerke/ScanDisk/Defragmentieren (drv.inc, scan.inc). Namen u9_/y9_.
; ================================================================
; ---------- GS/OS-Aufruf: A = Nummer, X = Parameterblock in dieser Bank ----------
y9_gsos:
        STAL Y9N
        phk
        phk
        pla
        and #$00FF
        pha
        phx
        LDAL Y9N
        pha
        CALL bz_io              ; 2.2.7: Zugriff zaehlen (Sanduhr)
        jsl $E100B0
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        rts

; ---------- Textpuffer U9T (Laengenbyte + Zeichen) ----------
u9_clr: lda #0
        sep #$20
        STAL U9T
        rep #$20
        rts
u9_ch:  phx
        and #$00FF
        pha
        LDAL U9T
        and #$00FF
        cmp #96
        bcs @x
        inc a
        sep #$20
        STAL U9T
        rep #$20
        tax
        pla
        sep #$20
        STALX U9T
        rep #$20
        plx
        rts
@x:     pla
        plx
        rts
; Text A (Laengenbyte + Zeichen, diese Bank) anhaengen
u9_s:   phx
        phy
        jsr y9_kb
        lda [LP2]
        and #$00FF
        STAL Y9SN
        ldy #1
@l:     tya
        dec a
        CMPL Y9SN
        bcs @e
        lda [LP2],y
        jsr u9_ch
        iny
        bra @l
@e:     ply
        plx
        rts
; Deutsch A / Englisch X
u9_sl:  ldy LANG
        beq @d
        txa
@d:     jmp u9_s
; Zahl A (16 Bit) mit mindestens X Stellen
u9_num: pha
        txa
        STAL Y9ND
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
        CMPL Y9ND
        bcs @o
        lda #0
        pha
        inx
        bra @z
@o:     pla
        clc
        adc #'0'
        jsr u9_ch
        dex
        bne @o
        rts
; Zahl A mit Tausenderpunkt (Deutsch) bzw. Komma (Englisch)
u9_numt:
        cmp #1000
        bcs @g
        ldx #0
        jmp u9_num
@g:     ldx #1000
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #0
        jsr u9_num
        lda #'.'
        ldx LANG
        beq @p
        lda #','
@p:     jsr u9_ch
        pla
        ldx #3
        jmp u9_num
u9_draw:
        lda #U9T
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_s2
        rts
u9_wid: lda #U9T
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_w2
        rts
; Puffer zentriert um X-Mitte A
u9_ctr: pha
        jsr u9_wid
        lsr
        eor #$FFFF
        sec
        adc 1,s
        sta SX
        pla
        jmp u9_draw
; Text A/X (Deutsch/Englisch) an SX = X5TX, SY = Y in Farbe BLACK
u9_at:  pha
        phx
        jsr u9_clr
        plx
        pla
        jsr u9_sl
        lda #BLACK
        CALL setcolor
        jmp u9_draw

; ---------- Zeichnen ----------
; Rechteck RX.. in Farbe A
y9_fill:
        CALL setcolor
        CALL fillrect
        rts
; Knopf an RX.. : A = 0 oben, 1 gedrueckt
y9_bev: pha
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
; Knopf mit Aufschrift U9T an RX..
y9_btn: lda #0
        jsr y9_bev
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
        jmp u9_ctr
; eingelassener Rahmen um RX..
y9_sunk:
        lda #DKGRAY
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        rts
; Kaestchen an RX/RY (9x9), A = 1 angekreuzt
y9_chk: pha
        lda #9
        sta RW
        sta RH
        lda #WHITE
        jsr y9_fill
        jsr y9_sunk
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
y9_bg:  sec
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
        jmp y9_fill

; ---------- Fenster ----------
; Fenster der Art A vorhanden? C=1, A = Nummer
y9_find:
        STAL Y9FK
        lda #0
        STAL Y9FI
@l:     LDAL Y9FI
        cmp NWIN
        bcs @no
        CALL recaddr
        sta PB
        lda (PB)
        CMPL Y9FK
        beq @y
        INCL Y9FI
        bra @l
@y:     LDAL Y9FI
        sec
        rts
@no:    clc
        rts
; Fenster Art A, Breite X, Hoehe Y oeffnen (oder nach vorn holen), mittig
y9_open:
        STAL Y9FK
        txa
        STAL Y9W
        tya
        STAL Y9H
        LDAL Y9FK
        jsr y9_find
        bcc @new
        pha
        CALL win_unmin
        pla
        CALL win_front
        CALL redraw_all
        clc
        rts
@new:   LDAL Y9FK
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
        SBCL Y9W
        lsr
        ldy #R_X
        sta (PB),y
        lda #186                ; ueber der Taskleiste mittig
        sec
        SBCL Y9H
        bpl @y0
        lda #0
@y0:    lsr
@y:     ldy #R_Y
        sta (PB),y
        LDAL Y9W
        ldy #R_W
        sta (PB),y
        LDAL Y9H
        ldy #R_H
        sta (PB),y
        lda NWIN
        dec a
        CALL win_load
        CALL redraw_all
        clc
        rts
y9_close:
        CALL close_win
        rts

; ---------- Zufall (Xorshift, 16 Bit) ----------
y9_rnd: LDAL Y9RS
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
        STAL Y9RS
        ply
        rts
; Zufallszahl 0..A-1
y9_rndn:
        pha
        jsr y9_rnd
        plx
        CALL gdiv
        lda GMR
        rts


y9_kb:  sta LP2                 ; LP2 = A in dieser Bank
        phk
        phk
        pla
        and #$00FF
        sta LP2+2
        rts
y9_tok: .byte 2,79,75
y9_kb_s: .byte 3," KB"
Y9N:    .res 2
Y9SN:   .res 2
Y9ND:   .res 2
Y9FK:   .res 2
Y9FI:   .res 2
Y9W:    .res 2
Y9H:    .res 2
Y9RS:   .res 2
U9T:    .res 100
