; ================================================================
; GS/OS95 JavaScript, Teil 5: eingebaute Funktionen, berechnete
; Eigenschaften, Formulare (DB = JS-Bank, Seitenbank ueber [PDST])
; ================================================================
JAB    = $02C0                  ; Anfang der Argumente
JNFLD  = $02C2                  ; Felder auf der Seite
JFNAME = $02C4                  ; Namen der Formulare (4 Heap-Texte)
JFSUB  = $02CC                  ; onsubmit je Formular (Lage, Ende: 4 x 2 Woerter)
JFCLK  = $02DC                  ; onclick je Feld (14 x Lage, Ende)
JONL   = $0314                  ; body onload (Lage, Ende)
JSRCH  = $0318                  ; Suche: Lage
JSRCN  = $031A
JSPLS  = $031C                  ; split/replace: Trenner, Anfang, Ende
JSPLP  = $031E
JSPLE  = $0320
JFXD   = $0322                  ; toFixed: Stellen, Rest
JFXR   = $0324
SQR    = $0326                  ; sqrt: Ergebnis, Bit
SQRH   = $0328
SQB    = $032A
SQBH   = $032C
JA0    = $032E                  ; Argumente als Zahl
JA1    = $0330
JWRI   = $0354                  ; write: Argument

; ---------- eingebaute Funktion A aufrufen ----------
js_native:
        pha
        lda JT0
        sta JAB
        pla
        cmp #N_CLRTO+1
        bcc @g
        jmp js_und
@g:     asl
        tax
        jmp (js_nattab,x)
js_nattab:
        .addr js_und, js_n_alert, js_n_conf, js_n_prompt, js_n_pint, js_n_pflt, js_n_isnan, js_n_string
        .addr js_n_number, js_n_esc, js_n_unesc, js_n_timeo, js_n_datef, js_n_arrayf, js_n_open, js_und
        .addr js_n_bool, js_n_obj, js_und, js_und, js_n_write, js_n_wln, js_und, js_und
        .addr js_n_false, js_und, js_und, js_und, js_und, js_und, js_n_rnd, js_n_floor
        .addr js_n_ceil, js_n_round, js_n_abs, js_n_min, js_n_max, js_n_sqrt, js_n_pow, js_und
        .addr js_n_back, js_n_go, js_und, js_n_reload, js_n_repl, js_und, js_und, js_und
        .addr js_und, js_und, js_n_charat, js_n_idxof, js_n_lidx, js_n_substring, js_n_substr, js_n_upper
        .addr js_n_lower, js_n_split, js_n_ccode, js_n_concat, js_n_replace, js_n_tostr, js_n_trim, js_n_fixed
        .addr js_n_join, js_n_push, js_n_pop, js_n_rev, js_n_atostr, js_und, js_n_gfy, js_n_gy
        .addr js_n_gmon, js_n_gdate, js_n_gday, js_n_ghour, js_n_gmin, js_n_gsec, js_n_dstr, js_n_ddstr
        .addr js_n_dtstr, js_n_gtime, js_n_zero, js_n_submit, js_und, js_n_setiv, js_n_clrto

; js_arg/js_this mit JAB
js_n_alert:
        lda #0
        jsr js_argstr
        lda VL
        ldx #0
        jsr js_dialog
        jmp js_und
js_n_conf:
        lda #0
        jsr js_argstr
        lda VL
        ldx #1
        jsr js_dialog
        jmp js_bool
js_n_prompt:
        lda #0
        jsr js_argstr
        lda VL
        ldx #1
        jsr js_dialog
        cmp #0
        bne @ok
        lda #T_NULL
        sta VT
        rts
@ok:    lda JARGN
        cmp #2
        bcs @d
        lda #0
        jsr js_snew
        jmp js_sval
@d:     lda #1
        jmp js_argstr
js_n_pint:
        lda #0
        jsr js_arg
        lda VT
        cmp #T_NUM
        bne @s
        jsr js_isnan
        bcs @r
        lda VH                  ; Zahl: Nachkomma weg (zur Null hin)
        php
        bpl @p
        jsr js_negv
@p:     lda VL
        sta JM0
        lda VH
        sta JM1
        lda #1000
        jsr js_divs
        lda JM0
        sta JTNL
        lda JM1
        sta JTNH
        jsr js_k1000
        lda JTNL
        sta VL
        lda JTNH
        sta VH
        plp
        bpl @r
        jmp js_negv
@s:     jsr js_tostr
        lda VL
        ldx #1
        jmp js_strnum
@r:     rts
js_n_pflt:
        lda #0
        jsr js_argstr
        lda VL
        ldx #2
        jmp js_strnum
js_n_isnan:
        lda #0
        jsr js_arg
        jsr js_tonum
        jsr js_isnan
        lda #0
        rol
        jmp js_bool
js_n_string:
        lda JARGN
        bne @a
        lda #0
        jsr js_snew
        jmp js_sval
@a:     lda #0
        jmp js_argstr
js_n_number:
        lda JARGN
        bne @a
        lda #0
        jmp js_num
@a:     lda #0
        jsr js_arg
        jmp js_tonum
js_n_bool:
        lda #0
        jsr js_arg
        jsr js_truthy
        lda #0
        rol
        jmp js_bool
js_n_obj:
        lda #T_OBJ
        sta VT
        lda #JO_DUMMY
        sta VL
        stz VH
        rts
js_n_false:
        lda #0
        jmp js_bool
js_n_zero:
        lda #0
        jmp js_num
js_n_datef:
        jsr js_newdate
        ldx #0
        jmp js_datestr
js_n_arrayf:
        jmp js_ctor_arr         ; wie new Array(...)
js_n_open:
        lda #0
        jsr js_argstr
        jsr js_navv
        jmp js_n_obj
js_n_back:
        lda #2
        sta JNAV
        jmp js_und
js_n_go:
        lda #0
        jsr js_argint
        cmp #0
        beq js_n_reload
        bpl @r
        lda #2
        sta JNAV
@r:     jmp js_und
js_n_reload:
        lda #3
        sta JNAV
        jmp js_und
js_n_repl:
        lda #0
        jsr js_argstr
        jsr js_navv
        jmp js_und
js_n_submit:
        jsr js_this             ; form.submit(): Formular absenden
        lda VH
        sta JNAVS
        lda #4
        sta JNAV
        jmp js_und

; document.write / writeln: Texte in die Ausgabe
js_n_wln:
        lda #1
        bra js_wr
js_n_write:
        lda #0
js_wr:  pha
        stz JWRI
@a:     lda JWRI
        cmp JARGN
        bcs @e
        jsr js_argstr
        jsr js_out
        inc JWRI
        bra @a
@e:     pla
        beq @r
        lda #$0A
        jsr js_outc
@r:     jmp js_und
; Text V in die Ausgabe (nur waehrend die Seite laedt)
js_out: lda JLOAD
        beq @r
        ldx VL
        lda a:0,x
        sta JT2
        ldy #0
@l:     cpy JT2
        bcs @r
        tya
        clc
        adc VL
        tax
        lda a:2,x
        and #$00FF
        jsr js_outc
        iny
        bra @l
@r:     rts
js_outc:
        ldx OTOP
        cpx #JOUTE
        bcs @r
        sep #$20
        sta a:0,x
        rep #$20
        inx
        stx OTOP
@r:     rts

; ---------- Math ----------
js_n_rnd:
        lda JRND                ; xorshift 32
        sta JM0
        lda JRNDH
        sta JM1
        ldx #13
@s1:    asl JM0
        rol JM1
        dex
        bne @s1
        lda JM0
        eor JRND
        sta JRND
        lda JM1
        eor JRNDH
        sta JRNDH
        lda JRNDH               ; >> 17
        lsr
        eor JRND
        sta JRND
        lda JRND
        sta JM0
        lda JRNDH
        sta JM1
        ldx #5
@s3:    asl JM0
        rol JM1
        dex
        bne @s3
        lda JM0
        eor JRND
        sta JRND
        lda JM1
        eor JRNDH
        sta JRNDH
        lda JRND
        sta JM0
        lda JRNDH
        and #$7FFF
        sta JM1
        lda #1000
        jsr js_divs             ; Rest 0..999
        sta VL
        stz VH
        lda #T_NUM
        sta VT
        rts
; Zahl aus Argument 0 -> V, C=1 wenn NaN (dann V = NaN)
js_a0num:
        lda #0
        jsr js_arg
        jsr js_tonum
        jmp js_isnan
; |V| / 1000 -> JM0/JM1 ganz, A Rest; JSGN = negativ
js_split:
        stz JSGN
        lda VH
        bpl @p
        inc JSGN
        jsr js_negv
@p:     lda VL
        sta JM0
        lda VH
        sta JM1
        lda #1000
        jmp js_divs
; V = JM0/JM1 * 1000 (+ A), dann Vorzeichen JSGN
js_join1000:
        pha
        lda JM0
        sta JTNL
        lda JM1
        sta JTNH
        jsr js_k1000
        pla
        clc
        adc JTNL
        sta VL
        lda JTNH
        adc #0
        sta VH
        lda JSGN
        beq @r
        jmp js_negv
@r:     rts
js_n_floor:
        jsr js_a0num
        bcs @r
        jsr js_split
        cmp #0
        beq @z
        ldx JSGN                ; negativ mit Rest: eins weiter weg
        beq @z
        lda #1000
        jmp js_join1000
@z:     lda #0
        jmp js_join1000
@r:     rts
js_n_ceil:
        jsr js_a0num
        bcs @r
        jsr js_split
        cmp #0
        beq @z
        ldx JSGN
        bne @z
        lda #1000
        jmp js_join1000
@z:     lda #0
        jmp js_join1000
@r:     rts
js_n_round:
        jsr js_a0num
        bcs @r
        lda VL                  ; + 0,5, dann abrunden
        clc
        adc #500
        sta VL
        lda VH
        adc #0
        sta VH
        jsr js_split
        cmp #0
        beq @z
        ldx JSGN
        beq @z
        lda #1000
        jmp js_join1000
@z:     lda #0
        jmp js_join1000
@r:     rts
js_n_abs:
        jsr js_a0num
        bcs @r
        lda VH
        bpl @r
        jmp js_negv
@r:     rts
js_n_min:
        lda #$FFFF
        bra js_mm
js_n_max:
        lda #1
js_mm:  sta JT7                 ; gesuchtes Vergleichsergebnis
        lda JARGN
        bne @g
        jmp js_nan
@g:     lda #0
        sta JT6
        jsr js_arg
        jsr js_tonum
@l:     inc JT6
        lda JT6
        cmp JARGN
        bcs @r
        lda VT                  ; bisher -> B
        sta JBT
        lda VL
        sta JBL
        lda VH
        sta JBH
        lda JT6
        jsr js_arg
        jsr js_tonum
        jsr js_push
        jsr js_cmp              ; B ? V
        sta JT5
        jsr js_popv
        lda JT5
        cmp #2
        bne @c
        jmp js_nan
@c:     cmp JT7                 ; B schon besser: B behalten
        bne @l
        lda JBL
        sta VL
        lda JBH
        sta VH
        bra @l
@r:     rts
js_n_sqrt:
        jsr js_a0num
        bcc *+5
        jmp @r
        lda VH
        bpl @p
        jmp js_nan
@p:     lda VL                  ; Ziel: x*1000 (bis 2^41); Suche ueber 24 Bit
        sta JBL
        lda VH
        sta JBH
        lda #1000
        sta VL
        stz VH
        jsr js_mul32            ; JM0..JM3 = x * 1000
        lda JM0
        sta JD0
        lda JM1
        sta JD1
        lda JM2
        sta JT7
        stz SQR
        stz SQRH
        stz SQB                 ; Bit 2^23
        lda #$0080
        sta SQBH
@b:     lda SQR                 ; Versuch: r | bit
        ora SQB
        sta JBL
        sta VL
        lda SQRH
        ora SQBH
        sta JBH
        sta VH
        jsr js_mul32            ; r*r
        lda JM2                 ; r*r <= Ziel?
        cmp JT7
        bne @c
        lda JM1
        cmp JD1
        bne @c
        lda JM0
        cmp JD0
@c:     beq @set
        bcs @no
@set:   lda JBL
        sta SQR
        lda JBH
        sta SQRH
@no:    lsr SQBH
        ror SQB
        lda SQB
        ora SQBH
        bne @b
        lda SQR
        sta VL
        lda SQRH
        sta VH
        lda #T_NUM
        sta VT
@r:     rts
js_n_pow:
        lda #1
        jsr js_argint
        sta JT6                 ; Hochzahl (ganz)
        jsr js_a0num
        bcs @r
        jsr js_push             ; Basis
        lda #1
        jsr js_num
        lda JT6
        bmi @neg
@l:     lda JT6
        beq @e
        dec JT6
        jsr js_mulbase
        bra @l
@e:     jsr js_popb
        rts
@neg:   eor #$FFFF
        inc a
        sta JT6
@l2:    lda JT6
        beq @e2
        dec JT6
        jsr js_mulbase
        bra @l2
@e2:    jsr js_popb             ; 1 / Ergebnis
        lda VT
        sta JBT
        lda VL
        sta JBL
        lda VH
        sta JBH
        lda #1
        jsr js_num
        lda VL                  ; V <-> B
        pha
        lda VH
        pha
        lda JBL
        sta VL
        lda JBH
        sta VH
        pla
        sta JBH
        pla
        sta JBL
        lda #T_NUM
        sta JBT
        jmp js_op_div
@r:     rts
; V *= Basis (oben auf dem Wertestapel)
js_mulbase:
        lda VSP
        sec
        sbc #6
        tax
        lda a:0,x
        sta JBT
        lda a:2,x
        sta JBL
        lda a:4,x
        sta JBH
        lda JT6
        pha
        jsr js_op_mul
        pla
        sta JT6
        rts

; ---------- Texte ----------
; this als Text -> JT2 Lage, JT3 Laenge
js_thisstr:
        jsr js_this
        jsr js_tostr
        lda VL
        sta JT2
        tax
        lda a:0,x
        sta JT3
        rts
; Teiltext von JT2 [A, X) -> V
js_sub: sta JT4
        stx JT5
        txa
        sec
        sbc JT4
        bcs @g
        lda #0
@g:     jsr js_snew
        sta JT7
        ldy #0
@l:     tya
        clc
        adc JT4
        cmp JT5
        bcs @e
        clc
        adc JT2
        tax
        lda a:2,x
        pha
        tya
        clc
        adc JT7
        tax
        pla
        sep #$20
        sta a:2,x
        rep #$20
        iny
        bra @l
@e:     lda JT7
        jmp js_sval
; Index A auf 0..JT3 begrenzen (negativ: vom Ende)
js_clamp:
        cmp #0
        bpl @p
        clc
        adc JT3
        bpl @p
        lda #0
@p:     cmp JT3
        bcc @r
        lda JT3
@r:     rts
; erste zwei Argumente als ganze Zahlen (JA0, JA1), dann this als Text
js_args2:
        lda #0
        jsr js_argint
        sta JA0
        lda #1
        jsr js_argint
        sta JA1
        jmp js_thisstr
js_n_charat:
        jsr js_args2
        lda JA0
        bmi @e
        cmp JT3
        bcs @e
        tax
        inx
        jmp js_sub
@e:     lda #0
        tax
        jmp js_sub
js_n_ccode:
        jsr js_args2
        lda JA0
        bmi @n
        cmp JT3
        bcs @n
        clc
        adc JT2
        tax
        lda a:2,x
        and #$00FF
        jmp js_num
@n:     jmp js_nan
js_n_substring:
        jsr js_args2
        lda JA0
        jsr js_clamp
        sta JA0
        lda JT3
        ldx JARGN
        cpx #2
        bcc @b
        lda JA1
        jsr js_clamp
@b:     cmp JA0                 ; vertauscht?
        bcs @o
        ldx JA0
        jmp js_sub
@o:     tax
        lda JA0
        jmp js_sub
js_n_substr:
        jsr js_args2
        lda JA0
        jsr js_clamp
        sta JA0
        lda JT3
        sec
        sbc JA0
        ldx JARGN
        cpx #2
        bcc @b
        lda JA1
        bpl @b
        lda #0
@b:     clc
        adc JA0
        cmp JT3
        bcc @k
        lda JT3
@k:     tax
        lda JA0
        jmp js_sub
js_n_upper:
        lda #1
        bra js_case
js_n_lower:
        lda #0
js_case:
        pha
        jsr js_thisstr
        lda #0
        ldx JT3
        jsr js_sub              ; Kopie
        pla
        sta JT6
        ldx VL
        lda a:0,x
        tay
@l:     dey
        bmi @e
        tya
        clc
        adc VL
        tax
        lda a:2,x
        and #$00FF
        ldx JT6
        bne @up
        cmp #'A'
        bcc @l
        cmp #'Z'+1
        bcs @l
        ora #$20
        bra @st
@up:    cmp #'a'
        bcc @l
        cmp #'z'+1
        bcs @l
        and #$DF
@st:    pha
        tya
        clc
        adc VL
        tax
        pla
        sep #$20
        sta a:2,x
        rep #$20
        bra @l
@e:     rts
js_n_trim:
        jsr js_thisstr
        lda #0
@a:     cmp JT3
        bcs @x
        tax
        txa
        clc
        adc JT2
        tay
        lda a:2,y
        and #$00FF
        cmp #' '+1
        bcs @b0
        txa
        inc a
        bra @a
@x:     tax
        jmp js_sub
@b0:    txa
        pha
        lda JT3
@b:     dec a
        sta JT6
        clc
        adc JT2
        tay
        lda a:2,y
        and #$00FF
        cmp #' '+1
        bcs @be
        lda JT6
        bra @b
@be:    lda JT6
        inc a
        tax
        pla
        jmp js_sub
; Text-Suche: Nadel (Text an A) in this; X = Start; Y = 1 rueckwaerts -> A Index oder $FFFF
js_find:
        sta JSRCH
        stx JT6
        sty JT7
        ldx JSRCH
        lda a:0,x
        sta JSRCN
        lda JT3                 ; letzte moegliche Stelle
        sec
        sbc JSRCN
        bcc @no
        sta JT5
        lda JT7
        beq @f
        lda JT5                 ; rueckwaerts: ab Ende (oder Start)
        cmp JT6
        bcc @r1
        lda JT6
@r1:    sta JT6
@f:     lda JT6
        cmp JT5
        beq @t
        bcs @no
@t:     ldy #0                  ; vergleichen
@c:     cpy JSRCN
        bcs @hit
        tya
        clc
        adc JT6
        clc
        adc JT2
        tax
        lda a:2,x
        and #$00FF
        sta JT4
        tya
        clc
        adc JSRCH
        tax
        lda a:2,x
        and #$00FF
        cmp JT4
        bne @nx
        iny
        bra @c
@hit:   lda JT6
        rts
@nx:    lda JT7
        bne @bk
        inc JT6
        bra @f
@bk:    lda JT6
        beq @no
        dec JT6
        bra @t
@no:    lda #$FFFF
        rts
js_n_idxof:
        ldy #0
        bra js_idx
js_n_lidx:
        ldy #1
js_idx: phy                     ; Richtung
        lda #0
        jsr js_argstr
        lda VL
        pha                     ; Nadel
        ldx #0
        lda JARGN
        cmp #2
        bcc @s
        lda #1
        jsr js_argint
        tax
        bpl @s
        ldx #0
@s:     phx                     ; Start
        jsr js_thisstr
        plx
        pla
        ply
        cpy #1
        bne @g
        pha
        lda JARGN
        cmp #2
        pla
        bcs @g
        ldx #$7FFF              ; rueckwaerts ohne Start: vom Ende
@g:     jsr js_find
        cmp #$FFFF
        beq @m
        jmp js_num
@m:     lda #1
        jsr js_num
        jmp js_negv
js_n_concat:
        jsr js_this
        jsr js_tostr
        stz JT6
@l:     lda JT6
        cmp JARGN
        bcs @e
        jsr js_push
        lda JT6
        pha
        jsr js_argstr
        jsr js_popb
        jsr js_concat
        pla
        inc a
        sta JT6
        bra @l
@e:     rts
js_n_replace:
        lda #1
        jsr js_argstr
        lda VL
        pha                     ; Ersatz
        lda #0
        jsr js_argstr           ; Muster (nur Text)
        lda VL
        pha
        jsr js_thisstr
        pla
        sta JSPLS
        ldx #0
        ldy #0
        jsr js_find
        cmp #$FFFF
        bne @f
        pla                     ; nicht gefunden: unveraendert
        jmp js_n_tostr
@f:     sta JSPLP
        ldx JSPLS
        clc
        adc a:0,x
        sta JSPLE
        lda #0                  ; Anfang
        ldx JSPLP
        jsr js_sub
        jsr js_push
        pla                     ; + Ersatz
        jsr js_sval
        jsr js_popb
        jsr js_concat
        jsr js_push
        jsr js_thisstr          ; + Rest
        lda JSPLE
        ldx JT3
        jsr js_sub
        jsr js_popb
        jmp js_concat
js_n_tostr:
        jsr js_this
        jmp js_tostr
js_n_split:
        lda #0
        jsr js_argstr
        lda VL
        sta JSPLS               ; Trenner
        lda #64
        jsr js_newarr
        jsr js_push
        stz JSPLP               ; Anfang des Stuecks
        jsr js_thisstr
        ldx JSPLS
        lda a:0,x
        beq js_spch             ; leerer Trenner: einzelne Zeichen
@g:     lda JSPLS
        ldx JSPLP
        ldy #0
        jsr js_find
        cmp #$FFFF
        bne @p
        lda JT3                 ; Rest
@p:     sta JSPLE
        lda JSPLP
        ldx JSPLE
        jsr js_sub
        jsr js_arrpush
        lda JSPLE
        cmp JT3
        bcs @e
        ldx JSPLS
        clc
        adc a:0,x
        sta JSPLP
        bra @g
@e:     jmp js_popv
js_spch:
@l:     lda JSPLP
        cmp JT3
        bcs @e
        tax
        inx
        jsr js_sub
        jsr js_arrpush
        inc JSPLP
        bra @l
@e:     jmp js_popv
js_n_fixed:
        lda #0
        jsr js_argint           ; Stellen 0..3
        cmp #4
        bcc @k
        lda #3
@k:     sta JFXD
        jsr js_this
        jsr js_tonum
        jsr js_isnan
        bcc @g
        jmp js_numstr
@g:     ldx JFXD                ; runden: +/- 500, 50, 5, 0
        txa
        asl
        tax
        LDALX js_rnd5
        sta JT5
        lda VH
        bmi @n
        lda VL
        clc
        adc JT5
        sta VL
        lda VH
        adc #0
        sta VH
        bra @c
@n:     lda VL
        sec
        sbc JT5
        sta VL
        lda VH
        sbc #0
        sta VH
@c:     jsr js_split            ; ganz + Rest
        sta JFXR
        lda JM0
        sta JTNL
        lda JM1
        sta JTNH
        jsr js_k1000
        lda JTNL
        sta VL
        lda JTNH
        sta VH
        lda #T_NUM
        sta VT
        lda JSGN
        beq @p
        jsr js_negv
@p:     jsr js_numstr
        lda JFXD
        beq @r
        jsr js_push
        lda #'.'
        jsr js_chstr
        jsr js_popb
        jsr js_concat
@d:     lda JFXD                ; Ziffern des Rests
        beq @r
        dec JFXD
        jsr js_push
        lda JFXR
        jsr js_d100             ; erste Ziffer, Rest *10
        ora #'0'
        jsr js_chstr
        jsr js_popb
        jsr js_concat
        bra @d
@r:     rts
js_rnd5: .word 500, 50, 5, 0
; A (0..999): A = erste Ziffer (Hunderter), JFXR = Rest * 10
js_d100:
        ldx #0
@l:     cmp #100
        bcc @e
        sbc #100
        inx
        bra @l
@e:     sta JFXR
        asl
        asl
        clc
        adc JFXR
        asl
        sta JFXR
        txa
        rts

; ---------- Felder (Array) ----------
js_athis:
        jsr js_this
        lda VL
        sta JT5
        rts
js_n_join:
        jsr js_athis
        lda JARGN
        bne @s
        lda #','
        jsr js_chstr
        bra @j
@s:     lda #0
        jsr js_argstr
@j:     lda VL
        pha
        jsr js_this
        pla
        jmp js_join
js_n_atostr:
        jsr js_athis
        lda #','
        jsr js_chstr
        lda VL
        pha
        jsr js_this
        pla
        jmp js_join
js_n_push:
        jsr js_this
        jsr js_push
        stz JT6
@l:     lda JT6
        cmp JARGN
        bcs @e
        jsr js_arg
        jsr js_arrpush
        inc JT6
        bra @l
@e:     jsr js_popv
        ldx VL
        lda a:2,x
        jmp js_num
js_n_pop:
        jsr js_athis
        ldx JT5
        lda a:2,x
        bne @g
        jmp js_und
@g:     dec a
        sta a:2,x
        jsr js_aelem
        jmp js_vget6
js_n_rev:
        jsr js_athis
        ldx JT5
        lda a:2,x
        sta JT6                 ; hinten (exklusiv)
        stz JT7                 ; vorne
@l:     lda JT6
        dec a
        cmp JT7
        bcc @e
        beq @e
        sta JT6
        ldx JT5                 ; tauschen (je 3 Woerter)
        lda JT7
        jsr js_aelem
        stx JT3
        ldx JT5
        lda JT6
        jsr js_aelem
        stx JT4
        ldy #3
@w:     ldx JT3
        lda a:0,x
        pha
        ldx JT4
        lda a:0,x
        ldx JT3
        sta a:0,x
        pla
        ldx JT4
        sta a:0,x
        inc JT3
        inc JT3
        inc JT4
        inc JT4
        dey
        bne @w
        inc JT7
        bra @l
@e:     jmp js_this

; ---------- Datum ----------
; Feld A des Datums (this) -> Zahl
js_dget:
        pha
        jsr js_this
        pla
        clc
        adc VL
        tax
        lda a:0,x
        jmp js_num
js_n_gfy:
        lda #2
        bra js_dget
js_n_gy:
        lda #2
        jsr js_dget
        lda VL                  ; - 1900 (wie Netscape: 126 fuer 2026)
        sec
        sbc #$FDE0
        sta VL
        lda VH
        sbc #$001C
        sta VH
        rts
js_n_gmon:
        lda #4
        bra js_dget
js_n_gdate:
        lda #6
        bra js_dget
js_n_ghour:
        lda #8
        bra js_dget
js_n_gmin:
        lda #10
        bra js_dget
js_n_gsec:
        lda #12
        bra js_dget
js_n_gday:
        lda #14
        bra js_dget
js_n_gtime:
        jsr js_this             ; Sekunden des Tages
        ldx VL
        lda a:8,x
        sta JT6
        lda a:10,x
        sta JT7
        lda a:12,x
        pha
        lda JT6                 ; h*3600 + m*60 + s
        sta JBL
        stz JBH
        lda #3600
        sta VL
        stz VH
        jsr js_mul32
        lda JT7
        asl
        asl
        sta JT5
        asl
        asl
        asl
        asl
        sec
        sbc JT5                 ; *60
        clc
        adc JM0
        sta JM0
        lda JM1
        adc #0
        sta JM1
        pla
        clc
        adc JM0
        sta VL
        lda JM1
        adc #0
        sta VH
        jsr js_vk1000
        lda #T_NUM
        sta VT
        rts
js_n_dstr:
        ldx #0
        bra js_dfmt
js_n_ddstr:
        ldx #1
        bra js_dfmt
js_n_dtstr:
        ldx #2
js_dfmt:
        phx
        jsr js_this
        plx
        jmp js_datestr

; ---------- escape / unescape ----------
js_n_esc:
        lda #0
        jsr js_argstr
        lda VL
        sta JT2
        tax
        lda a:0,x
        sta JT3
        asl                     ; hoechstens dreimal so lang
        clc
        adc JT3
        jsr js_snew
        sta JT7
        stz JT6                 ; Schreibstelle
        ldy #0
@l:     cpy JT3
        bcs @e
        tya
        clc
        adc JT2
        tax
        lda a:2,x
        and #$00FF
        jsr js_escok
        bcs @lit
        pha
        lda #'%'
        jsr js_ecput
        pla
        pha
        lsr
        lsr
        lsr
        lsr
        jsr js_hexc
        jsr js_ecput
        pla
        and #$0F
        jsr js_hexc
@lit:   jsr js_ecput
        iny
        bra @l
@e:     ldx JT7
        lda JT6
        sta a:0,x
        txa
        jmp js_sval
js_ecput:
        pha
        lda JT6
        clc
        adc JT7
        tax
        pla
        sep #$20
        sta a:2,x
        rep #$20
        inc JT6
        rts
js_hexc:
        cmp #10
        bcc @d
        adc #'A'-11
        rts
@d:     ora #'0'
        rts
js_escok:                       ; Buchstabe, Ziffer, @*_+-./ ? C=1
        cmp #'0'
        bcc @s
        cmp #'9'+1
        bcc @y
        cmp #'A'
        bcc @s
        cmp #'Z'+1
        bcc @y
        cmp #'a'
        bcc @s
        cmp #'z'+1
        bcc @y
        cmp #'_'
        beq @y
@n:     clc
        rts
@s:     cmp #'@'
        beq @y
        cmp #'*'
        beq @y
        cmp #'+'
        beq @y
        cmp #'-'
        beq @y
        cmp #'.'
        beq @y
        cmp #'/'
        bne @n
@y:     sec
        rts
js_n_unesc:
        lda #0
        jsr js_argstr
        lda VL
        sta JT2
        tax
        lda a:0,x
        sta JT3
        jsr js_snew
        sta JT7
        stz JT6
        ldy #0
@l:     cpy JT3
        bcs @e
        tya
        clc
        adc JT2
        tax
        lda a:2,x
        and #$00FF
        cmp #'%'
        bne @p
        lda a:3,x
        jsr js_hex2
        iny
        iny
@p:     jsr js_ecput
        iny
        bra @l
@e:     ldx JT7
        lda JT6
        sta a:0,x
        txa
        jmp js_sval

; ---------- Formulare ----------
; Seitenbank-Byte an Lage A -> A
js_wb:  phy
        tay
        lda [PDST],y
        and #$00FF
        ply
        rts
; Text (Laenge + Zeichen) in der Seitenbank an A, hoechstens X -> V
js_wbstr:
        sta JT4
        stx JT5
        jsr js_wb
        cmp JT5
        bcc @k
        lda JT5
@k:     sta JT6
        jsr js_snew
        sta JT7
        ldy #0
@l:     cpy JT6
        bcs @e
        tya
        clc
        adc JT4
        inc a
        jsr js_wb
        pha
        tya
        clc
        adc JT7
        tax
        pla
        sep #$20
        sta a:2,x
        rep #$20
        iny
        bra @l
@e:     lda JT7
        jmp js_sval
; Feld A -> A = Lage des Satzes (Seitenbank)
js_frec:
        sta JT4
        asl
        asl
        sta JT5                 ; *4
        asl
        asl
        asl
        clc
        adc JT5                 ; *36
        sta JT5
        lda JT4
        xba
        lsr
        lsr                     ; *64
        clc
        adc JT5
        clc
        adc #WB_FLD
        rts
; Feld A -> V (Objekt)
js_fldobj:
        sta VH
        lda #JO_FLD
        sta VL
        lda #T_OBJ
        sta VT
        rts
; n-tes Feld (X) des Formulars A -> V
js_fldbyidx:
        sta JT6
        stx JT7
        stz JT3
@l:     lda JT3
        cmp JNFLD
        bcs @u
        jsr js_frec
        inc a
        jsr js_wb               ; Formular des Felds
        cmp JT6
        bne @n
        lda JT7
        beq @hit
        dec JT7
@n:     inc JT3
        bra @l
@hit:   lda JT3
        jmp js_fldobj
@u:     jmp js_und
; Feld des Formulars JBH mit Namen NMP/NML -> V
js_fldbyname:
        lda JBH
        sta JT6
        stz JT3
@l:     lda JT3
        cmp JNFLD
        bcs @u
        jsr js_frec
        sta JT7
        inc a
        jsr js_wb
        cmp JT6
        bne @n
        lda JT7                 ; Name: +2 Laenge, +3 Zeichen
        clc
        adc #2
        jsr js_wb
        cmp NML
        bne @n
        ldy #0
@c:     cpy NML
        bcs @hit
        tya
        clc
        adc JT7
        adc #3
        jsr js_wb
        sta JT5
        tya
        clc
        adc NMP
        tax
        lda a:0,x
        and #$00FF
        cmp JT5
        bne @n
        iny
        bra @c
@hit:   lda JT3
        jmp js_fldobj
@n:     inc JT3
        bra @l
@u:     jmp js_und
; Formular mit Namen NMP/NML -> V
js_formbyname:
        stz JT3
@l:     lda JT3
        cmp JNFRM
        bcs @u
        asl
        tax
        lda JFNAME,x
        beq @n
        tax
        lda a:0,x
        cmp NML
        bne @n
        stx JT5
        ldy #0
@c:     cpy NML
        bcs @hit
        tya
        clc
        adc JT5
        tax
        lda a:2,x
        and #$00FF
        sta JT4
        tya
        clc
        adc NMP
        tax
        lda a:0,x
        and #$00FF
        cmp JT4
        bne @n
        iny
        bra @c
@hit:   lda JT3
        sta VH
        lda #JO_FORM
        sta VL
        lda #T_OBJ
        sta VT
        rts
@n:     inc JT3
        bra @l
@u:     jmp js7_imgbyname
; Feld.value = V
js_fldset:
        jsr js_tostr
        lda LVH
        jsr js_frec
        clc
        adc #F_VAL
        sta JT4
        ldx VL
        lda a:0,x
        cmp #63
        bcc @k
        lda #63
@k:     sta JT5
        ldy JT4
        sep #$20
        sta [PDST],y
        rep #$20
        ldy #0
@l:     cpy JT5
        bcs @e
        tya
        clc
        adc VL
        tax
        lda a:2,x
        phy
        pha
        tya
        clc
        adc JT4
        inc a
        tay
        pla
        sep #$20
        sta [PDST],y
        rep #$20
        ply
        iny
        bra @l
@e:     lda #1
        sta JDIRTY
        rts
; Feld.checked = V (nur Ankreuz-/Optionsfelder, Art 6/7)
js_fldcheck:
        lda LVH
        jsr js_frec
        sta JT4
        jsr js_wb
        cmp #6
        bcc @r
        cmp #8
        bcs @r
        jsr js_truthy
        lda #7
        bcc @s
        lda #6
@s:     ldy JT4
        sep #$20
        sta [PDST],y
        rep #$20
        lda #1
        sta JDIRTY
@r:     rts

; ---------- berechnete Eigenschaften ($04nn), Empfaenger in B ----------
js_cptab:
        .addr js_p_empty, js_p_title, js_p_lastmod, js_p_false, js_p_url, js_p_host, js_p_true, js_p_path
        .addr js_p_proto, js_p_search, js_p_slen, js_p_alen, js_p_flen, js_p_fmlen, js_p_fmname, js_p_action
        .addr js_p_val, js_p_fname, js_p_checked, js_p_type, js_p_form, js_p_selidx, js_p_empty, js_p_empty
        .addr js_p_isrc, js_p_imlen, js_p_hsrc
js_p_empty:
        lda #0
        jsr js_snew
        jmp js_sval
js_p_false:
        lda #0
        jmp js_bool
js_p_true:
        lda #1
        jmp js_bool
js_p_title:
        lda #WB_TITLE
        ldx #62
        jmp js_wbstr
js_p_lastmod:
        jsr js_newdate
        ldx #0
        jmp js_datestr
js_p_url:
        lda #WB_URL
        ldx #250
        jmp js_wbstr
; Adresse zerlegen: JT2 Text, JT3 Laenge; A = Anfang Rechner, X = Ende Rechner
js_urlhost:
        jsr js_p_url
        lda VL
        sta JT2
        tax
        lda a:0,x
        sta JT3
        ldy #0                  ; "://" suchen
@s:     cpy JT3
        bcs @nos
        tya
        clc
        adc JT2
        tax
        lda a:2,x
        and #$00FF
        cmp #':'
        beq @c
        iny
        bra @s
@nos:   ldy #0
        bra @h
@c:     sty JT6                 ; Ende des Schemas
        iny
        tya
        clc
        adc JT2
        tax
        lda a:2,x
        cmp #$2F2F              ; "//"
        bne @h
        iny
        iny
@h:     sty JT4                 ; Anfang Rechner
@e:     cpy JT3
        bcs @he
        tya
        clc
        adc JT2
        tax
        lda a:2,x
        and #$00FF
        cmp #'/'
        beq @he
        cmp #'?'
        beq @he
        cmp #':'
        beq @he
        iny
        bra @e
@he:    tyx
        lda JT4
        rts
js_p_host:
        jsr js_urlhost
        jmp js_sub
js_p_proto:
        jsr js_urlhost
        lda JT6
        inc a
        tax
        lda #0
        jmp js_sub
js_p_path:
        jsr js_urlhost
        txa                     ; ab Ende Rechner bis '?'
        tay
@l:     cpy JT3
        bcs @e
        tya
        clc
        adc JT2
        tax
        lda a:2,x
        and #$00FF
        cmp #'?'
        beq @e
        cmp #'#'
        beq @e
        iny
        bra @l
@e:     phy
        jsr js_urlhost
        txa
        plx
        jmp js_sub
js_p_search:
        jsr js_urlhost
        ldy #0
@l:     cpy JT3
        bcs @no
        tya
        clc
        adc JT2
        tax
        lda a:2,x
        and #$00FF
        cmp #'?'
        beq @f
        iny
        bra @l
@f:     tya
        ldx JT3
        jmp js_sub
@no:    jmp js_p_empty
js_p_slen:
        ldx JBL
        lda a:0,x
        jmp js_num
js_p_alen:
        ldx JBL
        lda a:2,x
        jmp js_num
js_p_flen:
        lda JNFRM
        jmp js_num
js_p_fmlen:                     ; Felder des Formulars JBH
        stz JT3
        stz JT7
@l:     lda JT3
        cmp JNFLD
        bcs @e
        jsr js_frec
        inc a
        jsr js_wb
        cmp JBH
        bne @n
        inc JT7
@n:     inc JT3
        bra @l
@e:     lda JT7
        jmp js_num
js_p_fmname:
        lda JBH
        asl
        tax
        lda JFNAME,x
        bne @s
        jmp js_p_empty
@s:     jmp js_sval
js_p_action:
        lda JBH
        ldx #132
        stx JT5
        tax
        lda #0
@m:     cpx #0
        beq @g
        clc
        adc JT5
        dex
        bra @m
@g:     clc
        adc #WB_FRM+1
        ldx #127
        jmp js_wbstr
js_p_val:
        lda JBH
        jsr js_frec
        clc
        adc #F_VAL
        ldx #63
        jmp js_wbstr
js_p_fname:
        lda JBH
        jsr js_frec
        clc
        adc #F_NAME
        ldx #31
        jmp js_wbstr
js_p_checked:
        lda JBH
        jsr js_frec
        jsr js_wb
        cmp #6
        beq @t
        cmp #4
        beq @t
        lda #0
        jmp js_bool
@t:     lda #1
        jmp js_bool
js_p_type:
        lda JBH
        jsr js_frec
        jsr js_wb
        cmp #3
        bne @1
        lda #js_ty_sub
        jmp js_x6str
@1:     cmp #2
        bne @2
        lda #js_ty_hid
        jmp js_x6str
@2:     cmp #6
        bcc @3
        lda #js_ty_chk
        jmp js_x6str
@3:     lda #js_ty_txt
        jmp js_x6str
js_ty_sub: .byte 6,"submit"
js_ty_hid: .byte 6,"hidden"
js_ty_chk: .byte 8,"checkbox"
js_ty_txt: .byte 4,"text"
js_p_form:
        lda JBH
        jsr js_frec
        inc a
        jsr js_wb
        sta VH
        lda #JO_FORM
        sta VL
        lda #T_OBJ
        sta VT
        rts
js_p_selidx:
        lda #0
        jmp js_num
