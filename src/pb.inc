; ================================================================
; GS/OS95: Flipper (Fensterart 35), Bank X5 (2.1.85 kurz in X9)
; Ein Tisch mit Kuppel, Abschussrinne, drei Bumpern, zwei Schleudern,
; drei Rollbahnen oben und zwei Flippern. Physik in 8.8-Festkomma,
; 3 Teilschritte je Bild. Waehrend die Kugel rollt, laeuft eine eigene
; Schleife (Tasten direkt von der Hardware), gezeichnet wird direkt auf
; den Schirm; ausserhalb davon ganz normal ueber pb_draw.
; Tasten: Leertaste halten/loslassen = Abzug, Y/Z oder Wahltaste = links,
; - oder / oder Apfeltaste = rechts, Esc = Pause, N = neues Spiel.
; ================================================================
PBKIND = 35
PB_W   = 262
PB_H   = 186
PB_TX  = WX+4                   ; Tisch (Fensterkoordinaten)
PB_TY  = WY+16
PB_TW  = 160
PB_TH  = 167
PB_PX  = WX+170                 ; Anzeige rechts
PB_G   = 2                      ; Schwerkraft je Teilschritt (1/256 Punkt)
PB_VMAX = 640                   ; hoechstens 2,5 Punkte je Teilschritt
PB_R   = 768                    ; Kugelradius 3 Punkte
PB_BG  = 13                     ; Tisch: dunkelblau
PB_BALLS = 3

        .include "pbgeom.inc"

xf_pb_open:
        lda #PBKIND
        jsr x5_find
        bcs @o
        LDAL PBON
        bne @o
        jsr pb_new
@o:     lda #PBKIND
        ldx #PB_W
        ldy #PB_H
        jsr x5_open
        rtl

pb_title:
        lda #pb_ttl
        ldx #pb_ttl_en
        jmp t5_sl

; ---------- Spiel ----------
pb_new: lda #1
        STAL PBON
        lda #0
        STAL PBDT
        STAL PBDTC
        STAL PBDTN
        STAL PBXB
        STAL PBSC
        STAL PBSC+2
        STAL PBLIT
        STAL PBST
        lda #1
        STAL PBMUL
        lda #PB_BALLS
        STAL PBBALL
pb_ball:                        ; neue Kugel auf den Abzug
        lda #152*256
        STAL PBX
        lda #159*256
        STAL PBY
        lda #0
        STAL PBVX
        STAL PBVY
        STAL PBPOW
        STAL PBLF
        STAL PBRF
        STAL PBXB
        lda #2
        STAL PBSD
        rts

; Punkte A * Bonus dazu
pb_add: ldx #0
        STAL PBT
@m:     LDAL PBT
        clc
        ADCL PBSC
        STAL PBSC
        bcc @c
        INCL PBSC+2
@c:     inx
        txa
        CMPL PBMUL
        bcc @m
        LDAL PBSD               ; nur die Punkte (es sei denn, alles steht an)
        bne @r
        lda #1
        STAL PBSD
@r:     rts

; ---------- Rechnen ----------
; A * X (vorzeichenbehaftet, 8.8) -> A. X ist immer Anteil eines Einheitsvektors
; (|X| <= 256, 9 Bit), darum nur 9 Runden: danach steht P*128 in A:BX.
pb_mul: stx TMP2
        ldx #0
        cmp #0
        bpl @a
        eor #$FFFF
        inc a
        inx
@a:     sta TMP
        lda TMP2
        bpl @b
        eor #$FFFF
        inc a
        sta TMP2
        inx
@b:     stx BW
        stz BX
        lda #0
        ldx #9
@l:     lsr TMP2
        bcc @n
        clc
        adc TMP
@n:     ror a
        ror BX
        dex
        bne @l
        asl BX                  ; P >> 8 = (A:BX) >> 15
        rol a
        ldx BW
        cpx #1
        bne @r
        eor #$FFFF
        inc a
@r:     rts
; A auf +-PB_VMAX begrenzen
pb_cap: cmp #$8000
        bcs @neg
        cmp #PB_VMAX
        bcc @r
        lda #PB_VMAX
@r:     rts
@neg:   cmp #$10000-PB_VMAX
        bcs @r
        lda #$10000-PB_VMAX
        rts
; A = PBDX*X1 + PBDY*Y1 (X1/Y1 ueber PBM1/PBM2)
pb_dot: LDAL PBDX
        pha
        LDAL PBM1
        tax
        pla
        jsr pb_mul
        STAL PBT2
        LDAL PBDY
        pha
        LDAL PBM2
        tax
        pla
        jsr pb_mul
        clc
        ADCL PBT2
        rts

; ---------- Ein Teilschritt ----------
pb_step:
        lda #0
        STAL PBFI
        jsr pb_fmove
        lda #1
        STAL PBFI
        jsr pb_fmove
        LDAL PBVY
        clc
        adc #PB_G
        jsr pb_cap
        STAL PBVY
        LDAL PBVX
        jsr pb_cap
        STAL PBVX
        LDAL PBX
        clc
        ADCL PBVX
        STAL PBX
        LDAL PBY
        clc
        ADCL PBVY
        STAL PBY
        jsr pb_pix
        LDAL PBPY               ; im Ablauf?
        cmp #170
        bcc @in
        cmp #$F000
        bcs @in
        lda #1
        STAL PBLOST
        rts
@in:    lda #0                  ; Wandstuecke
        STAL PBSEG
@s:     LDAL PBSEG
        tax
        LDAL PBPX
        CMPLX pb_segs+0
        bcc @n
        CMPLX pb_segs+4
        bcs @n
        LDAL PBPY
        CMPLX pb_segs+2
        bcc @n
        CMPLX pb_segs+6
        bcs @n
        jsr pb_seg
@n:     LDAL PBSEG
        clc
        adc #PB_SEGSZ
        STAL PBSEG
        cmp #PB_NSEG*PB_SEGSZ
        bcc @s
        lda #0                  ; Flipper
        jsr pb_flip
        lda #1
        jsr pb_flip
        LDAL PBVX
        jsr pb_cap
        STAL PBVX
        LDAL PBVY
        jsr pb_cap
        STAL PBVY
        jsr pb_pix
        LDAL PBPX               ; Notbremse: ausserhalb -> verloren
        cmp #159
        bcc @in2
        cmp #200                ; links durch die Wand (Ecke oben links): zurueck
        bcc @lo
        lda #$0300
        STAL PBX
        LDAL PBVX
        bpl @vb
        eor #$FFFF
        inc a
@vb:    STAL PBVX
        jsr pb_pix
        bra @in2
@lo:    lda #1
        STAL PBLOST
        rts
@in2:   jmp pb_roll
; Kugel in Punkten -> PBPX/PBPY
pb_pix: LDAL PBX
        xba
        and #$00FF
        STAL PBPX
        LDAL PBY
        xba
        and #$00FF
        STAL PBPY
        rts

; Wandstueck X pruefen
pb_seg: LDALX pb_segs+22        ; gefallenes Ziel: nicht da
        cmp #3
        bne @w
        phx
        jsr pb_dti
        plx
        ANDL PBDT
        beq @w
        rts
@w:     LDALX pb_segs+8
        STAL PBT
        LDAL PBX
        sec
        SBCL PBT
        STAL PBDX
        LDALX pb_segs+10
        STAL PBT
        LDAL PBY
        sec
        SBCL PBT
        STAL PBDY
        LDALX pb_segs+12
        STAL PBUX
        LDALX pb_segs+14
        STAL PBUY
        LDALX pb_segs+16
        STAL PBNX
        LDALX pb_segs+18
        STAL PBNY
        LDALX pb_segs+20
        STAL PBL
        LDALX pb_segs+22
        STAL PBKD
        lda #0
        STAL PBDK
        LDAL PBKD
        cmp #3
        bne @k
        lda #1                  ; Fallziel prallt wie eine Wand
        STAL PBDK
        lda #0
        STAL PBKD
@k:     lda #0
        STAL PBFRC
        jsr pb_coll
        bcc @r
        LDAL PBHIT
        beq @r
        LDAL PBDK
        beq @nd
        jmp pb_drop
@nd:    LDAL PBKD
        cmp #1
        bne @b
        lda #10                 ; Schleuder
        jmp pb_add
@b:     cmp #2
        bne @r
        LDAL PBSEG              ; Bumper: Nummer aus dem letzten Wort
        tax
        LDALX pb_segs+30
        xba
        lsr
        lsr
        lsr
        lsr
        and #$0003
        asl
        tax
        lda #10
        STALX PBFL
        lda #100
        jmp pb_add
@r:     rts

; Fallziel X -> A = Bit (1, 2, 4)
pb_dti: LDALX pb_segs+30
        xba
        lsr
        lsr
        lsr
        lsr
        and #$0003
        tax
        lda #1
@s:     cpx #0
        beq @r
        asl
        dex
        bra @s
@r:     rts
; Fallziel getroffen: faellt, 750 Punkte; alle drei: 5000, wieder aufstellen,
; jedes zweite Mal eine Extrakugel
pb_drop:
        LDAL PBSEG
        tax
        jsr pb_dti
        ORAL PBDT
        STAL PBDT
        lda #1
        STAL PBDTN
        lda #750
        jsr pb_add
        LDAL PBDT
        cmp #7
        bne @r
        lda #0
        STAL PBDT
        lda #5000
        jsr pb_add
        INCL PBDTC
        and #1
        bne @r
        INCL PBBALL
        lda #1
        STAL PBXB
        lda #2
        STAL PBSD
@r:     rts
; Fallziele zeichnen (stehende orange, gefallene in Tischfarbe)
pb_dtdraw:
        lda #0
        STAL PBI
@l:     LDAL PBI
        tax
        LDALX pb_segs+22
        cmp #3
        bne @n
        jsr pb_dti
        ANDL PBDT
        beq @up
        lda #PB_BG
        bra @c
@up:    lda #6
@c:     CALL setcolor
        jsr pb_slin2
@n:     LDAL PBI
        clc
        adc #PB_SEGSZ
        STAL PBI
        cmp #PB_NSEG*PB_SEGSZ
        bcc @l
        rts

; Zusammenstoss mit Strecke (PBDX/PBDY relativ zum Anfang, PBUX.. PBL PBKD)
; C=1 beruehrt; PBHIT=1 wenn die Kugel abprallte; PBTT = Abstand vom Anfang
pb_coll:
        lda #0
        STAL PBHIT
        LDAL PBUX
        STAL PBM1
        LDAL PBUY
        STAL PBM2
        jsr pb_dot
        STAL PBTT
        clc                     ; t < -2 Punkte?
        adc #512
        bmi @no
        LDAL PBL
        clc
        adc #512
        sec
        SBCL PBTT
        bmi @no                 ; t > L + 2 Punkte
        LDAL PBNX
        STAL PBM1
        LDAL PBNY
        STAL PBM2
        jsr pb_dot
        STAL PBDD
        LDAL PBFRC              ; hochschwingender Flipper: nur von oben
        beq @two
        LDAL PBDD
        clc
        adc #PB_R
        bmi @no
        LDAL PBDD
        sec
        sbc #PB_R
        bpl @no
        LDAL PBDD
        bra @hit
@two:   LDAL PBDD
        bpl @p
        eor #$FFFF              ; andere Seite: Normale umdrehen
        inc a
        pha
        LDAL PBNX
        eor #$FFFF
        inc a
        STAL PBNX
        LDAL PBNY
        eor #$FFFF
        inc a
        STAL PBNY
        pla
@p:     cmp #PB_R
        bcc @hit
@no:    clc
        rts
@hit:   eor #$FFFF              ; herausschieben um R - d
        sec
        adc #PB_R
        STAL PBK
        LDAL PBNX
        tax
        LDAL PBK
        jsr pb_mul
        clc
        ADCL PBX
        STAL PBX
        LDAL PBNY
        tax
        LDAL PBK
        jsr pb_mul
        clc
        ADCL PBY
        STAL PBY
        LDAL PBVX               ; Geschwindigkeit entlang der Normalen
        STAL PBDX
        LDAL PBVY
        STAL PBDY
        LDAL PBNX
        STAL PBM1
        LDAL PBNY
        STAL PBM2
        jsr pb_dot
        STAL PBVN
        cmp #$8000
        bcs @in
        sec                     ; entfernt sich schon
        rts
@in:    lda #1
        STAL PBHIT
        LDAL PBKD
        beq @wall
        cmp #1
        bne @bmp
        LDAL PBVN               ; Schleuder: 2*vn - 200
        asl
        sec
        sbc #200
        bra @k
@bmp:   LDAL PBVN               ; Bumper: 2*vn - 320
        asl
        sec
        sbc #320
        bra @k
@wall:  LDAL PBVN               ; Wand: 1,5*vn
        cmp #$8000
        ror a
        clc
        ADCL PBVN
@k:     STAL PBK
        LDAL PBNX
        tax
        LDAL PBK
        jsr pb_mul
        eor #$FFFF
        sec
        ADCL PBVX
        STAL PBVX
        LDAL PBNY
        tax
        LDAL PBK
        jsr pb_mul
        eor #$FFFF
        sec
        ADCL PBVY
        STAL PBVY
        sec
        rts

; Flipper A (0 links, 1 rechts) pruefen
pb_flip:
        STAL PBFI
        jsr pb_frec             ; X = Satz der aktuellen Stellung
        LDAL PBPX               ; grob: Rahmen
        CMPLX pb_fl+12
        bcs *+5
        jmp @r
        CMPLX pb_fl+16
        bcc *+5
        jmp @r
        LDAL PBPY
        CMPLX pb_fl+14
        bcs *+5
        jmp @r
        CMPLX pb_fl+18
        bcc *+5
        jmp @r
        LDAL PBFI
        bne @rt
        lda #pb_fl_px*256
        STAL PBT
        lda #pb_fl_py*256
        bra @o
@rt:    lda #pb_fr_px*256
        STAL PBT
        lda #pb_fr_py*256
@o:     STAL PBT2
        LDAL PBX
        sec
        SBCL PBT
        STAL PBDX
        LDAL PBY
        sec
        SBCL PBT2
        STAL PBDY
        LDALX pb_fl+4
        STAL PBUX
        LDALX pb_fl+6
        STAL PBUY
        LDALX pb_fl+8
        STAL PBNX
        LDALX pb_fl+10
        STAL PBNY
        lda #PB_FLEN
        STAL PBL
        lda #0
        STAL PBKD
        LDAL PBFI               ; schwingt der Flipper gerade hoch?
        asl
        tax
        LDALX PBFUP
        STAL PBFRC
        jsr pb_coll
        bcc @r
        LDAL PBFRC
        beq @r
        LDAL PBNY               ; nur von oben
        cmp #$8000
        bcc @r
        LDAL PBTT               ; Schub 160 + t/16
        cmp #$8000
        bcc @t
        lda #0
@t:     lsr
        lsr
        lsr
        lsr
        clc
        adc #160
        STAL PBK
        LDAL PBNX
        tax
        LDAL PBK
        jsr pb_mul
        clc
        ADCL PBVX
        STAL PBVX
        LDAL PBNY
        tax
        LDAL PBK
        jsr pb_mul
        clc
        ADCL PBVY
        STAL PBVY
@r:     rts
; X = Tabellenplatz (relativ zu pb_fl) fuer Flipper PBFI in seiner Stellung
pb_frec:
        LDAL PBFI
        asl
        tax
        LDALX PBLF
pb_frec2:                       ; A = Stellung, PBFI = Flipper
        sta TMP
        asl                     ; * 20
        asl
        clc
        adc TMP
        asl
        asl
        STAL PBT3
        LDAL PBFI
        beq @l
        LDAL PBT3
        clc
        adc #pb_fr-pb_fl
        tax
        rts
@l:     LDAL PBT3
        tax
        rts

; Rollbahnen oben
pb_roll:
        LDAL PBPY
        cmp #10
        bcc @r
        cmp #17
        bcs @r
        ldx #0
@l:     LDALX pb_rlx
        STAL PBT
        LDAL PBPX
        sec
        SBCL PBT
        clc
        adc #4
        cmp #9
        bcc @hit
        inx
        inx
        cpx #6
        bcc @l
@r:     rts
@hit:   txa
        lsr
        tax
        lda #1
@sh:    cpx #0
        beq @b
        asl
        dex
        bra @sh
@b:     STAL PBT
        ANDL PBLIT
        bne @r
        LDAL PBT
        ORAL PBLIT
        STAL PBLIT
        lda #500
        jsr pb_add
        LDAL PBLIT
        cmp #7
        bne @r
        lda #0                  ; alle drei: Bonus und Multiplikator
        STAL PBLIT
        lda #2000
        jsr pb_add
        lda #2
        STAL PBSD
        LDAL PBMUL
        cmp #5
        bcs @r
        INCL PBMUL
        rts
pb_rlx: .word 59, 75, 91

; ---------- Eingabe ----------
; PBKL/PBKR/PBKS gehalten, PBKE Esc gedrueckt
pb_input:
        LDAL PBTIN              ; Test: Eingabe vorgegeben
        bpl @hw
        tay
        and #1
        STAL PBKL
        tya
        lsr
        and #1
        STAL PBKR
        tya
        lsr
        lsr
        and #1
        STAL PBKS
        tya
        lsr
        lsr
        lsr
        and #1
        STAL PBKE
        rts
@hw:    sep #$20
        lda f:$E0C025
        sta TMP
        lda f:$E0C000
        sta TMP+1
        lda f:$E0C010
        rep #$20
        and #$0080
        sta TMP2                ; Taste gehalten
        lda #0
        STAL PBKE
        STAL PBKS
        lda TMP                 ; Wahltaste links, Apfel rechts
        and #$0040
        STAL PBKL
        lda TMP
        and #$0080
        STAL PBKR
        lda TMP                 ; Esc gehalten ($C000 Bit 7 ist unter dem Event
        xba                     ; Manager oft schon geloescht: $C010 zaehlt)
        and #$007F
        cmp #$1B
        bne @k
        lda TMP2
        beq @k
        lda #1
        STAL PBKE
@k:     lda TMP2
        beq @r
        lda TMP
        xba
        and #$007F
        cmp #' '
        bne @k1
        lda #1
        STAL PBKS
        rts
@k1:    ora #$20
        cmp #'y'
        beq @kl
        cmp #'z'
        bne @k2
@kl:    lda #1
        STAL PBKL
        rts
@k2:    cmp #'-'|$20
        beq @kr
        cmp #'/'|$20
        bne @r
@kr:    lda #1
        STAL PBKR
@r:     rts

; ---------- Spielschleife ----------
pb_play:
        LDAL PBST
        cmp #3
        bcc @g
        rts
@g:     lda #PBKIND             ; Zeichenursprung und Ausschnitt setzen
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
        jsr pb_clip
        CALL cur_hide
        lda #1
        STAL PBST
        jsr pb_stat
        lda #0
        STAL PBLOST
        pha
        pha
        TOOL $2503
        pla
        STAL PBTK0
        pla
@fr:    JSLF xf_ui_gsnd         ; 2.4.11: Klaenge (ui12.inc)
        LDAL PBTIN              ; Test: ohne Warten, immer 3 Teilschritte
        and #$4000
        beq @wv
        lda #3
        bra @st
@wv:    CALL waitvbl
        pha                     ; vergangene Ticks (1/60 s) * 3 Teilschritte
        pha
        TOOL $2503
        pla
        plx
        pha
        sec
        SBCL PBTK0
        tax
        pla
        STAL PBTK0
        txa
        cmp #4
        bcc @t3
        lda #3                  ; zu langsam: hoechstens 3 Ticks nachholen
@t3:    sta TMP
        asl
        clc
        adc TMP
@st:    STAL PBNS
        INCL PBFRM
        jsr pb_input
        jsr pb_mouse            ; Klick: Pause, der Klick geht an die Fenster
        bcc @nm
        lda #2
        STAL PBST
        brl @end
@nm:    LDAL PBKE
        beq @nk
        lda #2                  ; Pause
        STAL PBST
        brl @end
@nk:    LDAL PBPX               ; Kugel auf dem Abzug?
        cmp #148
        bcc @ph
        LDAL PBPY
        cmp #150
        bcc @ph
        LDAL PBKS
        beq @rel
        LDAL PBNS               ; Leertaste: spannen (je Teilschritt 1/3)
        clc
        ADCL PBPOW
        cmp #120
        bcc @pw
        lda #120
@pw:    STAL PBPOW
        bra @ph
@rel:   LDAL PBPOW
        beq @ph
        asl                     ; loslassen: Abschuss mit 160 + 16*Kraft/3
        asl
        asl
        asl
        sta TMP
        lsr
        lsr
        sta TMP2
        lsr
        lsr
        clc
        adc TMP2
        sta TMP2
        lsr
        lsr
        lsr
        lsr
        clc
        adc TMP2                ; ~ x * (1/4 + 1/16 + 1/64) ~ x/3
        clc
        adc #160
        eor #$FFFF
        inc a
        STAL PBVY
        lda #0
        STAL PBPOW
@ph:    LDAL PBNS
        beq @dr
        jsr pb_step
        LDAL PBLOST
        bne @lost
        DECL PBNS
        bra @ph
@dr:    jsr pb_frame
        brl @fr
@lost:  lda #0
        STAL PBLOST
        jsr pb_eball            ; Kugel wegwischen
        DECL PBBALL
        bne @nb
        lda #3                  ; Spiel vorbei
        STAL PBST
        jsr pb_hiscore
        bra @end
@nb:    jsr pb_ball
        jsr pb_frame
        brl @fr
@end:   CALL cur_show
        CALL clip_full
        CALL redraw_win
        rts
; Maus waehrend des Spiels: Zeiger ausserhalb des Fensters sichtbar und
; beweglich, ueber dem Tisch versteckt. C=1: Mausklick wartet (nicht abgeholt)
pb_mouse:
        LDAL PBTIN
        bpl pb_gmouse
        clc
        rts
; auch fuer Abfahrt (sf.inc): Ausschnitt KL..KB = Spielflaeche
pb_gmouse:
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
pb_clip:
        lda #PB_TX
        clc
        adc DXO
        bpl @a
        lda #0
@a:     sta KL
        lda #PB_TY
        clc
        adc DYO
        bpl @b
        lda #0
@b:     sta KT
        lda #WX+PB_W-4
        clc
        adc DXO
        cmp #320
        bcc @c
        lda #320
@c:     sta KR
        lda #PB_TY+PB_TH
        clc
        adc DYO
        cmp #186
        bcc @d
        lda #186
@d:     sta KB
        rts
; Flipper PBFI: Taste -> Stellung (hoch schnell, runter langsamer)
pb_fmove:
        LDAL PBFI
        asl
        tax
        lda #0
        STALX PBFUP
        LDAL PBFI
        bne @r
        LDAL PBKL
        bra @k
@r:     LDAL PBKR
@k:     beq @dn
        LDALX PBLF
        cmp #PB_FST
        bcs @x
        inc a
        STALX PBLF
        lda #1
        STALX PBFUP
@x:     rts
@dn:    LDALX PBLF
        beq @x
        dec a
        STALX PBLF
        rts

; Ende des Spiels: Rekord merken
pb_hiscore:
        LDAL PBSC+2
        CMPL PBHI+2
        bcc @r
        bne @n
        LDAL PBSC
        CMPL PBHI
        bcc @r
@n:     LDAL PBSC
        STAL PBHI
        LDAL PBSC+2
        STAL PBHI+2
@r:     rts

; ---------- Zeichnen im Spiel (nur Veraenderungen) ----------
; Die Kugel ist ein Sprite: vor dem Zeichnen wird der Hintergrund gesichert,
; zum Loeschen zurueckgeschrieben. Alles andere wird gezeichnet, waehrend die
; Kugel weg ist.
pb_frame:
        jsr pb_pix
        lda #0
        STAL PBNEED
        LDAL PBDTN              ; Fallziele geaendert
        bne @nd
        LDAL PBPX
        CMPL PBBX
        bne @nd
        LDAL PBPY
        CMPL PBBY
        bne @nd
        LDAL PBLF
        CMPL PBLFD
        bne @nd
        LDAL PBRF
        CMPL PBRFD
        bne @nd
        LDAL PBLIT
        CMPL PBLITD
        bne @nd
        ldx #0
@f:     LDALX PBFL
        cmp #10
        beq @nd
        cmp #1
        beq @nd
        inx
        inx
        cpx #6
        bcc @f
        bra @tick
@nd:    lda #1
        STAL PBNEED
        jsr pb_brest            ; Kugel weg
        lda #0                  ; Flipper
        STAL PBFI
        jsr pb_fupd
        lda #1
        STAL PBFI
        jsr pb_fupd
        LDAL PBDTN
        beq @tick
        lda #0
        STAL PBDTN
        jsr pb_dtdraw
@tick:  ldx #0                  ; Bumper aufleuchten lassen
@b:     LDALX PBFL
        beq @bn
        cmp #10
        beq @bd
        cmp #1
        bne @bc
@bd:    LDAL PBNEED
        beq @bc
        phx
        LDALX PBFL
        cmp #1
        bne @on
        lda #0
        STALX PBFL
@on:    txa
        lsr
        jsr pb_bump
        plx
@bc:    LDALX PBFL
        beq @bn
        cmp #1
        beq @bn                 ; bleibt bei 1, bis gezeichnet
        dec a
        STALX PBFL
@bn:    inx
        inx
        cpx #6
        bcc @b
        LDAL PBNEED
        beq @sc
        LDAL PBLIT              ; Lichter
        CMPL PBLITD
        beq @l
        jsr pb_lights
@l:     jsr pb_dball            ; Kugel neu
@sc:    LDAL PBSD               ; Anzeige
        beq @r
        cmp #2
        bcc @s1
        jmp pb_stat
@s1:    LDAL PBFRM              ; nur Punkte, hoechstens jedes 4. Bild
        and #3
        bne @r
        lda #0
        STAL PBSD
        jmp pb_score
@r:     rts
; Flipper PBFI neu zeichnen, wenn sich die Stellung geaendert hat
pb_fupd:
        LDAL PBFI
        asl
        tax
        LDALX PBLF
        CMPLX PBLFD
        beq @r
        pha
        LDALX PBLFD             ; alte Stellung loeschen
        STAL PBFA
        lda #PB_BG
        jsr pb_fline
        pla
        pha
        LDAL PBFI
        asl
        tax
        pla
        STALX PBLFD
        STAL PBFA
        jsr pb_repfl            ; Nachbarn reparieren (zeichnet auch den Flipper)
@r:     rts
; Flipper PBFI in Stellung PBFA mit Farbe A zeichnen (3 Punkte dick)
pb_fline:
        CALL setcolor
        LDAL PBFA
        jsr pb_frec2
        LDALX pb_fl+0
        STAL PLX1
        LDALX pb_fl+2
        STAL PLY1
        LDAL PBFI
        bne @r
        lda #pb_fl_px
        STAL PLX0
        lda #pb_fl_py
        bra @y
@r:     lda #pb_fr_px
        STAL PLX0
        lda #pb_fr_py
@y:     STAL PLY0
        jsr pb_line
        DECL PLY0
        DECL PLY1
        jsr pb_line
        INCL PLY0
        INCL PLY0
        INCL PLY1
        INCL PLY1
        jmp pb_line
; Rahmen des Flippers PBFI (Stellung PBFA) reparieren
pb_repfl:
        LDAL PBFI
        beq @l
        ldx #pb_fr_box-pb_fl_box
        bra @b
@l:     ldx #0
@b:     LDALX pb_fl_box
        STAL PRX0
        LDALX pb_fl_box+2
        STAL PRY0
        LDALX pb_fl_box+4
        STAL PRX1
        LDALX pb_fl_box+6
        STAL PRY1
        jmp pb_repair

; Kugel an PBPX/PBPY zeichnen (Hintergrund vorher sichern)
pb_dball:
        LDAL PBPX
        STAL PBBX
        LDAL PBPY
        STAL PBBY
        cmp #168
        bcc @d
        lda #$FFFF              ; im Ablauf: nicht zeichnen
        STAL PBBX
        rts
@d:     lda #0
        jsr pb_bcopy            ; sichern
        lda #WHITE
        CALL setcolor
        LDAL PBBX
        clc
        adc #PB_TX-1
        sta RX
        LDAL PBBY
        clc
        adc #PB_TY-2
        sta RY
        lda #3
        sta RW
        lda #5
        sta RH
        CALL fillrect
        dec RX
        inc RY
        lda #5
        sta RW
        lda #3
        sta RH
        CALL fillrect
        rts
; Kugel loeschen (Hintergrund zurueck)
pb_brest:
pb_eball:
        LDAL PBBX
        cmp #$FFFF
        beq @r
        lda #1
        jsr pb_bcopy
        lda #$FFFF
        STAL PBBX
@r:     rts
; 5 Zeilen x 4 Bytes um die Kugel PBBX/PBBY: A=0 Schirm -> PBSAV, A=1 zurueck
pb_bcopy:
        STAL PBCD
        LDAL PBBX
        clc
        adc #PB_TX-2
        clc
        adc DXO
        cmp KL
        bcc @r
        clc
        adc #6
        cmp KR
        bcs @r
        sec
        sbc #6
        lsr
        STAL PBSXB
        LDAL PBBY
        clc
        adc #PB_TY-2
        clc
        adc DYO
        STAL PBSYR
        ldx #0
@row:   phx
        LDAL PBSYR
        cmp KT
        bcc @nx
        cmp KB
        bcs @nx
        asl
        tay
        lda linetab,y
        sta PTR
        LDAL PBSXB
        tay
        LDAL PBCD
        bne @put
        lda [PTR],y
        STALX PBSAV
        iny
        iny
        lda [PTR],y
        STALX PBSAV+2
        bra @nx
@put:   LDALX PBSAV
        sta [PTR],y
        iny
        iny
        LDALX PBSAV+2
        sta [PTR],y
@nx:    INCL PBSYR
        pla
        clc
        adc #4
        tax
        cpx #20
        bcc @row
@r:     rts

; Alles im Rechteck PRX0..PRX1 / PRY0..PRY1 neu zeichnen (ausser der Kugel)
pb_repair:
        lda #0
        STAL PBI
@s:     LDAL PBI                ; Wandstuecke (ohne Bumper)
        tax
        LDALX pb_segs+22
        cmp #2
        beq @n
        LDALX pb_segs+0
        CMPL PRX1
        bcs @n
        LDALX pb_segs+4
        CMPL PRX0
        bcc @n
        LDALX pb_segs+2
        CMPL PRY1
        bcs @n
        LDALX pb_segs+6
        CMPL PRY0
        bcc @n
        jsr pb_sline
@n:     LDAL PBI
        clc
        adc #PB_SEGSZ
        STAL PBI
        cmp #PB_NSEG*PB_SEGSZ
        bcc @s
        lda #0                  ; Bumper
        STAL PBI
@b:     LDAL PBI
        asl
        asl
        tax
        LDALX pb_bmp
        sec
        sbc #11
        CMPL PRX1
        bcs @bn
        clc
        adc #22
        CMPL PRX0
        bcc @bn
        LDALX pb_bmp+2
        sec
        sbc #11
        CMPL PRY1
        bcs @bn
        clc
        adc #22
        CMPL PRY0
        bcc @bn
        LDAL PBI
        jsr pb_bump
@bn:    INCL PBI
        LDAL PBI
        cmp #3
        bcc @b
        LDAL PRY0               ; Lichter
        cmp #26
        bcs @f
        jsr pb_lights
@f:     LDAL PBFI               ; Flipper (der gerade bewegte wird danach gezeichnet)
        pha
        LDAL PBFA
        pha
        lda #0
        STAL PBFI
        jsr pb_frep1
        lda #1
        STAL PBFI
        jsr pb_frep1
        pla
        STAL PBFA
        pla
        STAL PBFI
        rts
pb_frep1:
        LDAL PBFI
        asl
        tax
        LDALX PBLFD
        STAL PBFA
        jsr pb_frec2
        LDALX pb_fl+12
        CMPL PRX1
        bcs @r
        LDALX pb_fl+16
        CMPL PRX0
        bcc @r
        LDALX pb_fl+14
        CMPL PRY1
        bcs @r
        LDALX pb_fl+18
        CMPL PRY0
        bcc @r
        lda #6
        jmp pb_fline
@r:     rts
; Wandstueck PBI als Linie zeichnen
pb_sline:
        LDAL PBI
        tax
        LDALX pb_segs+30
        xba
        and #$000F
        CALL setcolor
pb_slin2:
        LDAL PBI
        tax
        LDALX pb_segs+24
        STAL PLX0
        LDALX pb_segs+26
        STAL PLY0
        LDALX pb_segs+28
        STAL PLX1
        LDALX pb_segs+30
        and #$00FF
        STAL PLY1
        jsr pb_line
        LDAL PBI                ; Fallziel: zwei Punkte breit
        tax
        LDALX pb_segs+22
        cmp #3
        bne @r
        LDALX pb_segs+24
        inc a
        STAL PLX0
        LDALX pb_segs+26
        STAL PLY0
        LDALX pb_segs+28
        inc a
        STAL PLX1
        LDALX pb_segs+30
        and #$00FF
        STAL PLY1
        jmp pb_line
@r:     rts

; Linie PLX0/PLY0 - PLX1/PLY1 (Tischpunkte) in der aktuellen Farbe
pb_line:
        pei (CX)
        pei (IDX)
        pei (BX)
        pei (BY)
        pei (BW)
        pei (BH)
        pei (CYC)
        pei (IY)
        LDAL PLX0
        sta CX
        LDAL PLY0
        sta IDX
        LDAL PLX1
        sta CYC
        LDAL PLY1
        sta IY
        lda #1
        sta BW                  ; sx
        lda CYC
        sec
        sbc CX
        bpl @a
        eor #$FFFF
        inc a
        ldx #$FFFF
        stx BW
@a:     sta BX                  ; dx
        lda #1
        sta BH                  ; sy
        lda IY
        sec
        sbc IDX
        bpl @b
        eor #$FFFF
        inc a
        ldx #$FFFF
        stx BH
@b:     eor #$FFFF              ; dy = -|dy|
        inc a
        sta BY
        clc
        adc BX
        STAL PLE                ; err
@l:     lda CX                  ; Punkt setzen (wie setpixel, ohne Umweg)
        clc
        adc #PB_TX
        adc DXO
        tax
        lda IDX
        clc
        adc #PB_TY
        adc DYO
        cpx KR
        bcs @px
        cpx KL
        bcc @px
        cmp KB
        bcs @px
        cmp KT
        bcc @px
        asl
        tay
        lda linetab,y
        sta PTR
        txa
        lsr
        tay
        bcs @od
        sep #$20
        lda [PTR],y
        and #$0F
        ora COLHI
        sta [PTR],y
        rep #$20
        bra @px
@od:    sep #$20
        lda [PTR],y
        and #$F0
        ora COLLO
        sta [PTR],y
        rep #$20
@px:    lda CX
        cmp CYC
        bne @c
        lda IDX
        cmp IY
        beq @e
@c:     LDAL PLE
        asl
        STAL PLE2
        sec                     ; e2 >= dy ?
        sbc BY
        bvc *+5
        eor #$8000
        bmi @y
        LDAL PLE
        clc
        adc BY
        STAL PLE
        lda CX
        clc
        adc BW
        sta CX
@y:     LDAL PLE2               ; e2 <= dx ?
        sec
        sbc BX
        beq @yy
        bvc *+5
        eor #$8000
        bmi *+5
        jmp @l
@yy:    LDAL PLE
        clc
        adc BX
        STAL PLE
        lda IDX
        clc
        adc BH
        sta IDX
        brl @l
@e:     pla
        sta IY
        pla
        sta CYC
        pla
        sta BH
        pla
        sta BW
        pla
        sta BY
        pla
        sta BX
        pla
        sta IDX
        pla
        sta CX
        rts

; Bumper A (0..2) zeichnen: Ring gelb wenn er leuchtet, sonst hellblau, innen rot
pb_bump:
        STAL PBBN
        asl
        tax
        LDALX PBFL
        beq @n
        lda #YELLOW
        bra @c
@n:     lda #11
@c:     ldx #9
        jsr pb_circ
        lda #7
        ldx #7
pb_circ:                        ; Kreis um Bumper PBBN, Farbe A, Radius X (9 oder 7)
        CALL setcolor
        txa
        STAL PBRAD
        LDAL PBBN
        asl
        asl
        tax
        LDALX pb_bmp
        clc
        adc #PB_TX
        STAL PBCX
        LDALX pb_bmp+2
        clc
        adc #PB_TY
        sec
        SBCL PBRAD
        sta RY
        lda #1
        sta RH
        LDAL PBRAD
        asl
        inc a
        STAL PBT3
        ldx #0
@l:     phx
        LDAL PBRAD
        cmp #9
        beq @9
        LDALX pb_hw7
        bra @h
@9:     LDALX pb_hw9
@h:     and #$00FF
        STAL PBT
        LDAL PBCX
        sec
        SBCL PBT
        sta RX
        LDAL PBT
        asl
        inc a
        sta RW
        CALL fillrect
        inc RY
        plx
        inx
        txa
        CMPL PBT3
        bcc @l
        rts

; Lichter der Rollbahnen
pb_lights:
        LDAL PBLIT
        STAL PBLITD
        ldx #0
@l:     phx
        txa
        lsr
        tay
        LDAL PBLIT
@s:     cpy #0
        beq @t
        lsr
        dey
        bra @s
@t:     and #1
        beq @off
        lda #YELLOW
        bra @c
@off:   lda #DKGRAY
@c:     CALL setcolor
        plx
        phx
        LDALX pb_rlx
        clc
        adc #PB_TX-3
        sta RX
        lda #PB_TY+21
        sta RY
        lda #7
        sta RW
        lda #3
        sta RH
        CALL fillrect
        plx
        inx
        inx
        cpx #6
        bcc @l
        rts

; ---------- Fenster zeichnen ----------
pb_draw:
        lda #PB_TX
        sta RX
        lda #PB_TY
        sta RY
        lda #PB_TW
        sta RW
        lda #PB_TH
        sta RH
        lda #PB_BG
        jsr x5_fill
        lda #PB_TX+PB_TW        ; Anzeige
        sta RX
        lda #PB_W-6-PB_TW
        sta RW
        lda #GRAY
        jsr x5_fill
        lda #0
        STAL PBI
@s:     LDAL PBI                ; Waende
        tax
        LDALX pb_segs+22
        cmp #2
        beq @n
        cmp #3
        bne @dw
        jsr pb_dti
        ANDL PBDT
        bne @n
@dw:    jsr pb_sline
@n:     LDAL PBI
        clc
        adc #PB_SEGSZ
        STAL PBI
        cmp #PB_NSEG*PB_SEGSZ
        bcc @s
        lda #0
        jsr pb_bump
        lda #1
        jsr pb_bump
        lda #2
        jsr pb_bump
        jsr pb_lights
        lda #0
        STAL PBFI
        LDAL PBLF
        STAL PBLFD
        STAL PBFA
        lda #6
        jsr pb_fline
        lda #1
        STAL PBFI
        LDAL PBRF
        STAL PBRFD
        STAL PBFA
        lda #6
        jsr pb_fline
        jsr pb_pix
        jsr pb_dball
        lda #1
        STAL PBSD
        jmp pb_stat

; Anzeige rechts: Punkte, Kugel, Bonus, Rekord, Hilfe/Zustand
pb_stat:
        lda #0
        STAL PBSD
        lda #PB_PX
        sta RX
        lda #PB_TY
        sta RY
        lda #84
        sta RW
        lda #96
        sta RH
        lda #GRAY
        CALL setcolor
        CALL fillrect
        lda #PB_PX+4            ; Punkte (gross: schwarzes Feld, gelbe Ziffern)
        sta SX
        lda #PB_TY+2
        sta SY
        jsr t5_clr
        lda #pb_tpts
        ldx #pb_tpts_en
        jsr t5_sl
        lda #BLACK
        CALL setcolor
        jsr pb_td
        jsr pb_score
        brl pb_st2
; nur das Punktefeld
pb_score:
        lda #PB_PX+2
        sta RX
        lda #PB_TY+13
        sta RY
        lda #78
        sta RW
        lda #12
        sta RH
        lda #BLACK
        CALL setcolor
        CALL fillrect
        LDAL PBSC
        STAL PBN
        LDAL PBSC+2
        STAL PBN+2
        jsr pb_n32
        lda #PB_PX+6
        sta SX
        lda #PB_TY+15
        sta SY
        lda #YELLOW
        CALL setcolor
        lda SX
        pha
        jsr t5_draw
        pla
        sta SX
        rts
pb_st2: lda #PB_PX+4            ; Kugel n
        sta SX
        lda #PB_TY+30
        sta SY
        jsr t5_clr
        lda #pb_tball
        ldx #pb_tball_en
        jsr t5_sl
        LDAL PBDTC              ; Kugeln insgesamt: 3 + Extrakugeln
        lsr
        clc
        adc #PB_BALLS
        STAL PBT3
        inc a
        sec
        SBCL PBBALL
        beq @b0
        CMPL PBT3
        bcc @b
        beq @b
@b0:    LDAL PBT3
@b:     ldx #1
        jsr t5_num
        lda #'/'
        jsr t5_ch
        LDAL PBT3
        ldx #1
        jsr t5_num
        lda #BLACK
        CALL setcolor
        jsr pb_td
        lda #PB_TY+42           ; Bonus
        sta SY
        jsr t5_clr
        lda #pb_tmul
        ldx #pb_tmul_en
        jsr t5_sl
        LDAL PBMUL
        ldx #1
        jsr t5_num
        jsr pb_td
        lda #PB_TY+54           ; Rekord
        sta SY
        jsr t5_clr
        lda #pb_thi
        ldx #pb_thi_en
        jsr t5_sl
        jsr pb_td
        lda #PB_TY+64
        sta SY
        LDAL PBHI
        STAL PBN
        LDAL PBHI+2
        STAL PBN+2
        jsr pb_n32
        jsr pb_td
        lda #PB_TY+80           ; Zustand
        sta SY
        jsr t5_clr
        LDAL PBST
        asl
        tax
        LDAL PBXB               ; gerade eine Extrakugel gewonnen
        beq @x
        ldx #8
@x:     lda LANG
        beq @d
        LDALX pb_tste
        bra @e
@d:     LDALX pb_tst
@e:     jsr t5_s
        lda #NAVY
        CALL setcolor
        jsr pb_td
        LDAL PBST               ; im Spiel: Hilfe steht schon
        cmp #1
        bne @hf
        rts
@hf:    lda #PB_PX              ; Hilfe darunter (nur ausserhalb des Spiels)
        sta RX
        lda #PB_TY+96
        sta RY
        lda #84
        sta RW
        lda #PB_TH-96
        sta RH
        lda #GRAY
        CALL setcolor
        CALL fillrect
        lda #PB_TY+100
        sta SY
        ldx #0
@h:     phx
        jsr t5_clr
        plx
        phx
        lda LANG
        beq @hd
        LDALX pb_thle
        bra @hs
@hd:    LDALX pb_thl
@hs:    jsr t5_s
        lda #BLACK
        CALL setcolor
        jsr pb_td
        lda SY
        clc
        adc #11
        sta SY
        plx
        inx
        inx
        cpx #12
        bcc @h
        rts
; Text zeichnen, SX bleibt stehen
pb_td:  lda SX
        pha
        jsr t5_draw
        pla
        sta SX
        rts
pb_tst:  .addr pb_ts0, pb_ts1, pb_ts2, pb_ts3, pb_ts4
pb_tste: .addr pb_ts0_en, pb_ts1_en, pb_ts2_en, pb_ts3_en, pb_ts4_en
pb_thl:  .addr pb_th0, pb_th1, pb_th2, pb_th3, pb_th4, pb_th5
pb_thle: .addr pb_th0_en, pb_th1_en, pb_th2_en, pb_th3_en, pb_th4_en, pb_th5_en

; 32-Bit-Zahl PBN als Text in T5 (mit Tausenderpunkten)
pb_n32: jsr t5_clr
        lda #0
        STAL PBNZ               ; schon eine Ziffer geschrieben?
        ldx #0
@p:     lda #0
        STAL PBND
@s:     LDALX pb_p10            ; PBN - 10^k >= 0 ?
        STAL PBT2
        LDALX pb_p10+2
        STAL PBT3
        LDAL PBN
        sec
        SBCL PBT2
        STAL PBT
        LDAL PBN+2
        SBCL PBT3
        bcc @d
        STAL PBN+2
        LDAL PBT
        STAL PBN
        INCL PBND
        bra @s
@d:     LDAL PBND
        ORAL PBNZ
        bne @w
        cpx #36
        bne @nx
@w:     lda #1
        STAL PBNZ
        LDAL PBND
        clc
        adc #'0'
        phx
        jsr t5_ch
        plx
        cpx #36                 ; Tausenderpunkte
        bcs @nx
        cpx #12
        beq @dot
        cpx #24
        bne @nx
@dot:   lda #'.'
        phx
        jsr t5_ch
        plx
@nx:    inx
        inx
        inx
        inx
        cpx #40
        bcs *+5
        jmp @p
        rts
pb_p10: .dword 1000000000, 100000000, 10000000, 1000000, 100000, 10000, 1000, 100, 10, 1

; ---------- Klick / Tasten ----------
pb_click:
        LDAL PBST
        cmp #3
        bcc @p
        jsr pb_new              ; Spiel vorbei: neues Spiel
        CALL redraw_win
        rts
@p:     jmp pb_play

pb_key: lda KEYC
        cmp #$1B
        bne @k1
        CALL close_win
        rts
@k1:    and #$00DF
        cmp #'N'
        bne @k2
        jsr pb_new
        CALL redraw_win
        rts
@k2:    lda KEYC
        cmp #' '
        bne @r
        LDAL PBST
        cmp #3
        bcc @g
        jsr pb_new
        CALL redraw_win
@g:     jmp pb_play
@r:     rts

PBON:   .res 2
PBST:   .res 2                  ; 0 bereit, 1 laeuft, 2 Pause, 3 vorbei
PBX:    .res 2
PBY:    .res 2
PBVX:   .res 2
PBVY:   .res 2
PBPX:   .res 2
PBPY:   .res 2
PBBX:   .word $FFFF
PBBY:   .res 2
PBLF:   .res 2                  ; Stellung links, rechts (0..4)
PBRF:   .res 2
PBLFD:  .res 2                  ; gezeichnet
PBRFD:  .res 2
PBNEED: .res 2
PBCD:   .res 2
PBSXB:  .res 2
PBSYR:  .res 2
PBSAV:  .res 20
PBFUP:  .res 4                  ; schwingt hoch
PBFI:   .res 2
PBFA:   .res 2
PBKL:   .res 2
PBKR:   .res 2
PBKS:   .res 2
PBKE:   .res 2
PBTIN:  .res 2                  ; Test: $8000 + Bits (1 links, 2 rechts, 4 Abzug, 8 Esc)
PBPOW:  .res 2
PBLOST: .res 2
PBSC:   .res 4
PBHI:   .res 4
PBMUL:  .res 2
PBBALL: .res 2
PBLIT:  .res 2
PBLITD: .res 2
PBFL:   .res 6                  ; Bumper leuchten noch n Bilder
PBSD:   .res 2
PBSEG:  .res 2
PBI:    .res 2
PBT:    .res 2
PBT2:   .res 2
PBT3:   .res 2
PBDX:   .res 2
PBDY:   .res 2
PBUX:   .res 2
PBUY:   .res 2
PBNX:   .res 2
PBNY:   .res 2
PBL:    .res 2
PBKD:   .res 2
PBTT:   .res 2
PBK:    .res 2
PBVN:   .res 2
PBHIT:  .res 2
PBM1:   .res 2
PBM2:   .res 2
PBBN:   .res 2
PBCX:   .res 2
PLX0:   .res 2
PLY0:   .res 2
PLX1:   .res 2
PLY1:   .res 2
PLE:    .res 2
PLE2:   .res 2
PRX0:   .res 2
PRY0:   .res 2
PRX1:   .res 2
PRY1:   .res 2
PBN:    .res 4
PBDD:   .res 2
PBRDB:  .res 2
PBRAD:  .res 2
PBFRM:  .res 2
PBTK0:  .res 2
PBNS:   .res 2
PBFRC:  .res 2
PBND:   .res 2
PBNZ:   .res 2
PBDT:   .res 2                  ; gefallene Ziele (Bits)
PBDTN:  .res 2                  ; neu zeichnen
PBDTC:  .res 2                  ; alle drei so oft
PBDK:   .res 2
PBXB:   .res 2                  ; Extrakugel gewonnen (Anzeige)
