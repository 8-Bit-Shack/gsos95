; ================================================================
; GS/OS95 2.1.90: Schach - Fenster (Bank X8, Fensterart 63)
; Gegen den Computer (Mensch Weiss, Suche 2 Halbzuege + Schlagzuege) oder
; uebers Netz gegen einen zweiten IIgs (Gegenstelle des Chats, sc6.inc).
; Klick auf eigene Figur, dann aufs Ziel; Umwandlung immer in eine Dame.
; Knoepfe: Gegen PC, Uebers Netz, Aufgeben, Drehen.
; Zeichnen mit DB = Hauptbank, Engine (sce.inc) mit DB = X8.
; ================================================================
SCKIND = 63
SC_W   = 312                    ; 2.1.94: mit Zugliste
SC_H   = 172
SC_SQ  = 18                     ; Feldgroesse
SC_BX  = WX+6                   ; Brett
SC_BY  = WY+16
SC_PX  = WX+156                 ; rechte Spalte

SCMODE: .res 2                  ; 0 Computer, 1 Netz
SCME:   .res 2                  ; eigene Farbe (0/8)
SCFLP:  .res 2                  ; von Hand gedreht
SCSEL:  .res 2                  ; markiertes Feld ($FFFF keins)
SCST:   .res 2                  ; Zustand (Text sc_s0..)
SCOVER: .res 2                  ; Partie zu Ende
SCLF:   .res 2                  ; letzter Zug
SCLT:   .res 2
SCAIQ:  .res 2                  ; Computer soll ziehen
SCDX:   .res 2                  ; Zeichnen
SCDY:   .res 2
SCDP:   .res 2
SCDC:   .res 2
SCDI:   .res 2
SCMV:   .res 6                  ; Zug als Text (e2e4q)
SCMN:   .res 2                  ; Zuege gesamt
SCLV:   .res 2                  ; 2.1.92: Stufe 0 leicht, 1 mittel, 2 schwer
SCHI:   .res 2                  ; 2.1.92: Stellungsspeicher (Ring), naechster Platz
SCHC:   .res 2                  ;   gespeicherte Stellungen
SCHA:   .res 2
SCHK:   .res 2
SC_HN  = 40                     ; Halbzuege zuruecknehmbar
SC_HS  = 138                    ; SCB..SCKP (Brett, Zugrecht, Rochade, e.p., Koenige)
SCHB:   .res SC_HN*SC_HS


; ---------- oeffnen (Startmenue): neues Spiel gegen den Computer ----------
xf_sc_open:
        jsr sc_win
        LDAL SCMN               ; laufende Partie behalten
        bne @r
        jsr sc_newpc
@r:     rtl
sc_win: lda #SCKIND
        ldx #SC_W
        ldy #SC_H
        jmp y8_open
sc_newpc:
        lda #0
        STAL SCMODE
        STAL SCME
        bra sc_new0
sc_new0:
        phb                     ; Engine mit DB = X8
        phk
        plb
        jsr sc_init
        plb
        lda #$FFFF
        STAL SCSEL
        STAL SCLF
        STAL SCLT
        lda #0
        STAL SCAIQ
        STAL SCMN
        STAL SCHC               ; 2.1.92: nichts zuruecknehmbar
        STAL SCHI
        STAL SCPQ               ; 2.1.95
        lda #1                  ; 2.1.95: Ausgangsstellung fuer die Remisregeln
        JSLF xf_sc_after
        jsr sc_upd
        CALL redraw_win
        rts

; Stufe 0..4: Anfaenger, leicht, mittel, schwer, Meister (2.1.97).
; Gespeichert in SCLV wie seit 2.1.92 (0 mittel, 1 leicht, 3 schwer), neu 4/5
sc_lvl: LDAL SCLV
        cmp #6
        bcc *+5
        lda #0
        asl
        tax
        LDALX sc_lvm
        rts
sc_lvm: .word 2, 1, 2, 3, 0, 4
sc_lvi: .word 4, 1, 0, 3, 5
sc_dpt: .word 1, 1, 2, 3, 3
; 2.1.92: Stellung in den Ring legen
sc_hpush:
        LDAL SCHI
        ldx #SC_HS
        CALL gmul
        STAL SCHA
        lda #0
        STAL SCHK
@l:     LDAL SCHK
        tax
        LDALX SCB
        pha
        LDAL SCHK
        clc
        ADCL SCHA
        tax
        pla
        STALX SCHB
        LDAL SCHK
        inc a
        inc a
        STAL SCHK
        cmp #SC_HS
        bcc @l
        LDAL SCHI
        inc a
        cmp #SC_HN
        bcc @w
        lda #0
@w:     STAL SCHI
        LDAL SCHC
        cmp #SC_HN
        bcs @r
        inc a
        STAL SCHC
@r:     rts
; 2.1.92: letzte Stellung zurueckholen. C=1: keine mehr
sc_hpop:
        LDAL SCHC
        bne @g
        sec
        rts
@g:     dec a
        STAL SCHC
        LDAL SCHI
        bne @d
        lda #SC_HN
@d:     dec a
        STAL SCHI
        ldx #SC_HS
        CALL gmul
        STAL SCHA
        lda #0
        STAL SCHK
@l:     LDAL SCHK
        clc
        ADCL SCHA
        tax
        LDALX SCHB
        pha
        LDAL SCHK
        tax
        pla
        STALX SCB
        LDAL SCHK
        inc a
        inc a
        STAL SCHK
        cmp #SC_HS
        bcc @l
        LDAL SCMN
        beq @c
        dec a
        STAL SCMN
@c:     clc
        rts
; 2.1.92: Zug zuruecknehmen (nur gegen den Computer): bis wieder der
; Mensch am Zug ist
sc_undo:
        LDAL SCMODE
        bne @r
        jsr sc_hpop
        bcs @r
@l:     LDAL SCSTM
        CMPL SCME
        beq @ok
        jsr sc_hpop
        bcc @l
@ok:    lda #0
        STAL SCAIQ
        lda #$FFFF
        STAL SCSEL
        STAL SCLF
        STAL SCLT
        jsr sc_upd
@r:     CALL redraw_win
        rts

; Zustand nach einem Zug: legale Zuege, Schach, Matt, Patt
sc_upd: phb                     ; Engine mit DB = X8
        phk
        plb
        jsr sc_legal
        plb
        phb                     ; Engine mit DB = X8
        phk
        plb
        jsr sc_inchk
        plb
        php
        LDAL SCLN
        bne @m
        plp
        bcc @pt
        lda #3                  ; matt
        bra @o
@pt:    lda #4                  ; patt
@o:     STAL SCST
        lda #1
        STAL SCOVER
        rts
@m:     lda #0
        STAL SCOVER
        plp
        bcc @n
        lda #2                  ; Schach
        bra @s
@n:     LDAL SCMODE             ; Netz: Gegner am Zug -> "Warte auf Gegner"
        beq @w
        LDAL SCSTM
        CMPL SCME
        beq @w
        lda #6
        bra @s
@w:     LDAL SCSTM              ; 0 Weiss / 1 Schwarz am Zug
        lsr
        lsr
        lsr
@s:     STAL SCST
        rts

; ---------- Zeichnen ----------
xf_sc_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #SC_W-4
        sta RW
        lda #SC_H-16
        sta RH
        lda #GRAY
        jsr y8_fill
        lda #SC_BX-1            ; Rahmen
        sta RX
        lda #SC_BY-1
        sta RY
        lda #8*SC_SQ+2
        sta RW
        sta RH
        jsr y8_sunk
        lda #0
        STAL SCDI               ; Feld 0..63 in Bildschirmreihenfolge
@f:     LDAL SCDI
        cmp #64
        bcc *+5
        jmp @p
        jsr sc_sqof             ; A = Brettfeld, SCDX/SCDY = Ecke
        STAL SCDP
        lsr                     ; Farbe: (Reihe + Linie) gerade = dunkel
        lsr
        lsr
        lsr
        clc
        ADCL SCDP
        and #1
        beq @dk
        lda #14
        bra @c
@dk:    lda #2
@c:     STAL SCDC
        LDAL SCDP               ; markiert: hellblau
        CMPL SCSEL
        bne @fc
        lda #11
        STAL SCDC
@fc:    LDAL SCDX
        sta RX
        LDAL SCDY
        sta RY
        lda #SC_SQ
        sta RW
        sta RH
        LDAL SCDC
        jsr y8_fill
        JSLF xf_ui_scfr         ; 2.4.8: letzter Zug als gelber Rahmen, der kurz blinkt (ui12.inc)
        LDAL SCDP               ; Figur
        tax
        LDALX SCB
        and #$00FF
        beq @nf
        jsr sc_piece
@nf:    INCL SCDI
        jmp @f
@p:     jsr sc_panel
        jsr sc_list             ; 2.1.94
        rtl

; ---------- 2.1.94: Zugliste, geschlagene Figuren, Sichern/Laden ----------
SC_LX  = WX+238
SC_LR  = 13                     ; Zeilen der Zugliste
sc_list:
        LDAL SCPQ               ; 2.1.95: Umwandlung waehlen statt Zugliste
        beq @nl
        lda #0
@q:     pha
        jsr sc_pqr
        pla
        pha
        asl
        tax
        LDALX sc_pqt
        pha
        LDALX sc_pqte
        tax
        pla
        jsr u8_sl
        jsr y8_btn
        pla
        inc a
        cmp #4
        bcc @q
        rts
@nl:    LDAL SCMN               ; Halbzuege (hoechstens SC_LN)
        cmp #SC_LN+1
        bcc *+5
        lda #SC_LN
        STAL SCLH
        inc a                   ; volle Zuege
        lsr
        STAL SCLE
        sec
        sbc #SC_LR
        bpl *+5
        lda #0
        STAL SCLI
        lda #WY+17
        STAL SCLY
@l:     LDAL SCLI
        CMPL SCLE
        bcc *+5
        jmp @cap
        lda #SC_LX
        sta SX
        LDAL SCLY
        sta SY
        jsr u8_clr
        LDAL SCLI
        inc a
        ldx #0
        jsr u8_num
        lda #' '
        jsr u8_ch
        LDAL SCLI
        asl
        jsr sc_lmv
        LDAL SCLI
        asl
        inc a
        CMPL SCLH
        bcs @d
        pha
        lda #' '
        jsr u8_ch
        pla
        jsr sc_lmv
@d:     lda #BLACK
        CALL setcolor
        jsr u8_draw
        LDAL SCLY
        clc
        adc #9
        STAL SCLY
        INCL SCLI
        jmp @l
@cap:   lda #0                  ; geschlagen: Weiss, dann Schwarz
        jsr sc_capl
        lda #8
        jsr sc_capl
        lda #8                  ; Knoepfe Sichern, Laden
        jsr sc_lbp
        lda #sc_b8
        ldx #sc_b8_en
        jsr u8_sl
        jsr y8_btn
        lda #9
        jsr sc_lbp
        lda #sc_b9
        ldx #sc_b9_en
        jsr u8_sl
        jmp y8_btn
; Halbzug A der Liste als e2e4 anhaengen
sc_lmv: asl
        tax
        LDALX SCML
        pha
        and #$00FF
        jsr sc_sqn
        pla
        xba
        and #$00FF
        jmp sc_sqn
; Zeile der geschlagenen Figuren von Farbe A (0/8)
sc_capl:
        STAL SCLC
        lda #SC_LX
        sta SX
        LDAL SCLC
        beq @w
        lda #WY+144
        sta SY
        jsr u8_clr
        lda #sc_tcb
        ldx #sc_tcb_en
        bra @h
@w:     lda #WY+135
        sta SY
        jsr u8_clr
        lda #sc_tcw
        ldx #sc_tcw_en
@h:     jsr u8_sl
        lda #5                  ; Dame, Turm, Laeufer, Springer, Bauer
        STAL SCLP
@p:     LDAL SCLP               ; fehlend = Anfangszahl - auf dem Brett
        tax
        LDALX sc_n0-1
        and #$00FF
        STAL SCLK
        ldx #0
@b:     LDALX SCB
        and #$000F
        sec
        SBCL SCLC
        CMPL SCLP
        bne @nb
        LDAL SCLK
        beq @nb
        dec a
        STAL SCLK
@nb:    inx
        cpx #128
        bcc @b
        LDAL SCLP               ; 2.4.6: mehrere Bauern als Zahl ("3P"), sonst ragt die Zeile
        cmp #1                  ; ueber den Fensterrand hinaus
        bne @k
        LDAL SCLK
        cmp #2
        bcc @k
        clc
        adc #'0'
        jsr u8_ch
        lda #1
        STAL SCLK
@k:     LDAL SCLK
        beq @np
        dec a
        STAL SCLK
        lda LANG
        beq @de
        LDAL SCLP
        tax
        LDALX sc_cpl_en+1
        bra @c
@de:    LDAL SCLP
        tax
        LDALX sc_cpl+1
@c:     and #$00FF
        jsr u8_ch
        bra @k
@np:    LDAL SCLP
        dec a
        STAL SCLP
        beq *+5
        jmp @p
        lda #BLACK
        CALL setcolor
        jmp u8_draw
sc_n0:  .byte 8, 2, 2, 2, 1     ; Anfangszahl Bauer .. Dame
; Knopf A (8 Sichern, 9 Laden): RX..RH setzen, Text leeren
sc_lbp: cmp #9
        beq @l
        lda #SC_LX
        bra @s
@l:     lda #SC_LX+36
@s:     sta RX
        lda #34
        sta RW
        lda #WY+155
        sta RY
        lda #13
        sta RH
        jmp u8_clr
; Klick auf Sichern/Laden: C=1 behandelt
sc_lclk:
        LDAL SCPQ               ; 2.1.95: Umwandlung waehlen
        beq @n0
        lda #0
@q:     pha
        jsr sc_pqr
        CALL inrect
        pla
        bcs @hq
        inc a
        cmp #4
        bcc @q
        lda #0                  ; daneben: abbrechen
        STAL SCPQ
        jsr sc_upd
        CALL redraw_win
        sec
        rts
@hq:    eor #$FFFF              ; Knopf k -> Figur 5 - k
        sec
        adc #5
        jsr sc_pqdo
        sec
        rts
@n0:    lda #8
        jsr sc_lbp
        CALL inrect
        bcc @l
        jsr sc_fsave
        sec
        rts
@l:     lda #9
        jsr sc_lbp
        CALL inrect
        bcc @r
        jsr sc_fload
        sec
@r:     rts
; 2.1.95: Knopf A der Umwandlung: RX..RH, Text leeren
sc_pqr: ldx #16
        CALL gmul
        clc
        adc #WY+17
        sta RY
        lda #SC_LX
        sta RX
        lda #68
        sta RW
        lda #14
        sta RH
        jmp u8_clr
sc_pqt: .addr sc_q5, sc_q4, sc_q3, sc_q2
sc_pqk: .word 'D', 'Q', 'T', 'R', 'L', 'B', 'S', 'N'
sc_pqte: .addr sc_q5_en, sc_q4_en, sc_q3_en, sc_q2_en
; Umwandlung in Figur A ausfuehren (Zug SCPQF -> SCPQT)
sc_pqdo:
        tay
        lda #0
        STAL SCPQ
        LDAL SCPQF
        tax
        LDAL SCPQT
        jsr sc_find
        bcs @x
        jsr sc_doit
        lda #$FFFF
        STAL SCSEL
        LDAL SCOVER
        bne @x
        LDAL SCMODE
        bne @x
        lda #1                  ; Computer denkt im naechsten Bild
        STAL SCAIQ
        lda #5
        STAL SCST
@x:     CALL redraw_win
        rts
; Status A zeigen
sc_msg: STAL SCST
        CALL redraw_win
        rts
; Partie sichern (nur gegen den PC)
sc_fsave:
        LDAL SCMODE
        beq *+8
        lda #16
        jmp sc_msg
        lda #$3153              ; "S1"
        STAL SCFH
        LDAL SCMN
        STAL SCFH+2
        LDAL SCME
        STAL SCFH+4
        LDAL SCLV
        STAL SCFH+6
        jsr sc_fpb
        lda #$2001              ; Create (gibt es sie schon: egal)
        ldx #scf_cr
        jsr y8_gsos
        lda #2
        STAL scf_op+8
        lda #$2010
        ldx #scf_op
        jsr y8_gsos
        bcs @e
        jsr sc_fref
        lda #$2013              ; Write
        ldx #scf_rw
        jsr y8_gsos
        php
        lda #$2014
        ldx #scf_cl
        jsr y8_gsos
        plp
        bcs @e
        lda #13
        jmp sc_msg
@e:     lda #10
        jmp sc_msg
; Partie laden
sc_fload:
        LDAL SCMODE
        beq *+8
        lda #16
        jmp sc_msg
        jsr sc_fpb
        lda #1
        STAL scf_op+8
        lda #$2010
        ldx #scf_op
        jsr y8_gsos
        bcs @no
        jsr sc_fref
        lda #$2012              ; Read
        ldx #scf_rw
        jsr y8_gsos
        php
        lda #$2014
        ldx #scf_cl
        jsr y8_gsos
        plp
        bcs @no
        LDAL SCFH
        cmp #$3153
        bne @no
        LDAL SCFH+2
        STAL SCMN
        LDAL SCFH+4
        STAL SCME
        LDAL SCFH+6
        STAL SCLV
        lda #0
        STAL SCAIQ
        STAL SCHC
        STAL SCHI
        lda #$FFFF
        STAL SCSEL
        STAL SCLF
        STAL SCLT
        lda #0
        STAL SCPQ
        lda #1                  ; 2.1.95: Remiszaehler ab hier
        JSLF xf_sc_after
        jsr sc_upd
        lda #14
        jmp sc_msg
@no:    lda #15
        jmp sc_msg
; Zeiger der Parameterbloecke auf diese Bank
sc_fpb: phk
        phk
        pla
        and #$00FF
        STAL scf_op+6
        STAL scf_cr+4
        STAL scf_rw+6
        lda #.loword(scf_path)
        STAL scf_op+4
        STAL scf_cr+2
        lda #.loword(SCB)
        STAL scf_rw+4
        rts
sc_fref:
        LDAL scf_op+2
        STAL scf_rw+2
        STAL scf_cl+2
        rts
scf_path: .word 22
        .byte "*:System:GSOS95.SCHACH"
scf_op: .word 3, 0, 0, 0, 1
scf_cr: .word 3, 0, 0, $C3, $06
scf_rw: .word 4, 0, 0, 0, SC_FL, 0, 0, 0
scf_cl: .word 1, 0
SCLH:   .res 2
SCLE:   .res 2
SCLI:   .res 2
SCLY:   .res 2
SCLC:   .res 2
SCLP:   .res 2
SCLK:   .res 2
SCIRR:  .res 2                  ; 2.1.95: Zug unumkehrbar (Remiszaehler)
SCPQ:   .res 2                  ; 2.1.95: Umwandlung wird gewaehlt
SCPQF:  .res 2
SCPQT:  .res 2

; Bildschirmfeld SCDI -> A = Brettfeld (0x88), SCDX/SCDY = linke obere Ecke
sc_sqof:
        LDAL SCDI
        and #7
        STAL SCDX               ; Spalte am Schirm
        LDAL SCDI
        lsr
        lsr
        lsr
        STAL SCDY               ; Zeile am Schirm
        jsr sc_isfl
        bcs @fl
        lda #7                  ; Weiss unten: Reihe = 7 - Zeile, Linie = Spalte
        sec
        SBCL SCDY
        asl
        asl
        asl
        asl
        ORAL SCDX
        bra @x
@fl:    LDAL SCDY               ; gedreht: Reihe = Zeile, Linie = 7 - Spalte
        asl
        asl
        asl
        asl
        STAL SCDP               ; (Hilfsspeicher: gleich ueberschrieben)
        lda #7
        sec
        SBCL SCDX
        ORAL SCDP
@x:     pha
        LDAL SCDX               ; Ecke = Brett + Spalte/Zeile * 18
        ldx #SC_SQ
        CALL gmul
        clc
        adc #SC_BX
        STAL SCDX
        LDAL SCDY
        ldx #SC_SQ
        CALL gmul
        clc
        adc #SC_BY
        STAL SCDY
        pla
        rts
; Brett gedreht? (eigene Farbe Schwarz xor von Hand). C=1 ja
sc_isfl:
        LDAL SCME
        beq @w
        lda #1
@w:     EORL SCFLP
        and #1
        cmp #1
        rts

; Figur A (1..14) an SCDX+2/SCDY+2: Strecken aus scdata.inc
sc_piece:
        pha
        and #7
        dec a
        asl
        tax
        LDALX sc_pt
        STAL SCDP               ; Zeiger auf die Strecken (diese Bank)
        pla
        and #8
        STAL SCDC               ; 0 Weiss, 8 Schwarz
        ldy #0
@l:     LDAL SCDP
        jsr x8_kb
        lda [LP2],y
        and #$00FF
        cmp #$FF
        beq @r
        clc                     ; Zeile
        ADCL SCDY
        inc a
        inc a
        sta RY
        iny
        lda [LP2],y             ; Spalte
        and #$00FF
        clc
        ADCL SCDX
        inc a
        inc a
        sta RX
        iny
        lda [LP2],y             ; Laenge
        and #$00FF
        sta RW
        lda #1
        sta RH
        iny
        lda [LP2],y             ; Art: 1 Rand, 2 Fuellung
        and #$00FF
        iny
        phy
        cmp #1
        beq @blk                ; Rand immer schwarz
        LDAL SCDC
        bne @blk                ; schwarze Figur: Fuellung schwarz
        lda #WHITE
        bra @c
@blk:   lda #BLACK
@c:     jsr y8_fill
        ply
        bra @l
@r:     rts

; rechte Spalte: Zustand, Gegner, Knoepfe, letzter Zug
sc_panel:
        lda #SC_PX
        sta SX
        lda #WY+17
        sta SY
        jsr u8_clr
        LDAL SCST
        asl
        tax
        LDALX sc_stt
        pha
        LDALX sc_ste
        tax
        pla
        jsr u8_sl
        LDAL SCST               ; Schach, matt, patt rot
        cmp #2
        bcc @bk
        cmp #5
        bcs @bk
        lda #7
        bra @sc
@bk:    lda #BLACK
@sc:    CALL setcolor
        jsr u8_draw
        lda #SC_PX              ; Gegner
        sta SX
        lda #WY+29
        sta SY
        jsr u8_clr
        LDAL SCMODE
        bne @net
        lda #sc_m0
        ldx #sc_m0_en
        jsr u8_sl
        bra @md
@net:   lda #sc_m1
        ldx #sc_m1_en
        jsr u8_sl
        ldx #0                  ; Gegenstelle (Chat, Bank X6)
@g:     txa
        sep #$20
        CMPL CHTO_
        rep #$20
        bcs @md
        cpx #12
        bcs @md
        LDALX CHTO_+1
        jsr u8_ch
        inx
        bra @g
@md:    lda #DKGRAY
        CALL setcolor
        jsr u8_draw
        lda #SC_PX              ; Farbe
        sta SX
        lda #WY+39
        sta SY
        jsr u8_clr
        LDAL SCME
        bne @cb
        lda #sc_cw
        ldx #sc_cw_en
        bra @cs
@cb:    lda #sc_cb2
        ldx #sc_cb2_en
@cs:    jsr u8_sl
        lda #DKGRAY
        CALL setcolor
        jsr u8_draw
        lda #0                  ; Knoepfe
        STAL SCDI
@b:     LDAL SCDI
        cmp #6
        bcs @lm
        jsr sc_bpos
        jsr u8_clr
        jsr sc_btx
        jsr u8_sl
        jsr y8_btn
        INCL SCDI
        bra @b
@lm:    LDAL SCLF               ; letzter Zug
        bmi @r
        lda #SC_PX
        sta SX
        lda #WY+148
        sta SY
        jsr u8_clr
        lda #sc_lz
        ldx #sc_lz_en
        jsr u8_sl
        LDAL SCLF
        jsr sc_sqn
        lda #'-'
        jsr u8_ch
        LDAL SCLT
        jsr sc_sqn
        lda #BLACK
        CALL setcolor
        jsr u8_draw
@r:     rts
sc_stt: .addr sc_s0, sc_s1, sc_s2, sc_s3, sc_s4, sc_s5, sc_s6, sc_s7, sc_s8, sc_s9, sc_s10, sc_s11, sc_s12, sc_s13, sc_s14, sc_s15, sc_s16, sc_s17, sc_s18, sc_s19
sc_ste: .addr sc_s0_en, sc_s1_en, sc_s2_en, sc_s3_en, sc_s4_en, sc_s5_en, sc_s6_en, sc_s7_en, sc_s8_en, sc_s9_en, sc_s10_en, sc_s11_en, sc_s12_en, sc_s13_en, sc_s14_en, sc_s15_en, sc_s16_en, sc_s17_en, sc_s18_en, sc_s19_en
sc_bt:  .addr sc_b0, sc_b1, sc_b2, sc_b3, sc_b4, sc_b10, sc_b5, sc_b6, sc_b7, sc_b11
sc_bte: .addr sc_b0_en, sc_b1_en, sc_b2_en, sc_b3_en, sc_b4_en, sc_b10_en, sc_b5_en, sc_b6_en, sc_b7_en, sc_b11_en
; Feldname (e4) von Feld A anhaengen
sc_sqn: pha
        and #7
        clc
        adc #'a'
        jsr u8_ch
        pla
        lsr
        lsr
        lsr
        lsr
        clc
        adc #'1'
        jmp u8_ch
; Knopf SCDI -> RX..RH
sc_bpos:
        lda #SC_PX
        sta RX
        lda #74
        sta RW
        lda #14
        sta RH
        LDAL SCDI
        ldx #16                 ; 2.1.92: sechs Knoepfe
        CALL gmul
        clc
        adc #WY+50
        sta RY
        rts
; 2.1.92: Text des Knopfs SCDI: A/X = deutsch/englisch
sc_btx: LDAL SCDI
        cmp #5
        bcc @n
        jsr sc_lvl
        clc
        adc #5
@n:     asl
        tax
        LDALX sc_bt
        pha
        LDALX sc_bte
        tax
        pla
        rts

; ---------- Klicks ----------
xf_sc_click:
        jsr sc_lclk             ; 2.1.94: Sichern/Laden
        bcc *+3
        rtl
        lda #0                  ; Knoepfe
        STAL SCDI
@b:     LDAL SCDI
        cmp #6
        bcs @brd
        jsr sc_bpos
        CALL inrect
        bcs @hit
        INCL SCDI
        bra @b
@hit:   LDAL SCDI
        asl
        tax
        jmp (sc_bc,x)
@brd:   lda #SC_BX              ; Brett
        sta RX
        lda #SC_BY
        sta RY
        lda #8*SC_SQ
        sta RW
        sta RH
        CALL inrect
        bcs *+3
        rtl
        lda #0                  ; Feld unter der Maus suchen
        STAL SCDI
@s:     jsr sc_sqof
        STAL SCDP
        LDAL SCDX
        sta RX
        LDAL SCDY
        sta RY
        lda #SC_SQ
        sta RW
        sta RH
        CALL inrect
        bcs @got
        INCL SCDI
        LDAL SCDI
        cmp #64
        bcc @s
        rtl
@got:   LDAL SCDP
        jsr sc_tap
        CALL redraw_win
        rtl
sc_bc:  .addr sc_c0, sc_c1, sc_c2, sc_c3, sc_c4, sc_c5
sc_c4:  jsr sc_undo             ; 2.1.92: zuruecknehmen
        rtl
sc_c5:  jsr sc_lvl               ; Stufe weiter (2.1.97: fuenf Stufen)
        inc a
        cmp #5
        bcc *+5
        lda #0
        asl
        tax
        LDALX sc_lvi
        STAL SCLV
        CALL redraw_win
        rtl
sc_c0:  jsr sc_newpc            ; gegen den Computer
        rtl
sc_c1:  JSLF xf_sc6_new         ; uebers Netz: Gegner = Chat-Gegenstelle
        bcc @ok
        lda #11                 ; keine Gegenstelle
        STAL SCST
        CALL redraw_win
        rtl
@ok:    lda #1
        STAL SCMODE
        lda #0
        STAL SCME               ; Einladender spielt Weiss
        jsr sc_new0
        lda #'N'
        jsr sc_send1
        rtl
sc_c2:  LDAL SCOVER             ; aufgeben
        bne @r
        lda #1
        STAL SCOVER
        lda #8
        STAL SCST
        LDAL SCMODE
        beq @d
        lda #'A'
        jsr sc_send1
@d:     CALL redraw_win
@r:     rtl
sc_c3:  LDAL SCFLP              ; drehen
        eor #1
        STAL SCFLP
        CALL redraw_win
        rtl

; Klick auf Feld A
sc_tap: STAL SCDP
        LDAL SCOVER
        bne @r
        LDAL SCAIQ
        bne @r
        LDAL SCSTM              ; nur wenn wir am Zug sind
        CMPL SCME
        bne @r
        LDAL SCSEL
        bmi @sel
        CMPL SCDP               ; dasselbe Feld: abwaehlen
        bne @mv
        lda #$FFFF
        STAL SCSEL
@r:     rts
@mv:    LDAL SCSEL              ; Zug suchen (Umwandlung: Dame)
        tax
        LDAL SCDP
        ldy #5
        jsr sc_find
        bcs @sel                ; kein Zug: vielleicht neue Figur waehlen
        pha                     ; 2.1.95: Umwandlung? Figur waehlen lassen
        asl
        asl
        tax
        LDALX SCLM+2
        and #$00FF
        beq @np
        pla
        LDAL SCSEL
        STAL SCPQF
        LDAL SCDP
        STAL SCPQT
        lda #1
        STAL SCPQ
        lda #19
        STAL SCST
        rts
@np:    pla
        jsr sc_doit
        lda #$FFFF
        STAL SCSEL
        LDAL SCOVER             ; Gegner am Zug
        bne @r
        LDAL SCMODE
        bne @r
        lda #1                  ; Computer denkt im naechsten Bild
        STAL SCAIQ
        lda #5
        STAL SCST
        rts
@sel:   LDAL SCDP               ; eigene Figur?
        tax
        LDALX SCB
        and #$00FF
        beq @no
        and #8
        CMPL SCME
        bne @no
        LDAL SCDP
        STAL SCSEL
        rts
@no:    lda #$FFFF
        STAL SCSEL
        rts

; legalen Zug von X nach A suchen (Umwandlung Y bevorzugt) -> A = Nummer. C=1 keiner
sc_find:
        STAL SCDY
        txa
        STAL SCDX
        tya
        STAL SCDC
        lda #$FFFF
        STAL SCDI
        ldx #0
@l:     txa
        CMPL SCLN
        bcs @e
        asl
        asl
        tay
        phx
        tyx
        LDALX SCLM              ; von
        and #$00FF
        CMPL SCDX
        bne @n
        LDALX SCLM+1            ; nach
        and #$00FF
        CMPL SCDY
        bne @n
        LDALX SCLM+2            ; Umwandlung
        and #$00FF
        beq @t
        CMPL SCDC
        bne @c
@t:     pla                     ; genau passend
        STAL SCDI
        bra @e
@c:     lda 1,s                 ; andere Umwandlung: merken, weitersuchen
        STAL SCDI
@n:     plx
        inx
        bra @l
@e:     LDAL SCDI
        cmp #$FFFF
        beq @no
        clc
        rts
@no:    sec
        rts

; Zug Nummer A spielen; im Netz senden
sc_doit:
        pha
        jsr sc_hpush            ; 2.1.92: fuer "Zurueck" (A bleibt nicht)
        pla
        pha
        asl
        asl
        tax
        LDALX SCLM
        and #$00FF
        STAL SCLF
        LDALX SCLM+1
        and #$00FF
        STAL SCLT
        LDALX SCLM+2            ; Text fuer das Netz: Ze2e4[q]
        and #$00FF
        STAL SCDC
        LDALX SCLM+3            ; 2.1.95: Schlag/e.p. oder Bauernzug -> unumkehrbar
        and #$0003
        STAL SCIRR
        LDAL SCLF
        tax
        LDALX SCB
        and #$0007
        cmp #1
        bne @ib
        STAL SCIRR
@ib:
        LDAL SCMN               ; 2.1.94: in die Zugliste
        cmp #SC_LN
        bcs @nl
        asl
        tax
        LDAL SCLT
        xba
        ORAL SCLF
        STALX SCML
@nl:    pla
        phb
        phk
        plb
        jsr sc_play
        plb
        INCL SCMN
        jsr sc_upd
        LDAL SCOVER             ; 2.1.95: Remis durch 50 Zuege / Wiederholung
        bne @nr
        LDAL SCIRR
        JSLF xf_sc_after
        beq @nr
        clc
        adc #16
        STAL SCST
        lda #1
        STAL SCOVER
@nr:    LDAL SCMODE
        beq @r
        LDAL SCSTM              ; nur eigene Zuege senden (Gegner schon gezogen)
        CMPL SCME
        beq @r
        jsr sc_mvtx
        rts
@r:     rts
; eigenen Zug SCLF/SCLT/SCDC als "Zvvnn[p]" senden
sc_mvtx:
        lda #'Z'
        STAL SC6OUT
        LDAL SCLF
        ldx #1
        jsr @sq
        LDAL SCLT
        ldx #3
        jsr @sq
        lda #5
        STAL SC6OL
        LDAL SCDC
        beq @s
        tax
        LDALX sc_pl
        STAL SC6OUT+5
        lda #6
        STAL SC6OL
@s:     JSLF xf_sc6_send
        rts
@sq:    pha
        and #7
        clc
        adc #'a'
        STALX SC6OUT
        pla
        lsr
        lsr
        lsr
        lsr
        clc
        adc #'1'
        inx
        STALX SC6OUT
        rts
sc_pl:  .byte "..nbrq"
; einbuchstabiger Befehl A
sc_send1:
        STAL SC6OUT
        lda #1
        STAL SC6OL
        JSLF xf_sc6_send
        rts

; ---------- Tasten ----------
xf_sc_key:
        LDAL SCPQ               ; 2.1.95: Umwandlung per Taste
        beq @k0
        lda KEYC
        cmp #$1B
        bne @q1
        lda #0
        STAL SCPQ
        jsr sc_upd
        CALL redraw_win
        rtl
@q1:    and #$00DF
        ldx #14
@q2:    CMPLX sc_pqk
        beq @q3
        dex
        dex
        bpl @q2
        rtl
@q3:    txa
        lsr
        lsr
        eor #$FFFF
        sec
        adc #5
        jsr sc_pqdo
        rtl
@k0:    lda KEYC
        and #$00DF              ; 2.1.92: U = zuruecknehmen
        cmp #'U'
        bne @ks
        jsr sc_undo
        rtl
@ks:    cmp #'S'                ; 2.1.94: S sichern, L laden
        bne @k3
        jsr sc_fsave
        rtl
@k3:    cmp #'L'
        bne @k4
        jsr sc_fload
        rtl
@k4:
@k:     lda KEYC
        cmp #$1B
        bne @r
        CALL close_win
        CALL redraw_all
@r:     rtl

; ---------- jedes Bild: Computer zieht ----------
xf_sc_frame:
        LDAL SCAIQ
        bne *+3
        rtl
        lda WIN                 ; erst wenn "Denke ..." zu sehen ist
        cmp #SCKIND
        beq *+3
        rtl
        lda #0
        STAL SCAIQ
        LDAL SCOVER             ; nur wenn der Computer wirklich am Zug ist
        beq *+5
        jmp @r
        LDAL SCMODE
        beq *+5
        jmp @r
        LDAL SCSTM
        CMPL SCME
        beq @r
        JSLF xf_sc_book         ; 2.1.95: Eroeffnungsbuch
        cmp #$FFFF
        beq @sr
        pha
        and #$00FF
        tax
        pla
        xba
        and #$00FF
        ldy #5
        jsr sc_find
        bcs @sr
        jsr sc_doit
        jmp @r
@sr:    phb
        phk
        plb
        stz SCMP
        stz SCPLY
        stz SCCO
        jsr sc_evfull           ; 2.1.91: Wert der Stellung (dann laufend)
        stz SCSP
        stz SCTL
        jsr sc_lvl              ; Tiefe nach Stufe (sc_dpt)
        asl
        tax
        lda sc_dpt,x
        jsr sc_go
        jsr sc_lvl              ; 2.1.97: Meister - dazu Tiefe 4 mit Zeitgrenze
        cmp #4
        bne @nm
        jsr sc_deep
@nm:    jsr sc_legal            ; Zugliste der Wurzel wieder herstellen
        jsr sc_lvl              ; 2.1.97: Anfaenger - jeder zweite Zug zufaellig
        bne @nr
        jsr sc_rmv
@nr:    plb
        LDAL SCBMV              ; besten Zug in der Liste suchen
        and #$00FF
        tax
        LDAL SCBMV+1
        and #$00FF
        pha
        LDAL SCBMV+2
        and #$00FF
        tay
        pla
        jsr sc_find
        bcs @r
        jsr sc_doit
@r:     CALL redraw_win
        rtl

; 2.1.97: Suche ab der Wurzel mit Tiefe A (DB = diese Bank)
sc_go:  sta SXDP
        lda #$8300               ; -32000
        sta SXAL
        lda #32000
        sta SXBE
        jmp sc_srch
; 2.1.97: Meister - Zug aus Tiefe 3 merken, Tiefe 4 rechnen; reicht die Zeit
; (SC_TLIM Ticks) nicht, bricht sc_srch ab und der Zug aus Tiefe 3 gilt
SC_TLIM = 5400                  ; 90 s bei 60 Hz (ohne Beschleuniger reicht das meist fuer Tiefe 4)
sc_deep:
        lda SCBMV
        sta SCBK
        lda SCBMV+2
        sta SCBK+2
        pha
        pha
        TOOL $2503              ; GetTick
        pla
        ply
        clc
        adc #SC_TLIM
        sta SCDL
        stz SCAB
        stz SCNC
        stz SCMP
        stz SCPLY
        stz SCCO
        jsr sc_evfull
        stz SCSP
        lda #1
        sta SCTL
        lda #4
        jsr sc_go
        stz SCTL
        lda SCAB
        beq @r
        lda SCBK
        sta SCBMV
        lda SCBK+2
        sta SCBMV+2
@r:     rts
; 2.1.97: Anfaenger - mit Wahrscheinlichkeit 1/2 ein zufaelliger legaler Zug
sc_rmv: jsr sc_rnd
        and #$0100
        beq @r
        lda SCLN
        beq @r
        jsr sc_rnd
        and #$00FF
@m:     cmp SCLN
        bcc @k
        sbc SCLN
        bra @m
@k:     asl
        asl
        tax
        lda SCLM,x
        sta SCBMV
        lda SCLM+2,x
        sta SCBMV+2
@r:     rts

; ---------- Nachricht aus dem Netz (sc6.inc), DB = Hauptbank ----------
xf_sc_net:
        LDAL SC6ERR
        beq @m
        lda #0
        STAL SC6ERR
        lda #10                 ; nicht erreichbar
        STAL SCST
        jmp @show
@m:     LDAL SC6IN+1            ; Befehl
        and #$00FF
        cmp #'N'
        bne @z
        lda #1                  ; Einladung: wir spielen Schwarz
        STAL SCMODE
        lda #8
        STAL SCME
        jsr sc_new0
        jmp @show
@z:     cmp #'Z'
        bne @a
        LDAL SCMODE
        beq @bad
        LDAL SCSTM              ; Gegner muss am Zug sein
        CMPL SCME
        beq @bad
        ldx #2                  ; von
        jsr @sq
        bcs @bad
        pha
        ldx #4                  ; nach
        jsr @sq
        bcs @bad1
        STAL SCDY
        ldy #5                  ; Umwandlung (Dame, wenn nichts dabei)
        LDAL SC6IN
        and #$00FF
        cmp #6
        bcc @np
        LDAL SC6IN+6
        and #$00FF
        ldy #2
        cmp #'n'
        beq @np
        iny
        cmp #'b'
        beq @np
        iny
        cmp #'r'
        beq @np
        iny
@np:    plx
        LDAL SCDY
        jsr sc_find
        bcs @bad
        jsr sc_doit
        lda #$FFFF
        STAL SCSEL
        jmp @show
@bad1:  pla
@bad:   lda #9                  ; ungueltiger Zug
        STAL SCST
        bra @show
@a:     cmp #'A'
        bne @show
        lda #1
        STAL SCOVER
        lda #7                  ; Gegner hat aufgegeben
        STAL SCST
@show:  lda WIN                 ; Fenster nach vorn, Ding
        cmp #SCKIND
        beq @dr
        jsr sc_win
        lda #0
        JSLF xf_snd_fx
        rtl
@dr:    CALL redraw_win
        rtl
; Feldname an SC6IN+X (Linie, Reihe) -> A = Feld. C=1 ungueltig
@sq:    LDALX SC6IN
        and #$00FF
        sec
        sbc #'a'
        cmp #8
        bcs @sn
        STAL SCDC
        inx
        LDALX SC6IN
        and #$00FF
        sec
        sbc #'1'
        cmp #8
        bcs @sn
        asl
        asl
        asl
        asl
        ORAL SCDC
        clc
        rts
@sn:    sec
        rts

; ---------- Test: Perft (A = Tiefe) und Grundstellung ----------
xf_sc_perft:
        phb
        phk
        plb
        pha
        stz SXN
        stz SXN+2
        stz SCMP
        stz SCPLY
        pla
        jsr sc_perft
        plb
        rtl
xf_sc_init:
        phb                     ; Engine mit DB = X8
        phk
        plb
        jsr sc_init
        plb
        rtl
; Test: laufende Bewertung gegen vollstaendige (SXN = Differenz)
xf_sc_evchk:
        phb
        phk
        plb
        lda SCSC
        pha
        jsr sc_evfull
        pla
        sec
        sbc SCSC
        sta SXN
        plb
        rtl
; Test: Zug Nummer A der Liste spielen, neue Liste
xf_sc_tplay:
        phb
        phk
        plb
        jsr sc_play
        jsr sc_legal
        plb
        rtl
xf_sc_tlegal:
        phb
        phk
        plb
        jsr sc_legal
        plb
        rtl
