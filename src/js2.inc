; ================================================================
; GS/OS95 JavaScript, Teil 2: Umwandeln, Rechnen, Vergleichen
; (DB = JS-Bank). Zweistellige Operationen: links in B, rechts in V,
; Ergebnis in V.
; ================================================================

; ---------- Wahrheitswert von V -> C ----------
js_truthy:
        lda VT
        cmp #T_BOOL
        beq @b
        cmp #T_NUM
        beq @n
        cmp #T_STR
        beq @s
        cmp #T_OBJ
        bcs @y                  ; Objekt, Funktion
@f:     clc
        rts
@b:     lda VL
        beq @f
@y:     sec
        rts
@n:     lda VH
        cmp #NANH
        bne @n1
        lda VL
        beq @f
@n1:    lda VL
        ora VH
        beq @f
        sec
        rts
@s:     ldx VL
        lda a:0,x
        beq @f
        sec
        rts

; ---------- V -> Zahl ----------
js_tonum:
        lda VT
        cmp #T_NUM
        beq @r
        cmp #T_STR
        beq @s
        cmp #T_BOOL
        beq @b
        cmp #T_NULL
        beq @z
        jmp js_nan
@b:     lda VL
        jmp js_num
@z:     lda #0
        jmp js_num
@s:     ldx #0
        lda VL
        jmp js_strnum
@r:     rts
js_nan: lda #T_NUM
        sta VT
        stz VL
        lda #NANH
        sta VH
        rts
; NaN? C=1
js_isnan:
        lda VT
        cmp #T_NUM
        bne @n
        lda VH
        cmp #NANH
        bne @n
        lda VL
        bne @n
        sec
        rts
@n:     clc
        rts

; Text an Lage A -> Zahl in V. X = 0 streng (Number), 1 parseInt, 2 parseFloat
js_strnum:
        sta JT0
        stx JT1
        tax
        lda a:0,x
        clc
        adc JT0
        adc #2
        sta JT2                 ; Ende
        txa
        clc
        adc #2
        tax
        stz JSGN
@sp:    cpx JT2                 ; Leerraum vorne
        bcs @emp
        lda a:0,x
        and #$00FF
        cmp #' '+1
        bcs @s1
        inx
        bra @sp
@emp:   lda JT1                 ; leer: Number -> 0, parse -> NaN
        beq *+5
        jmp @nan
        lda #0
        jmp js_num
@s1:    cmp #'-'
        bne @s2
        inc JSGN
        inx
        bra @d0
@s2:    cmp #'+'
        bne @d0
        inx
@d0:    stz JTNL
        stz JTNH
        stz JT3                 ; Ziffern gesehen
@d:     cpx JT2
        bcs @fr
        lda a:0,x
        and #$00FF
        cmp #'0'
        bcc @fr
        cmp #'9'+1
        bcs @fr
        and #$0F
        pha
        jsr js_mul10
        pla
        clc
        adc JTNL
        sta JTNL
        lda JTNH
        adc #0
        sta JTNH
        inc JT3
        inx
        bra @d
@fr:    jsr js_k1000
        lda JT1
        cmp #1                  ; parseInt: kein Komma
        beq @end
        cpx JT2
        bcs @end
        lda a:0,x
        and #$00FF
        cmp #'.'
        bne @end
        inx
        lda #100
        sta JT4
@f1:    cpx JT2
        bcs @end
        lda a:0,x
        and #$00FF
        cmp #'0'
        bcc @end
        cmp #'9'+1
        bcs @end
        and #$0F
        tay
        inc JT3
        lda #0
@f2:    cpy #0
        beq @f3
        clc
        adc JT4
        dey
        bra @f2
@f3:    clc
        adc JTNL
        sta JTNL
        lda JTNH
        adc #0
        sta JTNH
        lda JT4
        cmp #100
        bne @f4
        lda #10
        bra @f5
@f4:    cmp #10
        bne @f6
        lda #1
        bra @f5
@f6:    lda #0
@f5:    sta JT4
        inx
        bra @f1
@end:   lda JT3                 ; keine Ziffer: NaN
        beq @nan
        lda JT1                 ; streng: nur Leerraum dahinter
        bne @ok
@t:     cpx JT2
        bcs @ok
        lda a:0,x
        and #$00FF
        cmp #' '+1
        bcs @nan
        inx
        bra @t
@ok:    lda JTNL
        sta VL
        lda JTNH
        sta VH
        lda #T_NUM
        sta VT
        lda JSGN
        beq @r
        jsr js_negv
@r:     rts
@nan:   jmp js_nan

; V = -V (Zahl)
js_negv:
        lda VL
        eor #$FFFF
        clc
        adc #1
        sta VL
        lda VH
        eor #$FFFF
        adc #0
        sta VH
        rts
; B = -B
js_negb:
        lda JBL
        eor #$FFFF
        clc
        adc #1
        sta JBL
        lda JBH
        eor #$FFFF
        adc #0
        sta JBH
        rts

; ---------- V -> Text ----------
js_tostr:
        lda VT
        asl
        tax
        jmp (js_tstab,x)
js_tstab:
        .addr @und, js_numstr, @str, @bool, @null, @obj, @fun, @fun
@str:   rts
@und:   lda #js_t_und
        jmp js_x6str
@null:  lda #js_t_null
        jmp js_x6str
@bool:  lda VL
        beq @f
        lda #js_t_true
        jmp js_x6str
@f:     lda #js_t_false
        jmp js_x6str
@fun:   lda #js_t_fun
        jmp js_x6str
@obj:   lda VL
        cmp #HEAP
        bcc @o
        tax
        lda a:0,x
        cmp #HO_DATE
        bne @o1
        jmp js_datestr
@o1:    cmp #HO_ARR
        bne @o
        lda VL
        pha
        lda #','
        jsr js_chstr
        ldx VL
        pla
        sta VL
        txa
        jmp js_join
@o:     lda #js_t_obj
        jmp js_x6str

; Zahl V -> Text
js_numstr:
        jsr js_isnan
        bcc @g
        lda #js_t_nan
        jmp js_x6str
@g:     ldx #0                  ; Zeichen rueckwaerts in JSTR0 (16)
        stz JSGN
        lda VH
        bpl @p
        inc JSGN
        jsr js_negv
@p:     lda VL
        sta JM0
        lda VH
        sta JM1
        lda #1000               ; ganz / Rest
        jsr js_divs
        sta JT0                 ; Nachkomma 0..999
        ldy #16                 ; Schreibstelle (von hinten)
        lda JT0
        beq @int
        lda #3                  ; drei Stellen, Nullen hinten weg
        sta JT1
        stz JT2                 ; schon eine Ziffer geschrieben
        lda JT0
        sta JD0
@fr:    lda JD0                 ; letzte Ziffer
        jsr js_d10
        sta JT3                 ; Ziffer
        stx JD0                 ; Rest
        lda JT3
        bne @fw
        lda JT2
        beq @fn
@fw:    lda JT3
        ora #'0'
        dey
        sep #$20
        sta JSTR0,y
        rep #$20
        lda #1
        sta JT2
@fn:    dec JT1
        bne @fr
        lda #'.'
        dey
        sep #$20
        sta JSTR0,y
        rep #$20
@int:   lda JM0                 ; ganzer Teil
        ora JM1
        bne @i
        lda #'0'
        dey
        sep #$20
        sta JSTR0,y
        rep #$20
        bra @sg
@i:     lda JM0
        ora JM1
        beq @sg
        lda #10
        phy
        jsr js_divs
        ply
        ora #'0'
        dey
        sep #$20
        sta JSTR0,y
        rep #$20
        bra @i
@sg:    lda JSGN
        beq @cp
        lda #'-'
        dey
        sep #$20
        sta JSTR0,y
        rep #$20
@cp:    sty JT4                 ; JSTR0+Y..16 -> Heap
        lda #16
        sec
        sbc JT4
        sta JT5
        jsr js_snew
        sta JT6
        ldy JT4
        ldx JT6
@c:     cpy #16
        bcs @e
        lda JSTR0,y
        sep #$20
        sta a:2,x
        rep #$20
        inx
        iny
        bra @c
@e:     lda JT6
        jmp js_sval
; A (0..999) / 10 -> A = Rest (Ziffer), X = Quotient
js_d10: ldx #0
@l:     cmp #10
        bcc @r
        sbc #10
        inx
        bra @l
@r:     rts

; JM0/JM1 (32 Bit, ohne Vorzeichen) / A (16 Bit) -> JM0/JM1, Rest A
js_divs:
        sta JD0
        stz JD1                 ; Rest
        ldx #32
@l:     asl JM0
        rol JM1
        rol JD1
        lda JD1
        cmp JD0
        bcc @n
        sbc JD0
        sta JD1
        inc JM0
@n:     dex
        bne @l
        lda JD1
        rts

; ---------- Rechnen ----------
; beide Zahlen? (B, V umwandeln) C=1: NaN dabei -> V = NaN
js_2num:
        jsr js_tonum
        jsr js_isnan
        bcs @nan
        lda VT                  ; B umwandeln (ueber V)
        pha
        lda VL
        pha
        lda VH
        pha
        lda JBT
        sta VT
        lda JBL
        sta VL
        lda JBH
        sta VH
        jsr js_tonum
        jsr js_isnan
        lda VL
        sta JBL
        lda VH
        sta JBH
        pla
        sta VH
        pla
        sta VL
        pla
        sta VT
        bcs @nan
        clc
        rts
@nan:   jsr js_nan
        sec
        rts

js_op_add:
        lda JBT
        cmp #T_STR
        beq js_concat
        lda VT
        cmp #T_STR
        beq js_concat
        cmp #T_OBJ              ; Felder/Objekte werden Text
        bcs js_concat
        lda JBT
        cmp #T_OBJ
        bcs js_concat
        jsr js_2num
        bcs @r
        lda JBL
        clc
        adc VL
        sta VL
        lda JBH
        adc VH
        sta VH
@r:     rts
; Text B + Text V
js_concat:
        jsr js_tostr            ; rechts
        lda VL
        pha
        lda JBT                  ; links
        sta VT
        lda JBL
        sta VL
        lda JBH
        sta VH
        jsr js_tostr
        pla
        sta JT1                 ; rechts (Lage)
        lda VL
        sta JT0                 ; links
        tax
        lda a:0,x
        sta JT2
        ldx JT1
        clc
        adc a:0,x
        jsr js_snew
        sta JT3
        lda JT0                 ; links kopieren
        ldx JT3
        ldy #0
        jsr js_scopy
        lda JT1                 ; rechts dahinter
        ldx JT3
        ldy JT2
        jsr js_scopy
        lda JT3
        jmp js_sval
; Text an Lage A in Text an X ab Stelle Y kopieren
js_scopy:
        sta JT4
        stx JT5
        sty JT6
        tax
        lda a:0,x
        sta JT7
        ldy #0
@l:     cpy JT7
        bcs @e
        tya
        clc
        adc JT4
        tax
        lda a:2,x
        pha
        tya
        clc
        adc JT6
        clc
        adc JT5
        tax
        pla
        sep #$20
        sta a:2,x
        rep #$20
        iny
        bra @l
@e:     rts

js_op_sub:
        jsr js_2num
        bcs @r
        lda JBL
        sec
        sbc VL
        sta VL
        lda JBH
        sbc VH
        sta VH
@r:     rts

; Vorzeichen holen: B, V positiv machen, JSGN = Vorzeichen des Ergebnisses
js_abs2:
        stz JSGN
        lda JBH
        bpl @b
        jsr js_negb
        inc JSGN
@b:     lda VH
        bpl @v
        jsr js_negv
        lda JSGN
        eor #1
        sta JSGN
@v:     rts

js_op_mul:
        jsr js_2num
        bcs @r
        jsr js_abs2
        jsr js_mul32            ; JM0..JM3 = B * V
        lda #1000               ; / 1000 (64 Bit)
        jsr js_div64s
        lda JM0
        sta VL
        lda JM1
        sta VH
        lda JSGN
        beq @r
        jsr js_negv
@r:     rts

; JM0..JM3 = JBL/JBH * VL/VH (ohne Vorzeichen)
js_mul32:
        stz JM0
        stz JM1
        stz JM2
        stz JM3
        lda JBL
        sta JT0
        lda JBH
        sta JT1
        stz JT2
        stz JT3
        lda VL
        sta JT4
        lda VH
        sta JT5
        ldx #32
@l:     lsr JT5
        ror JT4
        bcc @n
        lda JM0
        clc
        adc JT0
        sta JM0
        lda JM1
        adc JT1
        sta JM1
        lda JM2
        adc JT2
        sta JM2
        lda JM3
        adc JT3
        sta JM3
@n:     asl JT0
        rol JT1
        rol JT2
        rol JT3
        dex
        bne @l
        rts
; JM0..JM3 / A (16 Bit) -> JM0..JM3
js_div64s:
        sta JD0
        stz JD1
        ldx #64
@l:     asl JM0
        rol JM1
        rol JM2
        rol JM3
        rol JD1
        lda JD1
        cmp JD0
        bcc @n
        sbc JD0
        sta JD1
        inc JM0
@n:     dex
        bne @l
        rts

js_op_div:
        jsr js_2num
        bcs @r
        lda VL
        ora VH
        bne @g
        jmp js_nan              ; (Unendlich gibt es hier nicht)
@g:     jsr js_abs2
        lda VL                  ; Teiler merken
        sta JD0
        lda VH
        sta JD1
        lda #1000               ; B * 1000 (64 Bit)
        sta VL
        stz VH
        jsr js_mul32
        jsr js_div6432          ; / JD0/JD1
        lda JM0
        sta VL
        lda JM1
        sta VH
        lda JSGN
        beq @r
        jsr js_negv
@r:     rts
; JM0..JM3 / JD0/JD1 (32 Bit) -> JM0/JM1, Rest JT6/JT7
js_div6432:
        stz JT6
        stz JT7
        ldx #64
@l:     asl JM0
        rol JM1
        rol JM2
        rol JM3
        rol JT6
        rol JT7
        lda JT6
        sec
        sbc JD0
        tay
        lda JT7
        sbc JD1
        bcc @n
        sta JT7
        sty JT6
        inc JM0
@n:     dex
        bne @l
        rts

js_op_mod:
        jsr js_2num
        bcs @r
        lda VL
        ora VH
        bne @g
        jmp js_nan
@g:     lda JBH                  ; Vorzeichen wie der linke Wert
        and #$8000
        pha
        jsr js_abs2
        lda VL
        sta JD0
        lda VH
        sta JD1
        lda JBL
        sta JM0
        lda JBH
        sta JM1
        stz JM2
        stz JM3
        jsr js_div6432
        lda JT6
        sta VL
        lda JT7
        sta VH
        pla
        beq @r
        jsr js_negv
@r:     rts

; ---------- Vergleiche ----------
; B ? V -> A: 0 gleich, 1 B groesser, $FFFF B kleiner, 2 unvergleichbar
js_cmp: lda JBT
        cmp #T_STR
        bne @n
        lda VT
        cmp #T_STR
        bne @n
        jmp js_scmp
@n:     jsr js_2num
        bcc @g
        lda #2
        rts
@g:     lda JBH                  ; verschiedene Vorzeichen?
        eor VH
        bmi @sd
        lda JBH
        cmp VH
        bne @u
        lda JBL
        cmp VL
        beq @eq
@u:     bcc @lt
@gt:    lda #1
        rts
@sd:    lda JBH
        bmi @lt
        bra @gt
@lt:    lda #$FFFF
        rts
@eq:    lda #0
        rts
; Texte B, V vergleichen
js_scmp:
        ldx JBL
        lda a:0,x
        sta JT0
        ldx VL
        lda a:0,x
        sta JT1
        ldy #0
@l:     cpy JT0
        bcs @be
        cpy JT1
        bcs @gt
        tya
        clc
        adc JBL
        tax
        lda a:2,x
        and #$00FF
        sta JT2
        tya
        clc
        adc VL
        tax
        lda a:2,x
        and #$00FF
        cmp JT2
        beq @nx
        bcc @gt                 ; V-Zeichen kleiner -> B groesser
        lda #$FFFF
        rts
@nx:    iny
        bra @l
@be:    cpy JT1
        bcs @eq
        lda #$FFFF
        rts
@gt:    lda #1
        rts
@eq:    lda #0
        rts

; Gleichheit B == V. X = 1 streng. -> C=1 gleich
js_equal:
        stx JT7
        lda JBT
        cmp VT
        beq @same
        lda JT7
        bne @no
        lda JBT                  ; null == undefined
        cmp #T_NULL
        beq @nu
        cmp #T_UND
        bne @mix
@nu:    lda VT
        cmp #T_NULL
        beq @yes
        cmp #T_UND
        beq @yes
        bra @no
@mix:   lda VT                  ; Zahl/Text/Wahrheitswert: als Zahl
        cmp #T_OBJ
        bcs @no
        lda JBT
        cmp #T_OBJ
        bcs @no
        jsr js_cmp
        cmp #0
        beq @yes
        bra @no
@same:  lda JBT
        cmp #T_STR
        bne @s1
        jsr js_scmp
        cmp #0
        beq @yes
        bra @no
@s1:    cmp #T_NUM
        bne @s2
        jsr js_isnan            ; NaN ist nie gleich
        bcs @no
@s2:    lda JBL
        cmp VL
        bne @no
        lda JBH
        cmp VH
        bne @no
@yes:   sec
        rts
@no:    clc
        rts
