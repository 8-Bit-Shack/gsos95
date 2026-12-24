; ================================================================
; GS/OS95 2.1.81: 256-Farben-Bilder auf dem HDMI-Ausgang der AppleSqueezer
; GS Turbo (Kern 27+, Flag GFX). Experimentell, wie die Modi selbst.
; Doppelklick auf eine .BMP-Datei (8 Bit, 320 Punkte breit, 200 oder mehr
; Zeilen, unkomprimiert): Bild in einen eigenen 64-KB-Block (attrNoSpec,
; beginnt bei $xx0000), Palette (24 Bit) nach $FC00, VBANK/VMODE $03.
; Der Monitor des IIgs zeigt weiter den Schreibtisch. 2.1.82: Pfeil rechts
; oder Leertaste zeigt die naechste .BMP im Ordner, Pfeil links die vorige,
; jede andere Taste schaltet zurueck (VMODE 0). Ohne passende Karte: Meldung 28.
; ================================================================
xf_hd_try:
        ldx srcpath             ; Name endet auf .BMP?
        cpx #5
        bcc @no
        lda srcpath+2-4,x       ; ".B"
        and #$DFFF
        cmp #$422E
        bne @no
        lda srcpath+2-2,x       ; "MP"
        and #$DFDF
        cmp #$504D
        bne @no
        jsr hd_card
        bcs @ok
        lda #28                 ; keine passende Karte
        CALL show_msg_nr
        CALL redraw_all
        sec
        rtl
@ok:    jsr hd_show
        sec
        rtl
@no:    clc
        rtl

; 2.1.83: IIgs-Bild ($C1) bei eingeschalteter HDMI-Anzeige auf HDMI
xf_hd_shrtry:
        LDAL HMON
        bne @y
        clc
        rtl
@y:     jsr hd_show
        sec
        rtl

; C=1: GS Turbo, Kern >= 27, GFX-Flag
hd_card:
        JSLF xf_asr_isas
        bcc @n
        sep #$20                ; Kern >= 27 heisst GS Turbo (ab 25)
        lda $E2000C
        cmp #27
        bcc @n8
        lda $E2000E
        and #$08
        beq @n8
        rep #$20
        sec
        rts
@n8:    rep #$20
@n:     clc
        rts

hd_show:
        lda #0
        STAL HDON
        STAL HDREF
        jsr hd_alloc
        bcc @img
        lda #29
        bra @msg
@img:   jsr hd_load
        bcc @disp
        pha
        LDAL HDON               ; schon ein Bild an: einfach weiter zeigen
        bne @wp
        pla
        pha
        jsr hd_free
        pla
@msg:   pha
        lda #0
        STAL HDON
        pla
        CALL show_msg_nr
        CALL redraw_all
        rts
@wp:    pla
        bra @w
@disp:  LDAL HDON
        bne @w
        lda #1
        STAL HDON
        sep #$20                ; einschalten: VBANK, VMODE $03, SHR an
        LDAL HDBK
        sta $E50003
        lda #$03
        sta $E50002
        lda $E0C029
        ora #$C0
        sta $E0C029
        rep #$20
@w:     sep #$20
        sta $E0C010
@k:     rep #$20
        CALL bz_ok              ; 2.2.6: wartet auf Taste, keine Sanduhr
        sep #$20
        lda $E0C000             ; Pfeil rechts/Leertaste: naechstes Bild,
        bpl @k                  ; Pfeil links: voriges, sonst Ende
        sta $E0C010
        rep #$20
        and #$007F
        cmp #$15
        beq @nx
        cmp #' '
        beq @nx
        cmp #$08
        bne @x
        lda #$FFFF
        bra @go
@nx:    lda #1
@go:    jsr hd_next
        bcs @w
        jmp @img
@x:     LDAL HMON               ; 2.1.83: zurueck zur HDMI-Anzeige
        beq @off
        jsr hm_show
        lda #$FFFF
        STAL HMLM
        bra @fr
@off:   sep #$20                ; ausschalten
        lda #0
        sta $E50002
        rep #$20
@fr:    lda #0
        STAL HDON
        jsr hd_free
        CALL redraw_all
        rts

; 64-KB-Block am Bankanfang holen -> HDHN, HDBK. C=1 Fehler
hd_alloc:
        pha                     ; 64-KB-Block am Bankanfang
        pha
        pea $0001
        pea $0000
        lda USERID
        pha
        pea $C01C               ; fest, gesperrt, keine Bankgrenze, attrNoSpec, Seite
        pea $0000
        pea $0000
        TOOL $0902
        pla
        STAL HDHN
        pla
        STAL HDHN+2
        bcc *+5
        jmp @n
        LDAL HDHN               ; Zeiger -> Bank
        sta PSRC
        LDAL HDHN+2
        sta PSRC+2
        ldy #2
        lda [PSRC],y
        and #$00FF
        STAL HDBK
        lda [PSRC]
        beq *+5                 ; muss bei $xx0000 beginnen
        jmp @nf
        LDAL HDBK
        cmp #$E0                ; $E0-$FF zeigt HDMI nicht
        bcc *+5
        jmp @nf
        clc
        rts
@nf:    jsr hd_free
@n:     sec
        rts

; Bild srcpath in die Bank HDBK laden. C=1: A = Meldung (29/30)
hd_load:
        lda #2                  ; Datei oeffnen (Pfad srcpath, Hauptbank)
        STAL HDOP
        lda #srcpath
        STAL HDOP+4
        lda MYBANK
        and #$00FF
        STAL HDOP+6
        lda #$2010
        ldx #HDOP
        jsr x8_gsos
        bcc *+5
        jmp @e29
        LDAL HDOP+2
        STAL HDREF
        lda #0                  ; Kopf (54 Bytes) + Palette (1024)
        STAL HDMK
        STAL HDMK+2
        lda #HDH
        ldx #54+1024
        jsr hd_read
        bcc *+5
        jmp @e29c
        LDAL HDH                ; "BM", 8 Bit, unkomprimiert, 320 breit
        cmp #$4D42
        beq *+5
        jmp @shr
        LDAL HDH+28
        cmp #8
        beq *+5
        jmp @e30
        LDAL HDH+30
        ORAL HDH+32
        beq *+5
        jmp @e30
        LDAL HDH+18
        cmp #320
        beq *+5
        jmp @e30
        LDAL HDH+20
        beq *+5
        jmp @e30
        LDAL HDH+22             ; Hoehe (negativ: von oben nach unten)
        STAL HDHT
        LDAL HDH+24
        bpl @pos
        LDAL HDHT
        eor #$FFFF
        inc a
        STAL HDHT
        lda #1
        STAL HDTD
        bra @hc
@pos:   lda #0
        STAL HDTD
@hc:    LDAL HDHT
        cmp #200
        bcs *+5
        jmp @e30
        ldx #0                  ; Palette BGRx -> RGBx nach $FC00
@p:     LDALX HDH+54            ; B (lo), G (hi)
        STAL HDT3
        LDALX HDH+56            ; R (lo)
        STAL HDT2
        LDAL HDBK
        sta PDST+2
        txa
        clc
        adc #$FC00
        sta PDST
        sep #$20
        LDAL HDT2
        sta [PDST]
        LDAL HDT3+1
        ldy #1
        sta [PDST],y
        LDAL HDT3
        iny
        sta [PDST],y
        lda #0
        iny
        sta [PDST],y
        rep #$20
        inx
        inx
        inx
        inx
        cpx #1024
        bcc @p
        lda #0                  ; 200 Zeilen lesen
        STAL HDY
@ln:    LDAL HDY                ; Dateizeile: von unten (oder oben bei TD)
        STAL HDT
        LDAL HDTD
        bne @td
        LDAL HDHT
        dec a
        sec
        SBCL HDY
        STAL HDT
@td:    LDAL HDT                ; Marke = Pixelbeginn + Zeile * 320 (32 Bit)
        jsr hd_m320             ; -> HDT2 (lo), HDT3 (hi)
        LDAL HDT2
        clc
        ADCL HDH+10
        STAL HDMK
        LDAL HDT3
        ADCL HDH+12
        STAL HDMK+2
        LDAL HDY                ; Ziel: Bank:(Y*320)
        ldx #320
        CALL gmul
        sta PDST
        LDAL HDBK
        sta PDST+2
        jsr hd_rdrow
        bcs @e29c
        INCL HDY
        LDAL HDY
        cmp #200
        bcc @ln
        jsr hd_close
        clc
        rts
@e29c:  jsr hd_close
@e29:   lda #29
        sec
        rts
@shr:   LDAL HDREF              ; 2.1.83: IIgs-Bild (32 KB)?
        STAL HDMP+2
        lda #2
        STAL HDMP
        lda #$2019              ; GetEOF
        ldx #HDMP
        jsr x8_gsos
        bcs @e30
        LDAL HDMP+4
        cmp #$8000
        bne @e30
        LDAL HDMP+6
        bne @e30
        jsr hd_shr
        bcs @e29c
        jsr hd_close
        clc
        rts
@e30:   jsr hd_close
        lda #30
        sec
        rts

; Naechste (A=1) bzw. vorige (A=-1) .BMP im Ordner von srcpath -> srcpath
; (rundum). C=1: keine andere gefunden
hd_next:
        STAL HDDIR
        ldx srcpath             ; letzten Doppelpunkt suchen
@s:     dex
        bmi @no0
        beq @no0
        lda srcpath+2,x
        and #$00FF
        cmp #':'
        bne @s
        txa                     ; X = Laenge des Ordnerpfads
        STAL HDDL
        STAL HDDP
        ldx #0                  ; Ordnerpfad -> HDDP
@c1:    lda srcpath+2,x
        STALX HDDP+2
        inx
        inx
        cpx #250
        bcs @c1e
        txa
        CMPL HDDL
        bcc @c1
@c1e:   lda srcpath             ; aktueller Name -> HDCUR
        sec
        SBCL HDDL
        dec a
        cmp #33
        bcs @no0
        STAL HDCUR
        ldx #0
@c2:    txa                     ; Quelle: Ordnerlaenge + 1 + X
        clc
        ADCL HDDL
        inc a
        tay
        lda srcpath+2,y
        STALX HDCUR+2
        inx
        inx
        cpx #34
        bcc @c2
        lda #2                  ; Ordner oeffnen
        STAL HDOP
        lda #HDDP
        STAL HDOP+4
        jsr x8_bank
        STAL HDOP+6
        lda #$2010
        ldx #HDOP
        jsr x8_gsos
        bcc @op
@no0:   sec
        rts
@op:    LDAL HDOP+2
        STAL HDREF
        lda #0
        STAL HDSEEN
        STAL HDNB
        STAL HDNB+34
        STAL HDNB+68
        STAL HDNB+102
@ge:    lda #7                  ; GetDirEntry: naechster Eintrag (mit Typ)
        STAL HDGE
        LDAL HDREF
        STAL HDGE+2
        lda #0
        STAL HDGE+4
        lda #1
        STAL HDGE+6
        STAL HDGE+8
        lda #HDNM
        STAL HDGE+10
        jsr x8_bank
        STAL HDGE+12
        lda #68
        STAL HDNM
        lda #$201C
        ldx #HDGE
        jsr x8_gsos
        bcc *+5
        jmp @end
        LDAL HDNM+2             ; endet auf .BMP, hoechstens 32 Zeichen?
        cmp #33
        bcs @ge
        LDAL HDGE+16            ; 2.1.83: IIgs-Bild ($C1) auch
        cmp #$00C1
        beq @img
        LDAL HDNM+2
        tax
        cpx #5
        bcc @ge
        LDALX HDNM+4-4
        and #$DFFF
        cmp #$422E
        bne @ge
        LDALX HDNM+4-2
        and #$DFDF
        cmp #$504D
        bne @ge
@img:   jsr hd_eq               ; das aktuelle Bild?
        bne @oth
        lda #1
        STAL HDSEEN
        jmp @ge
@oth:   LDAL HDNB               ; erstes
        bne @o1
        lda #0
        jsr hd_cp
@o1:    lda #102                ; letztes
        jsr hd_cp
        LDAL HDSEEN
        bne @o2
        lda #34                 ; vor dem aktuellen
        jsr hd_cp
        jmp @ge
@o2:    LDAL HDNB+68            ; erstes nach dem aktuellen
        bne @ge0
        lda #68
        jsr hd_cp
@ge0:   jmp @ge
@end:   jsr hd_close
        LDAL HDDIR
        bmi @back
        lda #68                 ; vorwaerts: naechstes, sonst erstes
        STAL HDT
        LDAL HDNB+68
        bne @take
        lda #0
        bra @t0
@back:  lda #34                 ; rueckwaerts: voriges, sonst letztes
        STAL HDT
        LDAL HDNB+34
        bne @take
        lda #102
@t0:    STAL HDT
@take:  LDAL HDT
        tax
        LDALX HDNB
        bne @t1
        sec
        rts
@t1:    STAL HDT2               ; Namenslaenge
        LDAL HDDL               ; srcpath = Ordner + ':' + Name
        inc a
        clc
        ADCL HDT2
        sta srcpath
        LDAL HDDL
        tay
        sep #$20
        lda #':'
        sta srcpath+2,y
        rep #$20
        iny
        LDAL HDT2
        STAL HDT3
@t2:    sep #$20
        LDALX HDNB+2
        sta srcpath+2,y
        rep #$20
        inx
        iny
        LDAL HDT3
        dec a
        STAL HDT3
        bne @t2
        clc
        rts

; Z=1 wenn HDNM (Laenge +2, Text +4) gleich HDCUR (Laenge, Text +2)
hd_eq:  LDAL HDNM+2
        CMPL HDCUR
        bne @r
        tax
@l:     dex
        bmi @y
        sep #$20
        LDALX HDNM+4
        CMPLX HDCUR+2
        rep #$20
        beq @l
        rts
@y:     lda #0
@r:     rts
; HDNM nach HDNB+A kopieren (Laenge + 32 Zeichen)
hd_cp:  STAL HDT4
        ldx #0
@l:     LDALX HDNM+2
        pha
        txa
        clc
        ADCL HDT4
        tax
        pla
        STALX HDNB
        txa
        sec
        SBCL HDT4
        tax
        inx
        inx
        cpx #34
        bcc @l
        rts

; A * 320 = A * 256 + A * 64 -> HDT2 (untere 16 Bit), HDT3 (obere)
hd_m320:
        STAL HDT4
        xba                     ; A * 256
        and #$FF00
        STAL HDT2
        LDAL HDT4
        xba
        and #$00FF
        STAL HDT3
        LDAL HDT4               ; + A * 64
        asl
        asl
        asl
        asl
        asl
        asl
        clc
        ADCL HDT2
        STAL HDT2
        lda #0                  ; Uebertrag merken
        rol
        STAL HDT5
        LDAL HDT4
        xba
        lsr
        lsr
        and #$003F
        clc
        ADCL HDT3
        clc
        ADCL HDT5
        STAL HDT3
        rts
; eine Zeile (320 Bytes) ab HDMK lesen nach [PDST]
hd_rdrow:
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
        jsr x8_gsos
        bcs @r
        LDAL HDREF
        STAL HDRD+2
        lda PDST
        STAL HDRD+4
        lda PDST+2
        STAL HDRD+6
        lda #320
        STAL HDRD+8
        lda #0
        STAL HDRD+10
        lda #4
        STAL HDRD
        lda #$2012
        ldx #HDRD
        jmp x8_gsos
@r:     rts
; A = Ziel (diese Bank), X = Anzahl, ab HDMK lesen
hd_read:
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
        lda #$2012
        ldx #HDRD
        jmp x8_gsos
hd_close:
        LDAL HDREF
        beq @r
        STAL HDCL+2
        lda #1
        STAL HDCL
        lda #$2014
        ldx #HDCL
        jsr x8_gsos
        lda #0
        STAL HDREF
@r:     rts
hd_free:
        LDAL HDHN+2
        pha
        LDAL HDHN
        pha
        TOOL $1002
        rts

; Meldungen 28-30 (wc_msg)
xf_hd_msg:
        lda ERRMSG
        sec
        sbc #28
        asl
        tax
        LDALX hd_mt
        pha
        LDALX hd_mte
        tax
        pla
        pha
        lda #WY+34
        sta SY
        lda #WX+40
        sta SX
        jsr t8_clr
        pla
        jsr t8_sl
        lda ERRMSG              ; 2.1.83: Dateiname bzw. Laufwerk anhaengen
        cmp #31
        bne @n33
        ldx #2
@f:     txa
        CMPL HMFN
        bcs @d
        phx
        LDALX HMFN+2
        and #$00FF
        jsr t8_ch
        plx
        inx
        bra @f
@n33:   cmp #33
        bne @d
        LDAL AUTOPREF+4
        and #$00FF
        STAL HMT
        ldx #0
@g:     txa
        CMPL HMT
        bcs @d
        phx
        LDALX AUTOPREF+5
        and #$00FF
        jsr t8_ch
        plx
        inx
        bra @g
@d:     lda #BLACK
        CALL setcolor
        jsr t8_draw
        rtl
hd_mt:  .word hd_m28, hd_m29, hd_m30, hd_m31, hd_m32, hd_m33, hd_m34
hd_mte: .word hd_m28_en, hd_m29_en, hd_m30_en, hd_m31_en, hd_m32_en, hd_m33_en, hd_m34_en
HDOP:   .res 8
HDRD:   .res 16
HDMP:   .res 10
HDCL:   .res 4
HDMK:   .res 4
HDREF:  .res 2
HDHN:   .res 4
HDBK:   .res 2
HDHT:   .res 2
HDTD:   .res 2
HDY:    .res 2
HDT:    .res 2
HDT2:   .res 2
HDT3:   .res 2
HDT4:   .res 2
HDT5:   .res 2
HDH:    .res 54+1024
HDON:   .res 2
HDDIR:  .res 2
HDDL:   .res 2
HDSEEN: .res 2
HDGE:   .res 24
HDDP:   .res 260
HDCUR:  .res 36
HDNM:   .res 70
HDNB:   .res 136
