; ================================================================
; GS/OS95 2.1.83: HDMI als zweiter Bildschirm (AppleSqueezer GS Turbo,
; Kern 27, 256 Farben 320 x 200), Bildschirmfoto als BMP, IIgs-Bilder ($C1)
; auf HDMI. Bank X8.
; Apfel-H (Schreibtisch/Explorer) schaltet die HDMI-Anzeige ein und aus:
; grosse Uhr, Datum, freier Speicher, Zahl der Fenster. Sie wird in jedem
; Durchlauf der Hauptschleife nachgefuehrt (sekundengenau). Der
; Bildbetrachter (hd.inc) schaltet danach auf die Anzeige zurueck.
; Apfel-# (Apfel-Umschalt-3) speichert den Schreibtisch als *:FOTOnn.BMP.
; ================================================================
HM_BG   = 0                     ; Farben 0-99: Verlauf, 250-255: Schrift
HM_WH   = 250
HM_YE   = 251
HM_CY   = 252
HM_GR   = 253

xf_hm_toggle:
        LDAL HMON
        beq @on
        LDAL HMMODE             ; 2.1.84: Uhr -> Sterne -> aus
        bne @of
        lda #1
        STAL HMMODE
        jsr hm_sinit
        rtl
@of:    lda #0
        STAL HMMODE
        jsr hm_off
        rtl
@on:    jsr hd_card
        bcs @c
        lda #28
        CALL show_msg_nr
        CALL redraw_all
        rtl
@c:     LDAL HDON               ; Betrachter offen? Dann nicht
        bne @r
        jsr hd_alloc
        bcc @a
        lda #29
        CALL show_msg_nr
        CALL redraw_all
        rtl
@a:     LDAL HDHN               ; Block gehoert der Anzeige
        STAL HMHN
        LDAL HDHN+2
        STAL HMHN+2
        LDAL HDBK
        STAL HMBK
        lda #0
        STAL HDHN
        STAL HDHN+2
        jsr hm_pal
        lda #$FFFF
        STAL HMLS
        STAL HMLM
        lda #1
        STAL HMON
        jsr hm_tick0
        jsr hm_show
@r:     rtl

; Anzeige einschalten (VBANK = HMBK, VMODE 3)
hm_show:
        sep #$20
        LDAL HMBK
        sta $E50003
        lda #$03
        sta $E50002
        lda $E0C029
        ora #$C0
        sta $E0C029
        rep #$20
        rts
; aus (auch vor dem Start eines Programms, xf_hm_off)
xf_hm_off:
        jsr hm_off
        rtl
hm_off: LDAL HMON
        beq @r
        sep #$20
        lda #0
        sta $E50002
        rep #$20
        lda #0
        STAL HMON
        LDAL HMHN+2
        pha
        LDAL HMHN
        pha
        TOOL $1002
@r:     rts

; Palette: 0-99 Verlauf Nachtblau -> Violett, 250-253 Schrift
hm_pal: LDAL HMBK
        sta PDST+2
        lda #$FC00
        sta PDST
        ldy #0
        ldx #0
@l:     txa                     ; R = X/2, G = X/4, B = 40 + X
        lsr
        sep #$20
        sta [PDST],y
        rep #$20
        iny
        txa
        lsr
        lsr
        sep #$20
        sta [PDST],y
        rep #$20
        iny
        txa
        clc
        adc #40
        sep #$20
        sta [PDST],y
        iny
        lda #0
        sta [PDST],y
        rep #$20
        iny
        inx
        cpx #100
        bcc @l
        ldy #HM_WH*4            ; Schriftfarben
        ldx #0
@f:     LDALX hm_fc
        sta [PDST],y
        iny
        iny
        inx
        inx
        cpx #16
        bcc @f
        ldy #100*4              ; 2.1.84: Regenbogen 100-163 (Pegel)
        ldx #0
@rb:    txa                     ; rot -> gelb -> gruen -> tuerkis
        cmp #32
        bcs @g
        lda #255                ; R
        STAL HMT
        txa
        asl
        asl
        asl
        STAL HMT2               ; G steigt
        lda #0
        STAL HMT3
        bra @wr
@g:     sec
        sbc #32
        asl
        asl
        asl
        eor #$00FF
        STAL HMT                ; R faellt
        lda #255
        STAL HMT2
        txa
        sec
        sbc #32
        asl
        asl
        asl
        STAL HMT3               ; B steigt
@wr:    LDAL HMT
        sep #$20
        sta [PDST],y
        iny
        LDAL HMT2
        sta [PDST],y
        iny
        LDAL HMT3
        sta [PDST],y
        iny
        lda #0
        sta [PDST],y
        rep #$20
        iny
        inx
        cpx #64
        bcc @rb
        rts
hm_fc:  .byte 255,255,255,0, 255,220,60,0, 90,230,255,0, 170,170,200,0

; Zeilen A bis X-1 mit dem Verlauf fuellen
hm_band:
        STAL HMY0
        txa
        STAL HMY1
@y:     LDAL HMY0
        CMPL HMY1
        bcs @r
        jsr hm_row              ; PDST = Zeilenanfang
        LDAL HMY0               ; Farbe = Zeile / 2 (0-99)
        lsr
        and #$00FF
        STAL HMT
        xba
        ORAL HMT
        ldy #0
@x:     sta [PDST],y
        iny
        iny
        cpy #320
        bcc @x
        INCL HMY0
        bra @y
@r:     rts
; PDST = Bank HMBK, Zeile HMY0
hm_row: LDAL HMY0
        jsr hd_m320
        LDAL HDT2
        sta PDST
        LDAL HMBK
        sta PDST+2
        rts

; ---------- Text in die Bank: Puffer HMSTR (Laenge + Zeichen) ----------
hm_clr: lda #0
        STAL HMSTR
        rts
hm_ch:  phx
        pha
        LDAL HMSTR
        inc a
        STAL HMSTR
        tax
        pla
        sep #$20
        STALX HMSTR+1
        rep #$20
        plx
        rts
; Zahl A zweistellig
hm_n2:  ldx #10
        CALL gdiv
        lda GMC
        clc
        adc #'0'
        jsr hm_ch
        lda GMR
        clc
        adc #'0'
        jmp hm_ch
; Zahl A (16 Bit) ohne fuehrende Nullen
hm_num: ldx #0
@d:     phx
        ldx #10
        CALL gdiv
        plx
        lda GMR
        pha
        inx
        lda GMC
        bne @d
@o:     pla
        clc
        adc #'0'
        jsr hm_ch
        dex
        bne @o
        rts
; Text A (Laenge + Zeichen, diese Bank) anhaengen; X = englisch
hm_sl:  ldy LANG
        beq @d
        txa
@d:     sta LP2
        jsr x8_bank
        sta LP2+2
        lda [LP2]
        and #$00FF
        STAL HMT
        ldy #1
@l:     tya
        dec a
        CMPL HMT
        bcs @r
        lda [LP2],y
        and #$00FF
        phy
        jsr hm_ch
        ply
        iny
        bra @l
@r:     rts
; Glyphe fuer Zeichen A -> LP (Bank ABANK). Breite -> A
hm_gl:  and #$00FF
        cmp #$80
        bcs @x
        cmp #$20
        bcc @q
        cmp #$7F
        bcs @q
        sec
        sbc #$20
        asl
        tax
        lda font_tab,x
        bra @p
@x:     cmp #$87
        bcs @q
        sec
        sbc #$80
        asl
        tax
        lda font_ext,x
        bra @p
@q:     lda #'?'-$20
        asl
        tax
        lda font_tab,x
@p:     sta LP2
        lda ABANK
        sta LP2+2
        lda [LP2]
        and #$00FF
        rts
; Breite von HMSTR bei Massstab HMSC -> A
hm_wid: lda #0
        STAL HMW
        ldx #0
@l:     txa
        CMPL HMSTR
        bcs @r
        phx
        LDALX HMSTR+2
        jsr hm_gl
        inc a                   ; 1 Punkt Abstand
        clc
        ADCL HMW
        STAL HMW
        plx
        inx
        bra @l
@r:     LDAL HMW
        jmp hm_msc
; HMSTR mittig in Zeile HMY, Massstab HMSC, Farbe HMCO zeichnen
hm_txt: jsr hm_wid
        eor #$FFFF
        sec
        adc #320
        lsr
        STAL HMX
        ldx #0
@c:     txa
        CMPL HMSTR
        bcc *+3
        rts
        phx
        LDALX HMSTR+2
        jsr hm_gl
        STAL HMGW
        jsr hm_glyph
        LDAL HMGW               ; weiter um (Breite + 1) * HMSC
        inc a
        jsr hm_msc
        clc
        ADCL HMX
        STAL HMX
        plx
        inx
        bra @c
; Glyphe LP (Breite HMGW, 9 Zeilen) an HMX/HMY
hm_glyph:
        lda #0
        STAL HMR
@r:     LDAL HMR
        cmp #9
        bcs @e
        clc
        adc #2
        tay
        lda [LP2],y
        and #$00FF
        STAL HMBI
        lda #0
        STAL HMK
@k:     LDAL HMK
        CMPL HMGW
        bcs @nr
        LDAL HMBI
        and #$0080
        beq @nb
        jsr hm_sq
@nb:    LDAL HMBI
        asl
        STAL HMBI
        INCL HMK
        bra @k
@nr:    INCL HMR
        bra @r
@e:     rts
; Quadrat HMSC x HMSC fuer Punkt (HMK, HMR)
hm_sq:  LDAL HMR                ; y = HMY + HMR * HMSC
        jsr hm_msc
        clc
        ADCL HMY
        STAL HMY0
        LDAL HMK                ; x = HMX + HMK * HMSC
        jsr hm_msc
        clc
        ADCL HMX
        STAL HMXQ
        LDAL HMSC
        STAL HMT2
@y:     jsr hm_row
        LDAL HMXQ
        tay
        LDAL HMSC
        tax
        LDAL HMCO
        sep #$20
@x:     sta [PDST],y
        iny
        dex
        bne @x
        rep #$20
        INCL HMY0
        DECL HMT2
        bne @y
        rts
; A * HMSC
hm_msc: STAL HMT
        LDAL HMSC
        tax
        lda #0
@l:     clc
        ADCL HMT
        dex
        bne @l
        rts

; ---------- Inhalt ----------
; einmal je Durchlauf der Hauptschleife (xf_x5_frame)
xf_hm_tick:
        LDAL HMON
        beq @r
        LDAL HDON               ; Betrachter zeigt gerade ein Bild
        bne @r
        LDAL MUON               ; 2.1.84: Musik spielt -> Pegel
        beq @nm
        jsr hm_viz
        rtl
@nm:    LDAL HMVZ               ; Pegel vorbei: Anzeige neu
        beq @nv
        lda #0
        STAL HMVZ
        lda #$FFFF
        STAL HMLM
        LDAL HMMODE
        beq @nv
        jsr hm_sinit
@nv:    LDAL HMMODE
        beq @ck
        jsr hm_stars
        rtl
@ck:    jsr hm_tick0
@r:     rtl

; ---------- 2.1.84: Pegel der Musik (mu.inc) ----------
; vier Saeulen in Regenbogenfarben (100-163), nur geaenderte Zeilen
hm_viz: LDAL HMVZ
        bne @go
        lda #1                  ; Einstieg: Flaeche schwarz, Titel
        STAL HMVZ
        lda #0
        ldx #200
        jsr hm_black
        jsr hm_clr
        lda #hm_tm
        ldx #hm_tm_en
        jsr hm_sl
        lda #8
        STAL HMY
        lda #2
        STAL HMSC
        lda #HM_GR
        STAL HMCO
        jsr hm_txt
        ldx #6
        lda #0
@z:     STALX HMVH
        dex
        dex
        bpl @z
@go:    lda #0
        STAL HMK
@c:     LDAL HMK
        cmp #4
        bcc *+3
        rts
        asl
        tax
        LDALX MCHV-0            ; Lautstaerke 0..64 des Kanals
        cmp #65
        bcc *+5
        lda #64
        asl                     ; Hoehe 0..128
        STAL HMT
        LDALX HMVH
        CMPL HMT
        beq @n
        STAL HMT2               ; alte Hoehe
        LDAL HMT
        STALX HMVH
        LDAL HMK                ; x = 20 + k * 75
        ldx #75
        CALL gmul
        clc
        adc #20
        STAL HMXQ
        lda #0                  ; Zeilen 0..127 ueber der Grundlinie 180
        STAL HMR
@y:     LDAL HMR
        cmp #128
        bcs @n
        eor #$FFFF
        sec
        adc #179
        STAL HMY0
        jsr hm_row
        LDAL HMR                ; Farbe: unter der Hoehe Regenbogen, sonst schwarz
        CMPL HMT
        bcs @bk
        lsr
        clc
        adc #100
        bra @fc
@bk:    lda #0
@fc:    STAL HMB
        xba
        ORAL HMB
        tax
        LDAL HMXQ
        tay
        txa
        ldx #30
@w:     sta [PDST],y
        iny
        iny
        dex
        bne @w
        INCL HMR
        bra @y
@n:     INCL HMK
        jmp @c
; Zeilen A..X-1 schwarz (Farbe 0)
hm_black:
        STAL HMY0
        txa
        STAL HMY1
@y:     LDAL HMY0
        CMPL HMY1
        bcs @r
        jsr hm_row
        ldy #0
        lda #0
@x:     sta [PDST],y
        iny
        iny
        cpy #320
        bcc @x
        INCL HMY0
        bra @y
@r:     rts

; ---------- 2.1.84: Sternenfeld (Schoner am HDMI) ----------
HM_NST = 48
hm_sinit:
        lda #0
        ldx #200
        jsr hm_black
        ldx #0
@i:     txa                     ; Richtung aus der Tabelle, Abstand gestreut
        STALX HMSD
        jsr hm_rnd
        and #$003F
        STALX HMSR
        lda #$FFFF
        STALX HMSP
        inx
        inx
        cpx #HM_NST*2
        bcc @i
        rts
hm_rnd: LDAL HMRS
        bne *+5
        lda #$ACE1
        lsr
        bcc *+5
        eor #$B400
        STAL HMRS
        rts
hm_stars:
        LDAL HMBK
        sta PDST+2
        lda #0
        STAL HMSI
@l:     LDAL HMSI
        tax
        LDALX HMSP              ; alten Punkt loeschen
        cmp #$FFFF
        beq @n0
        tay
        lda #0
        sta PDST
        sep #$20
        sta [PDST],y
        rep #$20
@n0:    LDAL HMSI               ; weiter nach aussen (je weiter, desto schneller)
        tax
        LDALX HMSR
        lsr
        lsr
        lsr
        lsr
        inc a
        STAL HMB
        LDALX HMSR
        clc
        ADCL HMB
        STALX HMSR
        STAL HMT3               ; r
        LDALX HMSD              ; Richtung: Eintrag (d mod 32)
        and #$003E
        asl
        tax
        LDALX hm_sdir
        STAL HMT                ; dx
        LDALX hm_sdir+2
        STAL HMT2               ; dy
        LDAL HMT
        jsr hm_smul
        clc
        adc #160
        STAL HMX
        LDAL HMT2
        jsr hm_smul
        clc
        adc #100
        STAL HMY0
        LDAL HMX                ; draussen? neu beginnen
        cmp #320
        bcs @rs
        LDAL HMY0
        cmp #200
        bcs @rs
        jsr hm_row              ; PDST = Zeile
        LDAL HMX
        clc
        adc PDST
        tay
        LDAL HMSI
        tax
        tya
        STALX HMSP
        lda #0
        sta PDST
        LDAL HMT3               ; Helligkeit nach Abstand
        cmp #64
        bcc @d
        lda #HM_WH
        bra @p
@d:     lda #HM_GR
@p:     sep #$20
        sta [PDST],y
        rep #$20
        bra @nx
@rs:    jsr hm_rnd
        and #$000F
        pha
        LDAL HMSI
        tax
        pla
        STALX HMSR
        jsr hm_rnd
        pha
        LDAL HMSI
        tax
        pla
        STALX HMSD
        lda #$FFFF
        STALX HMSP
@nx:    LDAL HMSI
        inc a
        inc a
        STAL HMSI
        cmp #HM_NST*2
        bcs *+5
        jmp @l
        rts
; A (-127..127) * HMT3 / 128 (mit Vorzeichen)
hm_smul:
        STAL HMB
        bpl @p
        eor #$FFFF
        inc a
@p:     STAL HMQ
        LDAL HMT3
        tax
        lda #0
@m:     cpx #0
        beq @d
        clc
        ADCL HMQ
        dex
        bra @m
@d:     xba                     ; / 256 * 2 = / 128
        and #$00FF
        asl
        STAL HMQ
        LDAL HMB
        bpl @r
        LDAL HMQ
        eor #$FFFF
        inc a
        rts
@r:     LDAL HMQ
        rts
; 32 Richtungen (dx, dy) * 127
hm_sdir: .word 127,0, 125,25, 117,49, 106,71, 90,90, 71,106, 49,117, 25,125
         .word 0,127, $FFE7,125, $FFCF,117, $FFB9,106, $FFA6,90, $FF95,71, $FF8B,49, $FF83,25
         .word $FF81,0, $FF83,$FFE7, $FF8B,$FFCF, $FF95,$FFB9, $FFA6,$FFA6, $FFB9,$FF95, $FFCF,$FF8B, $FFE7,$FF83
         .word 0,$FF81, 25,$FF83, 49,$FF8B, 71,$FF95, 90,$FFA6, 106,$FFB9, 117,$FFCF, 125,$FFE7
hm_tick0:
        pha
        pha
        pha
        pha
        TOOL $0D03              ; ReadTimeHex
        pla
        STAL HMC0               ; Minute/Sekunde
        pla
        STAL HMC1               ; Jahr/Stunde
        pla
        STAL HMC2               ; Monat/Tag
        pla
        STAL HMC3               ; Wochentag
        LDAL HMC0
        and #$00FF
        CMPL HMLS
        bne *+3
        rts
        STAL HMLS
        LDAL HMC0               ; neue Minute: alles neu
        xba
        and #$00FF
        CMPL HMLM
        beq @t
        STAL HMLM
        jsr hm_all
        rts
@t:     lda #46                 ; nur die Uhr
        ldx #100
        jsr hm_band
        jmp hm_clock
hm_all: lda #0
        ldx #200
        jsr hm_band
        jsr hm_clr              ; Kopf
        lda #hm_t1
        ldx #hm_t1
        jsr hm_sl
        lda #10
        STAL HMY
        lda #2
        STAL HMSC
        lda #HM_GR
        STAL HMCO
        jsr hm_txt
        jsr hm_clock
        jsr hm_clr              ; Datum: Wochentag, TT.MM.JJJJ
        LDAL HMC3
        xba
        and #$00FF
        dec a
        cmp #7
        bcc *+5
        lda #0
        asl
        tax
        LDALX hm_wd
        pha
        LDALX hm_wde
        tax
        pla
        jsr hm_sl
        lda #','
        jsr hm_ch
        lda #' '
        jsr hm_ch
        LDAL HMC2
        and #$00FF
        inc a
        jsr hm_n2
        lda #'.'
        jsr hm_ch
        LDAL HMC2
        xba
        and #$00FF
        inc a
        jsr hm_n2
        lda #'.'
        jsr hm_ch
        LDAL HMC1
        xba
        and #$00FF
        clc
        adc #1900
        jsr hm_num
        lda #112
        STAL HMY
        lda #2
        STAL HMSC
        lda #HM_CY
        STAL HMCO
        jsr hm_txt
        jsr hm_clr              ; frei: N KB, Fenster: N
        lda #hm_t2
        ldx #hm_t2_en
        jsr hm_sl
        pha
        pha
        TOOL $1B02              ; FreeMem
        pla
        STAL HMT
        pla
        xba                     ; (hoch << 6) | (niedrig >> 10)
        and #$FF00
        lsr
        lsr
        STAL HMT2
        LDAL HMT
        xba
        lsr
        lsr
        and #$003F
        ORAL HMT2
        jsr hm_num
        lda #hm_t3
        ldx #hm_t3_en
        jsr hm_sl
        lda NWIN
        jsr hm_num
        lda #156
        STAL HMY
        lda #1
        STAL HMSC
        lda #HM_WH
        STAL HMCO
        jsr hm_txt
        jsr hm_clr
        lda #hm_t4
        ldx #hm_t4_en
        jsr hm_sl
        lda #176
        STAL HMY
        lda #HM_GR
        STAL HMCO
        jmp hm_txt
hm_clock:
        jsr hm_clr              ; HH:MM:SS gross
        LDAL HMC1
        and #$00FF
        jsr hm_n2
        lda #':'
        jsr hm_ch
        LDAL HMC0
        xba
        and #$00FF
        jsr hm_n2
        lda #':'
        jsr hm_ch
        LDAL HMC0
        and #$00FF
        jsr hm_n2
        lda #50
        STAL HMY
        lda #5
        STAL HMSC
        lda #HM_YE
        STAL HMCO
        jmp hm_txt
hm_wd:  .word hm_d1, hm_d2, hm_d3, hm_d4, hm_d5, hm_d6, hm_d7
hm_wde: .word hm_d1_en, hm_d2_en, hm_d3_en, hm_d4_en, hm_d5_en, hm_d6_en, hm_d7_en

; ---------- Bildschirmfoto: Schreibtisch -> *:FOTOnn.BMP ----------
xf_shot:
        lda #1                  ; freien Namen suchen
        STAL HMNO
@n:     jsr hm_fname
        lda #2                  ; GetFileInfo pCount 2 (gibt es die Datei?)
        STAL HMGF
        lda #HMFN
        STAL HMGF+2
        jsr x8_bank
        STAL HMGF+4
        lda #$2006
        ldx #HMGF
        jsr x8_gsos
        bcs @free
        INCL HMNO
        LDAL HMNO
        cmp #100
        bcc @n
        jmp @er
@free:  lda #4                  ; Create: Typ $06, Hilfstyp 0
        STAL HMCR
        lda #HMFN
        STAL HMCR+2
        jsr x8_bank
        STAL HMCR+4
        lda #$C3
        STAL HMCR+6
        lda #$06
        STAL HMCR+8
        lda #0
        STAL HMCR+10
        STAL HMCR+12
        lda #$2001
        ldx #HMCR
        jsr x8_gsos
        bcs @er
        lda #2                  ; oeffnen
        STAL HDOP
        lda #HMFN
        STAL HDOP+4
        jsr x8_bank
        STAL HDOP+6
        lda #$2010
        ldx #HDOP
        jsr x8_gsos
        bcs @er
        LDAL HDOP+2
        STAL HDREF
        jsr hm_bmphdr           ; Kopf + Palette (aus den 16 SHR-Paletten)
        lda #HDH
        ldx #54+1024
        jsr hm_write
        bcs @ec
        lda #199                ; Zeilen von unten nach oben
        STAL HMY0
@ln:    jsr hm_shrrow
        lda #HMROW
        ldx #320
        jsr hm_write
        bcs @ec
        LDAL HMY0
        beq @ok
        dec a
        STAL HMY0
        bra @ln
@ok:    jsr hd_close
        lda #31
        bra @m
@ec:    jsr hd_close
@er:    lda #32
@m:     CALL show_msg_nr
        CALL redraw_all
        rtl
; *:FOTOnn.BMP mit nn = HMNO
hm_fname:
        ldx #0
@c:     LDALX hm_fn0
        STALX HMFN
        inx
        inx
        cpx #16
        bcc @c
        LDAL HMNO
        ldx #10
        CALL gdiv
        lda GMC
        clc
        adc #'0'
        sep #$20
        STAL HMFN+2+6
        rep #$20
        lda GMR
        clc
        adc #'0'
        sep #$20
        STAL HMFN+2+7
        rep #$20
        rts
hm_fn0: .word 12
        .byte "*:FOTO00.BMP"
        .byte 0,0
; A = Puffer (diese Bank), X = Anzahl: schreiben
hm_write:
        STAL HDRD+4
        txa
        STAL HDRD+8
        jsr x8_bank
        STAL HDRD+6
        LDAL HDREF
        STAL HDRD+2
        lda #0
        STAL HDRD+10
        lda #4
        STAL HDRD
        lda #$2013
        ldx #HDRD
        jmp x8_gsos
; BMP-Kopf und Palette nach HDH
hm_bmphdr:
        ldx #0
@c:     LDALX hm_bh
        STALX HDH
        inx
        inx
        cpx #54
        bcc @c
        ldx #0                  ; Palette: SHR $E1:9E00, 16 x 16 Farben $0RGB
@p:     txa
        lsr
        tay                     ; Y = 2 * Farbe -> Adresse
        phx
        tyx
        lda $E19E00,x
        plx
        STAL HMT
        and #$000F              ; B
        jsr hm_x17
        sep #$20
        STALX HDH+54
        rep #$20
        LDAL HMT
        lsr
        lsr
        lsr
        lsr
        and #$000F              ; G
        jsr hm_x17
        sep #$20
        STALX HDH+55
        rep #$20
        LDAL HMT
        xba
        and #$000F              ; R
        jsr hm_x17
        sep #$20
        STALX HDH+56
        lda #0
        STALX HDH+57
        rep #$20
        inx
        inx
        inx
        inx
        cpx #1024
        bcc @p
        rts
hm_x17: STAL HMT3                ; A * 17
        asl
        asl
        asl
        asl
        clc
        ADCL HMT3
        rts
hm_bh:  .byte "BM"
        .dword 54+1024+64000, 0, 54+1024
        .dword 40, 320, 200
        .word 1, 8
        .dword 0, 64000, 2835, 2835, 256, 0
; Bildschirmzeile HMY0 ($E1:2000, 160 Bytes, SCB $E1:9D00) -> HMROW (320)
hm_shrrow:
        LDAL HMY0
        tax
        lda $E19D00,x
        and #$000F
        asl
        asl
        asl
        asl
        STAL HMB
        LDAL HMY0               ; Quelle = $2000 + Zeile * 160
        jsr hd_m320
        LDAL HDT2
        lsr
        clc
        adc #$2000
        STAL HMQ
        ldy #0
@l:     LDAL HMQ
        tax
        lda $E10000,x
        and #$00FF
        STAL HMT
        tya
        asl
        tax
        LDAL HMT
        lsr
        lsr
        lsr
        lsr
        ORAL HMB
        sep #$20
        STALX HMROW
        rep #$20
        LDAL HMT
        and #$000F
        ORAL HMB
        sep #$20
        STALX HMROW+1
        rep #$20
        INCL HMQ
        iny
        cpy #160
        bcc @l
        rts

; ---------- IIgs-Bild ($C1, 32 KB) in die Bank HDBK umsetzen ----------
; Datei offen (HDREF). C=1 Fehler
hd_shr: lda #0
        STAL HDMK
        STAL HDMK+2
        jsr hd_setm
        bcc *+5
        jmp @r
        LDAL HDREF              ; 32 KB nach Bank:$8000
        STAL HDRD+2
        lda #$8000
        STAL HDRD+4
        LDAL HDBK
        STAL HDRD+6
        lda #$8000
        STAL HDRD+8
        lda #0
        STAL HDRD+10
        lda #4
        STAL HDRD
        lda #$2012
        ldx #HDRD
        jsr x8_gsos
        bcc *+5
        jmp @r
        LDAL HDBK               ; SCB und Paletten retten ($FD00..$FFFF)
        sta PSRC+2
        sta PDST+2
        lda #$FD00
        sta PSRC
        ldy #0
@sv:    lda [PSRC],y
        tyx
        STALX HMSCB
        iny
        iny
        cpy #$300
        bcc @sv
        lda #0                  ; Zeilen umsetzen
        STAL HMY0
@ln:    LDAL HMY0
        tax
        LDALX HMSCB
        and #$000F
        asl
        asl
        asl
        asl
        STAL HMB
        LDAL HMY0
        jsr hd_m320
        LDAL HDT2
        sta PDST
        lsr
        clc
        adc #$8000
        sta PSRC
        ldy #0
@px:    lda [PSRC],y
        and #$00FF
        STAL HMT
        phy
        tya
        asl
        tay
        LDAL HMT
        lsr
        lsr
        lsr
        lsr
        ORAL HMB
        sep #$20
        sta [PDST],y
        rep #$20
        iny
        LDAL HMT
        and #$000F
        ORAL HMB
        sep #$20
        sta [PDST],y
        rep #$20
        ply
        iny
        cpy #160
        bcc @px
        INCL HMY0
        LDAL HMY0
        cmp #200
        bcc @ln
        lda #$FC00              ; Palette
        sta PDST
        ldx #0
@p:     txa
        lsr
        clc
        adc #$100               ; Paletten ab $FE00 = HMSCB+$100
        phx
        tax
        LDALX HMSCB
        plx
        STAL HMT
        txa
        tay
        LDAL HMT
        xba
        and #$000F              ; R
        jsr hm_x17
        sep #$20
        sta [PDST],y
        rep #$20
        iny
        LDAL HMT
        lsr
        lsr
        lsr
        lsr
        and #$000F              ; G
        jsr hm_x17
        sep #$20
        sta [PDST],y
        rep #$20
        iny
        LDAL HMT
        and #$000F              ; B
        jsr hm_x17
        sep #$20
        sta [PDST],y
        iny
        lda #0
        sta [PDST],y
        rep #$20
        inx
        inx
        inx
        inx
        cpx #1024
        bcc @p
        clc
@r:     rts
; SetMark HDMK
hd_setm:
        LDAL HDREF
        STAL HDMP+2
        lda #0
        STAL HDMP+4
        LDAL HDMK
        STAL HDMP+6
        LDAL HDMK+2
        STAL HDMP+8
        lda #3
        STAL HDMP
        lda #$2016
        ldx #HDMP
        jmp x8_gsos

HMON:   .res 2
HMMODE: .res 2
HMVZ:   .res 2
HMVH:   .res 8
HMRS:   .res 2
HMSI:   .res 2
HMSD:   .res HM_NST*2
HMSR:   .res HM_NST*2
HMSP:   .res HM_NST*2
HMHN:   .res 4
HMBK:   .res 2
HMLS:   .res 2
HMLM:   .res 2
HMY0:   .res 2
HMY1:   .res 2
HMY:    .res 2
HMX:    .res 2
HMXQ:   .res 2
HMSC:   .res 2
HMCO:   .res 2
HMW:    .res 2
HMGW:   .res 2
HMR:    .res 2
HMK:    .res 2
HMBI:   .res 2
HMT:    .res 2
HMT2:   .res 2
HMT3:   .res 2
HMB:    .res 2
HMQ:    .res 2
HMNO:   .res 2
HMC0:   .res 2
HMC1:   .res 2
HMC2:   .res 2
HMC3:   .res 2
HMGF:   .res 64
HMCR:   .res 16
HMFN:   .res 18
HMSTR:  .res 64
HMROW:  .res 322
HMSCB:  .res $300
