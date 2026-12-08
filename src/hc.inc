; ================================================================
; GS/OS95: Hearts (Fensterart 34), Bank X9 (seit 2.1.85)
; Du (Sueden) gegen Westen, Norden, Osten. Regeln wie unter Windows:
; drei Karten weitergeben (links, rechts, gegenueber, keine), Kreuz 2
; spielt aus, Farbe bedienen, Herz erst nach dem ersten Herz ausspielen,
; im ersten Stich keine Punkte. Herz 1 Punkt, Pik-Dame 13, alle 26 =
; "Mond geschossen" (die anderen bekommen 26). Ende bei 100 Punkten.
; Karten wie bei FreeCell: Wert*4 + Farbe (Wert 0 = As, Farbe 0 Kreuz,
; 1 Karo, 2 Herz, 3 Pik). Zeichnen mit fc_card.
; Spieler: 0 Sueden (du), 1 Westen, 2 Norden, 3 Osten (Reihenfolge so).
; ================================================================
HCKIND = 34
HC_W   = 320
HC_H   = 186
HC_HY  = WY+124                 ; eigene Karten
HC_DX  = 18                     ; Abstand der Handkarten
HC_SY  = WY+173                 ; Statuszeile
HQS    = 11*4+3                 ; Pik-Dame
HC2    = 1*4+0                  ; Kreuz 2

xf_hc_open:
        lda #HCKIND
        jsr y9_find
        bcs @o
        LDAL ZHCON
        bne @o
        jsr hc_newgame
@o:     lda #HCKIND
        ldx #HC_W
        ldy #HC_H
        jsr y9_open
        rtl

hh_title:
        lda #hc_ttl
        ldx #hc_ttl
        jmp u9_sl

; ---------- Spielablauf ----------
hc_newgame:
        lda #1
        STAL ZHCON
        lda #0
        STAL ZHDEAL
        ldx #6
@z:     STALX ZHSC
        dex
        dex
        bpl @z
hc_deal:
        ldx #0                  ; Karten 0..51 mischen
@c:     txa
        sep #$20
        STALX ZHDK
        rep #$20
        inx
        cpx #52
        bcc @c
        lda #51
        STAL ZHI
@m:     LDAL ZHI                 ; Fisher-Yates
        inc a
        jsr y9_rndn
        STAL ZHT3                ; j
        tax
        LDALX ZHDK
        and #$00FF
        STAL ZHT2                ; a[j]
        LDAL ZHI
        tax
        LDALX ZHDK
        and #$00FF
        pha                     ; a[i]
        LDAL ZHT2
        sep #$20
        STALX ZHDK               ; a[i] = a[j]
        rep #$20
        LDAL ZHT3
        tax
        pla
        sep #$20
        STALX ZHDK               ; a[j] = altes a[i]
        rep #$20
        DECL ZHI
        bpl @m
        ldx #0                  ; reihum je 13 Karten
@d:     txa
        STAL ZHK
        and #$0003
        jsr hc_hbase
        txa
        STAL ZHJ
        LDAL ZHK
        lsr
        lsr
        clc
        ADCL ZHJ
        STAL ZHJ
        LDAL ZHK
        tax
        LDALX ZHDK
        and #$00FF
        pha
        LDAL ZHJ
        tax
        pla
        sep #$20
        STALX ZHH
        rep #$20
        LDAL ZHK
        tax
        inx
        cpx #52
        bcc @d
        ldx #6
        lda #13
@n:     STALX ZHCN
        dex
        dex
        bpl @n
        lda #0
        STAL ZHP
@s:     LDAL ZHP                 ; sortieren
        jsr hc_sort
        INCL ZHP
        LDAL ZHP
        cmp #4
        bcc @s
        ldx #6                  ; Punkte der Runde, Stich leer
        lda #0
@p:     STALX ZHPT
        dex
        dex
        bpl @p
        jsr hc_tclr
        lda #0
        STAL ZHBRK
        STAL ZHSEL
        lda #1
        STAL ZHFIRST
        LDAL ZHDEAL
        and #$0003
        STAL ZHPASS
        INCL ZHDEAL
        LDAL ZHPASS
        cmp #3
        beq hc_start
        lda #0                  ; weitergeben
        STAL ZHST
        rts

; Stich leeren
hc_tclr:
        lda #$FFFF
        ldx #6
@l:     STALX ZHT
        dex
        dex
        bpl @l
        lda #0
        STAL ZHCNT
        rts

; Spiel beginnen: wer Kreuz 2 hat, spielt aus
hc_start:
        lda #0
        STAL ZHP
@l:     LDAL ZHP
        jsr hc_hbase
        ldy #13
@c:     LDALX ZHH
        and #$00FF
        cmp #HC2
        beq @f
        inx
        dey
        bne @c
        INCL ZHP
        LDAL ZHP
        cmp #4
        bcc @l
        lda #0
        STAL ZHP
@f:     LDAL ZHP
        STAL ZHLEAD
        STAL ZHTURN
        lda #1
        STAL ZHST
        rts

; Spieler A -> X = A*13 (Anfang in ZHH)
hc_hbase:
        STAL ZHB1
        asl
        asl
        STAL ZHB2
        asl
        clc
        ADCL ZHB2
        clc
        ADCL ZHB1
        tax
        rts
; Spieler A -> X = A*2
hc_x2:  asl
        tax
        rts
; Anzahl Karten von Spieler A -> A
hc_cnt: jsr hc_x2
        LDALX ZHCN
        rts
; Wert (2 = 1 .. As = 13) von Karte A
hc_val: lsr
        lsr
        bne @r
        lda #13
@r:     rts
hc_suit:
        and #$0003
        rts
; Punkte von Karte A
hc_pts: cmp #HQS
        bne @h
        lda #13
        rts
@h:     and #$0003
        cmp #2
        bne @z
        lda #1
        rts
@z:     lda #0
        rts

; Hand von Spieler A nach Farbe und Wert sortieren (Einfuegen)
hc_sort:
        STAL ZHSP
        jsr hc_cnt
        STAL ZHSN
        LDAL ZHSP
        jsr hc_hbase
        txa
        STAL ZHSB
        lda #1
        STAL ZHSI
@o:     LDAL ZHSI
        CMPL ZHSN
        bcs @r
        clc
        ADCL ZHSB
        tax
        LDALX ZHH
        and #$00FF
        STAL ZHSC0
        jsr hc_skey
        STAL ZHSK
        LDAL ZHSI
        STAL ZHSJ
@i:     LDAL ZHSJ
        beq @put
        clc
        ADCL ZHSB
        tax
        dex
        LDALX ZHH
        and #$00FF
        jsr hc_skey
        CMPL ZHSK
        bcc @put
        beq @put
        LDALX ZHH                ; nach rechts schieben
        inx
        sep #$20
        STALX ZHH
        rep #$20
        DECL ZHSJ
        bra @i
@put:   LDAL ZHSJ
        clc
        ADCL ZHSB
        tax
        LDAL ZHSC0
        sep #$20
        STALX ZHH
        rep #$20
        INCL ZHSI
        brl @o
@r:     rts
; Sortierschluessel: Farbe*16 + Wert
hc_skey: pha
        jsr hc_val
        STAL ZHT3
        pla
        and #$0003
        asl
        asl
        asl
        asl
        ORAL ZHT3
        rts

; Karte Nr. A aus der Hand von Spieler ZHP -> A
hc_card:
        STAL ZHT2
        LDAL ZHP
        jsr hc_hbase
        txa
        clc
        ADCL ZHT2
        tax
        LDALX ZHH
        and #$00FF
        rts
; Karte Nr. A aus der Hand von Spieler ZHP entfernen
hc_remove:
        STAL ZHT2
        LDAL ZHP
        jsr hc_hbase
        txa
        clc
        ADCL ZHT2
        tax
        LDAL ZHP
        asl
        tay
@l:     phx
        tyx
        LDALX ZHCN
        plx
        dec a
        CMPL ZHT2
        beq @d
        bcc @d
        inx                     ; ZHH[i] = ZHH[i+1]
        LDALX ZHH
        dex
        sep #$20
        STALX ZHH
        rep #$20
        inx
        INCL ZHT2
        bra @l
@d:     tyx
        LDALX ZHCN
        dec a
        STALX ZHCN
        rts

; hat Spieler ZHP eine Karte der Farbe A? C=1 ja
hc_has: STAL ZHT3
        lda #0
        STAL ZHJ
@l:     LDAL ZHP
        jsr hc_cnt
        CMPL ZHJ
        beq @no
        bcc @no
        LDAL ZHJ
        jsr hc_card
        and #$0003
        CMPL ZHT3
        beq @y
        INCL ZHJ
        bra @l
@no:    clc
        rts
@y:     sec
        rts
; nur Punktekarten (Herz, Pik-Dame) auf der Hand? C=1 ja
hc_onlyp:
        lda #0
        STAL ZHJ
@l:     LDAL ZHP
        jsr hc_cnt
        CMPL ZHJ
        beq @y
        bcc @y
        LDAL ZHJ
        jsr hc_card
        jsr hc_pts
        cmp #0
        beq @no
        INCL ZHJ
        bra @l
@y:     sec
        rts
@no:    clc
        rts

; darf Spieler ZHP Karte Nr. A spielen? C=1 ja
hc_legal:
        jsr hc_card
        STAL ZHLC
        LDAL ZHCNT
        bne @fol
        LDAL ZHFIRST             ; Ausspielen: erster Stich nur Kreuz 2
        beq @lead
        LDAL ZHLC
        cmp #HC2
        beq @y
        bra @no
@lead:  LDAL ZHLC                ; Herz erst, wenn gebrochen (oder nur Herz)
        and #$0003
        cmp #2
        bne @y
        LDAL ZHBRK
        bne @y
        lda #0
        jsr hc_has
        bcs @no
        lda #1
        jsr hc_has
        bcs @no
        lda #3
        jsr hc_has
        bcs @no
        bra @y
@fol:   LDAL ZHLEAD              ; Farbe bedienen
        jsr hc_x2
        LDALX ZHT
        and #$0003
        STAL ZHLS
        LDAL ZHLC
        and #$0003
        CMPL ZHLS
        beq @y
        LDAL ZHLS
        jsr hc_has
        bcs @no
        LDAL ZHFIRST             ; erster Stich: keine Punkte, wenn es anders geht
        beq @y
        LDAL ZHLC
        jsr hc_pts
        cmp #0
        beq @y
        jsr hc_onlyp
        bcs @y
@no:    clc
        rts
@y:     sec
        rts

; Spieler ZHP spielt Karte Nr. A
hc_play:
        pha
        jsr hc_card
        STAL ZHLC
        LDAL ZHP
        jsr hc_x2
        LDAL ZHLC
        STALX ZHT
        jsr hc_pts               ; Herz gebrochen?
        cmp #0
        beq @n
        lda #1
        STAL ZHBRK
@n:     pla
        jsr hc_remove
        INCL ZHCNT
        LDAL ZHTURN
        inc a
        and #$0003
        STAL ZHTURN
        rts

; Stich fertig: Gewinner -> ZHLEAD/ZHTURN, Punkte dazu
hc_trick:
        LDAL ZHLEAD              ; hoechste Karte der ausgespielten Farbe
        STAL ZHW
        jsr hc_x2
        LDALX ZHT
        and #$0003
        STAL ZHLS
        LDALX ZHT
        jsr hc_val
        STAL ZHWV
        lda #0
        STAL ZHPP
        lda #0
        STAL ZHI
@l:     LDAL ZHI
        jsr hc_x2
        LDALX ZHT
        STAL ZHLC
        jsr hc_pts
        clc
        ADCL ZHPP
        STAL ZHPP
        LDAL ZHLC
        and #$0003
        CMPL ZHLS
        bne @nx
        LDAL ZHLC
        jsr hc_val
        CMPL ZHWV
        bcc @nx
        beq @nx
        STAL ZHWV
        LDAL ZHI
        STAL ZHW
@nx:    INCL ZHI
        cmp #4
        bcc @l
        LDAL ZHW
        jsr hc_x2
        LDALX ZHPT
        clc
        ADCL ZHPP
        STALX ZHPT
        LDAL ZHW
        STAL ZHLEAD
        STAL ZHTURN
        lda #0
        STAL ZHFIRST
        jsr hc_tclr
        lda #0                  ; Hand leer: Runde vorbei
        jsr hc_cnt
        bne @r
        jmp hc_hend
@r:     rts

; Ende einer Runde: Punkte, Mond, Spielende
hc_hend:
        lda #$FFFF
        STAL ZHMOON
        ldx #0
@m:     LDALX ZHPT
        cmp #26
        bne @mn
        txa
        lsr
        STAL ZHMOON
@mn:    inx
        inx
        cpx #8
        bcc @m
        ldx #0
@a:     LDAL ZHMOON
        cmp #$FFFF
        beq @nm
        txa                     ; Mond: die anderen +26, er 0
        lsr
        CMPL ZHMOON
        beq @z
        lda #26
        bra @ad
@z:     lda #0
        bra @ad
@nm:    LDALX ZHPT
@ad:    clc
        ADCLX ZHSC
        STALX ZHSC
        inx
        inx
        cpx #8
        bcc @a
        lda #2
        STAL ZHST
        ldx #0                  ; 100 erreicht?
@g:     LDALX ZHSC
        cmp #100
        bcs @over
        inx
        inx
        cpx #8
        bcc @g
        rts
@over:  lda #3
        STAL ZHST
        rts

; ---------- Computer ----------
; Karte fuer Spieler ZHP waehlen -> A = Nummer in der Hand
hc_ai:  lda #$FFFF              ; beste Wahl
        STAL ZHBI
        lda #0
        STAL ZHI
@l:     LDAL ZHP
        jsr hc_cnt
        CMPL ZHI
        beq @e
        bcc @e
        LDAL ZHI
        jsr hc_legal
        bcc @nx
        LDAL ZHI
        jsr hc_card
        jsr hc_score            ; Bewertung -> A (kleiner = besser)
        STAL ZHS0
        LDAL ZHBI
        cmp #$FFFF
        beq @tk
        LDAL ZHS0
        CMPL ZHBS
        bcs @nx
@tk:    LDAL ZHS0
        STAL ZHBS
        LDAL ZHI
        STAL ZHBI
@nx:    INCL ZHI
        bra @l
@e:     LDAL ZHBI
        rts
; Bewertung der Karte A (ZHLC) fuer die aktuelle Lage: kleiner = lieber
hc_score:
        STAL ZHLC
        jsr hc_val
        STAL ZHV
        LDAL ZHCNT
        bne @fol
        ; ausspielen: niedrige Karten, keine Herzen, Pik nur niedrig
        LDAL ZHLC
        and #$0003
        cmp #2
        bne @l1
        LDAL ZHV
        clc
        adc #40
        rts
@l1:    LDAL ZHV
        rts
@fol:   LDAL ZHLC                ; bedienen?
        and #$0003
        CMPL ZHLS
        bne @dis
        jsr hc_winv             ; Wert der bisher besten Karte -> A
        STAL ZHWV
        LDAL ZHV
        CMPL ZHWV
        bcs @hi
        ; drunter bleiben: moeglichst hohe Karte drunter
        lda #20
        sec
        SBCL ZHV
        rts
@hi:    LDAL ZHCNT               ; muss/kann gewinnen
        cmp #3
        bne @nl
        LDAL ZHPP0               ; als Letzter ohne Punkte im Stich: hoch spielen
        bne @nl
        LDAL ZHLC
        cmp #HQS
        beq @nl
        lda #40
        sec
        SBCL ZHV
        rts
@nl:    LDAL ZHLC                ; sonst so niedrig wie moeglich, nie die Dame
        cmp #HQS
        bne @lw
        lda #200
        rts
@lw:    LDAL ZHV
        clc
        adc #60
        rts
@dis:   LDAL ZHLC                ; abwerfen: Pik-Dame, dann Herz, dann hohe Karten
        cmp #HQS
        bne @d1
        lda #0
        rts
@d1:    and #$0003
        cmp #2
        bne @d2
        lda #30
        sec
        SBCL ZHV
        rts
@d2:    lda #60
        sec
        SBCL ZHV
        rts
; Wert der bisher hoechsten Karte der ausgespielten Farbe; ZHPP0 = Punkte im Stich
hc_winv:
        lda #0
        STAL ZHWV
        STAL ZHPP0
        ldx #0
@l:     LDALX ZHT
        cmp #$FFFF
        beq @n
        pha
        jsr hc_pts
        clc
        ADCL ZHPP0
        STAL ZHPP0
        lda 1,s
        and #$0003
        CMPL ZHLS
        bne @p
        lda 1,s
        jsr hc_val
        CMPL ZHWV
        bcc @p
        STAL ZHWV
@p:     pla
@n:     inx
        inx
        cpx #8
        bcc @l
        LDAL ZHWV
        rts
; Computer gibt drei Karten weiter: Pik-Dame/-Koenig/-As, dann hohe Herzen, hohe Karten
; (waehlt die 3 mit der hoechsten "Gefahr" aus Hand ZHP) -> ZHPC[ZHP*3..]
hc_aipass:
        lda #0
        STAL ZHK
@k:     LDAL ZHK
        cmp #3
        bcc *+5
        jmp @r
        lda #0
        STAL ZHI
        lda #$FFFF
        STAL ZHBI
        lda #0
        STAL ZHBS
@l:     LDAL ZHP
        jsr hc_cnt
        CMPL ZHI
        beq @e
        bcc @e
        LDAL ZHI                 ; schon gewaehlt?
        jsr hc_inpass
        bcs @nx
        LDAL ZHI
        jsr hc_card
        STAL ZHLC
        jsr hc_val
        STAL ZHV
        LDAL ZHLC
        cmp #HQS
        bne @a
        lda #100
        bra @c
@a:     and #$0003
        cmp #3
        bne @b
        LDAL ZHV                 ; Pik Koenig/As gefaehrlich
        cmp #12
        bcc @b
        lda #90
        bra @c
@b:     LDAL ZHLC
        and #$0003
        cmp #2
        bne @o
        LDAL ZHV
        clc
        adc #20
        bra @c
@o:     LDAL ZHV
@c:     CMPL ZHBS
        bcc @nx
        beq @nx
        STAL ZHBS
        LDAL ZHI
        STAL ZHBI
@nx:    INCL ZHI
        brl @l
@e:     LDAL ZHP                 ; merken: ZHPC[ZHP*3+ZHK] = Nummer
        asl
        clc
        ADCL ZHP
        clc
        ADCL ZHK
        tax
        LDAL ZHBI
        sep #$20
        STALX ZHPC
        rep #$20
        INCL ZHK
        jmp @k
@r:     rts
; Nummer A schon unter den ersten ZHK gewaehlten von ZHP? C=1 ja
hc_inpass:
        STAL ZHT3
        LDAL ZHP
        asl
        clc
        ADCL ZHP
        tax
        ldy #0
@l:     tya
        CMPL ZHK
        bcs @no
        LDALX ZHPC
        and #$00FF
        CMPL ZHT3
        beq @y
        inx
        iny
        bra @l
@no:    clc
        rts
@y:     sec
        rts

; Weitergeben ausfuehren (eigene Auswahl ZHSEL, Computer per hc_aipass)
hc_dopass:
        lda #0                  ; eigene Auswahl -> ZHPC[0..2]
        STAL ZHK
        ldx #0
@s:     cpx #13
        bcs @c
        txa
        STAL ZHX4
        LDAL ZHSEL
        pha
        LDAL ZHX4
        tay
        pla
        cpy #0
        beq @t
@sh:    lsr
        dey
        bne @sh
@t:     and #1
        beq @ns
        LDAL ZHK
        tay
        txa
        tyx
        sep #$20
        STALX ZHPC
        rep #$20
        LDAL ZHX4
        tax
        INCL ZHK
@ns:    inx
        bra @s
@c:     lda #1                  ; Computer
        STAL ZHP
@cp:    jsr hc_aipass
        INCL ZHP
        LDAL ZHP
        cmp #4
        bcc @cp
        ldx #0                  ; Karten in ZHPK sammeln (Nummern absteigend entfernen)
@k:     txa
        STAL ZHP
        jsr hc_take3
        LDAL ZHP
        tax
        inx
        cpx #4
        bcc @k
        ldx #0                  ; an den Empfaenger
@g:     txa
        STAL ZHP
        clc
        ADCL ZHPASS
        inc a
        and #$0003
        CMPL ZHPASS              ; (links = +1, rechts = +3, gegenueber = +2)
        STAL ZHQ
        LDAL ZHPASS
        beq @lf
        cmp #1
        beq @rt
        LDAL ZHP
        clc
        adc #2
        bra @to
@lf:    LDAL ZHP
        inc a
        bra @to
@rt:    LDAL ZHP
        clc
        adc #3
@to:    and #$0003
        STAL ZHQ
        jsr hc_give3
        LDAL ZHP
        tax
        inx
        cpx #4
        bcc @g
        lda #0
        STAL ZHP
@so:    LDAL ZHP
        jsr hc_sort
        INCL ZHP
        LDAL ZHP
        cmp #4
        bcc @so
        lda #0
        STAL ZHSEL
        jmp hc_start
; die 3 Karten ZHPC[ZHP*3..] aus der Hand nach ZHPK[ZHP*3..] nehmen
hc_take3:
        lda #0
        STAL ZHK
@l:     LDAL ZHK
        cmp #3
        bcc *+5
        jmp @r
        LDAL ZHP                 ; groesste noch nicht genommene Nummer suchen
        asl
        clc
        ADCL ZHP
        tax
        lda #0
        STAL ZHBS
        lda #$FFFF
        STAL ZHBI
        ldy #0
@f:     LDALX ZHPC
        and #$00FF
        cmp #$FF
        beq @fn
        CMPL ZHBS
        bcc @fn
        STAL ZHBS
        tya
        STAL ZHBI
@fn:    inx
        iny
        cpy #3
        bcc @f
        LDAL ZHP                 ; Karte nach ZHPK, Nummer streichen, entfernen
        asl
        clc
        ADCL ZHP
        clc
        ADCL ZHK
        STAL ZHT3
        LDAL ZHBS
        jsr hc_card
        pha
        LDAL ZHT3
        tax
        pla
        sep #$20
        STALX ZHPK
        rep #$20
        LDAL ZHP
        asl
        clc
        ADCL ZHP
        clc
        ADCL ZHBI
        tax
        lda #$FF
        sep #$20
        STALX ZHPC
        rep #$20
        LDAL ZHBS
        jsr hc_remove
        INCL ZHK
        brl @l
@r:     rts
; ZHPK[ZHP*3..] zu Spieler ZHQ
hc_give3:
        lda #0
        STAL ZHK
@l:     LDAL ZHK
        cmp #3
        bcs @r
        LDAL ZHP
        asl
        clc
        ADCL ZHP
        clc
        ADCL ZHK
        tax
        LDALX ZHPK
        and #$00FF
        STAL ZHLC
        LDAL ZHQ
        jsr hc_cnt
        STAL ZHT3
        LDAL ZHQ
        jsr hc_hbase
        txa
        clc
        ADCL ZHT3
        tax
        LDAL ZHLC
        sep #$20
        STALX ZHH
        rep #$20
        LDAL ZHQ
        jsr hc_x2
        LDALX ZHCN
        inc a
        STALX ZHCN
        INCL ZHK
        bra @l
@r:     rts

; Computer spielen, bis du dran bist (mit Pausen und Anzeige)
hc_run: LDAL ZHST
        cmp #1
        bne @r
        LDAL ZHCNT
        cmp #4
        bne @t
        jsr hc_wait2
        jsr hc_trick
        CALL redraw_win
        bra hc_run
@t:     LDAL ZHTURN
        beq @r
        STAL ZHP
        jsr hc_ai
        jsr hc_play
        CALL redraw_win
        jsr hc_wait
        bra hc_run
@r:     rts
hc_wait:
        ldx #12
        bra hc_w
hc_wait2:
        ldx #40
hc_w:   phx
        CALL waitvbl
        plx
        dex
        bne hc_w
        rts

; ---------- Zeichnen ----------
hc_draw:
        lda #WX+2
        sta RX
        lda #WY+15
        sta RY
        lda #HC_W-4
        sta RW
        lda #HC_H-17
        sta RH
        lda #FC_BG
        jsr y9_fill
        lda #1                  ; Gegner: Name, Karten, Punkte
@o:     pha
        jsr hc_otext
        pla
        inc a
        cmp #4
        bcc @o
        lda #0
        jsr hc_otext
        lda #0                  ; Stich
@t:     pha
        jsr y9_x2a
        LDALX ZHT
        cmp #$FFFF
        beq @tn
        STAL FCC
        lda 1,s
        asl
        tax
        LDALX hc_tx
        sta RX
        LDALX hc_ty
        sta RY
        lda #FC_CW
        sta RW
        lda #FC_CH
        STAL FCH
        lda #$FFFE
        STAL FCI
        jsr fc_card
@tn:    pla
        inc a
        cmp #4
        bcc @t
        jsr hc_hand
        jmp hc_stat
y9_x2a: asl
        tax
        rts
hc_tx:  .word WX+143, WX+100, WX+143, WX+186
hc_ty:  .word WY+76, WY+52, WY+28, WY+52
hc_nx:  .word WX+150, WX+6, WX+150, WX+246
hc_ny:  .word WY+112, WY+40, WY+17, WY+40
; Text fuer Spieler A: Name (Karten) Punkte
hc_otext:
        pha
        asl
        tax
        LDALX hc_nx
        sta SX
        LDALX hc_ny
        sta SY
        jsr u9_clr
        lda 1,s
        asl
        tax
        lda LANG
        beq @d
        LDALX hc_namee
        bra @s
@d:     LDALX hc_named
@s:     jsr u9_s
        lda #' '
        jsr u9_ch
        lda 1,s
        asl
        tax
        LDALX ZHSC
        ldx #0
        jsr u9_num
        lda LANG
        bne @p
        lda #hc_tpk
        jsr u9_s
@p:     pla
        cmp #0                  ; du: Text unten mittig
        bne @c
        lda #WHITE
        CALL setcolor
        jmp u9_draw
@c:     lda #WHITE
        CALL setcolor
        jmp u9_draw
hc_named: .addr hc_n0, hc_n1, hc_n2, hc_n3
hc_namee: .addr hc_n0_en, hc_n1_en, hc_n2_en, hc_n3_en
hc_tpk:   .byte 4," Pkt"

; eigene Hand
hc_hand:
        lda #0
        STAL ZHP
        jsr hc_cnt
        STAL ZHSN
        beq @r
        jsr hc_hx0
        lda #0
        STAL ZHI
@l:     LDAL ZHI
        CMPL ZHSN
        bcs @r
        jsr hc_hxy              ; RX/RY der Karte
        LDAL ZHI
        jsr hc_card
        STAL FCC
        lda #FC_CW
        sta RW
        lda #FC_CH
        STAL FCH
        lda #$FFFE              ; unspielbare Karten: nicht markiert
        STAL FCI
        jsr fc_card
        INCL ZHI
        bra @l
@r:     rts
; linker Rand der Hand -> ZHX0
hc_hx0: LDAL ZHSN
        dec a
        ldx #HC_DX
        CALL gmul
        clc
        adc #FC_CW
        lsr
        eor #$FFFF
        sec
        adc #WX+160
        STAL ZHX0
        rts
; Karte ZHI: RX/RY (ausgewaehlte beim Weitergeben 8 hoeher)
hc_hxy: LDAL ZHI
        ldx #HC_DX
        CALL gmul
        clc
        ADCL ZHX0
        sta RX
        lda #HC_HY
        sta RY
        LDAL ZHST
        bne @r
        LDAL ZHI
        tay
        LDAL ZHSEL
        cpy #0
        beq @t
@s:     lsr
        dey
        bne @s
@t:     and #1
        beq @r
        lda RY
        sec
        sbc #8
        sta RY
@r:     rts

; Statuszeile und Knopf
hc_stat:
        lda #WX+2
        sta RX
        lda #HC_SY-1
        sta RY
        lda #HC_W-4
        sta RW
        lda #11
        sta RH
        lda #GRAY
        jsr y9_fill
        jsr u9_clr
        LDAL ZHST
        bne @p
        jsr hc_brect            ; Knopf, dann die Richtung als Text
        jsr u9_clr
        lda #hc_tgo
        ldx #hc_tgo_en
        jsr u9_sl
        jsr y9_btn
        jsr u9_clr
        LDAL ZHPASS
        asl
        tax
        lda LANG
        beq @d
        LDALX hc_tpase
        bra @s
@d:     LDALX hc_tpas
@s:     jsr u9_s
        bra @w
@p:     cmp #1
        bne @h
        LDAL ZHTURN
        bne @w
        lda #hc_tyou
        ldx #hc_tyou_en
        jsr u9_sl
        bra @w
@h:     cmp #2
        bne @g
        lda #hc_tend
        ldx #hc_tend_en
        jsr u9_sl
        bra @w
@g:     lda #hc_tover           ; Spiel vorbei: Sieger = wenigste Punkte
        ldx #hc_tover_en
        jsr u9_sl
        jsr hc_best
        asl
        tax
        lda LANG
        beq @gd
        LDALX hc_namee
        bra @gs
@gd:    LDALX hc_named
@gs:    jsr u9_s
        lda #hc_tnew
        ldx #hc_tnew_en
        jsr u9_sl
@w:     lda #WX+6
        sta SX
        lda #HC_SY
        sta SY
        lda #BLACK
        CALL setcolor
        jmp u9_draw
hc_tpas:  .addr hc_tp0, hc_tp1, hc_tp2
hc_tpase: .addr hc_tp0_en, hc_tp1_en, hc_tp2_en
; Spieler mit den wenigsten Punkten -> A
hc_best:
        lda #0
        STAL ZHW
        ldx #2
@l:     LDALX ZHSC
        pha
        LDAL ZHW
        asl
        phx
        tax
        LDALX ZHSC
        plx
        STAL ZHT3
        pla
        CMPL ZHT3
        bcs @n
        txa
        lsr
        STAL ZHW
@n:     inx
        inx
        cpx #8
        bcc @l
        LDAL ZHW
        rts
hc_brect:
        lda #WX+232
        sta RX
        lda #WY+100
        sta RY
        lda #78
        sta RW
        lda #14
        sta RH
        rts

; ---------- Klick / Tasten ----------
hc_click:
        LDAL ZHST
        cmp #2
        bcc @s
        jmp hc_next             ; Runde/Spiel vorbei: weiter
@s:     cmp #0
        bne @pl
        jsr hc_brect            ; Weitergeben-Knopf
        CALL inrect
        bcc @card
        LDAL ZHSEL               ; genau drei gewaehlt?
        jsr hc_bits
        cmp #3
        bne @r
        lda #1
        jsr y9_bev
        jsr hc_dopass
        CALL redraw_win
        jsr hc_run
        CALL redraw_win
@r:     rts
@card:  jsr hc_hit
        bcc @r
        tay                     ; Auswahl umschalten (hoechstens 3)
        lda #1
        cpy #0
        beq @b
@sh:    asl
        dey
        bne @sh
@b:     pha
        EORL ZHSEL
        jsr hc_bits
        cmp #4
        pla
        bcs @r
        EORL ZHSEL
        STAL ZHSEL
        CALL redraw_win
        rts
@pl:    LDAL ZHTURN              ; spielen
        bne @r
        jsr hc_hit
        bcc @r
        STAL ZHI2
        lda #0
        STAL ZHP
        LDAL ZHI2
        jsr hc_legal
        bcs @ok
        CALL waitvbl            ; nicht erlaubt
        rts
@ok:    lda #0
        STAL ZHP
        LDAL ZHI2
        jsr hc_play
        CALL redraw_win
        jsr hc_wait
        jsr hc_run
        CALL redraw_win
        rts
; Zahl der gesetzten Bits in A -> A
hc_bits:
        ldx #0
@l:     cmp #0
        beq @r
        lsr
        bcc @l
        inx
        bra @l
@r:     txa
        rts
; Karte unter der Maus -> A = Nummer, C=1 (von rechts, wegen Ueberlappung)
hc_hit: lda #0
        STAL ZHP
        jsr hc_cnt
        STAL ZHSN
        beq @no
        jsr hc_hx0
        LDAL ZHSN
        dec a
        STAL ZHI
@l:     jsr hc_hxy
        lda #FC_CW
        sta RW
        lda #FC_CH
        sta RH
        CALL inrect
        bcs @y
        LDAL ZHI
        beq @no
        dec a
        STAL ZHI
        bra @l
@y:     LDAL ZHI
        sec
        rts
@no:    clc
        rts
; naechste Runde oder neues Spiel
hc_next:
        LDAL ZHST
        cmp #3
        bne @d
        jsr hc_newgame
        bra @r
@d:     jsr hc_deal
@r:     CALL redraw_win
        jsr hc_run
        CALL redraw_win
        rts

hh_key: lda KEYC
        cmp #$1B
        bne @k1
        CALL close_win
        rts
@k1:    and #$00DF
        cmp #'N'
        bne @k2
        jsr hc_newgame
        CALL redraw_win
        jsr hc_run
        CALL redraw_win
        rts
@k2:    LDAL ZHST
        cmp #2
        bcc @r
        jmp hc_next
@r:     rts

ZHCON:   .res 2
ZHB1:    .res 2
ZHB2:    .res 2
ZHX4:    .res 2
ZHST:    .res 2                  ; 0 weitergeben, 1 spielen, 2 Runde vorbei, 3 Spiel vorbei
ZHDEAL:  .res 2
ZHPASS:  .res 2                  ; 0 links, 1 rechts, 2 gegenueber, 3 keins
ZHSEL:   .res 2
ZHLEAD:  .res 2
ZHTURN:  .res 2
ZHCNT:   .res 2
ZHBRK:   .res 2
ZHFIRST: .res 2
ZHMOON:  .res 2
ZHP:     .res 2
ZHQ:     .res 2
ZHI:     .res 2
ZHI2:    .res 2
ZHJ:     .res 2
ZHK:     .res 2
ZHW:     .res 2
ZHWV:    .res 2
ZHV:     .res 2
ZHLC:    .res 2
ZHLS:    .res 2
ZHPP:    .res 2
ZHPP0:   .res 2
ZHBI:    .res 2
ZHBS:    .res 2
ZHS0:    .res 2
ZHX0:    .res 2
ZHT2:    .res 2
ZHT3:    .res 2
ZHSP:    .res 2
ZHSN:    .res 2
ZHSB:    .res 2
ZHSI:    .res 2
ZHSJ:    .res 2
ZHSK:    .res 2
ZHSC0:   .res 2
ZHSC:    .res 8                  ; Punkte gesamt
ZHPT:    .res 8                  ; Punkte der Runde
ZHT:     .res 8                  ; Stich (Karte je Spieler, $FFFF keine)
ZHCN:     .res 8                  ; Karten je Spieler
ZHDK:    .res 52
ZHH:     .res 52
ZHPC:    .res 12                 ; Weitergeben: Nummern
ZHPK:    .res 12                 ; Weitergeben: Karten
