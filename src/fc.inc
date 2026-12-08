; ================================================================
; GS/OS95: FreeCell (Fensterart 29), Bank X9 (seit 2.1.85)
; Spielnummern 1..32000 geben dieselben Verteilungen wie FreeCell von
; Windows (Microsofts Zufallsfolge). Bedienung wie dort: Karte anklicken,
; dann das Ziel anklicken; Doppelklick legt in eine freie Zelle.
; Mehrere Karten wandern auf einmal, soweit Zellen und leere Spalten
; reichen. Sichere Karten gehen von selbst auf die Ablagen.
; Tasten: N neues Spiel, R von vorn, U oder Apfel-Z zurueck, Esc schliesst.
; Stapel: 0..3 freie Zellen, 4..7 Ablagen (Kreuz, Karo, Herz, Pik),
; 8..15 Spalten. Karte = Wert*4 + Farbe (Wert 0 = As).
; ================================================================
FCKIND = 29
FC_W   = 320
FC_H   = 186
FC_CW  = 34                     ; Karte
FC_CH  = 44
FC_TY  = WY+18                  ; obere Reihe
FC_BY  = WY+68                  ; Spalten
FC_SY  = WY+173                 ; Statuszeile
FC_CAP = 24                     ; Platz je Stapel
FC_BG  = 5                      ; Tisch (gruen)

xf_fc_open:
        lda #FCKIND
        jsr y9_find
        bcs @o
        LDAL FCGAME
        bne @o
        jsr fc_newn
@o:     lda #FCKIND
        ldx #FC_W
        ldy #FC_H
        jsr y9_open
        rtl

fc_title:
        lda #fc_ttl
        ldx #fc_ttl
        jsr u9_sl
        LDAL FCGAME
        ldx #0
        jmp u9_num

; neues Spiel mit zufaelliger Nummer
fc_newn:
        jsr y9_rnd
        and #$7FFF
        ldx #32000
        CALL gdiv
        lda GMR
        inc a
        STAL FCGAME
; Spiel FCGAME austeilen
fc_deal:
        ldx #0                  ; alles leer
        lda #0
@z:     sep #$20
        STALX FCN
        rep #$20
        inx
        cpx #16
        bcc @z
        lda #$FFFF
        STAL FCSEL
        lda #0
        STAL FCUOK
        STAL FCWON
        ldx #0                  ; Karten 51..0
@c:     txa
        eor #$FFFF
        sec
        adc #51
        sep #$20
        STALX FCD
        rep #$20
        inx
        cpx #52
        bcc @c
        LDAL FCGAME
        STAL FCS
        lda #0
        STAL FCS+2
        STAL FCI
@m:     jsr fc_rng              ; j = 51 - r mod (52 - i)
        pha
        lda #52
        sec
        SBCL FCI
        tax
        pla
        CALL gdiv
        lda GMR
        eor #$FFFF
        sec
        adc #51
        tay                     ; j
        LDAL FCI                ; tauschen
        tax
        LDALX FCD
        and #$00FF
        pha
        tyx
        LDALX FCD
        and #$00FF
        pha
        LDAL FCI
        tax
        pla
        sep #$20
        STALX FCD
        rep #$20
        tyx
        pla
        sep #$20
        STALX FCD
        rep #$20
        INCL FCI
        cmp #52
        bcc @m
        lda #0                  ; reihum auf die 8 Spalten
        STAL FCI
@d:     LDAL FCI
        and #$0007
        clc
        adc #8
        pha
        LDAL FCI
        tax
        LDALX FCD
        and #$00FF
        plx
        jsr fc_push
        INCL FCI
        cmp #52
        bcc @d
        rts

; Microsofts Zufall: s = s*214013 + 2531011 (31 Bit), A = s >> 16
fc_rng: LDAL FCS
        STAL FCM
        LDAL FCS+2
        STAL FCM+2
        lda #0
        STAL FCS
        STAL FCS+2
        lda #$43FD              ; 214013 = $343FD
        STAL FCK
        lda #$0003
        STAL FCK+2
@l:     LDAL FCK
        ORAL FCK+2
        beq @a
        LDAL FCK
        and #1
        beq @n
        LDAL FCS
        clc
        ADCL FCM
        STAL FCS
        LDAL FCS+2
        ADCL FCM+2
        STAL FCS+2
@n:     LDAL FCM
        asl
        STAL FCM
        LDAL FCM+2
        rol
        STAL FCM+2
        LDAL FCK+2
        lsr
        STAL FCK+2
        LDAL FCK
        ror
        STAL FCK
        bra @l
@a:     LDAL FCS                ; + 2531011 = $269EC3
        clc
        adc #$9EC3
        STAL FCS
        LDAL FCS+2
        adc #$0026
        and #$7FFF
        STAL FCS+2
        rts

; ---------- Stapel ----------
; X = Stapel -> X = Stapel*24 (Anfang in FCP)
fc_base:
        txa
        asl
        asl
        asl
        STAL FCT
        asl
        clc
        ADCL FCT
        tax
        rts
; Karte A auf Stapel X
fc_push:
        STAL FCPC
        LDALX FCN
        and #$00FF
        STAL FCT2
        inc a
        sep #$20
        STALX FCN
        rep #$20
        jsr fc_base
        txa
        clc
        ADCL FCT2
        tax
        LDAL FCPC
        sep #$20
        STALX FCP
        rep #$20
        rts
; oberste Karte von Stapel X -> A ($FFFF leer)
fc_top: LDALX FCN
        and #$00FF
        bne @h
        lda #$FFFF
        rts
@h:     dec a
        STAL FCT2
        jsr fc_base
        txa
        clc
        ADCL FCT2
        tax
        LDALX FCP
        and #$00FF
        rts
; Karte Nr. A (von unten) in Stapel Y -> A
fc_at:  STAL FCT2
        tyx
        jsr fc_base
        txa
        clc
        ADCL FCT2
        tax
        LDALX FCP
        and #$00FF
        rts
; oberste Karte von Stapel X entfernen -> A
fc_pop: phx
        jsr fc_top
        plx
        pha
        LDALX FCN
        dec a
        sep #$20
        STALX FCN
        rep #$20
        pla
        rts
; Wert / Farbe / rot
fc_rank:
        lsr
        lsr
        rts
fc_suit:
        and #$0003
        rts
fc_red: and #$0003              ; Karo (1), Herz (2)
        dec a
        cmp #2
        lda #0
        bcs @r
        inc a
@r:     rts
; passt Karte A auf Spalte X? C=1 ja
fc_fits:
        STAL FCT3
        jsr fc_top
        cmp #$FFFF
        beq @y
        STAL FCT4
        jsr fc_rank
        dec a
        STAL FCT5
        LDAL FCT3
        jsr fc_rank
        CMPL FCT5
        bne @n
        LDAL FCT3
        jsr fc_red
        STAL FCT5
        LDAL FCT4
        jsr fc_red
        CMPL FCT5
        beq @n
@y:     sec
        rts
@n:     clc
        rts
; darf Karte A auf ihre Ablage? C=1 ja, X = Ablage
fc_canf:
        pha
        jsr fc_suit
        clc
        adc #4
        tax
        pla
        jsr fc_rank
        STAL FCT3
        LDALX FCN
        and #$00FF
        CMPL FCT3
        beq @y
        clc
        rts
@y:     sec
        rts
; freie Zellen -> A
fc_nfree:
        ldy #0
        ldx #0
@l:     LDALX FCN
        and #$00FF
        bne @n
        iny
@n:     inx
        cpx #4
        bcc @l
        tya
        rts
; leere Spalten ausser Stapel A -> A
fc_nempty:
        STAL FCT3
        ldy #0
        ldx #8
@l:     txa
        CMPL FCT3
        beq @n
        LDALX FCN
        and #$00FF
        bne @n
        iny
@n:     inx
        cpx #16
        bcc @l
        tya
        rts
; Laenge der geordneten Folge oben auf Spalte Y -> A
fc_seq: tyx
        LDALX FCN
        and #$00FF
        STAL FCQ                ; Anzahl
        bne @h
        lda #0
        rts
@h:     lda #1
        STAL FCQL
@l:     LDAL FCQL
        CMPL FCQ
        bcs @e
        LDAL FCQ                ; Karte unter der Folge
        sec
        SBCL FCQL
        dec a
        jsr fc_at
        STAL FCT4
        LDAL FCQ
        sec
        SBCL FCQL
        jsr fc_at
        STAL FCT3
        jsr fc_rank
        inc a
        STAL FCT5
        LDAL FCT4
        jsr fc_rank
        CMPL FCT5
        bne @e
        LDAL FCT3
        jsr fc_red
        STAL FCT5
        LDAL FCT4
        jsr fc_red
        CMPL FCT5
        beq @e
        INCL FCQL
        bra @l
@e:     LDAL FCQL
        rts

; ---------- Zug von FCA nach FCB. C=1 gezogen ----------
fc_move:
        LDAL FCA
        CMPL FCB
        bne *+5
        jmp @no
        LDAL FCA
        tax
        jsr fc_top
        cmp #$FFFF
        bne *+5
        jmp @no
        STAL FCC
        LDAL FCB
        cmp #4
        bcs @nc
        tax                     ; in eine Zelle
        LDALX FCN
        and #$00FF
        beq *+5
        jmp @no
        jsr fc_snap
        LDAL FCA
        tax
        jsr fc_pop
        pha
        LDAL FCB
        tax
        pla
        jsr fc_push
        sec
        rts
@nc:    cmp #8
        bcs @col
        LDAL FCC                ; auf die Ablage
        jsr fc_canf
        bcs *+5
        jmp @no
        txa
        STAL FCB
        jsr fc_snap
        LDAL FCA
        tax
        jsr fc_pop
        pha
        LDAL FCB
        tax
        pla
        jsr fc_push
        sec
        rts
@col:   LDAL FCA                ; in eine Spalte
        cmp #8
        bcs @cc
        LDAL FCB                ; aus einer Zelle: eine Karte
        tax
        LDAL FCC
        jsr fc_fits
        bcs *+5
        jmp @no
        lda #1
        jmp @go
@cc:    LDAL FCA                ; aus einer Spalte: so viele wie moeglich
        tay
        jsr fc_seq
        STAL FCQN
        jsr fc_nfree            ; hoechstens (Zellen+1) * 2^(leere Spalten)
        inc a
        STAL FCQM
        LDAL FCB
        jsr fc_nempty
        tax
        beq @mx
@ml:    LDAL FCQM
        asl
        STAL FCQM
        dex
        bne @ml
@mx:    LDAL FCQN
        CMPL FCQM
        bcc @k
        LDAL FCQM
@k:     STAL FCQN               ; k = min(Folge, erlaubt)
        LDAL FCB                ; Ziel leer: alle k
        tax
        LDALX FCN
        and #$00FF
        bne @kl
        LDAL FCQN
        bra @go
@kl:    LDAL FCQN               ; sonst das k, dessen Karte passt
        bne *+5
        jmp @no
        LDAL FCA
        tax
        LDALX FCN
        and #$00FF
        sec
        SBCL FCQN
        LDAL FCA
        tay
        LDALX FCN
        and #$00FF
        sec
        SBCL FCQN
        jsr fc_at
        pha
        LDAL FCB
        tax
        pla
        jsr fc_fits
        bcs @kf
        DECL FCQN
        bra @kl
@kf:    LDAL FCQN
@go:    STAL FCQN               ; FCQN Karten von FCA nach FCB
        jsr fc_snap
        LDAL FCA                ; Anfang der Folge
        tax
        LDALX FCN
        and #$00FF
        sec
        SBCL FCQN
        STAL FCQ
@mv:    LDAL FCQ
        LDAL FCA
        tay
        LDAL FCQ
        jsr fc_at
        pha
        LDAL FCB
        tax
        pla
        jsr fc_push
        INCL FCQ
        LDAL FCA
        tax
        LDALX FCN
        and #$00FF
        CMPL FCQ
        beq @fin
        bcs @mv
@fin:   LDAL FCA                ; Quelle kuerzen
        tax
        LDALX FCN
        and #$00FF
        sec
        SBCL FCQN
        sep #$20
        STALX FCN
        rep #$20
        sec
        rts
@no:    clc
        rts

; sichere Karten von selbst ablegen (Wert <= 2 oder beide andersfarbigen
; Ablagen schon bei Wert-1)
fc_auto:
@again: ldx #0
@l:     cpx #16
        bcc *+5
        jmp @r
        cpx #4
        bcc @t
        cpx #8
        bcs *+5
        jmp @nx
@t:     phx
        jsr fc_top
        plx
        cmp #$FFFF
        beq @nx
        STAL FCC
        phx
        jsr fc_canf
        plx
        bcc @nx
        LDAL FCC
        jsr fc_rank
        cmp #2
        bcc @go
        STAL FCT3               ; andersfarbige Ablagen >= Wert?
        LDAL FCC
        jsr fc_red
        beq @bl
        lda #4                  ; rot: Kreuz (4) und Pik (7)
        ldy #7
        bra @ck
@bl:    lda #5                  ; schwarz: Karo (5) und Herz (6)
        ldy #6
@ck:    phx
        tax
        LDALX FCN
        and #$00FF
        CMPL FCT3
        bcc @no
        tyx
        LDALX FCN
        and #$00FF
        CMPL FCT3
        bcc @no
        plx
@go:    txa
        STAL FCA
        LDAL FCC
        jsr fc_canf
        txa
        STAL FCB
        LDAL FCA
        tax
        jsr fc_pop
        pha
        LDAL FCB
        tax
        pla
        jsr fc_push
        jmp @again
@no:    plx
@nx:    inx
        jmp @l
@r:     LDAL FCN+4              ; gewonnen?
        and #$00FF
        STAL FCT3
        LDAL FCN+5
        and #$00FF
        clc
        ADCL FCT3
        STAL FCT3
        LDAL FCN+6
        and #$00FF
        clc
        ADCL FCT3
        STAL FCT3
        LDAL FCN+7
        and #$00FF
        clc
        ADCL FCT3
        cmp #52
        bne @x
        lda #1
        STAL FCWON
@x:     rts

; Rueckgaengig: Stand merken / zurueck
fc_snap:
        ldx #0
@l:     LDALX FCN
        STALX FCUN
        inx
        inx
        cpx #16+16*FC_CAP
        bcc @l
        lda #1
        STAL FCUOK
        rts
fc_undo:
        LDAL FCUOK
        beq @r
        ldx #0
@l:     LDALX FCUN
        STALX FCN
        inx
        inx
        cpx #16+16*FC_CAP
        bcc @l
        lda #0
        STAL FCUOK
        STAL FCWON
        lda #$FFFF
        STAL FCSEL
        CALL redraw_win
@r:     rts

; ---------- Zeichnen ----------
fc_draw:
        lda #WX+2               ; Tisch
        sta RX
        lda #WY+15
        sta RY
        lda #FC_W-4
        sta RW
        lda #FC_H-17
        sta RH
        lda #FC_BG
        jsr y9_fill
        ldx #0                  ; obere Reihe
@t:     phx
        jsr fc_slot
        plx
        phx
        jsr fc_top
        plx
        cmp #$FFFF
        beq @tn
        STAL FCC
        txa
        STAL FCI
        lda #FC_CH
        STAL FCH
        jsr fc_card
        LDAL FCI
        tax
@tn:    inx
        cpx #8
        bcc @t
        ldx #8                  ; Spalten
@c:     phx
        jsr fc_slot
        plx
        txa
        STAL FCI
        jsr fc_col
        LDAL FCI
        tax
        inx
        cpx #16
        bcc @c
        jmp fc_stat

; Lage von Stapel X -> RX/RY (und RW/RH = Karte)
fc_pos: cpx #8
        bcs @c
        txa
        ldy #FC_TY
        cpx #4
        bcc @z
        STAL FCT                ; Ablagen rechts
        lda #WX+165-4*37
        bra @x
@z:     STAL FCT
        lda #WX+5
@x:     pha
        LDAL FCT
        ldx #37
        CALL gmul
        clc
        adc 1,s
        plx
        bra @s
@c:     txa
        sec
        sbc #8
        ldx #38
        CALL gmul
        clc
        adc #WX+6
        ldy #FC_BY
@s:     sta RX
        sty RY
        lda #FC_CW
        sta RW
        lda #FC_CH
        sta RH
        rts
; leerer Platz an Stapel X (dunkler Rahmen)
fc_slot:
        jsr fc_pos
        lda #0
        sta C1
        lda #10
        sta C2
        CALL bevel
        rts
; Spalte FCI mit Versatz zeichnen
fc_col: LDAL FCI
        tax
        LDALX FCN
        and #$00FF
        STAL FCQ
        bne *+3
        rts
        jsr fc_dy               ; Versatz -> FCDY
        lda #0
        STAL FCQL
@l:     LDAL FCI
        tax
        jsr fc_pos
        LDAL FCDY
        tax
        LDAL FCQL
        CALL gmul
        clc
        adc RY
        sta RY
        LDAL FCI
        tay
        LDAL FCQL
        jsr fc_at
        STAL FCC
        LDAL FCQL               ; verdeckt: nur der Streifen
        inc a
        CMPL FCQ
        lda #FC_CH
        bcs @h
        LDAL FCDY
@h:     STAL FCH
        jsr fc_card
        INCL FCQL
        CMPL FCQ
        bcc @l
        rts
; Versatz fuer FCQ Karten: 11, sonst so, dass alles bis FC_SY-2 passt
fc_dy:  lda #11
        STAL FCDY
        LDAL FCQ
        cmp #2
        bcc @r
        dec a
        tax
        lda #FC_SY-2-FC_BY-FC_CH
        CALL gdiv
        cmp #11
        bcs @r
        cmp #3
        bcs @s
        lda #3
@s:     STAL FCDY
@r:     rts
; Karte FCC an RX/RY, sichtbare Hoehe FCH (ausgewaehlt: gelb)
fc_card:
        LDAL FCH
        sta RH
        lda #WHITE
        LDAL FCSEL
        CMPL FCI
        bne @w
        LDAL FCH                ; nur die oberste Karte markieren
        cmp #FC_CH
        bne @w
        lda #YELLOW
        bra @f
@w:     lda #WHITE
@f:     pha
        CALL setcolor
        CALL fillrect
        pla
        LDAL FCC                ; Farbe der Schrift
        jsr fc_red
        tax
        lda #BLACK
        cpx #0
        beq @b
        lda #7
@b:     CALL setcolor
        lda RX
        clc
        adc #2
        sta SX
        lda RY
        clc
        adc #2
        sta SY
        LDAL FCC
        jsr fc_rank
        jsr fc_rkch
        inc SX
        LDAL FCC
        jsr fc_suit
        asl
        tax
        LDALX fc_ssm
        sta SPR
        CALL blit1
        LDAL FCH
        cmp #FC_CH
        bne @fr
        lda RX                  ; grosses Zeichen in der Mitte
        clc
        adc #(FC_CW-11)/2
        sta SX
        lda RY
        clc
        adc #19
        sta SY
        LDAL FCC
        jsr fc_suit
        asl
        tax
        LDALX fc_sbg
        sta SPR
        CALL blit1
@fr:    lda #BLACK              ; Rahmen
        sta C1
        sta C2
        LDAL FCH
        cmp #FC_CH
        beq @fb
        inc RH                  ; verdeckt: unten offen
@fb:    CALL bevel
        rts
fc_ssm: .addr s_suit0, s_suit1, s_suit2, s_suit3
fc_sbg: .addr s_big0, s_big1, s_big2, s_big3
; Wert A als Zeichen an SX/SY
fc_rkch:
        cmp #9
        bne @n
        lda #'1'
        CALL putch
        lda #'0'
        CALL putch
        rts
@n:     tax
        lda LANG
        beq @d
        LDALX fc_rken
        bra @p
@d:     LDALX fc_rkde
@p:     and #$00FF
        CALL putch
        rts
fc_rkde: .byte "A23456789?BDK"
fc_rken: .byte "A23456789?JQK"

; Statuszeile
fc_stat:
        lda #WX+2
        sta RX
        lda #FC_SY-1
        sta RY
        lda #FC_W-4
        sta RW
        lda #11
        sta RH
        lda #GRAY
        jsr y9_fill
        jsr u9_clr
        LDAL FCWON
        beq @n
        lda #fc_twon
        ldx #fc_twon_en
        jsr u9_sl
        bra @d
@n:     lda #fc_tgame
        ldx #fc_tgame_en
        jsr u9_sl
        LDAL FCGAME
        ldx #0
        jsr u9_num
        lda #fc_tleft
        ldx #fc_tleft_en
        jsr u9_sl
        ldx #8                  ; Karten noch nicht abgelegt
        lda #0
        STAL FCT3
@l:     dex
        LDALX FCN
        and #$00FF
        clc
        ADCL FCT3
        STAL FCT3
        cpx #4
        bne @l
        lda #52
        sec
        SBCL FCT3
        ldx #0
        jsr u9_num
        lda #fc_thelp
        ldx #fc_thelp_en
        jsr u9_sl
@d:     lda #WX+6
        sta SX
        lda #FC_SY
        sta SY
        lda #BLACK
        CALL setcolor
        jmp u9_draw

; ---------- Klick ----------
; Stapel unter der Maus -> A ($FFFF keiner)
fc_hit: ldx #0
@l:     phx
        jsr fc_pos
        plx
        cpx #8
        bcc @t
        lda #FC_SY-FC_BY        ; Spalten: ganze Hoehe
        sta RH
@t:     phx
        CALL inrect
        plx
        bcs @y
        inx
        cpx #16
        bcc @l
        lda #$FFFF
        rts
@y:     txa
        rts
fc_click:
        LDAL FCWON
        bne @r
        jsr fc_hit
        cmp #$FFFF
        beq @des
        STAL FCB
        clc
        adc #100
        JSLF xf_dblclick        ; Doppelklick: in eine freie Zelle
        bcc @one
        LDAL FCB
        cmp #8
        bcc @one
        STAL FCA
        ldx #0
@fz:    LDALX FCN
        and #$00FF
        beq @fd
        inx
        cpx #4
        bcc @fz
        bra @des
@fd:    txa
        STAL FCB
        jsr fc_move
        bra @done
@one:   LDAL FCSEL
        cmp #$FFFF
        bne @to
        LDAL FCB                ; Auswahl: nur Zellen und Spalten mit Karten
        cmp #4
        bcc @s1
        cmp #8
        bcc @r
@s1:    tax
        LDALX FCN
        and #$00FF
        beq @r
        LDAL FCB
        STAL FCSEL
        CALL redraw_win
@r:     rts
@to:    STAL FCA                ; Ziel
        jsr fc_move
        bcs @done
        CALL waitvbl            ; geht nicht
@des:   lda #$FFFF
        STAL FCSEL
        CALL redraw_win
        rts
@done:  lda #$FFFF
        STAL FCSEL
        jsr fc_auto
        CALL redraw_win
        rts

fc_key: lda KEYC
        cmp #$1B
        bne @k1
        CALL close_win
        rts
@k1:    and #$00DF              ; gross
        cmp #'N'
        bne @k2
        jsr fc_newn
        bra @rd
@k2:    cmp #'R'
        bne @k3
        jsr fc_deal
        bra @rd
@k3:    cmp #'U'
        beq @u
        cmp #'Z'
        bne @r
        lda EVREC+14
        and #$0100
        beq @r
@u:     jmp fc_undo
@rd:    CALL redraw_win
@r:     rts

FCGAME: .res 2
FCSEL:  .res 2
FCWON:  .res 2
FCUOK:  .res 2
FCS:    .res 4
FCM:    .res 4
FCK:    .res 4
FCI:    .res 2
FCT:    .res 2
FCT2:   .res 2
FCT3:   .res 2
FCT4:   .res 2
FCT5:   .res 2
FCPC:   .res 2
FCDY:   .res 2
FCA:    .res 2
FCB:    .res 2
FCC:    .res 2
FCH:    .res 2
FCQ:    .res 2
FCQL:   .res 2
FCQN:   .res 2
FCQM:   .res 2
FCD:    .res 52
FCN:    .res 16                 ; Karten je Stapel
FCP:    .res 16*FC_CAP
FCUN:   .res 16+16*FC_CAP       ; Rueckgaengig
