; ================================================================
; GS/OS95: Spider-Solitaer (Fensterart 36), Bank X9 (seit 2.1.85)
; 104 Karten in 10 Spalten (4 x 6, 6 x 5, die oberste offen), 50 bleiben
; zum Austeilen (5 x 10). Absteigende Folgen in einer Farbe ziehen als
; Ganzes; jede Karte darf auf eine um eins hoehere, leere Spalten nehmen
; alles. Eine vollstaendige Folge K..A einer Farbe geht von selbst weg.
; Bedienung: Karte anklicken (die Folge ab dort), dann die Zielspalte.
; Austeilen: Klick auf "Austeilen" unten rechts oder Leertaste/D.
; Tasten: N neu, 1/2/4 Farben (neues Spiel), U oder Apfel-Z zurueck, Esc.
; Karte = Wert*4 + Farbe wie bei FreeCell (gezeichnet mit fc_card).
; ================================================================
ZPKIND = 36
SP_W   = 318
SP_CW  = 28                     ; schmale Karten (10 Spalten)
SP_H   = 186
SP_TY  = WY+16
SP_SY  = WY+173
SP_CAP = 48
SP_AV  = SP_SY-2-SP_TY-FC_CH    ; Platz fuer die Versaetze
        .pushseg
        .segment "BSS"
ZPA0:   .res 2                  ; aktuelle Spalte
ZPFT:   .res 2
        .popseg

xf_sp_open:
        lda #ZPKIND
        jsr y9_find
        bcs @o
        LDAL ZPSUIT
        bne @g
        lda #1
        STAL ZPSUIT
@g:     LDAL ZPON
        bne @o
        jsr sp_new
@o:     lda #ZPKIND
        ldx #SP_W
        ldy #SP_H
        jsr y9_open
        rtl

sp_title:
        lda #sp_ttl
        ldx #sp_ttl_en
        jmp u9_sl

; ---------- Austeilen ----------
sp_new: lda #1
        STAL ZPON
        ldx #0                  ; Stapel der 104 Karten in ZPU
@d:     txa
        ldy #13                 ; Wert = k mod 13, Satz = k / 13
        jsr sp_divy
        STAL ZPT                ; Satz
        LDAL ZPT2               ; Wert
        asl
        asl
        STAL ZPT2
        LDAL ZPSUIT
        cmp #4
        beq @f4
        cmp #2
        beq @f2
        lda #3                  ; eine Farbe: Pik
        bra @fs
@f2:    LDAL ZPT                ; zwei Farben: Pik und Herz
        and #1
        eor #1
        inc a
        inc a
        bra @fs
@f4:    LDAL ZPT
        and #3
@fs:    ORAL ZPT2
        sep #$20
        STALX ZPU
        rep #$20
        inx
        cpx #104
        bcc @d
        ldx #103                ; mischen
@m:     phx
        jsr y9_rnd
        and #$7FFF
        pha
        lda 3,s
        inc a
        tax
        pla
        CALL gdiv
        lda GMR
        STAL ZPT                ; j
        plx
        LDALX ZPU
        and #$00FF
        STAL ZPT2
        phx
        LDAL ZPT
        tax
        LDALX ZPU
        plx
        sep #$20
        STALX ZPU
        rep #$20
        phx
        LDAL ZPT
        tax
        LDAL ZPT2
        sep #$20
        STALX ZPU
        rep #$20
        plx
        dex
        bne @m
        ldx #0                  ; Spalten
        lda #0
        STAL ZPK                ; naechste Karte
@c:     txa
        cmp #4
        lda #5
        bcs @n5
        lda #6
@n5:    sep #$20
        STALX ZPN
        dec a
        STALX ZPV
        rep #$20
        and #$00FF
        STAL ZPT3               ; Anzahl - 1
        lda #0
        STAL ZPI
@cc:    phx
        LDAL ZPK
        tax
        LDALX ZPU
        and #$00FF
        STAL ZPC
        INCL ZPK
        plx
        phx
        LDAL ZPI
        jsr sp_off
        LDAL ZPC
        sep #$20
        STALX ZPP
        rep #$20
        plx
        INCL ZPI
        LDAL ZPI
        CMPL ZPT3
        bcc @cc
        beq @cc
        inx
        cpx #10
        bcc @c
        ldx #0                  ; Rest zum Austeilen
@s:     phx
        LDAL ZPK
        tax
        LDALX ZPU
        plx
        sep #$20
        STALX ZPS
        rep #$20
        INCL ZPK
        inx
        cpx #50
        bcc @s
        lda #50
        STAL ZPSN
        lda #0
        STAL ZPF
        STAL ZPMV
        STAL ZPWON
        STAL ZPUOK
        lda #$FFFF
        STAL ZPSEL
        rts
; A / Y -> ZPT2 = Rest, A = Quotient (kleine Zahlen)
sp_divy:
        phx
        tyx
        CALL gdiv
        pha
        lda GMR
        STAL ZPT2
        pla
        plx
        rts

; X = Spalte, A = Platz -> X = Versatz in ZPP
sp_off: STAL ZPO
        txa
        asl
        asl
        asl
        asl
        STAL ZPO2
        asl
        clc
        ADCL ZPO2
        clc
        ADCL ZPO
        tax
        rts
; Karte A der Spalte X -> A
sp_get: jsr sp_off
        LDALX ZPP
        and #$00FF
        rts
; Anzahl der Spalte X -> A
sp_cnt: LDALX ZPN
        and #$00FF
        rts

; ---------- Rueckgaengig ----------
sp_save:
        ldx #0
@l:     LDALX ZPBLK
        STALX ZPU
        inx
        inx
        cpx #ZPBLKE-ZPBLK
        bcc @l
        lda #1
        STAL ZPUOK
        rts
sp_undo:
        LDAL ZPUOK
        beq @r
        ldx #0
@l:     LDALX ZPU
        STALX ZPBLK
        inx
        inx
        cpx #ZPBLKE-ZPBLK
        bcc @l
        lda #0
        STAL ZPUOK
        STAL ZPWON
        lda #$FFFF
        STAL ZPSEL
        CALL redraw_win
@r:     rts

; ---------- Regeln ----------
; Folge ab Platz A in Spalte X gueltig (offen, absteigend, eine Farbe)? C=1
sp_run: STAL ZPI
        stx ZPA0
        LDALX ZPV
        and #$00FF
        CMPL ZPI
        beq @a
        bcs @n                  ; verdeckt
@a:     jsr sp_cnt
        STAL ZPT3
        LDAL ZPI
        CMPL ZPT3
        bcs @n
@l:     LDAL ZPI
        inc a
        CMPL ZPT3
        bcs @y
        ldx ZPA0
        LDAL ZPI
        jsr sp_get
        STAL ZPT
        ldx ZPA0
        LDAL ZPI
        inc a
        jsr sp_get
        STAL ZPT2
        LDAL ZPT                ; gleiche Farbe
        EORL ZPT2
        and #3
        bne @n
        LDAL ZPT2               ; Wert eins kleiner
        clc
        adc #4
        CMPL ZPT
        bne @n
        INCL ZPI
        bra @l
@y:     ldx ZPA0
        sec
        rts
@n:     ldx ZPA0
        clc
        rts

; Folge ab ZPSI aus Spalte ZPSEL nach Spalte A ziehen. C=1 gezogen
sp_move:
        STAL ZPB
        CMPL ZPSEL
        bne *+5
        jmp @no
        LDAL ZPSEL
        tax
        jsr sp_cnt
        sec
        SBCL ZPSI
        STAL ZPMN               ; Anzahl
        LDAL ZPB
        tax
        jsr sp_cnt
        STAL ZPT3
        beq @ok                 ; leere Spalte: alles
        clc
        ADCL ZPMN
        cmp #SP_CAP
        bcc *+5
        jmp @no
        LDAL ZPB
        tax
        LDAL ZPT3
        dec a
        jsr sp_get              ; oberste Karte des Ziels
        STAL ZPT
        LDAL ZPSEL
        tax
        LDAL ZPSI
        jsr sp_get
        lsr
        lsr
        inc a
        STAL ZPT2
        LDAL ZPT
        lsr
        lsr
        CMPL ZPT2
        beq *+5
        jmp @no
@ok:    jsr sp_save
        lda #0                  ; Karten kopieren
        STAL ZPI
@cp:    LDAL ZPI
        CMPL ZPMN
        bcs @cd
        LDAL ZPSEL
        tax
        LDAL ZPSI
        clc
        ADCL ZPI
        jsr sp_get
        STAL ZPC
        LDAL ZPB
        tax
        jsr sp_cnt
        clc
        ADCL ZPI
        jsr sp_off
        LDAL ZPC
        sep #$20
        STALX ZPP
        rep #$20
        INCL ZPI
        bra @cp
@cd:    LDAL ZPB                ; Anzahlen
        tax
        jsr sp_cnt
        clc
        ADCL ZPMN
        sep #$20
        STALX ZPN
        rep #$20
        LDAL ZPSEL
        tax
        LDAL ZPSI
        sep #$20
        STALX ZPN
        rep #$20
        jsr sp_flip
        INCL ZPMV
        LDAL ZPB
        tax
        jsr sp_done
        sec
        rts
@no:    clc
        rts

; oberste Karte der Spalte X aufdecken, wenn noetig
sp_flip:
        jsr sp_cnt
        beq @r
        sta ZPFT
        LDALX ZPV
        and #$00FF
        cmp ZPFT
        bcc @r
        dec a
        sep #$20
        STALX ZPV
        rep #$20
@r:     rts

; vollstaendige Folge K..A oben auf Spalte X? dann weg
sp_done:
        stx ZPA0
        jsr sp_cnt
        cmp #13
        bcc @r
        sec
        sbc #13
        STAL ZPK2               ; Anfang
        jsr sp_run
        bcc @r
        LDAL ZPK2               ; ist es ein Koenig?
        jsr sp_get
        lsr
        lsr
        cmp #12
        bne @r
        ldx ZPA0
        LDAL ZPK2
        sep #$20
        STALX ZPN
        rep #$20
        jsr sp_flip
        INCL ZPF
        LDAL ZPF
        cmp #8
        bcc @r
        lda #1
        STAL ZPWON
@r:     ldx ZPA0
        rts

; zehn Karten austeilen (keine Spalte darf leer sein)
sp_deal:
        LDAL ZPSN
        bne @a
@no:    clc
        rts
@a:     ldx #0
@e:     jsr sp_cnt
        beq @no
        inx
        cpx #10
        bcc @e
        jsr sp_save
        ldx #0
@l:     phx
        LDAL ZPSN
        dec a
        STAL ZPSN
        tax
        LDALX ZPS
        and #$00FF
        STAL ZPC
        plx
        phx
        jsr sp_cnt
        jsr sp_off
        LDAL ZPC
        sep #$20
        STALX ZPP
        rep #$20
        plx
        LDALX ZPN
        inc a
        sep #$20
        STALX ZPN
        rep #$20
        inx
        cpx #10
        bcc @l
        ldx #0
@dn:    jsr sp_done
        inx
        cpx #10
        bcc @dn
        INCL ZPMV
        sec
        rts

; ---------- Zeichnen ----------
; Versaetze der Spalte X -> ZPDD (verdeckt), ZPDU (offen)
sp_geom:
        lda #4
        STAL ZPDD
        lda #11
        STAL ZPDU
        LDALX ZPV
        and #$00FF
        STAL ZPGK
        jsr sp_cnt
        sec
        SBCL ZPGK
        dec a                   ; offene Abstaende
        bmi @r
        beq @r
        STAL ZPGU
        LDAL ZPGK               ; verdeckt * 4
        asl
        asl
        STAL ZPGD
        LDAL ZPGU
        ldx #11
        CALL gmul
        clc
        ADCL ZPGD
        cmp #SP_AV+1
        bcc @r
        LDAL ZPGU
        tax
        lda #SP_AV
        sec
        SBCL ZPGD
        CALL gdiv
        cmp #3
        bcs @s
        lda #3
@s:     STAL ZPDU
@r:     rts
; y des Platzes A (nach sp_geom der Spalte) -> A
sp_y:   STAL ZPGY
        CMPL ZPGK
        bcc @d
        LDAL ZPGK               ; verdeckte ganz
        asl
        asl
        STAL ZPGD
        LDAL ZPGY
        sec
        SBCL ZPGK
        tax
        LDAL ZPDU
        CALL gmul
        clc
        ADCL ZPGD
        clc
        adc #SP_TY
        rts
@d:     asl
        asl
        clc
        adc #SP_TY
        rts
; x der Spalte X -> A
sp_x:   txa
        phx
        ldx #31
        CALL gmul
        plx
        clc
        adc #WX+4
        rts

sp_draw:
        lda #WX+2               ; Tisch
        sta RX
        lda #WY+15
        sta RY
        lda #SP_W-4
        sta RW
        lda #SP_H-17
        sta RH
        lda #FC_BG
        jsr y9_fill
        lda #$FFFE              ; (keine FreeCell-Markierung)
        STAL FCI
        ldx #0
@c:     phx
        jsr sp_col
        plx
        inx
        cpx #10
        bcc @c
        jmp sp_stat

sp_col: stx ZPA0
        jsr sp_geom
        ldx ZPA0
        jsr sp_cnt
        STAL ZPT3
        bne @n
        ldx ZPA0                ; leer: Rahmen
        jsr sp_x
        sta RX
        lda #SP_TY
        sta RY
        lda #SP_CW
        sta RW
        lda #FC_CH
        sta RH
        lda #TEAL
        jmp y9_fill
@n:     lda #0
        STAL ZPI
@l:     ldx ZPA0
        jsr sp_x
        sta RX
        LDAL ZPI
        jsr sp_y
        sta RY
        lda #SP_CW
        sta RW
        LDAL ZPI                ; sichtbare Hoehe
        inc a
        CMPL ZPT3
        lda #FC_CH
        bcs @h
        LDAL ZPI
        CMPL ZPGK
        LDAL ZPDU
        bcs @h
        LDAL ZPDD
@h:     STAL FCH
        ldx ZPA0
        LDAL ZPI
        CMPL ZPGK
        bcs @up
        LDAL FCH                ; Rueckseite
        sta RH
        lda #WHITE
        jsr y9_fill
        inc RX
        inc RY
        dec RW
        dec RW
        dec RH
        LDAL FCH
        cmp #FC_CH
        bne @b2
        dec RH
@b2:    lda #NAVY
        jsr y9_fill
        bra @nx
@up:    ldx ZPA0
        LDAL ZPI
        jsr sp_get
        STAL FCC
        jsr fc_card
        LDAL ZPSEL              ; ausgewaehlt: roter Streifen
        cmp ZPA0
        bne @nx
        LDAL ZPI
        CMPL ZPSI
        bcc @nx
        ldx ZPA0
        jsr sp_x
        sta RX
        LDAL ZPI
        jsr sp_y
        sta RY
        lda #2
        sta RW
        LDAL FCH
        sta RH
        lda #7
        jsr y9_fill
@nx:    INCL ZPI
        LDAL ZPI
        CMPL ZPT3
        bcs *+5
        brl @l
        rts

sp_stat:
        lda #WX+2
        sta RX
        lda #SP_SY-1
        sta RY
        lda #SP_W-4
        sta RW
        lda #11
        sta RH
        lda #GRAY
        jsr y9_fill
        jsr u9_clr
        LDAL ZPWON
        beq @n
        lda #sp_twon
        ldx #sp_twon_en
        jsr u9_sl
        bra @d
@n:     lda #sp_tdone
        ldx #sp_tdone_en
        jsr u9_sl
        LDAL ZPF
        ldx #0
        jsr u9_num
        lda #sp_tmv
        ldx #sp_tmv_en
        jsr u9_sl
        LDAL ZPMV
        ldx #0
        jsr u9_num
@d:     lda #WX+6
        sta SX
        lda #SP_SY
        sta SY
        lda #BLACK
        CALL setcolor
        jsr u9_draw
        LDAL ZPSN               ; "Austeilen (k)" rechts
        beq @r
        jsr u9_clr
        lda #sp_tdeal
        ldx #sp_tdeal_en
        jsr u9_sl
        LDAL ZPSN
        ldx #10
        CALL gdiv
        ldx #0
        jsr u9_num
        lda #')'
        jsr u9_ch
        lda #WX+SP_W-86
        sta SX
        lda #SP_SY
        sta SY
        lda #NAVY
        CALL setcolor
        jmp u9_draw
@r:     rts

; ---------- Klick ----------
sp_click:
        LDAL ZPWON
        beq *+3
        rts
        lda MY                  ; Statuszeile rechts: austeilen
        sec
        sbc DYO
        cmp #SP_SY-1
        bcc @col
        lda MX
        sec
        sbc DXO
        cmp #WX+SP_W-90
        bcc @r
        jsr sp_deal
        bcs @rd
        CALL waitvbl
@r:     rts
@col:   lda MX                  ; Spalte
        sec
        sbc DXO
        sec
        sbc #WX+4
        bcc @none
        ldx #31
        CALL gdiv
        cmp #10
        bcs @none
        STAL ZPB
        lda GMR
        cmp #SP_CW
        bcs @none
        LDAL ZPSEL
        cmp #$FFFF
        beq @sel
        LDAL ZPB                ; Ziel
        jsr sp_move
        bcs @rd0
        CALL waitvbl
@rd0:   lda #$FFFF
        STAL ZPSEL
@rd:    CALL redraw_win
        rts
@none:  lda #$FFFF
        STAL ZPSEL
        bra @rd
@sel:   LDAL ZPB                ; Karte unter der Maus
        tax
        stx ZPA0
        jsr sp_cnt
        beq @r
        STAL ZPT3
        jsr sp_geom
        lda MY
        sec
        sbc DYO
        STAL ZPMY
        LDAL ZPT3
        dec a
        STAL ZPI
@f:     LDAL ZPI
        jsr sp_y
        CMPL ZPMY
        beq @hit
        bcc @hit
        LDAL ZPI
        bne *+5
        jmp @r
        dec a
        STAL ZPI
        bra @f
@hit:   clc                     ; unter der Karte?
        adc #FC_CH
        CMPL ZPMY
        bcs *+5
        jmp @r
        LDAL ZPI
        STAL ZPC
        ldx ZPA0
        jsr sp_run              ; (benutzt ZPI)
        bcc @rd0
        LDAL ZPC
        STAL ZPSI
        LDAL ZPB
        STAL ZPSEL
        brl @rd

; ---------- Tasten ----------
sp_key: lda KEYC
        cmp #$1B
        bne @k1
        CALL close_win
        rts
@k1:    cmp #' '
        beq @dl
        cmp #'1'
        beq @s
        cmp #'2'
        beq @s
        cmp #'4'
        bne @k2
@s:     and #$000F
        STAL ZPSUIT
        bra @nw
@k2:    and #$00DF
        cmp #'D'
        beq @dl
        cmp #'N'
        bne @k3
@nw:    jsr sp_new
        bra @rd
@k3:    cmp #'U'
        beq @u
        cmp #'Z'
        bne @r
        lda EVREC+14
        and #$0100
        beq @r
@u:     jmp sp_undo
@dl:    LDAL ZPWON
        bne @r
        jsr sp_deal
        bcs @rd
        CALL waitvbl
        rts
@rd:    lda #$FFFF
        STAL ZPSEL
        CALL redraw_win
@r:     rts

; ---------- Daten ----------
ZPON:   .res 2
ZPSUIT: .res 2
ZPSEL:  .res 2
ZPSI:   .res 2
ZPWON:  .res 2
ZPUOK:  .res 2
ZPB:    .res 2
ZPC:    .res 2
ZPI:    .res 2
ZPK:    .res 2
ZPT:    .res 2
ZPT2:   .res 2
ZPT3:   .res 2
ZPO:    .res 2
ZPO2:   .res 2
ZPMN:   .res 2
ZPMY:   .res 2
ZPDD:   .res 2
ZPDU:   .res 2
ZPGK:   .res 2
ZPGU:   .res 2
ZPGD:   .res 2
ZPGY:   .res 2
ZPK2:   .res 2
ZPBLK:
ZPN:    .res 10
ZPV:    .res 10
ZPP:    .res 10*SP_CAP
ZPS:    .res 50
ZPSN:   .res 2
ZPF:    .res 2
ZPMV:   .res 2
ZPBLKE:
ZPU:    .res ZPBLKE-ZPBLK+2
