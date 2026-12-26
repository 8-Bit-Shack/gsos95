; ================================================================
; GS/OS95 2.1.89: Bildschirmschoner "Fliegende Fenster" (XCODE4)
; Fenster-Flaggen fliegen aus der Bildmitte auf den Betrachter zu
; (Tiefe z, Bildlage = Mitte + Richtung * 64 / z). Spielt Musik, richtet
; sich das Tempo nach dem Pegel der ersten vier Kanaele (xf_mu_level).
; Ende bei Taste, Klick oder Mausbewegung (wie das Linienspiel).
; ================================================================
FW_N    = 12
        .pushseg
        .segment "BSS"
FWDX:   .res FW_N*2             ; Richtung (-160..159 bzw. -100..99)
FWDY:   .res FW_N*2
FWZ:    .res FW_N*2             ; Tiefe 12..255
FWOX:   .res FW_N*2             ; zuletzt gezeichnet (zum Loeschen)
FWOY:   .res FW_N*2
FWOS:   .res FW_N*2             ; Groesse, 0 = nichts
FWI:    .res 2
FWSP:   .res 2                  ; Tempo
FWX:    .res 2
FWY:    .res 2
FWS:    .res 2
FWT:    .res 2
FWR:    .res 2                  ; Zufall
FWSV:   .res 4                  ; Maus beim Start
        .popseg

; Wahl des Schoners: spielt Musik, die Fliegenden Fenster; sonst reihum
; Sternenfeld (C=0, zeichnet snd.s), Linienspiel, Labyrinth, Fliegende Fenster
xf_ss_pick:
        JSLF xf_mu_ison
        bne @fw
        lda SSALT
        inc a
        cmp #7                  ; 2.4.12: dazu Zeichenregen, Feuerwerk, Schneefall (ui13.inc)
        bcc @g
        lda #0
@g:     sta SSALT
        bne @n
        clc
        rtl
@n:     cmp #1
        bne @m
        JSLF xf_ss_myst
        sec
        rtl
@m:     cmp #2
        bne @m3
        JSLF xf_ss_maze
        sec
        rtl
@m3:    cmp #3
        beq @fw
        cmp #4
        bne @m5
        JSLF xf_ss_rain
        sec
        rtl
@m5:    cmp #5
        bne @m6
        JSLF xf_ss_fire
        sec
        rtl
@m6:    JSLF xf_ss_snow
        sec
        rtl
@fw:    JSLF xf_ss_fly
        sec
        rtl

xf_ss_fly:
        CALL cur_hide
        CALL org0
        CALL clip_full
        lda #320
        sta CLIPR
        FILL 0,0,320,200,BLACK
        lda EVREC+12
        sta FWSV
        eor #$3C5A
        ora #1
        sta FWR
        lda EVREC+10
        sta FWSV+2
        ldx #FW_N*2-2
@i:     stx FWI
        jsr fw_new
        ldx FWI
        jsr fw_rnd              ; verteilt starten
        and #$00DF
        clc
        adc #32
        sta FWZ,x
        dex
        dex
        bpl @i
@loop:  CALL waitvbl
        JSLF xf_mu_level        ; Musik: Tempo nach Pegel
        lsr
        lsr
        lsr
        lsr
        lsr
        clc
        adc #2
        sta FWSP
        lda #BLACK              ; erst alle alten Flaggen loeschen ...
        CALL setcolor
        ldx #FW_N*2-2
@e:     stx FWI
        lda FWOS,x
        beq @en
        sta RW
        sta RH
        lda FWOX,x
        sta RX
        lda FWOY,x
        sta RY
        CALL fillrect
        ldx FWI
@en:    dex
        dex
        bpl @e
        ldx #FW_N*2-2           ; ... dann bewegen und zeichnen
@f:     stx FWI
@mv:    lda FWZ,x               ; naeher heran
        sec
        sbc FWSP
        cmp #12
        bcs @z
        jsr fw_new
        ldx FWI
        lda #255
@z:     sta FWZ,x
        jsr fw_pos              ; FWX/FWY/FWS, C=1 ausserhalb
        ldx FWI
        bcc @dr
        stz FWOS,x
        lda #8                  ; bald neu von hinten
        sta FWZ,x
        bra @nx
@dr:    lda FWX
        sta FWOX,x
        lda FWY
        sta FWOY,x
        lda FWS
        sta FWOS,x
        jsr fw_flag
        ldx FWI
@nx:    dex
        dex
        bpl @f
        ; Ende bei Taste, Klick oder Mausbewegung
        pha
        pea $002A
        pea $0000
        lda EVPTR
        pha
        TOOL $0A06              ; GetNextEvent
        CALL bz_ok              ; 2.2.6: wartet auf Eingabe, keine Sanduhr
        pla
        bne @end
        lda EVREC+12
        cmp FWSV
        bne @end
        lda EVREC+10
        cmp FWSV+2
        bne @end
        jmp @loop
@end:   CALL desktop_scb
        CALL orgr
        CALL redraw_all
        CALL cur_show
        rtl

; neue Flagge X: Richtung zufaellig, ganz hinten
fw_new: jsr fw_rnd
        and #$00FF
        sec
        sbc #128
        clc
        adc FWDX,x              ; (etwas Rest der alten Richtung)
        cmp #$8000
        ror                     ; /2, Vorzeichen bleibt
        sta FWDX,x
        jsr fw_rnd
        and #$007F
        sec
        sbc #64
        sta FWDY,x
        lda #255
        sta FWZ,x
        stz FWOS,x
        rts

; Lage der Flagge X: FWX = 160 + DX*64/Z - S/2, FWY = 100 + DY*64/Z - S/2,
; FWS = 1536/Z (4..30). C=1: ausserhalb
fw_pos: lda FWZ,x
        sta FWT
        lda #1536
        ldx FWT
        CALL gdiv
        cmp #4
        bcs *+5
        lda #4
        cmp #31
        bcc *+5
        lda #30
        and #$FFFE
        sta FWS
        ldx FWI
        lda FWDX,x
        jsr fw_proj
        clc
        adc #160
        sta FWX
        ldx FWI
        lda FWDY,x
        jsr fw_proj
        clc
        adc #100
        sta FWY
        lda FWS                 ; Mittelpunkt -> Ecke
        lsr
        sta FWT
        lda FWX
        sec
        sbc FWT
        sta FWX
        bmi @out
        clc
        adc FWS
        cmp #320
        bcs @out
        lda FWY
        sec
        sbc FWT
        sta FWY
        bmi @out
        clc
        adc FWS
        cmp #186
        bcs @out
        clc
        rts
@out:   sec
        rts
; A (vorzeichenbehaftet) * 96 / FWZ[FWI]
fw_proj:
        php
        bpl @p
        eor #$FFFF
        inc a
@p:     sta FWT             ; * 96 = * 64 + * 32
        asl
        asl
        asl
        asl
        asl
        pha
        asl
        clc
        adc 1,s
        sta 1,s
        ldx FWI
        lda FWZ,x
        tax
        pla
        CALL gdiv
        plp
        bpl @r
        eor #$FFFF
        inc a
@r:     rts

; Flagge an FWX/FWY, Groesse FWS: vier Felder rot, gruen, blau, gelb
fw_flag:
        lda FWS
        lsr
        sta RW
        sta RH
        lda FWX
        sta RX
        lda FWY
        sta RY
        lda #7
        jsr @q
        lda FWX
        clc
        adc RW
        sta RX
        lda #10
        jsr @q
        lda FWX
        sta RX
        lda FWY
        clc
        adc RH
        sta RY
        lda #4
        jsr @q
        lda FWX
        clc
        adc RW
        sta RX
        lda #9
@q:     CALL setcolor
        CALL fillrect
        rts

; Zufall (Xorshift 7/9/8, 16 Bit)
fw_rnd: lda FWR
        asl
        asl
        asl
        asl
        asl
        asl
        asl
        eor FWR
        sta FWR
        xba                     ; >> 9 = >> 8 >> 1
        and #$00FF
        lsr
        eor FWR
        sta FWR
        xba                     ; << 8
        and #$FF00
        eor FWR
        sta FWR
        rts
