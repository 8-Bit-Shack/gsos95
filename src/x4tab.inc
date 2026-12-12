; ================================================================
; GS/OS95 Browser: Reiter (Tabs), bis zu drei Seiten im Speicher (XCODE4)
; Strg-T neuer Reiter (Startseite), Strg-N naechster Reiter, Strg-W
; Reiter schliessen. Ein Reiter = Seite wie beim Zurueck-Speicher (wc_copy)
; + Verlauf ($FE80..$FFFF, HISN, HISP, Zurueck-Griffe WKH, Bildlage).
; Im Fenstertitel steht dann "(2/3)".
; ================================================================
TB_MAX = 3
TB_SZ  = WC_SZ+$180+32
TB_X   = WC_SZ                  ; dahinter: Verlauf und Variablen
; Taste A: C=0 keine Reiter-Taste (A bleibt). C=1: A = 1 Startseite laden,
; 2 wiederhergestellte Seite zeigen (WCRES gesetzt, web_go), 3 nichts
xf_tab_key:
        cmp #$14                ; Strg-T
        beq tb_new
        cmp #$0E                ; Strg-N
        bne @w
        jmp tb_next
@w:     cmp #$17                ; Strg-W
        bne @no
        jmp tb_close
@no:    clc
        rtl
; neuer Reiter
tb_new: LDAL TBNUM
        bne @h
        lda #1                  ; erster Aufruf: die jetzige Seite ist Reiter 1
        STAL TBNUM
        lda #0
        STAL TBCUR
@h:     LDAL TBNUM
        cmp #TB_MAX
        bcc @ok
        lda #3
        sec
        rtl
@ok:    stz JSON
        LDAL TBCUR              ; jetzige Seite sichern
        jsr tb_save
        bcs @fail
        LDAL TBNUM
        STAL TBCUR
        inc a
        STAL TBNUM
        lda #0                  ; leerer Verlauf, keine Zurueck-Griffe
        sta HISN
        ldx #10
@z:     STALX WKH
        dex
        dex
        bpl @z
        jsr wf_ptr              ; Seite gilt als leer (kein his_push)
        ldy #WB_BASE
        lda #0
        jsr fx_wr
        lda #1
        sec
        rtl
@fail:  lda #3
        sec
        rtl
; naechster Reiter
tb_next:
        LDAL TBNUM
        cmp #2
        bcs @g
        lda #3
        sec
        rtl
@g:     LDAL TBCUR
        jsr tb_save
        bcc @s
        lda #3
        sec
        rtl
@s:     LDAL TBCUR
        inc a
        CMPL TBNUM
        bcc @c
        lda #0
@c:     STAL TBCUR
        jsr tb_load
        lda #2
        sec
        rtl
; Reiter schliessen: Zurueck-Griffe frei, Reiter dahinter ruecken vor
tb_close:
        LDAL TBNUM
        cmp #2
        bcs @g
        lda #3
        sec
        rtl
@g:     ldx #0                  ; Griffe dieses Reiters weg
@f:     phx
        LDALX WKH
        STAL WKT
        LDALX WKH+2
        STAL WKT2
        ORAL WKT
        beq @n
        LDAL WKT2
        pha
        LDAL WKT
        pha
        TOOL $1002              ; DisposeHandle
@n:     plx
        inx
        inx
        inx
        inx
        cpx #12
        bcc @f
        LDAL TBCUR              ; Block des Reiters frei, dahinter aufruecken
        jsr tb_free
        LDAL TBCUR
        asl
        asl
        tax
@m:     LDALX TBH+4
        STALX TBH
        LDALX TBH+6
        STALX TBH+2
        inx
        inx
        inx
        inx
        cpx #(TB_MAX-1)*4
        bcc @m
        lda #0
        STALX TBH
        STALX TBH+2
        LDAL TBNUM
        dec a
        STAL TBNUM
        LDAL TBCUR
        CMPL TBNUM
        bcc @l
        lda #0
        STAL TBCUR
@l:     LDAL TBCUR
        jsr tb_load
        LDAL TBNUM              ; nur noch einer: Block weg, Zaehlung aus
        cmp #2
        bcs @r
        lda #0
        jsr tb_free
        lda #0
        STAL TBNUM
@r:     lda #2
        sec
        rtl
; Block von Reiter A freigeben
tb_free:
        asl
        asl
        tax
        LDALX TBH
        STAL WKT
        LDALX TBH+2
        STAL WKT2
        ORAL WKT
        beq @r
        lda #0
        STALX TBH
        STALX TBH+2
        LDAL WKT2
        pha
        LDAL WKT
        pha
        TOOL $1002
@r:     rts
; Seite + Verlauf in den Block von Reiter A (anlegen, wenn noetig). C=1 kein Speicher
tb_save:
        asl
        asl
        STAL TBSLOT
        tax
        LDALX TBH+2
        STAL WKT2
        LDALX TBH
        ORAL WKT2
        bne @have
        pha
        pha
        pea TB_SZ>>16
        pea TB_SZ&$FFFF
        lda USERID
        pha
        pea $C010
        pea $0000
        pea $0000
        TOOL $0902              ; NewHandle
        pla
        STAL WKT
        pla
        STAL WKT2
        bcc @ok
        rts
@ok:    LDAL TBSLOT
        tax
        LDAL WKT
        STALX TBH
        LDAL WKT2
        STALX TBH+2
@have:  lda #0
        jsr tb_copy
        clc
        rts
; Reiter A zurueckholen: Seite, Verlauf; danach wie beim Zurueck (Bilder neu)
tb_load:
        pha                     ; (xf_bro_rst kommt mit A = 0 zurueck: ohne das hier
        JSLF xf_bro_rst         ; kam immer Reiter 1) Skripte, Lauftext usw. gehoeren zur alten Seite
        pla
        asl
        asl
        STAL TBSLOT
        lda #1
        jsr tb_copy
        lda #0                  ; Bilder neu holen, neu umbrechen
        ldx #IMGMAX*2-2
@i:     sta IMGO,x
        sta IMGW,x
        sta IMGH,x
        dex
        dex
        bpl @i
        stz IMGNX
        stz WRAPW
        stz NLINES
        lda #$FFFF
        sta FFOC
        jsr wf_ptr
        ldx #WB_BASE            ; Adresse = Seite des Reiters
        ldy #WB_URL
        jsr wf_bscp
        ldx #WB_BASE
        ldy #WB_TURL
        jsr wf_bscp
        lda #1
        sta WCRES
        sta WBACK
        sta WHASC               ; Farben: am Zeilenanfang suchen
        lda #$FFFF
        sta DLNP
        rts
; Kopie Seite <-> Block TBSLOT (A = 0 hin, 1 zurueck)
tb_copy:
        STAL WKDIR
        LDAL TBSLOT
        tax
        LDALX TBH
        sta LP2
        LDALX TBH+2
        sta LP2+2
        jsr wc_copyp            ; Seite wie beim Zurueck-Speicher
        LDAL WKDIR              ; Verlauf $FE80..$FFFF
        pha
        lda #$FE80
        ldx #TB_X
        ldy #$180
        jsr wc_blk
        pla
        STAL WKDIR
        LDAL WKP                ; Variablen
        clc
        adc #TB_X+$180
        sta LP2
        LDAL WKP+2
        sta LP2+2
        ldy #0
        ldx #0
@v:     phx
        LDALX tb_vars
        tax
        LDAL WKDIR
        bne @b
        lda a:0,x
        sta [LP2],y
        bra @n
@b:     lda [LP2],y
        sta a:0,x
@n:     plx
        iny
        iny
        inx
        inx
        cpx #6*2
        bcc @v
        ldx #0                  ; Zurueck-Griffe (diese Bank)
@k:     LDAL WKDIR
        bne @kb
        LDALX WKH
        sta [LP2],y
        bra @kn
@kb:    lda [LP2],y
        STALX WKH
@kn:    iny
        iny
        inx
        inx
        cpx #12
        bcc @k
        rts
tb_vars: .addr HISN, HISP, HISP+2, HISP+4, PAGE, WRPAGE
; Fenstertitel: " (2/3)" anhaengen, wenn mehrere Reiter
xf_tab_ttl:
        LDAL TBNUM
        cmp #2
        bcc @r
        lda #' '
        sep #$20
        STAL TBT
        lda #'('
        STAL TBT+1
        LDAL TBCUR
        clc
        adc #'1'
        STAL TBT+2
        lda #'/'
        STAL TBT+3
        LDAL TBNUM
        clc
        adc #'0'
        STAL TBT+4
        lda #')'
        STAL TBT+5
        rep #$20
        lda #TBT
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        lda #6
        sta WDN
        JSLF xf_wd_chars
@r:     rtl
TBNUM:  .res 2                  ; 0 = keine Reiter (nur die Seite)
TBCUR:  .res 2
TBSLOT:    .res 2
TBH:    .res 4*TB_MAX
TBT:    .res 6
