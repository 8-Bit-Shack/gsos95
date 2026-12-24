; ================================================================
; GS/OS95: Bildschirmschoner "3D-Labyrinth" (XCODE4, wie bei Windows 95)
; Zufaelliges Labyrinth (Tiefensuche), ein Wanderer folgt der rechten Wand.
; Die Sicht wird wie bei alten Rollenspielen aus Tiefenstufen gebaut:
; Decke, Boden, Seitenwaende als Trapeze, Stirnwand als Rechteck, je
; Stufe dunkler. Gezeichnet wird byteweise (2 Punkte) direkt in $E12000.
; Ende bei Taste, Klick oder Mausbewegung (wie das Linienspiel).
; ================================================================
MZ_W    = 21                    ; Gitter (10 x 7 Zellen)
MZ_H    = 15
        .pushseg
        .segment "BSS"
MZX:    .res 2
MZY:    .res 2
MZD:    .res 2                  ; 0 N, 1 O, 2 S, 3 W
MZT:    .res 2
MZT2:   .res 2
MZCX:   .res 2
MZCY:   .res 2
MZDP:   .res 2                  ; Tiefe
MZXA:   .res 2
MZXE:   .res 2
MZYA:   .res 2
MZYE:   .res 2
MZC:    .res 2
MZYF:   .res 2                  ; y oben (8.8)
MZYS:   .res 2                  ; Schritt je Spalte (8.8, mit Vorzeichen)
MZSP:   .res 2
MZW:    .res 2
MZTOP:  .res 2
MZCB:   .res 2
        .popseg

xf_ss_maze:
        CALL cur_hide
        ldx #$1E                ; eigene Palette 0
@pal:   TBL mz_pal
        sta f:$E19E00,x
        dex
        dex
        bpl @pal
        ldx #198
@scb:   lda #0
        sta f:$E19D00,x
        dex
        dex
        bpl @scb
        lda EVREC+12
        sta MYSV
        lda EVREC+10
        sta MYSV+2
        eor #$3C5A
        ora #1
        sta MYR
        jsr mz_gen
        lda #1
        sta MZX
        sta MZY
        lda #1                  ; nach Osten
        sta MZD
@loop:  jsr mz_view
        ldx #14                 ; ein Viertelsekunde je Schritt
@w:     phx
        CALL waitvbl
        jsr mz_ev
        plx
        bcs @end
        dex
        bne @w
        jsr mz_walk
        bra @loop
@end:   JSLF xf_set_palettes
        CALL desktop_scb
        CALL orgr
        CALL redraw_all
        CALL cur_show
        rtl
; Taste, Klick, Maus bewegt? C=1
mz_ev:  pha
        pea $002A
        pea $0000
        lda EVPTR
        pha
        TOOL $0A06              ; GetNextEvent
        CALL bz_ok              ; 2.2.6: wartet auf Eingabe, keine Sanduhr
        pla
        bne @y
        lda EVREC+12
        cmp MYSV
        bne @y
        lda EVREC+10
        cmp MYSV+2
        bne @y
        clc
        rts
@y:     sec
        rts

; ---------- Labyrinth erzeugen ----------
; Gitterwert: 1 Wand, 0 frei
mz_gen: ldx #0
        lda #$0101
@f:     STALX MZG
        inx
        inx
        cpx #MZ_W*MZ_H+1
        bcc @f
        lda #1
        sta MZCX
        sta MZCY
        jsr mz_set0
        stz MZSP
        jsr mz_push
@nx:    lda MZSP                ; Stapel leer: fertig
        bne *+3
        rts
        jsr mz_peek
        jsr my_rnd              ; zufaellige Startrichtung, alle vier probieren
        and #3
        sta MZT2
        ldx #4
@try:   phx
        lda MZT2
        jsr mz_vec              ; MZXA/MZYA = Richtung
        lda MZCX
        clc
        adc MZXA
        clc
        adc MZXA
        sta MZXE
        lda MZCY
        clc
        adc MZYA
        clc
        adc MZYA
        sta MZYE
        lda MZXE                ; im Gitter?
        beq @no
        cmp #MZ_W-1
        bcs @no
        lda MZYE
        beq @no
        cmp #MZ_H-1
        bcs @no
        ldx MZXE
        ldy MZYE
        jsr mz_at
        beq @no                 ; schon besucht
        lda MZCX                ; Wand dazwischen weg
        clc
        adc MZXA
        tax
        lda MZCY
        clc
        adc MZYA
        tay
        jsr mz_put0
        lda MZXE
        sta MZCX
        lda MZYE
        sta MZCY
        jsr mz_set0
        jsr mz_push
        plx
        bra @nx
@no:    lda MZT2
        inc a
        and #3
        sta MZT2
        plx
        dex
        bne @try
        dec MZSP                ; Sackgasse: zurueck
        dec MZSP
        brl @nx
mz_push:
        ldx MZSP
        lda MZCY
        xba
        ora MZCX
        STALX MZSTK
        inx
        inx
        stx MZSP
        rts
mz_peek:
        ldx MZSP
        dex
        dex
        LDALX MZSTK
        pha
        and #$00FF
        sta MZCX
        pla
        xba
        and #$00FF
        sta MZCY
        rts
mz_set0:
        ldx MZCX
        ldy MZCY
mz_put0:
        jsr mz_idx
        sep #$20
        lda #0
        STALX MZG
        rep #$20
        rts
; Feld X/Y -> A (1 Wand, ausserhalb auch Wand), Z gesetzt wenn frei
mz_at:  cpx #MZ_W
        bcs @w
        cpy #MZ_H
        bcs @w
        jsr mz_idx
        LDALX MZG
        and #$00FF
        rts
@w:     lda #1
        rts
; X/Y -> X = Index
mz_idx: stx MZT
        tya
        asl
        asl
        sta MZW                 ; y*4
        asl
        asl                     ; y*16
        clc
        adc MZW
        sty MZW
        clc
        adc MZW                 ; y*21
        clc
        adc MZT
        tax
        rts
; Richtung A -> MZXA/MZYA
mz_vec: and #3
        asl
        tax
        TBL mz_dx
        sta MZXA
        TBL mz_dy
        sta MZYA
        rts

; ---------- Gehen: rechte Hand an der Wand ----------
mz_walk:
        lda MZD                 ; rechts frei? drehen und gehen
        inc a
        jsr mz_free
        bcc @f
        lda MZD
        inc a
        and #3
        sta MZD
        bra @go
@f:     lda MZD                 ; geradeaus frei? gehen
        jsr mz_free
        bcs @go
        lda MZD                 ; sonst links drehen (ohne Schritt)
        dec a
        and #3
        sta MZD
        rts
@go:    lda MZD
        jsr mz_vec
        lda MZX
        clc
        adc MZXA
        sta MZX
        lda MZY
        clc
        adc MZYA
        sta MZY
        rts
; Nachbar in Richtung A frei? C=1
mz_free:
        jsr mz_vec
        lda MZX
        clc
        adc MZXA
        tax
        lda MZY
        clc
        adc MZYA
        tay
        jsr mz_at
        bne @n
        sec
        rts
@n:     clc
        rts

; ---------- Sicht ----------
mz_view:
        lda #$1111              ; Decke
        ldx #0
@c:     sta f:$E12000,x
        inx
        inx
        cpx #160*100
        bcc @c
        lda #$2222              ; Boden
@b:     sta f:$E12000,x
        inx
        inx
        cpx #32000
        bcc @b
        lda MZX
        sta MZCX
        lda MZY
        sta MZCY
        stz MZDP
@d:     ldx MZCX                ; Stirnwand?
        ldy MZCY
        jsr mz_at
        beq @open
        ldx MZDP                ; Rechteck auf Stufe MZDP
        jsr mz_lr
        lda MZDP
        asl
        tax
        TBL mz_hh
        eor #$FFFF
        sec
        adc #100
        sta MZYA
        sta MZYE
        lda MZDP
        jsr mz_shade
        jsr mz_trap
        rts
@open:  lda MZDP
        cmp #5
        bcc @sides
        ldx #6                  ; ganz hinten: dunkel
        jsr mz_lr
        lda #92
        sta MZYA
        sta MZYE
        lda #0
        sta MZC
        jmp mz_trap
@sides: lda MZD                 ; links
        dec a
        jsr mz_side
        lda MZD                 ; rechts
        inc a
        jsr mz_side
        lda MZD                 ; eine Stufe weiter
        jsr mz_vec
        lda MZCX
        clc
        adc MZXA
        sta MZCX
        lda MZCY
        clc
        adc MZYA
        sta MZCY
        inc MZDP
        brl @d
; Spalten der Stufe X: MZXA (links) / MZXE (rechts, ausschliesslich)
mz_lr:  txa
        asl
        tax
        TBL mz_bl
        sta MZXA
        TBL mz_br
        sta MZXE
        rts
; Farbe fuer Stufe A
mz_shade:
        cmp #6
        bcc @s
        lda #6
@s:     clc
        adc #3
        sta MZC
        rts
; Seite in Richtung A der Zelle MZCX/MZCY auf Stufe MZDP
mz_side:
        and #3
        sta MZT2
        jsr mz_vec
        lda MZCX
        clc
        adc MZXA
        tax
        lda MZCY
        clc
        adc MZYA
        tay
        jsr mz_at
        sta MZW                 ; 1 Wand
        lda MZDP
        asl
        tax
        TBL mz_hh
        sta MZYA                ; Hoehen vorn / hinten
        TBL mz_hh+2
        sta MZYE
        lda MZDP                ; Spalten vorn / hinten
        asl
        tax
        lda MZT2                ; links oder rechts?
        cmp MZD
        bne *+5                  ; (nie)
        jmp @r
        lda MZD
        inc a
        and #3
        cmp MZT2
        beq @right
        TBL mz_bl               ; links: von vorn nach hinten
        sta MZXA
        TBL mz_bl+2
        sta MZXE
        bra @h
@right: TBL mz_br+2             ; rechts: von hinten nach vorn
        sta MZXA
        TBL mz_br
        sta MZXE
        lda MZYA                ; Hoehen tauschen
        pha
        lda MZYE
        sta MZYA
        pla
        sta MZYE
@h:     lda MZW
        beq @gap
        lda MZYA                ; Wand: Trapez
        eor #$FFFF
        sec
        adc #100
        sta MZYA
        lda MZYE
        eor #$FFFF
        sec
        adc #100
        sta MZYE
        lda MZDP
        jsr mz_shade
        jmp mz_trap
@gap:   lda MZDP                ; Durchgang: Wand dahinter (eine Stufe tiefer)
        inc a
        asl
        tax
        TBL mz_hh
        eor #$FFFF
        sec
        adc #100
        sta MZYA
        sta MZYE
        lda MZDP
        inc a
        jsr mz_shade
        jmp mz_trap
@r:     rts

; Spalten MZXA..MZXE-1, oben von MZYA (bei MZXA) bis MZYE (bei MZXE),
; unten spiegelbildlich (199-oben), Farbe MZC; erste Spalte schwarz (Kante)
mz_trap:
        lda MZXE
        sec
        sbc MZXA
        bne *+3
        rts
        sta MZW                 ; Spalten
        lda MZYE                ; Schritt = (ye-ya)*256 / Spalten
        sec
        sbc MZYA
        php
        bpl @p
        eor #$FFFF
        inc a
@p:     xba
        and #$FF00
        ldx MZW
        CALL gdiv
        plp
        bpl @p2
        eor #$FFFF
        inc a
@p2:    sta MZYS
        lda MZYA
        xba
        and #$FF00
        ora #$0080
        sta MZYF
        lda MZC                 ; Farbbyte
        and #$000F
        sta MZT
        asl
        asl
        asl
        asl
        ora MZT
        sta MZT
        lda MZXA
        sta MZT2                ; Spalte
@col:   lda MZYF                ; oben
        xba
        and #$00FF
        cmp #100
        bcs @nx
        sta MZTOP
        ldx #160                ; Adresse = oben*160 + Spalte
        CALL gmul
        clc
        adc MZT2
        tax
        lda #200                ; Zeilen = 200 - 2*oben
        sec
        sbc MZTOP
        sec
        sbc MZTOP
        tay
        lda MZT                 ; erste Spalte: Kante (schwarz)
        sta MZCB
        lda MZT2
        cmp MZXA
        bne @v
        stz MZCB
@v:     sep #$20
        lda MZCB
        sta f:$E12000,x
        rep #$20
        txa
        clc
        adc #160
        tax
        dey
        bne @v
@nx:    lda MZYF
        clc
        adc MZYS
        sta MZYF
        inc MZT2
        lda MZT2
        cmp MZXE
        bcc @col
        rts

; Spaltengrenzen (Bytes) und halbe Hoehen je Stufe 0..7
mz_bl:  .word 0, 32, 51, 62, 68, 72, 75, 77
mz_br:  .word 160, 128, 109, 98, 92, 88, 85, 83
mz_hh:  .word 100, 60, 36, 22, 14, 9, 6, 4
mz_dx:  .word 0, 1, 0, $FFFF
mz_dy:  .word $FFFF, 0, 1, 0
mz_pal: .word $0000,$0333,$0532,$0D85,$0B63,$0952,$0742,$0532,$0321,$0211
        .word $0000,$0000,$0000,$0000,$0000,$0FFF
MZG:    .res MZ_W*MZ_H+2
MZSTK:  .res 2*80
