; ================================================================
; GS/OS95: Abfahrt (Fensterart 37), Bank X5 - ein Skispiel wie SkiFree
; Pfeil links/rechts lenkt (fuenf Richtungen, gerade = am schnellsten),
; Pfeil runter = gerade. Baeume, Steine und Fahnen ausweichen; Stuerze
; kosten Zeit. Ab 2000 m kommt der Yeti - wer gerade faehrt, entkommt.
; Leertaste/Klick startet, Esc haelt an, N neues Spiel.
; Spielschleife modal wie beim Flipper. Tasten aus der Ereignisschlange
; (GetNextEvent keyDown/autoKey), sonst von $C000.
; ================================================================
SFKIND = 37
SF_W   = 200
SF_H   = 172
SF_TX  = WX+2                   ; Piste
SF_TY  = WY+15
SF_TW  = SF_W-4
SF_TH  = 142
SF_SY  = WY+159                 ; Statuszeile
SF_PY  = 36                     ; Skifahrer: feste Hoehe auf der Piste
SF_NO  = 18                     ; Hindernisse
SF_YETI = 2000

xf_sf_open:
        lda #SFKIND
        jsr x5_find
        bcs @o
        LDAL ZFON
        bne @o
        jsr sf_new
@o:     lda #SFKIND
        ldx #SF_W
        ldy #SF_H
        jsr x5_open
        rtl

sf_title:
        lda #sf_ttl
        ldx #sf_ttl_en
        jmp t5_sl

; ---------- neues Spiel ----------
sf_new: lda #1
        STAL ZFON
        lda #0
        STAL ZFST
        STAL ZFM
        STAL ZFCR
        STAL ZFDIR
        STAL ZFFALL
        STAL ZFYON
        lda #SF_TW/2-3
        STAL ZFX
        ldx #0
@o:     phx
        jsr sf_rnd_o            ; ueber die ganze Piste verteilt
        plx
        phx
        txa
        ldx #8
        CALL gmul
        clc
        adc #40
        plx
        STALX ZFOY
        inx
        inx
        cpx #SF_NO*2
        bcc @o
        rts
; Hindernis X: zufaellige Art und Spalte (Hoehe macht der Aufrufer)
sf_rnd_o:
        phx
        jsr x5_rnd
        plx
        pha
        and #$00FF
        phx
        ldx #SF_TW-8
        CALL gdiv
        lda GMR
        plx
        STALX ZFOX
        pla
        xba
        and #$0007
        cmp #5
        bcc @t                  ; 0..4 Baum
        sec
        sbc #4                  ; 1 Stein, 2 Fahne, 3 Baum
        cmp #3
        bne @a
@t:     lda #0
@a:     STALX ZFOT
        rts

; ---------- Zeichnen ----------
sf_draw:
        jsr sf_snow
        jsr sf_all
        jmp sf_stat
sf_snow:
        lda #SF_TX
        sta RX
        lda #SF_TY
        sta RY
        lda #SF_TW
        sta RW
        lda #SF_TH
        sta RH
        lda #WHITE
        jmp x5_fill
sf_all: ldx #0
@l:     phx
        jsr sf_obj
        plx
        inx
        inx
        cpx #SF_NO*2
        bcc @l
        jsr sf_yeti
        jmp sf_skier

; Bild A (Tabelle von Rechtecken: dx, dy, w, h, Farbe; 0 = Ende) bei ZFDX/ZFDY
sf_spr: tax
@l:     LDALX sf_gfx
        and #$00FF
        cmp #$FF
        beq @r
        clc
        ADCL ZFDX
        sta RX
        LDALX sf_gfx+1
        and #$00FF
        clc
        ADCL ZFDY
        sta RY
        LDALX sf_gfx+2
        and #$00FF
        sta RW
        LDALX sf_gfx+3
        and #$00FF
        sta RH
        LDALX sf_gfx+4
        and #$00FF
        phx
        jsr sf_fillc            ; nur innerhalb der Piste
        plx
        inx
        inx
        inx
        inx
        inx
        bra @l
@r:     rts
; Rechteck RX/RY/RW/RH (Pistenkoordinaten) in Farbe A, auf die Piste begrenzt
sf_fillc:
        pha
        lda RY                  ; oben abschneiden
        bpl @t
        clc
        adc RH
        bmi @no
        beq @no
        sta RH
        stz RY
@t:     lda RY                  ; unten
        cmp #SF_TH
        bcs @no
        clc
        adc RH
        cmp #SF_TH
        bcc @b
        lda #SF_TH
        sec
        sbc RY
        sta RH
@b:     lda RX
        bmi @no
        clc
        adc #SF_TX
        sta RX
        lda RY
        clc
        adc #SF_TY
        sta RY
        pla
        jmp x5_fill
@no:    pla
        rts
; Hindernis X/2 zeichnen
sf_obj: LDALX ZFOX
        STAL ZFDX
        LDALX ZFOY
        STAL ZFDY
        LDALX ZFOT
        asl
        tax
        LDALX sf_otab
        jmp sf_spr
; Hindernis X/2 loeschen (weisses Rechteck)
sf_oclr:
        LDALX ZFOX
        sta RX
        LDALX ZFOY
        sta RY
        lda #8
        sta RW
        lda #11
        sta RH
        lda #WHITE
        jmp sf_fillc
sf_skier:
        LDAL ZFX
        STAL ZFDX
        lda #SF_PY
        STAL ZFDY
        LDAL ZFFALL
        beq @s
        lda #sf_gfall-sf_gfx
        jmp sf_spr
@s:     LDAL ZFDIR
        clc
        adc #2
        asl
        tax
        LDALX sf_stab
        jmp sf_spr
sf_sclr:
        LDAL ZFX
        dec a
        sta RX
        lda #SF_PY-1
        sta RY
        lda #10
        sta RW
        lda #11
        sta RH
        lda #WHITE
        jmp sf_fillc
sf_yeti:
        LDAL ZFYON
        beq @r
        LDAL ZFYX
        STAL ZFDX
        LDAL ZFYY
        STAL ZFDY
        lda #sf_gyeti-sf_gfx
        jmp sf_spr
@r:     rts
sf_yclr:
        LDAL ZFYON
        beq @r
        LDAL ZFYX
        sta RX
        LDAL ZFYY
        sta RY
        lda #8
        sta RW
        lda #11
        sta RH
        lda #WHITE
        jmp sf_fillc
@r:     rts

sf_stat:
        lda #WX+2
        sta RX
        lda #SF_SY-1
        sta RY
        lda #SF_W-4
        sta RW
        lda #11
        sta RH
        lda #GRAY
        jsr x5_fill
        jsr t5_clr
        LDAL ZFST
        cmp #3
        bne @a
        lda #sf_tyeti           ; vom Yeti erwischt
        ldx #sf_tyeti_en
        jsr t5_sl
        bra @n
@a:     cmp #1
        beq @n
        lda #sf_thelp
        ldx #sf_thelp_en
        jsr t5_sl
        LDAL ZFM
        bne @n
        bra @d
@n:     LDAL ZFM                ; Strecke (Punkte / 4 = Meter)
        lsr
        lsr
        ldx #0
        jsr t5_num
        lda #sf_tm
        ldx #sf_tm_en
        jsr t5_sl
        LDAL ZFCR
        ldx #0
        jsr t5_num
@d:     lda #WX+6
        sta SX
        lda #SF_SY
        sta SY
        lda #BLACK
        CALL setcolor
        jmp t5_draw

; ---------- Spiel ----------
sf_play:
        LDAL ZFST
        cmp #3
        bcc @g
        rts
@g:     lda #SFKIND             ; Zeichenursprung und Ausschnitt
        jsr x5_find
        bcs @f
        rts
@f:     CALL recaddr
        sta PB
        ldy #R_X
        lda (PB),y
        sec
        sbc #WX
        sta DXO
        ldy #R_Y
        lda (PB),y
        sec
        sbc #WY
        sta DYO
        jsr sf_clip
        CALL cur_hide
        lda #1
        STAL ZFST
        jsr sf_stat
        jsr sf_clip
        pha
        pha
        TOOL $2503
        pla
        STAL ZFTK0
        pla
@fr:    JSLF xf_ui_gsnd         ; 2.4.11: Klaenge (ui12.inc)
        LDAL ZFTIN              ; Test: ohne Warten
        and #$4000
        beq @wv
        lda #1
        bra @st
@wv:    CALL waitvbl
        pha
        pha
        TOOL $2503
        pla
        plx
        pha
        sec
        SBCL ZFTK0
        tax
        pla
        STAL ZFTK0
        txa
        beq @wv
        cmp #4
        bcc @st
        lda #3
@st:    STAL ZFNT               ; Ticks dieses Bildes
        jsr sf_input
        LDAL ZFTIN              ; Maus: Klick haelt an (der Klick geht an die
        bmi @nm                 ; Fenster), Zeiger neben der Piste sichtbar
        jsr x5_gmouse
        bcs @pz
@nm:    LDAL ZFKE
        beq @nk
@pz:    lda #2                  ; Pause
        STAL ZFST
        brl @end
@nk:    jsr sf_step
        LDAL ZFST
        cmp #3
        bcc *+5
        brl @end
        INCL ZFFR               ; Anzeige alle 16 Bilder
        LDAL ZFFR
        and #$000F
        bne @fr0
        jsr sf_stat
@fr0:   LDAL ZFTIN              ; Test: begrenzte Zahl Bilder
        and #$2000
        bne *+5
        jmp @fr
        LDAL ZFTN
        dec a
        STAL ZFTN
        beq *+5
        jmp @fr
        lda #2
        STAL ZFST
@end:   CALL cur_show
        CALL clip_full
        CALL redraw_win
        rts
; Ausschnitt = Piste und Statuszeile auf dem Schirm
sf_clip:
        lda #SF_TX
        clc
        adc DXO
        bpl @a
        lda #0
@a:     sta KL
        lda #SF_TY
        clc
        adc DYO
        bpl @b
        lda #0
@b:     sta KT
        lda #SF_TX+SF_TW
        clc
        adc DXO
        cmp #320
        bcc @c
        lda #320
@c:     sta KR
        lda #SF_SY+10
        clc
        adc DYO
        cmp #186
        bcc @d
        lda #186
@d:     sta KB
        rts

; Tasten: Pfeil links $88, rechts $95, runter $8A; Esc beendet
sf_input:
        lda #0
        STAL ZFKE
        LDAL ZFTIN
        bpl @hw
        and #$00FF              ; Test: Richtung vorgegeben (-2..2 als 0..4)
        cmp #5
        bcc @td
        lda #0
        STAL ZFKE
        rts
@td:    sec
        sbc #2
        STAL ZFDIR
        rts
@hw:    pha                     ; Taste aus der Ereignisschlange: der Event Manager
        pea $0028               ; holt sie sonst vor uns aus $C000 (keyDown, autoKey)
        pea $0000
        lda EVPTR
        pha
        TOOL $0A06              ; GetNextEvent
        CALL bz_ok              ; 2.2.6: wartet auf Eingabe, keine Sanduhr
        pla
        beq @c0
        lda EVREC+2
        and #$007F
        ora #$0080
        bra @k0
@c0:    sep #$20                ; ohne Event Manager: direkt von $C000
        lda f:$E0C000
        rep #$20
        and #$00FF
        cmp #$80
        bcs @k
        rts
@k:     pha
        sep #$20
        lda f:$E0C010
        rep #$20
        pla
@k0:    STAL ZFKY
        cmp #$9B
        bne @k1
        lda #1
        STAL ZFKE
        rts
@k1:    LDAL ZFFALL             ; liegt: nichts
        bne @r
        LDAL ZFKY
        cmp #$88
        bne @k2
        LDAL ZFDIR
        cmp #$FFFE
        beq @r
        dec a
        STAL ZFDIR
        rts
@k2:    cmp #$95
        bne @k3
        LDAL ZFDIR
        cmp #2
        beq @r
        inc a
        STAL ZFDIR
        rts
@k3:    cmp #$8A
        bne @r
        lda #0
        STAL ZFDIR
@r:     rts

; ein Bild weiter: ZFNT Ticks
sf_step:
        LDAL ZFFALL             ; gestuerzt: warten
        beq @go
        sec
        SBCL ZFNT
        bpl @f1
        lda #0
@f1:    STAL ZFFALL
        bne @f2
        jsr sf_sclr
        jsr sf_skier
@f2:    jmp sf_ymove
@go:    LDAL ZFDIR              ; Tempo und Seite
        clc
        adc #2
        asl
        tax
        LDALX sf_vy
        STAL ZFVY
        LDAL ZFDIR
        clc
        adc #2
        asl
        tax
        LDALX sf_vx
        STAL ZFVX
        LDAL ZFNT
        STAL ZFI
@t:     jsr sf_sclr             ; Skifahrer zur Seite
        LDAL ZFX
        clc
        ADCL ZFVX
        bpl @x1
        lda #0
@x1:    cmp #SF_TW-8
        bcc @x2
        lda #SF_TW-8
@x2:    STAL ZFX
        LDAL ZFVY               ; Strecke
        clc
        ADCL ZFM
        STAL ZFM
        ldx #0                  ; Hindernisse nach oben
@o:     phx
        jsr sf_oclr
        plx
        LDALX ZFOY
        sec
        SBCL ZFVY
        cmp #$FFF0              ; oben heraus: unten neu
        bcc @ok
        cmp #$FFF8
        bcs @ok
        clc
        adc #SF_TH+20
        STALX ZFOY
        phx
        jsr sf_rnd_o
        plx
        bra @nx
@ok:    STALX ZFOY
@nx:    phx
        jsr sf_hit
        plx
        bcs @crash
        phx
        jsr sf_obj
        plx
        inx
        inx
        cpx #SF_NO*2
        bcc @o
        jsr sf_skier
        LDAL ZFI
        dec a
        STAL ZFI
        bne @t
        jmp sf_ymove
@crash: lda #90                 ; anderthalb Sekunden liegen
        STAL ZFFALL
        INCL ZFCR
        lda #SF_TH+20           ; Hindernis weg
        STALX ZFOY
@cr2:   inx
        inx
        cpx #SF_NO*2
        bcs @cr3
        phx
        jsr sf_obj
        plx
        bra @cr2
@cr3:   jsr sf_sclr
        jsr sf_skier
        jmp sf_ymove
; Hindernis X/2 trifft den Skifahrer? C=1 (Fahnen nicht)
sf_hit: LDALX ZFOT
        cmp #2
        beq @n
        LDALX ZFOY              ; senkrecht: Fuss des Hindernisses
        sec
        sbc #SF_PY
        clc
        adc #9
        cmp #14
        bcs @n
        LDALX ZFOX
        sec
        SBCL ZFX
        clc
        adc #6
        cmp #12
        bcs @n
        sec
        rts
@n:     clc
        rts
; Yeti: ab SF_YETI Punkten, laeuft auf den Skifahrer zu
sf_ymove:
        LDAL ZFYON
        bne @on
        LDAL ZFM
        cmp #SF_YETI*4
        bcc @r
        lda #1
        STAL ZFYON
        lda #0
        STAL ZFYX
        STAL ZFYY
@r:     rts
@on:    jsr sf_yclr
        LDAL ZFNT               ; je Tick: Yeti 2 Punkte, Abfahrt schiebt ihn zurueck
        STAL ZFI
@l:     LDAL ZFYX
        CMPL ZFX
        beq @y
        bcc @xr
        dec a
        bra @xs
@xr:    inc a
@xs:    STAL ZFYX
@y:     LDAL ZFYY
        clc
        adc #2
        sec
        SBCL ZFVY
        bpl @y1
        cmp #$FFF4
        bcs @y1
        lda #$FFF4
@y1:    STAL ZFYY
        LDAL ZFI
        dec a
        STAL ZFI
        bne @l
        jsr sf_yeti
        LDAL ZFYY               ; erwischt?
        sec
        sbc #SF_PY
        clc
        adc #6
        cmp #12
        bcs @r2
        LDAL ZFYX
        sec
        SBCL ZFX
        clc
        adc #6
        cmp #12
        bcs @r2
        lda #3
        STAL ZFST
@r2:    rts

; ---------- Klick / Tasten ----------
sf_click:
        LDAL ZFST
        cmp #3
        bcc @p
        jsr sf_new
        CALL redraw_win
        rts
@p:     jmp sf_play
sf_key: lda KEYC
        cmp #$1B
        bne @k1
        CALL close_win
        rts
@k1:    and #$00DF
        cmp #'N'
        bne @k2
        jsr sf_new
        CALL redraw_win
        rts
@k2:    lda KEYC
        cmp #' '
        bne @r
        LDAL ZFST
        cmp #3
        bcc @g
        jsr sf_new
        CALL redraw_win
@g:     jmp sf_play
@r:     rts

; ---------- Bilder ----------
; je Rechteck: dx, dy, Breite, Hoehe, Farbe; $FF = Ende
sf_gfx:
sf_gtree:  .byte 3,0,1,2,FC_BG, 2,2,3,2,FC_BG, 1,4,5,2,FC_BG, 0,6,7,2,FC_BG, 3,8,1,2,ORANGE, $FF
sf_grock:  .byte 1,6,5,3,DKGRAY, 2,5,3,1,GRAY, $FF
sf_gflag:  .byte 1,2,1,7,BLACK, 2,2,3,2,7, $FF
sf_gs0:    .byte 3,0,2,2,ORANGE, 3,2,2,4,NAVY, 0,6,3,1,BLACK, 1,7,3,1,BLACK, 2,8,3,1,BLACK, $FF
sf_gs1:    .byte 3,0,2,2,ORANGE, 3,2,2,4,NAVY, 2,6,2,3,BLACK, 4,6,2,3,BLACK, $FF
sf_gs2:    .byte 3,0,2,2,ORANGE, 3,2,2,4,NAVY, 3,6,1,4,BLACK, 5,6,1,4,BLACK, $FF
sf_gs3:    .byte 3,0,2,2,ORANGE, 3,2,2,4,NAVY, 2,6,2,3,BLACK, 4,6,2,3,BLACK, $FF
sf_gs4:    .byte 3,0,2,2,ORANGE, 3,2,2,4,NAVY, 5,6,3,1,BLACK, 4,7,3,1,BLACK, 3,8,3,1,BLACK, $FF
sf_gfall:  .byte 0,6,8,2,NAVY, 7,5,2,2,ORANGE, 0,8,8,1,BLACK, $FF
sf_gyeti:  .byte 1,0,6,4,GRAY, 0,4,8,5,GRAY, 2,1,1,1,BLACK, 5,1,1,1,BLACK, 3,3,2,1,7, 1,9,2,2,GRAY, 5,9,2,2,GRAY, $FF
sf_otab:   .word sf_gtree-sf_gfx, sf_grock-sf_gfx, sf_gflag-sf_gfx
sf_stab:   .word sf_gs0-sf_gfx, sf_gs1-sf_gfx, sf_gs2-sf_gfx, sf_gs3-sf_gfx, sf_gs4-sf_gfx
sf_vy:     .word 1, 2, 3, 2, 1     ; Abfahrt je Tick (links scharf .. rechts scharf)
sf_vx:     .word $FFFE, $FFFF, 0, 1, 2

ZFON:   .res 2
ZFST:   .res 2                  ; 0 bereit, 1 laeuft, 2 Pause, 3 vom Yeti erwischt
ZFM:    .res 2                  ; Strecke (Punkte)
ZFCR:   .res 2                  ; Stuerze
ZFDIR:  .res 2                  ; -2..2
ZFFALL: .res 2                  ; liegt noch so viele Ticks
ZFX:    .res 2
ZFVX:   .res 2
ZFVY:   .res 2
ZFNT:   .res 2
ZFI:    .res 2
ZFDX:   .res 2
ZFDY:   .res 2
ZFKE:   .res 2
ZFTK0:  .res 2
ZFFR:   .res 2
ZFTIN:  .res 2                  ; Test: $8000 + Richtung (Bit 13: ZFTN Bilder)
ZFTN:   .res 2
ZFYON:  .res 2
ZFYX:   .res 2
ZFYY:   .res 2
ZFKY:   .res 2
ZFOX:   .res SF_NO*2
ZFOY:   .res SF_NO*2
ZFOT:   .res SF_NO*2

; 2.1.85: Kopie aus pb.inc (Flipper liegt jetzt in X9)
x5_gmouse:
        pha                     ; EventAvail(Maustaste, EVREC)
        pea $0002
        pea $0000
        lda EVPTR
        pha
        TOOL $0B06
        CALL bz_ok              ; 2.2.6: wartet auf Eingabe, keine Sanduhr
        pla
        beq @mv
        sec
        rts
@mv:    lda EVREC+12
        cmp #320
        bcc @h
        lda #319
@h:     sta TMP
        lda EVREC+10
        cmp #200
        bcc @v
        lda #199
@v:     sta TMP2
        lda TMP                 ; ueber dem Fenster (mit Zeigergroesse)?
        clc
        adc #12
        cmp KL
        bcc @out
        lda TMP
        cmp KR
        bcs @out
        lda TMP2
        clc
        adc #16
        cmp KT
        bcc @out
        lda TMP2
        cmp KB
        bcs @out
        lda CURVIS
        beq @r
        CALL cur_hide
@r:     clc
        rts
@out:   lda CURVIS
        beq @go
        lda TMP2
        cmp MY
        bne @go
        lda TMP
        cmp MX
        beq @r
@go:    lda KL                  ; Zeiger nicht am Tisch abschneiden
        pha
        lda KR
        pha
        lda KT
        pha
        lda KB
        pha
        CALL clip_full
        lda TMP2
        CALL move_to
        pla
        sta KB
        pla
        sta KT
        pla
        sta KR
        pla
        sta KL
        clc
        rts

; Ausschnitt = Tisch und Anzeige des Fensters, auf dem Schirm, ueber der Taskleiste
