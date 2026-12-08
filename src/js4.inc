; ================================================================
; GS/OS95 JavaScript, Teil 4: eingebaute Objekte und Funktionen
; (DB = JS-Bank). Namenstabellen in Bank X6: Laenge, Name, Code (Wort).
; Codes: $00nn eingebaute Funktion, $01nn Objektart, $02nn fester Text,
;        $03nn feste Zahl, $04nn berechnete Eigenschaft, $FFFF undefined
; ================================================================
JWB    = $02BC                  ; Bank der Seite (NWB)
JLANG  = $02BE

; Name NMP/NML in Tabelle A (X6) -> A = Code, C=1 gefunden
js_ntab:
        sta JT5
@l:     ldx JT5
        jsr js_x6b              ; Laenge
        beq @no
        cmp NML
        bne @nx
        sta JT6
        ldy #0
@c:     cpy JT6
        bcs @hit
        tya
        clc
        adc NMP
        tax
        lda a:0,x
        and #$00FF
        sta JT7
        tya
        clc
        adc JT5
        tax
        inx
        jsr js_x6b
        cmp JT7
        bne @nx
        iny
        bra @c
@hit:   lda JT5                 ; Code hinter dem Namen
        clc
        adc JT6
        tax
        inx
        jsr js_x6b
        sta JT7
        inx
        jsr js_x6b
        xba
        ora JT7
        sec
        rts
@nx:    ldx JT5
        jsr js_x6b
        clc
        adc #3
        adc JT5
        sta JT5
        bra @l
@no:    clc
        rts

; Code A -> V (Empfaenger fuer berechnete Eigenschaften in B)
js_code:
        cmp #$FFFF
        bne @c
        jmp js_und
@c:     pha
        xba
        and #$00FF
        tax
        pla
        and #$00FF
        cpx #0
        bne @1
        sta VL                  ; eingebaute Funktion
        lda #T_NAT
        sta VT
        stz VH
        rts
@1:     cpx #1
        bne @2
        sta VL                  ; Objekt
        lda #T_OBJ
        sta VT
        lda JBH                  ; Zusatz (Formular) vom Empfaenger
        sta VH
        rts
@2:     cpx #2
        bne @3
        asl                     ; fester Text
        tax
        LDALX js_cstab
        jmp js_x6str
@3:     cpx #3
        bne @4
        cmp #0
        bne @n
        jmp js_nan
@n:     asl                     ; feste Zahl
        asl
        tax
        LDALX js_cntab
        sta VL
        LDALX js_cntab+2
        sta VH
        lda #T_NUM
        sta VT
        rts
@4:     asl                     ; berechnet
        tax
        jmp (js_cptab,x)

; ---------- Name ohne Variable ----------
js_global:
        lda #js_gtab
        jsr js_ntab
        bcs @f
        jmp js_und
@f:     jmp js_code

; ---------- Eigenschaft: Empfaenger B, Name NMP/NML -> V ----------
js_getprop:
        lda JBT
        cmp #T_STR
        bne @1
        lda #js_strtab
        jmp @t
@1:     cmp #T_NUM
        bne @2
        lda #js_numtab
        bra @t
@2:     cmp #T_OBJ
        beq @o
        jmp js_und              ; undefined, null, Funktion: nichts
@o:     lda JBL
        cmp #HEAP
        bcc @b
        tax                     ; Heap-Objekt
        lda a:0,x
        cmp #HO_ARR
        bne @d
        lda #js_arrtab
        bra @t
@d:     cmp #HO_IMG
        bne @d2
        lda #js_himgtab
        bra @t
@d2:    lda #js_datetab
        bra @t
@b:     asl
        tax
        LDALX js_otab           ; Tabelle je Objektart
        beq @dm
        jsr js_ntab
        bcc @nf
        jmp js_code
@nf:    lda JBL                  ; document.NAME / forms.NAME / form.NAME
        cmp #JO_DOC
        beq @fn
        cmp #JO_FORMS
        bne @nf1
@fn:    jmp js_formbyname
@nf1:   cmp #JO_FORM
        bne @nf3
        jmp js_fldbyname
@nf3:   cmp #JO_IMGS             ; images.NAME
        bne @nf2
        jmp js7_imgbyname
@nf2:   cmp #JO_WIN              ; window.x = globale Variable x
        bne @u
        jsr js_vfind
        bcc @u
        jmp js_vget
@u:     jmp js_und
@dm:    lda #T_NAT              ; Platzhalter: alles ist "tu nichts"
        sta VT
        lda #N_NOP
        sta VL
        stz VH
        rts
@t:     jsr js_ntab
        bcc @u
        jmp js_code

js_otab:                        ; je Objektart (0 = Platzhalter)
        .addr 0, js_doctab, js_gtab, js_navtab, js_mathtab, js_loctab, js_histtab
        .addr js_formstab, js_formtab, js_elemtab, js_fldtab, js_scrtab, 0, js_imgstab
        .addr js_imgtab

; ---------- Index: Empfaenger B, Index LVN/LVNL/LVI -> V ----------
js_getidx:
        lda LVN                 ; Index als Zahl (ganz)
        sta VT
        lda LVNL
        sta VL
        lda LVI
        sta VH
        lda VT
        cmp #T_STR
        bne @num
        lda JBT                  ; obj["name"]: wie .name
        cmp #T_OBJ
        bne @num
        lda VL
        clc
        adc #2
        sta NMP
        ldx VL
        lda a:0,x
        sta NML
        jmp js_getprop
@num:   jsr js_tonum
        jsr js_vint
        sta JT0
        lda JBT
        cmp #T_STR
        bne @o
        ldx JBL                  ; Text: Zeichen
        lda JT0
        cmp a:0,x
        bcs @u
        jmp js_char1
@o:     cmp #T_OBJ
        bne @u
        lda JBL
        cmp #HEAP
        bcc @b
        tax
        lda a:0,x
        cmp #HO_ARR
        bne @u
        lda JT0
        cmp a:2,x
        bcs @u
        jsr js_aelem            ; X = Wert
        jmp js_vget6
@b:     cmp #JO_FORMS
        bne @b1
        lda JT0                 ; document.forms[n]
        cmp JNFRM
        bcs @u
        sta VH
        lda #JO_FORM
        sta VL
        lda #T_OBJ
        sta VT
        rts
@b1:    cmp #JO_ELEM
        bne @b2
        lda JBH                  ; form.elements[n]
        ldx JT0
        jmp js_fldbyidx
@b2:    cmp #JO_FORM
        bne @b3
        lda JBH
        ldx JT0
        jmp js_fldbyidx
@b3:    lda JBL                  ; images[n]
        cmp #JO_IMGS
        bne @u
        jmp js7_imgidx
@u:     jmp js_und
; V (Zahl) -> A ganze Zahl (unten, ab 0)
js_vint:
        lda VL
        sta JM0
        lda VH
        bmi @z
        sta JM1
        lda #1000
        jsr js_divs
        lda JM1
        bne @big
        lda JM0
        rts
@big:   lda #$7FFF
        rts
@z:     lda #0
        rts
; X = Wert-Eintrag -> V
js_vget6:
        lda a:0,x
        sta VT
        lda a:2,x
        sta VL
        lda a:4,x
        sta VH
        rts
; Feld X (Heap), Index A -> X = Lage des Werts
js_aelem:
        sta JT1
        asl
        clc
        adc JT1
        asl                     ; *6
        stx JT1
        clc
        adc JT1
        adc #6
        tax
        rts

; ---------- Zuweisungsziel lesen / schreiben ----------
js_lvget:
        lda LVK
        cmp #1
        bne @2
        ldx LVA
        jmp js_vget
@2:     cmp #2
        bne @3
        lda LVT
        sta JBT
        lda LVL
        sta JBL
        lda LVH
        sta JBH
        lda LVN
        sta NMP
        lda LVNL
        sta NML
        jmp js_getprop
@3:     cmp #3
        bne @4
        lda LVT
        sta JBT
        lda LVL
        sta JBL
        lda LVH
        sta JBH
        jmp js_getidx
@4:     lda LVN                 ; unbekannter Name
        sta NMP
        lda LVNL
        sta NML
        jsr js_vfind
        bcc @u
        jmp js_vget
@u:     jmp js_global

js_lvset:
        lda LVK
        cmp #1
        bne @2
        ldx LVA
        jmp js_vput
@2:     cmp #4
        bne @3
        lda LVN                 ; neue globale Variable (oder schon da)
        sta NMP
        lda LVNL
        sta NML
        jsr js_global_set       ; location = ... / status = ...
        bcs @r
        jsr js_vfind
        bcs @p
        lda #0
        jsr js_vnew
@p:     jmp js_vput
@3:     cmp #3
        bne @pr
        lda LVT                 ; Feld[i] = v
        cmp #T_OBJ
        bne @r
        lda LVL
        cmp #HEAP
        bcc @r
        tax
        lda a:0,x
        cmp #HO_ARR
        bne @r
        lda LVN                 ; Index
        cmp #T_NUM
        bne @r
        jsr js_push
        lda LVNL
        sta VL
        lda LVI
        sta VH
        jsr js_vint
        sta JT0
        jsr js_popv
        ldx LVL
        lda JT0
        cmp a:4,x               ; Platz?
        bcs @r
        cmp a:2,x               ; Anzahl erhoehen
        bcc @in
        inc a
        sta a:2,x
@in:    lda JT0
        jsr js_aelem
        lda VT
        sta a:0,x
        lda VL
        sta a:2,x
        lda VH
        sta a:4,x
@r:     rts
@pr:    jmp js_setprop

; Zuweisung an einen eingebauten Namen? (location, status) C=1 erledigt
js_global_set:
        lda #js_gtab
        jsr js_ntab
        bcc @n
        cmp #$0105              ; location = "..."
        bne @y
        jmp js_navv
@y:     cmp #$0416              ; status = "..."
        bne @y2
        jsr js7_setst
        sec
        rts
@y2:    cmp #$0417              ; defaultStatus = "..."
        bne @n
        jsr js7_setdef
        sec
        rts
@n:     clc                     ; sonst: eigene Variable
        rts

; Empfaenger LVT/LVL/LVH . LVN/LVNL = V
js_setprop:
        lda LVT
        cmp #T_OBJ
        beq *+5
        jmp @r
        lda LVL
        cmp #HEAP               ; new Image().src = ...
        bcc @nh
        jmp js7_hset
@nh:    cmp #JO_IMG             ; img.src = ...
        bne @ni
        jmp js7_isset
@ni:    cmp #JO_LOC              ; location.href = / location.x =
        beq @nav
        cmp #JO_WIN              ; window.location = / document.location =
        beq @wl
        cmp #JO_DOC
        beq @wl
        cmp #JO_FLD
        bne @r
        lda LVN                 ; Feld.value / Feld.checked
        sta NMP
        lda LVNL
        sta NML
        lda #js_fldtab
        jsr js_ntab
        bcc @r
        cmp #$0410
        bne @f1
        jmp js_fldset
@f1:    cmp #$0412
        bne @r
        jmp js_fldcheck
@wl:    lda LVN                 ; window.location = / document.location =
        sta NMP
        lda LVNL
        sta NML
        lda #js_gtab
        jsr js_ntab
        bcc @r
        cmp #$0105
        beq @wn
        cmp #$0416              ; window.status = ...
        bne @wd
        jmp js7_setst
@wd:    cmp #$0417
        bne @r
        jmp js7_setdef
@wn:    jmp js_navv
@nav:   lda LVN                 ; location.href =
        sta NMP
        lda LVNL
        sta NML
        lda #js_loctab
        jsr js_ntab
        bcc @r
        cmp #$0404
        bne @r
        jmp js_navv
@r:     rts

; Ziel V (Text) merken: nach dem Skript dorthin
js_navv:
        jsr js_tostr
        lda VL
        sta JNAVS
        lda #1
        sta JNAV
        sec
        rts

; ---------- Felder (Array) ----------
; neues Feld mit A Platz (mind. 32) -> V
js_newarr:
        cmp #32
        bcs @g
        lda #32
@g:     cmp #400
        bcc @k
        lda #400
@k:     sta JT1
        asl
        clc
        adc JT1
        asl
        clc
        adc #6
        jsr js_alloc
        sta VL
        tax
        lda JT1                 ; Werte leeren (undefined)
        asl
        clc
        adc JT1
        asl
        tay
@z:     stz a:6,x
        inx
        inx
        dey
        dey
        bne @z
        ldx VL
        lda #HO_ARR
        sta a:0,x
        stz a:2,x
        lda JT1
        sta a:4,x
        lda #T_OBJ
        sta VT
        stz VH
        rts
; V an das Feld oben auf dem Wertestapel haengen
js_arrpush:
        lda VSP
        sec
        sbc #6
        tax
        lda a:2,x               ; Feld
        tax
        lda a:2,x               ; Anzahl
        cmp a:4,x
        bcs @r                  ; voll
        inc a
        sta a:2,x
        dec a
        jsr js_aelem
        lda VT
        sta a:0,x
        lda VL
        sta a:2,x
        lda VH
        sta a:4,x
@r:     rts
; Feld V mit Trenner (Text an Lage A) zu Text -> V
js_join:
        sta JT4
        lda VL
        sta JT5                 ; Feld
        lda #0                  ; leerer Text
        jsr js_snew
        jsr js_sval
        stz JT6                 ; Index
@l:     ldx JT5
        lda JT6
        cmp a:2,x
        bcs @e
        lda JT6
        beq @f                  ; erster ohne Trenner
        jsr js_push             ; bisheriger Text + Trenner
        lda JT4
        jsr js_sval
        jsr js_popb
        jsr js_cat2
@f:     jsr js_push             ; + Element
        ldx JT5
        lda JT6
        jsr js_aelem
        jsr js_vget6
        lda VT                  ; undefined/null leer
        cmp #T_UND
        beq @em
        cmp #T_NULL
        bne @tx
@em:    lda #0
        jsr js_snew
        jsr js_sval
@tx:    jsr js_popb
        jsr js_cat2
        inc JT6
        bra @l
@e:     rts
; B + V als Text, JT4..JT6 bleiben
js_cat2:
        lda JT4
        pha
        lda JT5
        pha
        lda JT6
        pha
        jsr js_concat
        pla
        sta JT6
        pla
        sta JT5
        pla
        sta JT4
        rts
; Text aus einem Zeichen A -> V
js_chstr:
        pha
        lda #1
        jsr js_snew
        tax
        pla
        sep #$20
        sta a:2,x
        rep #$20
        txa
        jmp js_sval
; Zeichen A von Text JBL -> V
js_char1:
        clc
        adc JBL
        tax
        lda a:2,x
        and #$00FF
        jmp js_chstr

; ---------- Uhrzeit ----------
; JNOW: Jahr, Monat (0..), Tag, Stunde, Minute, Sekunde, Wochentag (0 = So)
js_now: MAINDB
        pha
        pha
        pha
        pha
        TOOL $0D03
        JSDB
        pla
        sta JT0                 ; Sekunde, Minute
        and #$00FF
        sta JNOW+10
        lda JT0
        xba
        and #$00FF
        sta JNOW+8
        pla
        sta JT0                 ; Stunde, Jahr
        and #$00FF
        sta JNOW+6
        lda JT0
        xba
        and #$00FF
        clc
        adc #1900
        sta JNOW
        pla
        sta JT0                 ; Tag (ab 0), Monat (ab 0)
        and #$00FF
        inc a
        sta JNOW+4
        lda JT0
        xba
        and #$00FF
        sta JNOW+2
        pla                     ; -, Wochentag (1 = So)
        xba
        and #$00FF
        dec a
        sta JNOW+12
        rts
; neues Datum (jetzt) -> V
js_newdate:
        jsr js_now
        lda #16
        jsr js_alloc
        tax
        lda #HO_DATE
        sta a:0,x
        ldy #0
@c:     lda JNOW,y
        sta a:2,x
        inx
        inx
        iny
        iny
        cpy #14
        bcc @c
        txa
        sec
        sbc #14
        sta VL
        lda #T_OBJ
        sta VT
        stz VH
        rts
; Datum V (Heap) -> Text "TT.MM.JJJJ hh:mm:ss"; X = 0 alles, 1 Datum, 2 Zeit
js_datestr:
        stx JT6
        ldx VL
        stx JT5
        lda #19
        jsr js_snew
        sta JT4
        stz JT3                 ; Schreibstelle
        lda JT6
        cmp #2
        beq @t
        ldx JT5
        lda a:6,x               ; Tag
        jsr js_d2
        lda #'.'
        jsr js_dc
        ldx JT5
        lda a:4,x
        inc a
        jsr js_d2
        lda #'.'
        jsr js_dc
        ldx JT5
        lda a:2,x
        jsr js_d4
        lda JT6
        cmp #1
        beq @e
        lda #' '
        jsr js_dc
@t:     ldx JT5
        lda a:8,x
        jsr js_d2
        lda #':'
        jsr js_dc
        ldx JT5
        lda a:10,x
        jsr js_d2
        lda #':'
        jsr js_dc
        ldx JT5
        lda a:12,x
        jsr js_d2
@e:     ldx JT4                 ; Laenge
        lda JT3
        sta a:0,x
        txa
        jmp js_sval
js_dc:  pha                     ; Zeichen anhaengen
        lda JT4
        clc
        adc JT3
        tax
        pla
        sep #$20
        sta a:2,x
        rep #$20
        inc JT3
        rts
js_d2:  jsr js_d10x             ; zweistellig
        pha
        txa
        ora #'0'
        jsr js_dc
        pla
        ora #'0'
        jmp js_dc
js_d4:  ldx #0                  ; vierstellig (Jahr)
@k:     cmp #1000
        bcc @h
        sbc #1000
        inx
        bra @k
@h:     pha
        txa
        ora #'0'
        jsr js_dc
        pla
        ldx #0
@hh:    cmp #100
        bcc @z
        sbc #100
        inx
        bra @hh
@z:     pha
        txa
        ora #'0'
        jsr js_dc
        pla
        jmp js_d2
; A (0..99) -> X = Zehner, A = Einer
js_d10x:
        ldx #0
@l:     cmp #10
        bcc @r
        sbc #10
        inx
        bra @l
@r:     rts

; ---------- Konstruktor nach Name NMP/NML (Werte ab JT0, JARGN) ----------
js_ctor:
        lda #js_ctab
        jsr js_ntab
        bcc js_ctor_dm
        cmp #1
        bne @2
        jmp js_newdate
@2:     cmp #3
        bne @3
        jmp js7_newimg
@3:     cmp #2
        bne js_ctor_dm
js_ctor_arr:
        lda JARGN               ; Array(n) / Array(a, b, ...)
        cmp #1
        bne @m
        ldx JAB
        lda a:0,x
        cmp #T_NUM
        bne @m
        lda #0
        jsr js_arg
        jsr js_vint
        pha
        jsr js_newarr
        pla
        ldx VL
        cmp a:4,x
        bcc @n
        lda a:4,x
@n:     sta a:2,x
        rts
@m:     lda JARGN
        jsr js_newarr
        jsr js_push
        lda JAB
        sta JT2
@ml:    lda JARGN
        beq @me
        ldx JT2
        jsr js_vget6
        jsr js_arrpush
        lda JT2
        clc
        adc #6
        sta JT2
        dec JARGN
        bra @ml
@me:    jmp js_popv
js_ctor_dm:
        lda #T_OBJ              ; Image, Object, Option, ...: Platzhalter
        sta VT
        lda #JO_DUMMY
        sta VL
        stz VH
        rts

; Wert n der Argumente -> V (sonst undefined)
js_arg: cmp JARGN
        bcs @u
        sta JT1
        asl
        clc
        adc JT1
        asl
        clc
        adc JAB
        tax
        jmp js_vget6
@u:     jmp js_und
; Wert n als Text -> V
js_argstr:
        jsr js_arg
        jmp js_tostr
; Wert n als ganze Zahl -> A
js_argint:
        jsr js_arg
        jsr js_tonum
        lda VH
        bmi @neg
        jmp js_vint
@neg:   jsr js_negv
        jsr js_vint
        eor #$FFFF
        inc a
        rts
; this -> V
js_this:
        lda JAB
        sec
        sbc #12
        tax
        jmp js_vget6

; ---------- Feste Texte und Zahlen ----------
js_cstab:
        .addr js_c0, js_c1, js_c2, js_c3, js_c4, js_c5
js_c0:  .byte 8,"Netscape"
js_c1:  .byte 25,"4.0 (GS/OS95; Apple IIgs)"
js_c2:  .byte 45,"Mozilla/4.0 (compatible; GS/OS95; Apple IIgs)"
js_c3:  .byte 7,"Mozilla"
js_c4:  .byte 9,"AppleIIgs"
js_c5:  .byte 2,"de"
js_cntab:
        .dword 0, 320000, 200000, 3142, 2718, 1000, 320000, 200000, 4000
js_t_und:  .byte 9,"undefined"
js_t_null: .byte 4,"null"
js_t_true: .byte 4,"true"
js_t_false: .byte 5,"false"
js_t_fun:  .byte 8,"function"
js_t_obj:  .byte 6,"object"
js_t_nan:  .byte 3,"NaN"
js_t_num:  .byte 6,"number"
js_t_str:  .byte 6,"string"
js_t_boo:  .byte 7,"boolean"

; ---------- Namenstabellen ----------
.macro JN name, code
        .byte .strlen(name), name
        .word code
.endmacro
N_ALERT = 1
N_CONF  = 2
N_PROMPT = 3
N_PINT  = 4
N_PFLT  = 5
N_ISNAN = 6
N_STRING = 7
N_NUMBER = 8
N_ESC   = 9
N_UNESC = 10
N_TIMEO = 11
N_DATEF = 12
N_ARRAYF = 13
N_OPEN  = 14
N_NOP   = 15
N_BOOL  = 16
N_OBJF  = 17
N_WRITE = 20
N_WLN   = 21
N_FALSE = 24
N_RND   = 30
N_FLOOR = 31
N_CEIL  = 32
N_ROUND = 33
N_ABS   = 34
N_MIN   = 35
N_MAX   = 36
N_SQRT  = 37
N_POW   = 38
N_BACK  = 40
N_GO    = 41
N_RELOAD = 43
N_REPL  = 44
N_CHARAT = 50
N_IDXOF = 51
N_LIDX  = 52
N_SUBSTRING = 53
N_SUBSTR = 54
N_UPPER = 55
N_LOWER = 56
N_SPLIT = 57
N_CCODE = 58
N_CONCAT = 59
N_REPLACE = 60
N_TOSTR = 61
N_TRIM  = 62
N_FIXED = 63
N_JOIN  = 64
N_PUSH  = 65
N_POP   = 66
N_REV   = 67
N_ATOSTR = 68
N_GFY   = 70
N_GY    = 71
N_GMON  = 72
N_GDATE = 73
N_GDAY  = 74
N_GHOUR = 75
N_GMIN  = 76
N_GSEC  = 77
N_DSTR  = 78
N_DDSTR = 79
N_DTSTR = 80
N_GTIME = 81
N_ZERO  = 82
N_SUBMIT = 83
N_FROMCC = 84
N_SETIV = 85
N_CLRTO = 86

js_gtab:
        JN "document", $0101
        JN "window", $0102
        JN "self", $0102
        JN "top", $0102
        JN "parent", $0102
        JN "navigator", $0103
        JN "Math", $0104
        JN "location", $0105
        JN "history", $0106
        JN "screen", $010B
        JN "alert", N_ALERT
        JN "confirm", N_CONF
        JN "prompt", N_PROMPT
        JN "parseInt", N_PINT
        JN "parseFloat", N_PFLT
        JN "isNaN", N_ISNAN
        JN "String", N_STRING
        JN "Number", N_NUMBER
        JN "escape", N_ESC
        JN "unescape", N_UNESC
        JN "encodeURIComponent", N_ESC
        JN "decodeURIComponent", N_UNESC
        JN "setTimeout", N_TIMEO
        JN "setInterval", N_SETIV
        JN "clearTimeout", N_CLRTO
        JN "clearInterval", N_CLRTO
        JN "eval", N_NOP
        JN "open", N_OPEN
        JN "close", N_NOP
        JN "focus", N_NOP
        JN "blur", N_NOP
        JN "print", N_NOP
        JN "scrollTo", N_NOP
        JN "scroll", N_NOP
        JN "moveTo", N_NOP
        JN "resizeTo", N_NOP
        JN "Date", N_DATEF
        JN "Array", N_ARRAYF
        JN "Boolean", N_BOOL
        JN "Object", N_OBJF
        JN "Image", N_OBJF
        JN "NaN", $0300
        JN "Infinity", $0300
        JN "undefined", $FFFF
        JN "status", $0416
        JN "defaultStatus", $0417
        JN "name", $0400
        JN "innerWidth", $0301
        JN "innerHeight", $0302
        JN "closed", $0403
        JN "opener", $FFFF
        .byte 0
js_doctab:
        JN "write", N_WRITE
        JN "writeln", N_WLN
        JN "open", N_NOP
        JN "close", N_NOP
        JN "clear", N_NOP
        JN "title", $0401
        JN "lastModified", $0402
        JN "referrer", $0400
        JN "cookie", $0400
        JN "URL", $0404
        JN "location", $0105
        JN "domain", $0405
        JN "forms", $0107
        JN "images", $010D
        JN "links", $010D
        JN "anchors", $010D
        JN "bgColor", $0400
        JN "fgColor", $0400
        JN "linkColor", $0400
        JN "vlinkColor", $0400
        JN "alinkColor", $0400
        JN "all", $FFFF
        JN "layers", $FFFF
        JN "getElementById", $FFFF
        JN "getElementsByTagName", $FFFF
        JN "body", $010C
        .byte 0
js_navtab:
        JN "appName", $0200
        JN "appVersion", $0201
        JN "userAgent", $0202
        JN "appCodeName", $0203
        JN "platform", $0204
        JN "language", $0205
        JN "userLanguage", $0205
        JN "browserLanguage", $0205
        JN "cookieEnabled", $0403
        JN "javaEnabled", N_FALSE
        .byte 0
js_mathtab:
        JN "random", N_RND
        JN "floor", N_FLOOR
        JN "ceil", N_CEIL
        JN "round", N_ROUND
        JN "abs", N_ABS
        JN "min", N_MIN
        JN "max", N_MAX
        JN "sqrt", N_SQRT
        JN "pow", N_POW
        JN "PI", $0303
        JN "E", $0304
        .byte 0
js_loctab:
        JN "href", $0404
        JN "host", $0405
        JN "hostname", $0405
        JN "pathname", $0407
        JN "protocol", $0408
        JN "search", $0409
        JN "hash", $0400
        JN "port", $0400
        JN "reload", N_RELOAD
        JN "replace", N_REPL
        JN "assign", N_REPL
        JN "toString", $0404
        .byte 0
js_histtab:
        JN "back", N_BACK
        JN "forward", N_NOP
        JN "go", N_GO
        JN "length", $0305
        .byte 0
js_scrtab:
        JN "width", $0306
        JN "height", $0307
        JN "availWidth", $0306
        JN "availHeight", $0307
        JN "colorDepth", $0308
        JN "pixelDepth", $0308
        .byte 0
js_strtab:
        JN "length", $040A
        JN "charAt", N_CHARAT
        JN "indexOf", N_IDXOF
        JN "lastIndexOf", N_LIDX
        JN "substring", N_SUBSTRING
        JN "slice", N_SUBSTRING
        JN "substr", N_SUBSTR
        JN "toUpperCase", N_UPPER
        JN "toLowerCase", N_LOWER
        JN "split", N_SPLIT
        JN "charCodeAt", N_CCODE
        JN "concat", N_CONCAT
        JN "replace", N_REPLACE
        JN "toString", N_TOSTR
        JN "valueOf", N_TOSTR
        JN "trim", N_TRIM
        .byte 0
js_numtab:
        JN "toFixed", N_FIXED
        JN "toString", N_TOSTR
        .byte 0
js_arrtab:
        JN "length", $040B
        JN "join", N_JOIN
        JN "push", N_PUSH
        JN "pop", N_POP
        JN "reverse", N_REV
        JN "toString", N_ATOSTR
        JN "sort", N_TOSTR
        .byte 0
js_datetab:
        JN "getFullYear", N_GFY
        JN "getYear", N_GY
        JN "getMonth", N_GMON
        JN "getDate", N_GDATE
        JN "getDay", N_GDAY
        JN "getHours", N_GHOUR
        JN "getMinutes", N_GMIN
        JN "getSeconds", N_GSEC
        JN "toString", N_DSTR
        JN "toLocaleString", N_DSTR
        JN "toGMTString", N_DSTR
        JN "toUTCString", N_DSTR
        JN "toLocaleDateString", N_DDSTR
        JN "toLocaleTimeString", N_DTSTR
        JN "getTime", N_GTIME
        JN "getTimezoneOffset", N_ZERO
        JN "getMilliseconds", N_ZERO
        .byte 0
js_formstab:
        JN "length", $040C
        .byte 0
js_formtab:
        JN "elements", $0109
        JN "length", $040D
        JN "name", $040E
        JN "action", $040F
        JN "method", $0400
        JN "submit", N_SUBMIT
        JN "reset", N_NOP
        .byte 0
js_elemtab:
        JN "length", $040D
        .byte 0
js_fldtab:
        JN "value", $0410
        JN "defaultValue", $0410
        JN "name", $0411
        JN "checked", $0412
        JN "type", $0413
        JN "form", $0414
        JN "selectedIndex", $0415
        JN "focus", N_NOP
        JN "blur", N_NOP
        JN "select", N_NOP
        JN "click", N_NOP
        .byte 0
js_ctab:
        JN "Date", 1
        JN "Array", 2
        JN "Image", 3
        .byte 0
