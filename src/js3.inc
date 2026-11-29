; ================================================================
; GS/OS95 JavaScript, Teil 3: Ausdruecke und Anweisungen (DB = JS-Bank)
; ================================================================
NMP    = $02B0                  ; Name (Lage, Laenge) fuer Suchen
NML    = $02B2
JTHT   = $02B4                  ; this im Handler
JTHL   = $02B6
JTHH   = $02B8
JCS    = $02BA                  ; Anfang des laufenden Skripts
JSTEPM = 30000                  ; hoechstens so viele Anweisungen je Lauf

; ---------- Variablen ----------
; Name NMP/NML in Eintrag X? C=1
js_vcmp:
        lda a:0,x
        and #$00FF
        sta JT0
        lda NML
        cmp #15
        bcc @l
        lda #15
@l:     cmp JT0
        bne @n
        stx JT1
        ldy #0
@c:     cpy JT0
        bcs @y
        tya
        clc
        adc NMP
        tax
        lda a:0,x
        and #$00FF
        sta JT2
        tya
        clc
        adc JT1
        tax
        lda a:1,x
        and #$00FF
        cmp JT2
        bne @n0
        iny
        bra @c
@y:     ldx JT1
        sec
        rts
@n0:    ldx JT1
@n:     clc
        rts
; Variable NMP/NML suchen -> X = Eintrag, C=1
js_vfind:
        ldx LTOP                ; lokale (nur im laufenden Rahmen)
@l:     cpx LFB
        beq @g
        txa
        sec
        sbc #VE_SZ
        tax
        jsr js_vcmp
        bcc @l
        rts
@g:     ldx #GVAR
@g1:    cpx GTOP
        bcs @no
        jsr js_vcmp
        bcs @y
        txa
        clc
        adc #VE_SZ
        tax
        bra @g1
@y:     rts
@no:    clc
        rts
; neue Variable NMP/NML. A = 0 global, 1 lokal -> X = Eintrag (undefined)
js_vnew:
        cmp #0
        beq @g
        ldx LTOP
        txa
        clc
        adc #VE_SZ
        cmp #LVARE
        bcs @f
        sta LTOP
        bra @set
@g:     ldx GTOP
        txa
        clc
        adc #VE_SZ
        cmp #GVARE
        bcs @f
        sta GTOP
@set:   stx JT1
        lda NML
        cmp #15
        bcc @n
        lda #15
@n:     sep #$20
        sta a:0,x
        rep #$20
        sta JT0
        ldy #0
@c:     cpy JT0
        bcs @e
        tya
        clc
        adc NMP
        tax
        lda a:0,x
        pha
        tya
        clc
        adc JT1
        tax
        pla
        sep #$20
        sta a:1,x
        rep #$20
        iny
        bra @c
@e:     ldx JT1
        stz a:VE_T,x
        stz a:VE_L,x
        stz a:VE_H,x
        rts
@f:     jmp js_fail
; Name des Tokens -> NMP/NML
js_tokname:
        lda JTS
        sta NMP
        lda JTL
        sta NML
        rts
; V in Eintrag X
js_vput:
        lda VT
        sta a:VE_T,x
        lda VL
        sta a:VE_L,x
        lda VH
        sta a:VE_H,x
        rts
; Eintrag X -> V
js_vget:
        lda a:VE_T,x
        sta VT
        lda a:VE_L,x
        sta VL
        lda a:VE_H,x
        sta VH
        rts
; laufender Rahmen: 0 global, 1 lokal
js_scope:
        lda JDEP
        beq @r
        lda #1
@r:     rts

; ---------- Skript ausfuehren: ab JCS bis JEND ----------
js_exec:
        jsr js_hoist
        lda JCS
        jsr js_at
@l:     lda JTK
        beq @e
        jsr js_stmt
        lda JFLOW
        cmp #3
        bne @l
@e:     rts

; Funktionen vorab anlegen (auf oberster Ebene)
js_hoist:
        lda JCS
        jsr js_at
        stz JT7                 ; Klammertiefe
@l:     lda JTK
        beq @e
        cmp #K_LB
        bne @1
        inc JT7
        bra @nx
@1:     cmp #K_RB
        bne @2
        lda JT7
        beq @nx
        dec JT7
        bra @nx
@2:     cmp #K_FUNC
        bne @nx
        lda JT7
        bne @nx
        jsr js_next
        lda JTK
        cmp #K_ID
        bne @l
        jsr js_tokname
        jsr js_next
        lda JTK
        cmp #K_LP
        bne @l
        jsr js_vfind            ; anlegen oder ueberschreiben
        bcs @have
        lda #0
        jsr js_vnew
@have:  lda #T_FUN
        sta a:VE_T,x
        lda JTP
        sta a:VE_L,x
        stz a:VE_H,x
        bra @l
@nx:    jsr js_next
        bra @l
@e:     rts

; ---------- Anweisungen ----------
js_stmt:
        inc JSTEP
        bne @s
        inc JSTEPH
@s:     lda JSTEP
        cmp #JSTEPM
        bcc @s1
        jmp js_fail             ; zu lange (Endlosschleife?)
@s1:    lda JFLOW               ; nach break/return: nur lesen
        beq @go
        inc JSKIP
        jsr @go
        dec JSKIP
        rts
@go:    lda JTK
        cmp #K_VAR
        bcc @expr
        cmp #K_LET+1
        bcs @expr
        sec
        sbc #K_VAR
        asl
        tax
        jmp (js_kwst,x)
@expr:  cmp #K_LB
        bne @e1
        jmp js_block
@e1:    cmp #K_SEMI
        bne @e2
        jmp js_next
@e2:    jsr js_expr
        lda #K_SEMI
        jsr js_opt
        rts

js_kwst:
        .addr js_svar, js_sif, js_expr0, js_swhile, js_sfor, js_sdo, js_sfunc, js_sret
        .addr js_sbrk, js_scont, js_expr0, js_expr0, js_expr0, js_expr0, js_expr0, js_expr0
        .addr js_expr0, js_sswitch, js_expr0, js_expr0, js_stry, js_expr0, js_expr0, js_expr0
        .addr js_expr0, js_svar
js_expr0:
        jsr js_expr
        lda #K_SEMI
        jsr js_opt
        rts

js_block:
        jsr js_next
@l:     lda JTK
        beq @e
        cmp #K_RB
        beq @e
        jsr js_stmt
        bra @l
@e:     lda #K_RB
        jmp js_want

; var a = 1, b;
js_svar:
        jsr js_next
        jsr js_vdecl
        lda #K_SEMI
        jsr js_opt
        rts
js_vdecl:
@l:     lda JTK
        cmp #K_ID
        beq *+5
        jmp js_fail
        jsr js_tokname
        jsr js_next
        lda JSKIP
        bne @sk
        jsr js_scope            ; im eigenen Rahmen schon da?
        sta JT6
        jsr js_vfind
        bcc @new
        lda JT6                 ; lokal gefunden reicht nur lokal
        beq @old
        cpx #LVAR
        bcs @old
@new:   lda JT6
        jsr js_vnew
@old:   phx
        lda JTK
        cmp #K_ASG
        bne @nv
        jsr js_next
        jsr js_assign
        plx
        jsr js_vput
        bra @c
@nv:    plx
        bra @c
@sk:    lda JTK                 ; nur lesen
        cmp #K_ASG
        bne @c
        jsr js_next
        jsr js_assign
@c:     lda #K_COM
        jsr js_opt
        bcs @l
        rts

js_sif: jsr js_next
        lda #K_LP
        jsr js_want
        jsr js_expr
        lda #K_RP
        jsr js_want
        jsr js_truthy
        lda #0
        rol
        ldx JSKIP
        beq *+5
        lda #0
        pha                     ; Bedingung
        cmp #0
        bne @t
        inc JSKIP
        jsr js_stmt
        dec JSKIP
        bra @el
@t:     jsr js_stmt
@el:    lda JTK
        cmp #K_ELSE
        bne @r
        jsr js_next
        pla
        pha
        beq @f
        inc JSKIP
        jsr js_stmt
        dec JSKIP
        bra @r
@f:     jsr js_stmt
@r:     pla
        rts

; Schleifen-Ende: A = Ergebnis: 0 weiter, 1 Schluss
js_lflow:
        lda JFLOW
        beq @w
        cmp #2
        bne @b
        stz JFLOW
@w:     lda #0
        rts
@b:     cmp #1
        bne @x
        stz JFLOW
@x:     lda #1
        rts

js_swhile:
        jsr js_next
        lda JTP
        pha                     ; Lage von '('
@l:     lda #K_LP
        jsr js_want
        jsr js_expr
        lda #K_RP
        jsr js_want
        lda JSKIP
        bne @no
        jsr js_truthy
        bcc @no
        jsr js_stmt
        jsr js_lflow
        bne @x
        pla
        pha
        jsr js_at
        bra @l
@no:    inc JSKIP
        jsr js_stmt
        dec JSKIP
@x:     pla
        rts

js_sdo: jsr js_next
        lda JTP
        pha
@l:     jsr js_stmt
        jsr js_lflow
        sta JT7
        lda #K_WHILE
        jsr js_want
        lda #K_LP
        jsr js_want
        lda JT7
        bne @sk
        jsr js_expr
        lda #K_RP
        jsr js_want
        lda JSKIP
        bne @x
        jsr js_truthy
        bcc @x
        pla
        pha
        jsr js_at
        bra @l
@sk:    inc JSKIP
        jsr js_expr
        dec JSKIP
        lda #K_RP
        jsr js_want
@x:     pla
        lda #K_SEMI
        jsr js_opt
        rts

; for (init; bedingung; schritt) rumpf   (for-in wird nur gelesen)
js_sfor:
        jsr js_next
        lda #K_LP
        jsr js_want
        lda JTK
        cmp #K_SEMI
        beq @c0
        cmp #K_VAR
        beq @v
        cmp #K_LET
        bne @ex
@v:     jsr js_next
        jsr js_vdecl
        bra @in
@ex:    jsr js_expr
@in:    lda JTK                 ; for (x in y): nicht unterstuetzt, ueberlesen
        cmp #K_IN
        bne @c0
        inc JSKIP
        jsr js_next
        jsr js_expr
        lda #K_RP
        jsr js_want
        jsr js_stmt
        dec JSKIP
        rts
@c0:    lda #K_SEMI
        jsr js_want
        lda JTP
        pha                     ; Lage der Bedingung
@l:     pla
        pha
        jsr js_at
        lda #1
        sta JT6
        lda JTK
        cmp #K_SEMI
        beq @c1
        jsr js_expr
        jsr js_truthy
        lda #0
        rol
        sta JT6
@c1:    lda JSKIP
        beq @c2
        stz JT6
@c2:    lda #K_SEMI
        jsr js_want
        lda JTP
        pha                     ; Lage des Schritts
        lda JT6
        pha
        inc JSKIP               ; Schritt ueberlesen
        lda JTK
        cmp #K_RP
        beq @s1
        jsr js_expr
@s1:    lda #K_RP
        jsr js_want
        dec JSKIP
        pla
        bne @body
        inc JSKIP               ; Bedingung falsch: Rumpf lesen, fertig
        jsr js_stmt
        dec JSKIP
        pla
        pla
        rts
@body:  jsr js_stmt
        jsr js_lflow
        beq @st
        pla                     ; break/return: Lage hinter dem Rumpf passt
        pla
        rts
@st:    pla                     ; Schritt ausfuehren
        jsr js_at
        lda JTK
        cmp #K_RP
        beq @l
        jsr js_expr
        bra @l

; function name(...) {...}: schon vorab angelegt (js_hoist) oder lokal
js_sfunc:
        jsr js_next
        lda JTK
        cmp #K_ID
        bne @x
        jsr js_tokname
        jsr js_next
        lda JSKIP
        bne @sk
        lda JDEP                ; in einer Funktion: lokal anlegen
        beq @sk
        jsr js_vfind
        bcc @n
        cpx #LVAR
        bcs @set
@n:     lda #1
        jsr js_vnew
@set:   lda #T_FUN
        sta a:VE_T,x
        lda JTP
        sta a:VE_L,x
        stz a:VE_H,x
@sk:    jmp js_skipfn
@x:     jmp js_fail

; ( ... ) { ... } ueberlesen (nach Klammern)
js_skipfn:
        lda #K_LP
        jsr js_want
        ldx #1
@p:     lda JTK
        beq @f
        cmp #K_LP
        bne @p1
        inx
@p1:    cmp #K_RP
        bne @p2
        dex
        beq @pe
@p2:    phx
        jsr js_next
        plx
        bra @p
@pe:    jsr js_next
        lda JTK
        cmp #K_LB
        bne @f
        jsr js_next
        ldx #1
@b:     lda JTK
        beq @f
        cmp #K_LB
        bne @b1
        inx
@b1:    cmp #K_RB
        bne @b2
        dex
        beq @be
@b2:    phx
        jsr js_next
        plx
        bra @b
@be:    jmp js_next
@f:     jmp js_fail

js_sret:
        jsr js_next
        jsr js_und
        lda JTK
        beq @e
        cmp #K_SEMI
        beq @e
        cmp #K_RB
        beq @e
        lda JNLB
        bne @e
        jsr js_expr
@e:     lda JSKIP
        bne @r
        lda VT
        sta RETT
        lda VL
        sta RETL
        lda VH
        sta RETH
        lda #3
        sta JFLOW
@r:     lda #K_SEMI
        jsr js_opt
        rts
js_sbrk:
        lda #1
        bra js_sbc
js_scont:
        lda #2
js_sbc: ldx JSKIP
        bne @r
        sta JFLOW
@r:     jsr js_next
        lda #K_SEMI
        jsr js_opt
        rts

; switch (x) { case a: ... default: ... }
js_sswitch:
        jsr js_next
        lda #K_LP
        jsr js_want
        jsr js_expr
        lda #K_RP
        jsr js_want
        jsr js_push             ; Wert merken
        lda #K_LB
        jsr js_want
        lda JSKIP
        sta JT7                 ; 0: suchen, 1: Treffer (ausfuehren), 2: fertig
        beq @z
        lda #2
@z:     pha
@l:     lda JTK
        bne *+5
        jmp @e
        cmp #K_RB
        bne *+5
        jmp @e
        cmp #K_CASE
        bne @d
        jsr js_next
        inc JSKIP
        pla
        pha
        bne @c1                 ; schon getroffen/fertig: nur lesen
        dec JSKIP
@c1:    jsr js_expr
        pla
        pha
        bne @c2
        lda VSP                 ; mit dem gemerkten Wert vergleichen
        sec
        sbc #6
        tax
        lda a:0,x
        sta JBT
        lda a:2,x
        sta JBL
        lda a:4,x
        sta JBH
        ldx #1
        jsr js_equal
        bcc @c3
        pla
        lda #1
        pha
        bra @c3
@c2:    dec JSKIP
@c3:    lda #K_COL
        jsr js_want
        bra @l
@d:     cmp #K_DEFLT
        bne @st
        jsr js_next
        lda #K_COL
        jsr js_want
        pla
        bne @d1
        lda #1
@d1:    pha
        bra @l
@st:    pla                     ; Anweisung: nur bei Treffer ausfuehren
        pha
        cmp #1
        beq @run
        inc JSKIP
        jsr js_stmt
        dec JSKIP
        jmp @l
@run:   jsr js_stmt
        lda JFLOW
        cmp #1
        beq *+5
        jmp @l
        stz JFLOW
        pla
        lda #2
        pha
        jmp @l
@e:     pla
        jsr js_popv
        lda #K_RB
        jmp js_want

; try { } catch (e) { } finally { }
js_stry:
        jsr js_next
        jsr js_stmt
        lda JTK
        cmp #K_CATCH
        bne @f
        jsr js_next
        lda #K_LP
        jsr js_want
        jsr js_next             ; Name
        lda #K_RP
        jsr js_want
        inc JSKIP
        jsr js_stmt
        dec JSKIP
@f:     lda JTK
        cmp #K_FINAL
        bne @r
        jsr js_next
        jmp js_stmt
@r:     rts

; ---------- Ausdruecke ----------
js_expr:
        jsr js_assign
@l:     lda JTK
        cmp #K_COM
        bne @r
        jsr js_next
        jsr js_assign
        bra @l
@r:     rts

; Ziel einer Zuweisung auf den CPU-Stapel / zurueck
.macro LVSAVE
        lda LVK
        pha
        lda LVA
        pha
        lda LVT
        pha
        lda LVL
        pha
        lda LVH
        pha
        lda LVN
        pha
        lda LVNL
        pha
        lda LVI
        pha
.endmacro
.macro LVREST
        pla
        sta LVI
        pla
        sta LVNL
        pla
        sta LVN
        pla
        sta LVH
        pla
        sta LVL
        pla
        sta LVT
        pla
        sta LVA
        pla
        sta LVK
.endmacro

js_assign:
        jsr js_cond
        lda JTK
        cmp #K_ASG
        beq @a
        cmp #K_ADDA
        bcc @r
        cmp #K_MODA+1
        bcc @a
@r:     rts
@a:     pha                     ; Operator
        lda LVK
        bne @ok
        lda JSKIP
        bne @ok
        jmp js_fail
@ok:    LVSAVE
        jsr js_next
        jsr js_assign
        LVREST
        pla
        ldx JSKIP
        bne @x
        cmp #K_ASG
        beq @st
        pha                     ; zusammengesetzt: alter Wert op neuer
        jsr js_push
        jsr js_lvget
        lda VT
        sta JBT
        lda VL
        sta JBL
        lda VH
        sta JBH
        jsr js_popv
        pla
        jsr js_binop
@st:    jsr js_lvset
@x:     stz LVK
        rts

; zweistelliger Operator A (Token) auf B, V
js_binop:
        cmp #K_ADDA             ; += .. %= wie + .. %
        bcc @n
        sbc #K_ADDA-K_ADD
@n:     cmp #K_ADD
        bne @1
        jmp js_op_add
@1:     cmp #K_SUB
        bne @2
        jmp js_op_sub
@2:     cmp #K_MUL
        bne @3
        jmp js_op_mul
@3:     cmp #K_DIV
        bne @4
        jmp js_op_div
@4:     jmp js_op_mod

js_cond:
        jsr js_or
        lda JTK
        cmp #K_QM
        beq @q
        rts
@q:     stz LVK
        jsr js_next
        lda JSKIP
        bne @sk
        jsr js_truthy
        bcc @f
        jsr js_assign           ; dann
        jsr js_push
        lda #K_COL
        jsr js_want
        inc JSKIP
        jsr js_assign
        dec JSKIP
        jmp js_popv
@f:     inc JSKIP
        jsr js_assign
        dec JSKIP
        lda #K_COL
        jsr js_want
        jmp js_assign
@sk:    jsr js_assign
        lda #K_COL
        jsr js_want
        jmp js_assign

js_or:  jsr js_and
@l:     lda JTK
        cmp #K_OR
        bne @r
        stz LVK
        jsr js_next
        lda JSKIP
        bne @rd
        jsr js_truthy
        bcc @rd
        jsr js_push             ; links wahr: rechts nur lesen
        inc JSKIP
        jsr js_and
        dec JSKIP
        jsr js_popv
        bra @l
@rd:    jsr js_and
        bra @l
@r:     rts

js_and: jsr js_eq
@l:     lda JTK
        cmp #K_AND
        bne @r
        stz LVK
        jsr js_next
        lda JSKIP
        bne @rd
        jsr js_truthy
        bcs @rd
        jsr js_push             ; links falsch: rechts nur lesen
        inc JSKIP
        jsr js_eq
        dec JSKIP
        jsr js_popv
        bra @l
@rd:    jsr js_eq
        bra @l
@r:     rts

js_eq:  jsr js_rel
@l:     lda JTK
        cmp #K_EQ
        bcc @r
        cmp #K_SNE+1
        bcs @r
        pha
        stz LVK
        jsr js_push
        jsr js_next
        jsr js_rel
        jsr js_popb
        pla
        ldx JSKIP
        bne @l
        pha
        ldx #0
        cmp #K_SEQ
        beq @s
        cmp #K_SNE
        bne @c
@s:     ldx #1
@c:     jsr js_equal
        lda #0
        rol
        tax
        pla
        cmp #K_NE
        txa
        bcc @b
        eor #1                  ; != !==
@b:     jsr js_bool
        bra @l
@r:     rts

js_rel: jsr js_add
@l:     lda JTK
        cmp #K_LT
        bcc @r
        cmp #K_GE+1
        bcs @r
        pha
        stz LVK
        jsr js_push
        jsr js_next
        jsr js_add
        jsr js_popb
        pla
        ldx JSKIP
        bne @l
        sta JT7
        jsr js_cmp
        cmp #2
        beq @f                  ; NaN: immer falsch
        tax
        lda JT7
        cmp #K_LT
        bne @1
        cpx #$FFFF
        beq @t
        bra @f
@1:     cmp #K_LE
        bne @2
        cpx #1
        beq @f
        bra @t
@2:     cmp #K_GT
        bne @3
        cpx #1
        beq @t
        bra @f
@3:     cpx #$FFFF              ; >=
        beq @f
@t:     lda #1
        bra @b
@f:     lda #0
@b:     jsr js_bool
        bra @l
@r:     rts

js_add: jsr js_mul
@l:     lda JTK
        cmp #K_ADD
        beq @o
        cmp #K_SUB
        bne @r
@o:     pha
        stz LVK
        jsr js_push
        jsr js_next
        jsr js_mul
        jsr js_popb
        pla
        ldx JSKIP
        bne @l
        jsr js_binop
        bra @l
@r:     rts

js_mul: jsr js_unary
@l:     lda JTK
        cmp #K_MUL
        bcc @r
        cmp #K_MOD+1
        bcs @r
        pha
        stz LVK
        jsr js_push
        jsr js_next
        jsr js_unary
        jsr js_popb
        pla
        ldx JSKIP
        bne @l
        jsr js_binop
        bra @l
@r:     rts

js_unary:
        lda JTK
        cmp #K_NOT
        bne @1
        jsr js_next
        jsr js_unary
        stz LVK
        lda JSKIP
        beq *+5
        jmp @r
        jsr js_truthy
        lda #0
        rol
        eor #1
        jmp js_bool
@1:     cmp #K_SUB
        bne @2
        jsr js_next
        jsr js_unary
        stz LVK
        lda JSKIP
        bne @r
        jsr js_tonum
        jsr js_isnan
        bcs @r
        jmp js_negv
@2:     cmp #K_ADD
        bne @3
        jsr js_next
        jsr js_unary
        stz LVK
        lda JSKIP
        bne @r
        jmp js_tonum
@3:     cmp #K_TYPEOF
        bne @4
        jsr js_next
        jsr js_unary
        stz LVK
        lda JSKIP
        bne @r
        jmp js_typeof
@4:     cmp #K_VOID
        beq @5
        cmp #K_DEL
        bne @6
@5:     jsr js_next
        jsr js_unary
        stz LVK
        jmp js_und
@6:     cmp #K_INC
        beq @7
        cmp #K_DEC
        bne @8
@7:     pha                     ; ++x / --x
        jsr js_next
        jsr js_unary
        pla
        ldx JSKIP
        bne @r
        ldx LVK
        bne @9
        jmp js_fail
@9:     jsr js_incdec
        jsr js_lvset
        stz LVK
        rts
@8:     jmp js_postfix
@r:     rts
; V (Zahl) +/- 1, A = K_INC/K_DEC
js_incdec:
        pha
        jsr js_tonum
        jsr js_isnan
        pla
        bcs @r
        cmp #K_INC
        bne @d
        lda VL
        clc
        adc #1000
        sta VL
        lda VH
        adc #0
        sta VH
@r:     rts
@d:     lda VL
        sec
        sbc #1000
        sta VL
        lda VH
        sbc #0
        sta VH
        rts

js_typeof:
        lda VT
        asl
        tax
        LDALX js_tytab
        jmp js_x6str
js_tytab:
        .addr js_t_und, js_t_num, js_t_str, js_t_boo, js_t_obj, js_t_obj, js_t_fun, js_t_fun

; ---------- Nachgestellt: .name, [i], (args), ++ ----------
js_postfix:
        jsr js_primary
@l:     lda JTK
        cmp #K_DOT
        bne @1
        jsr js_next
        lda JTK
        cmp #K_ID
        beq @nm
        cmp #K_VAR
        bcs @nm
        jmp js_fail
@nm:    jsr js_tokname          ; (auch Schluesselwoerter als Namen)
        jsr js_next
        lda JTK
        cmp #K_LP
        beq @mcall
        lda JSKIP
        bne @l
        lda #2                  ; Ziel: Eigenschaft
        sta LVK
        lda VT
        sta LVT
        sta JBT
        lda VL
        sta LVL
        sta JBL
        lda VH
        sta LVH
        sta JBH
        lda NMP
        sta LVN
        lda NML
        sta LVNL
        jsr js_getprop
        bra @l
@mcall: jsr js_push             ; this
        lda JSKIP
        bne @mc1
        lda VT
        sta JBT
        lda VL
        sta JBL
        lda VH
        sta JBH
        jsr js_getprop
@mc1:   jsr js_call
        jmp @l
@1:     cmp #K_LS
        bne @2
        jsr js_push             ; Empfaenger
        jsr js_next
        jsr js_expr
        lda #K_RS
        jsr js_want
        lda VT                  ; Index merken
        sta LVN
        lda VL
        sta LVNL
        lda VH
        sta LVI
        jsr js_popb
        lda JSKIP
        beq *+5
        jmp @l
        lda #3
        sta LVK
        lda JBT
        sta LVT
        lda JBL
        sta LVL
        lda JBH
        sta LVH
        jsr js_getidx
        jmp @l
@2:     cmp #K_LP
        bne @3
        lda VT                  ; Aufruf ohne Empfaenger: this = window
        pha
        lda VL
        pha
        lda VH
        pha
        lda #T_OBJ
        sta VT
        lda #JO_WIN
        sta VL
        stz VH
        jsr js_push
        pla
        sta VH
        pla
        sta VL
        pla
        sta VT
        jsr js_call
        jmp @l
@3:     cmp #K_INC
        beq @4
        cmp #K_DEC
        bne @r
@4:     ldx JNLB                ; x++ nur in derselben Zeile
        bne @r
        pha
        jsr js_next
        pla
        ldx JSKIP
        bne @x
        ldx LVK
        bne @5
        jmp js_fail
@5:     pha
        jsr js_tonum
        jsr js_push             ; alter Wert ist das Ergebnis
        pla
        jsr js_incdec
        jsr js_lvset
        jsr js_popv
@x:     stz LVK
@r:     rts

; Aufruf: V = Funktion, this liegt oben auf dem Wertestapel; Token '('
js_call:
        stz LVK
        jsr js_push             ; Funktion
        lda VSP
        pha                     ; Anfang der Werte
        jsr js_next
        stz JARGN
@a:     lda JTK
        cmp #K_RP
        beq @ae
        cmp #K_EOF
        bne *+5
        jmp js_fail
        lda JARGN
        pha
        jsr js_assign
        jsr js_push
        pla
        inc a
        sta JARGN
        lda #K_COM
        jsr js_opt
        bra @a
@ae:    jsr js_next
        pla
        pha
        sta JT0                 ; Anfang der Werte
        lda JSKIP
        bne @drop
        lda JT0                 ; Funktion (6 Bytes darunter)
        sec
        sbc #6
        tax
        lda a:0,x
        cmp #T_FUN
        bne @n1
        lda a:2,x
        sta JFNP
        jsr js_callfn
        bra @drop
@n1:    cmp #T_NAT
        bne @n2
        lda a:2,x
        jsr js_native
        bra @drop
@n2:    jsr js_und              ; keine Funktion: nichts tun
@drop:  pla                     ; Werte, Funktion und this weg
        sec
        sbc #12
        sta VSP
        lda JSKIP
        beq @r
        jsr js_und
@r:     stz LVK
        rts

; eigene Funktion: Lage JFNP, Werte ab JT0 (JARGN Stueck)
js_callfn:
        lda JDEP
        cmp #24
        bcc @ok
        jmp js_fail
@ok:    inc JDEP
        lda JT0                 ; (wird gebraucht, nachdem Aufrufe JT0 aendern)
        pha
        lda JTP                 ; Rueckkehr
        pha
        lda LFB
        pha
        lda LTOP
        sta LFB
        lda JTHT                ; this des Aufrufers
        pha
        lda JTHL
        pha
        lda JTHH
        pha
        lda JT0                 ; neues this (12 Bytes unter den Werten)
        sec
        sbc #12
        tax
        lda a:0,x
        sta JTHT
        lda a:2,x
        sta JTHL
        lda a:4,x
        sta JTHH
        lda JT0
        sta JT5                 ; naechster Wert
        lda JARGN
        sta JT6                 ; noch so viele
        lda JFNP
        jsr js_at
        lda #K_LP
        jsr js_want
@p:     lda JTK
        cmp #K_ID
        bne @pe
        jsr js_tokname
        lda #1
        jsr js_vnew
        lda JT6
        beq @pu
        phx
        ldx JT5
        lda a:0,x
        sta VT
        lda a:2,x
        sta VL
        lda a:4,x
        sta VH
        plx
        jsr js_vput
        lda JT5
        clc
        adc #6
        sta JT5
        dec JT6
@pu:    jsr js_next
        lda #K_COM
        jsr js_opt
        bra @p
@pe:    lda #K_RP
        jsr js_want
        lda #K_LB
        cmp JTK
        beq *+5
        jmp js_fail
        jsr js_next
@b:     lda JTK
        beq @be
        cmp #K_RB
        beq @be
        jsr js_stmt
        bra @b
@be:    jsr js_und
        lda JFLOW
        cmp #3
        bne @nr
        lda RETT
        sta VT
        lda RETL
        sta VL
        lda RETH
        sta VH
@nr:    stz JFLOW
        pla
        sta JTHH
        pla
        sta JTHL
        pla
        sta JTHT
        lda LFB
        sta LTOP
        pla
        sta LFB
        pla
        jsr js_at_keep          ; Rueckkehr, V bleibt
        pla
        sta JT0
        dec JDEP
        rts
; js_at, aber V nicht anfassen (js_at aendert V nicht)
js_at_keep:
        jmp js_at

; ---------- Einfache Ausdruecke ----------
js_primary:
        stz LVK
        lda JTK
        cmp #K_NUM
        bne @1
        lda JTNL
        sta VL
        lda JTNH
        sta VH
        lda #T_NUM
        sta VT
        jmp js_next
@1:     cmp #K_STR
        bne @2
        lda JSKIP
        bne @1s
        jsr js_tokstr
@1s:    jmp js_next
@2:     cmp #K_ID
        bne @3
        jmp js_pid
@3:     cmp #K_LP
        bne @4
        jsr js_next
        jsr js_expr
        stz LVK
        lda #K_RP
        jmp js_want
@4:     cmp #K_TRUE
        bne @5
        lda #1
        bra @tf
@5:     cmp #K_FALSE
        bne @6
        lda #0
@tf:    jsr js_bool
        jmp js_next
@6:     cmp #K_NULL
        bne @7
        lda #T_NULL
        sta VT
        stz VL
        stz VH
        jmp js_next
@7:     cmp #K_THIS
        bne @8
        lda JTHT
        sta VT
        lda JTHL
        sta VL
        lda JTHH
        sta VH
        jmp js_next
@8:     cmp #K_LS
        bne @9
        jmp js_arrlit
@9:     cmp #K_LB
        bne @10
        jmp js_objlit
@10:    cmp #K_FUNC
        bne @11
        jsr js_next             ; function [name] (...) {...}
        lda JTK
        cmp #K_ID
        bne @f1
        jsr js_next
@f1:    lda #T_FUN
        sta VT
        lda JTP
        sta VL
        stz VH
        lda VL
        pha
        jsr js_skipfn
        pla
        sta VL
        lda #T_FUN
        sta VT
        stz VH
        rts
@11:    cmp #K_NEW
        bne @12
        jmp js_new
@12:    jmp js_fail

; Name: Variable, eingebautes Objekt oder unbekannt
js_pid: jsr js_tokname
        jsr js_next
        lda JSKIP
        beq @g
        rts
@g:     jsr js_vfind
        bcc @b
        stx LVA
        lda #1
        sta LVK
        jmp js_vget
@b:     lda #4                  ; unbekannt: Zuweisung legt global an
        sta LVK
        lda NMP
        sta LVN
        lda NML
        sta LVNL
        jmp js_global           ; eingebaute Namen (sonst undefined)

; [a, b, c]
js_arrlit:
        jsr js_next
        lda JSKIP
        bne @sk
        lda #0
        jsr js_newarr
        jsr js_push
@l:     lda JTK
        cmp #K_RS
        beq @e
        cmp #K_EOF
        bne *+5
        jmp js_fail
        jsr js_assign
        jsr js_arrpush          ; V an das Feld oben auf dem Stapel
        lda #K_COM
        jsr js_opt
        bra @l
@e:     jsr js_next
        jsr js_popv
        stz LVK
        rts
@sk:    lda JTK
        cmp #K_RS
        beq @se
        cmp #K_EOF
        bne *+5
        jmp js_fail
        jsr js_assign
        lda #K_COM
        jsr js_opt
        bra @sk
@se:    jmp js_next

; { name: wert, ... } -> Platzhalter-Objekt
js_objlit:
        jsr js_next
        inc JSKIP
@l:     lda JTK
        cmp #K_RB
        beq @e
        cmp #K_EOF
        bne *+5
        jmp js_fail
        jsr js_next             ; Name
        lda #K_COL
        jsr js_want
        jsr js_assign
        lda #K_COM
        jsr js_opt
        bra @l
@e:     dec JSKIP
        jsr js_next
        lda #T_OBJ
        sta VT
        lda #JO_DUMMY
        sta VL
        stz VH
        stz LVK
        rts

; new Name(...)
js_new: jsr js_next
        lda JTK
        cmp #K_ID
        beq *+5
        jmp js_fail
        jsr js_tokname
        jsr js_next
        lda NMP                 ; Name merken (Argumente koennen ihn ueberschreiben)
        pha
        lda NML
        pha
        lda JTK
        cmp #K_LP
        bne @noa
        lda #T_UND              ; wie ein Aufruf: this, Funktion, Werte
        sta VT
        jsr js_push
        jsr js_push
        lda VSP
        pha
        jsr js_next
        stz JARGN
@a:     lda JTK
        cmp #K_RP
        beq @ae
        cmp #K_EOF
        bne *+5
        jmp js_fail
        lda JARGN
        pha
        jsr js_assign
        jsr js_push
        pla
        inc a
        sta JARGN
        lda #K_COM
        jsr js_opt
        bra @a
@ae:    jsr js_next
        pla
        sta JT0
        bra @mk
@noa:   lda VSP
        clc
        adc #12
        sta VSP
        sta JT0
        stz JARGN
@mk:    pla
        sta NML
        pla
        sta NMP
        lda JT0
        pha
        sta JAB
        lda JSKIP
        bne @sk
        jsr js_ctor             ; nach Name bauen
@sk:    pla
        sec
        sbc #12
        sta VSP
        stz LVK
        rts
