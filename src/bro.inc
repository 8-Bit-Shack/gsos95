; ================================================================
; GS/OS95 Browser (Bank X6): Lauftext (<marquee>), Blinken (<blink>),
; Tabellen mit Rahmen (<table border>), Bilder neben dem Text
; (<img align=left|right>). Haken aus web.s und html.inc, DB = Hauptbank.
; Im Text: $13 Lauftext beginnt (Zeile ohne Umbruch), $03 endet.
; Blinken: Farbe $12 c mit Bit 5 (c | $20); jede halbe Sekunde wird der
; Inhalt in der anderen Phase gezeichnet (Weiss auf Weiss).
; Lauftext: die Zeile wird um MQX verschoben (CENX) und auf die
; Inhaltsflaeche beschnitten; alle 2 Ticks 3 Punkte nach links.
; Tabellen: lay_all merkt je Tabelle die erste und letzte Zeile; Linien
; an den Spaltengrenzen (aus TCW, wie col_w), oben an jeder Tabellenzeile
; ($04), unten nach der letzten.
; Bilder neben dem Text: lay_all macht keine Bildzeilen, sondern schiebt
; die folgenden Zeilen (FLX, links) bzw. kuerzt sie (WRAPW, rechts), bis
; das Bild zu Ende ist; ln_draw zeichnet dabei jeweils einen Streifen.
; ================================================================
JSA_B  = $F7F6                  ; Wert von border= bzw. align= (Laenge + 8)
BRFM   = 8                      ; Bilder neben dem Text je Seite

; ---------- neue Seite ----------
bro_page0:
        lda #0
        STAL BRON
        STAL BRTB
        STAL MQX
        STAL MQW
        ldx #6
@z:     STALX IMGFL
        dex
        dex
        bpl @z
        rts

; Seite kommt aus dem Speicher (Zurueck, Reiter): nichts davon gilt mehr
xf_bro_rst:
        stz JSON
        jsr js7_page0
        rtl

; ---------- Tag beginnt (xf_js_clr) ----------
bro_clr:
        lda #0
        STAL BRAL
        STAL BRBB
        phy
        ldy #JSA_B
        sep #$20
        sta [PSRC],y
        rep #$20
        ply
        rts

; ---------- Attribut (xf_js_atgt): border bei <table>, align bei <img> ----------
; C=1: Wert nach JSA_B (UTGT/UMAX gesetzt, Y bleibt)
bro_atgt:
        phy
        lda ANAME
        and #$00FF
        cmp #6
        bne @a
        lda ANAME+1             ; "border"
        cmp #$6F62
        bne @no
        lda ANAME+3
        cmp #$6472
        bne @no
        lda ANAME+5
        cmp #$7265
        bne @no
        ldx #br_tg_tab
        jsr js_istag
        bcc @no
        bra @set
@a:     cmp #5                  ; "align"
        bne @no
        lda ANAME+1
        cmp #$6C61
        bne @no
        lda ANAME+3
        cmp #$6769
        bne @no
        ldx #js_tg_img
        jsr js_istag
        bcc @no
@set:   lda #JSA_B
        sta UTGT
        lda #8
        sta UMAX
        ply
        sec
        rts
@no:    ply
        clc
        rts

; ---------- Tag fertig (xf_js_tagend, vor ho_*) ----------
bro_tag:
        ldx #br_tg_mq
        jsr js_istag
        bcc @b
        lda HCL
        bne @mc
        lda #1                  ; eigene Zeile, ohne Umbruch
        JSLF xf_w_block
        lda #$13
        JSLF xf_w_outb
        LDAL BRON
        ora #1
        STAL BRON
        lda #1                  ; Zurueck laedt solche Seiten neu
        sta JSUSE
        rts
@mc:    lda #$03
        JSLF xf_w_outb
        lda #1
        JSLF xf_w_block
        rts
@b:     ldx #br_tg_bl
        jsr js_istag
        bcc @t
        lda #1
        sta JSUSE
        LDAL BRON
        ora #2
        STAL BRON
        LDAL HCUR               ; Farbe (Bit 5 = blinken)
        and #$000F
        ldx HCL
        bne @bc
        ora #$20
@bc:    JSLF xf_w_col
        rts
@t:     lda HCL
        bne @r
        ldx #br_tg_tab
        jsr js_istag
        bcc @i
        LDAL BRBB               ; "border" ohne Wert
        bne @tb
        ldy #JSA_B
        lda [PSRC],y
        and #$00FF
        beq @r
        ldy #JSA_B+1            ; "0" = ohne Rahmen
        lda [PSRC],y
        and #$00FF
        cmp #'0'
        beq @r
@tb:    lda HTDEP               ; nur aeussere Tabellen (Nummer HTBL)
        bne @r
        lda HTBL
        cmp #16
        bcs @r
        tax
        lda #1
@sh:    dex
        bmi @so
        asl
        bra @sh
@so:    ORAL BRTB
        STAL BRTB
        lda #1
        sta JSUSE
@r:     rts
@i:     ldx #js_tg_img
        jsr js_istag
        bcc @r
        ldy #JSA_B
        lda [PSRC],y
        and #$00FF
        beq @r
        ldy #JSA_B+1
        lda [PSRC],y
        and #$00DF
        ldx #1
        cmp #'L'
        beq @al
        inx
        cmp #'R'
        bne @r
@al:    txa
        STAL BRAL
        lda #1
        sta JSUSE
        rts
br_tg_mq:  .byte 7,"marquee"
br_tg_bl:  .byte 5,"blink"
br_tg_tab: .byte 5,"table"

; Bild X eingetragen (aus xf_img_regh): Ausrichtung merken
bro_imgreg:
        cpx #8
        bcs @r
        LDAL BRAL
        sep #$20
        STALX IMGFL
        rep #$20
@r:     rts

; ---------- Blinken: Farbe A (Bit 5) -> A ----------
xf_bro_blink:
        and #$000F
        pha
        LDAL BRPH
        beq @on
        pla
        lda #WHITE
        rtl
@on:    pla
        rtl

; ---------- Umbruch (lay_all) ----------
xf_lay_beg:
        LDAL FWMOD              ; altes Kuerzen zuruecknehmen
        beq @s
        LDAL FWSAV
        sta WRAPW
@s:     lda WRAPW
        STAL FWSAV
        lda #0
        STAL FWMOD
        STAL FLTA
        STAL FLTN
        sta FLX
        stz LNOW
        ldx #30
        lda #$FFFF
@t:     STALX BRT1
        dex
        dex
        bpl @t
        rtl
xf_lay_end:
        LDAL FWMOD
        beq @r
        LDAL FWSAV
        sta WRAPW
        lda #0
        STAL FWMOD
@r:     stz FLX
        rtl
; neue Zeile NLINES-1 (lay_new, vor mg_w)
xf_lay_nl:
        lda TCUR                ; Tabellen: erste und letzte Zeile
        cmp #16
        bcs @f
        asl
        tax
        ldy LPOS                ; erste Zeile beginnt mit $04, $1D: vorbei
        lda [PSRC],y
        and #$00FF
        cmp #$1D
        beq @f
        tay
        LDALX BRT1
        cmp #$FFFF
        bne @u
        cpy #$04
        bne @f
        lda NLINES
        dec a
        STALX BRT1
@u:     lda NLINES
        dec a
        STALX BRT2
@f:     LDAL FLTA               ; Bild neben dem Text
        beq @r
        lda NLINES
        dec a
        sec
        SBCL FLTF
        CMPL FLTC
        bcc @in
        lda #0                  ; Bild zu Ende
        STAL FLTA
        sta FLX
        LDAL FWMOD
        beq @r
        LDAL FWSAV
        sta WRAPW
        lda #0
        STAL FWMOD
@r:     rtl
@in:    jsr flt_apply
        rtl
; laufendes Bild auf die neue Zeile anwenden
flt_apply:
        LDAL FLTS
        cmp #1
        bne @rt
        LDAL FLTW
        sta FLX
        rts
@rt:    stz FLX
        LDAL FWSAV
        sec
        SBCL FLTW
        sta WRAPW
        lda #1
        STAL FWMOD
        rts
; Bild IMLK (img_lay): align=left/right? C=1 neben den Text gelegt
xf_flt_beg:
        LDAL FLTA
        beq *+5
        jmp @no
        LDAL FLTN
        cmp #BRFM
        bcc *+5
        jmp @no
        lda IMLK
        cmp #8
        bcc *+5
        jmp @no
        tax
        LDALX IMGFL
        and #$00FF
        bne *+5
        jmp @no
        STAL FLTS
        lda IMLK
        asl
        tax
        lda IMGW,x
        clc
        adc #6
        STAL FLTW
        asl                     ; nicht breiter als die halbe Zeile
        CMPL FWSAV
        bcs @no
        lda IMGH,x
        clc
        adc #LH-1
        ldx #LH
        CALL gdiv
        STAL FLTC
        lda NLINES              ; erste Zeile: diese (noch leer) oder die naechste
        ldx LCH
        bne @nx
        dec a
@nx:    STAL FLTF
        LDAL FLTN               ; Eintrag: Zeile, Zeilen, Bild, Seite
        asl
        asl
        asl
        tax
        LDAL FLTF
        STALX FLTT
        LDAL FLTC
        STALX FLTT+2
        lda IMLK
        STALX FLTT+4
        LDAL FLTS
        STALX FLTT+6
        LDAL FLTN
        inc a
        STAL FLTN
        lda #1
        STAL FLTA
        lda LCH                 ; Zeile noch leer: gleich anwenden
        bne @y
        jsr flt_apply
        lda LMG
        jsr mg_w6
        sta WLX
@y:     sec
        rtl
@no:    clc
        rtl
; Rand A -> Breite (wie mg_w in web.s, mit FLX)
mg_w6:  sta HT
        asl
        clc
        adc HT
        asl
        clc
        adc FLX
        rts

; ---------- Zeichnen einer Zeile (ln_draw nach ln_get) ----------
xf_ln_pre:
        lda LPOS
        STAL BRLP
        lda LMG
        STAL BRMG
        lda #0
        STAL BRLA
        jsr flt_find            ; Bild neben dieser Zeile?
        bcc @mq
        LDALX FLTT+6
        STAL J7A                ; Seite
        LDALX FLTT+4
        STAL J7B                ; Bild
        lda DLN
        sec
        SBCLX FLTT
        STAL J7C                ; Streifen
        lda LLK
        pha
        lda LMG
        pha
        LDAL J7B
        sta LLK
        LDAL J7C
        sta LMG
        stz IMGX
        LDAL J7A
        cmp #1
        beq @l
        LDAL J7B                ; rechts: an den rechten Rand
        asl
        tax
        lda WRAPW
        sec
        sbc IMGW,x
        sta IMGX
@l:     JSLF xf_w_imgline
        stz IMGX
        pla
        sta LMG
        pla
        sta LLK
        LDAL J7A
        cmp #1
        bne @mq
        LDAL J7B                ; links: Text daneben
        asl
        tax
        lda IMGW,x
        clc
        adc #6
        clc
        adc CENX
        sta CENX
@mq:    ldy LPOS                ; Lauftext?
        lda [PSRC],y
        and #$00FF
        cmp #$13
        bne @r
        lda CENX
        clc
        ADCL MQX
        sta CENX
        lda #1
        STAL BRLA
        lda KL
        STAL BRKL
        lda KR
        STAL BRKR
        lda #WX+8
        clc
        adc DXO
        cmp KL
        bcc @k1
        sta KL
@k1:    clc
        adc WRAPW
        cmp KR
        bcs @k2
        sta KR
@k2:    lda #WX+8
        clc
        adc CENX
        STAL MQS
@r:     rtl
; Zeile DLN neben einem Bild? C=1, X = Eintrag
flt_find:
        ldx #0
@l:     txa
        lsr
        lsr
        lsr
        CMPL FLTN
        bcs @no
        lda DLN
        sec
        SBCLX FLTT
        bcc @n
        CMPLX FLTT+2
        bcc @y
@n:     txa
        clc
        adc #8
        tax
        bra @l
@no:    clc
        rts
@y:     sec
        rts
; Ende der Zeile (ln_draw): Lauftext-Clip zurueck, Tabellenrahmen
xf_ln_post:
        LDAL BRLA
        beq @t
        lda WLX
        sec
        SBCL MQS
        STAL MQW
        LDAL BRKL
        sta KL
        LDAL BRKR
        sta KR
        lda #0
        STAL BRLA
@t:     LDAL BRTB
        bne *+5
        jmp @r
        ldx #0                  ; Tabelle dieser Zeile
@f:     LDALX BRT1
        cmp #$FFFF
        beq @fn
        cmp DLN
        beq @f2
        bcs @fn
@f2:    LDALX BRT2
        cmp DLN
        bcs @hit
@fn:    inx
        inx
        cpx #32
        bcc @f
        jmp @r
@hit:   txa                     ; Rahmen?
        lsr
        STAL J7A
        tax
        lda #1
@sh:    dex
        bmi @so
        asl
        bra @sh
@so:    ANDL BRTB
        bne *+5
        jmp @r
        LDAL J7A                ; Spalten: Breiten aus TCW (wie col_w)
        asl
        asl
        asl
        asl
        STAL J7B                ; TCW-Lage der Tabelle
        lda #0
        STAL J7C                ; Gesamtbreite
        ldx #0
@w:     txa
        clc
        ADCL J7B
        tay
        lda TCW,y
        beq @w2
        clc
        adc #TGAP
        clc
        ADCL J7C
        STAL J7C
@w2:    inx
        inx
        cpx #TMAXC*2
        bcc @w
        LDAL J7C
        bne *+5
        jmp @r
        LDAL BRMG               ; passt sie? (sonst Tabstopps: kein Rahmen)
        jsr mg_w6
        clc
        ADCL J7C
        cmp WRAPW
        beq *+7
        bcc *+5
        jmp @r
        LDAL BRMG               ; linker Rand
        jsr mg_w6
        clc
        adc #WX+8
        clc
        adc CENX
        STAL J7D
        lda #DKGRAY
        CALL setcolor
        lda DLY                 ; senkrechte Linien
        dec a
        sta RY
        lda #LH
        sta RH
        lda #1
        sta RW
        LDAL J7D
        sec
        sbc #4
        sta RX
        CALL fillrect
        LDAL J7D
        STAL J7I
        ldx #0
@v:     txa
        clc
        ADCL J7B
        tay
        lda TCW,y
        beq @v2
        clc
        adc #TGAP
        clc
        ADCL J7I
        STAL J7I
        sec
        sbc #TGAP/2+1
        sta RX
        phx
        CALL fillrect
        plx
@v2:    inx
        inx
        cpx #TMAXC*2
        bcc @v
        LDAL BRLP               ; Zeilenanfang einer Tabellenzeile: oben
        tay
@o:     cpy LEND
        bcs @ob
        lda [PSRC],y
        and #$00FF
        iny
        cmp #$04
        bne @o
        lda DLY
        dec a
        jsr br_hline
@ob:    LDAL J7A                ; letzte Zeile der Tabelle: unten
        asl
        tax
        LDALX BRT2
        cmp DLN
        bne @r
        lda DLY
        clc
        adc #LH-1
        jsr br_hline
@r:     rtl
; waagrechte Linie bei A (Tabelle J7D, Breite J7C)
br_hline:
        sta RY
        lda #1
        sta RH
        LDAL J7D
        sec
        sbc #4
        sta RX
        LDAL J7C
        sec
        sbc #TGAP/2-4
        sta RW
        CALL fillrect
        rts
; link_hit nach ln_get: Verschiebungen wie beim Zeichnen; Klick auf ein
; Bild neben dem Text -> Bildzeile (LFL Bit 2, LLK = Bild)
xf_ln_hit:
        jsr flt_find
        bcc @mq
        LDALX FLTT+4
        STAL J7B
        LDALX FLTT+6
        STAL J7A
        LDAL J7B
        asl
        tay
        LDAL J7A
        cmp #1
        bne @rt
        lda HITX                ; links: [WX+8, WX+8+W)
        sec
        sbc #WX+8
        bcc @lt
        cmp IMGW,y
        bcc @img
@lt:    lda IMGW,y
        clc
        adc #6
        clc
        adc CENX
        sta CENX
        bra @mq
@rt:    lda #WX+8               ; rechts: [WX+8+WRAPW-W, WX+8+WRAPW)
        clc
        adc WRAPW
        sec
        sbc IMGW,y
        cmp HITX
        beq @img
        bcs @mq
        lda #WX+8
        clc
        adc WRAPW
        cmp HITX
        bcc @mq
@img:   LDAL J7B
        sta LLK
        lda LFL
        ora #4
        sta LFL
        rtl
@mq:    ldy LPOS
        lda [PSRC],y
        and #$00FF
        cmp #$13
        bne @r
        lda CENX
        clc
        ADCL MQX
        sta CENX
@r:     rtl

; ---------- jedes Bild (xf_js_tick): Lauftext schieben, Blinken ----------
bro_tick:
        LDAL BRON
        bne *+3
        rts
        pha
        pha
        TOOL $2503              ; GetTick
        pla
        STAL BRNOW
        pla
        LDAL BRON
        and #1
        beq @bl
        LDAL BRNOW
        sec
        SBCL BRMT
        cmp #2
        bcc @bl
        LDAL BRNOW
        STAL BRMT
        LDAL MQX
        sec
        sbc #3
        STAL MQX
        clc
        ADCL MQW
        bpl @dr
        lda WRAPW
        STAL MQX
@dr:    jsr mq_redraw
@bl:    LDAL BRON
        and #2
        beq @r
        LDAL BRNOW
        sec
        SBCL BRBT
        cmp #30
        bcc @r
        LDAL BRNOW
        STAL BRBT
        LDAL BRPH
        eor #1
        STAL BRPH
        CALL redraw_cont
@r:     rts
; sichtbare Lauftext-Zeilen neu zeichnen
mq_redraw:
        JSLF xf_w_ptr0
        lda NWIN
        dec a
        CALL recaddr
        sta PB
        lda PAGE
        STAL J7I
        lda #0
        STAL J7D
@l:     LDAL J7D
        cmp NRV
        bcs @r
        LDAL J7I
        cmp NLINES
        bcs @r
        asl                     ; Zeilenanfang
        sta HT
        asl
        clc
        adc HT
        clc
        adc #WB_LIN
        tay
        lda [PSRC],y
        tay
        lda [PSRC],y
        and #$00FF
        cmp #$13
        bne @n
        ldy #R_X
        lda (PB),y
        clc
        adc #8
        sta KL
        clc
        adc WRAPW
        sta KR
        ldy #R_Y
        lda (PB),y
        clc
        adc #30
        sta KT
        LDAL J7D
        ldx #LH
        CALL gmul
        clc
        adc KT
        sta KT
        clc
        adc #LH
        sta KB
        CALL redraw_rect
@n:     LDAL J7I
        inc a
        STAL J7I
        LDAL J7D
        inc a
        STAL J7D
        bra @l
@r:     rts

; ---------- Variablen (Bank X6) ----------
BRON:   .res 2                  ; Seite hat Lauftext (Bit 0), Blinken (Bit 1)
BRAL:   .res 2                  ; align des laufenden <img> (1 links, 2 rechts)
BRBB:   .res 2                  ; "border" ohne Wert
BRTB:   .res 2                  ; Tabellen mit Rahmen (Bit je Nummer)
BRPH:   .res 2                  ; Blinkphase
BRNOW:  .res 2
BRMT:   .res 2
BRBT:   .res 2
BRLA:   .res 2                  ; Zeile ist Lauftext (Clip zurueck)
BRLP:   .res 2                  ; Anfang und Rand der Zeile (aus xf_ln_pre)
BRMG:   .res 2
BRKL:   .res 2
BRKR:   .res 2
MQX:    .res 2                  ; Lauftext: Versatz, Breite, Anfang
MQW:    .res 2
MQS:    .res 2
BRT1:   .res 32                 ; je Tabelle: erste Zeile ($FFFF keine)
BRT2:   .res 32                 ;  und letzte Zeile
IMGFL:  .res 8                  ; je Bild: align (1 links, 2 rechts)
FLTA:   .res 2                  ; Bild neben dem Text laeuft
FLTS:   .res 2                  ; Seite
FLTW:   .res 2                  ; Breite + Abstand
FLTF:   .res 2                  ; erste Zeile
FLTC:   .res 2                  ; Zeilen
FLTN:   .res 2                  ; Eintraege
FLTT:   .res BRFM*8             ; Zeile, Zeilen, Bild, Seite
FWSAV:  .res 2                  ; WRAPW ohne Bild
FWMOD:  .res 2                  ; 1: WRAPW gekuerzt
