; ================================================================
; GS/OS95 2.1.81: Laufwerk als Abbild sichern (Fensterart 53, Bank X8)
; Start > Programme > Zubehoer > Laufwerk sichern.
; Quelle: ein Blockgeraet mit Datentraeger (Pfeile). Ziel (Pfeil rechts):
;   0 = Datei *:ABBILDER:NAME.PO auf dem Startlaufwerk (ProDOS-Reihenfolge,
;       wie .po-Dateien am Mac/in Emulatoren), freie Bloecke als Luecken
;   1.. = ein SD-Abbild der AppleSqueezer, mindestens so gross
; Return schreibt das Abbild, Z spielt es zurueck (nach Rueckfrage J, nie
; auf das Startlaufwerk; danach Neustart empfohlen: GS/OS haelt Bloecke im
; Zwischenspeicher). Bei ProDOS werden nur belegte Bloecke kopiert.
; ================================================================
IMKIND  = 53
IM_W    = 308
IM_H    = 178
IM_MAX  = 10                    ; Quellen hoechstens
IM_NL   = 16                    ; Bytes je Name (Laenge + 15)

xf_im_open:
        jsr im_scan
        lda #0
        STAL IMSEL
        STAL IMTGT
        STAL IMST
        lda #IMKIND
        ldx #IM_W
        ldy #IM_H
        JSLF xf_x6open
        CALL redraw_win
        rtl

; ---------- Weiterleitung der Fensterarten ab 53 (fs.inc) ----------
xf_x8w_draw:
        lda WIN                 ; 2.1.84: ab 55 Bank X5 (g9.inc)
        cmp #55
        bcc @a
        JSLF xf_g9_draw
        rtl
@a:     jsr x8w_k
        bne @t
        jmp im_draw
@t:     JSLF qm_drawr
        rtl
xf_x8w_click:
        lda WIN
        cmp #55
        bcc @r
        JSLF xf_g9_click
@r:     rtl
xf_x8w_key:
        lda WIN
        cmp #55
        bcc @a
        JSLF xf_g9_key
        rtl
@a:     jsr x8w_k
        bne @t
        jmp im_key
@t:     JSLF qm_keyr
        rtl
xf_x8w_title:
        lda WIN
        cmp #55
        bcc @a
        JSLF xf_g9_title
        rtl
@a:     jsr t8_clr
        jsr x8w_k
        bne @t
        lda #im_ttl
        ldx #im_ttl_en
        bra @s
@t:     lda #qm_ttl
        ldx #qm_ttl_en
@s:     jsr t8_sl
        jsr t8_draw
        rtl
x8w_k:  lda WIN                 ; Z=1 Fensterart 53
        cmp #IMKIND
        rts

; ---------- Geraete einlesen ----------
im_scan:
        lda #0
        STAL IMN
        STAL IMSN
        lda #1
        STAL BKI
@l:     LDAL BKI
        jsr bk_dinfo
        bcc *+5
        jmp @e
        LDAL BKDI+8             ; Blockgeraet
        and #$0080
        beq @nx
        LDAL BKDI+20            ; ohne 5,25 Zoll
        beq @nx
        lda #2                  ; Volume: Name des Datentraegers
        STAL IMVP
        lda #BKNB+2
        STAL IMVP+2
        lda #IMVB
        STAL IMVP+6
        jsr x8_bank
        STAL IMVP+4
        STAL IMVP+8
        lda #40
        STAL IMVB
        lda #$2008
        ldx #IMVP
        jsr x8_gsos
        bcs @sd                 ; kein Datentraeger: nur als Ziel (SD)
        LDAL IMN
        cmp #IM_MAX
        bcs @sd
        jsr im_add
@sd:    jsr bk_issd             ; SD-Abbild: auch Ziel
        bcc @nx
        LDAL IMSN
        cmp #8
        bcs @nx
        asl
        tax
        LDAL BKI
        STALX IMSD
        LDAL BKDI+10
        STALX IMSB
        LDAL BKDI+12
        STALX IMSB2
        INCL IMSN
@nx:    INCL BKI
        LDAL BKI
        cmp #64
        bcs @e
        jmp @l
@e:     rts
; Quelle aufnehmen: Geraet BKI, Bloecke BKDI+10, Name IMVB
im_add: LDAL IMN
        asl
        tax
        LDAL BKI
        STALX IMDV
        LDAL BKDI+10
        STALX IMBL
        LDAL BKDI+12
        STALX IMBL2
        LDAL IMN                ; Name ohne ':' (hoechstens 15)
        asl
        asl
        asl
        asl
        STAL IMT
        LDAL IMVB+2
        STAL IMT2
        ldy #0
        lda #0
        STAL IMT3               ; Zaehler geschriebener Zeichen
@c:     tya
        CMPL IMT2
        bcs @d
        tyx
        LDALX IMVB+4
        and #$00FF
        cmp #':'
        beq @n
        pha
        LDAL IMT3
        cmp #15
        pla
        bcs @d
        pha
        LDAL IMT
        clc
        ADCL IMT3
        inc a
        tax
        pla
        sep #$20
        STALX IMNM
        rep #$20
        INCL IMT3
@n:     iny
        bra @c
@d:     LDAL IMT
        tax
        LDAL IMT3
        sep #$20
        STALX IMNM
        rep #$20
        INCL IMN
        rts

; ---------- Zeichnen ----------
im_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #IM_W-4
        sta RW
        lda #IM_H-16
        sta RH
        lda #WHITE
        jsr x8_fill
        jsr t8_clr
        lda #im_tsrc
        ldx #im_tsrc_en
        jsr t8_sl
        lda #WY+17
        jsr im_line
        lda #0
        STAL IMI
@l:     LDAL IMI
        CMPL IMN
        bcs @tg
        jsr t8_clr
        LDAL IMI
        CMPL IMSEL
        bne @a
        lda #'>'
        bra @b
@a:     lda #' '
@b:     jsr t8_ch
        lda #' '
        jsr t8_ch
        LDAL IMI
        jsr im_name
        lda #' '
        jsr t8_ch
        lda #'('
        jsr t8_ch
        LDAL IMI
        asl
        tax
        LDALX IMBL
        STAL IMT
        LDALX IMBL2
        jsr im_mb
        lda #')'
        jsr t8_ch
        LDAL IMI
        ldx #10
        CALL gmul
        clc
        adc #WY+28
        jsr im_line
        INCL IMI
        bra @l
@tg:    jsr t8_clr              ; Ziel
        lda #im_ttg
        ldx #im_ttg_en
        jsr t8_sl
        LDAL IMTGT
        bne @sd
        lda #im_tfile
        ldx #im_tfile_en
        jsr t8_sl
        LDAL IMSEL
        jsr im_name
        lda #im_tpo
        jsr t8_s
        bra @tl
@sd:    lda #im_tsd
        ldx #im_tsd_en
        jsr t8_sl
        LDAL IMTGT
        dec a
        asl
        tax
        LDALX IMSD
        jsr t8_num
        lda #' '
        jsr t8_ch
        lda #'('
        jsr t8_ch
        LDAL IMTGT
        dec a
        asl
        tax
        LDALX IMSB
        STAL IMT
        LDALX IMSB2
        jsr im_mb
        lda #')'
        jsr t8_ch
@tl:    lda #WY+IM_H-48
        jsr im_line
        jsr t8_clr              ; 2.1.83: automatische Sicherung
        LDAL AUTOPREF
        and #$00FF
        bne @au
        lda #im_taof
        ldx #im_taof_en
        jsr t8_sl
        bra @al
@au:    lda #im_taon
        ldx #im_taon_en
        jsr t8_sl
        LDAL AUTOPREF+4
        and #$00FF
        STAL IMT
        ldx #0
@an:    txa
        CMPL IMT
        bcs @al
        phx
        LDALX AUTOPREF+5
        jsr t8_ch
        plx
        inx
        bra @an
@al:    lda #WY+IM_H-24
        jsr im_line
        jsr t8_clr              ; Zustand
        LDAL IMST
        asl
        tax
        LDALX im_stt
        pha
        LDALX im_stte
        tax
        pla
        jsr t8_sl
        lda #WY+IM_H-36
        jsr im_line
        jsr t8_clr              ; Fusszeile
        lda #im_tfoot
        ldx #im_tfoot_en
        jsr t8_sl
        lda #WY+IM_H-12
        sta SY
        lda #WX+6
        sta SX
        lda #DKGRAY
        CALL setcolor
        jsr t8_draw
        rtl
im_line:
        sta SY
        lda #WX+6
        sta SX
        lda #BLACK
        CALL setcolor
        jmp t8_draw
; Name der Quelle A an T8
im_name:
        asl
        asl
        asl
        asl
        STAL IMT
        tax
        LDALX IMNM
        and #$00FF
        STAL IMT2
        ldy #0
@c:     tya
        CMPL IMT2
        bcs @r
        LDAL IMT
        STAL IMT3
        tya
        clc
        ADCL IMT3
        inc a
        tax
        LDALX IMNM
        jsr t8_ch
        iny
        bra @c
@r:     rts
; Groesse (Bloecke IMT, A = oberes Wort) als "nn MB" bzw. "nnn KB"
im_mb:  STAL IMT2
        bne @m
        LDAL IMT
        cmp #2048
        bcs @m
        lsr                     ; KB
        jsr t8_num
        lda #im_tkb
        jmp t8_s
@m:     LDAL IMT                ; MB = Bloecke / 2048
        xba
        lsr
        lsr
        lsr
        and #$001F
        STAL IMT3
        LDAL IMT2
        asl
        asl
        asl
        asl
        asl
        ORAL IMT3
        jsr t8_num
        lda #im_tmb
        jmp t8_s

; ---------- Tasten ----------
im_key: lda EVREC+2
        and #$007F
        cmp #$1B
        bne @1
        CALL close_win
        CALL redraw_all
        rtl
@1:     cmp #$0A
        bne @2
        LDAL IMSEL
        inc a
        CMPL IMN
        bcc *+5
        jmp @rd
        STAL IMSEL
        bra @c0
@2:     cmp #$0B
        bne @3
        LDAL IMSEL
        bne *+5
        jmp @rd
        dec a
        STAL IMSEL
@c0:    lda #0
        STAL IMST
        STAL IMCF
        bra @rd
@3:     cmp #$15                ; Pfeil rechts: naechstes Ziel (Tab ist das Startmenue)
        bne @4
        LDAL IMTGT
        inc a
        CMPL IMSN
        beq @t
        bcc @t
        lda #0
@t:     STAL IMTGT
        lda #0
        STAL IMCF
        STAL IMST
        bra @rd
@4:     cmp #$0D
        bne @5
        jsr im_save
        bra @rd
@5:     cmp #'z'
        beq @z
        cmp #'Z'
        bne @6
@z:     lda #1                  ; erst nachfragen
        STAL IMCF
        lda #6
        STAL IMST
        bra @rd
@6:     ora #$20                ; 2.1.83: A = woechentlich automatisch
        cmp #'a'
        bne @6b
        jsr im_atog
        bra @rd
@6b:    cmp #'j'                ; J (deutsch) oder Y (englisch)
        beq @j
        cmp #'y'
        bne @rd
@j:     LDAL IMCF
        beq @rd
        lda #0
        STAL IMCF
        jsr im_load
@rd:    CALL redraw_win
        rtl

; ---------- 2.1.83: woechentliche Sicherung ----------
AUTOPREF = NPREF+1980           ; +0 an, +1 Ziel (0 Datei, 1 SD), +2 letzter Tag,
                                ; +4 Name (Laenge + 15), +20 SD-Geraet
; heutiger Tag als Zahl -> A
im_today:
        pha
        pha
        pha
        pha
        TOOL $0D03
        pla
        pla
        STAL IMT2               ; Jahr/Stunde
        pla
        STAL IMT3               ; Monat/Tag
        pla
        LDAL IMT2               ; (Jahr - 100) * 372 + Monat * 31 + Tag
        xba
        and #$00FF
        sec
        sbc #100
        bcs *+5
        lda #0
        ldx #372
        CALL gmul
        STAL IMT
        LDAL IMT3
        xba
        and #$00FF
        ldx #31
        CALL gmul
        clc
        ADCL IMT
        STAL IMT
        LDAL IMT3
        and #$00FF
        clc
        ADCL IMT
        rts
; A: fuer die gewaehlte Quelle und das Ziel ein- bzw. ausschalten
im_atog:
        LDAL IMN
        bne *+3
        rts
        LDAL AUTOPREF
        and #$00FF
        beq @on
        jsr im_aname            ; gleiche Quelle: aus
        bcc @on
        sep #$20
        lda #0
        STAL AUTOPREF
        rep #$20
        bra @sv
@on:    LDAL IMSEL              ; Name der Quelle merken
        asl
        asl
        asl
        asl
        tax
        ldy #0
@c:     LDALX IMNM
        phx
        tyx
        STALX AUTOPREF+4
        plx
        inx
        inx
        iny
        iny
        cpy #16
        bcc @c
        LDAL IMTGT
        beq @f
        dec a
        asl
        tax
        LDALX IMSD
        STAL AUTOPREF+20
        lda #$0101
        bra @k
@f:     lda #$0001
@k:     STAL AUTOPREF
        jsr im_today
        STAL AUTOPREF+2
@sv:    CALL save_prefs
        rts
; C=1 wenn der Name der Quelle IMSEL der gemerkte ist
im_aname:
        LDAL IMSEL
        asl
        asl
        asl
        asl
        STAL IMT
        ldy #0
@c:     tya
        clc
        ADCL IMT
        tax
        LDALX IMNM
        and #$00FF
        STAL IMT2
        tyx
        LDALX AUTOPREF+4
        and #$00FF
        CMPL IMT2
        bne @n
        iny
        LDAL AUTOPREF+4         ; nur Laenge + Zeichen vergleichen
        and #$00FF
        STAL IMT2
        tya
        dec a
        CMPL IMT2
        bcc @c
        sec
        rts
@n:     clc
        rts
; beim Start: faellig? Dann sichern und melden
xf_im_auto:
        LDAL AUTOPREF
        and #$00FF
        bne *+5
        jmp @r
        jsr im_today
        sec
        SBCL AUTOPREF+2
        cmp #7
        bcs *+5
        jmp @r
        jsr im_scan
        lda #0
        STAL IMSEL
@s:     LDAL IMSEL
        CMPL IMN
        bcs @r
        jsr im_aname
        bcs @fs
        INCL IMSEL
        bra @s
@fs:    lda #0
        STAL IMTGT
        LDAL AUTOPREF+1
        and #$00FF
        beq @go
@t:     LDAL IMTGT              ; SD-Geraet suchen
        CMPL IMSN
        bcs @r
        asl
        tax
        LDALX IMSD
        CMPL AUTOPREF+20
        beq @tf
        INCL IMTGT
        bra @t
@tf:    INCL IMTGT
@go:    jsr im_save
        LDAL IMST
        cmp #2
        bne @bad
        jsr im_today
        STAL AUTOPREF+2
        CALL save_prefs
        lda #33
        bra @m
@bad:   lda #34
@m:     CALL show_msg_nr
        CALL redraw_all
@r:     rtl

; Quelle IMSEL: BKRD (Geraet), BKRB (Bloecke)
im_src: LDAL IMSEL
        asl
        tax
        LDALX IMDV
        STAL BKRD
        LDALX IMBL
        STAL BKRB
        LDALX IMBL2
        STAL BKRB+2
        rts
; C=1 wenn Geraet BKRD das Startlaufwerk ist (Name gleich *:)
im_isboot:
        lda #1                  ; GetBootVol -> Name, GetDevNumber -> Geraet
        STAL IMGD
        lda #IMBV
        STAL IMGD+2
        jsr x8_bank
        STAL IMGD+4
        lda #36
        STAL IMBV
        lda #$2028
        ldx #IMGD
        jsr x8_gsos
        bcs @n
        lda #2
        STAL IMGD
        lda #IMBV+2
        STAL IMGD+2
        lda #$2020
        ldx #IMGD
        jsr x8_gsos
        bcs @n
        LDAL IMGD+6
        CMPL BKRD
        bne @n
        sec
        rts
@n:     clc
        rts

; ---------- Abbild schreiben ----------
im_save:
        LDAL IMN
        bne *+3
        rts
        jsr im_src
        LDAL BKRD               ; Belegung der Quelle
        ldx #2
        jsr bk_rd1
        bcc *+5
        jmp @e
        jsr bk_head
        LDAL IMTGT
        beq @file
        dec a                   ; SD-Abbild: Groesse pruefen, nicht die Quelle
        asl
        tax
        LDALX IMSD
        STAL BKTO
        CMPL BKRD
        beq @e
        LDALX IMSB2
        CMPL BKRB+2
        bcc @sm
        bne @sok
        LDALX IMSB
        CMPL BKRB
        bcc @sm
@sok:   jsr bk_hnew
        bcs @e
        LDAL BKRD
        STAL BKFR
        lda #1
        ldx #0
        JSLF xf_prog_begin
        jsr bk_copy
        bra @fin
@sm:    lda #3                  ; Ziel zu klein
        STAL IMST
        rts
@file:  jsr im_isboot           ; Datei auf dem Startlaufwerk: nicht die Quelle
        bcc *+5
        jmp @self
        jsr im_fopen
        bcs @e
        jsr bk_hnew
        bcs @fe
        lda #1
        ldx #0
        JSLF xf_prog_begin
        jsr im_tofile
@fin:   php
        jsr bk_hfree
        JSLF xf_prog_end
        jsr im_fclose
        plp
        bcs @e
        lda #2                  ; geschrieben
        STAL IMST
        rts
@fe:    jsr im_fclose
@e:     lda #4                  ; Fehler
        STAL IMST
        rts
@self:  lda #5
        STAL IMST
        rts

; Ordner *:ABBILDER anlegen, Datei NAME.PO neu anlegen und oeffnen
im_fopen:
        lda #0
        STAL IMREF
        lda #im_dir             ; Create Ordner (gibt es ihn: egal)
        STAL IMCR+2
        jsr x8_bank
        STAL IMCR+4
        lda #$C3
        STAL IMCR+6
        lda #$0F
        STAL IMCR+8
        lda #0
        STAL IMCR+10
        STAL IMCR+12
        lda #$000D
        STAL IMCR+14
        lda #5
        STAL IMCR
        lda #$2001
        ldx #IMCR
        jsr x8_gsos
        ldx #0                  ; Pfad *:ABBILDER:NAME.PO
@c:     LDALX im_dir
        STALX IMPATH
        inx
        inx
        cpx #14
        bcc @c
        LDAL IMSEL
        asl
        asl
        asl
        asl
        STAL IMT
        tax
        LDALX IMNM
        and #$00FF
        STAL IMT2
        lda #':'
        jsr im_pch
        ldy #0
@n:     tya
        CMPL IMT2
        bcs @x
        LDAL IMT
        STAL IMT3
        tya
        clc
        ADCL IMT3
        inc a
        tax
        LDALX IMNM
        jsr im_pch
        iny
        bra @n
@x:     lda #'.'
        jsr im_pch
        lda #'P'
        jsr im_pch
        lda #'O'
        jsr im_pch
        lda #1                  ; alte Datei loeschen
        STAL IMDS
        lda #IMPATH
        STAL IMDS+2
        jsr x8_bank
        STAL IMDS+4
        lda #$2002
        ldx #IMDS
        jsr x8_gsos
        lda #IMPATH             ; Create Datei Typ $E0/$0005
        STAL IMCR+2
        lda #$E0
        STAL IMCR+8
        lda #5
        STAL IMCR+10
        lda #1
        STAL IMCR+14
        lda #$2001
        ldx #IMCR
        jsr x8_gsos
        bcs @r
        lda #3                  ; Open (Schreiben)
        STAL IMOP
        lda #IMPATH
        STAL IMOP+4
        jsr x8_bank
        STAL IMOP+6
        lda #3
        STAL IMOP+8
        lda #$2010
        ldx #IMOP
        jsr x8_gsos
        bcs @r
        LDAL IMOP+2
        STAL IMREF
@r:     rts
im_pch: phx
        pha
        LDAL IMPATH
        tax
        pla
        sep #$20
        STALX IMPATH+2
        rep #$20
        INCL IMPATH
        plx
        rts
im_fclose:
        LDAL IMREF
        beq @r
        STAL IMCL+2
        lda #1
        STAL IMCL
        lda #$2014
        ldx #IMCL
        jsr x8_gsos
        lda #0
        STAL IMREF
@r:     rts
im_dir: .word 10
        .byte "*:ABBILDER"

; Quelle BKRD (BKRB Bloecke) in die Datei IMREF: belegte Laeufe per
; SetMark + Write, am Ende EOF = Bloecke * 512. C=1 Fehler
im_tofile:
        lda #$FFFF
        STAL BKBMC
        LDAL BKRD
        STAL BKFR
        lda #0
        STAL BKA
        STAL BKA+2
@l:     LDAL BKA+2
        CMPL BKRB+2
        bcc @go
        bne @end
        LDAL BKA
        CMPL BKRB
        bcc @go
@end:   jsr im_seof
        clc
        rts
@go:    jsr bk_free
        bcc @u
        INCL BKA
        bne @l
        INCL BKA+2
        bra @l
@u:     lda #BKCH               ; Lauf: bis zu 64 Bloecke (freie mitnehmen:
        STAL BKM                ;  einfacher, Datei bleibt gleich)
        LDAL BKRB               ; nicht ueber das Ende
        sec
        SBCL BKA
        STAL BKT4
        LDAL BKRB+2
        SBCL BKA+2
        bne @full
        LDAL BKT4
        cmp #BKCH
        bcs @full
        STAL BKM
@full:  LDAL BKRD               ; lesen
        STAL BKIO+2
        LDAL BKM
        STAL BKN
        jsr im_rdrun
        bcs @r
        jsr im_mark             ; Dateimarke = BKA * 512
        bcs @r
        LDAL IMREF              ; schreiben
        STAL IMWR+2
        LDAL BKP
        STAL IMWR+4
        LDAL BKP+2
        STAL IMWR+6
        LDAL BKM
        xba
        asl
        STAL IMWR+8
        lda #0
        rol
        STAL IMWR+10
        lda #4
        STAL IMWR
        lda #$2013
        ldx #IMWR
        jsr x8_gsos
        bcs @r
        lda $E0C000             ; Esc
        bpl @ne
        and #$007F
        cmp #$1B
        bne @ne
        sta $E0C010
        sec
        rts
@ne:    LDAL BKA
        clc
        ADCL BKM
        STAL BKA
        LDAL BKA+2
        adc #0
        STAL BKA+2
        jmp @l
@r:     rts
; BKN Bloecke ab BKA von Geraet BKIO+2 in den Puffer
im_rdrun:
        LDAL BKP
        STAL BKIO+4
        LDAL BKP+2
        STAL BKIO+6
        LDAL BKN
        xba
        asl
        STAL BKIO+8
        lda #0
        rol
        STAL BKIO+10
        LDAL BKA
        STAL BKIO+12
        LDAL BKA+2
        STAL BKIO+14
        lda #512
        STAL BKIO+16
        lda #6
        STAL BKIO
        lda #$202F
        ldx #BKIO
        jmp x8_gsos
; SetMark auf BKA * 512
im_mark:
        jsr im_markv
        lda #$2016
        ldx #IMMK
        jmp x8_gsos
im_markv:
        LDAL IMREF
        STAL IMMK+2
        lda #0
        STAL IMMK+4
        LDAL BKA                ; * 512 = << 9
        xba
        and #$FF00
        asl
        STAL IMMK+6
        LDAL BKA
        xba
        and #$00FF
        rol
        STAL IMT
        LDAL BKA+2
        xba
        asl
        ORAL IMT
        STAL IMMK+8
        lda #3
        STAL IMMK
        rts
; EOF = BKRB * 512
im_seof:
        LDAL BKRB
        STAL BKA
        LDAL BKRB+2
        STAL BKA+2
        jsr im_markv            ; BKRB*512 in IMMK+6/+8
        lda #$2018              ; SetEOF
        ldx #IMMK
        jmp x8_gsos

; ---------- Abbild zurueckspielen (alle Bloecke) ----------
im_load:
        LDAL IMN
        bne *+3
        rts
        jsr im_src
        jsr im_isboot           ; nie auf das Startlaufwerk
        bcc *+5
        jmp @self
        jsr bk_hnew
        bcc *+5
        jmp @e
        lda #1
        ldx #0
        JSLF xf_prog_begin
        lda #0
        STAL BKBMP              ; alle Bloecke
        LDAL IMTGT
        beq @file
        dec a
        asl
        tax
        LDALX IMSD
        STAL BKFR
        LDAL BKRD
        STAL BKTO
        jsr bk_copy
        bra @fin
@file:  jsr im_fopenr
        bcs @fin
        jsr im_fromfile
@fin:   php
        jsr bk_hfree
        JSLF xf_prog_end
        jsr im_fclose
        plp
        bcs @e
        lda #7                  ; zurueckgespielt: neu starten
        STAL IMST
        rts
@e:     lda #4
        STAL IMST
        rts
@self:  lda #5
        STAL IMST
        rts
; Datei *:ABBILDER:NAME.PO zum Lesen oeffnen (Pfad wie beim Schreiben)
im_fopenr:
        jsr im_fopenp
        lda #2
        STAL IMOP
        lda #IMPATH
        STAL IMOP+4
        jsr x8_bank
        STAL IMOP+6
        lda #$2010
        ldx #IMOP
        jsr x8_gsos
        bcs @r
        LDAL IMOP+2
        STAL IMREF
@r:     rts
; nur den Pfad bilden (Teil von im_fopen ohne Anlegen)
im_fopenp:
        ldx #0
@c:     LDALX im_dir
        STALX IMPATH
        inx
        inx
        cpx #14
        bcc @c
        LDAL IMSEL
        asl
        asl
        asl
        asl
        STAL IMT
        tax
        LDALX IMNM
        and #$00FF
        STAL IMT2
        lda #':'
        jsr im_pch
        ldy #0
@n:     tya
        CMPL IMT2
        bcs @x
        LDAL IMT
        STAL IMT3
        tya
        clc
        ADCL IMT3
        inc a
        tax
        LDALX IMNM
        jsr im_pch
        iny
        bra @n
@x:     lda #'.'
        jsr im_pch
        lda #'P'
        jsr im_pch
        lda #'O'
        jmp im_pch
; Datei -> Geraet BKRD, 64 Bloecke je Runde bis Dateiende/BKRB
im_fromfile:
        lda #0
        STAL BKA
        STAL BKA+2
@l:     LDAL IMREF              ; Read 32 KB
        STAL IMWR+2
        LDAL BKP
        STAL IMWR+4
        LDAL BKP+2
        STAL IMWR+6
        lda #BKCH*512
        STAL IMWR+8
        lda #0
        STAL IMWR+10
        lda #4
        STAL IMWR
        lda #$2012
        ldx #IMWR
        jsr x8_gsos
        bcc @w
        cmp #$004C              ; Dateiende
        bne *+5
        jmp @ok
        sec
        rts
@w:     LDAL IMWR+12            ; gelesene Bytes / 512
        xba
        lsr
        and #$007F
        beq @ok
        STAL BKN
        LDAL BKRD
        STAL BKIO+2
        LDAL BKP
        STAL BKIO+4
        LDAL BKP+2
        STAL BKIO+6
        LDAL BKN
        xba
        asl
        STAL BKIO+8
        lda #0
        rol
        STAL BKIO+10
        LDAL BKA
        STAL BKIO+12
        LDAL BKA+2
        STAL BKIO+14
        lda #512
        STAL BKIO+16
        lda #6
        STAL BKIO
        lda #$2030
        ldx #BKIO
        jsr x8_gsos
        bcs @r
        LDAL BKA
        clc
        ADCL BKN
        STAL BKA
        LDAL BKA+2
        adc #0
        STAL BKA+2
        LDAL BKN
        cmp #BKCH
        bcc *+5
        jmp @l
@ok:    clc
@r:     rts

im_stt:  .word im_s0, im_s1, im_s2, im_s3, im_s4, im_s5, im_s6, im_s7
im_stte: .word im_s0_en, im_s1_en, im_s2_en, im_s3_en, im_s4_en, im_s5_en, im_s6_en, im_s7_en
IMN:    .res 2
IMSN:   .res 2
IMSEL:  .res 2
IMTGT:  .res 2
IMST:   .res 2
IMCF:   .res 2
IMI:    .res 2
IMT:    .res 2
IMT2:   .res 2
IMT3:   .res 2
IMREF:  .res 2
IMDV:   .res 2*IM_MAX
IMBL:   .res 2*IM_MAX
IMBL2:  .res 2*IM_MAX
IMNM:   .res IM_NL*IM_MAX
IMSD:   .res 16
IMSB:   .res 16
IMSB2:  .res 16
IMVP:   .res 10
IMVB:   .res 44
IMGD:   .res 8
IMBV:   .res 40
IMCR:   .res 16
IMDS:   .res 6
IMOP:   .res 10
IMCL:   .res 4
IMWR:   .res 16
IMMK:   .res 10
IMPATH: .res 36
