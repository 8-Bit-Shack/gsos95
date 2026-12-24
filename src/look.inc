; ================================================================
; GS/OS95 2.4.0: Aussehen (Bank X11)
; ================================================================
; ---------- Titelleiste mit gerastertem Verlauf ----------
; Flaeche RX,RY,RW,RH; ACTW = Grundfarbe (NAVY aktiv, DKGRAY inaktiv). Links die
; Grundfarbe, nach rechts in Viertelstufen (2 x 2 geordnetes Raster) zur Partnerfarbe:
; aktiv TGP (xf_tgpick: die Standardfarbe, die einer helleren Titelfarbe am naechsten
; ist), inaktiv die Flaechenfarbe bis zur Haelfte.
xf_tgrad:
        lda RX
        STAL TGX
        STAL TGX0
        lda RY
        STAL TGY
        lda RW
        STAL TGW
        lda RH
        STAL TGH
        lda ACTW
        STAL TGC
        cmp #NAVY
        bne @in
        LDAL TGP
        STAL TGQ
        lda #tg_act-tg_tab
        bra @go
@in:    lda #GRAY
        STAL TGQ
        lda #tg_ina-tg_tab
@go:    STAL TGI
        LDAL TGW
        lsr
        lsr
        lsr
        STAL TGS                ; ein Achtel der Breite
        LDAL TGQ
        CMPL TGC
        bne @z
        LDAL TGC                ; keine Partnerfarbe: einfarbig
        CALL setcolor
        CALL fillrect
        rtl
@z:     LDAL TGI                ; naechste Zone: Achtel, Stufe (0 Achtel = Rest bis zum Rand)
        tax
        LDALX tg_tab
        and #$00FF
        STAL TGN
        LDALX tg_tab+1
        and #$00FF
        STAL TGK
        LDAL TGN
        bne @w
        LDAL TGX0               ; letzte Zone
        clc
        ADCL TGW
        sec
        SBCL TGX
        bra @ww
@w:     tax
        lda #0
@m:     clc
        ADCL TGS
        dex
        bne @m
@ww:    STAL TGZW
        cmp #0
        bne *+5
        jmp @nx
        LDAL TGK
        beq @sol
        cmp #4
        bne @ras
        LDAL TGQ
        bra @so2
@sol:   LDAL TGC
@so2:   pha
        jsr tg_rect
        LDAL TGH
        sta RH
        pla
        CALL setcolor
        CALL fillrect
        bra @nx
@ras:   lda #0                  ; Zeile fuer Zeile
        STAL TGR
@rl:    LDAL TGR
        CMPL TGH
        bcs @nx
        jsr tg_rect
        lda RY
        clc
        ADCL TGR
        sta RY
        lda #1
        sta RH
        LDAL TGC
        CALL setcolor           ; Randpunkte in der Grundfarbe
        LDAL TGK                ; Muster: (Stufe - 1) * 2 + Zeile gerade/ungerade
        dec a
        asl
        STAL TGT
        lda RY
        and #1
        clc
        ADCL TGT
        tax
        LDALX tg_pat
        and #$00FF
        jsr tg_byte
        sta COLBYTE
        CALL fillrect
        LDAL TGR
        inc a
        STAL TGR
        bra @rl
@nx:    LDAL TGX
        clc
        ADCL TGZW
        STAL TGX
        LDAL TGN
        beq @d
        LDAL TGI
        inc a
        inc a
        STAL TGI
        jmp @z
@d:     LDAL TGX0
        sta RX
        LDAL TGY
        sta RY
        LDAL TGW
        sta RW
        LDAL TGH
        sta RH
        rtl
tg_rect:
        LDAL TGX
        sta RX
        LDAL TGY
        sta RY
        LDAL TGZW
        sta RW
        rts
; A = Muster (Bit 1 = linker Punkt in der Partnerfarbe, Bit 0 = rechter) -> Farbbyte
tg_byte:
        STAL TGT
        and #2
        beq @lc
        LDAL TGQ
        bra @l
@lc:    LDAL TGC
@l:     asl
        asl
        asl
        asl
        STAL TGT+2
        LDAL TGT
        and #1
        beq @rc
        LDAL TGQ
        bra @r
@rc:    LDAL TGC
@r:     ORAL TGT+2
        and #$00FF
        rts
; Zonen: (Achtel der Breite, Stufe 0..4), letzte Zone mit 0 Achteln = Rest
tg_tab:
tg_act: .byte 2,0, 2,1, 2,2, 1,3, 0,4
tg_ina: .byte 4,0, 2,1, 0,2
; Muster je Stufe 1..3 fuer gerade / ungerade Zeilen (geordnetes Raster 0 2 / 3 1)
tg_pat: .byte %10,%00, %10,%01, %11,%01
; Partnerfarbe waehlen (nach jedem Farbschema): die Standardfarbe 1..11, die der um
; drei Viertel aufgehellten Titelfarbe am naechsten liegt
xf_tgpick:
        lda palettes+NAVY*2
        STAL TGT
        ldx #0                  ; Ziel je Kanal: c * 7 / 4, hoechstens 15
@ch:    LDAL TGT
        and #$000F
        STAL TGZW
        asl
        asl
        asl
        sec
        SBCL TGZW
        lsr
        lsr
        cmp #16
        bcc *+5
        lda #15
        STALX TGV
        LDAL TGT
        lsr
        lsr
        lsr
        lsr
        STAL TGT
        inx
        inx
        cpx #6
        bcc @ch
        lda #$7FFF
        STAL TGS
        lda #1
        STAL TGI
@c:     LDAL TGI
        asl
        tax
        lda palettes,x
        STAL TGT
        lda #0
        STAL TGN
        ldx #0
@d:     LDAL TGT                ; Summe der Abstaende je Kanal
        and #$000F
        sec
        SBCLX TGV
        bpl @ps
        eor #$FFFF
        inc a
@ps:    clc
        ADCL TGN
        STAL TGN
        LDAL TGT
        lsr
        lsr
        lsr
        lsr
        STAL TGT
        inx
        inx
        cpx #6
        bcc @d
        LDAL TGN
        CMPL TGS
        bcs @n
        STAL TGS
        LDAL TGI
        STAL TGP
@n:     LDAL TGI
        inc a
        STAL TGI
        cmp #12
        bcc @c
        rtl
; ---------- Fenster-Animation: wandernde Rahmen ----------
; A = Art: 0 auf (vom Mauszeiger), 1 zu (zur Fenstermitte), 2 zum Taskleisten-Knopf,
; 3 vom Knopf (X = linke Kante des Knopfs). Fenster in UL,UT,UR,UB. Sieben Zwischen-
; rahmen, je ein Bild lang, per XOR direkt im Bildspeicher (danach unveraendert).
AN_N = 8
xf_anim:
        STAL ANM
        txa
        STAL ANTX
        jsr lk_wsnd
        LDAL ANM                ; 2.4.2: beim Schliessen die Lage merken
        cmp #1
        bne *+5
        jsr lk_wsave
        lda LKF
        and #1
        beq *+3
        rtl
        inc CURLK               ; 2.4.1: die Sanduhr malt nicht in die Rahmen hinein
        JSLF xf_bz_ovoff
        jsr an_run
        dec CURLK
        rtl
; 2.4.4: Maximieren / Wiederherstellen - Rahmen von der alten Flaeche (UL..UB) zur neuen
; (PB = Fenstersatz mit der neuen Lage); aus toggle_max
xf_zoom:
        lda LKF
        and #1
        beq *+3
        rtl
        lda UL
        STAL ANA
        lda UT
        STAL ANA+2
        lda UR
        dec a
        STAL ANA+4
        lda UB
        dec a
        STAL ANA+6
        ldy #R_X
        lda (PB),y
        STAL ANB
        ldy #R_W
        clc
        adc (PB),y
        dec a
        STAL ANB+4
        ldy #R_Y
        lda (PB),y
        STAL ANB+2
        ldy #R_H
        clc
        adc (PB),y
        dec a
        STAL ANB+6
        lda #5
        STAL ANM
        lda PB
        pha
        inc CURLK
        JSLF xf_bz_ovoff
        jsr an_go
        dec CURLK
        pla
        sta PB
        rtl
an_run:
        lda UL
        STAL ANB
        lda UT
        STAL ANB+2
        lda UR
        dec a
        STAL ANB+4
        lda UB
        dec a
        STAL ANB+6
        LDAL ANM
        cmp #2
        bcs @tb
        cmp #0
        bne @mid
        lda MX
        STAL ANA
        STAL ANA+4
        lda MY
        STAL ANA+2
        STAL ANA+6
        bra @go
@mid:   lda UL
        clc
        adc UR
        cmp #$8000
        ror
        STAL ANA
        STAL ANA+4
        lda UT
        clc
        adc UB
        lsr
        STAL ANA+2
        STAL ANA+6
        bra @go
@tb:    LDAL ANTX
        STAL ANA
        clc
        adc TBWV
        sec
        sbc #3
        STAL ANA+4
        lda #188
        STAL ANA+2
        lda #197
        STAL ANA+6
@go:
an_go:  lda #1
        STAL ANS
@st:    LDAL ANS                ; Anteil t: wachsend (0, 3, 5) oder schrumpfend (1, 2)
        STAL ANT
        LDAL ANM
        beq @t1
        cmp #3
        beq @t1
        cmp #5
        beq @t1
        lda #AN_N
        sec
        SBCL ANS
        STAL ANT
@t1:    ldx #0
@co:    LDALX ANB               ; A + (B - A) * t / 8
        sec
        SBCLX ANA
        STAL ANDF
        LDAL ANT
        tay
        lda #0
@mu:    clc
        ADCL ANDF
        dey
        bne @mu
        cmp #$8000
        ror
        cmp #$8000
        ror
        cmp #$8000
        ror
        clc
        ADCLX ANA
        STALX ANR
        inx
        inx
        cpx #8
        bcc @co
        ldx #0                  ; auf den Bildschirm begrenzen
@cl:    LDALX ANR
        bpl *+5
        lda #0
        cmp #320
        bcc *+5
        lda #319
        STALX ANR
        LDALX ANR+2
        bpl *+5
        lda #0
        cmp #200
        bcc *+5
        lda #199
        STALX ANR+2
        inx
        inx
        inx
        inx
        cpx #8
        bcc @cl
        jsr an_frame
        CALL waitvbl
        jsr an_frame
        LDAL ANS
        inc a
        STAL ANS
        cmp #AN_N
        bcs *+5
        jmp @st
        rts
; Rahmen ANR (x0,y0,x1,y1) invertieren: waagrecht eine Zeile, senkrecht zwei Punkte
an_frame:
        LDAL ANR+2
        jsr an_hl
        LDAL ANR+6
        CMPL ANR+2
        beq @nv
        jsr an_hl
        LDAL ANR+2
        inc a
@v:     STAL ANY
        CMPL ANR+6
        bcs @nv
        jsr an_row
        STAL ANDF
        LDAL ANR
        lsr
        STAL ANXL
        clc
        ADCL ANDF
        tax
        sep #$20
        lda f:$E12000,x
        eor #$FF
        sta f:$E12000,x
        rep #$20
        LDAL ANR+4
        lsr
        CMPL ANXL
        beq @sk
        clc
        ADCL ANDF
        tax
        sep #$20
        lda f:$E12000,x
        eor #$FF
        sta f:$E12000,x
        rep #$20
@sk:    LDAL ANY
        inc a
        bra @v
@nv:    rts
; Zeile A waagrecht von x0 bis x1
an_hl:  STAL ANY
        jsr an_row
        STAL ANDF
        LDAL ANR+4
        lsr
        STAL ANXL
        LDAL ANR
        lsr
        tay
        clc
        ADCL ANDF
        tax
        sep #$20
@l:     lda f:$E12000,x
        eor #$FF
        sta f:$E12000,x
        inx
        iny
        rep #$20
        tya
        CMPL ANXL
        sep #$20
        bcc @l
        beq @l
        rep #$20
        rts
; ANY * 160 -> A
an_row: LDAL ANY
        asl
        asl
        asl
        asl
        asl
        STAL ANDF
        asl
        asl
        clc
        ADCL ANDF
        rts
ANM:    .res 2
ANTX:   .res 2
ANS:    .res 2
ANT:    .res 2
ANDF:   .res 2
ANY:    .res 2
ANXL:   .res 2
ANA:    .res 8
ANB:    .res 8
ANR:    .res 8
; ---------- Rollbalken (senkrecht) ----------
; Angaben in QSBPX/QSBPY (linke obere Ecke, Fensterkoordinaten), QSBPH (Hoehe), QSBPN
; (Eintraege), QSBPR (sichtbare Zeilen), QSBPT (oberste Zeile). xf_sb_draw zeichnet Pfeile,
; gerasterte Spur und Schieber; xf_sb_click wertet einen Klick aus (C=1: getroffen,
; QSBPT neu): Pfeile eine Zeile, Spur eine Seite, Schieber ziehen.
SB_W  = 14
SB_BH = 12
sb_geom:
        LDAL QSBPY
        clc
        adc #SB_BH
        STAL QSBTY0
        LDAL QSBPH
        sec
        sbc #SB_BH*2
        STAL QSBTL
        lda #0
        STAL QSBTH
        LDAL QSBPN
        sec
        SBCL QSBPR
        bcs *+5
        lda #0
        STAL QSBMAX
        cmp #0
        bne *+3
        rts
        LDAL QSBPR               ; Schieberhoehe = Spur * Zeilen / Eintraege, mindestens 8
        tax
        LDAL QSBTL
        CALL gmul
        pha
        LDAL QSBPN
        tax
        pla
        CALL gdiv
        cmp #8
        bcs *+5
        lda #8
        STAL QSBTH
        LDAL QSBPT
        CMPL QSBMAX
        bcc *+6
        LDAL QSBMAX
        tax
        LDAL QSBTL
        sec
        SBCL QSBTH
        CALL gmul
        pha
        LDAL QSBMAX
        tax
        pla
        CALL gdiv
        clc
        ADCL QSBTY0
        STAL QSBTP
        rts
sb_raise:
        lda #GRAY
        CALL setcolor
        CALL fillrect
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        CALL bevel
        inc RX
        inc RY
        dec RW
        dec RW
        dec RH
        dec RH
        lda #GRAY
        sta C1
        lda #DKGRAY
        sta C2
        CALL bevel
        rts
; Pfeilknopf bei QSBPX, RY = A; X = 0 hoch, 1 runter
sb_arrow:
        STAL QSBBY
        txa
        STAL QSBDN
        LDAL QSBPX
        sta RX
        LDAL QSBBY
        sta RY
        lda #SB_W
        sta RW
        lda #SB_BH
        sta RH
        jsr sb_raise
        lda #BLACK
        CALL setcolor
        lda #0
        STAL QSBI
@l:     LDAL QSBI                ; drei Zeilen: 2, 4, 6 Punkte breit (runter: umgekehrt)
        tax
        LDAL QSBDN
        beq @u
        txa
        eor #$FFFF
        clc
        adc #3
        tax
@u:     txa
        asl
        clc
        adc #2
        sta RW
        txa
        eor #$FFFF
        sec
        adc #6
        clc
        ADCL QSBPX
        sta RX
        LDAL QSBBY
        clc
        adc #4
        clc
        ADCL QSBI
        sta RY
        lda #1
        sta RH
        CALL fillrect
        LDAL QSBI
        inc a
        STAL QSBI
        cmp #3
        bcc @l
        rts
xf_sb_draw:
        jsr sb_geom
        LDAL QSBPX               ; Spur: Raster grau / weiss
        sta RX
        LDAL QSBTY0
        sta RY
        lda #SB_W
        sta RW
        LDAL QSBTL
        sta RH
        lda #GRAY*16+WHITE
        jsr lk_ras
        LDAL QSBPY
        ldx #0
        jsr sb_arrow
        LDAL QSBPY
        clc
        ADCL QSBPH
        sec
        sbc #SB_BH
        ldx #1
        jsr sb_arrow
        LDAL QSBTH
        beq @r
        LDAL QSBPX
        sta RX
        LDAL QSBTP
        sta RY
        lda #SB_W
        sta RW
        LDAL QSBTH
        sta RH
        jsr sb_raise
@r:     rtl
xf_sb_click:
        jsr sb_geom
        LDAL QSBPX
        sta RX
        LDAL QSBPY
        sta RY
        lda #SB_W
        sta RW
        LDAL QSBPH
        sta RH
        CALL inrect
        bcs @in
        clc
        rtl
@in:    CALL lmy
        STAL QSBMY
        LDAL QSBPT               ; ab hier mit der begrenzten obersten Zeile
        CMPL QSBMAX
        bcc *+6
        LDAL QSBMAX
        STAL QSBPT
        LDAL QSBMY
        CMPL QSBTY0
        bcs @n1
        LDAL QSBPT               ; Pfeil hoch
        beq @hit
        dec a
        bra @set
@n1:    LDAL QSBTY0
        clc
        ADCL QSBTL
        STAL QSBI
        LDAL QSBMY
        CMPL QSBI
        bcc @n2
        LDAL QSBPT               ; Pfeil runter
        inc a
        bra @set
@n2:    LDAL QSBTH
        beq @hit
        LDAL QSBMY
        CMPL QSBTP
        bcs @n3
        LDAL QSBPT               ; Spur oberhalb: Seite zurueck
        sec
        SBCL QSBPR
        bcs @set
        lda #0
        bra @set
@n3:    LDAL QSBTP
        clc
        ADCL QSBTH
        STAL QSBI
        LDAL QSBMY
        CMPL QSBI
        bcc @drag
        LDAL QSBPT               ; Spur unterhalb: Seite vor
        clc
        ADCL QSBPR
@set:   CMPL QSBMAX
        bcc *+6
        LDAL QSBMAX
        STAL QSBPT
@hit:   sec
        rtl
@drag:  LDAL QSBMY
        sec
        SBCL QSBTP
        STAL QSBGR
        LDAL QSBTP
        STAL QSBCUR
        jsr sb_inv
@dl:    pea $0000
        pea $FFFF
        pea $0000
        lda EVPTR
        pha
        TOOL $0A06              ; GetNextEvent
        CALL bz_ok
        pla
        lda EVREC
        cmp #2                  ; mouseUp
        beq @up
        lda EVREC+10
        sec
        sbc DYO
        sec
        SBCL QSBGR
        bmi @lo
        CMPL QSBTY0
        bcs @c1
@lo:    LDAL QSBTY0
@c1:    STAL QSBI
        LDAL QSBTY0
        clc
        ADCL QSBTL
        sec
        SBCL QSBTH
        CMPL QSBI
        bcc @c2
        LDAL QSBI
@c2:    CMPL QSBCUR
        beq @dl
        pha
        jsr sb_inv
        pla
        STAL QSBCUR
        jsr sb_inv
        bra @dl
@up:    jsr sb_inv
        lda #1                  ; 2.4.1: Taste ist schon los (xf_sb_hold)
        STAL QSBUP
        LDAL QSBTL               ; Zeile = (Lage * Maximum + Weg / 2) / Weg
        sec
        SBCL QSBTH
        STAL QSBI
        bne *+5
        jmp @hit
        LDAL QSBMAX
        tax
        LDAL QSBCUR
        sec
        SBCL QSBTY0
        CALL gmul
        pha
        LDAL QSBI
        lsr
        STAL QSBMY
        pla
        clc
        ADCL QSBMY
        pha
        LDAL QSBI
        tax
        pla
        CALL gdiv
        jmp @set
; Schieber bei QSBCUR invertieren (Bildschirm: + DXO / DYO)
sb_inv: LDAL QSBPX
        clc
        adc DXO
        inc a
        bmi @r
        cmp #320-SB_W
        bcs @r
        lsr
        STAL QSBIX
        LDAL QSBTH
        STAL QSBIH
        LDAL QSBCUR
        clc
        adc DYO
        STAL ANY
@l:     LDAL ANY
        cmp #200
        bcs @n
        jsr an_row
        clc
        ADCL QSBIX
        tax
        ldy #6
        sep #$20
@b:     lda f:$E12000,x
        eor #$FF
        sta f:$E12000,x
        inx
        dey
        bne @b
        rep #$20
@n:     LDAL ANY
        inc a
        STAL ANY
        LDAL QSBIH
        dec a
        STAL QSBIH
        bne @l
@r:     rts
QSBPX:   .res 2
QSBPY:   .res 2
QSBPH:   .res 2
QSBPN:   .res 2
QSBPR:   .res 2
QSBPT:   .res 2
QSBTY0:  .res 2
QSBTL:   .res 2
QSBTH:   .res 2
QSBTP:   .res 2
QSBMAX:  .res 2
QSBI:    .res 2
QSBBY:   .res 2
QSBDN:   .res 2
QSBMY:   .res 2
QSBGR:   .res 2
QSBCUR:  .res 2
QSBIX:   .res 2
QSBIH:   .res 2
; ---------- Schachbrett aus zwei Farben: RX,RY,RW,RH; A = Farbe 1 * 16 + Farbe 2 ----------
xf_ras: jsr lk_ras
        rtl
lk_ras: STAL LKR
        lda RH
        STAL LKR+2
        STAL LKR+4
        cmp #0
        beq @d
@l:     lda #1
        sta RH
        LDAL LKR
        lsr
        lsr
        lsr
        lsr
        CALL setcolor
        lda RY
        lsr
        LDAL LKR
        bcc @s
        asl
        asl
        asl
        asl
        STAL LKR+6
        LDAL LKR
        lsr
        lsr
        lsr
        lsr
        ORAL LKR+6
@s:     and #$00FF
        sta COLBYTE
        CALL fillrect
        inc RY
        LDAL LKR+2
        dec a
        STAL LKR+2
        bne @l
        lda RY
        sec
        SBCL LKR+4
        sta RY
        LDAL LKR+4
        sta RH
@d:     rts
LKR:    .res 8
; ---------- Standardknopf: schwarzer Rahmen aussen, gepunkteter Fokusrahmen innen ----------
; gleich nach dem Zeichnen des Knopfs (RX,RY,RW,RH = innere Kante, wie BUTTON sie hinterlaesst)
xf_defbtn:
        lda RX
        STAL DBX
        lda RY
        STAL DBY
        lda RW
        STAL DBW
        lda RH
        STAL DBH
        lda #BLACK
        CALL setcolor
        LDAL DBX                ; aussen: oben, unten, links, rechts
        sec
        sbc #2
        sta RX
        LDAL DBY
        sec
        sbc #2
        sta RY
        LDAL DBW
        clc
        adc #4
        sta RW
        lda #1
        sta RH
        CALL fillrect
        LDAL DBY
        clc
        ADCL DBH
        inc a
        sta RY
        CALL fillrect
        LDAL DBY
        sec
        sbc #2
        sta RY
        lda #1
        sta RW
        LDAL DBH
        clc
        adc #4
        sta RH
        CALL fillrect
        LDAL DBX
        clc
        ADCL DBW
        inc a
        sta RX
        CALL fillrect
        LDAL DBX                ; innen gepunktet: waagrecht mit Muster schwarz / grau
        clc
        adc #2
        sta RX
        LDAL DBW
        sec
        sbc #4
        sta RW
        lda #1
        sta RH
        LDAL DBY
        clc
        adc #2
        sta RY
        jsr @dot
        LDAL DBY
        clc
        ADCL DBH
        sec
        sbc #3
        sta RY
        jsr @dot
        lda #BLACK              ; senkrecht: jede zweite Zeile ein Punkt
        CALL setcolor
        lda #1
        sta RW
        LDAL DBY
        clc
        adc #4
        STAL DBI
@v:     LDAL DBY
        clc
        ADCL DBH
        sec
        sbc #4
        CMPL DBI
        bcc @e
        beq @e
        LDAL DBI
        sta RY
        LDAL DBX
        clc
        adc #2
        sta RX
        CALL fillrect
        LDAL DBX
        clc
        ADCL DBW
        sec
        sbc #3
        sta RX
        CALL fillrect
        LDAL DBI
        inc a
        inc a
        STAL DBI
        bra @v
@e:     rtl
@dot:   lda #GRAY
        CALL setcolor
        lda RX
        lsr
        lda #BLACK*16+GRAY
        bcc *+5
        lda #GRAY*16+BLACK
        sta COLBYTE
        CALL fillrect
        rts
DBX:    .res 2
DBY:    .res 2
DBW:    .res 2
DBH:    .res 2
DBI:    .res 2
; ---------- Kennbuchstaben des Startmenues: A = Taste -> C=1, A = Eintrag 0..6 ----------
xf_mkey:
        and #$00DF              ; Grossbuchstabe
        STAL LKR
        lda LANG
        beq *+5
        lda #7
        tax
        ldy #0
@l:     LDALX lk_mkeys
        and #$00FF
        CMPL LKR
        beq @f
        inx
        iny
        cpy #7
        bcc @l
        clc
        rtl
@f:     tya
        sec
        rtl
lk_mkeys: .byte "PDZEHAB"       ; Programme, Dokumente, Zubehoer, Einstellungen, Hilfe, Ausfuehren, Beenden
        .byte "PDASHRU"         ; Programs, Documents, Accessories, Settings, Help, Run, Shut Down
; Strich unter dem Kennbuchstaben des Eintrags ITEM (Zeile IY, Farbe gesetzt)
xf_muline:
        lda ITEM
        asl
        ldx LANG
        beq *+6
        clc
        adc #14
        tax
        LDALX lk_macc
        and #$00FF
        clc
        adc #MNX+42
        sta RX
        LDALX lk_macc+1
        and #$00FF
        sta RW
        lda IY
        clc
        adc #14
        sta RY
        lda #1
        sta RH
        CALL fillrect
        rtl
lk_macc: .byte 0,4, 0,4, 0,4, 0,4, 0,4, 0,4, 0,4
        .byte 0,4, 0,4, 0,4, 0,4, 0,4, 0,4, 10,4
; ---------- Streifen des Startmenues: oben schwarz, gerastert, unten Titelfarbe ----------
xf_mstripe:
        lda #MNX+3
        sta RX
        lda #16
        sta RW
        lda #MNY+3
        sta RY
        lda #(MNH-6)/4
        sta RH
        lda #BLACK
        CALL setcolor
        CALL fillrect
        lda #MNY+3+(MNH-6)/4
        sta RY
        lda #(MNH-6)/4
        sta RH
        lda #BLACK*16+NAVY
        jsr lk_ras
        lda #MNY+3+(MNH-6)/4*2
        sta RY
        lda #MNH-6-(MNH-6)/4*2
        sta RH
        lda #NAVY
        CALL setcolor
        CALL fillrect
        rtl
; ---------- Hinweistexte (Tooltips) ueber der Taskleiste ----------
; xf_tip laeuft in jeder Runde der Hauptschleife: ruht der Mauszeiger 0,6 Sekunden auf
; Start, einem Schnellstart-Symbol, einem Fensterknopf (ganzer Titel), der Note, dem
; Netzwerksymbol oder der Uhr (Datum), erscheint ein gelbes Schild; jede Eingabe und
; jede Bewegung nimmt es wieder weg.
TP_Y   = 173
TP_H   = 12
TP_T   = 36                     ; Ticks bis zum Erscheinen
TP_WMX = 170                    ; groesste Breite (Fenstertitel)
xf_tip: JSLF xf_ui_tick         ; 2.4.4: Sprechblase, Taskleiste (ui12.inc)
        LDAL TWB                ; 2.4.2: einmal nach dem Start der Tipp des Tages
        bne *+5
        jsr tw_boot
        lda LKF
        and #4
        beq *+3
        rtl
        pha
        pha
        TOOL $2503              ; GetTick
        pla
        sec
        sbc IDLET
        STAL TPE
        pla
        sbc IDLET+2
        beq @e
        lda #$FFFF
        STAL TPE
@e:     LDAL TPON               ; 2.4.2: das Feld erst suchen, wenn es darauf ankommt
        bne @ht
        LDAL TPE
        cmp #TP_T
        bcs @ht
        rtl
@ht:    jsr tip_hot
        STAL TPH
        LDAL TPON
        beq @off
        LDAL TPH
        CMPL TPID
        bne @hide
        LDAL TPE
        cmp #TP_T
        bcs @r
@hide:  jsr tip_hide
        rtl
@off:   LDAL TPH
        beq @r
        lda MENU
        ora DROP
        ora NDAWAS
        ora SPLON
        bne @r
        LDAL TPE
        cmp #TP_T
        bcc @r
        jsr tip_show
@r:     rtl
; Schild wegnehmen (auch von aussen: vor dem Oeffnen von Menues)
xf_tip_off:
        JSLF xf_ui_baloff       ; 2.4.4: auch die Sprechblase (bei Klick oder Taste)
        LDAL TPON
        beq *+5
        jsr tip_hide
        rtl
tip_hide:
        lda #0
        STAL TPON
        LDAL TPX                ; 2.4.4: auf ganze Bytes (zwei Punkte) erweitert - sonst blieb
        and #$FFFE              ; unter einem offenen Menue eine Spalte Hintergrund stehen
        sta KL
        LDAL TPX
        clc
        ADCL TPW
        inc a
        and #$FFFE
        sta KR
        LDAL TPY
        sta KT
        clc
        adc #TP_H
        sta KB
        CALL redraw_rect
        rts
; Mauszeiger ueber welchem Feld? -> A (0 keins, 1 Start, 2..8 Schnellstart, 9 Musik,
; 10 Netzwerk, 11 Uhr, 12 CoGS Web, ab 20 Fensterknoepfe)
tip_hot:
        lda MY
        cmp #188
        bcs @tkb
        cmp #186
        bcs @no
        jmp tip_exp
@no:    lda #0
        rts
@tkb:
        lda MX
        cmp #44
        bcs *+6
        lda #1
        rts
        cmp #258
        bcc @ql
        cmp #268
        bcs *+6
        lda #9
        rts
        cmp #283
        bcs *+6
        lda #10
        rts
        lda #11
        rts
@ql:    sec
        sbc #47
        bcc @no
        ldx QLX
        beq @q2
        cmp QLX
        bcs *+6
        lda #12
        rts
        sec
        sbc QLX
@q2:    cmp #84
        bcs @tb
        ldx #12
        CALL gdiv
        clc
        adc #2
        rts
@tb:    lda MX
        sec
        sbc #TBX0
        sec
        sbc QLX
        bcc @no
        ldx TBWV
        beq @no
        CALL gdiv
        cmp TNOWN
        bcs @no
        clc
        adc #20
        rts
; Explorer (Symbolansicht): Maus auf einem Eintrag mit abgeschnittenem Namen -> $100 + Nummer
tip_exp:
        lda NWIN
        beq @no
        lda WIN
        cmp #1
        bne @no
        CALL win_geom
        JSLF xf_ui_mhot         ; 2.4.4: Knoepfe der Menuezeile
        beq @gr
        clc
        adc #$0200
        rts
@gr:    lda VIEWM
        bne @no
        CALL grid_slot
        bcc @no
        lda SLOT
        cmp PPG
        bcs @no
        CALL pg_first
        clc
        adc SLOT
        cmp COUNT
        bcs @no
        STAL TPIX
        CALL entep
        ldy #2
        lda [EP],y
        and #$00FF
        cmp #13
        bcc @no
        LDAL TPIX
        clc
        adc #$0100
        rts
@no:    lda #0
        rts
tip_show:
        LDAL TPH
        STAL TPID
        lda #1
        STAL TPON
        lda #TP_Y
        STAL TPY
        LDAL TPID               ; 2.4.2: Eintrag im Explorer - vor org0 (entep rechnet im Fenster)
        cmp #$0100
        bcs *+5
        jmp @tk
        cmp #$0200
        bcc @en
        sbc #$0201              ; 2.4.4: Knopf der Menuezeile
        asl
        asl
        tax
        jsr uB_clr
        LDALX lk_btips
        pha
        LDALX lk_btips+2
        tax
        pla
        jsr uB_sl
        bra @py
@en:    sbc #$00FF              ; (Uebertrag ist frei: - $100)
        CALL entep
        jsr uB_clr
        ldy #2
        lda [EP],y
        and #$00FF
        STAL TPC
        ldy #3
@nc:    lda [EP],y
        phy
        jsr uB_ch
        ply
        iny
        LDAL TPC
        dec a
        STAL TPC
        bne @nc
@py:    lda MY                  ; unter dem Zeiger, ganz unten darueber
        clc
        adc #18
        cmp #TP_Y+1
        bcc @ny
        lda MY
        sec
        sbc #14
@ny:    STAL TPY
        CALL org0
        CALL clip_full
        lda #320
        sta CLIPR
        jmp @dr
@tk:    CALL org0
        CALL clip_full
        lda #320
        sta CLIPR
        LDAL TPID
        cmp #20
        bcc *+5
        jmp tip_title
        jsr uB_clr
        LDAL TPID
        cmp #11
        bne @tx
        jsr tip_date
        bra @dr
@tx:    dec a
        asl
        asl
        tax
        LDALX lk_tips
        pha
        LDALX lk_tips+2
        tax
        pla
        jsr uB_sl
@dr:    jsr uB_wid
        clc
        adc #8
        STAL TPW
        lda #318
        sec
        SBCL TPW
        cmp MX
        bcc *+4
        lda MX
        STAL TPX
        jsr tip_fill
        jsr tip_frame
        LDAL TPX
        clc
        adc #4
        sta SX
        LDAL TPY
        inc a
        inc a
        sta SY
        lda #BLACK
        CALL setcolor
        jsr uB_draw
        CALL orgr
        rts
; ganzer Titel des Fensters zum Knopf: erst breit zeichnen, dann die Breite am Bild abmessen
tip_title:
        lda #318-TP_WMX
        cmp MX
        bcc *+4
        lda MX
        STAL TPX
        lda #TP_WMX
        STAL TPW
        jsr tip_fill
        CALL win_save
        LDAL TPID
        sec
        sbc #20
        CALL task_rec
        bcs @bk
        CALL win_load
        stz DXO
        stz DYO
        LDAL TPX
        clc
        adc #TP_WMX-4
        sta CLIPR
        LDAL TPX
        clc
        adc #4
        sta SX
        lda #TP_Y+2
        sta SY
        lda #BLACK
        CALL setcolor
        CALL draw_title
@bk:    lda NWIN
        beq @nw
        dec a
        CALL win_load
@nw:    lda #320
        sta CLIPR
        LDAL TPX                ; von rechts die letzte beschriebene Spalte suchen
        clc
        adc #TP_WMX-4
        STAL TPC
@c:     LDAL TPC
        dec a
        STAL TPC
        sec
        SBCL TPX
        cmp #5
        bcc @fd
        lda #TP_Y+2
        STAL ANY
@rw:    jsr an_row
        STAL ANDF
        LDAL TPC
        lsr
        php
        clc
        ADCL ANDF
        tax
        lda f:$E12000,x
        plp
        bcs @od
        lsr
        lsr
        lsr
        lsr
@od:    and #$000F
        cmp #YELLOW
        bne @fd
        LDAL ANY
        inc a
        STAL ANY
        cmp #TP_Y+TP_H-1
        bcc @rw
        bra @c
@fd:    LDAL TPC                ; Breite = Spalte - Anfang + Rand
        sec
        SBCL TPX
        clc
        adc #5
        STAL TPW
        clc
        ADCL TPX
        sta KL                  ; den Rest rechts davon wiederherstellen
        LDAL TPX
        clc
        adc #TP_WMX
        sta KR
        lda #TP_Y
        sta KT
        lda #TP_Y+TP_H
        sta KB
        CALL orgr               ; (Ursprung zurueck, redraw_rect rechnet selbst)
        CALL redraw_rect
        CALL org0
        CALL clip_full
        jsr tip_frame
        CALL orgr
        rts
tip_fill:
        LDAL TPX
        sta RX
        LDAL TPY
        sta RY
        LDAL TPW
        sta RW
        lda #TP_H
        sta RH
        lda #YELLOW
        CALL setcolor
        CALL fillrect
        rts
tip_frame:
        LDAL TPX
        sta RX
        LDAL TPY
        sta RY
        LDAL TPW
        sta RW
        lda #TP_H
        sta RH
        lda #BLACK
        sta C1
        sta C2
        CALL bevel
        rts
; Datum in den Textpuffer: "Sonntag, 20. Dezember 2026" / "Sunday, December 20, 2026"
tip_date:
        pha
        pha
        pha
        pha
        TOOL $0D03              ; ReadTimeHex
        pla
        pla                     ; Stunde, Jahr
        xba
        and #$00FF
        clc
        adc #1900
        STAL TPDT
        pla                     ; Tag, Monat (beide ab 0)
        STAL TPDT+2
        pla                     ; -, Wochentag (1 = Sonntag)
        xba
        and #$00FF
        beq @nd
        cmp #8
        bcs @nd
        dec a
        asl
        asl
        tax
        LDALX lk_days
        pha
        LDALX lk_days+2
        tax
        pla
        jsr uB_sl
        lda #','
        jsr uB_ch
        lda #' '
        jsr uB_ch
@nd:    lda LANG
        bne @en
        jsr @day
        lda #'.'
        jsr uB_ch
        lda #' '
        jsr uB_ch
        jsr @mon
        bra @yr
@en:    jsr @mon
        lda #' '
        jsr uB_ch
        jsr @day
        lda #','
        jsr uB_ch
@yr:    lda #' '
        jsr uB_ch
        LDAL TPDT
        ldx #4
        jmp uB_num
@day:   LDAL TPDT+2
        and #$00FF
        inc a
        ldx #1
        jmp uB_num
@mon:   LDAL TPDT+2
        xba
        and #$00FF
        cmp #12
        bcc *+5
        lda #0
        asl
        asl
        tax
        LDALX lk_mons
        pha
        LDALX lk_mons+2
        tax
        pla
        jmp uB_sl
lk_btips: .word tp_b1, tp_b1_en, tp_b2, tp_b2_en, tp_b3, tp_b3_en
lk_tips: .word tp_start, tp_start_en, tp_q1, tp_q1_en, tp_q2, tp_q2_en, tp_q3, tp_q3_en
        .word tp_q4, tp_q4_en, tp_q5, tp_q5_en, tp_q6, tp_q6_en, tp_q7, tp_q7_en
        .word tp_mu, tp_mu_en, tp_net, tp_net_en, 0, 0, tp_cw, tp_cw_en
lk_days: .word tp_d1, tp_d1_en, tp_d2, tp_d2_en, tp_d3, tp_d3_en, tp_d4, tp_d4_en
        .word tp_d5, tp_d5_en, tp_d6, tp_d6_en, tp_d7, tp_d7_en
lk_mons: .word tp_m1, tp_m1_en, tp_m2, tp_m2_en, tp_m3, tp_m3_en, tp_m4, tp_m4_en
        .word tp_m5, tp_m5_en, tp_m6, tp_m6_en, tp_m7, tp_m7_en, tp_m8, tp_m8_en
        .word tp_m9, tp_m9_en, tp_m10, tp_m10_en, tp_m11, tp_m11_en, tp_m12, tp_m12_en
TPON:   .word 0
TPY:    .word TP_Y
TPIX:   .res 2
TPID:   .res 2
TPH:    .res 2
TPE:    .res 2
TPX:    .res 2
TPW:    .res 2
TPC:    .res 2
TPDT:   .res 4
; ---------- Klangschema (LKF+1: 0 aus, 1 nur Meldungen, 2 alle) ----------
lk_wsnd:
        lda LKF+1
        and #$00FF
        cmp #2
        bne @r
        LDAL ANM
        beq @up
        cmp #3
        beq @up
        lda #5
        bra @go
@up:    lda #4
@go:    JSLF xf_snd_fx
@r:     rts
xf_lk_msg:
        lda LKF+1
        and #$00FF
        beq @r
        lda #6
        JSLF xf_snd_fx
@r:     rtl
; ---------- 2.4.1: Rollbalken - gedrueckt halten rollt weiter ----------
; nach einem Klick auf Pfeil oder Spur (und dem Zeichnen): wartet, solange die Maustaste
; gehalten wird - beim ersten Mal 0,4 s, dann 1/15 s. C=1: noch gedrueckt, Klick wiederholen.
xf_sb_hold:
        LDAL QSBUP              ; der Schieber wurde gezogen und losgelassen
        beq @h
        lda #0
        STAL QSBUP
        jmp @up
@h:     lda #24
        STAL QSBDL
        LDAL QSBREP
        beq @t0
        lda #4
        STAL QSBDL
@t0:    pha
        pha
        TOOL $2503              ; GetTick
        pla
        STAL QSBT0
        pla
@w:     pea $0000
        pea $FFFF
        pea $0000
        lda EVPTR
        pha
        TOOL $0A06              ; GetNextEvent
        CALL bz_ok
        pla
        lda EVREC
        cmp #2                  ; mouseUp
        beq @up
        pha
        pha
        TOOL $2503
        pla
        sec
        SBCL QSBT0
        tax
        pla
        txa
        CMPL QSBDL
        bcc @w
        lda #1
        STAL QSBREP
        sec
        rtl
@up:    lda #0
        STAL QSBREP
        clc
        rtl
QSBREP: .word 0
QSBUP:  .word 0
QSBDL:  .res 2
QSBT0:  .res 2
; ---------- 2.4.1: Datei, die der Musikspieler spielt? [EP] = Eintrag -> C=1 ----------
; Name endet auf .MOD, .S3M, .XM oder beginnt mit MOD. (wie mu_ext4 / mu_scan)
xf_lk_ismod:
        lda [EP]
        cmp #$000F
        bne *+5
        jmp @n
        cmp #$0100
        bcs @n
        ldy #2
        lda [EP],y
        and #$00FF
        cmp #4
        bcc @n
        inc a
        tay
        lda [EP],y              ; die letzten zwei Zeichen
        STAL LKR+4
        dey
        dey
        lda [EP],y
        STAL LKR+2
        LDAL LKR+4
        and #$DFDF
        cmp #$444F              ; "OD"
        bne @s
        LDAL LKR+2
        and #$DFFF
        cmp #$4D2E              ; ".M"
        beq @j
@s:     LDAL LKR+4
        and #$DFFF
        cmp #$4D33              ; "3M"
        bne @x
        LDAL LKR+2
        and #$DFFF
        cmp #$532E              ; ".S"
        beq @j
@x:     LDAL LKR+4
        and #$DFDF
        cmp #$4D58              ; "XM"
        bne @p
        LDAL LKR+2
        and #$FF00
        cmp #$2E00              ; "."
        beq @j
@p:     ldy #3
        lda [EP],y
        and #$DFDF
        cmp #$4F4D              ; "MO"
        bne @n
        ldy #5
        lda [EP],y
        and #$FFDF
        cmp #$2E44              ; "D."
        beq @j
@n:     clc
        rtl
@j:     sec
        rtl
; ---------- 2.4.1: Spektrum in Punkten (Ansicht 3 des Musikspielers) ----------
; 49 Spalten ueber gut fuenf Oktaven. Je Kanal der Grundton (aus der Periode) und fuenf
; Obertoene mit fallendem Pegel, Nachbarspalten halb und ein Viertel; Abklingen je Bild; ein weisser
; Punkt haelt die Spitze und sinkt langsam. Gezeichnet als Leuchtpunkte: jede zweite
; Zeile und jede zweite Spalte dunkel, unten gruen, darueber gelb, oben rot.
PX_N = 49
xf_px_spec:
        ldx #(PX_N-1)*2
@d:     LDALX PXD
        sec
        sbc #4
        bpl *+5
        lda #0
        STALX PXD
        LDALX PXP
        beq *+7
        dec a
        STALX PXP
        dex
        dex
        bpl @d
        LDAL MUON
        bne *+5
        jmp @dr
        lda #0
        STAL PXC
@c:     LDAL PXC
        CMPL MUNCH
        bcc *+5
        jmp @dr
        asl
        tax
        LDALX MCHD
        cmp #65
        bcc *+5
        lda #64
        STAL PXV
        cmp #0
        bne *+5
        jmp @cn
        LDALX MCHPER
        STAL PXPP
        ldx #0                  ; Halbton: erster Tabellenwert <= Periode
@b:     LDALX px_per
        CMPL PXPP
        bcc @bf
        beq @bf
        inx
        inx
        cpx #72
        bcc @b
@bf:    txa
        lsr
        STAL PXSM
        lda #0
        STAL PXK
@h:     LDAL PXK                ; Grundton und Obertoene
        asl
        tax
        LDALX px_harm
        clc
        ADCL PXSM
        STAL PXT                ; Spalte = Halbton * 3 / 4
        asl
        clc
        ADCL PXT
        lsr
        lsr
        STAL PXT
        LDALX px_lvl            ; Pegel = v * m / 16
        tay
        lda #0
@m:     clc
        ADCL PXV
        dey
        bne @m
        lsr
        lsr
        lsr
        lsr
        STAL PXL
        LDAL PXT
        jsr px_put
        LDAL PXL
        lsr
        STAL PXL
        LDAL PXT
        dec a
        jsr px_put
        LDAL PXT
        inc a
        jsr px_put
        LDAL PXL                ; zwei Spalten weiter: ein Viertel
        lsr
        STAL PXL
        LDAL PXT
        dec a
        dec a
        jsr px_put
        LDAL PXT
        inc a
        inc a
        jsr px_put
        LDAL PXK
        inc a
        STAL PXK
        cmp #6
        bcc @h
@cn:    LDAL PXC
        inc a
        STAL PXC
        jmp @c
@dr:    LDAL MUVH               ; Grenzen: 5/8 gruen, bis 7/8 gelb, darueber rot
        lsr
        lsr
        lsr
        STAL PXT
        asl
        asl
        clc
        ADCL PXT
        STAL PXZ1
        LDAL MUVH
        sec
        SBCL PXT
        STAL PXZ2
        ldx #0                  ; Hoehen = Pegel * Hoehe / 64, Spitzen nachziehen
@hh:    LDALX PXD
        beq @h0
        STAL PXL
        LDAL MUVH
        STAL PXT
        lda #0
        STAL PXM
        ldy #7
@mm:    LDAL PXL
        lsr
        STAL PXL
        bcc @m0
        LDAL PXM
        clc
        ADCL PXT
        STAL PXM
@m0:    LDAL PXT
        asl
        STAL PXT
        dey
        bne @mm
        LDAL PXM
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
@h0:
        STALX PXH
        CMPLX PXP
        bcc @p0
        STALX PXP
@p0:    inx
        inx
        cpx #PX_N*2
        bcc @hh
        LDAL MULV               ; 2.4.1: laufende Anzeige nur die Aenderungen (kein Flackern)
        beq *+5
        jmp @live
        lda #MU_RX              ; Flaeche schwarz
        sta RX
        LDAL MUSY
        sta RY
        lda #98
        sta RW
        LDAL MUVH
        sta RH
        lda #BLACK
        CALL setcolor
        CALL fillrect
        lda #0
        STAL PXLO
        LDAL PXZ1
        STAL PXHI
        lda #10
        jsr px_pass
        LDAL PXZ1
        STAL PXLO
        LDAL PXZ2
        STAL PXHI
        lda #YELLOW
        jsr px_pass
        LDAL PXZ2
        STAL PXLO
        LDAL MUVH
        STAL PXHI
        lda #7
        jsr px_pass
        lda #BLACK              ; jede zweite Zeile dunkel (die unterste leuchtet)
        CALL setcolor
        lda #MU_RX
        sta RX
        lda #98
        sta RW
        lda #1
        sta RH
        LDAL MUVH
        dec a
        dec a
        STAL PXT
@sl:    LDAL PXT
        bmi @fe
        clc
        ADCL MUSY
        sta RY
        CALL fillrect
        LDAL PXT
        dec a
        dec a
        STAL PXT
        bra @sl
@fe:    ldx #(PX_N-1)*2         ; gezeichneten Stand merken
@fl:    LDALX PXH
        STALX PXO
        lda #0
        STALX PXQ
        dex
        dex
        bpl @fl
        jmp @pk
@live:  lda #1
        sta RW
        lda #0
        STAL PXC
@lc:    LDAL PXC
        asl
        tax
        clc
        adc #MU_RX
        sta RX
        LDALX PXH
        CMPLX PXO
        bne *+5
        jmp @ln
        bcs @gr
        STAL PXT                ; niedriger: das Stueck darueber schwarz
        LDALX PXO
        sec
        SBCL PXT
        sta RH
        LDAL MUVH
        sec
        SBCLX PXO
        clc
        ADCL MUSY
        sta RY
        LDAL PXT
        STALX PXO
        lda #BLACK
        CALL setcolor
        CALL fillrect
        jmp @ln
@gr:    STAL PXHI               ; hoeher: die neuen Leuchtpunkte einzeln
        LDALX PXO
        inc a
        and #$FFFE
        STAL PXT
        LDAL PXHI
        STALX PXO
        lda #1
        sta RH
@gd:    LDAL PXT
        CMPL PXHI
        bcs @ln
        jsr px_dot
        LDAL PXT
        inc a
        inc a
        STAL PXT
        bra @gd
@ln:    LDAL PXC
        inc a
        STAL PXC
        cmp #PX_N
        bcs *+5
        jmp @lc
@pk:    lda #1                  ; Spitzen: alten Punkt wegnehmen, neuen setzen
        sta RW
        sta RH
        lda #0
        STAL PXC
@pl:    LDAL PXC
        asl
        tax
        clc
        adc #MU_RX
        sta RX
        LDALX PXH
        STAL PXHI
        LDALX PXP
        beq @q1
        dec a
        and #$FFFE
        inc a
@q1:    STAL PXLO               ; neue Lage + 1 (0 = keine)
        CMPLX PXQ
        beq @nw
        LDALX PXQ
        beq @nw
        dec a
        STAL PXT
        jsr px_dot              ; alte Stelle: Leuchtpunkt der Saeule oder schwarz
@nw:    LDAL PXC
        asl
        tax
        LDAL PXLO
        STALX PXQ
        beq @pn
        dec a
        STAL PXT
        lda #$7FFF              ; (weiss)
        STAL PXHI
        lda #WHITE
        jsr px_dc
@pn:    LDAL PXC
        inc a
        STAL PXC
        cmp #PX_N
        bcs *+5
        jmp @pl
        rtl
; Punkt in Zeile PXT (von unten) der Spalte RX: unter PXHI in der Farbe der Hoehe, sonst schwarz
px_dot: LDAL PXT
        CMPL PXHI
        bcc @c
        lda #BLACK
        bra px_dc
@c:     CMPL PXZ1
        bcs @y
        lda #10
        bra px_dc
@y:     CMPL PXZ2
        bcs @r
        lda #YELLOW
        bra px_dc
@r:     lda #7
px_dc:  CALL setcolor
        LDAL MUVH
        dec a
        sec
        SBCL PXT
        clc
        ADCL MUSY
        sta RY
        CALL fillrect
        rts
; Pegel PXL in Spalte A eintragen, wenn hoeher
px_put: cmp #PX_N
        bcs @r
        asl
        tax
        LDAL PXL
        CMPLX PXD
        bcc @r
        STALX PXD
@r:     rts
; Farbe A: je Spalte das Stueck zwischen PXLO und PXHI
px_pass:
        CALL setcolor
        lda #1
        sta RW
        lda #0
        STAL PXC
@l:     LDAL PXC
        asl
        tax
        LDALX PXH
        CMPL PXLO
        bcc @n
        beq @n
        CMPL PXHI
        bcc *+6
        LDAL PXHI
        STAL PXT                ; Oberkante
        sec
        SBCL PXLO
        sta RH
        LDAL MUVH
        sec
        SBCL PXT
        clc
        ADCL MUSY
        sta RY
        LDAL PXC
        asl
        clc
        adc #MU_RX
        sta RX
        CALL fillrect
@n:     LDAL PXC
        inc a
        STAL PXC
        cmp #PX_N
        bcc @l
        rts
px_per: .word 856, 808, 762, 720, 678, 640, 604, 570, 538, 508, 480, 453
        .word 428, 404, 381, 360, 339, 320, 302, 285, 269, 254, 240, 226
        .word 214, 202, 190, 180, 170, 160, 151, 143, 135, 127, 120, 113
px_harm: .word 0, 12, 19, 24, 28, 31
px_lvl: .word 16, 10, 7, 5, 4, 3
PXD:    .res PX_N*2
PXP:    .res PX_N*2
PXH:    .res PX_N*2
PXC:    .res 2
PXV:    .res 2
PXPP:   .res 2
PXSM:    .res 2
PXK:    .res 2
PXT:    .res 2
PXL:    .res 2
PXZ1:   .res 2
PXZ2:   .res 2
PXLO:   .res 2
PXHI:   .res 2
PXM:    .res 2
PXO:    .res PX_N*2             ; gezeichnete Hoehe
PXQ:    .res PX_N*2             ; gezeichnete Spitze + 1
; ---------- 2.4.2: Explorer - Taste KEYC = Anfangsbuchstabe: naechster Eintrag hinter der Auswahl ----------
; (ringsum). C=1, A = Nummer; C=0 nichts gefunden oder keine Zeichentaste.
xf_lk_find:
        lda COUNT
        beq @n
        lda EVREC+14            ; mit Wahltaste: Menue oeffnen (2.4.4)
        and #$0800
        beq *+5
        jmp lk_mopen
        lda EVREC+14            ; nicht mit Apfeltaste
        and #$0100
        bne @n
        lda KEYC
        and #$00FF
        cmp #$21
        bcc @n
        cmp #$7F
        bcs @n
        jsr lk_up
        STAL LFK
        lda SEL2
        bpl *+5
        lda #$FFFF
        STAL LFI
        lda COUNT
        STAL LFN
@l:     LDAL LFI
        inc a
        cmp COUNT
        bcc *+5
        lda #0
        STAL LFI
        CALL entep
        ldy #3
        lda [EP],y
        and #$00FF
        jsr lk_up
        CMPL LFK
        beq @f
        LDAL LFN
        dec a
        STAL LFN
        bne @l
@n:     clc
        rtl
@f:     LDAL LFI
        sec
        rtl
; Wahltaste + Kennbuchstabe: Menue der Menuezeile oeffnen (Datei, Bearbeiten, Ansicht, ?)
lk_mopen:
        lda KEYC
        and #$00FF
        jsr lk_up
        STAL LFK
        ldx #0
        lda LANG
        beq *+5
        ldx #4
        ldy #1
@l:     LDALX lk_mbk
        and #$00FF
        CMPL LFK
        beq @f
        inx
        iny
        cpy #5
        bcc @l
        clc
        rtl
@f:     sty DROP
        stz DHOVER
        CALL draw_drop
        clc
        rtl
lk_mbk: .byte "DBAH"            ; Datei, Bearbeiten, Ansicht, ? (Hilfe)
        .byte "FEVH"            ; File, Edit, View, Help
lk_up:  cmp #'a'
        bcc @r
        cmp #'z'+1
        bcs @r
        and #$00DF
@r:     rts
LFK:    .res 2
LFI:    .res 2
LFN:    .res 2
; ---------- 2.4.2: Explorer - Auswahlrahmen (Gummiband) von einem freien Platz aus ----------
; C=1: ein Rahmen wurde aufgezogen, alle Eintraege mit der Mitte ihres Symbols darin sind
; markiert. C=0: nur ein Klick.
xf_lk_band:
        lda VIEWM
        beq *+4
        clc
        rtl
        lda MX
        STAL BDX
        lda MY
        STAL BDY
        lda #0
        STAL BDON
        inc CURLK               ; die Sanduhr malt nicht in den Rahmen
        JSLF xf_bz_ovoff
@l:     pea $0000
        pea $FFFF
        pea $0000
        lda EVPTR
        pha
        TOOL $0A06              ; GetNextEvent
        CALL bz_ok
        pla
        lda EVREC
        cmp #2                  ; mouseUp
        bne *+5
        jmp @up
        lda EVREC+12
        STAL BDMX
        lda EVREC+10
        cmp #186
        bcc *+5
        lda #185
        STAL BDMY
        LDAL BDON
        bne @mv
        LDAL BDMX               ; erst ab vier Punkten Weg
        sec
        SBCL BDX
        bpl *+6
        eor #$FFFF
        inc a
        cmp #4
        bcs @mv
        LDAL BDMY
        sec
        SBCL BDY
        bpl *+6
        eor #$FFFF
        inc a
        cmp #4
        bcc @l
@mv:    LDAL BDON
        beq *+5
        jsr an_frame
        LDAL BDX
        CMPL BDMX
        bcc @x1
        STAL ANR+4
        LDAL BDMX
        STAL ANR
        bra @y
@x1:    STAL ANR
        LDAL BDMX
        STAL ANR+4
@y:     LDAL BDY
        CMPL BDMY
        bcc @y1
        STAL ANR+6
        LDAL BDMY
        STAL ANR+2
        bra @dr
@y1:    STAL ANR+2
        LDAL BDMY
        STAL ANR+6
@dr:    jsr an_frame
        lda #1
        STAL BDON
        jmp @l
@up:    dec CURLK
        LDAL BDON
        bne @bd
        lda MSELN               ; nur ein Klick: eine Mehrfachauswahl aufheben
        bne *+4
        clc
        rtl
        JSLF xf_msel_clear
        lda #$FFFF
        sta SEL2
        jmp @sd
@bd:    jsr an_frame
        lda #$FFFF
        sta SEL2
        JSLF xf_msel_clear
        lda #0
        STAL BDS
@s:     LDAL BDS
        cmp PPG
        bcs @sd
        sta SLOT
        CALL pg_first
        clc
        ADCL BDS
        cmp COUNT
        bcs @sd
        STAL BDI
        CALL slot_xy
        lda CX
        clc
        adc DXO
        CMPL ANR
        bcc @sn
        CMPL ANR+4
        beq *+4
        bcs @sn
        lda IY
        clc
        adc DYO
        clc
        adc #8
        CMPL ANR+2
        bcc @sn
        CMPL ANR+6
        beq *+4
        bcs @sn
        LDAL BDI
        JSLF xf_msel_toggle
@sn:    LDAL BDS
        inc a
        STAL BDS
        bra @s
@sd:    CALL redraw_win
        sec
        rtl
BDX:    .res 2
BDY:    .res 2
BDMX:   .res 2
BDMY:   .res 2
BDON:   .res 2
BDS:    .res 2
BDI:    .res 2
; ---------- 2.4.2: Lage der Programmfenster merken (je Fensterart ab 23, bis zum Neustart) ----------
LW_K0 = 23
LW_N  = 48
; aus win_close: oberstes Fenster
lk_wsave:
        lda NWIN
        beq @r
        dec a
        CALL recaddr
        sta PB
        ldy #R_KIND
        lda (PB),y
        sec
        sbc #LW_K0
        bcc @r
        cmp #LW_N
        bcs @r
        asl
        asl
        tax
        ldy #R_X
        lda (PB),y
        cmp #500                ; (verkleinert: nicht merken)
        bcc @ok
        cmp #$FF00
        bcc @r
@ok:    STALX LKWP
        ldy #R_Y
        lda (PB),y
        ora #$8000              ; Kennung: gemerkt
        STALX LKWP+2
@r:     rts
; vor dem ersten Zeichnen eines neuen Fensters (redraw_all): gemerkte Lage einsetzen
xf_lk_wrest:
        lda NWIN
        bne *+3
        rtl
        CALL win_save
        lda NWIN
        dec a
        CALL recaddr
        sta PB
        ldy #R_KIND
        lda (PB),y
        sec
        sbc #LW_K0
        bcc @r
        cmp #LW_N
        bcs @r
        asl
        asl
        tax
        LDALX LKWP+2
        bpl @r
        and #$7FFF
        ldy #R_Y
        sta (PB),y
        LDALX LKWP
        ldy #R_X
        sta (PB),y
        lda NWIN
        dec a
        CALL win_load
@r:     rtl
LKWP:    .res LW_N*4
; ---------- 2.4.2: Musik - Fortschrittslinie unter der Anzeige, Klick springt im Stueck ----------
MP_Y = WY+105
xf_mu_prog:
        JSLF xf_ui_mtime        ; 2.4.4: Spielzeit (ui12.inc)
        lda #MU_RX
        sta RX
        lda #MP_Y
        sta RY
        lda #2
        sta RH
        lda #0
        STAL MPW
        LDAL MUON
        beq @dr
        LDAL MULEN
        beq @dr
        tax
        phx
        LDAL MUPOS
        ldx #98
        CALL gmul
        plx
        CALL gdiv
        cmp #99
        bcc *+5
        lda #98
        STAL MPW
@dr:    LDAL MPW
        beq @re
        sta RW
        lda #NAVY
        CALL setcolor
        CALL fillrect
@re:    lda #98
        sec
        SBCL MPW
        beq @r
        sta RW
        LDAL MPW
        clc
        adc #MU_RX
        sta RX
        lda #DKGRAY
        CALL setcolor
        CALL fillrect
@r:     rtl
; Klick auf die Linie (5 Punkte hoch): C=1 getroffen; spielt ein Stueck, weiter an dieser Stelle
xf_mu_seek:
        JSLF xf_ui_plclick      ; 2.4.5: Klick auf "Liste n/m" leert die Wiedergabeliste
        bcc *+3
        rtl
        lda #MU_RX
        sta RX
        lda #MP_Y-2
        sta RY
        lda #98
        sta RW
        lda #6
        sta RH
        CALL inrect
        bcs *+3
        rtl
        LDAL MUON
        beq @h
        LDAL MULEN
        beq @h
        CALL lmx
        sec
        sbc #MU_RX
        bpl *+5
        lda #0
        pha
        LDAL MULEN
        tax
        pla
        CALL gmul
        ldx #98
        CALL gdiv
        CMPL MULEN
        bcc *+7
        LDAL MULEN
        dec a
        php
        sei
        STAL MUPOS
        lda #0
        STAL MUROW
        STAL MUJP
        plp
@h:     sec
        rtl
MPW:    .res 2
; ---------- 2.4.2: Tipp des Tages (Fensterart 69, ueber g9.inc) ----------
; LKF+2 Bit 0: beim Start NICHT zeigen (2.4.3: ab Werk ein), LKF+3: naechster Tipp
TWKIND = 69
TW_W   = 252
TW_H   = 108
xf_tw_open:
        lda #TWKIND
        ldx #TW_W
        ldy #TW_H
        jsr yB_open
        rtl
tw_rnext:
        lda #WX+TW_W-160
        sta RX
        lda #88
        bra tw_rb
tw_rclose:
        lda #WX+TW_W-66
        sta RX
        lda #58
tw_rb:  sta RW
        lda #WY+TW_H-20
        sta RY
        lda #14
        sta RH
        rts
tw_rchk:
        lda #WX+8
        sta RX
        lda #WY+72
        sta RY
        rts
xf_tw_draw:
        lda #TW_W
        ldx #TW_H
        jsr yB_bg
        lda #WX+8               ; gelbes Feld mit Fragezeichen
        sta RX
        lda #WY+22
        sta RY
        lda #20
        sta RW
        lda #24
        sta RH
        lda #YELLOW
        jsr yB_fill
        jsr yB_sunk
        jsr uB_clr
        lda #'?'
        jsr uB_ch
        lda #WX+15
        sta SX
        lda #WY+30
        sta SY
        lda #BLACK
        CALL setcolor
        jsr uB_draw
        lda #WX+36
        sta SX
        lda #WY+22
        sta SY
        lda #tw_head
        ldx #tw_head_en
        jsr uB_at
        lda #WX+36              ; weisses Feld mit dem Tipp
        sta RX
        lda #WY+33
        sta RY
        lda #TW_W-44
        sta RW
        lda #35
        sta RH
        lda #WHITE
        jsr yB_fill
        jsr yB_sunk
        lda #0
        STAL TWL
@l:     lda LKF+3               ; Zeile: (Tipp * 3 + Zeile) * 4
        and #$0007
        STAL TWT
        asl
        clc
        ADCL TWT
        clc
        ADCL TWL
        asl
        asl
        tax
        LDALX tw_tab
        pha
        LDALX tw_tab+2
        pha
        LDAL TWL                ; y = 37 + Zeile * 10
        asl
        STAL TWT
        asl
        asl
        clc
        ADCL TWT
        clc
        adc #WY+37
        sta SY
        lda #WX+40
        sta SX
        plx
        pla
        jsr uB_at
        LDAL TWL
        inc a
        STAL TWL
        cmp #3
        bcc @l
        jsr tw_rchk
        lda LKF+2
        and #$0001
        eor #$0001
        jsr yB_chk
        lda #WX+21
        sta SX
        lda #WY+73
        sta SY
        lda #tw_chk
        ldx #tw_chk_en
        jsr uB_at
        jsr uB_clr
        lda #tw_next
        ldx #tw_next_en
        jsr uB_sl
        jsr tw_rnext
        jsr yB_btn
        jsr uB_clr
        lda #tw_close
        ldx #tw_close_en
        jsr uB_sl
        jsr tw_rclose
        jsr yB_btn
        jsr tw_rclose
        inc RX
        inc RY
        dec RW
        dec RW
        dec RH
        dec RH
        JSLF xf_defbtn
        rtl
xf_tw_click:
        jsr tw_rnext
        CALL inrect
        bcc @c
        jsr tw_next1
        rtl
@c:     jsr tw_rclose
        CALL inrect
        bcc @k
        jsr tw_adv
        jsr yB_close
        rtl
@k:     jsr tw_rchk
        lda #150
        sta RW
        lda #10
        sta RH
        CALL inrect
        bcc @r
        lda LKF+2
        eor #$0001
        sta LKF+2
        CALL save_prefs
        CALL redraw_win
@r:     rtl
tw_adv: sep #$20
        lda LKF+3
        inc a
        and #7
        sta LKF+3
        rep #$20
        rts
tw_next1:
        jsr tw_adv
        CALL redraw_win
        rts
xf_tw_key:
        lda KEYC
        and #$00FF
        cmp #$1B
        beq @cl
        cmp #$0D
        beq @cl
        cmp #' '
        beq @nx
        and #$00DF
        cmp #'N'
        bne @r
@nx:    jsr tw_next1
@r:     rtl
@cl:    jsr tw_adv              ; beim naechsten Mal der naechste Tipp
        jsr yB_close
        rtl
; einmal nach dem Start (aus xf_tip): zeigen, wenn eingeschaltet
tw_boot:
        lda SPLON
        bne @r
        lda #1
        STAL TWB
        lda LKF+2
        and #$0001
        bne @r
        JSLF xf_tw_open
@r:     rts
tw_tab:
        .word tw_0a, tw_0a_en, tw_0b, tw_0b_en, tw_0c, tw_0c_en
        .word tw_1a, tw_1a_en, tw_1b, tw_1b_en, tw_1c, tw_1c_en
        .word tw_2a, tw_2a_en, tw_2b, tw_2b_en, tw_2c, tw_2c_en
        .word tw_3a, tw_3a_en, tw_3b, tw_3b_en, tw_3c, tw_3c_en
        .word tw_4a, tw_4a_en, tw_4b, tw_4b_en, tw_4c, tw_4c_en
        .word tw_5a, tw_5a_en, tw_5b, tw_5b_en, tw_5c, tw_5c_en
        .word tw_6a, tw_6a_en, tw_6b, tw_6b_en, tw_6c, tw_6c_en
        .word tw_7a, tw_7a_en, tw_7b, tw_7b_en, tw_7c, tw_7c_en
TWL:    .res 2
TWT:    .res 2
TWB:    .word 0
TGP:    .word 4                 ; Partnerfarbe der aktiven Titelleiste
TGX:    .res 2
TGX0:   .res 2
TGY:    .res 2
TGW:    .res 2
TGH:    .res 2
TGC:    .res 2
TGQ:    .res 2
TGI:    .res 2
TGS:    .res 2
TGN:    .res 2
TGK:    .res 2
TGZW:   .res 2
TGR:    .res 2
TGT:    .res 4
TGV:    .res 6
