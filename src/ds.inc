; ================================================================
; GS/OS95 2.1.84: Designs (Fensterart 60, Bank X5)
; Farbschemata (Schreibtisch, Titelleisten, Fensterflaechen) setzen die
; Farben 12, 13 und 14 der Oberflaechenpalette (Tabelle palettes, damit
; jedes Neusetzen sie behaelt). Hintergrundbilder: IIgs-Bilder ($C1,
; 32 KB) im Ordner *:HINTERGRUND, beim Laden auf die 16 Farben der
; Oberflaeche umgesetzt (geordnetes Raster 2 x 2). Gezeichnet wird das
; Bild aus deskpat.s (xf_wp_draw) im Zeichenbereich KL..KR/KT..KB.
; Gespeichert in NPREF+1962 (Bildname, Laenge + 15) und NPREF+1978 (Schema).
; ================================================================
DSKIND = 60
DS_W   = 302
DS_H   = 178
DS_N   = 12
DSPREF = NPREF+1978
WPPREF = NPREF+1962
WP_SZ  = 32768+1024             ; Bild + Umsetztabelle

xf_ds_open:
        jsr wp_list
        lda #DSKIND
        ldx #DS_W
        ldy #DS_H
        jsr x5_open
        rtl

; ---------- Schema A setzen ----------
ds_apply:
        cmp #DS_N
        bcc *+5
        lda #0
        STAL DSCUR
        asl
        STAL DST
        asl                     ; * 6
        clc
        ADCL DST
        tax
        LDALX ds_tab
        sta palettes+24
        LDALX ds_tab+2
        sta palettes+26
        LDALX ds_tab+4
        sta palettes+28
        JSLF xf_tgpick          ; 2.4.0: Partnerfarbe des Titelverlaufs
        ldx #0                  ; Palette 0 setzen
@p:     lda palettes,x
        sta f:$E19E00,x
        inx
        inx
        cpx #32
        bcc @p
        rts
;               Schreibtisch, Titel, Flaeche
ds_tab: .word $0088, $0008, $0CCC  ; Windows-Standard
        .word $0733, $0822, $0DCB  ; Ziegel
        .word $0A97, $0653, $0DDB  ; Wueste
        .word $0254, $0052, $0CDC  ; Regenwald
        .word $0135, $0036, $0BCC  ; Marine
        .word $0535, $0525, $0DCD  ; Pflaume
        .word $0000, $0808, $0AAA  ; Hoher Kontrast
        .word $0466, $0345, $0BBB  ; Schiefer
        .word $0A42, $0820, $0EDC  ; 2.1.92: Abendrot
        .word $0868, $0548, $0DCE  ; Lavendel
        .word $0068, $0046, $0CDE  ; Ozean
        .word $0113, $0226, $0AAB  ; Mitternacht
ds_nm:  .addr ds_n0, ds_n1, ds_n2, ds_n3, ds_n4, ds_n5, ds_n6, ds_n7, ds_n8, ds_n9, ds_n10, ds_n11
ds_nme: .addr ds_n0_en, ds_n1_en, ds_n2_en, ds_n3_en, ds_n4_en, ds_n5_en, ds_n6_en, ds_n7_en, ds_n8_en, ds_n9_en, ds_n10_en, ds_n11_en

; beim Start (nach dem Laden der Einstellungen)
xf_ds_boot:
        LDAL DSPREF
        and #$00FF
        beq @w
        jsr ds_apply
@w:     LDAL WPPREF
        and #$00FF
        beq @r
        jsr wp_load
@r:     rtl

ds_draw:
        lda #DS_W
        ldx #DS_H
        jsr x5_bg
        lda #WX+6               ; Ueberschriften
        sta SX
        lda #WY+17
        sta SY
        jsr t5_clr
        lda #ds_tsc
        ldx #ds_tsc_en
        jsr t5_sl
        lda #BLACK
        CALL setcolor
        jsr t5_draw
        lda #WX+DS_WX
        sta SX
        jsr t5_clr
        lda #ds_twp
        ldx #ds_twp_en
        jsr t5_sl
        lda #BLACK
        CALL setcolor
        jsr t5_draw
        lda #WX+6               ; Liste Farbschema
        sta RX
        lda #WY+27
        sta RY
        lda #DS_LW
        sta RW
        lda #DS_N*10+4
        sta RH
        jsr ds_box
        lda #WX+DS_WX           ; Liste Bilder
        sta RX
        lda #WY+27
        sta RY
        lda #DS_WW
        sta RW
        lda #12*10+4
        sta RH
        jsr ds_box
        lda #0
        STAL DSI
@l:     LDAL DSI                ; Schemata
        cmp #DS_N
        bcs @w0
        STAL DSJ
        LDAL DSCUR
        STAL DSE
        lda #0                  ; Liste 0
        jsr ds_row
        INCL DSI
        bra @l
@w0:    lda #0
        STAL DSI
@w:     LDAL DSI                ; Bilder: 0 = kein Bild
        CMPL WPN
        beq @w1
        bcs @pv
@w1:    LDAL WPSEL
        STAL DSE
        lda #1
        jsr ds_row
        INCL DSI
        bra @w
@pv:    lda #WX+DS_PX           ; Vorschau
        sta RX
        lda #WY+27
        sta RY
        lda #DS_PW+4
        sta RW
        lda #DS_PH+4
        sta RH
        lda #DKGRAY
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        lda #WX+DS_PX+2
        sta RX
        lda #WY+29
        sta RY
        lda #DS_PW
        sta RW
        lda #DS_PH
        sta RH
        lda #TEAL
        jsr x5_fill
        LDAL WPON               ; Bild verkleinert
        beq @nt
        LDAL WPSEL
        beq @nt
        jsr ds_thumb
@nt:    lda #WX+DS_PX+12        ; kleines Fenster im Schema
        sta RX
        lda #WY+29+14
        sta RY
        lda #DS_PW-24
        sta RW
        lda #30
        sta RH
        lda #0
        jsr x5_bev
        lda #WX+DS_PX+14
        sta RX
        lda #WY+29+16
        sta RY
        lda #DS_PW-28
        sta RW
        lda #8
        sta RH
        lda ACTW                ; 2.4.0: mit dem Verlauf der Titelleiste
        pha
        lda #NAVY
        sta ACTW
        JSLF xf_tgrad
        pla
        sta ACTW
        jsr ds_opt              ; 2.4.0: Schalter fuer das Aussehen
        lda #WX+6               ; Hinweise
        sta SX
        lda #WY+DS_H-24
        sta SY
        jsr t5_clr
        lda #ds_th
        ldx #ds_th_en
        jsr t5_sl
        lda #DKGRAY
        CALL setcolor
        jsr t5_draw
        lda #WX+6
        sta SX
        lda #WY+DS_H-13
        sta SY
        jsr t5_clr
        lda #ds_th2
        ldx #ds_th2_en
        jsr t5_sl
        lda #DKGRAY
        CALL setcolor
        jmp t5_draw

DS_LW = 104                     ; Breite Liste Farbschema
DS_WX = 116                     ; Liste Bilder: x, Breite
DS_WW = 96
DS_PX = 216                     ; Vorschau: x, Groesse (Bild / 4)
DS_PW = 80
DS_PH = 50

; vertiefter weisser Kasten RX..RH
ds_box: lda #DKGRAY
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        inc RX
        inc RY
        dec RW
        dec RW
        dec RH
        dec RH
        lda #WHITE
        jmp x5_fill

; Zeile DSI der Liste A (0 Schema, 1 Bild) zeichnen, DSE = gewaehlt
ds_row: STAL DSF
        LDAL DSI
        ldx #10
        CALL gmul
        clc
        adc #WY+29
        sta RY
        inc a
        sta SY
        LDAL DSF
        bne @b
        lda #WX+8
        sta RX
        lda #DS_LW-4
        bra @c
@b:     lda #WX+DS_WX+2
        sta RX
        lda #DS_WW-4
@c:     sta RW
        lda RX
        clc
        adc #3
        sta SX
        lda #10
        sta RH
        LDAL DSI
        CMPL DSE
        bne @n
        LDAL DSFOC              ; Liste mit Tastaturfokus dunkler
        CMPL DSF
        beq @f
        lda #DKGRAY
        bra @g
@f:     lda #NAVY
@g:     jsr x5_fill
        lda #WHITE
        bra @t
@n:     lda #BLACK
@t:     pha
        jsr t5_clr
        LDAL DSF
        bne @wp
        LDAL DSI
        asl
        tax
        LDALX ds_nm
        pha
        LDALX ds_nme
        tax
        pla
        jsr t5_sl
        bra @d
@wp:    LDAL DSI
        bne @nm
        lda #ds_tnone
        ldx #ds_tnone_en
        jsr t5_sl
        bra @d
@nm:    dec a
        asl
        asl
        asl
        asl
        tax
        LDALX WPNM
        and #$00FF
        STAL DST
        ldy #0
@ch:    tya
        CMPL DST
        bcs @d
        inx
        phx
        LDALX WPNM
        jsr t5_ch
        plx
        iny
        bra @ch
@d:     pla
        CALL setcolor
        jmp t5_draw

; Vorschau: umgesetztes Bild (WPH) jedes 4. Bildpunkt direkt ins Ziel
; (linetab, Bank PTR+2), nur Zeilen ganz im Ausschnitt KL..KR/KT..KB
ds_thumb:
        jsr wp_ptr              ; PSRC = Bild
        lda #0
        STAL DSI
@y:     LDAL DSI
        cmp #DS_PH
        bcc *+3
        rts
        clc
        adc #WY+29
        clc
        adc DYO
        STAL DSYA               ; Bildschirmzeile
        cmp KT
        bpl *+5
        jmp @nx
        cmp KB
        bmi *+5
        jmp @nx
        lda #WX+DS_PX+2
        clc
        adc DXO
        STAL DSXA
        cmp KL
        bpl *+5
        jmp @nx
        clc
        adc #DS_PW
        cmp KR
        beq *+4
        bmi *+5
        jmp @nx
        LDAL DSYA
        asl
        tax
        lda linetab,x
        STAL DSD
        LDAL DSXA
        lsr
        clc
        ADCL DSD
        STAL DSD                ; Ziel im Bildspeicher (Bank PTR+2)
        LDAL DSI                ; Quelle: Zeile DSI*4
        asl
        asl
        ldx #160
        CALL gmul
        STAL DSA
        lda #0
        STAL DSJ
@x:     LDAL DSJ                ; 40 Bytes = 80 Punkte
        cmp #DS_PW/2
        bcs @nx
        asl
        asl
        clc
        ADCL DSA
        tay
        lda [PSRC],y            ; Punkt 8*j (oberes Halbbyte)
        and #$00F0
        STAL DSB
        iny
        iny
        lda [PSRC],y            ; Punkt 8*j+4
        and #$00F0
        lsr
        lsr
        lsr
        lsr
        ORAL DSB
        STAL DSB
        LDAL DSD                ; Ziel = Bank PTR+2 : DSD+j
        clc
        ADCL DSJ
        sta PDST
        lda PTR+2
        and #$00FF
        sta PDST+2
        LDAL DSB
        sep #$20
        sta [PDST]
        rep #$20
        INCL DSJ
        bra @x
@nx:    INCL DSI
        jmp @y

ds_click:
        lda #WX+6               ; Liste Farbschema
        sta RX
        lda #WY+29
        sta RY
        lda #DS_LW
        sta RW
        lda #DS_N*10
        sta RH
        CALL inrect
        bcc @w
        jsr ds_rowy
        cmp #DS_N
        bcs @r
        pha
        lda #0
        STAL DSFOC
        pla
        jsr ds_set
        CALL redraw_all
@r:     rts
@w:     lda #WX+DS_WX           ; Liste Bilder
        sta RX
        lda #DS_WW
        sta RW
        lda #12*10
        sta RH
        CALL inrect
        bcs *+5
        jmp ds_oclk
        jsr ds_rowy
        CMPL WPN
        beq @ok
        bcs @r
@ok:    pha
        lda #1
        STAL DSFOC
        pla
        jmp ds_wset
; ---------- 2.4.0: Schalter unter der Vorschau: Animation, Inhalt ziehen, Hinweise, Klaenge ----------
; LKF (NPREF+2020): Bit 0 ohne Animation, Bit 1 Fenster mit Inhalt ziehen, Bit 2 ohne
; Hinweistexte; LKF+1: Klaenge 0 aus, 1 nur Meldungen, 2 alle
DS_OY = 90
ds_opt: lda #0
        STAL DSO
@l:     lda #WX+DS_PX
        sta RX
        jsr ds_oy
        sta RY
        LDAL DSO
        cmp #5                  ; 2.4.5: Taskleiste verbergen (LKF Bit 3)
        beq @b
        cmp #3
        bcc @b
        bne @b4
        lda LKF+1
        and #$00FF
        beq @c
        lda #1
        bra @c
@b4:    lda LKF+2               ; Tipps beim Start (Bit 0 gesetzt = aus)
        and #$0001
        eor #$0001
        bra @c
@b:     asl
        tax
        LDALX ds_om
        and LKF
        beq *+5
        lda #1
        EORLX ds_ox
@c:     jsr x5_chk
        lda #WX+DS_PX+13
        sta SX
        jsr ds_oy
        inc a
        sta SY
        jsr t5_clr
        LDAL DSO
        asl
        asl
        tax
        LDALX ds_ot
        pha
        LDALX ds_ot+2
        tax
        pla
        jsr t5_sl
        LDAL DSO
        cmp #3
        bne @d
        lda LKF+1
        and #$00FF
        cmp #3
        bcc *+5
        lda #0
        asl
        asl
        tax
        LDALX ds_os
        pha
        LDALX ds_os+2
        tax
        pla
        jsr t5_sl
@d:     lda #BLACK
        CALL setcolor
        jsr t5_draw
        INCL DSO
        cmp #6
        bcs *+5
        jmp @l
        rts
ds_oy:  LDAL DSO
        asl
        asl
        STAL DSO+2
        asl
        clc
        ADCL DSO+2
        clc
        adc #WY+DS_OY
        rts
ds_oclk:
        lda #0
        STAL DSO
@l:     lda #WX+DS_PX
        sta RX
        jsr ds_oy
        sta RY
        lda #DS_PW+4
        sta RW
        lda #11
        sta RH
        CALL inrect
        bcs @hit
        INCL DSO
        cmp #6
        bcc @l
        rts
@hit:   LDAL DSO
        cmp #4
        bne @h3
        lda LKF+2               ; 2.4.2: Tipp beim Start; eingeschaltet gleich zeigen
        eor #$0001
        sta LKF+2
        CALL save_prefs
        CALL redraw_all
        lda LKF+2
        and #$0001
        bne *+6
        JSLF xf_tw_open
        rts
@h3:    cmp #5
        beq *+7
        cmp #3
        bcs @snd
        asl
        tax
        LDALX ds_om
        eor LKF
        sta LKF
        JSLF xf_tip_off
        bra @sv
@snd:   sep #$20
        lda LKF+1
        inc a
        cmp #3
        bcc *+4
        lda #0
        sta LKF+1
        rep #$20
@sv:    CALL save_prefs
        CALL redraw_all
        rts
ds_om:  .word 1, 2, 4, 0, 0, 8
ds_ox:  .word 1, 0, 1, 0, 0, 0
ds_ot:  .addr ds_o1, ds_o1_en, ds_o2, ds_o2_en, ds_o3, ds_o3_en, ds_o4, ds_o4_en, ds_o5, ds_o5_en, ds_o6, ds_o6_en
ds_os:  .addr ds_s0, ds_s0_en, ds_s1, ds_s1_en, ds_s2, ds_s2_en
DSO:    .res 4
; Zeile unter der Maus -> A
ds_rowy: CALL lmy
        sec
        sbc #WY+29
        ldx #10
        CALL gdiv
        rts
; Bild A (0 = keins) waehlen, laden und alles neu zeichnen
ds_wset: STAL WPSEL
        jsr wp_pick
        CALL redraw_all
        rts
; Schema A uebernehmen und merken
ds_set: jsr ds_apply
        LDAL DSCUR
        sep #$20
        STAL DSPREF
        rep #$20
        CALL save_prefs
        rts

ds_key: lda KEYC
        cmp #$1B
        beq @c
        cmp #$0D
        bne @1
@c:     jmp g9_esc
@1:     cmp #$09                ; Tab: andere Liste
        beq @tab
        cmp #$15                ; rechts/links: auch Listenwechsel
        beq @tr
        cmp #$08
        bne @2
        lda #0
        bra @ts
@tr:    lda #1
        bra @ts
@tab:   LDAL DSFOC
        eor #1
@ts:    STAL DSFOC
        CALL redraw_win
        rts
@2:     cmp #$0A
        beq @dn
        cmp #$0B
        beq @up
        rts
@dn:    LDAL DSFOC
        bne @wd
        LDAL DSCUR
        inc a
        cmp #DS_N
        bcs @r
        bra @s
@up:    LDAL DSFOC
        bne @wu
        LDAL DSCUR
        beq @r
        dec a
@s:     jsr ds_set
        CALL redraw_all
@r:     rts
@wd:    LDAL WPSEL
        CMPL WPN
        bcs @r
        inc a
        jmp ds_wset
@wu:    LDAL WPSEL
        beq @r
        dec a
        jmp ds_wset

; ---------- Hintergrundbilder ----------
; *:HINTERGRUND auflisten (Typ $C1, hoechstens 12) -> WPNM, WPN; WPSEL =
; der gemerkte Name
wp_list:
        lda #0
        STAL WPN
        STAL WPSEL
        lda #2
        STAL WPOP
        lda #wp_dir
        STAL WPOP+4
        jsr x5_bnk
        STAL WPOP+6
        lda #$2010
        ldx #WPOP
        jsr x5_gsos
        bcc *+3
        rts
        LDAL WPOP+2
        STAL WPGE+2
@e:     lda #7                  ; GetDirEntry
        STAL WPGE
        lda #0
        STAL WPGE+4
        lda #1
        STAL WPGE+6
        STAL WPGE+8
        lda #WPEN
        STAL WPGE+10
        jsr x5_bnk
        STAL WPGE+12
        lda #36
        STAL WPEN
        lda #$201C
        ldx #WPGE
        jsr x5_gsos
        bcs @x
        LDAL WPGE+16
        cmp #$00C1
        bne @e
        LDAL WPEN+2
        cmp #16
        bcs @e
        LDAL WPN
        cmp #11                 ; 2.1.85: 11 Bilder + "kein Bild"
        bcs @x
        asl
        asl
        asl
        asl
        tax
        LDAL WPEN+2
        sep #$20
        STALX WPNM
        rep #$20
        ldy #0
@c:     tya
        CMPL WPEN+2
        bcs @n
        phx
        tyx
        LDALX WPEN+4
        plx
        inx
        sep #$20
        STALX WPNM
        rep #$20
        iny
        bra @c
@n:     INCL WPN
        jsr wp_same             ; der gemerkte?
        bcs *+5
        jmp @e
        LDAL WPN
        STAL WPSEL
        jmp @e
@x:     LDAL WPOP+2
        STAL WPGE+2
        lda #1
        STAL WPGE
        lda #$2014
        ldx #WPGE
        jsr x5_gsos
        rts
wp_dir: .word 13
        .byte "*:HINTERGRUND"
; C=1 wenn der Eintrag WPN-1 der gemerkte Name ist
wp_same:
        LDAL WPN
        dec a
        asl
        asl
        asl
        asl
        STAL DST
        LDAL WPPREF
        and #$00FF
        beq @n
        STAL DST2
        ldy #0
@c:     tya
        clc
        ADCL DST
        tax
        LDALX WPNM
        and #$00FF
        STAL DSE
        tyx
        LDALX WPPREF
        and #$00FF
        CMPL DSE
        bne @n
        iny
        tya
        dec a
        CMPL DST2
        bcc @c
        sec
        rts
@n:     clc
        rts
; Auswahl WPSEL uebernehmen: Name merken, Bild laden oder aus
wp_pick:
        LDAL WPSEL
        bne @on
        sep #$20
        lda #0
        STAL WPPREF
        rep #$20
        lda #0
        STAL WPON
        bra @sv
@on:    dec a
        asl
        asl
        asl
        asl
        tax
        ldy #0
@c:     LDALX WPNM
        phx
        tyx
        STALX WPPREF
        plx
        inx
        inx
        iny
        iny
        cpy #16
        bcc @c
        jsr wp_load
@sv:    CALL save_prefs
        rts

; Bild WPPREF laden und umsetzen -> WPH, WPON
wp_load:
        lda #0
        STAL WPON
        LDAL WPH                ; Griff einmal holen
        ORAL WPH+2
        bne @h
        pha
        pha
        pea WP_SZ>>16
        pea WP_SZ&$FFFF
        lda USERID
        pha
        pea $C010
        pea $0000
        pea $0000
        TOOL $0902
        pla
        STAL WPH
        pla
        STAL WPH+2
        bcc @h
        lda #0
        STAL WPH
        STAL WPH+2
        rts
@h:     ldx #0                  ; Pfad *:HINTERGRUND:NAME
@cp:    LDALX wp_dir+2
        STALX WPPA+2
        inx
        inx
        cpx #14
        bcc @cp
        lda #':'
        sep #$20
        STAL WPPA+2+13
        rep #$20
        LDAL WPPREF
        and #$00FF
        STAL DST
        ldx #0
@cn:    txa
        CMPL DST
        bcs @cd
        LDALX WPPREF+1
        phx
        pha
        txa
        clc
        adc #14
        tax
        pla
        sep #$20
        STALX WPPA+2
        rep #$20
        plx
        inx
        bra @cn
@cd:    LDAL DST
        clc
        adc #14
        STAL WPPA
        lda #2                  ; oeffnen, 32 KB lesen
        STAL WPOP
        lda #WPPA
        STAL WPOP+4
        jsr x5_bnk
        STAL WPOP+6
        lda #$2010
        ldx #WPOP
        jsr x5_gsos
        bcc *+3
        rts
        jsr wp_ptr
        lda #4
        STAL WPGE
        LDAL WPOP+2
        STAL WPGE+2
        lda PSRC
        STAL WPGE+4
        lda PSRC+2
        STAL WPGE+6
        lda #$8000
        STAL WPGE+8
        lda #0
        STAL WPGE+10
        lda #$2012
        ldx #WPGE
        jsr x5_gsos
        php
        LDAL WPOP+2
        STAL WPGE+2
        lda #1
        STAL WPGE
        lda #$2014
        ldx #WPGE
        jsr x5_gsos
        plp
        bcc *+3
        rts
        jsr wp_map              ; Tabelle: Palette/Farbe/Raster -> Farbe
        jsr wp_conv             ; Bild umsetzen
        lda #1
        STAL WPON
        rts
; PSRC = Griff
wp_ptr: LDAL WPH
        sta PSRC
        LDAL WPH+2
        sta PSRC+2
        ldy #2
        lda [PSRC],y
        tax
        lda [PSRC]
        sta PSRC
        stx PSRC+2
        rts
; Umsetztabelle bei $8000: [Palette*64 + Farbe*4 + Raster] = naechste
; Oberflaechenfarbe zu (Farbe + Rasterversatz)
wp_map: jsr wp_ptr
        lda #0
        STAL DSI
@l:     LDAL DSI                ; Eintrag DSI: Palette, Farbe, Raster
        cmp #1024
        bcc *+3
        rts
        lsr                     ; (Palette*16 + Farbe) * 2 = Bildpalette
        lsr
        asl
        clc
        adc #$7E00
        tay
        lda [PSRC],y            ; $0RGB
        STAL DSC
        LDAL DSI
        and #$0003
        tax
        LDALX wp_dth
        and #$00FF
        STAL DSD                ; Versatz (0..3) - 2 -> -2..+1 ... als +0..3
        lda #$FFFF              ; beste Entfernung
        STAL DSB
        lda #0
        STAL DSJ
@c:     LDAL DSJ                ; Oberflaechenfarbe DSJ (nicht 12-14:
        cmp #12                 ; die wechseln mit dem Schema)
        bcc @c0
        cmp #15
        bcs @c0
        jmp @nb
@c0:    asl
        tax
        lda palettes,x
        STAL DST2
        lda #0
        STAL DSE
        ldx #0                  ; drei Kanaele
@k:     LDAL DSC
        jsr wp_ch
        clc
        ADCL DSD
        sec
        sbc #2
        STAL DST
        LDAL DST2
        jsr wp_ch
        sec
        SBCL DST
        bpl *+6
        eor #$FFFF
        inc a
        asl                     ; Quadrat (Tabelle)
        phx
        tax
        LDALX wp_sq
        plx
        clc
        ADCL DSE
        STAL DSE
        inx
        cpx #3
        bcc @k
        LDAL DSE
        CMPL DSB
        bcs @nb
        STAL DSB
        LDAL DSJ
        STAL DSF
@nb:    INCL DSJ
        LDAL DSJ
        cmp #16
        bcs *+5
        jmp @c
        LDAL DSI                ; Ergebnis eintragen
        clc
        adc #$8000
        tay
        LDAL DSF
        sep #$20
        sta [PSRC],y
        rep #$20
        INCL DSI
        jmp @l
; Kanal X (0 B, 1 G, 2 R) aus $0RGB
wp_ch:  cpx #0
        beq @b
        cpx #1
        beq @g
        xba
        bra @m
@g:     lsr
        lsr
        lsr
        lsr
@b:
@m:     and #$000F
        rts
wp_dth: .byte 0, 2, 3, 1
wp_sq:  .word 0,1,4,9,16,25,36,49,64,81,100,121,144,169,196,225,256,289,324
; Bild in Oberflaechenfarben umsetzen (an Ort und Stelle)
wp_conv:
        jsr wp_ptr
        lda #0
        STAL DSYA
@y:     LDAL DSYA
        cmp #200
        bcc *+3
        rts
        clc                     ; SCB -> Palette * 64
        adc #$7D00
        tay
        lda [PSRC],y
        and #$000F
        asl
        asl
        asl
        asl
        asl
        asl
        STAL DSP
        LDAL DSYA                ; Raster-Zeile (0/2)
        and #$0001
        asl
        STAL DSR
        LDAL DSYA
        ldx #160
        CALL gmul
        STAL DSA
        lda #0
        STAL DSXA
@x:     LDAL DSXA
        cmp #160
        bcs @nx
        clc
        ADCL DSA
        tay
        lda [PSRC],y
        and #$00FF
        STAL DSC
        lsr                     ; oberes Halbbyte: Raster 0
        lsr
        lsr
        lsr
        asl
        asl
        clc
        ADCL DSP
        clc
        ADCL DSR
        clc
        adc #$8000
        phy
        tay
        lda [PSRC],y
        and #$000F
        asl
        asl
        asl
        asl
        STAL DSE
        LDAL DSC                ; unteres Halbbyte: Raster 1
        and #$000F
        asl
        asl
        clc
        ADCL DSP
        clc
        ADCL DSR
        clc
        adc #$8001
        tay
        lda [PSRC],y
        and #$000F
        ORAL DSE
        ply
        sep #$20
        sta [PSRC],y
        rep #$20
        INCL DSXA
        bra @x
@nx:    INCL DSYA
        jmp @y

; aus deskpat.s: Bild statt Fuellung. C=1 gezeichnet
xf_wp_draw:
        LDAL WPON
        bne *+4
        clc
        rtl
        jsr wp_ptr
        lda KT
        bpl *+5
        lda #0
        STAL DSYA
        lda KB
        cmp #187
        bcc *+5
        lda #186
        STAL DSYB
        lda KL                  ; Bytes
        bpl *+5
        lda #0
        lsr
        STAL DSXA
        lda KR
        cmp #321
        bcc *+5
        lda #320
        inc a
        lsr
        STAL DSXB
        LDAL DSXB               ; Bytes je Zeile
        sec
        SBCL DSXA
        bcc wpd_e
        beq wpd_e
        dec a
        STAL DSC
        lda PSRC+2              ; Bank der Quelle in den MVN-Befehl
        sep #$20
        STAL wp_mv+2
        lda PTR+2               ; Ziel: Bildschirm oder Zeichenpuffer
        STAL wp_mv+1
        rep #$20
wpd_y:  LDAL DSYA
        CMPL DSYB
        bcs wpd_e
        ldx #160
        CALL gmul
        clc
        ADCL DSXA
        STAL DSA
        LDAL DSYA               ; Ziel: linetab[Zeile] + DSXA
        asl
        tax
        lda linetab,x
        clc
        ADCL DSXA
        tay
        LDAL DSA                ; Quelle PSRC + Zeile*160 + DSXA
        clc
        adc PSRC
        tax
        LDAL DSC
        phb
wp_mv:  .byte $54, $E1, $00     ; MVN (Quellbank wird eingesetzt)
        plb
        INCL DSYA
        bra wpd_y
wpd_e:  sec
        rtl
; C=1 wenn ein Bild aktiv ist (desk_sel_redraw: dann alles neu)
xf_wp_on:
        LDAL WPON
        cmp #1
        rtl

DSCUR:  .res 2
DSI:    .res 2
DSJ:    .res 2
DST:    .res 2
DST2:   .res 2
DSC:    .res 2
DSD:    .res 2
DSB:    .res 2
DSE:    .res 2
DSF:    .res 2
DSP:    .res 2
DSR:    .res 2
DSA:    .res 2
DSXA:    .res 2
DSXB:   .res 2
DSYA:    .res 2
DSYB:   .res 2
WPON:   .res 2
WPH:    .res 4
WPN:    .res 2
WPSEL:  .res 2
DSFOC:  .res 2
WPOP:   .res 10
WPGE:   .res 24
WPEN:   .res 40
WPPA:   .res 34
WPNM:   .res 12*16
