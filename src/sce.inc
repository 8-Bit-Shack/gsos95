; ================================================================
; GS/OS95 2.1.90: Schach - Engine (Bank X8)
; 0x88-Brett, Figur 0 leer, 1 Bauer, 2 Springer, 3 Laeufer, 4 Turm,
; 5 Dame, 6 Koenig, +8 = Schwarz. Feld = Reihe*16 + Linie (a1 = 0).
; Zug 4 Bytes: von, nach, Umwandlung (0/2..5), Art (1 Schlag, 2 en passant,
; 4 Rochade, 8 Doppelschritt). Referenz: tools/chessref.py (Perft).
; Alle sc_-Routinen laufen mit DB = Bank X8 (Variablen absolut);
; die xf_sc_-Einstiege schalten um.
; ================================================================
SC_MS  = 4000                   ; Zugstapel (1000 Zuege)
SC_MP  = 20                     ; hoechstens so viele Halbzuege tief

SCB:    .res 128                ; Brett
SCSTM:  .res 2                  ; 0 Weiss, 8 Schwarz am Zug
SCCAS:  .res 2                  ; Rochaderechte 1 WK, 2 WD, 4 SK, 8 SD
SCEP:   .res 2                  ; en-passant-Feld oder $FF
SCKP:   .res 4                  ; Koenigsfelder Weiss, Schwarz
; 2.1.94: ab hier mit SCB..SCKP als Datei *:System:GSOS95.SCHACH
SCFH:   .res 8                  ; "S1", Halbzuege, Spielart (SCME), Stufe
SC_LN  = 256
SC_FL  = 138+8+2*SC_LN          ; Dateilaenge
SCML:   .res 2*SC_LN            ; Zugliste: von | nach << 8
SCMS:   .res SC_MS              ; Zugstapel
SCMP:   .res 2                  ; naechster freier Platz (Bytes)
SCF:    .res 2                  ; beim Erzeugen: von, nach, Umwandlung, Art
SCT:    .res 2
SCPR:   .res 2
SCFL:   .res 2
SCK:    .res 2                  ; Hilfsvariablen
SCD:    .res 2
SCQ:    .res 2
SCBY:   .res 2
SCSQ:   .res 2
SCOP:   .res 2
SCU:    .res SC_MP*16           ; Rueckgaengig je Halbzug (16 Bytes)
SCSC:   .res 2                  ; 2.1.91: Bewertung Weiss - Schwarz (laufend)
SCCO:   .res 2                  ; 2.1.91: nur Schlagzuege erzeugen
SCPV:   .res 2
SCPLY:  .res 2
SXN:    .res 4                  ; Knotenzaehler (Perft)

; Richtungen
sc_kn:  .word $FFDF, $FFE1, $FFEE, $FFF2, $000E, $0012, $001F, $0021   ; -33, -31, -18, -14, 14, 18, 31, 33
sc_kg:  .word $FFEF, $FFF0, $FFF1, $FFFF, $0001, $000F, $0010, $0011   ; -17, -16, -15, -1, 1, 15, 16, 17
sc_dg:  .word $FFEF, $FFF1, $000F, $0011   ; -17, -15, 15, 17
sc_or:  .word $FFF0, $FFFF, $0001, $0010   ; -16, -1, 1, 16
sc_back: .byte 4, 2, 3, 5, 6, 3, 2, 4

; ---------- Grundstellung ----------
sc_init:
        ldx #126
@z:     stz SCB,x
        dex
        dex
        bpl @z
        sep #$20
        ldx #7
@r:     lda sc_back,x
        sta SCB,x
        ora #8
        sta SCB+$70,x
        lda #1
        sta SCB+$10,x
        lda #9
        sta SCB+$60,x
        dex
        bpl @r
        rep #$20
        stz SCSTM
        lda #15
        sta SCCAS
        lda #$FF
        sta SCEP
        lda #4
        sta SCKP
        lda #$74
        sta SCKP+2
        stz SCMP
        stz SCPLY
        rts

; Figur auf Feld X -> A (0..14)
.macro SCPC
        lda SCB,x
        and #$00FF
.endmacro

; ---------- angegriffen? Feld A, von Farbe SCBY (0/8). C=1 ja ----------
sc_att: sta SCSQ
        lda SCBY                ; Bauern
        bne @bs
        lda SCSQ
        sec
        sbc #15
        jsr @pw
        bcc *+5
        jmp @y
        lda SCSQ
        sec
        sbc #17
        jsr @pw
        bcc *+5
        jmp @y
        bra @kn
@bs:    lda SCSQ
        clc
        adc #15
        jsr @pw
        bcc *+5
        jmp @y
        lda SCSQ
        clc
        adc #17
        jsr @pw
        bcc *+5
        jmp @y
@kn:    lda SCBY                ; Springer
        ora #2
        sta SCQ
        ldy #14
@k:     lda SCSQ
        clc
        adc sc_kn,y
        bit #$0088
        bne @kx
        tax
        SCPC
        cmp SCQ
        beq @y
@kx:    dey
        dey
        bpl @k
        lda SCBY                ; Koenig
        ora #6
        sta SCQ
        ldy #14
@g:     lda SCSQ
        clc
        adc sc_kg,y
        bit #$0088
        bne @gx
        tax
        SCPC
        cmp SCQ
        beq @y
@gx:    dey
        dey
        bpl @g
        lda SCBY                ; Laeufer/Dame diagonal
        ora #3
        sta SCQ
        ldy #6
@d:     lda sc_dg,y
        jsr @ray
        bcs @y
        dey
        dey
        bpl @d
        lda SCBY                ; Turm/Dame gerade
        ora #4
        sta SCQ
        ldy #6
@o:     lda sc_or,y
        jsr @ray
        bcs @y
        dey
        dey
        bpl @o
        clc
        rts
@y:     sec
        rts
; Bauer der Farbe SCBY auf Feld A? C=1
@pw:    bit #$0088
        bne @pn
        tax
        SCPC
        sta SCD
        lda SCBY
        ora #1
        cmp SCD
        beq @py
@pn:    clc
        rts
@py:    sec
        rts
; Strahl in Richtung A: erste Figur SCQ oder Dame der Farbe? C=1
@ray:   sta SCD
        lda SCSQ
@rl:    clc
        adc SCD
        bit #$0088
        bne @rn
        tax
        SCPC
        beq @re
        cmp SCQ
        beq @py
        sta SCK
        lda SCBY
        ora #5
        cmp SCK
        beq @py
@rn:    clc
        rts
@re:    txa
        bra @rl

; ---------- Zug anhaengen: SCF, A = nach, SCPR, SCFL ----------
sc_add: sta SCT
        ldy SCMP
        cpy #SC_MS-4
        bcs @r
        sep #$20
        lda SCF
        sta SCMS,y
        lda SCT
        sta SCMS+1,y
        lda SCPR
        sta SCMS+2,y
        lda SCFL
        sta SCMS+3,y
        rep #$20
        tya
        clc
        adc #4
        sta SCMP
@r:     rts
; Umwandlungen D, T, L, S zum Feld A (Art SCFL)
sc_prom:
        pha
        lda #5
        sta SCPR
        lda 1,s
        jsr sc_add
        dec SCPR
        lda 1,s
        jsr sc_add
        dec SCPR
        lda 1,s
        jsr sc_add
        dec SCPR
        pla
        jsr sc_add
        stz SCPR
        rts

; ---------- pseudolegale Zuege der Farbe SCSTM an den Stapel ----------
sc_gen: lda SCSTM
        eor #8
        sta SCOP
        stz SCPR
        lda #0
@sq:    sta SCF
        bit #$0088
        beq *+5
        jmp @nx
        tax
        SCPC
        bne *+5
        jmp @nx
        sta SCK
        and #8
        cmp SCSTM
        beq *+5
        jmp @nx
        lda SCK
        and #7
        cmp #1
        bne *+5
        jmp @pawn
        cmp #2
        bne @nk
        ldy #14                 ; Springer
@kl:    phy
        lda sc_kn,y
        jsr @step
        ply
        dey
        dey
        bpl @kl
        jmp @nx
@nk:    cmp #6
        bne @sl
        ldy #14                 ; Koenig
@gl:    phy
        lda sc_kg,y
        jsr @step
        ply
        dey
        dey
        bpl @gl
        jsr @cast
        jmp @nx
@sl:    cmp #3                  ; Laeufer, Turm, Dame
        beq @dg
        cmp #4
        beq @og
        jsr @dg0                ; Dame: beides
        jsr @og0
        jmp @nx
@dg:    jsr @dg0
        jmp @nx
@og:    jsr @og0
        jmp @nx
@dg0:   ldy #6
@d:     phy
        lda sc_dg,y
        jsr @slide
        ply
        dey
        dey
        bpl @d
        rts
@og0:   ldy #6
@o:     phy
        lda sc_or,y
        jsr @slide
        ply
        dey
        dey
        bpl @o
        rts
@nx:    lda SCF
        inc a
        cmp #128
        bcs *+5
        jmp @sq
        rts
; ein Schritt in Richtung A (Springer, Koenig)
@step:  clc
        adc SCF
        bit #$0088
        bne @sr
        tax
        SCPC
        bne @sc
        lda SCCO                ; nur Schlagzuege?
        bne @sr
        stz SCFL
        txa
        jmp sc_add
@sc:    and #8
        cmp SCOP
        bne @sr
        lda #1
        sta SCFL
        txa
        jmp sc_add
@sr:    rts
; gleiten in Richtung A
@slide: sta SCD
        lda SCF
@sll:   clc
        adc SCD
        bit #$0088
        bne @sr
        tax
        SCPC
        bne @slc
        lda SCCO
        bne @sq0
        stz SCFL
        phx
        txa
        jsr sc_add
        pla
        bra @sll
@sq0:   txa
        bra @sll
@slc:   and #8
        cmp SCOP
        bne @sr
        lda #1
        sta SCFL
        txa
        jmp sc_add
; Rochade
@cast:  lda SCCO                ; nur Schlagzuege: keine Rochade
        beq *+3
        rts
        lda SCSTM
        beq *+5
        jmp @cb
        lda SCF
        cmp #4
        bne @sr
        lda SCCAS
        and #1
        beq @wq
        lda SCB+5
        and #$00FF
        bne @wq
        lda SCB+6
        and #$00FF
        bne @wq
        lda SCB+7
        and #$00FF
        cmp #4
        bne @wq
        lda #8
        sta SCBY
        lda #4
        jsr sc_att
        bcs @wq
        lda #5
        jsr sc_att
        bcs @wq
        lda #4
        sta SCFL
        lda #6
        jsr sc_add
@wq:    lda SCCAS
        and #2
        beq @sr2
        lda SCB+1
        and #$00FF
        bne @sr2
        lda SCB+2
        and #$00FF
        bne @sr2
        lda SCB+3
        and #$00FF
        bne @sr2
        lda SCB+0
        and #$00FF
        cmp #4
        bne @sr2
        lda #8
        sta SCBY
        lda #4
        jsr sc_att
        bcs @sr2
        lda #3
        jsr sc_att
        bcs @sr2
        lda #4
        sta SCFL
        lda #2
        jmp sc_add
@sr2:   rts
@cb:    lda SCF
        cmp #$74
        bne @sr2
        lda SCCAS
        and #4
        beq @bq
        lda SCB+$75
        and #$00FF
        bne @bq
        lda SCB+$76
        and #$00FF
        bne @bq
        lda SCB+$77
        and #$00FF
        cmp #12
        bne @bq
        stz SCBY
        lda #$74
        jsr sc_att
        bcs @bq
        lda #$75
        jsr sc_att
        bcs @bq
        lda #4
        sta SCFL
        lda #$76
        jsr sc_add
@bq:    lda SCCAS
        and #8
        beq @sr2
        lda SCB+$71
        and #$00FF
        bne @sr2
        lda SCB+$72
        and #$00FF
        bne @sr2
        lda SCB+$73
        and #$00FF
        bne @sr2
        lda SCB+$70
        and #$00FF
        cmp #12
        bne @sr2
        stz SCBY
        lda #$74
        jsr sc_att
        bcc *+5
        jmp @sr2
        lda #$73
        jsr sc_att
        bcc *+5
        jmp @sr2
        lda #4
        sta SCFL
        lda #$72
        jmp sc_add
; Bauer
@pawn:  lda SCSTM
        bne @pb
        lda #16
        sta SCD
        lda #1
        sta SCQ                 ; Startreihe
        lda #7
        sta SCK                 ; letzte Reihe
        bra @pg
@pb:    lda #$FFF0               ; -16
        sta SCD
        lda #6
        sta SCQ
        stz SCK
@pg:    lda SCCO                ; nur Schlagzuege: keine Schritte
        beq *+5
        jmp @pc
        lda SCF                 ; ein Schritt
        clc
        adc SCD
        bit #$0088
        bne @pc
        tax
        SCPC
        bne @pc
        stz SCFL
        txa
        lsr
        lsr
        lsr
        lsr
        cmp SCK
        bne @p1
        txa
        jsr sc_prom
        bra @pc
@p1:    phx
        txa
        jsr sc_add
        plx
        lda SCF                 ; zwei Schritte von der Startreihe
        lsr
        lsr
        lsr
        lsr
        cmp SCQ
        bne @pc
        txa
        clc
        adc SCD
        tax
        SCPC
        bne @pc
        lda #8
        sta SCFL
        txa
        jsr sc_add
@pc:    lda SCD                 ; schlagen links/rechts
        dec a
        jsr @pcap
        lda SCD
        inc a
        jsr @pcap
        jmp @nx
@pcap:  clc
        adc SCF
        bit #$0088
        bne @pr
        tax
        SCPC
        beq @pe
        and #8
        cmp SCOP
        bne @pr
        lda #1
        sta SCFL
        txa
        lsr
        lsr
        lsr
        lsr
        cmp SCK
        bne @pa
        txa
        jmp sc_prom
@pa:    txa
        jmp sc_add
@pe:    txa
        cmp SCEP
        bne @pr
        lda #2
        sta SCFL
        txa
        jmp sc_add
@pr:    rts

; ---------- Zug an Stapelplatz Y ausfuehren (Rueckgaengig in SCU[SCPLY]) ----------
sc_make:
        sty SCQ
        lda SCPLY               ; Rueckgaengig-Satz: geschlagen, Rechte, ep, Koenige, Wert
        asl
        asl
        asl
        asl
        tax
        lda SCSC
        sta SCU+8,x
        lda SCMS+1,y            ; nach
        and #$00FF
        sta SCT
        phx
        tax
        SCPC
        plx
        sta SCU,x
        lda SCCAS
        sta SCU+2,x
        lda SCEP
        sta SCU+4,x
        lda SCKP                ; Koenige (je ein Byte reicht)
        sep #$20
        sta SCU+6,x
        lda SCKP+2
        sta SCU+7,x
        rep #$20
        ldy SCQ
        lda SCMS,y              ; von
        and #$00FF
        sta SCF
        lda SCMS+2,y
        and #$00FF
        sta SCPR
        lda SCMS+3,y
        and #$00FF
        sta SCFL
        ldx SCF                 ; Figur
        SCPC
        sta SCK
        jsr sc_mdel             ; 2.1.91: Bewertung mitfuehren
        lda SCPR                ; Umwandlung?
        beq @np
        ora SCSTM
        bra @pt
@np:    lda SCK
@pt:    ldx SCT
        sep #$20
        sta SCB,x
        ldx SCF
        stz SCB,x
        rep #$20
        lda SCFL                ; en passant: geschlagenen Bauern weg
        and #2
        beq @nc
        lda SCT
        ldx SCSTM
        bne @eb
        sec
        sbc #16
        bra @ex
@eb:    clc
        adc #16
@ex:    tax
        sep #$20
        stz SCB,x
        rep #$20
@nc:    lda SCFL                ; Rochade: Turm mitziehen
        and #4
        beq @nr
        lda SCT
        cmp #6
        bne @c2
        ldx #7
        ldy #5
        bra @mv
@c2:    cmp #2
        bne @c3
        ldx #0
        ldy #3
        bra @mv
@c3:    cmp #$76
        bne @c4
        ldx #$77
        ldy #$75
        bra @mv
@c4:    ldx #$70
        ldy #$73
@mv:    sep #$20
        lda SCB,x
        sta SCB,y
        stz SCB,x
        rep #$20
@nr:    lda SCK                 ; Koenig gezogen
        and #7
        cmp #6
        bne @nk
        lda SCSTM
        lsr
        lsr
        tax
        lda SCT
        sta SCKP,x
@nk:    lda SCF                 ; Rochaderechte
        jsr @cr
        lda SCT
        jsr @cr
        lda SCFL                ; en-passant-Feld
        and #8
        beq @ne
        lda SCF
        clc
        adc SCT
        lsr
        bra @ns
@ne:    lda #$FF
@ns:    sta SCEP
        lda SCSTM
        eor #8
        sta SCSTM
        inc SCPLY
        rts
@cr:    ldx #10
@cl:    cmp sc_crs,x
        beq @cm
        dex
        dex
        bpl @cl
        rts
@cm:    lda sc_crb,x
        eor #$FFFF
        and SCCAS
        sta SCCAS
        rts
sc_crs: .word 0, 7, 4, $70, $77, $74
sc_crb: .word 2, 1, 3, 8, 4, 12

; ---------- Zug an Stapelplatz Y zuruecknehmen ----------
sc_unmake:
        dec SCPLY
        lda SCSTM
        eor #8
        sta SCSTM
        lda SCMS,y
        and #$00FF
        sta SCF
        lda SCMS+1,y
        and #$00FF
        sta SCT
        lda SCMS+2,y
        and #$00FF
        sta SCPR
        lda SCMS+3,y
        and #$00FF
        sta SCFL
        lda SCPLY
        asl
        asl
        asl
        asl
        sta SCQ
        ldx SCT                 ; Figur zurueck
        SCPC
        ldx SCPR
        beq @np
        lda SCSTM
        ora #1
@np:    ldx SCF
        sep #$20
        sta SCB,x
        rep #$20
        ldy SCQ                 ; Geschlagenes zurueck
        lda SCU,y
        ldx SCT
        sep #$20
        sta SCB,x
        rep #$20
        lda SCFL
        and #2
        beq @nc
        lda SCT
        ldx SCSTM
        bne @eb
        sec
        sbc #16
        bra @ex
@eb:    clc
        adc #16
@ex:    tax
        lda SCSTM
        eor #9                  ; Bauer der anderen Farbe
        sep #$20
        sta SCB,x
        rep #$20
@nc:    lda SCFL
        and #4
        beq @nr
        lda SCT
        cmp #6
        bne @c2
        ldx #5
        ldy #7
        bra @mv
@c2:    cmp #2
        bne @c3
        ldx #3
        ldy #0
        bra @mv
@c3:    cmp #$76
        bne @c4
        ldx #$75
        ldy #$77
        bra @mv
@c4:    ldx #$73
        ldy #$70
@mv:    sep #$20
        lda SCB,x
        sta SCB,y
        stz SCB,x
        rep #$20
@nr:    ldy SCQ
        lda SCU+8,y             ; Bewertung zurueck
        sta SCSC
        lda SCU+2,y
        sta SCCAS
        lda SCU+4,y
        sta SCEP
        lda SCU+6,y
        and #$00FF
        sta SCKP
        lda SCU+7,y
        and #$00FF
        sta SCKP+2
        rts

; ---------- nach sc_make: hat der Ziehende seinen Koenig im Schach? C=1 ----------
sc_ill: lda SCSTM               ; Gegner (jetzt am Zug) greift an
        sta SCBY
        eor #8
        lsr
        lsr
        tax
        lda SCKP,x
        jmp sc_att
; steht die Seite am Zug im Schach? C=1
sc_inchk:
        lda SCSTM
        eor #8
        sta SCBY
        lda SCSTM
        lsr
        lsr
        tax
        lda SCKP,x
        jmp sc_att

; ---------- Perft (Test) ----------
sc_perft:                       ; A = Tiefe; Zaehler SXN (32 Bit) wird erhoeht
        cmp #0                  ; (Flags nicht vom Aufrufer uebernehmen)
        bne @d
        inc SXN
        bne @r
        inc SXN+2
@r:     rts
@d:     pha
        lda SCMP
        pha                     ; Anfang der Zugliste
        jsr sc_gen
        lda 1,s
@l:     cmp SCMP
        bcs @e
        tay
        pha
        jsr sc_make
        jsr sc_ill
        bcs @u
        lda 5,s                 ; Tiefe - 1
        dec a
        ldy SCMP                ; Liste des Kindes beginnt hinter unserer
        phy
        jsr sc_perft
        ply
@u:     lda 1,s
        tay
        jsr sc_unmake
        pla
        clc
        adc #4
        bra @l
@e:     pla
        sta SCMP
        pla
        rts

; ---------- Bewertung aus Sicht der Seite am Zug ----------
; Material + Mitte fuer Springer/Laeufer/Dame + Vorruecken der Bauern
sc_val: .word 0, 100, 300, 320, 500, 900, 0, 0
sc_cb:  .word 0, 2, 4, 6, 6, 4, 2, 0
sc_eval:                        ; 2.1.91: laufender Wert (sc_mdel)
        lda SCSC
        ldx SCSTM
        beq @w
        eor #$FFFF
        inc a
@w:     rts
; Wert einer Figur A auf Feld X (Tabelle sc_pst, scdata.inc)
sc_pv:  and #$000F
        xba
        sta SCPV
        txa
        asl
        ora SCPV
        tax
        lda sc_pst,x
        rts
; ganze Stellung neu bewerten -> SCSC
sc_evfull:
        stz SCSC
        ldx #0
@l:     txa
        bit #$0088
        bne @n
        SCPC
        beq @n
        phx
        jsr sc_pv
        plx
        clc
        adc SCSC
        sta SCSC
@n:     inx
        cpx #128
        bcc @l
        rts
; Aenderung der Bewertung durch den Zug (aus sc_make, Brett noch unveraendert:
; SCF, SCT, SCPR, SCFL, SCK = Figur)
sc_mdel:
        phx
        phy
        lda SCK                 ; - Figur auf dem Ausgangsfeld
        ldx SCF
        jsr sc_pv
        eor #$FFFF
        inc a
        clc
        adc SCSC
        sta SCSC
        lda SCPR                ; + neue Figur auf dem Ziel
        beq @nm
        ora SCSTM
        bra @np
@nm:    lda SCK
@np:    ldx SCT
        jsr sc_pv
        clc
        adc SCSC
        sta SCSC
        ldx SCT                 ; - geschlagene Figur
        SCPC
        beq @ne
        ldx SCT
        jsr sc_pv
        eor #$FFFF
        inc a
        clc
        adc SCSC
        sta SCSC
@ne:    lda SCFL                ; en passant: Bauer neben dem Ziel
        and #2
        beq @nc
        lda SCT
        ldx SCSTM
        bne @eb
        sec
        sbc #16
        bra @ex
@eb:    clc
        adc #16
@ex:    tax
        lda SCSTM
        eor #9
        jsr sc_pv
        eor #$FFFF
        inc a
        clc
        adc SCSC
        sta SCSC
@nc:    lda SCFL                ; Rochade: Turm von/nach
        and #4
        beq @r
        ldy #0
@cl:    lda sc_cas,y
        cmp SCT
        beq @cf
        tya
        clc
        adc #6
        tay
        cpy #24
        bcc @cl
        bra @r
@cf:    phy
        lda SCSTM
        ora #4
        ldx sc_cas+2,y
        jsr sc_pv
        eor #$FFFF
        inc a
        clc
        adc SCSC
        sta SCSC
        ply
        lda SCSTM
        ora #4
        ldx sc_cas+4,y
        jsr sc_pv
        clc
        adc SCSC
        sta SCSC
@r:     ply
        plx
        rts
; Rochade: Koenigsziel, Turm von, Turm nach
sc_cas: .word 6, 7, 5, 2, 0, 3, $76, $77, $75, $72, $70, $73

; ---------- Suche: Negamax mit Alpha-Beta, Schlagzug-Suche am Ende ----------
; Je Suchtiefe (SCSP) ein Satz: SXDP Tiefe, SXAL Alpha, SXBE Beta, SXBS Bestes,
; SXST/SXEN Zugliste, SXLG legale Zuege, SXPA Durchgang (erst Schlagzuege).
SC_SD  = 16
SC_QD  = 6                      ; 2.1.91: hoechstens 4 Halbzuege Schlagzug-Suche
SXDP:    .res SC_SD*2
SXAL:    .res SC_SD*2
SXBE:    .res SC_SD*2
SXBS:    .res SC_SD*2
SXST:    .res SC_SD*2
SXEN:    .res SC_SD*2
SXLG:    .res SC_SD*2
SXPA:    .res SC_SD*2
SXIX:    .res SC_SD*2
SCSP:   .res 2
SCBMV:  .res 4                  ; bester Zug der Wurzel
SCR:    .res 2                  ; Zufall
SCTL:   .res 2                  ; 2.1.97: Zeitgrenze an
SCAB:   .res 2                  ;         abgebrochen
SCNC:   .res 2                  ;         Knoten
SCDL:   .res 2                  ;         Ende (Tick)
SCBK:   .res 4                  ;         Zug aus Tiefe 3
; A > B (vorzeichenbehaftet)? A, B je eor $8000 und dann vorzeichenlos
.macro SCGT b
        eor #$8000
        sta SCT
        lda b
        eor #$8000
        cmp SCT                 ; C=0: b < A  (also A > b)
.endmacro

sc_srch:
        lda SCTL                ; 2.1.97: Zeitgrenze (Meister)
        beq @go
        lda SCAB
        bne @ab
        inc SCNC
        lda SCNC
        and #$00FF
        bne @go
        pha
        pha
        TOOL $2503              ; GetTick
        pla
        ply
        sec
        sbc SCDL
        bmi @go
        lda #1
        sta SCAB
@ab:    lda #0
        rts
@go:    lda SCSP
        asl
        tax
        lda SXDP,x
        bne *+5
        jmp sc_qs
        lda #$8300               ; -32000
        sta SXBS,x
        stz SXLG,x
        lda SCMP
        sta SXST,x
        jsr sc_gen
        lda SCSP
        asl
        tax
        lda SCMP
        sta SXEN,x
        lda #1
        sta SXPA,x               ; 1 = Schlagzuege, 0 = die anderen
@pass:  lda SXST,x
@mv:    sta SXIX,x
        cmp SXEN,x
        bcc *+5
        jmp @pe
        tay
        lda SCMS+3,y            ; passt der Zug zum Durchgang?
        and #3
        beq @q0
        lda #1
@q0:    cmp SXPA,x
        beq *+5
        jmp @nx
        jsr sc_make
        jsr sc_ill
        bcc @ok
        lda SCSP
        asl
        tax
        ldy SXIX,x
        jsr sc_unmake
        jmp @nx0
@ok:    lda SCSP
        asl
        tax
        inc SXLG,x
        lda SXDP,x               ; Kind: Tiefe - 1, Fenster gespiegelt
        dec a
        sta SXDP+2,x
        lda SXBE,x
        eor #$FFFF
        inc a
        sta SXAL+2,x
        lda SXAL,x
        eor #$FFFF
        inc a
        sta SXBE+2,x
        inc SCSP
        jsr sc_srch
        dec SCSP
        eor #$FFFF
        inc a
        pha
        lda SCSP
        asl
        tax
        ldy SXIX,x
        jsr sc_unmake
        lda SCSP                ; Wurzel: etwas Zufall fuer Abwechslung
        bne @nr
        jsr sc_rnd
        and #3
        clc
        adc 1,s
        sta 1,s
@nr:    lda SCSP
        asl
        tax
        lda 1,s
        SCGT {SXBS,x}
        bcs @nb
        lda 1,s
        sta SXBS,x
        lda SCSP                ; Wurzel: Zug merken
        bne @nb
        ldy SXIX,x
        lda SCMS,y
        sta SCBMV
        lda SCMS+2,y
        sta SCBMV+2
@nb:    lda SCSP
        asl
        tax
        lda 1,s
        SCGT {SXAL,x}
        bcs @na
        lda 1,s
        sta SXAL,x
        SCGT {SXBE,x}            ; Alpha >= Beta: Schnitt
        bcs @na
        pla
        bra @cut
@na:    pla
@nx0:   lda SCSP
        asl
        tax
@nx:    lda SXIX,x
        clc
        adc #4
        jmp @mv
@pe:    lda SXPA,x
        beq @done
        stz SXPA,x
        jmp @pass
@cut:   lda SXBE,x               ; (Schnitt: Alpha erreicht Beta)
        cmp #0
@done:  lda SCSP
        asl
        tax
        lda SXST,x
        sta SCMP
        lda SXLG,x
        bne @r
        jsr sc_inchk            ; keine legalen Zuege: matt oder patt
        lda SCSP
        asl
        tax
        bcc @pt
        lda #$8AD0               ; -30000
        clc
        adc SCSP
        rts
@pt:    lda #0
        rts
@r:     lda SXBS,x
        rts

; Schlagzug-Suche: Stehwert, dann nur Schlagzuege
sc_qs:  jsr sc_eval
        pha
        lda SCSP
        asl
        tax
        lda 1,s
        sta SXBS,x
        SCGT {SXBE,x}            ; Stehwert >= Beta: sofort
        bcs @a
        pla
        rts
@a:     lda 1,s
        SCGT {SXAL,x}
        bcs @b
        lda 1,s
        sta SXAL,x
@b:     pla
        lda SCSP
        cmp #SC_QD              ; 2.1.91: Schlagzug-Suche begrenzt
        bcc @g
        lda SXBS,x
        rts
@g:     lda SCMP
        sta SXST,x
        lda #1                  ; 2.1.91: nur Schlagzuege
        sta SCCO
        jsr sc_gen
        stz SCCO
        lda SCSP
        asl
        tax
        lda SCMP
        sta SXEN,x
        lda #5                  ; 2.1.91: wertvollstes Opfer zuerst (D, T, L, S, B)
        sta SXPA,x
@pass:  lda SXST,x
@mv:    sta SXIX,x
        cmp SXEN,x
        bcc *+5
        jmp @pe
        tay
        lda SCMS+3,y
        and #3
        bne *+5
        jmp @nx
        lda SCMS+1,y            ; Opfer: Figur auf dem Ziel (en passant: Bauer)
        and #$00FF
        phx
        tax
        SCPC
        plx
        and #7
        bne @v
        lda #1
@v:     cmp #3                  ; Laeufer und Springer zusammen
        bne @v2
        lda #2
@v2:    cmp SXPA,x
        beq *+5
        jmp @nx
        jsr sc_make
        jsr sc_ill
        bcc @ok
        lda SCSP
        asl
        tax
        ldy SXIX,x
        jsr sc_unmake
        jmp @nx0
@ok:    lda SCSP
        asl
        tax
        stz SXDP+2,x
        lda SXBE,x
        eor #$FFFF
        inc a
        sta SXAL+2,x
        lda SXAL,x
        eor #$FFFF
        inc a
        sta SXBE+2,x
        inc SCSP
        jsr sc_qs
        dec SCSP
        eor #$FFFF
        inc a
        pha
        lda SCSP
        asl
        tax
        ldy SXIX,x
        jsr sc_unmake
        lda SCSP
        asl
        tax
        lda 1,s
        SCGT {SXBS,x}
        bcs @nb
        lda 1,s
        sta SXBS,x
@nb:    lda 1,s
        SCGT {SXAL,x}
        bcs @na
        lda 1,s
        sta SXAL,x
        SCGT {SXBE,x}
        bcs @na
        pla
        bra @done
@na:    pla
@nx0:   lda SCSP
        asl
        tax
@nx:    lda SXIX,x
        clc
        adc #4
        jmp @mv
@pe:    lda SXPA,x              ; naechste Opferklasse
        dec a
        cmp #3                  ; (3 = Laeufer ist bei 2 dabei)
        bne @p3
        dec a
@p3:    sta SXPA,x
        cmp #0                  ; (Flags vom Vergleich oben nicht nehmen)
        beq @done
        jmp @pass
@done:  lda SCSP
        asl
        tax
        lda SXST,x
        sta SCMP
        lda SXBS,x
        rts

sc_rnd: lda SCR
        bne @g
        lda $E0C02E
        ora #1
@g:     sta SCK
        asl
        asl
        asl
        asl
        asl
        asl
        asl
        eor SCK
        sta SCK
        xba
        and #$00FF
        lsr
        eor SCK
        sta SCK
        xba
        and #$FF00
        eor SCK
        sta SCR
        rts

; ---------- legale Zuege der Stellung -> SCLM (je 4 Bytes), SCLN Anzahl ----------
SCLM:   .res 4*128
SCLN:   .res 2
sc_legal:
        stz SCMP
        stz SCPLY
        jsr sc_gen
        stz SCLN
        ldy #0
@l:     cpy SCMP
        bcs @r
        phy
        jsr sc_make
        jsr sc_ill
        ply
        php
        phy
        jsr sc_unmake
        ply
        plp
        bcs @n
        lda SCLN                ; uebernehmen
        cmp #128
        bcs @n
        asl
        asl
        tax
        lda SCMS,y
        sta SCLM,x
        lda SCMS+2,y
        sta SCLM+2,x
        inc SCLN
@n:     iny
        iny
        iny
        iny
        bra @l
@r:     rts

; Zug SCLM-Nummer A ausfuehren (fuer das Spiel: Stapel und Halbzug zurueck)
sc_play:
        asl
        asl
        tax
        lda SCLM,x
        sta SCMS
        lda SCLM+2,x
        sta SCMS+2
        stz SCPLY
        ldy #0
        jsr sc_make
        stz SCPLY
        stz SCMP
        rts
