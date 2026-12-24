; ================================================================
; GS/OS95: Browser-Erweiterungen in XCODE4 (Code2 ist voll)
; ================================================================
; Bank der Terminal-Schriften (vt.inc) -> A
xf_vtfnt:
        phk
        phk
        pla
        and #$00FF
        rtl
        .include "vtfont.inc"
        .include "vtfont4.inc"

; ---------- Suchen auf der Seite (Strg-F, Strg-G, "/Text" in der Adresszeile) ----------
; Strg-F: Adresszeile auf "/" setzen. Strg-G: weitersuchen.
xf_wfkey:
        cmp #$07
        bne @f
        LDAL WFQPAT
        and #$00FF
        beq @f
        LDAL WFQN               ; ab der Zeile nach dem letzten Treffer
        inc a
        jsr wf_run
        rtl
@f:     jsr wf_ptr
        ldy #WB_URL
        lda #$2F01              ; Laenge 1, "/"
        sta [PSRC],y
        lda #1
        sta ADRFOC
        stz ADRSEL
        lda #$FFFF
        sta ADRCUR
        CALL redraw_top
        rtl
; Enter mit "/Text" in der Adresszeile
xf_wfind:
        jsr wf_ptr
        ldy #WB_URL
        lda [PSRC],y
        and #$00FF
        dec a                   ; ohne "/"
        cmp #40
        bcc @l
        lda #39
@l:     sta TMP
        STAL WFQLEN
        sep #$20
        STAL WFQPAT
        rep #$20
        ldx #0
@c:     cpx TMP
        bcs @e
        txa
        clc
        adc #WB_URL+2
        tay
        lda [PSRC],y
        jsr wf_fold
        sep #$20
        STALX WFQPAT+1
        rep #$20
        inx
        bra @c
@e:     ldx #WB_BASE            ; Adresszeile wieder auf die Seite
        ldy #WB_URL
        jsr wf_bscp
        LDAL WFQPAT
        and #$00FF
        beq @r
        lda PAGE
        jsr wf_run
@r:     CALL redraw_top
        rtl
; Zeiger PSRC auf den Puffer
wf_ptr: lda NWB
        sta PSRC+2
        stz PSRC
        rts
; Zeichenkette (Laenge + Text) im Puffer von X nach Y
wf_bscp:
        stx TMP
        sty TMP2
        txy
        lda [PSRC],y
        and #$00FF
        tax
@l:     txy                     ; von hinten nach vorn, Laengenbyte zuletzt
        tya
        clc
        adc TMP
        tay
        lda [PSRC],y
        pha
        txa
        clc
        adc TMP2
        tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
        dex
        bpl @l
        rts
; Buchstabe A (Byte) vereinheitlichen: A-Z -> a-z, Ä Ö Ü -> ä ö ü
wf_fold:
        and #$00FF
        cmp #'A'
        bcc @u
        cmp #'Z'+1
        bcs @u
        ora #$20
        rts
@u:     cmp #$83
        bcc @r
        cmp #$86
        bcs @r
        sec
        sbc #3
@r:     rts

; ab Zeile A suchen; Treffer: Seite dorthin, Statuszeile
wf_run: STAL WFQL
        jsr wf_ptr
@ln:    LDAL WFQL
        cmp NLINES
        bcc @go
        lda #$FFFF              ; nichts (mehr): beim naechsten Mal von vorn
        STAL WFQN
        lda #ws_nfnd
        ldx LANG
        beq @nf
        lda #ws_nfnd_en
@nf:    sta STMSG
        stz STXK
        CALL redraw_top
        rts
@go:    asl                     ; Zeilensatz: Anfang, Ende
        sta TMP
        asl
        clc
        adc TMP
        clc
        adc #WB_LIN
        tay
        lda [PSRC],y
        STAL WFQP
        LDAL WFQL
        inc a
        cmp NLINES
        bcs @te
        tya
        clc
        adc #6
        tay
        lda [PSRC],y
        bra @se
@te:    lda TXTEND
@se:    STAL WFQE
@p:     LDAL WFQP                ; jede Stelle der Zeile
        CMPL WFQE
        bcs @nx
        tay
        lda [PSRC],y
        and #$00FF
        cmp #$20
        bcs @try
        jsr wf_skip             ; Steuerzeichen mit Angaben
        bra @p
@try:   jsr wf_cmp
        bcs @hit
        INCL WFQP
        bra @p
@nx:    INCL WFQL
        brl @ln
@hit:   LDAL WFQL
        STAL WFQN
        sec                     ; zwei Zeilen Vorlauf
        sbc #2
        bpl @a
        lda #0
@a:     cmp MAXPG
        bcc @b
        lda MAXPG
@b:     sta PAGE
        LDAL WFQL
        inc a
        sta STNUM
        lda #ws_fnd
        ldx LANG
        beq @fd
        lda #ws_fnd_en
@fd:    sta STMSG
        lda #1
        sta STXK
        CALL redraw_top
        rts
; Steuerzeichen bei WFQP ueberspringen
wf_skip:
        cmp #$01                ; Link: $01 n Ziel(n)
        bne @a
        iny
        lda [PSRC],y
        and #$00FF
        clc
        adc #2
        bra @add
@a:     cmp #$17                ; Spalte: 2 Angaben
        bne @b
        lda #3
        bra @add
@b:     ldx #0
@l:     CMPLX wf_p1
        beq @one
        inx
        inx
        cpx #14
        bcc @l
        lda #1
        bra @add
@one:   lda #2
@add:   clc
        ADCL WFQP
        STAL WFQP
        rts
wf_p1:  .word $14, $18, $19, $1A, $1C, $1D, $12
; passt das Muster bei WFQP? C=1 ja
wf_cmp: LDAL WFQP
        tay
        ldx #0
@l:     txa
        CMPL WFQLEN
        bcs @y
        lda [PSRC],y
        jsr wf_fold
        sta TMP
        LDALX WFQPAT+1
        and #$00FF
        cmp TMP
        bne @n
        iny
        inx
        bra @l
@y:     sec
        rts
@n:     clc
        rts
WFQPAT:  .res 41
WFQLEN:  .res 2
WFQL:    .res 2
WFQN:   .res 2
WFQP:    .res 2
WFQE:    .res 2

; ---------- Formulare: Passwort-, Ankreuz- und Optionsfelder ----------
; Feldsatz (forms.inc, 100 Bytes): +0 Art (1 Text, 6 angekreuzt, 7 nicht),
; +1 Formular, +2 Name, +34 Wert, +98 Optionsfeld (radio), +99 Passwort
fx_rec: and #$00FF              ; Feld A -> Offset des Satzes
        sta TMP
        asl
        asl
        sta TMP2                ; *4
        asl
        asl
        asl
        clc
        adc TMP2                ; *36
        sta TMP2
        lda TMP
        xba
        lsr
        lsr                     ; *64
        clc
        adc TMP2
        clc
        adc #WB_FLD
        rts
fx_rd:  lda [PSRC],y
        and #$00FF
        rts
fx_wr:  sep #$20
        sta [PSRC],y
        rep #$20
        rts
; neues Feld A: Art der Eingabe (WB_ITYP) merken
xf_fld_new:
        STAL FKNI
        jsr wf_ptr
        LDAL FKNI
        jsr fx_rec
        STAL FKR
        ldy #WB_ITYP
        jsr fx_rd
        beq @n
        ldy #WB_ITYP+1
        lda [PSRC],y
        ora #$2020
@n:     STAL FKT
        LDAL FKR
        clc
        adc #98
        tay
        LDAL FKT
        cmp #$6172              ; "ra"dio
        beq @r
        lda #0
        bra @r1
@r:     lda #1
@r1:    jsr fx_wr
        iny
        LDAL FKT
        cmp #$6170              ; "pa"ssword
        beq @p
        lda #0
        bra @p1
@p:     lda #1
@p1:    jsr fx_wr
        ldx #0                  ; "fi"le: Dateifeld (Hochladen, Bank X6)
        LDAL FKT
        cmp #$6966
        bne @f
        inx
@f:     LDAL FKNI
        JSLF xf_up_mark
        rtl
FKNI:    .res 2
; Ankreuzfeld A zeichnen (WLX, DLY)
xf_chk_draw:
        pha
        jsr wf_ptr
        pla
        jsr fx_rec
        STAL FKR
        lda WLX
        inc a
        sta RX
        lda DLY
        sta RY
        lda #9
        sta RW
        sta RH
        lda #WHITE
        CALL setcolor
        CALL fillrect
        lda #DKGRAY
        sta C1
        lda #GRAY
        sta C2
        CALL bevel
        lda #$FFFF              ; Textfarbe danach neu setzen lassen
        sta DCOL
        LDAL FKR
        tay
        jsr fx_rd
        cmp #6
        bne @r
        lda #BLACK
        CALL setcolor
        LDAL FKR
        clc
        adc #98
        tay
        jsr fx_rd
        bne @rad
        inc RX                  ; Haken: Quadrat 5x5
        inc RX
        inc RY
        inc RY
        lda #5
        sta RW
        sta RH
        CALL fillrect
        rtl
@rad:   lda RX                  ; Punkt: 3x5 und 5x3 (rund)
        clc
        adc #3
        sta RX
        inc RY
        inc RY
        lda #3
        sta RW
        lda #5
        sta RH
        CALL fillrect
        dec RX
        inc RY
        lda #5
        sta RW
        lda #3
        sta RH
        CALL fillrect
@r:     rtl
; Klick auf Ankreuz-/Optionsfeld A
xf_chk_click:
        pha
        jsr wf_ptr
        pla
        jsr fx_rec
        STAL FKR
        clc
        adc #98
        tay
        jsr fx_rd
        bne @radio
        LDAL FKR                ; Ankreuzfeld: umschalten (6 <-> 7)
        tay
        jsr fx_rd
        eor #1
        jsr fx_wr
        rtl
@radio: LDAL FKR                ; Optionsfeld: die anderen der Gruppe aus
        inc a
        tay
        jsr fx_rd
        STAL FKF
        lda #0
        STAL FKI
@l:     LDAL FKI
        cmp HNFLD
        bcs @me
        jsr fx_rec
        STAL FKQ
        tay
        jsr fx_rd
        cmp #6
        bcc @nx
        LDAL FKQ
        clc
        adc #98
        tay
        jsr fx_rd
        beq @nx
        LDAL FKQ
        inc a
        tay
        jsr fx_rd
        CMPL FKF
        bne @nx
        jsr fx_same             ; gleicher Name?
        bcc @nx
        LDAL FKQ
        tay
        lda #7
        jsr fx_wr
@nx:    INCL FKI
        bra @l
@me:    LDAL FKR
        tay
        lda #6
        jsr fx_wr
        rtl
; Name von FKQ gleich Name von FKR? C=1 ja
fx_same:
        LDAL FKR
        clc
        adc #F_NAME
        tay
        jsr fx_rd
        STAL FKN
        ldx #0
@l:     txa
        CMPL FKN
        beq @c
        bcs @y
@c:     LDAL FKR
        clc
        adc #F_NAME
        STAL FKT
        txa
        clc
        ADCL FKT
        tay
        jsr fx_rd
        STAL FKT
        LDAL FKQ
        clc
        adc #F_NAME
        STAL FKT2
        txa
        clc
        ADCL FKT2
        tay
        jsr fx_rd
        CMPL FKT
        bne @n
        inx
        bra @l
@y:     sec
        rts
@n:     clc
        rts
; Feldtext zeichnen; Passwortfeld: Sternchen (PDST/WDN von f_valptr, FI)
xf_fchars:
        jsr fx_ispw
        bcc @d
        lda WDN
        cmp #64
        bcc @n
        lda #64
@n:     sta WDN
        tax
        lda #'*'
@s:     dex
        bmi @p
        sep #$20
        STALX FSTAR
        rep #$20
        bra @s
@p:     lda #FSTAR
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
@d:     JSLF xf_wd_chars
        rtl
; Passwortfeld FI? Breite der Schreibmarke = FCUR Sternchen -> A, C=1
xf_pw_w:
        jsr fx_ispw
        bcc @r
        lda #'*'
        JSLF xf_glw
        inc a                   ; + 1 Punkt Abstand
        ldx FCUR
        CALL gmul
        sec
@r:     rtl
; Feld FI ein Passwortfeld? C=1 ja (PDST bleibt)
fx_ispw:
        lda PSRC
        pha
        lda PSRC+2
        pha
        jsr wf_ptr
        lda FI
        jsr fx_rec
        STAL FKR
        tay
        jsr fx_rd
        cmp #1
        bne @no
        LDAL FKR
        clc
        adc #99
        tay
        jsr fx_rd
        beq @no
        pla
        sta PSRC+2
        pla
        sta PSRC
        sec
        rts
@no:    pla
        sta PSRC+2
        pla
        sta PSRC
        clc
        rts
FKR:    .res 2
WCJS:   .res 12             ; je Platz: Seite hatte JavaScript
FKT:    .res 2
FKT2:   .res 2
FKF:    .res 2
FKI:    .res 2
FKQ:    .res 2
FKN:    .res 2
FSTAR:  .res 64

; ---------- Zurueck aus dem Speicher ----------
; Fuer jede Seite im Verlauf (3 Plaetze wie WB_HIS) ein Speicherblock mit
; Text+Formularen ($8000..$C7FF), Titel/Adresse ($FC00..$FE7F), Bild-/Optionsadressen
; (Bildbank $B000..$BFFF) und den Seitenvariablen. Bilder werden danach neu geholt.
WC_SZ   = $4800+$280+$1000+64
WC_V    = $4800+$280+$1000
; Seite merken, bevor eine neue geladen wird (aus his_push)
xf_wc_save:
        jsr wf_ptr
        ldy #WB_BASE
        jsr fx_rd
        bne *+5
        jmp @r
        cmp #127
        bcc *+5
        jmp @r
        lda HISN
        cmp #3
        bcc @s
        lda #0                  ; Platz 0 faellt weg, die anderen ruecken nach
        jsr wc_free
        ldx #0
@sh:    LDALX WKH+4
        STALX WKH
        inx
        inx
        cpx #8
        bcc @sh
        lda #0
        STAL WKH+8
        STAL WKH+10
        LDAL WCJS+4             ; JavaScript-Merker ruecken mit
        STAL WCJS
        LDAL WCJS+8
        STAL WCJS+4
        lda #2
@s:     asl
        asl
        STAL WKI
        tax
        LDALX WKH
        STAL WKT
        LDALX WKH+2
        ORAL WKT
        bne @have
        pha                     ; neuer Block
        pha
        pea $0000
        pea WC_SZ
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
        bcs @r
        LDAL WKI
        tax
        LDAL WKT
        STALX WKH
        LDAL WKT2
        STALX WKH+2
@have:  LDAL WKI                ; Seite mit JavaScript: zurueck laedt neu
        tax
        lda JSUSE
        STALX WCJS
        lda #0
        jsr wc_copy             ; Seite -> Block
@r:     jsr wf_ptr              ; (his_push liest weiter ueber PSRC)
        rtl

; Aus web_back: Seite aus dem Block holen (HISN schon zurueckgezaehlt).
; Gelungen: WCRES = 1, web_go laedt dann nicht.
xf_wc_back:
        lda HISN
        cmp #3
        bcs @r
        asl
        asl
        STAL WKI
        tax
        LDALX WCJS              ; mit JavaScript: neu laden
        bne @r
        LDALX WKH
        STAL WKT
        LDALX WKH+2
        ORAL WKT
        beq @r
        lda #1
        jsr wc_copy             ; Block -> Seite
        lda #0                  ; Bilder: neu holen
        ldx #IMGMAX*2-2
@i:     sta IMGO,x
        sta IMGW,x
        sta IMGH,x
        dex
        dex
        bpl @i
        stz IMGNX
        stz WRAPW               ; neu umbrechen
        stz NLINES
        lda WRPAGE
        sta PAGE
        lda #$FFFF
        sta FFOC
        jsr wf_ptr
        ldx #WB_BASE            ; Adresszeile = Seite
        ldy #WB_URL
        jsr wf_bscp
        JSLF xf_bro_rst         ; Skripte, Lauftext usw. gehoeren zur neueren Seite
        lda #1
        sta WCRES
        sta WHASC               ; Farben: am Zeilenanfang suchen
        lda #$FFFF
        sta DLNP
@r:     rtl

; Block WKI freigeben (A = Platz*4 wird nicht gebraucht: Platz 0)
wc_free:
        LDAL WKH
        STAL WKT
        ORAL WKH+2
        beq @r
        LDAL WKH+2
        pha
        LDAL WKT
        pha
        TOOL $1002              ; DisposeHandle
@r:     rts

; Kopieren zwischen Seite und Block WKI: A = 0 Seite -> Block, 1 zurueck
wc_copy:
        STAL WKDIR
        LDAL WKI                ; Zeiger aus dem Griff
        tax
        LDALX WKH
        sta LP2
        LDALX WKH+2
        sta LP2+2
wc_copyp:                       ; (LP2 = Griff, WKDIR gesetzt)
        ldy #2
        lda [LP2],y
        STAL WKP+2
        lda [LP2]
        STAL WKP
        lda #$8000              ; Text und Formulare
        ldx #0
        ldy #$4800
        jsr wc_blk
        lda #$FC00              ; Titel, Adressen
        ldx #$4800
        ldy #$280
        jsr wc_blk
        lda IMBK                ; Bild-/Optionsadressen in der Bildbank
        STAL WKB
        lda #$B000
        ldx #$4A80
        ldy #$1000
        jsr wc_blk2
        LDAL WKP                ; Variablen
        clc
        adc #WC_V
        sta LP2
        LDAL WKP+2
        sta LP2+2
        ldx #0
        ldy #0
@v:     phx
        LDALX wc_vars
        tax
        LDAL WKDIR
        bne @vb
        lda a:$0000,x
        sta [LP2],y
        bra @vn
@vb:    lda [LP2],y
        sta a:$0000,x
@vn:    plx
        iny
        iny
        inx
        inx
        cpx #WC_NV*2
        bcc @v
        rts
wc_vars: .addr TXTEND, IMGN, HNF, HNFLD, OPTN, USCH, HPLAIN
         .addr IMGLK, IMGLK+2, IMGLK+4, IMGLK+6, IMGLK+8, IMGLK+10, IMGLK+12, IMGLK+14
WC_NV   = 15
; Bereich ab A (Bank NWB) <-> Block ab X, Y Bytes
wc_blk: pha
        lda NWB
        STAL WKB
        pla
wc_blk2:
        sta PSRC                ; Seite: WKB:A
        LDAL WKB
        sta PSRC+2
        txa                     ; Block: WKP + X
        clc
        ADCL WKP
        sta PDST
        LDAL WKP+2
        sta PDST+2
        tya
        STAL WKN
        ldy #0
        LDAL WKDIR
        bne @back
@l:     lda [PSRC],y
        sta [PDST],y
        iny
        iny
        tya
        CMPL WKN
        bcc @l
        rts
@back:  lda [PDST],y
        sta [PSRC],y
        iny
        iny
        tya
        CMPL WKN
        bcc @back
        rts
WKH:    .res 12                 ; Griffe der drei Plaetze
WKI:    .res 2
WKT:    .res 2
WKT2:   .res 2
WKP:    .res 4
WKB:    .res 2
WKN:    .res 2
WKDIR:  .res 2

; ---------- Verborgene Teile (hidden, style="display:none", aria-hidden="true") ----------
; Name des Attributs (ANAME, Laenge + bis 11 Zeichen) -> HATS: 1 style, 2 aria-hidden, 3 align
xf_at_tgt:
        phy
        stz HATS
        lda #0
        STAL HDSP
        STAL HDS2
        STAL HDS3
        STAL HDS4
        STAL HDS5
        ldx #ha_sty
        jsr ha_eq
        lda #1
        bcs @s
        ldx #ha_aria
        jsr ha_eq
        lda #2
        bcs @s
        ldx #ha_aln
        jsr ha_eq
        lda #3
        bcs @s
        ldx #ha_col             ; <font color=...>
        jsr ha_eq
        bcc @r
        lda #1
        STAL HCCAP
        lda #0
        STAL HCVN
        lda #4
@s:     sta HATS
@r:     ply
        rtl
; Attribut ohne Wert: "hidden" -> HHID
xf_at_bool:
        phy
        ldx #ha_brd             ; <table border>
        jsr ha_eq
        bcc @h
        lda #1
        STAL BRBB
        bra @r
@h:     ldx #ha_hid
        jsr ha_eq
        bcc @r
        lda #1
        sta HHID
@r:     ply
        rtl
ha_eq:  jmp ha_eq2
; Zeichen A des Werts pruefen (A, Y bleiben)
xf_at_put:
        pha
        phy
        and #$00FF
        cmp #' '+1              ; Leerraum zaehlt nicht
        bcs *+5
        jmp @r
        cmp #'A'
        bcc @l
        cmp #'Z'+1
        bcs @l
        ora #$20
@l:     sta TMP
        cmp #'c'                ; Zeichen vor "c" merken (background-color)
        bne @l2
        LDAL HCPV
        STAL HCC
@l2:    jsr hcv_put             ; Farbwert sammeln
        lda TMP
        STAL HCPV
        lda HATS
        cmp #4
        bne @l3
        jmp @r
@l3:    cmp #2
        bne *+5
        jmp @aria
        cmp #3
        bne *+5
        jmp @aln
        ldx #ha_disp            ; style: display:none und text-align:center
        LDAL HDSP
        jsr ha_m
        STAL HDSP
        bcc @s2
        lda #1
        sta HHID
@s2:    ldx #ha_tac
        LDAL HDS2
        jsr ha_m
        STAL HDS2
        bcc @s3
        lda #1
        sta HALC
@s3:    ldx #ha_fwb             ; font-weight:bold / 700
        LDAL HDS3
        jsr ha_m
        STAL HDS3
        bcc @s4
        lda #1
        sta HBLD
@s4:    ldx #ha_fw7
        LDAL HDS4
        jsr ha_m
        STAL HDS4
        bcc @s5
        lda #1
        sta HBLD
@s5:    ldx #ha_colp            ; color: (nicht background-color:)
        LDAL HDS5
        jsr ha_m
        STAL HDS5
        bcc @r
        LDAL HCC
        cmp #'-'
        beq @r
        lda #1
        STAL HCCAP
        lda #0
        STAL HCVN
        bra @r
@aria:  ldx #ha_true
        LDAL HDSP
        jsr ha_m
        STAL HDSP
        bcc @r
        lda #1
        sta HHID
        bra @r
@aln:   ldx #ha_ctr
        LDAL HDSP
        jsr ha_m
        STAL HDSP
        bcc @r
        lda #1
        sta HALC
@r:     ply
        pla
        rtl
; Muster bei X, bisher A Zeichen erkannt, Zeichen TMP -> A neu, C=1 vollstaendig
ha_m:   STAL HMI
        jsr ha_lp
        LDAL HMI
        inc a
        tay
        lda [LP2],y
        and #$00FF
        cmp TMP
        beq @ok
        ldy #1                  ; passt nicht: neu anfangen (erstes Zeichen?)
        lda [LP2],y
        and #$00FF
        cmp TMP
        bne @z
        lda #1
        clc
        rts
@z:     lda #0
        clc
        rts
@ok:    LDAL HMI
        inc a
        STAL HMI
        lda [LP2]
        and #$00FF
        CMPL HMI
        bne @n
        lda #0
        sec
        rts
@n:     LDAL HMI
        clc
        rts
; LP2 = Text bei X in dieser Bank
ha_lp:  stx LP2
        phk
        phk
        pla
        and #$00FF
        sta LP2+2
        rts
; verborgenes Tag TNAME ein Behaelter (div, span, ...)? C=1 ja
xf_hidok:
        phy
        jsr ha_ok
        ply
        rtl
ha_ok:  ldx #0
@l:     LDALX ha_tags
        beq @no
        phx
        tax
        jsr ha_tn
        plx
        bcs @y
        inx
        inx
        bra @l
@no:    clc
        rts
@y:     rts
; TNAME gleich Text bei X (diese Bank)? C=1 ja
ha_tn:  stx TMP
        lda #TNAME
        bra ha_cmp
ha_eq2: stx TMP
        lda #ANAME
; Zeichenkette in der Hauptbank bei A mit der hier bei TMP vergleichen
ha_cmp: sta TMP2
        ldx TMP
        jsr ha_lp
        lda [LP2]
        and #$00FF
        sta CYC
        lda (TMP2)
        and #$00FF
        cmp CYC
        bne @no
        ldy #1
@l:     cpy CYC
        beq @c
        bcs @y
@c:     lda [LP2],y
        and #$00FF
        sta IY
        lda (TMP2),y
        and #$00FF
        cmp IY
        bne @no
        iny
        bra @l
@y:     sec
        rts
@no:    clc
        rts
ha_sty:  .byte 5,"style"
ha_aria: .byte 11,"aria-hidden"
ha_hid:  .byte 6,"hidden"
ha_brd:  .byte 6,"border"
ha_disp: .byte 12,"display:none"
ha_true: .byte 4,"true"
ha_aln:  .byte 5,"align"
ha_ctr:  .byte 6,"center"
ha_tac:  .byte 17,"text-align:center"
ha_fwb:  .byte 16,"font-weight:bold"
ha_fw7:  .byte 15,"font-weight:700"
ha_tags: .addr ha_t1, ha_t2, ha_t3, ha_t4, ha_t5, ha_t6, ha_t7, ha_t8, ha_t9, ha_t10, ha_t11, ha_t12, ha_t13, 0
ha_t1:  .byte 3,"div"
ha_t2:  .byte 4,"span"
ha_t3:  .byte 3,"nav"
ha_t4:  .byte 7,"section"
ha_t5:  .byte 5,"aside"
ha_t6:  .byte 2,"ul"
ha_t7:  .byte 2,"ol"
ha_t8:  .byte 1,"p"
ha_t9:  .byte 6,"header"
ha_t10: .byte 6,"footer"
ha_t11: .byte 2,"li"
ha_t12: .byte 5,"table"
ha_t13: .byte 6,"dialog"
HDSP:   .res 2
HDS2:   .res 2
HDS3:   .res 2
HDS4:   .res 2
BOLDTG: .res 12                 ; Tag, das Fett (aus style) begann
HMI:    .res 2
CENTG:  .res 12                 ; Tag, das die Zentrierung begann

; ---------- JPEG/PNG/WebP ueber wsrv.nl als kleines GIF ----------
; <img src> in WB_HREF: Bildart, die wir zeigen koennen? C=0 ja
xf_img_ok:
        phy
        jsr wf_ptr
        ldy #WB_HREF
        jsr ix_ext
        ply
        rtl
; Kette (Laenge + Text) bei Y im Puffer endet auf .gif (A=1) oder
; .jpg/.jpeg/.png/.webp (A=0)? C=0 ja, sonst C=1
ix_ext: sty TMP2
        jsr fx_rd
        sta TMP
        ldx #1                  ; Endung vor einem '?' suchen
@q:     cpx TMP
        beq @q1
        bcs @q2
@q1:    txa
        clc
        adc TMP2
        tay
        jsr fx_rd
        cmp #'?'
        beq @qa
        inx
        bra @q
@qa:    dex
        stx TMP
@q2:    lda TMP
        cmp #5
        bcs @l
        sec
        rts
@l:     clc
        adc TMP2                ; Y + L = letztes Zeichen
        sta TMP
        sec
        sbc #3
        tay
        lda [PSRC],y
        ora #$2020
        sta CYC                 ; .x
        iny
        iny
        lda [PSRC],y
        ora #$2020
        sta IY                  ; yz
        lda CYC
        cmp #$672E              ; .gif
        bne @j
        lda IY
        cmp #$6669
        bne @j
        lda #1
        clc
        rts
@j:     lda CYC
        cmp #$6A2E              ; .jpg
        bne @p
        lda IY
        cmp #$6770
        beq @y
@p:     lda CYC
        cmp #$702E              ; .png
        bne @5
        lda IY
        cmp #$676E
        beq @y
@5:     lda TMP                 ; fuenf Zeichen: .jpeg / .webp
        sec
        sbc TMP2
        cmp #6
        bcc @no
        lda TMP
        sec
        sbc #4
        tay
        lda [PSRC],y
        ora #$2020
        sta CYC
        iny
        iny
        lda [PSRC],y
        ora #$2020
        sta IY
        ldy TMP
        lda [PSRC],y
        ora #$20
        and #$00FF
        sta TMP2
        lda CYC
        cmp #$6A2E              ; .jpeg
        bne @w
        lda IY
        cmp #$6570
        bne @w
        lda TMP2
        cmp #'g'
        beq @y
@w:     lda CYC
        cmp #$772E              ; .webp
        bne @no
        lda IY
        cmp #$6265
        bne @no
        lda TMP2
        cmp #'p'
        beq @y
@no:    sec
        rts
@y:     lda #0
        clc
        rts

; vor dem Holen: WB_TURL kein GIF -> ueber wsrv.nl als GIF (160 x 100)
xf_img_px:
        jsr wf_ptr
        ldy #WB_TURL
        jsr ix_ext
        bcc *+5
        jmp @r
        cmp #1
        bne *+5                  ; GIF direkt
        jmp @r
        ldy #WB_TURL            ; Kette nach IXB umbauen
        jsr fx_rd
        STAL IXL
        lda #0
        STAL IXN
        ldx #ix_pre
        jsr ix_add
        lda #WB_TURL+1          ; Schema: http:// weg, https:// -> ssl:
        STAL IXP
        ldy #WB_TURL+1
        lda [PSRC],y
        ora #$2020
        cmp #$7468              ; "ht"
        bne @c
        ldy #WB_TURL+5
        lda [PSRC],y
        and #$00FF
        cmp #':'
        beq @h7
        ldx #ix_ssl
        jsr ix_add
        lda #8                  ; "https://"
        bra @sk
@h7:    lda #7                  ; "http://"
@sk:    clc
        ADCL IXP
        STAL IXP
@c:     LDAL IXP                ; Rest, ? & # verschluesselt
        sec
        sbc #WB_TURL+1
        CMPL IXL
        bcs @t
        LDAL IXP
        tay
        lda [PSRC],y
        and #$00FF
        cmp #'?'
        beq @enc
        cmp #'&'
        beq @enc
        cmp #'#'
        beq @enc
        jsr ix_ch
        bra @n
@enc:   pha
        lda #'%'
        jsr ix_ch
        pla
        pha
        lsr
        lsr
        lsr
        lsr
        jsr ix_hex
        pla
        and #$000F
        jsr ix_hex
@n:     LDAL IXP
        inc a
        STAL IXP
        bra @c
@t:     ldx #ix_suf
        jsr ix_add
        LDAL IXN                ; nach WB_TURL
        ldy #WB_TURL
        jsr fx_wr
        ldx #0
@w:     txa
        CMPL IXN
        bcs @r
        LDALX IXB
        and #$00FF
        pha
        txa
        clc
        adc #WB_TURL+1
        tay
        pla
        jsr fx_wr
        inx
        bra @w
@r:     rtl
ix_hex: cmp #10
        bcc @d
        adc #6
@d:     adc #'0'
ix_ch:  pha                     ; Zeichen A an IXB (hoechstens 250)
        LDAL IXN
        cmp #250
        bcs @f
        tax
        pla
        sep #$20
        STALX IXB
        rep #$20
        INCL IXN
        rts
@f:     pla
        rts
ix_add: jsr ha_lp               ; Kette bei X (diese Bank) an IXB
        lda [LP2]
        and #$00FF
        sta CYC
        ldy #1
@l:     cpy CYC
        beq @c
        bcs @r
@c:     lda [LP2],y
        and #$00FF
        phy
        jsr ix_ch
        ply
        iny
        bra @l
@r:     rts
ix_pre: .byte 20,"http://wsrv.nl/?url="
ix_ssl: .byte 4,"ssl:"
ix_suf: .byte 27,"&w=160&h=100&output=gif&n=1"
IXL:    .res 2
IXN:    .res 2
IXP:    .res 2
IXB:    .res 252

; ---------- Zentrieren (<center>, align=center, text-align:center) ----------
; nach h_open: HALC bei <center> setzen; nur Block-Tags; Tag merken
xf_cen_chk:
        phy
        lda HBLD                ; Fett aus style: Tag merken (nicht verschachtelt)
        beq @nb
        LDAL BOLDTG
        and #$00FF
        beq @bt
        stz HBLD
        bra @nb
@bt:    ldx #0
@bc:    lda TNAME,x
        STALX BOLDTG
        inx
        inx
        cpx #12
        bcc @bc
@nb:    ldx #ha_ctr             ; <center>
        jsr ha_tn
        bcc @a
        lda #1
        sta HALC
@a:     lda HALC
        bne @on
        LDAL CENTG              ; <p> ohne </p>: neuer Block beendet die Zentrierung
        and #$00FF
        cmp #1
        bne @r
        LDAL CENTG+1
        and #$00FF
        cmp #'p'
        bne @r
        jsr hc_blk
        bcc @r
        lda #0
        STAL CENTG
        lda #2
        sta HALC
        bra @r
@on:    LDAL CENTG              ; schon zentriert: nicht verschachteln
        and #$00FF
        bne @no
        jsr hc_blk              ; Block-Tag?
        bcc @no
        ldx #0                  ; Name merken (TNAME, 12 Bytes)
@c:     lda TNAME,x
        STALX CENTG
        inx
        inx
        cpx #12
        bcc @c
        bra @r
@no:    stz HALC
@r:     jsr hc_eval             ; Farbe?
        ply
        rtl
; Schliessendes Tag TNAME: A Bit 0 = Zentrierung zu Ende, Bit 1 = Fett zu Ende
xf_cen_cls:
        phy
        lda #0
        STAL HCR
        LDAL BOLDTG
        and #$00FF
        beq @c
        ldx #BOLDTG
        jsr ha_tn
        bcc @c
        lda #0
        STAL BOLDTG
        lda #2
        STAL HCR
@c:     LDAL CENTG
        and #$00FF
        beq @r
        ldx #CENTG              ; TNAME mit CENTG vergleichen
        jsr ha_tn
        bcc @r
        lda #0
        STAL CENTG
        LDAL HCR
        ora #1
        STAL HCR
@r:     lda #0                  ; Farbwert eines schliessenden Tags verwerfen
        STAL HCVN
        STAL HCCAP
        jsr hc_close            ; Ende einer Farbe: Bit 2
        bcc @r2
        LDAL HCR
        ora #4
        STAL HCR
@r2:    ply
        LDAL HCR
        rtl
HCR:    .res 2
hc_tags: .addr ha_t1, ha_t8, ha_ctr, hc_h1, hc_h2, hc_h3, hc_h4, hc_h5, hc_h6, 0
hc_h1:  .byte 2,"h1"
hc_h2:  .byte 2,"h2"
hc_h3:  .byte 2,"h3"
hc_h4:  .byte 2,"h4"
hc_h5:  .byte 2,"h5"
hc_h6:  .byte 2,"h6"
; TNAME ein Block-Tag (div, p, center, h1..h6)? C=1 ja
hc_blk: ldx #0
@l:     LDALX hc_tags
        beq @no
        phx
        tax
        jsr ha_tn
        plx
        bcs @y
        inx
        inx
        bra @l
@no:    clc
@y:     rts

; ---------- Ladeanzeige in Prozent ----------
; aus web_prog: WPTR Bytes da. Kopf fertig und Content-Length bekannt: A = Prozent, C=1
xf_prog_pct:
        lda WPTR
        CMPL PPLAST
        bcs @nr
        lda #0                  ; neue Antwort
        STAL PHDR
        STAL PCLEN
@nr:    lda WPTR
        STAL PPLAST
        LDAL PHDR
        bne @have
        lda PSRC                ; Kopfende suchen
        pha
        lda PSRC+2
        pha
        jsr wf_ptr
        jsr pp_scan
        pla
        sta PSRC+2
        pla
        sta PSRC
        LDAL PHDR
        bne @have
@no:    clc
        rtl
@have:  LDAL PCLEN
        beq @no
        lda WPTR
        sec
        SBCL PHDR
        bcc @no
        sta TMP
        LDAL PCLEN              ; Prozent = Daten / (Laenge / 100)
        ldx #100
        CALL gdiv
        cmp #0
        bne @q
        lda #1
@q:     tax
        lda TMP
        CALL gdiv
        cmp #100
        bcc @r
        lda #100
@r:     sec
        rtl
; Kopf in WB_RAW bis WPTR: Ende (CR LF CR LF) -> PHDR, Content-Length -> PCLEN
pp_scan:
        ldy #WB_RAW
@l:     tya
        clc
        adc #3
        cmp WPTR
        bcs @r
        lda [PSRC],y
        cmp #$0A0D
        bne @n
        iny
        iny
        lda [PSRC],y
        dey
        dey
        cmp #$0A0D
        beq @end
@n:     iny
        bra @l
@end:   tya
        clc
        adc #4
        STAL PHDR
        sty TMP2                ; Kopfende
        ldy #WB_RAW             ; "content-length:" suchen (Zeilenanfang)
@c:     cpy TMP2
        bcs @r
        lda [PSRC],y
        and #$00FF
        cmp #$0A
        bne @cn
        iny
        jsr pp_key
        bcc @c
        jsr pp_num
        STAL PCLEN
        rts
@cn:    iny
        bra @c
@r:     rts
; ab Y "content-length:"? C=1 ja, Y dahinter
pp_key: phy
        ldx #pp_cl
        jsr ha_lp
        ldx #1
@l:     cpx #16
        bcs @y
        lda [PSRC],y
        and #$00FF
        cmp #'A'
        bcc @c
        cmp #'Z'+1
        bcs @c
        ora #$20
@c:     sta CYC
        phy
        txy
        lda [LP2],y
        ply
        and #$00FF
        cmp CYC
        bne @no
        iny
        inx
        bra @l
@y:     pla                     ; (gemerktes Y verwerfen)
        sec
        rts
@no:    ply
        clc
        rts
; Dezimalzahl ab Y (Leerzeichen davor erlaubt) -> A (ueber 65535: 0)
pp_num: lda #0
        sta TMP
@sp:    lda [PSRC],y
        and #$00FF
        cmp #' '
        bne @d
        iny
        bra @sp
@d:     lda [PSRC],y
        and #$00FF
        sec
        sbc #'0'
        cmp #10
        bcs @e
        sta CYC
        lda TMP                 ; *10 + Ziffer
        cmp #6554
        bcs @big
        asl
        sta IY
        asl
        asl
        clc
        adc IY
        clc
        adc CYC
        bcs @big
        sta TMP
        iny
        bra @d
@e:     lda TMP
        rts
@big:   lda #0
        rts
pp_cl:  .byte 15,"content-length:"
PPLAST: .res 2
PHDR:   .res 2
PCLEN:  .res 2

; Balken hinter dem Text der Statuszeile (SX, SY), STNUM Prozent
xf_prog_bar:
        lda SX
        clc
        adc #6
        sta RX
        lda SY
        sta RY
        lda #52
        sta RW
        lda #8
        sta RH
        lda #BLACK
        CALL setcolor
        CALL fillrect
        inc RX
        inc RY
        lda #50
        sta RW
        lda #6
        sta RH
        lda #WHITE
        CALL setcolor
        CALL fillrect
        lda STNUM
        lsr
        beq @r
        sta RW
        lda #NAVY
        CALL setcolor
        CALL fillrect
@r:     rtl

; ---------- Menue fuer einen Link (Wahltaste + Klick) ----------
; WB_TURL = Ziel. Ergebnis A: 1 oeffnen, 2 speichern, 0 nichts (3 kopiert)
LM_W    = 96
LM_IH   = 11
xf_lnk_menu:
        lda DXO                 ; Zeichnen direkt auf den Schirm
        STAL LMDX
        lda DYO
        STAL LMDY
        stz DXO
        stz DYO
        lda MX                  ; Lage: an der Maus, im Fenster gehalten
        cmp #320-LM_W-4
        bcc @x
        lda #320-LM_W-4
@x:     STAL LMX
        lda MY
        cmp #184-3*LM_IH-6
        bcc @y
        lda #184-3*LM_IH-6
@y:     STAL LMY
        stz KL
        stz KT
        lda #320
        sta KR
        lda #186
        sta KB
        lda #$FFFF
        STAL LMSEL
        CALL cur_hide
        jsr lm_draw
        CALL cur_show
@ev:    pea $0000               ; modale Schleife
        pea $FFFF
        pea $0000
        lda EVPTR
        pha
        TOOL $0A06              ; GetNextEvent
        CALL bz_ok              ; 2.2.6: wartet auf Eingabe, keine Sanduhr
        pla
        lda EVREC+12            ; Maus bewegt?
        cmp #320
        bcc @h
        lda #319
@h:     sta TMP
        lda EVREC+10
        cmp #200
        bcc @v
        lda #199
@v:     cmp MY
        bne @mv
        ldx TMP
        cpx MX
        beq @t
@mv:    CALL move_to
        jsr lm_hit              ; Markierung folgt der Maus
        CMPL LMSEL
        beq @t
        STAL LMSEL
        CALL cur_hide
        jsr lm_draw
        CALL cur_show
@t:     lda EVREC
        cmp #3                  ; Taste: Esc bricht ab
        bne @md
        lda EVREC+2
        and #$00FF
        cmp #$1B
        bne @ev
        lda #0
        bra @end
@md:    cmp #1                  ; Mausklick
        bne @ev
        jsr lm_hit
        cmp #$FFFF
        beq @no
        inc a
        cmp #3
        bne @end
        jsr lm_copy             ; Adresse in die Ablage
        lda #3
        bra @end
@no:    lda #0
@end:   STAL LMRES
        LDAL LMDX
        sta DXO
        LDAL LMDY
        sta DYO
        CALL clip_full
        CALL redraw_win
        LDAL LMRES
        cmp #3
        bne @r
        lda #ws_lmc             ; Statuszeile
        ldx LANG
        beq @s
        lda #ws_lmc_en
@s:     sta STMSG
        stz STXK
        CALL redraw_top
        lda #3
@r:     rtl
; Eintrag unter der Maus -> A (0..2, $FFFF keiner)
lm_hit: lda MX
        sec
        SBCL LMX
        bcc @no
        cmp #LM_W
        bcs @no
        lda MY
        sec
        SBCL LMY
        sec
        sbc #2
        bcc @no
        ldx #LM_IH
        CALL gdiv
        cmp #3
        bcs @no
        rts
@no:    lda #$FFFF
        rts
; Menue zeichnen (Kasten, drei Eintraege, markierter dunkelblau)
lm_draw:
        LDAL LMX
        sta RX
        LDAL LMY
        sta RY
        lda #LM_W
        sta RW
        lda #3*LM_IH+4
        sta RH
        lda #GRAY
        CALL setcolor
        CALL fillrect
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        CALL bevel
        ldx #0
@i:     phx
        LDAL LMX
        inc a
        inc a
        sta RX
        txa
        ldx #LM_IH
        CALL gmul
        clc
        ADCL LMY
        inc a
        inc a
        sta RY
        lda #LM_W-4
        sta RW
        lda #LM_IH
        sta RH
        plx
        phx
        txa
        CMPL LMSEL
        bne @n
        lda #NAVY
        CALL setcolor
        CALL fillrect
        lda #WHITE
        bra @c
@n:     lda #BLACK
@c:     CALL setcolor
        LDAL LMX
        clc
        adc #8
        sta SX
        lda RY
        sta SY
        lda 1,s                 ; Eintrag * 2
        asl
        tax
        lda LANG
        beq @d
        LDALX lm_te
        bra @s
@d:     LDALX lm_td
@s:     JSLF xf_ui_str
        plx
        inx
        cpx #3
        bcc @i
        rts
lm_td:  .addr ws_lm1, ws_lm2, ws_lm3
lm_te:  .addr ws_lm1_en, ws_lm2_en, ws_lm3_en
; WB_TURL in die Ablage des Editors (EDCH, EDCLEN)
lm_copy:
        lda EDCH
        ora EDCH+2
        beq @n
        lda EDCH+2
        pha
        lda EDCH
        pha
        TOOL $1002              ; DisposeHandle
        stz EDCH
        stz EDCH+2
@n:     stz EDCLEN
        jsr wf_ptr
        ldy #WB_TURL
        jsr fx_rd
        beq @r
        STAL LMN
        pha
        pha
        pea $0000
        pha
        lda USERID
        pha
        pea $C018
        pea $0000
        pea $0000
        TOOL $0902              ; NewHandle
        pla
        sta EDCH
        pla
        sta EDCH+2
        bcs @f
        lda EDCH
        sta LP2
        lda EDCH+2
        sta LP2+2
        ldy #2
        lda [LP2],y
        tax
        lda [LP2]
        sta LP2
        stx LP2+2
        ldy #0
@c:     tya
        CMPL LMN
        bcs @d
        phy
        tya
        clc
        adc #WB_TURL+1
        tay
        jsr fx_rd
        ply
        sep #$20
        sta [LP2],y
        rep #$20
        iny
        bra @c
@d:     LDAL LMN
        sta EDCLEN
@r:     rts
@f:     stz EDCH
        stz EDCH+2
        rts
LMDX:   .res 2
LMDY:   .res 2
LMX:    .res 2
LMY:    .res 2
LMSEL:  .res 2
LMRES:  .res 2
LMN:    .res 2

; ---------- Apfel-V: Ablage des Editors in die Adresszeile ----------
xf_adr_paste:
        lda EDCH
        ora EDCH+2
        bne @h
        rtl
@h:     lda EDCH                ; Zeiger aus dem Griff
        sta LP2
        lda EDCH+2
        sta LP2+2
        ldy #2
        lda [LP2],y
        tax
        lda [LP2]
        sta LP2
        stx LP2+2
        jsr wf_ptr
        ldy #WB_URL
        jsr fx_rd
        STAL APL                ; alte Laenge
        lda ADRFOC              ; nicht aktiv oder markiert: ersetzen
        beq @all
        lda ADRSEL
        bne @all
        lda ADRCUR
        CMPL APL
        bcc @c
        LDAL APL
        bra @c
@all:   lda #0
        STAL APL
@c:     STAL APC                ; Einfuegestelle
        lda #0
        STAL IXN
        ldx #0                  ; vorderer Teil
@v:     txa
        CMPL APC
        bcs @clp
        phx
        txa
        clc
        adc #WB_URL+1
        tay
        jsr fx_rd
        jsr ix_ch
        plx
        inx
        bra @v
@clp:   ldy #0                  ; Ablage (bis zum ersten Zeilenende)
@cl:    cpy EDCLEN
        bcs @rest
        lda [LP2],y
        and #$00FF
        cmp #' '
        bcc @rest
        phy
        jsr ix_ch
        ply
        iny
        bra @cl
@rest:  LDAL IXN                ; Schreibmarke dahinter
        STAL APN
        LDAL APC                ; hinterer Teil
        tax
@h2:    txa
        CMPL APL
        bcs @w
        phx
        txa
        clc
        adc #WB_URL+1
        tay
        jsr fx_rd
        jsr ix_ch
        plx
        inx
        bra @h2
@w:     LDAL IXN                ; zurueck nach WB_URL
        ldy #WB_URL
        jsr fx_wr
        ldx #0
@wl:    txa
        CMPL IXN
        bcs @e
        LDALX IXB
        and #$00FF
        pha
        txa
        clc
        adc #WB_URL+1
        tay
        pla
        jsr fx_wr
        inx
        bra @wl
@e:     lda #1
        sta ADRFOC
        stz ADRSEL
        LDAL APN
        sta ADRCUR
        CALL redraw_top
        rtl
APL:    .res 2
APC:    .res 2
APN:    .res 2

; ---------- Gemini: gemini://ort -> http://portal.mozz.us/gemini/ort ----------
xf_gem_rw:
; Kurzformen in der Adresszeile (vor url_parse):
;   gemini://x      -> http://portal.mozz.us/gemini/x
;   wiki Begriff    -> Wikipedia-Artikel ueber den Lesemodus von FrogFind
;   wetter Ort / weather Ort -> about:wetter?ort=Ort
        jsr wf_ptr
        ldy #WB_TURL
        jsr fx_rd
        STAL IXL
        ldx #gm_pre
        jsr gw_try
        bcc @w1
        ldx #gm_gw
        lda #0
        bra @go
@w1:    ldx #gw_wiki
        jsr gw_try
        bcc @w2
        ldx #gw_wde
        lda LANG
        beq *+5
        ldx #gw_wen
        lda #1
        bra @go
@w2:    ldx #gw_wet
        jsr gw_try
        bcs @w3
        ldx #gw_wea
        jsr gw_try
        bcs @w3
        rtl
@w3:    ldx #gw_wurl
        lda #2
@go:    STAL GWM
        lda #0
        STAL IXN
        jsr ix_add
        LDAL GWN                ; Rest hinter der Kurzform
        tax
@t:     txa
        CMPL IXL
        bcs @w
        phx
        txa
        clc
        adc #WB_TURL+1
        tay
        jsr fx_rd
        jsr gw_ch
        plx
        inx
        bra @t
@w:     LDAL IXN
        ldy #WB_TURL
        jsr fx_wr
        ldx #0
@wl:    txa
        CMPL IXN
        bcs @r
        LDALX IXB
        and #$00FF
        pha
        txa
        clc
        adc #WB_TURL+1
        tay
        pla
        jsr fx_wr
        inx
        bra @wl
@r:     rtl
; beginnt WB_TURL mit Text X (klein, diese Bank) und hat noch etwas dahinter?
; C=1 ja, GWN = Laenge der Kurzform
gw_try: jsr ha_lp
        lda [LP2]
        and #$00FF
        STAL GWN
        CMPL IXL
        bcs @n
        ldx #0
@c:     txa
        CMPL GWN
        bcs @y
        clc
        adc #WB_TURL+1
        tay
        jsr fx_rd
        cmp #'A'
        bcc @lc
        cmp #'Z'+1
        bcs @lc
        ora #$20
@lc:    sta TMP
        txy
        iny
        lda [LP2],y
        and #$00FF
        cmp TMP
        bne @n
        inx
        bra @c
@y:     sec
        rts
@n:     clc
        rts
; Zeichen A des Rests anhaengen (GWM: 0 roh, 1 Wikipedia, 2 Wetter)
gw_ch:  pha
        LDAL GWM
        bne @m
        pla
        jmp ix_ch
@m:     cmp #1
        beq @wk
        pla                     ; Wetter: Leerzeichen -> +
        cmp #' '
        bne @c
        lda #'+'
@c:     jmp ix_ch
@wk:    pla                     ; Wikipedia: Leerzeichen -> _, Umlaute doppelt kodiert
        cmp #' '
        bne @k1
        lda #'_'
        jmp ix_ch
@k1:    cmp #$80
        bcc @k3
        cmp #$87
        bcs @k3
        sec
        sbc #$80
        tax
        LDALX gw_utf
        and #$00FF
        pha
        ldx #gw_pc3
        jsr ix_add
        ldx #gw_p25
        jsr ix_add
        lda 1,s
        lsr
        lsr
        lsr
        lsr
        clc
        jsr ix_hex
        pla
        and #$000F
        clc
        jmp ix_hex
@k3:    cmp #'?'                ; Zeichen, die die Adresse stoeren
        beq @pc
        cmp #'&'
        beq @pc
        cmp #'#'
        beq @pc
        jmp ix_ch
@pc:    pha
        ldx #gw_p25
        jsr ix_add
        lda 1,s
        lsr
        lsr
        lsr
        lsr
        clc
        jsr ix_hex
        pla
        and #$000F
        clc
        jmp ix_hex
gw_utf: .byte $A4,$B6,$BC,$84,$96,$9C,$9F
gw_pc3: .byte 5,"%25C3"
gw_p25: .byte 3,"%25"
gw_wiki: .byte 5,"wiki "
gw_wet:  .byte 7,"wetter "
gw_wea:  .byte 8,"weather "
gw_wurl: .byte 17,"about:wetter?ort="
gw_wde:  .byte 61,"http://frogfind.com/read.php?a=https://de.wikipedia.org/wiki/"
gw_wen:  .byte 61,"http://frogfind.com/read.php?a=https://en.wikipedia.org/wiki/"
GWM:    .res 2
GWN:    .res 2
gm_pre: .byte 9,"gemini://"
gm_gw:  .byte 29,"http://portal.mozz.us/gemini/"

; ---------- Textfarben aus HTML/CSS (color=, style="color:...") ----------
; Wert in HCV gesammelt (xf_at_put), nach dem Tag in xf_cen_chk ausgewertet:
; Name oder #rgb/#rrggbb -> naechste Farbe der Palette 0 -> HCOL. Text: $12 c.
; Stapel (6 Tags) fuer das Ende der Farbe beim schliessenden Tag.
HC_DEP = 6
; neue Seite: Farben, Zentrierung, Fett zuruecksetzen
xf_col_rst:
        lda #0
        STAL HCSP
        STAL HCUR
        STAL HCVN
        STAL HCCAP
        STAL CENTG
        STAL BOLDTG
        lda #$FFFF
        sta HCOL
        rtl
; Zeichen TMP in den Farbwert (bei HCCAP=1)
hcv_put:
        LDAL HCCAP
        cmp #1
        bne @r
        lda TMP
        cmp #';'
        bne @a
        lda #2
        STAL HCCAP
        rts
@a:     LDAL HCVN
        cmp #11
        bcs @r
        tax
        lda TMP
        sep #$20
        STALX HCV
        rep #$20
        INCL HCVN
@r:     rts
; nach dem oeffnenden Tag: Farbe ausgewertet -> HCOL ($FFFF keine)
hc_eval:
        lda #$FFFF
        sta HCOL
        LDAL HCVN
        bne *+5
        brl @z
        jsr hc_parse
        cmp #$FFFF
        bne *+5
        brl @z
        STAL HCN2               ; neue Farbe
        LDAL HCSP               ; Stapel voll?
        cmp #HC_DEP
        bcc *+5
        brl @z
        ldx #12                 ; Eintrag: TNAME (12 Bytes) + vorige Farbe
        CALL gmul
        tax
        ldy #0
@c:     lda TNAME,y
        STALX HCSTK
        inx
        inx
        iny
        iny
        cpy #12
        bcc @c
        LDAL HCSP
        asl
        tax
        LDAL HCUR
        STALX HCPRV
        INCL HCSP
        LDAL HCN2
        STAL HCUR
        sta HCOL
@z:     lda #0
        STAL HCVN
        STAL HCCAP
        rts
; schliessendes Tag TNAME = oberstes im Stapel? C=1, HCOL = vorige Farbe
hc_close:
        LDAL HCSP
        beq @n
        dec a
        ldx #12
        CALL gmul
        clc
        adc #HCSTK
        tax
        jsr ha_tn
        bcc @n
        LDAL HCSP
        dec a
        STAL HCSP
        asl
        tax
        LDALX HCPRV
        STAL HCUR
        sta HCOL
        sec
        rts
@n:     clc
        rts
; HCV -> Farbe (0..15) oder $FFFF
hc_parse:
        LDAL HCV
        and #$00FF
        cmp #'#'
        beq @hex
        ldx #0                  ; Name
@l:     LDALX hc_names
        and #$00FF
        beq @u
        STAL HCT
        txa                     ; Laenge vergleichen
        inc a
        STAL HCT2               ; Anfang des Namens
        LDAL HCT
        CMPL HCVN
        bne @nx
        ldy #0
@cc:    phx
        tyx
        LDALX HCV
        and #$00FF
        STAL HCT3
        tya
        clc
        ADCL HCT2
        tax
        LDALX hc_names
        plx
        and #$00FF
        CMPL HCT3
        bne @nx
        iny
        tya
        CMPL HCT
        bcc @cc
        txa                     ; gefunden: Farbe hinter dem Namen
        clc
        ADCL HCT
        inc a
        tax
        LDALX hc_names
        and #$00FF
        rts
@nx:    txa
        clc
        ADCL HCT
        clc
        adc #2
        tax
        bra @l
@u:     lda #$FFFF
        rts
@hex:   LDAL HCVN               ; #rgb oder #rrggbb -> 4 Bit je Farbe
        cmp #4
        beq @h3
        cmp #7
        bne @u
        ldx #1
        jsr hc_hx
        STAL HCR_
        ldx #3
        jsr hc_hx
        STAL HCG_
        ldx #5
        jsr hc_hx
        STAL HCB_
        bra @near
@h3:    ldx #1
        jsr hc_hx
        STAL HCR_
        ldx #2
        jsr hc_hx
        STAL HCG_
        ldx #3
        jsr hc_hx
        STAL HCB_
@near:  lda #$7FFF              ; naechste Farbe der Palette
        STAL HCT
        lda #0
        STAL HCT2
        ldx #0
@p:     LDALX hc_pal            ; $0RGB
        pha
        and #$000F
        sec
        SBCL HCB_
        jsr hc_abs
        STAL HCT3
        lda 1,s
        lsr
        lsr
        lsr
        lsr
        and #$000F
        sec
        SBCL HCG_
        jsr hc_abs
        clc
        ADCL HCT3
        STAL HCT3
        pla
        xba
        and #$000F
        sec
        SBCL HCR_
        jsr hc_abs
        clc
        ADCL HCT3
        CMPL HCT
        bcs @pn
        STAL HCT
        txa
        lsr
        STAL HCT2
@pn:    inx
        inx
        cpx #32
        bcc @p
        LDAL HCT2
        tax                     ; zu hell auf Weiss: lesbar machen
        LDALX hc_fix
        and #$00FF
        rts
hc_abs: bpl @r
        eor #$FFFF
        inc a
@r:     rts
; Hex-Ziffer(n) bei HCV+X -> 0..15 (eine Ziffer bei #rgb, sonst die erste von zwei)
hc_hx:  LDALX HCV
        and #$00FF
        sec
        sbc #'0'
        cmp #10
        bcc @r
        sbc #'a'-'0'-10
        cmp #16
        bcc @r
        lda #0
@r:     rts
hc_pal: .word $0000,$0888,$0841,$072C,$000F,$0080,$0F80,$0F00
        .word $0FA9,$0FF0,$00E0,$06AF,$0088,$0008,$0CCC,$0FFF
hc_fix: .byte 0,1,2,3,4,5,6,7,8,6,5,4,12,13,0,0
; Name (Laenge, Text, Farbe); 0 = Ende
hc_names:
        .byte 5,"black",0, 4,"gray",1, 4,"grey",1, 6,"silver",1, 3,"red",7, 6,"maroon",2
        .byte 6,"purple",3, 7,"fuchsia",3, 7,"magenta",3, 5,"green",5, 4,"lime",5, 5,"olive",2
        .byte 6,"yellow",6, 4,"navy",13, 4,"blue",4, 4,"teal",12, 4,"aqua",12, 4,"cyan",12
        .byte 6,"orange",6, 5,"brown",2, 4,"pink",8, 7,"darkred",7, 9,"darkgreen",5
        .byte 8,"darkblue",13, 5,"white",0, 9,"steelblue",4, 7,"crimson",7, 6,"indigo",13
        .byte 0
HCV:    .res 12
HCVN:   .res 2
HCCAP:  .res 2
HCC:    .res 2
HCPV:   .res 2
HDS5:   .res 2
HCSP:   .res 2
HCUR:   .res 2
HCN2:   .res 2
HCT:    .res 2
HCT2:   .res 2
HCT3:   .res 2
HCT4:   .res 2
HCR_:   .res 2
HCG_:   .res 2
HCB_:   .res 2
HCSTK:  .res 12*HC_DEP
HCPRV:  .res 2*HC_DEP
ha_col:  .byte 5,"color"
ha_colp: .byte 6,"color:"
