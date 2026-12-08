; ================================================================
; GS/OS95 JavaScript, Teil 7 (Bank X6): Statuszeile, Zeitgeber, Maus
; ueber Links, Bildwechsel und Aufraeumen des Heaps.
;   window.status / defaultStatus   Text in der Statuszeile des Browsers
;   setTimeout / setInterval        bis 4 Zeitgeber (Text oder Funktion)
;   onmouseover / onmouseout        bei <a>; ohne Handler zeigt die
;                                   Statuszeile das Linkziel
;   img.src = "..."                 Bild austauschen (Rollover); new Image()
;                                   mit .src laedt vorab
; xf_js_tick laeuft jedes Bild aus der Hauptschleife (DB = Hauptbank),
; aber nur, wenn der Browser vorn ist.
; Aufraeumen: nur zwischen zwei Laeufen (keine Funktion aktiv). Lebende
; Texte und Objekte werden nach JOUT ($C000..$FFFF, 16 KB) kopiert und
; zurueck an den Heap-Anfang gelegt. Ein Probelauf misst vorher, ob es
; passt (Felder in Feldern hoechstens 8 tief).
; ================================================================
JSA_O  = $F740                  ; onmouseover (Laenge + 90)
JSA_U  = $F7A0                  ; onmouseout (Laenge + 90)
J7TM   = $6400                  ; 4 Zeitgeber je 8 Bytes: Art (0 frei, 1 einmal,
J7TMN  = 4                      ;  2 immer wieder, +$80 noch stellen), faellig,
                                ;  Abstand (Ticks), Code (Heap-Text)
J7HV   = $6420                  ; Maus-Handler je Link (10 Bytes): Stelle des $01,
J7HVM  = 32                     ;  over Anfang/Ende, out Anfang/Ende
J7IM   = $6560                  ; <img> der Seite (18 Bytes): Bild in der Bildbank
J7IMM  = 16                     ;  ($FFFF keins), Name (Laenge + 15)
J7SW   = $6680                  ; Bildwechsel: <img>-Nummer, Heap-Text (4 x)
J7PR   = $6690                  ; Vorladen: Heap-Texte (4 x)
J7HN   = $0360                  ; Zahl der Maus-Handler
J7IN   = $0362                  ; Zahl der <img>
J7SN   = $0364                  ; Zahl der Bildwechsel
J7PN   = $0366                  ; Zahl der Vorlade-Bilder
J7NOW  = $0368                  ; Zeit (Ticks, unten)
J7T    = $036A
J7U    = $036C
J7V    = $036E
J7W    = $0370
J7GT   = $0372                  ; Aufraeumen: naechster Platz im Ziel
J7GE   = $0374                  ; Probelauf: Groesse ($FFFF zu viel)
J7GD   = $0376                  ; Tiefe
J7GM   = $0378                  ; 1 Probelauf, 0 kopieren
J7GS   = $037A
J7RES  = $037C                  ; Ergebnis eines Laufs (A, X fuer den Browser)
J7REX  = $037E
HO_IMG = 3                      ; Heap: new Image(): +2 Wert von src (6 Bytes)
JO_IMG = 14                     ; <img> der Seite, VH = Nummer
J7CAM  = 16                     ; Bild-Speicher (Pruefsumme, Lage, Breite, Hoehe)

; ---------- neue Seite (DB = Hauptbank, auch ohne JavaScript) ----------
js7_page0:
        jsr bro_page0
        lda #0
        STAL J7HL
        STAL J7PE
        STAL J7IP
        STAL J7CN
        STAL WSTF
        STAL WSDEF
        STAL J7MX
        rts
; JS-Bank (DB = JS-Bank)
js7_reset:
        stz J7HN
        stz J7IN
        stz J7SN
        stz J7PN
        ldx #J7TMN*8-2
@z:     stz J7TM,x
        dex
        dex
        bpl @z
        rts

; ---------- Tag fertig (aus xf_js_tagend, DB = Hauptbank) ----------
js7_tag:
        ldx #js_tg_a
        jsr js_istag
        bcc @i
        ldy #JSA_O              ; Maus-Handler da?
        lda [PSRC],y
        ldy #JSA_U
        ora [PSRC],y
        and #$00FF
        bne *+3
        rts
        lda #1
        sta JSUSE
        STAL J7PE
        ldy #JSA_O
        jsr js7_snip
        STAL J7PO
        txa
        STAL J7PO+2
        ldy #JSA_U
        jsr js7_snip
        STAL J7PU
        txa
        STAL J7PU+2
        rts
@i:     ldx #js_tg_img
        jsr js_istag
        bcs *+3
        rts
        lda #1
        STAL J7IP
        ldy #JSA_N              ; Name (name= oder id=)
        lda [PSRC],y
        and #$00FF
        tax
        JSENTER
        stx J7T
        lda J7IN
        cmp #J7IMM
        bcs @x
        inc J7IN
        jsr js7_iadr
        lda #$FFFF
        sta a:0,x
        stx J7U
        lda J7T
        cmp #16
        bcc @k
        lda #15
@k:     sta J7T
        sep #$20
        sta a:2,x
        rep #$20
        ldy #0
@c:     cpy J7T
        bcs @x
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
        adc J7U
        tax
        pla
        sep #$20
        sta a:3,x
        rep #$20
        iny
        bra @c
@x:     plb
        rts
; <img> Nummer A -> X = Eintrag (DB = JS-Bank)
js7_iadr:
        sta J7W
        asl
        asl
        asl
        clc
        adc J7W
        asl
        clc
        adc #J7IM
        tax
        rts
; Code an Y der Seitenbank (Laenge + Zeichen) an den Quelltext
; -> A Anfang, X Ende (beide 0, wenn leer). DB = Hauptbank
js7_snip:
        lda [PSRC],y
        and #$00FF
        bne @g
        tax
        rts
@g:     tax
        JSENTER
        stx J7T
        sty J7U
        lda JEND
        sta J7V
        ldy #0
@l:     cpy J7T
        bcs @e
        ldx JEND
        cpx #JSRCE-2
        bcs @e
        phy
        tya
        sec
        adc J7U
        tay
        lda [PSRC],y
        ply
        sep #$20
        sta a:0,x
        rep #$20
        inc JEND
        iny
        bra @l
@e:     ldx JEND
        lda #';'
        sep #$20
        sta a:0,x
        rep #$20
        inc JEND
        ldx JEND
        lda J7V
        plb
        rts

; ---------- Link wird ausgegeben (ho_a, vor dem $01; DB = Hauptbank) ----------
xf_js_link:
        LDAL J7PE
        beq @r
        lda #0
        STAL J7PE
        lda JSON
        beq @r
        ldx HO
        JSENTER
        lda J7HN
        cmp #J7HVM
        bcs @x
        stx J7T
        asl
        asl
        clc
        adc J7HN
        asl
        clc
        adc #J7HV
        tax
        lda J7T
        sta a:0,x
        LDAL J7PO
        sta a:2,x
        LDAL J7PO+2
        sta a:4,x
        LDAL J7PU
        sta a:6,x
        LDAL J7PU+2
        sta a:8,x
        inc J7HN
@x:     plb
@r:     rtl

; ---------- Bild A wurde eingetragen (img_reg; A bleibt, DB = Hauptbank) ----------
xf_img_regh:
        pha
        tax
        jsr bro_imgreg          ; Ausrichtung merken (bro.inc)
        lda IMBK
        STAL J7IMBK
        LDAL J7IP
        beq @r
        lda #0
        STAL J7IP
        lda JSON
        beq @r
        pla
        pha
        tax
        JSENTER
        stx J7T
        lda J7IN
        beq @x
        dec a
        jsr js7_iadr
        lda J7T
        sta a:0,x
@x:     plb
@r:     pla
        rtl

; ---------- window.status = V (DB = JS-Bank) ----------
js7_setst:
        jsr js_tostr
        ldx #0
        jsr js7_stcpy
        lda #1
        STAL WSTF
        rts
js7_setdef:
        jsr js_tostr
        ldx #WSDEF-WSTAT
        jsr js7_stcpy
        bra js7_setst
; Text V nach WSTAT+X (Laenge + bis 80 Zeichen, Umlaute fuer die Schrift)
js7_stcpy:
        stx J7W
        stz J7V                 ; Ausgabe
        ldx VL
        lda a:0,x
        sta J7T
        ldy #0
@l:     cpy J7T
        bcs @e
        lda J7V
        cmp #80
        bcs @e
        tya
        clc
        adc VL
        tax
        lda a:2,x
        and #$00FF
        jsr js_fontch
        cmp #0
        beq @n
        pha
        lda J7V
        clc
        adc J7W
        tax
        pla
        sep #$20
        STALX WSTAT+1
        rep #$20
        inc J7V
@n:     iny
        bra @l
@e:     ldx J7W
        lda J7V
        sep #$20
        STALX WSTAT
        rep #$20
        rts

; Statuszeile zeichnen (st_draw, STXK = 4; DB = Hauptbank)
xf_js_stdraw:
        lda #WSTAT
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_s2
        rtl
; WSTAT zeigen (leer: "Fertig"). DB = Hauptbank
js7_stshow:
        LDAL WSTAT
        and #$00FF
        bne @t
        WS ws_ready
        ldx #0
        bra @s
@t:     lda #1
        ldx #4
@s:     sta STMSG
        stx STXK
        JSLF xf_w_stshow
        rts
; Maus hat den Link verlassen: defaultStatus (oder "Fertig")
js7_stdef:
        LDAL WSDEF
        and #$00FF
        tax
@c:     LDALX WSDEF
        STALX WSTAT
        dex
        bpl @c
        bra js7_stshow
; Linkziel J7HL in die Statuszeile (bei onclick-Links das href hinter $1F)
js7_sturl:
        LDAL J7HL
        inc a
        tay
        lda [PSRC],y
        and #$00FF
        STAL J7A                ; Laenge
        iny
        tya
        STAL J7B                ; Anfang
        clc
        ADCL J7A
        STAL J7C                ; Ende
        LDAL J7B                ; $1F suchen
        tay
@f:     tya
        CMPL J7C
        bcs @nf
        lda [PSRC],y
        and #$00FF
        iny
        cmp #$1F
        bne @f
        tya
        STAL J7B
@nf:    ldx #0
        LDAL J7B
        tay
@c:     tya
        CMPL J7C
        bcs @e
        cpx #80
        bcs @e
        lda [PSRC],y
        sep #$20
        STALX WSTAT+1
        rep #$20
        inx
        iny
        bra @c
@e:     txa
        sep #$20
        STAL WSTAT
        rep #$20
        jmp js7_stshow

; ---------- jedes Bild (aus xf_x5_frame, DB = Hauptbank) ----------
xf_js_tick:
        lda WIN
        cmp #21
        beq @g
        rtl
@g:     lda NWB
        bne *+3
        rtl
        jsr bro_tick            ; Lauftext, Blinken (bro.inc)
        LDAL WSTF
        beq @h
        lda #0
        STAL WSTF
        jsr js7_stshow
@h:     jsr js7_hover
        lda JSON
        beq @r
        jsr js7_swaps
        jsr js7_pre
        jsr js7_timers
@r:     rtl

; ---------- Maus ueber einem Link? ----------
js7_hover:
        lda MX
        CMPL J7MX
        bne @mv
        lda MY
        CMPL J7MY
        bne @mv
        rts
@mv:    lda MX
        STAL J7MX
        lda MY
        STAL J7MY
        JSLF xf_w_linkhit
        bcc @no
        ldx HITK
        beq @set
        cpx #3                  ; Bild: Link darum herum?
        bne @no
        cmp IMGN
        bcs @no
        asl
        tax
        lda IMGLK,x
        bra @set
@no:    lda #0
@set:   CMPL J7HL
        bne @chg
        rts
@chg:   pha
        LDAL J7HL
        STAL J7D                ; vorher
        pla
        STAL J7HL
        LDAL J7D
        beq @in
        ldx #6                  ; onmouseout des alten Links
        jsr js7_hrun
        bcs @in
        LDAL J7HL               ; gleich wieder ein Link: dessen Text kommt
        bne @in
        jsr js7_stdef
@in:    LDAL J7HL
        beq @r
        ldx #2                  ; onmouseover des neuen Links
        jsr js7_hrun
        bcs @r
        jsr js7_sturl
@r:     rts
; Handler X (2 over, 6 out) des Links J7D/J7HL ausfuehren (A = Stelle). C=1 gelaufen
js7_hrun:
        STAL J7A
        lda JSON
        bne @g
        clc
        rts
@g:     JSENTER
        stx J7U
        LDAL J7A
        sta J7T
        ldx #J7HV
        ldy J7HN
@f:     cpy #0
        beq @nf
        lda a:0,x
        cmp J7T
        beq @hit
        txa
        clc
        adc #10
        tax
        dey
        bra @f
@nf:    plb
        clc
        rts
@hit:   txa
        clc
        adc J7U
        tax
        lda a:0,x
        beq @nf
        sta J6X
        lda a:2,x
        sta J6Y
        jsr js7_gc
        jsr js_runsnip
        jsr js_after
        plb
        jsr js7_act
        sec
        rts
; Ergebnis A (X) an den Browser (DB = Hauptbank)
js7_act:
        cmp #0
        beq @r
        JSLF xf_w_act
@r:     rts

; ---------- Zeitgeber ----------
; setTimeout(code, ms) / setInterval(code, ms) -> Nummer (1..4, 0 = kein Platz)
js_n_timeo:
        lda #1
        bra js7_tset
js_n_setiv:
        lda #2
js7_tset:
        ora #$80
        sta J7W
        ldx #J7TM
        ldy #0
@f:     lda a:0,x
        beq @fr
        txa
        clc
        adc #8
        tax
        iny
        cpy #J7TMN
        bcc @f
        lda #0
        jmp js_num
@fr:    phx
        phy
        lda #0
        jsr js_arg
        lda VT
        cmp #T_FUN
        bne @s
        ply                     ; Funktion: globale Variable __tN, Code "__tN()"
        phy
        tya
        jsr js7_tname
        ldx GTOP                ; global suchen (nicht in der laufenden Funktion)
        jsr js7_gfind
        bcs @hv
        lda LTOP
        pha
        lda #0
        jsr js_vnew
        pla
        sta LTOP
@hv:    jsr js_vput
        lda #6
        jsr js_snew
        tax
        ldy #0
@nc:    lda JSTR0,y
        sta a:2,x
        inx
        inx
        iny
        iny
        cpy #6
        bcc @nc
        txa
        sec
        sbc #6
        bra @set
@s:     jsr js_tostr            ; Text kopieren (der Heap-Text bleibt)
        ldx VL
        lda a:0,x
        jsr js_snew
        sta J7T
        ldx VL
        lda a:0,x
        tay
@cp:    dey
        bmi @cd
        phy
        tya
        clc
        adc VL
        tax
        lda a:2,x
        pha
        tya
        clc
        adc J7T
        tax
        pla
        sep #$20
        sta a:2,x
        rep #$20
        ply
        bra @cp
@cd:    lda J7T
@set:   ply
        plx
        sta a:6,x
        phx
        phy
        lda #1                  ; Abstand in ms -> Ticks (/16, mindestens 1)
        jsr js_argint
        clc
        adc #8
        lsr
        lsr
        lsr
        lsr
        bne @t
        lda #1
@t:     ply
        plx
        sta a:4,x
        lda J7W
        sta a:0,x
        iny
        tya
        jmp js_num
; Name "__tN" (N = A) nach JSTR0 und NMP/NML; JSTR0+4 "()"
js7_tname:
        clc
        adc #'0'
        sta JSTR0+3
        lda #$5F5F               ; "__"
        sta JSTR0
        lda #'t'
        sep #$20
        sta JSTR0+2
        rep #$20
        lda #$2928               ; "()"
        sta JSTR0+4
        lda #JSTR0
        sta NMP
        lda #4
        sta NML
        rts
; globale Variable NMP/NML -> X (C=1 gefunden)
js7_gfind:
        ldx #GVAR
@l:     cpx GTOP
        bcs @no
        jsr js_vcmp
        bcs @y
        txa
        clc
        adc #VE_SZ
        tax
        bra @l
@no:    clc
@y:     rts
; clearTimeout / clearInterval
js_n_clrto:
        lda #0
        jsr js_argint
        dec a
        cmp #J7TMN
        bcs @r
        asl
        asl
        asl
        tax
        stz J7TM,x
@r:     jmp js_und

; faellige Zeitgeber ausfuehren (DB = Hauptbank)
js7_timers:
        pha
        pha
        TOOL $2503              ; GetTick
        pla
        STAL J7A
        pla
        JSENTER
        LDAL J7A
        sta J7NOW
        stz J7RES
        ldx #J7TM
        ldy #0
@l:     lda a:0,x
        beq @nx
        bit #$80                ; erst jetzt stellen
        beq @d
        and #$007F
        sta a:0,x
        lda J7NOW
        clc
        adc a:4,x
        sta a:2,x
        bra @nx
@d:     lda J7NOW
        sec
        sbc a:2,x
        bmi @nx
        phx                     ; faellig: erst aufraeumen (Code ist Wurzel)
        jsr js7_gc
        plx
        lda a:0,x
        cmp #2
        beq @iv
        stz a:0,x
        bra @run
@iv:    lda J7NOW
        clc
        adc a:4,x
        sta a:2,x
@run:   lda a:6,x
        jsr js7_runstr
        jsr js_after
        sta J7RES
        stx J7REX
        bra @e
@nx:    txa
        clc
        adc #8
        tax
        iny
        cpy #J7TMN
        bcc @l
@e:     lda J7RES
        ldx J7REX
        plb
        jmp js7_act

; Heap-Text A ausfuehren: erst hinter den Quelltext kopieren (J6Y darf
; Bit 15 nicht haben, Heap-Lagen ab $8000 haben es)
js7_runstr:
        tax
        lda a:0,x
        sta J7T
        stx J7U
        lda JEND
        sta J6X
        tay
        ldx #0
@l:     cpx J7T
        bcs @e
        cpy #JSRCE-2
        bcs @e
        phx
        txa
        clc
        adc J7U
        tax
        lda a:2,x
        sep #$20
        sta a:0,y
        rep #$20
        plx
        inx
        iny
        bra @l
@e:     sty J6Y
        jmp js_runsnip

; ---------- Bilder: <img>, new Image() ----------
; images[n]
js7_imgidx:
        lda JT0
        cmp J7IN
        bcs @u
        sta VH
        lda #JO_IMG
        sta VL
        lda #T_OBJ
        sta VT
        rts
@u:     jmp js_und
; Bild mit Namen NMP/NML -> V (sonst undefined)
js7_imgbyname:
        stz J7T
@l:     lda J7T
        cmp J7IN
        bcs @u
        jsr js7_iadr
        lda a:2,x
        and #$00FF
        cmp NML
        bne @n
        stx J7U
        ldy #0
@c:     cpy NML
        bcs @hit
        tya
        clc
        adc J7U
        tax
        lda a:3,x
        and #$00FF
        sta J7V
        tya
        clc
        adc NMP
        tax
        lda a:0,x
        and #$00FF
        cmp J7V
        bne @n
        iny
        bra @c
@hit:   lda J7T
        sta VH
        lda #JO_IMG
        sta VL
        lda #T_OBJ
        sta VT
        rts
@n:     inc J7T
        bra @l
@u:     jmp js_und
; img.src lesen (Nummer JBH): Adresse aus der Bildbank
js_p_isrc:
        lda JBH
        jsr js7_iadr
        lda a:0,x
        cmp #$FFFF
        bne @g
        jmp js_p_empty
@g:     xba
        clc
        adc #IMGURL
        sta J7U
        lda PDST+2
        pha
        LDAL J7IMBK
        sta PDST+2
        ldy J7U
        lda [PDST],y
        and #$00FF
        sta J7T
        jsr js_snew
        sta J7V
        ldx #0
@l:     cpx J7T
        bcs @e
        txa
        sec
        adc J7U
        tay
        lda [PDST],y
        phx
        pha
        txa
        clc
        adc J7V
        tax
        pla
        sep #$20
        sta a:2,x
        rep #$20
        plx
        inx
        bra @l
@e:     pla
        sta PDST+2
        lda J7V
        jmp js_sval
; images.length
js_p_imlen:
        lda J7IN
        jmp js_num
; new Image(): +2 Wert von src
js_p_hsrc:
        ldx JBL
        lda a:2,x
        sta VT
        lda a:4,x
        sta VL
        lda a:6,x
        sta VH
        rts
js7_newimg:
        lda #8
        jsr js_alloc
        tax
        lda #HO_IMG
        sta a:0,x
        stz a:2,x
        stz a:4,x
        stz a:6,x
        stx VL
        lda #T_OBJ
        sta VT
        stz VH
        rts
; Zuweisung an eine Eigenschaft eines Bilds: Empfaenger LVT/LVL/LVH, Name LVN/LVNL
js7_isset:
        jsr js7_issrc
        bcc @r
        jsr js_tostr
        lda J7SN                ; Bildwechsel vormerken
        cmp #4
        bcs @r
        asl
        asl
        tax
        lda LVH
        sta J7SW,x
        lda VL
        sta J7SW+2,x
        inc J7SN
@r:     rts
js7_hset:
        ldx LVL
        lda a:0,x
        cmp #HO_IMG
        bne @r
        jsr js7_issrc
        bcc @r
        jsr js_tostr
        ldx LVL
        lda VT
        sta a:2,x
        lda VL
        sta a:4,x
        lda VH
        sta a:6,x
        lda J7PN                ; vorladen
        cmp #4
        bcs @r
        asl
        tax
        lda VL
        sta J7PR,x
        inc J7PN
@r:     rts
; Name LVN/LVNL = "src"? C=1
js7_issrc:
        lda LVN
        sta NMP
        lda LVNL
        sta NML
        lda #js_srctab
        jmp js_ntab
js_srctab:
        JN "src", 1
        .byte 0
js_imgstab:
        JN "length", $0419
        .byte 0
js_imgtab:
        JN "src", $0418
        JN "complete", $0406
        JN "lowsrc", $0400
        .byte 0
js_himgtab:
        JN "src", $041A
        JN "complete", $0406
        .byte 0
js_tg_img: .byte 3,"img"

; ---------- Bildwechsel ausfuehren (DB = Hauptbank) ----------
js7_swaps:
        JSENTER
        lda J7SN
        bne @g
        plb
        rts
@g:     lda J7SW                ; ersten nehmen, Rest nachruecken
        jsr js7_iadr
        lda a:0,x
        sta J7T
        lda J7SW+2
        jsr js7_urlx
        ldx #0
@m:     lda J7SW+4,x
        sta J7SW,x
        inx
        inx
        cpx #12
        bcc @m
        dec J7SN
        lda J7T
        plb
        cmp #$FFFF
        beq @r
        STAL J7R
        jsr js7_swap
@r:     rts
; Heap-Text A (JS-Bank) nach J7URL (Laenge + bis 190), DB = JS-Bank
js7_urlx:
        tax
        lda a:0,x
        cmp #191
        bcc @k
        lda #190
@k:     sta J7U
        sep #$20
        STAL J7URL
        rep #$20
        stx J7V
        ldy #0
@l:     cpy J7U
        bcs @e
        tya
        clc
        adc J7V
        tax
        lda a:2,x
        tyx
        sep #$20
        STALX J7URL+1
        rep #$20
        iny
        bra @l
@e:     rts

; Bild J7R bekommt die Adresse J7URL (DB = Hauptbank)
js7_swap:
        jsr js7_iurl            ; PDST = Adresse des Bilds in der Bildbank
        jsr js7_ueq             ; schon dasselbe?
        bcc *+3
        rts
        jsr js7_hcur            ; alte Adresse -> Pruefsumme, Bild merken
        jsr js7_cput
        LDAL J7R
        asl
        tax
        lda IMGH,x
        STAL J7OH
        jsr js7_hurl            ; neue: schon im Speicher?
        jsr js7_cget
        bcs @have
        jsr js7_ucopy           ; Adresse sichern, neue eintragen, holen
        LDAL J7R
        sta IMGI
        JSLF xf_w_imgone
        lda #1                  ; (Laden hat die Statuszeile benutzt)
        STAL WSTF
        bcc @ok
        jsr js7_urest           ; ging nicht: alte Adresse zurueck
        rts
@ok:    jsr js7_hurl
        jsr js7_cput
        bra @dr
@have:  phx                     ; Adresse eintragen, Bild aus dem Speicher
        jsr js7_iurl
        jsr js7_uput
        plx
        jsr js7_cset
@dr:    LDAL J7R                ; neu zeichnen (andere Hoehe: neu umbrechen)
        asl
        tax
        lda IMGH,x
        CMPL J7OH
        beq @rd
        JSLF xf_w_lay
@rd:    CALL redraw_cont
        rts
; PDST = Adresse von Bild J7R in der Bildbank
js7_iurl:
        LDAL J7R
js7_iurla:
        xba
        clc
        adc #IMGURL
        sta PDST
        lda IMBK
        sta PDST+2
        rts
; Adresse an PDST gleich J7URL? C=1
js7_ueq:
        LDAL J7URL
        and #$00FF
        STAL J7A
        lda [PDST]
        and #$00FF
        CMPL J7A
        bne @n
        ldy #1
        tyx
@l:     tya
        dec a
        CMPL J7A
        bcs @y
        lda [PDST],y
        sep #$20
        CMPLX J7URL
        rep #$20
        bne @n
        iny
        inx
        bra @l
@y:     sec
        rts
@n:     clc
        rts
; J7URL an PDST schreiben
js7_uput:
        LDAL J7URL
        and #$00FF
        tay
@l:     tyx
        LDALX J7URL
        sep #$20
        sta [PDST],y
        rep #$20
        dey
        bpl @l
        rts
; Adresse an PDST nach J7OLD, dann J7URL eintragen
js7_ucopy:
        jsr js7_iurl
        ldy #190
@l:     lda [PDST],y
        tyx
        sep #$20
        STALX J7OLD
        rep #$20
        dey
        bpl @l
        jmp js7_uput
js7_urest:
        jsr js7_iurl
        ldy #190
@l:     tyx
        LDALX J7OLD
        sep #$20
        sta [PDST],y
        rep #$20
        dey
        bpl @l
        rts
; Pruefsumme der Adresse an PDST -> J7HS
js7_hcur:
        lda [PDST]
        and #$00FF
        STAL J7A
        lda #$1505
        STAL J7HS
        ldy #1
@l:     tya
        dec a
        CMPL J7A
        bcs @r
        lda [PDST],y
        jsr js7_hadd
        iny
        bra @l
@r:     rts
js7_hurl:
        lda #$1505
        STAL J7HS
        LDAL J7URL
        and #$00FF
        STAL J7A
        ldx #1
@l:     txa
        dec a
        CMPL J7A
        bcs @r
        LDALX J7URL
        jsr js7_hadd
        inx
        bra @l
@r:     rts
js7_hadd:
        and #$00FF
        STAL J7B
        LDAL J7HS               ; h = h * 33 + c
        asl
        asl
        asl
        asl
        asl
        ADCL J7HS
        ADCL J7B
        STAL J7HS
        rts
; Bild J7R mit Pruefsumme J7HS im Speicher merken (wenn es da ist)
js7_cput:
        LDAL J7R
        asl
        tax
        lda IMGH,x
        beq @r
        jsr js7_cfind
        bcs @set
        LDAL J7CN
        cmp #J7CAM
        bcc @n
        lda #0                  ; voll: von vorn ueberschreiben
@n:     tay
        inc a
        STAL J7CN
        tya
        asl
        asl
        asl
        tax
@set:   LDAL J7HS
        STALX J7CA
        phx
        LDAL J7R
        asl
        tay
        lda IMGO,y
        plx
        STALX J7CA+2
        phx
        LDAL J7R
        asl
        tay
        lda IMGW,y
        plx
        STALX J7CA+4
        phx
        LDAL J7R
        asl
        tay
        lda IMGH,y
        plx
        STALX J7CA+6
@r:     rts
; Pruefsumme J7HS im Speicher? C=1, X = Eintrag
js7_cfind:
        ldx #0
@l:     txa
        lsr
        lsr
        lsr
        CMPL J7CN
        bcs @no
        LDALX J7CA
        CMPL J7HS
        beq @y
        txa
        clc
        adc #8
        tax
        bra @l
@no:    clc
        rts
@y:     sec
        rts
; aus dem Speicher holen? C=1 (X = Eintrag)
js7_cget:
        jmp js7_cfind
; Eintrag X -> Bild J7R
js7_cset:
        LDAL J7R
        asl
        tay
        LDALX J7CA+2
        sta IMGO,y
        LDALX J7CA+4
        sta IMGW,y
        LDALX J7CA+6
        sta IMGH,y
        rts

; ---------- Vorladen (new Image().src), DB = Hauptbank ----------
js7_pre:
        JSENTER
        lda J7PN
        bne @g
        plb
        rts
@g:     lda J7PR
        jsr js7_urlx
        lda J7PR+2
        sta J7PR
        lda J7PR+4
        sta J7PR+2
        lda J7PR+6
        sta J7PR+4
        dec J7PN
        plb
        lda IMGN                ; freier Platz in der Bildbank?
        cmp #IMGMAX
        bcc *+3
        rts
        STAL J7R
        jsr js7_hurl            ; schon geholt?
        jsr js7_cfind
        bcc *+3
        rts
        lda #0                  ; schon auf der Seite?
        STAL J7I
@p:     LDAL J7I
        cmp IMGN
        bcs @ld
        jsr js7_iurla
        jsr js7_ueq
        bcc *+3
        rts
        LDAL J7I
        inc a
        STAL J7I
        bra @p
@ld:    jsr js7_iurl
        jsr js7_uput
        LDAL J7R
        asl
        tax
        stz IMGH,x
        LDAL J7R
        sta IMGI
        JSLF xf_w_imgone
        bcs @x
        jsr js7_hurl
        jsr js7_cput
@x:     lda #1                  ; Statuszeile wieder herstellen
        STAL WSTF
        LDAL J7R                ; Platz bleibt frei
        asl
        tax
        stz IMGH,x
        rts

; ---------- Heap aufraeumen (DB = JS-Bank, keine Funktion aktiv) ----------
js7_gc:
        lda HTOP
        cmp #HEAP+$3000         ; erst ab 12 KB
        bcs @g
        rts
@g:     stz J7GE
        stz J7GD
        lda #1
        sta J7GM
        jsr js7_roots
        lda J7GE
        cmp #$4000
        bcc @ok
        rts
@ok:    stz J7GM
        lda #JOUT
        sta J7GT
        jsr js7_roots
        lda J7GT                ; zurueck an den Heap-Anfang
        sec
        sbc #JOUT
        sta J7GS
        ldx #0
@c:     cpx J7GS
        bcs @e
        lda JOUT,x
        sta HEAP,x
        inx
        inx
        bra @c
@e:     lda J7GS
        clc
        adc #HEAP
        sta HTOP
        rts
; alle Wurzeln
js7_roots:
        ldx #GVAR               ; globale Variablen
@g:     cpx GTOP
        bcs @g2
        phx
        txa
        clc
        adc #VE_T
        tax
        jsr js7_gval
        pla
        clc
        adc #VE_SZ
        tax
        bra @g
@g2:    ldx #0                  ; Formularnamen
@f:     phx
        lda JFNAME,x
        jsr js7_gstr
        plx
        ldy J7GM
        bne @f1
        sta JFNAME,x
@f1:    inx
        inx
        cpx #8
        bcc @f
        ldx #0                  ; Zeitgeber
@t:     lda J7TM,x
        beq @t1
        phx
        lda J7TM+6,x
        jsr js7_gstr
        plx
        ldy J7GM
        bne @t1
        sta J7TM+6,x
@t1:    txa
        clc
        adc #8
        tax
        cpx #J7TMN*8
        bcc @t
        ldx #0                  ; Bildwechsel
@s:     txa
        lsr
        lsr
        cmp J7SN
        bcs @p
        phx
        lda J7SW+2,x
        jsr js7_gstr
        plx
        ldy J7GM
        bne @s1
        sta J7SW+2,x
@s1:    inx
        inx
        inx
        inx
        bra @s
@p:     ldx #0                  ; Vorladen
@p1:    txa
        lsr
        cmp J7PN
        bcs @r
        phx
        lda J7PR,x
        jsr js7_gstr
        plx
        ldy J7GM
        bne @p2
        sta J7PR,x
@p2:    inx
        inx
        bra @p1
@r:     rts
; Wert an X (Art, unten, oben)
js7_gval:
        lda a:0,x
        cmp #T_STR
        bne @o
        phx
        lda a:2,x
        jsr js7_gstr
        bra @w
@o:     cmp #T_OBJ
        bne @r
        phx
        lda a:2,x
        jsr js7_gobj
@w:     plx
        ldy J7GM
        bne @r
        sta a:2,x
@r:     rts
; Text an A -> A (neue Lage)
js7_gstr:
        cmp #HEAP
        bcc @r
        cmp #HEAPE
        bcs @r
        tax
        lda a:0,x
        cmp #HEAPE-HEAP
        bcs @x
        clc
        adc #2
        jmp js7_gmove
@x:     txa
@r:     rts
; Objekt an A -> A
js7_gobj:
        cmp #HEAP
        bcc @r
        cmp #HEAPE
        bcs @r
        tax
        lda a:0,x
        cmp #$FFFF              ; schon umgezogen
        bne @k
        lda a:2,x
@r:     rts
@k:     ldy #16
        cmp #HO_DATE
        beq @sz
        ldy #8
        cmp #HO_IMG
        beq @sz
        cmp #HO_ARR
        beq @arr
        txa                     ; unbekannt: lassen
        rts
@arr:   lda a:4,x               ; 6 + 6 * Platz
        asl
        clc
        adc a:4,x
        asl
        clc
        adc #6
        tay
@sz:    inc J7GD
        lda J7GD
        cmp #9
        bcc @d
        lda #$FFFF              ; zu tief: nicht aufraeumen
        sta J7GE
        dec J7GD
        txa
        rts
@d:     phx                     ; alte Lage
        tya
        jsr js7_gmove           ; -> A neue Lage (Probelauf: alte)
        plx
        pha
        lda J7GM
        bne @sc
        lda #$FFFF              ; altes Objekt: umgezogen nach ...
        sta a:0,x
        lda 1,s
        sta a:2,x
        lda 1,s                 ; Kopie durchgehen
        sec
        sbc #HEAP
        clc
        adc #JOUT
        tax
@sc:    lda a:0,x
        cmp #HO_IMG
        bne @a
        inx
        inx
        jsr js7_gval
        bra @e
@a:     cmp #HO_ARR
        bne @e
        lda a:2,x
        pha                     ; Anzahl
        txa
        clc
        adc #6
        tax
@al:    lda 1,s
        beq @ae
        dec a
        sta 1,s
        phx
        jsr js7_gval
        pla
        clc
        adc #6
        tax
        bra @al
@ae:    pla
@e:     dec J7GD
        pla
        rts
; A Bytes ab X umziehen -> A = neue Lage (Probelauf: nur zaehlen, A = X)
js7_gmove:
        ldy J7GM
        beq @cp
        clc
        adc J7GE
        bcc @s
        lda #$FFFF
@s:     sta J7GE
        txa
        rts
@cp:    sta J7GS
        ldy J7GT
@l:     lda J7GS
        beq @d
        lda a:0,x
        sep #$20
        sta a:0,y
        rep #$20
        inx
        iny
        dec J7GS
        bra @l
@d:     lda J7GT
        sty J7GT
        sec
        sbc #JOUT
        clc
        adc #HEAP
        rts

; ---------- Variablen (Bank X6) ----------
WSTAT:  .res 84                 ; Statuszeile (Laenge + 80)
WSDEF:  .res 84                 ; defaultStatus
WSTF:   .res 2                  ; 1: Statuszeile neu zeigen
J7HL:   .res 2                  ; Link unter der Maus (Stelle des $01, 0 keiner)
J7MX:   .res 2
J7MY:   .res 2
J7PE:   .res 2                  ; <a> mit Maus-Handlern wartet auf ho_a
J7PO:   .res 4
J7PU:   .res 4
J7IP:   .res 2                  ; <img> wartet auf img_reg
J7IMBK: .res 2
J7A:    .res 2
J7B:    .res 2
J7C:    .res 2
J7D:    .res 2
J7I:    .res 2
J7R:    .res 2                  ; Bild (Bildwechsel)
J7OH:   .res 2
J7HS:   .res 2                  ; Pruefsumme
J7CN:   .res 2                  ; Bild-Speicher: Eintraege
J7CA:   .res J7CAM*8
J7URL:  .res 192
J7OLD:  .res 192
