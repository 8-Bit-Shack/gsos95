; ================================================================
; GS/OS95 2.1.84: Fensterarten 55-60 (Bank X5, Weg ueber X7/X8)
; 55 Selbsttest, 56 Protokoll, 57 Musik (X6), 58 Lupe, 59 Zeichentabelle,
; 60 Designs, 61 Startpruefung (2.1.85, rb.inc in X9), 68 CoGS (cogspanel.inc in X11)
; ================================================================
G9K0 = 55

xf_g9_draw:
        lda WIN
        sec
        sbc #G9K0
        asl
        tax
        jsr (g9_dt,x)
        rtl
xf_g9_click:
        lda WIN
        sec
        sbc #G9K0
        asl
        tax
        jsr (g9_ct,x)
        rtl
xf_g9_key:
        lda WIN
        sec
        sbc #G9K0
        asl
        tax
        jsr (g9_kt,x)
        rtl
xf_g9_title:
        jsr t5_clr
        lda WIN
        sec
        sbc #G9K0
        asl
        tax
        LDALX g9_tt
        pha
        LDALX g9_tte
        tax
        lda WIN                 ; 2.4.12: Art 71 ist Reversi oder Vier gewinnt (CBG, ui12.inc)
        cmp #71
        bne @t83
        LDAL CBG
        beq @t
        pla
        lda #bv_ttl
        ldx #bv_ttl_en
        bra @t2
@t83:   cmp #83                 ; Umrechner oder Weltzeit
        bne @t
        LDAL CUW
        beq @t
        pla
        lda #wz_ttl
        ldx #wz_ttl_en
        bra @t2
@t:     pla
@t2:    jsr t5_sl
        jsr t5_draw
        rtl
g9_dt:  .addr stt_draw, lg_draw, mu5_draw, lu_draw, zt_draw, ds_draw, rb5_draw, mm5_draw, sc5_draw, cm_draw, ms5_draw, mc5_draw, aw5_draw, cg5_draw, tw5_draw, rd5_draw, u12_draw, u12_draw, u12_draw, u12_draw, u12_draw, u12_draw, u12_draw, u12_draw, u12_draw, u12_draw, u12_draw, u12_draw, u12_draw, u13_draw, u13_draw, u13_draw, u13_draw, u13_draw, u13_draw, u13_draw, u13_draw, u13_draw
g9_ct:  .addr g9_rts, lg_click, mu5_click, g9_rts, zt_click, ds_click, rb5_click, mm5_click, sc5_click, g9_rts, ms5_click, mc5_click, aw5_click, cg5_click, tw5_click, rd5_click, u12_click, u12_click, u12_click, u12_click, u12_click, u12_click, u12_click, u12_click, u12_click, u12_click, u12_click, u12_click, u12_click, u13_click, u13_click, u13_click, u13_click, u13_click, u13_click, u13_click, u13_click, u13_click
g9_kt:  .addr st_key, lg_key, mu5_key, lu_key, zt_key, ds_key, rb5_key, mm5_key, sc5_key, cm_key, ms5_key, mc5_key, aw5_key, cg5_key, tw5_key, rd5_key, u12_key, u12_key, u12_key, u12_key, u12_key, u12_key, u12_key, u12_key, u12_key, u12_key, u12_key, u12_key, u12_key, u13_key, u13_key, u13_key, u13_key, u13_key, u13_key, u13_key, u13_key, u13_key
g9_tt:  .addr st_ttl, lg_ttl, mu_ttl, lu_ttl, zt_ttl, ds_ttl, rb_ttl, mu_ttl, sc_ttl, cm_ttl, ms_ttl5, mc_ttl5, aw_ttl5, pn_ttl5, tw_ttl, rd_ttl, mq_ttl, hx_ttl, sj_ttl, sn_ttl, dc_ttl, ie_ttl, ci_ttl, g78_ttl, g79_ttl, g80_ttl, g81_ttl, g82_ttl, g83_ttl, g84_ttl, g85_ttl, g86_ttl, g87_ttl, g88_ttl, g89_ttl, g90_ttl, g91_ttl, g92_ttl
g9_tte: .addr st_ttl_en, lg_ttl_en, mu_ttl_en, lu_ttl_en, zt_ttl_en, ds_ttl_en, rb_ttl_en, mu_ttl_en, sc_ttl_en, cm_ttl_en, ms_ttl5_en, mc_ttl5_en, aw_ttl5_en, pn_ttl5_en, tw_ttl_en, rd_ttl_en, mq_ttl_en, hx_ttl_en, sj_ttl_en, sn_ttl_en, dc_ttl_en, ie_ttl_en, ci_ttl_en, g78_ttl_en, g79_ttl_en, g80_ttl_en, g81_ttl_en, g82_ttl_en, g83_ttl_en, g84_ttl_en, g85_ttl_en, g86_ttl_en, g87_ttl_en, g88_ttl_en, g89_ttl_en, g90_ttl_en, g91_ttl_en, g92_ttl_en
g9_rts: rts
rb5_draw:  JSLF xf_rb_draw         ; 2.1.85: Startpruefung (X9)
        rts
rb5_click: JSLF xf_rb_click
        rts
rb5_key:   JSLF xf_rb_key
        rts
ms5_draw:  JSLF xf_msn_draw        ; 2.1.98: GS Messenger (X10)
        rts
ms5_click: JSLF xf_msn_click
        rts
ms5_key:   JSLF xf_msn_key
        rts
u13_draw:  JSLF xf_u13_draw        ; 2.4.12: 84-88 (ui13.inc, X13)
        rts
u13_click: JSLF xf_u13_click
        rts
u13_key:   JSLF xf_u13_key
        rts
u12_draw:  JSLF xf_u12_draw        ; 2.4.9: 71-77 Weitere Programme (ui12.inc, X12)
        rts
u12_click: JSLF xf_u12_click
        rts
u12_key:   JSLF xf_u12_key
        rts
rd5_draw:  JSLF xf_rd_draw         ; 70: Liesmich (ui12.inc, X12)
        rts
rd5_click: JSLF xf_rd_click
        rts
rd5_key:   JSLF xf_rd_key
        rts
tw5_draw:  JSLF xf_tw_draw         ; 69: Tipp des Tages (look.inc, X11)
        rts
tw5_click: JSLF xf_tw_click
        rts
tw5_key:   JSLF xf_tw_key
        rts
cg5_draw:  JSLF xf_pn_draw         ; 68: CoGS (cogspanel.inc, X11)
        rts
cg5_click: JSLF xf_pn_click
        rts
cg5_key:   JSLF xf_pn_key
        rts
aw5_draw:  JSLF xf_acw_draw        ; 2.2.2: Beschleuniger (X6)
        rts
aw5_click: JSLF xf_acw_click
        rts
aw5_key:   JSLF xf_acw_key
        rts
mc5_draw:  JSLF xf_msc_draw
        rts
mc5_click: JSLF xf_msc_click
        rts
mc5_key:   JSLF xf_msc_key
        rts
sc5_draw:  JSLF xf_sc_draw         ; 2.1.90: Schach (X8)
        rts
sc5_click: JSLF xf_sc_click
        rts
sc5_key:   JSLF xf_sc_key
        rts
mm5_draw:  JSLF xf_mm_draw         ; 2.1.89: Mini-Player (X9)
        rts
mm5_click: JSLF xf_mm_click
        rts
mm5_key:   JSLF xf_mm_key
        rts
mu5_draw:  JSLF xf_mu_draw
        rts
mu5_click: JSLF xf_mu_click
        rts
mu5_key:   JSLF xf_ui_plkey        ; 2.4.5: L = Stueck auf die Wiedergabeliste
        bcs *+6
        JSLF xf_mu_key
        rts
; je Durchlauf der Hauptschleife (x5.s xf_x5_frame)
g9_frame:
        JSLF xf_msn_frame       ; 2.1.98: Messenger abfragen
        JSLF xf_sc_frame        ; 2.1.90: Schach - Computer zieht
        LDAL MUON               ; Musik spielt (mu.inc, X6)
        beq @l
        JSLF xf_mu_tick
@l:     lda NWIN                ; Lupe vorne?
        beq @r
        JSLF xf_lu_tick
@r:     rts
; Esc schliesst
g9_esc: CALL close_win
        CALL redraw_all
        rts

; ---------- gemeinsamer Textpuffer (Griff 8 KB): Bericht, Protokoll ----------
G9SZ = 8000
g9_buf: LDAL G9H+2              ; schon da?
        ORAL G9H
        bne @p
        pha
        pha
        pea $0000
        pea G9SZ+64
        lda USERID
        pha
        pea $C010
        pea $0000
        pea $0000
        TOOL $0902
        pla
        STAL G9H
        pla
        STAL G9H+2
        bcc @p
        lda #0
        STAL G9H
        STAL G9H+2
        sec
        rts
@p:     LDAL G9H                ; PSRC = Anfang
        sta PSRC
        LDAL G9H+2
        sta PSRC+2
        ldy #2
        lda [PSRC],y
        tax
        lda [PSRC]
        sta PSRC
        stx PSRC+2
        clc
        rts
; Zeichen A an den Puffer (Laenge G9L)
g9_put: and #$00FF
        pha
        LDAL G9L
        cmp #G9SZ
        bcs @x
        jsr g9_buf
        LDAL G9L
        tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
        INCL G9L
        rts
@x:     pla
        rts
; T5 als Zeile anhaengen
g9_t5:  LDAL T5
        and #$00FF
        STAL G9I
        ldx #0
@l:     txa
        CMPL G9I
        bcs @e
        phx
        LDALX T5+1
        and #$00FF
        cmp #$80                ; Umlaute fuer die Textdatei umschreiben
        bcc @a
        cmp #$87
        bcs @st
        sec
        sbc #$80
        asl
        tax
        LDALX g9_um
        pha
        jsr g9_put
        pla
        xba
        jsr g9_put
        bra @n
@st:    lda #'*'
@a:     jsr g9_put
@n:     plx
        inx
        bra @l
@e:     lda #13
        jmp g9_put
g9_um:  .byte "aeoeueAeOeUess"
; Zeilen des Puffers zaehlen -> G9NL
g9_count:
        lda #0
        STAL G9NL
        jsr g9_buf
        ldy #0
@l:     tya
        CMPL G9L
        bcs @r
        lda [PSRC],y
        and #$00FF
        cmp #13
        bne @n
        INCL G9NL
@n:     iny
        bra @l
@r:     rts
; Zeilen ab G9TOP (G9VIS Stueck) ab SY zeichnen, Breite G9CW Zeichen
g9_show:
        jsr g9_buf
        ldy #0                  ; Anfang der Zeile G9TOP suchen
        LDAL G9TOP
        STAL G9I
@f:     LDAL G9I
        beq @s
@f2:    tya
        CMPL G9L
        bcc *+5
        jmp @r
        lda [PSRC],y
        iny
        and #$00FF
        cmp #13
        bne @f2
        DECL G9I
        bra @f
@s:     lda SX                  ; 2.1.87: jede Zeile am linken Rand
        STAL G9SX
        lda #0
        STAL G9J
@ln:    LDAL G9J
        CMPL G9VIS
        bcc *+5
        jmp @r
        jsr t5_clr
@c:     tya
        CMPL G9L
        bcs @d
        lda [PSRC],y
        iny
        and #$00FF
        cmp #13
        beq @d
        pha
        LDAL T5
        and #$00FF
        CMPL G9CW
        pla
        bcs @c
        jsr t5_ch
        bra @c
@d:     phy
        lda #BLACK
        LDAL CMCOL              ; 2.1.90: Vergleich: "-" rot, "+" gruen
        beq @bk
        LDAL T5+1
        and #$00FF
        cmp #'-'
        bne @pl
        lda #7
        bra @co
@pl:    cmp #'+'
        bne @bk
        lda #5
        bra @co
@bk:    lda #BLACK
@co:    CALL setcolor
        LDAL G9SX
        sta SX
        jsr t5_draw
        LDAL G9SX
        sta SX
        lda SY
        clc
        adc #9
        sta SY
        jsr g9_buf
        ply
        INCL G9J
        tya
        CMPL G9L
        bcs *+5
        jmp @ln
@r:     rts
; Puffer als Textdatei A (GS/OS-Pfad, diese Bank) schreiben. C=1 Fehler
g9_save:
        STAL G9PB+2
        jsr x5_bnk
        STAL G9PB+4
        lda #4                  ; Create TXT (Fehler egal: gibt es schon)
        STAL G9PB
        lda #$C3
        STAL G9PB+6
        lda #4
        STAL G9PB+8
        lda #0
        STAL G9PB+10
        STAL G9PB+12
        lda #$2001
        ldx #G9PB
        jsr x5_gsos
        lda #2                  ; Open
        STAL G9OP
        LDAL G9PB+2
        STAL G9OP+4
        LDAL G9PB+4
        STAL G9OP+6
        lda #$2010
        ldx #G9OP
        jsr x5_gsos
        bcs @r
        LDAL G9OP+2
        STAL G9WR+2
        STAL G9CL+2
        lda #3                  ; SetEOF 0
        STAL G9WR
        lda #0
        STAL G9WR+4
        STAL G9WR+6
        STAL G9WR+8
        lda #$2018
        ldx #G9WR
        jsr x5_gsos
        jsr g9_buf              ; Write
        lda #4
        STAL G9WR
        lda PSRC
        STAL G9WR+4
        lda PSRC+2
        STAL G9WR+6
        LDAL G9L
        STAL G9WR+8
        lda #0
        STAL G9WR+10
        lda #$2013
        ldx #G9WR
        jsr x5_gsos
        php
        lda #1
        STAL G9CL
        lda #$2014
        ldx #G9CL
        jsr x5_gsos
        plp
@r:     rts
x5_bnk: phk
        phk
        pla
        and #$00FF
        rts
; Datei A (GS/OS-Pfad, diese Bank) an den Puffer anhaengen (hoechstens bis
; G9SZ; zu lange Dateien: das Ende). C=1 nicht da
g9_load:
        STAL G9OP+4
        jsr x5_bnk
        STAL G9OP+6
        lda #2
        STAL G9OP
        lda #$2010
        ldx #G9OP
        jsr x5_gsos
        bcc *+3
        rts
        LDAL G9OP+2
        STAL G9WR+2
        STAL G9CL+2
        lda #2                  ; GetEOF
        STAL G9WR
        lda #$2019
        ldx #G9WR
        jsr x5_gsos
        LDAL G9WR+6             ; > 64 KB oder mehr als Platz: Ende lesen
        bne @end
        lda #G9SZ
        sec
        SBCL G9L
        STAL G9I                ; Platz
        LDAL G9WR+4
        CMPL G9I
        bcc @rd
@end:   LDAL G9WR+4             ; SetMark = EOF - Platz
        sec
        SBCL G9I
        STAL G9J
        LDAL G9WR+6
        sbc #0
        STAL G9WR+8
        LDAL G9J
        STAL G9WR+6
        lda #0
        STAL G9WR+4
        lda #3
        STAL G9WR
        lda #$2016
        ldx #G9WR
        jsr x5_gsos
@rd:    jsr g9_buf
        lda #4
        STAL G9WR
        LDAL G9OP+2
        STAL G9WR+2
        lda PSRC
        clc
        ADCL G9L
        STAL G9WR+4
        lda PSRC+2
        STAL G9WR+6
        lda #G9SZ
        sec
        SBCL G9L
        STAL G9WR+8
        lda #0
        STAL G9WR+10
        lda #$2012
        ldx #G9WR
        jsr x5_gsos
        LDAL G9WR+12            ; gelesen
        clc
        ADCL G9L
        STAL G9L
        lda #1
        STAL G9CL
        lda #$2014
        ldx #G9CL
        jsr x5_gsos
        jsr g9_buf              ; LF -> CR (Protokoll mit CR schon)
        ldy #0
@cr:    tya
        CMPL G9L
        bcs @x
        lda [PSRC],y
        and #$00FF
        cmp #10
        bne @n
        sep #$20
        lda #13
        sta [PSRC],y
        rep #$20
@n:     iny
        bra @cr
@x:     clc
        rts

G9H:    .res 4
G9L:    .res 2
G9I:    .res 2
G9J:    .res 2
G9SX:   .res 2
G9NL:   .res 2
G9TOP:  .res 2
G9VIS:  .res 2
G9CW:   .res 2
G9PB:   .res 16
G9OP:   .res 10
G9WR:   .res 16
G9CL:   .res 4
