; ================================================================
; GS/OS95 JavaScript, Teil 6: Anschluss an den Browser (Bank X6)
; Einspruenge kommen mit DB = Hauptbank (JSLF) und enden mit rtl.
;   xf_js_page   neue Seite (h2t_init)
;   xf_js_clr    Tag beginnt (h_attrs)
;   xf_js_atgt   Attribut beginnt (at_target): onclick/onsubmit/onload,
;                name bei <form>, src bei <script>   (Y bleibt)
;   xf_js_tagend Tag-Attribute fertig (vor ho_*)
;   xf_js_cap    Zeichen eines <script> (h_skip)
;   xf_js_end    </script>: ausfuehren, Ausgabe in die Seite
;   xf_js_lclick Link "javascript:..." angeklickt
;   xf_js_btn    Knopf angeklickt (onclick)
;   xf_js_fsub   Formular wird abgeschickt (onsubmit)
;   xf_js_done   Seite fertig (onload, Weiterleitung)
; Die Seitenbank wird immer ueber [PSRC] erreicht (PSRC = NWB:0000).
; Hilfswerte JSON..JSNS liegen in der Hauptbank (nur bei DB = Hauptbank),
; J6* in der JS-Bank (nur bei DB = JS-Bank).
; Ergebnis fuer den Browser (A): 0 nichts, 1 WB_HREF laden, 2 zurueck,
; 3 neu laden, 4 neu zeichnen, 5 Formular des Felds X abschicken
; ================================================================
JSA_H  = $F600                  ; Handler-Code (Laenge + 250)
JSA_N  = $F700                  ; Name des Formulars (Laenge + 60)
J6TL   = $0340                  ; this fuer den naechsten Lauf (Art, Nummer)
J6TH   = $0342
J6X    = $0344                  ; Schnipsel: Anfang, Ende
J6Y    = $0346
J6N    = $0348
J6C    = $034A
J6P    = $034C
J6W    = $034E
J6V    = $0350

; Hauptbank-Werte in die JS-Bank holen, DB = JS-Bank (X, Y bleiben)
.macro JSENTER
        phb
        lda NWB
        pha
        lda HNF
        pha
        lda HNFLD
        pha
        JSDB
        pla
        sta JNFLD
        pla
        sta JNFRM
        pla
        sta JWB
.endmacro

; ---------- Lauf: Code JCS..JEND (DB = JS-Bank). C=1 Fehler ----------
js_go:  lda PDST                ; PDST zeigt fuer den Interpreter auf die Seite
        pha
        lda PDST+2
        pha
        stz PDST
        lda JWB
        sta PDST+2
        stz JERR
        stz JSTEP
        stz JSTEPH
        stz JFLOW
        stz JSKIP
        stz JDEP
        lda #VSTK
        sta VSP
        lda #LVAR
        sta LTOP
        sta LFB
        lda #T_OBJ
        sta JTHT
        lda J6TL
        sta JTHL
        lda J6TH
        sta JTHH
        lda #JO_WIN              ; naechstes Mal wieder window
        sta J6TL
        stz J6TH
        stz RETT
        jsr js_gocall           ; (js_fail kehrt hierher zurueck)
        pla
        sta PDST+2
        pla
        sta PDST
        lda JERR
        cmp #1
        rts
js_gocall:
        tsx
        stx JSAVS
        jmp js_exec

; ---------- neue Seite ----------
xf_js_page:
        jsr js7_page0
        stz JSUSE
        stz JSON
        stz JSCAP
        stz JSGO
        stz JSNS
        jsr js_mem
        bcc @g
        rtl
@g:     lda #1
        sta JSON
        JSENTER
        jsr js_reset
        jsr js7_reset
        lda #1
        sta JLOAD
        lda #JO_WIN
        sta J6TL
        stz J6TH
        ldx #JONL+4-JFNAME-2    ; Namen, onsubmit, onclick, onload leeren
@z:     stz JFNAME,x
        dex
        dex
        bpl @z
        plb
        rtl

; ---------- Tag beginnt: Puffer leeren ----------
xf_js_clr:
        jsr bro_clr
        lda JSON
        beq @r
        stz JSRCF
        phy
        lda #0
        ldy #JSA_H
        sep #$20
        sta [PSRC],y
        ldy #JSA_N
        sta [PSRC],y
        ldy #JSA_O
        sta [PSRC],y
        ldy #JSA_U
        sta [PSRC],y
        rep #$20
        ply
@r:     rtl

; ---------- Attribut: C=1 -> Wert in unseren Puffer (Y bleibt) ----------
xf_js_atgt:
        jsr bro_atgt            ; border, align
        bcc *+3
        rtl
        lda JSON
        bne @g
        clc
        rtl
@g:     phy
        lda ANAME
        and #$00FF
        cmp #7
        bne @a2
        lda ANAME+1             ; "onclick"
        cmp #$6E6F
        beq *+5
        jmp @no
        lda ANAME+3
        cmp #$6C63
        beq *+5
        jmp @no
        lda ANAME+5
        cmp #$6369
        beq *+5
        jmp @no
        bra @h
@a2:    cmp #8                  ; "onsubmit"
        bne @a3
        lda ANAME+1
        cmp #$6E6F
        beq *+5
        jmp @no
        lda ANAME+3
        cmp #$7573
        beq *+5
        jmp @no
        lda ANAME+5
        cmp #$6D62
        beq *+5
        jmp @no
        bra @h
@a3:    cmp #6                  ; "onload"
        bne @a4
        lda ANAME+1
        cmp #$6E6F
        beq *+5
        jmp @no
        lda ANAME+3
        cmp #$6F6C
        beq *+5
        jmp @no
        lda ANAME+5
        cmp #$6461
        beq *+5
        jmp @no
@h:     lda #JSA_H
        ldx #250
        jmp @set
@a4:    cmp #4                  ; "name" bei <form> und <img>
        beq *+5
        jmp @a5
        lda ANAME+1
        cmp #$616E
        beq *+5
        jmp @no
        lda ANAME+3
        cmp #$656D
        beq *+5
        jmp @no
@nm:    ldx #js_tg_form
        jsr js_istag
        bcs @nm2
        ldx #js_tg_img
        jsr js_istag
        bcs *+5
        jmp @no
@nm2:   lda #JSA_N
        ldx #60
        bra @set
@a6:    cmp #2                  ; "id" bei <img>
        bne @a7
        lda ANAME+1
        cmp #$6469
        bne @no
        ldx #js_tg_img
        jsr js_istag
        bcc @no
        bra @nm2
@a7:    cmp #11                 ; "onmouseover" / "onmouseout"
        beq @a8
        cmp #10
        bne @no
@a8:    lda ANAME+1
        cmp #$6E6F
        bne @no
        lda ANAME+3
        cmp #$6F6D
        bne @no
        lda ANAME+5
        cmp #$7375
        bne @no
        lda ANAME
        and #$00FF
        cmp #11
        bne @a9
        lda #JSA_O
        ldx #90
        bra @set
@a9:    lda #JSA_U
        ldx #90
        bra @set
@a5:    cmp #3                  ; "src" bei <script>
        bne @a6
        lda ANAME+1
        cmp #$7273
        bne @no
        lda ANAME+3
        and #$00FF
        cmp #'c'
        bne @no
        ldx #js_tg_script
        jsr js_istag
        bcc @no
        lda #1
        sta JSRCF
@no:    ply
        clc
        rtl
@set:   sta UTGT
        stx UMAX
        tay
        lda #0
        sep #$20
        sta [PSRC],y
        rep #$20
        ply
        sec
        rtl

; Tag-Name (TNAME: Laenge + Zeichen, klein) gleich Text an X (X6)? C=1
js_istag:
        stx JSX
        jsr js_x6bm
        sta JSN
        lda TNAME
        and #$00FF
        cmp JSN
        bne @n
        ldy #0
@c:     cpy JSN
        bcs @y
        tya
        sec
        adc JSX
        tax
        jsr js_x6bm
        sta JSC
        lda TNAME+1,y
        and #$00FF
        cmp JSC
        bne @n
        iny
        bra @c
@y:     sec
        rts
@n:     clc
        rts
; Byte aus X6 an X (gleich welche DB; Y bleibt)
js_x6bm:
        phb
        phk
        plb
        lda a:0,x
        plb
        and #$00FF
        rts
js_tg_form:   .byte 4,"form"
js_tg_script: .byte 6,"script"
js_tg_a:      .byte 1,"a"
js_tg_body:   .byte 4,"body"
js_tg_input:  .byte 5,"input"
js_tg_button: .byte 6,"button"
js_tg_nos:    .byte 8,"noscript"
js_t_jsp:     .byte 11,"javascript:"
js_t_sub:     .byte 6,"submit"

; ---------- Tag fertig (DB = Hauptbank) ----------
xf_js_tagend:
        jsr bro_tag             ; marquee, blink, border, align
        lda JSON
        beq @r
        lda HCL                 ; End-Tags nicht
        bne @r
        ldx #js_tg_script
        jsr js_istag
        bcc @1
        lda JSRCF               ; <script src=...>: wird nicht geladen
        ora HSC
        bne @r
        lda #1
        sta JSCAP
        JSENTER
        lda JEND
        sta JCS
        plb
@r:     rtl
@1:     ldx #js_tg_nos          ; <noscript>: Inhalt ueberspringen
        jsr js_istag
        bcc @1b
        lda HSC
        bne @r
        stz SKDEP
        lda #1
        sta HSKIP
        ldx #10
@sk:    lda TNAME,x
        sta SKNAME,x
        dex
        dex
        bpl @sk
        rtl
@1b:    jsr js7_tag             ; Maus-Handler bei <a>, <img> eintragen
        ldy #JSA_H              ; ab hier nur mit Handler/Name
        lda [PSRC],y
        and #$00FF
        sta JSHL
        ldx #js_tg_a
        jsr js_istag
        bcc @2
        lda JSHL
        bne @a1
        ldy #WB_HREF+1          ; href="javascript:...": Seite braucht JS
        lda [PSRC],y
        ora #$2020
        cmp #$616A              ; "ja"
        bne @r
        ldy #WB_HREF+3
        lda [PSRC],y
        ora #$2020
        cmp #$6176              ; "va"
        bne @r
        lda #1
        sta JSUSE
        rtl
@a1:    jmp js_relink
@2:     ldx #js_tg_form
        jsr js_istag
        bcc @3
        jmp js_form
@3:     ldx #js_tg_body
        jsr js_istag
        bcc @4
        lda JSHL
        beq @r
        jsr js_snip             ; onload
        JSENTER
        lda J6X
        sta JONL
        lda J6Y
        sta JONL+2
        plb
        rtl
@4:     lda JSHL
        bne *+5
        jmp @r
        ldx #js_tg_input
        jsr js_istag
        bcs @5
        ldx #js_tg_button
        jsr js_istag
        bcs *+5
        jmp @r
@5:     jmp js_btnreg

; Handler-Text (JSA_H, Laenge JSHL) an den Quelltext haengen
; -> J6X Anfang, J6Y Ende (in der JS-Bank). Aufruf mit DB = Hauptbank.
js_snip:
        lda #1
        sta JSUSE
        ldx JSHL
        JSENTER
        stx J6N
        lda JEND
        sta J6X
        ldy #0
@l:     cpy J6N
        bcs @e
        ldx JEND
        cpx #JSRCE-2
        bcs @e
        phy
        tya
        clc
        adc #JSA_H+1
        tay
        lda [PSRC],y
        ply
        sep #$20
        sta a:0,x
        rep #$20
        inc JEND
        iny
        bra @l
@e:     ldx JEND                ; Trenner
        lda #';'
        sep #$20
        sta a:0,x
        rep #$20
        inc JEND
        lda JEND
        sta J6Y
        plb
        rts

; <a onclick="..." href="x">: Ziel wird "javascript:<code>" $1F "x"
js_relink:
        lda #1
        sta JSUSE
        ldy #WB_HREF
        lda [PSRC],y
        and #$00FF
        sta JSN                 ; alte Laenge
        clc
        adc JSHL
        adc #12
        cmp #191
        bcc @ok
        rtl                     ; passt nicht: nur href
@ok:    sta JSC                 ; neue Laenge
        ldx JSN                 ; altes Ziel nach hinten schieben
@m:     cpx #0
        beq @md
        dex
        txa
        clc
        adc #WB_HREF+1
        tay
        lda [PSRC],y
        pha
        txa
        clc
        adc #WB_HREF+1+12
        adc JSHL
        tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
        bra @m
@md:    ldx #0                  ; "javascript:"
@p:     cpx #11
        bcs @pc
        phx
        txa
        clc
        adc #js_t_jsp+1
        tax
        jsr js_x6bm
        plx
        pha
        txa
        clc
        adc #WB_HREF+1
        tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
        inx
        bra @p
@pc:    ldx #0                  ; Code
@c:     cpx JSHL
        bcs @ce
        txa
        clc
        adc #JSA_H+1
        tay
        lda [PSRC],y
        pha
        txa
        clc
        adc #WB_HREF+1+11
        tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
        inx
        bra @c
@ce:    txa                     ; Trenner $1F
        clc
        adc #WB_HREF+1+11
        tay
        lda #$1F
        sep #$20
        sta [PSRC],y
        ldy #WB_HREF
        lda JSC
        sta [PSRC],y
        rep #$20
        rtl

; <form name=... onsubmit=...>: fuer Formular HNF merken
js_form:
        lda HNF
        cmp #4
        bcc *+3
        rtl
        sta JSFX
        ldy #JSA_N
        lda [PSRC],y
        and #$00FF
        beq @s                  ; kein Name
        tax
        ldy JSFX
        JSENTER
        sty J6P
        stx J6N
        txa
        jsr js_snew             ; Heap-Text
        sta J6C
        ldy #0
@n:     cpy J6N
        bcs @ne
        phy
        tya
        clc
        adc #JSA_N+1
        tay
        lda [PSRC],y
        ply
        pha
        tya
        clc
        adc J6C
        tax
        pla
        sep #$20
        sta a:2,x
        rep #$20
        iny
        bra @n
@ne:    lda J6P
        asl
        tax
        lda J6C
        sta JFNAME,x
        plb
@s:     lda JSHL                ; onsubmit
        beq @r
        jsr js_snip
        ldy JSFX
        JSENTER
        tya
        asl
        asl
        tax
        lda J6X
        sta JFSUB,x
        lda J6Y
        sta JFSUB+2,x
        plb
@r:     rtl

; <input/button onclick=...>: fuer das naechste Feld (HNFLD) merken;
; type=button wird ein Knopf (submit), der nur den Code ausfuehrt.
; Ausserhalb eines Formulars wird eines aufgemacht (sonst kein Feld).
js_btnreg:
        lda HNFLD
        cmp #14
        bcc *+3
        rtl
        sta JSFX
        lda HFORM
        cmp #$FF
        bne @hf
        lda HNF                 ; Ersatz-Formular (GET, ohne Ziel)
        cmp #4
        bcc *+3
        rtl
        sta HFORM
        inc HNF
        ldx #132
        CALL gmul
        clc
        adc #WB_FRM
        tay
        lda #0
        sep #$20
        sta [PSRC],y
        iny
        sta [PSRC],y
        rep #$20
@hf:    stz JSC                 ; 1 = nur Code (kein Absenden)
        ldy #WB_ITYP
        lda [PSRC],y
        and #$00FF
        beq @t
        ldy #WB_ITYP+1
        lda [PSRC],y
        ora #$2020
        cmp #$7562              ; "bu"tton
        beq @bt
        cmp #$6572              ; "re"set: nichts absenden
        bne @t
@bt:    lda #1
        sta JSC
        ldy #WB_ITYP            ; -> "submit", damit ein Knopf erscheint
        lda #6
        sep #$20
        sta [PSRC],y
        rep #$20
        ldx #0
@w:     phx
        txa
        clc
        adc #js_t_sub+1
        tax
        jsr js_x6bm
        plx
        pha
        txa
        clc
        adc #WB_ITYP+1
        tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
        inx
        cpx #6
        bcc @w
@t:     jsr js_snip
        ldx JSFX
        ldy JSC
        JSENTER
        txa
        asl
        asl
        tax
        lda J6X
        sta JFCLK,x
        lda J6Y
        cpy #0
        beq @t2
        ora #$8000              ; Merker "nur Code"
@t2:    sta JFCLK+2,x
        plb
        rtl

; ---------- Zeichen A eines Skripts ----------
xf_js_cap:
        phb
        pha
        JSDB
        pla
        ldx JEND
        cpx #JSRCE-2
        bcs @r
        sep #$20
        sta a:0,x
        rep #$20
        inc JEND
@r:     plb
        rtl

; ---------- </script>: ausfuehren, Ausgabe bei HR einsetzen ----------
xf_js_end:
        stz JSCAP
        JSENTER
        lda #1
        sta JLOAD
        lda #JOUT
        sta OTOP
        ldx JEND                ; Zeilenende als Trenner
        lda #$0A
        sep #$20
        sta a:0,x
        rep #$20
        inc JEND
        stz JNAV
        jsr js_go
        lda JEND                ; naechstes Skript ab hier
        sta JCS
        lda OTOP
        sec
        sbc #JOUT
        tax
        plb
        stx JSN
        txa
        beq @r
        jsr js_insert
@r:     rtl

; JSN Bytes aus JOUT bei HR in die Rohdaten einfuegen (DB = Hauptbank)
js_insert:
        lda #$8000              ; Platz bis zum Ende des Rohpuffers
        sec
        sbc WPTR
        bcs *+5
        jmp @r
        cmp JSN
        bcs @k
        sta JSN
@k:     lda JSN
        beq @r
        ldx WPTR                ; [HR, WPTR) um JSN nach hinten
@m:     cpx HR
        beq @md
        bcc @md
        dex
        txy
        lda [PSRC],y
        pha
        txa
        clc
        adc JSN
        tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
        bra @m
@md:    lda PDST                ; Ausgabe aus der JS-Bank holen
        pha
        lda PDST+2
        pha
        stz PDST
        LDAL QJBANK
        sta PDST+2
        ldx #0
@c:     cpx JSN
        bcs @ce
        txa
        clc
        adc #JOUT
        tay
        lda [PDST],y
        pha
        txa
        clc
        adc HR
        tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
        inx
        bra @c
@ce:    pla
        sta PDST+2
        pla
        sta PDST
        lda HE
        clc
        adc JSN
        sta HE
        lda WPTR
        clc
        adc JSN
        sta WPTR
        lda HMORE
        beq @r
        lda PFHE
        clc
        adc JSN
        sta PFHE
@r:     rts

; ---------- Schnipsel J6X..J6Y ausfuehren (DB = JS-Bank) ----------
; -> JRES: 1 bei "return false"
js_runsnip:
        lda JEND
        pha
        lda JCS
        pha
        lda J6Y                 ; Schnipsel ans Ende kopieren (alles davor
        and #$7FFF              ; bleibt lesbar, z. B. spaetere Funktionen)
        sta J6V
        lda JEND
        sta JCS
        ldx J6X
@cp:    cpx J6V
        bcs @cd
        ldy JEND
        cpy #JSRCE-2
        bcs @cd
        lda a:0,x
        sep #$20
        sta a:0,y
        rep #$20
        inc JEND
        inx
        bra @cp
@cd:    stz JNAV
        stz JDIRTY
        stz JLOAD
        jsr js_go
        stz JRES
        lda JFLOW               ; return false?
        cmp #3
        bne @n
        lda RETT
        cmp #T_BOOL
        bne @n
        lda RETL
        bne @n
        inc JRES
@n:     pla
        sta JCS
        pla
        sta JEND
        rts

; Ergebnis eines Laufs fuer den Browser (DB = JS-Bank) -> A, X
js_after:
        lda JNAV
        cmp #1
        bne @2
        lda JNAVS               ; Ziel nach WB_HREF
        jsr js_tohref
        lda #1
        rts
@2:     cmp #2
        beq @r
        cmp #3
        beq @r
        cmp #4
        bne @d
        lda JNAVS               ; erstes Feld des Formulars
        ldx #0
        jsr js_fldbyidx
        lda VT
        cmp #T_OBJ
        bne @d
        ldx VH
        lda #5
        rts
@d:     lda JDIRTY
        beq @z
        lda #4
@r:     rts
@z:     lda #0
        rts
; Heap-Text an Lage A (JS-Bank) nach WB_HREF (Seitenbank)
js_tohref:
        sta J6C
        tax
        lda a:0,x
        cmp #191
        bcc @k
        lda #190
@k:     sta J6N
        ldy #WB_HREF
        sep #$20
        sta [PSRC],y
        rep #$20
        ldy #0
@l:     cpy J6N
        bcs @e
        tya
        clc
        adc J6C
        tax
        lda a:2,x
        phy
        pha
        tya
        clc
        adc #WB_HREF+1
        tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
        ply
        iny
        bra @l
@e:     rts

; ---------- Link angeklickt (Ziel in WB_HREF) ----------
; C=0: kein JavaScript-Link. C=1: A = Ergebnis (bei 1 steht in WB_HREF
; das neue Ziel bzw. das href eines onclick-Links)
xf_js_lclick:
        ldy #WB_HREF            ; "javascript:" vorne?
        lda [PSRC],y
        and #$00FF
        cmp #11
        bcc @no
        sta JSN
        ldx #0
@c:     cpx #11
        bcs @y
        txa
        clc
        adc #WB_HREF+1
        tay
        lda [PSRC],y
        and #$00FF
        cmp #'A'
        bcc @c1
        cmp #'Z'+1
        bcs @c1
        ora #$20
@c1:    sta JSC
        phx
        txa
        clc
        adc #js_t_jsp+1
        tax
        jsr js_x6bm
        plx
        cmp JSC
        bne @no
        inx
        bra @c
@no:    clc
        rtl
@y:     lda JSON
        bne @g
        lda #0                  ; JavaScript aus: nichts tun
        sec
        rtl
@g:     stz JSX                 ; Lage des href-Teils (0 = keiner)
        ldy JSN
        JSENTER
        sty J6N
        stz J6P
        lda JEND
        sta J6X
        ldy #11                 ; Code bis $1F an den Quelltext
@l:     cpy J6N
        bcs @e
        phy
        tya
        clc
        adc #WB_HREF+1
        tay
        lda [PSRC],y
        ply
        and #$00FF
        cmp #$1F
        beq @h
        ldx JEND
        cpx #JSRCE-2
        bcs @nx
        sep #$20
        sta a:0,x
        rep #$20
        inc JEND
@nx:    iny
        bra @l
@h:     iny                     ; href ab Y
        sty J6P
@e:     ldx JEND
        lda #';'
        sep #$20
        sta a:0,x
        rep #$20
        inc JEND
        lda JEND
        sta J6Y
        jsr js_runsnip
        lda J6X                 ; Schnipsel wieder weg
        sta JEND
        jsr js_after
        sta J6C
        stx J6X
        lda JRES
        ldy J6P
        stz J6P
        ldx J6C
        beq @a0
        txy                     ; eigenes Ergebnis: Y = Code
        ldx J6X
        plb
        tya
        sec
        rtl
@a0:    tax                     ; X = return false
        plb
        cpx #0
        bne @z
        cpy #0                  ; href-Teil eines onclick-Links?
        beq @z
        sty JSX
        jsr js_hrefrest
        ldy #WB_HREF            ; href="#": nichts weiter
        lda [PSRC],y
        and #$00FF
        beq @z
        ldy #WB_HREF+1
        lda [PSRC],y
        and #$00FF
        cmp #'#'
        beq @z
        jmp xf_js_lclick        ; href="javascript:..." danach ausfuehren
@z:     lda #0
        sec
        rtl
; href-Teil ab JSX (bis JSN) nach vorn
js_hrefrest:
        lda JSN
        sec
        sbc JSX
        sta JSC                 ; Laenge des Rests
        ldx #0
@c:     cpx JSC
        bcs @e
        txa
        clc
        adc JSX
        adc #WB_HREF+1
        tay
        lda [PSRC],y
        pha
        txa
        clc
        adc #WB_HREF+1
        tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
        inx
        bra @c
@e:     ldy #WB_HREF
        lda JSC
        sep #$20
        sta [PSRC],y
        rep #$20
        rts

; ---------- Knopf A angeklickt ----------
; C=1: erledigt, A = Ergebnis (X Feld bei 5). C=0: normal absenden
xf_js_btn:
        sta JSFX
        lda JSON
        beq @no
        lda JSFX
        cmp #14
        bcs @no
        tax
        JSENTER
        stx J6P
        txa
        asl
        asl
        tax
        lda JFCLK,x
        bne @h
        plb
@no:    lda JSFX
        clc
        rtl
@h:     sta J6X
        lda JFCLK+2,x
        sta J6Y
        lda #JO_FLD              ; this = Feld
        sta J6TL
        lda J6P
        sta J6TH
        jsr js_runsnip
        jsr js_after
        cmp #0
        bne @dn                 ; navigiert / neu zeichnen
        lda J6Y
        bmi @dn                 ; type=button: nie absenden
        lda JRES
        bne @dn0                ; return false
        plb
        bra @no
@dn0:   lda #0
@dn:    plb
        sec
        rtl

; ---------- Formular des Felds A wird abgeschickt: C=1 abbrechen ----------
xf_js_fsub:
        sta JSFX
        lda JSNS                ; durch form.submit(): kein onsubmit
        beq @0
        stz JSNS
        bra @no
@0:     lda JSON
        beq @no
        lda JSFX
        cmp #14
        bcs @no
        jsr js_frecm            ; Lage des Felds
        inc a
        tay
        lda [PSRC],y            ; Formular
        and #$00FF
        cmp #4
        bcs @no
        tax
        JSENTER
        txa
        asl
        asl
        tax
        lda JFSUB,x
        beq @n
        sta J6X
        lda JFSUB+2,x
        sta J6Y
        jsr js_runsnip
        lda JRES
        plb
        cmp #0
        beq @no
        lda JSFX
        sec                     ; return false
        rtl
@n:     plb
@no:    lda JSFX
        clc
        rtl

; Feld A -> Lage des Satzes (A * 100 + WB_FLD)
js_frecm:
        and #$00FF
        sta JSC
        asl
        asl
        sta JSN                 ; *4
        asl
        asl
        asl
        clc
        adc JSN                 ; *36
        sta JSN
        lda JSC
        xba
        lsr
        lsr                     ; *64
        clc
        adc JSN
        clc
        adc #WB_FLD
        rts

; ---------- Seite fertig: onload, Weiterleitung -> JSGO, X ----------
xf_js_done:
        lda JSON
        bne @g
        rtl
@g:     JSENTER
        lda JONL
        beq @n
        sta J6X
        lda JONL+2
        sta J6Y
        jsr js_runsnip
        bra @a
@n:     lda JNAV                ; Weiterleitung aus einem Skript beim Laden
        beq @x
@a:     jsr js_after
        stz JNAV
        cmp #4                  ; neu zeichnen: macht die Seite ohnehin
        beq @x
        tay
        plb
        sty JSGO
        stx JSFX
        rtl
@x:     plb
        rtl

; ---------- Meldungsfenster: Text an A (JS-Bank), X = 1 mit Abbrechen ----------
; -> A = 1 OK, 0 Abbrechen. Aufruf und Rueckkehr mit DB = JS-Bank.
JDLX    = 40
JDLY    = 54
JDLW    = 240
JDLH    = 80
js_dialog:
        ldy J6X                 ; Werte des laufenden Handlers sichern
        phy
        ldy J6Y
        phy
        ldy J6N
        phy
        ldy J6P
        phy
        ldy J6C
        phy
        sta J6C
        txa
        STAL JSDLK
        jsr js_wrap             ; Zeilen nach QJL (X6), Anzahl QJLN
        MAINDB
        CALL cur_hide
        lda KL                  ; Ausschnitt merken
        pha
        lda KR
        pha
        lda KT
        pha
        lda KB
        pha
        JSDB
        jsr js_dsave            ; Hintergrund sichern
        MAINDB
        CALL org0
        CALL clip_full
        jsr js_ddraw
        CALL cur_show
@ev:    pea $0000               ; GetNextEvent
        pea $FFFF
        pea $0000
        lda EVPTR
        pha
        TOOL $0A06
        CALL bz_ok              ; 2.2.6: wartet auf Eingabe, keine Sanduhr
        pla
        lda EVREC+12            ; Zeiger mitnehmen
        cmp #320
        bcc @h1
        lda #319
@h1:    sta TMP
        lda EVREC+10
        cmp #200
        bcc @v1
        lda #199
@v1:    cmp MY
        bne @mv
        lda TMP
        cmp MX
        beq @nm
        lda EVREC+10
        cmp #200
        bcc @mv
        lda #199
@mv:    CALL move_to
@nm:    lda EVREC
        cmp #3                  ; Taste
        beq @k
        cmp #5
        beq @k
        cmp #1                  ; Maustaste
        bne @ev
        lda EVREC+10
        cmp #JDLY+JDLH-22
        bcc @ev
        cmp #JDLY+JDLH-6
        bcs @ev
        lda EVREC+12
        cmp #JDLX+JDLW-62         ; OK
        bcc @c1
        cmp #JDLX+JDLW-6
        bcs @ev
        lda #1
        bra @done
@c1:    LDAL JSDLK
        bne *+5
        jmp @ev
        lda EVREC+12
        cmp #JDLX+JDLW-124        ; Abbrechen
        bcs *+5
        jmp @ev
        cmp #JDLX+JDLW-68
        bcc *+5
        jmp @ev
        lda #0
        bra @done
@k:     lda EVREC+2
        and #$007F
        cmp #$0D
        beq @ok
        cmp #$03                ; Enter
        beq @ok
        cmp #$1B
        beq *+5
        jmp @ev
        LDAL JSDLK
        beq @ok
        lda #0
        bra @done
@ok:    lda #1
@done:  STAL JSDLK              ; Ergebnis
        CALL cur_hide
        JSDB
        jsr js_drest
        MAINDB
        CALL cur_show
        pla
        sta KB
        pla
        sta KT
        pla
        sta KR
        pla
        sta KL
        CALL orgr
        JSDB
        LDAL JSDLK
        ply
        sty J6C
        ply
        sty J6P
        ply
        sty J6N
        ply
        sty J6Y
        ply
        sty J6X
        rts

; Hintergrund: Zeilen JDLY.., Bytes JDLX/2.. (160 je Zeile) <-> JSAVE
js_dsave:
        lda #0
        bra js_dsr
js_drest:
        lda #1
js_dsr: sta J6P
        ldy #JSAVE
        lda #JDLY
        sta J6N
@r:     lda J6N                 ; Zeile * 160 + JDLX/2
        asl
        asl
        asl
        asl
        asl
        sta J6X                 ; *32
        asl
        asl
        clc
        adc J6X                 ; *160
        clc
        adc #JDLX/2
        tax
        lda #JDLW/2
        sta J6Y
@c:     lda J6P
        bne @wr
        lda f:$E12000,x
        sta a:0,y
        bra @n
@wr:    lda a:0,y
        sta f:$E12000,x
@n:     inx
        inx
        iny
        iny
        dec J6Y
        dec J6Y
        bne @c
        inc J6N
        lda J6N
        cmp #JDLY+JDLH
        bcc @r
        rts

; Text J6C (JS-Bank) in Zeilen zu hoechstens 34 Zeichen (Umbruch an
; Leerzeichen, $0A/$0D neue Zeile), hoechstens 4 Zeilen -> QJL (X6)
JWMAX  = 34
js_wrap:
        ldx J6C
        lda a:0,x
        sta J6N                 ; Laenge
        lda #0
        STAL QJLN
        stz J6X                 ; Lesestelle
@ln:    LDAL QJLN
        cmp #4
        bcc *+5
        jmp @e
        lda J6X
        cmp J6N
        bcc *+5
        jmp @e
        stz J6Y                 ; Laenge dieser Zeile
        stz J6P                 ; Leselage nach der letzten Leerstelle (0 = keine)
@c:     lda J6X
        cmp J6N
        bcs @end
        clc
        adc J6C
        tax
        lda a:2,x
        and #$00FF
        cmp #$0A
        beq @nl
        cmp #$0D
        beq @nl
        inc J6X
        jsr js_fontch
        cmp #0
        beq @c
        cmp #' '
        bne @nb
        ldx J6X                 ; Leerstelle: hier darf umbrochen werden
        stx J6P
        ldx J6Y
        stx J6W
@nb:    pha
        jsr js_qlp              ; X = Lage in QJL + Laenge
        pla
        sep #$20
        STALX QJL+1
        rep #$20
        inc J6Y
        lda J6Y
        cmp #JWMAX
        bcc @c
        lda J6P                 ; zu lang: an der letzten Leerstelle umbrechen
        beq @end
        sta J6X
        lda J6W
        sta J6Y
        bra @end
@nl:    inc J6X
@end:   jsr js_qlp0
        lda J6Y
        sep #$20
        STALX QJL
        rep #$20
        LDAL QJLN
        inc a
        STAL QJLN
        jmp @ln
@e:     rts
js_qlp0:
        LDAL QJLN               ; X = Zeile * 40
        asl
        asl
        asl
        sta J6V
        asl
        asl
        clc
        adc J6V
        tax
        rts
js_qlp: jsr js_qlp0
        txa
        clc
        adc J6Y
        tax
        rts

; Zeichen (Latin-1 oder UTF-8) -> Schrift der Oberflaeche; 0 = weglassen
js_fontch:
        cmp #$80
        bcc @r
        cmp #$C3                ; UTF-8-Vorbyte: das naechste Byte zaehlt
        beq @z
        and #$00BF
        cmp #$A4
        beq @ae
        cmp #$B6
        beq @oe
        cmp #$BC
        beq @ue
        cmp #$84
        beq @AE
        cmp #$96
        beq @OE
        cmp #$9C
        beq @UE
        cmp #$9F
        beq @ss
        lda #'?'
@r:     rts
@z:     lda #0
        rts
@ae:    lda #$80
        rts
@oe:    lda #$81
        rts
@ue:    lda #$82
        rts
@AE:    lda #$83
        rts
@OE:    lda #$84
        rts
@UE:    lda #$85
        rts
@ss:    lda #$86
        rts

; Fenster zeichnen (DB = Hauptbank)
js_ddraw:
        lda #JDLX
        sta RX
        lda #JDLY
        sta RY
        lda #JDLW
        sta RW
        lda #JDLH
        sta RH
        lda #GRAY
        jsr x7_fill
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        CALL bevel
        lda #JDLX+3              ; Titelleiste
        sta RX
        lda #JDLY+3
        sta RY
        lda #JDLW-6
        sta RW
        lda #11
        sta RH
        lda #NAVY
        jsr x7_fill
        jsr t7_clr
        lda #js_t_dtt
        ldx #js_t_dtt
        jsr t7_sl
        lda #JDLX+6
        sta SX
        lda #JDLY+5
        sta SY
        lda #WHITE
        CALL setcolor
        jsr t7_draw
        lda #0                  ; Zeilen
        STAL QJI
@l:     LDAL QJI
        CMPL QJLN
        bcs @b
        asl
        asl
        asl
        STAL QJT
        asl
        asl
        clc
        ADCL QJT
        tax
        jsr t7_clr
        LDALX QJL
        and #$00FF
        STAL QJT
@lc:    LDAL QJT
        beq @ld
        dec a
        STAL QJT
        inx
        LDALX QJL
        jsr t7_ch
        bra @lc
@ld:    LDAL QJI
        asl
        asl
        asl
        sta SY
        LDAL QJI
        asl
        clc
        adc SY
        clc
        adc #JDLY+20             ; Zeile * 10
        sta SY
        lda #JDLX+8
        sta SX
        lda #BLACK
        CALL setcolor
        jsr t7_draw
        LDAL QJI
        inc a
        STAL QJI
        bra @l
@b:     lda #20                 ; OK-Knopf (Text mittig)
        STAL JSDX
        lda #JDLX+JDLW-62
        ldx #js_t_ok
        ldy #js_t_ok
        jsr js_dbtn
        lda #6
        STAL JSDX
        LDAL JSDLK
        beq @r
        lda #JDLX+JDLW-124
        ldx #js_t_cancel
        ldy #js_t_cancel_en
        jsr js_dbtn
@r:     rts
; Knopf bei x = A mit Text X (deutsch) / Y (englisch)
js_dbtn:
        sta RX
        phy
        phx
        lda #JDLY+JDLH-22
        sta RY
        lda #56
        sta RW
        lda #16
        sta RH
        lda #GRAY
        jsr x7_fill
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        CALL bevel
        jsr t7_clr
        pla
        plx
        jsr t7_sl
        lda RX
        clc
        ADCL JSDX
        sta SX
        lda #JDLY+JDLH-18
        sta SY
        lda #BLACK
        CALL setcolor
        jmp t7_draw
js_t_dtt:       .byte 10,"JavaScript"
js_t_ok:        .byte 2,"OK"
js_t_cancel:    .byte 9,"Abbrechen"
js_t_cancel_en: .byte 6,"Cancel"

; ---------- Variablen (Bank X6, nur lang) ----------
JSDLK:  .res 2
JSDX:   .res 2
QJLN:   .res 4
QJI:    .res 2
QJT:    .res 2
QJL:    .res 4*40
