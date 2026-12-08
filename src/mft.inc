; ================================================================
; GS/OS95 2.2.2: Dateien im GS Messenger senden (Bank X10)
; Nur zwischen GS-Messenger-Teilnehmern, als CTCP im PRIVMSG:
;   GSFILE O <Bytes> <Typ hex> <Aux hex> <Name>   Angebot
;   GSFILE A / GSFILE D / GSFILE C                annehmen/ablehnen/Abbruch
;   GSFILE B <Base64, 192 Bytes>                  Daten (eine Zeile je Sekunde)
;   GSFILE E <Pruefsumme hex>                     Ende
; Empfangene Dateien kommen nach *:EMPFANGEN. Es laeuft hoechstens eine
; Uebertragung zugleich.
; GFST: 0 frei, 1 Datei waehlen, 2 Angebot gesendet, 3 senden,
;       4 Angebot erhalten (Frage), 5 empfangen
; ================================================================
GF_LMAX = 128                   ; Eintraege der Dateiliste
GF_ES   = 24                    ; Eintrag: Name (16), Typ, Aux, Laenge (4)
GF_BLK  = 192                   ; Bytes je Datenzeile
GF_VIS  = MC_HL-1               ; sichtbare Zeilen der Liste

; ---------- Hilfen ----------
gf_bank: phk
        phk
        pla
        and #$00FF
        rts
; C=1 wenn die Uebertragung zu Gespraech MSCV gehoert und A = GFST
gf_mine:
        LDAL GFST
        beq @n
        LDAL GFCV
        CMPL MSCV
        bne @n
        LDAL GFST
        sec
        rts
@n:     clc
        rts
; Zeile (Art 3, blau) an Gespraech GFCV: Text X (de) / Y (en), dann Dateiname
gf_line:
        LDAL GFCV
        STAL MSCV
        lda LANG
        beq *+3
        tyx
        phx
        lda #3
        STAL MSHK
        lda #0
        STAL MSHN
        plx
        jsr ms_hs
        jsr gf_hnm
        jsr ms_hput
        lda #1
        STAL MSDIRTY
        rts
gf_hnm: lda #0
        STAL GFI
@l:     LDAL GFI
        CMPL GFNM
        bcs @r
        tax
        LDALX GFNM+2
        and #$00FF
        jsr ms_hc
        INCL GFI
        bra @l
@r:     rts
; PRIVMSG <Kontakt GFCI> :\1GSFILE  in MSO beginnen
gf_obeg:
        lda #0
        STAL MSOL
        ldx #ms_s_priv
        jsr ms_ok
        LDAL GFCI
        jsr ms_onm
        ldx #gf_s_hd
        jmp ms_ok
; \1 CR LF anhaengen und senden
gf_oend:
        lda #1
        jsr ms_oc
        jsr ms_crlf
        jmp ms_send
; kurzer Befehl A ('A', 'D', 'C') senden
gf_scmd:
        pha
        jsr gf_obeg
        pla
        jsr ms_oc
        jmp gf_oend
; Zahl A (16 Bit) hexadezimal, 4 Stellen, an MSO
gf_ohex:
        STAL GFT2
        ldx #4
@l:     phx
        LDAL GFT2
        xba
        lsr
        lsr
        lsr
        lsr
        and #$000F
        tax
        LDALX gf_hexd
        jsr ms_oc
        LDAL GFT2
        asl
        asl
        asl
        asl
        STAL GFT2
        plx
        dex
        bne @l
        rts
gf_hexd: .byte "0123456789ABCDEF"
; Zahl GFT3/GFT4 (32 Bit) dezimal an MSO
gf_odec:
        lda #0
        STAL GFI
@d:     jsr gf_div10            ; Rest in A
        clc
        adc #'0'
        pha
        INCL GFI
        LDAL GFT3
        ORAL GFT4
        bne @d
@o:     pla
        jsr ms_oc
        DECL GFI
        bne @o
        rts
; GFT3/GFT4 durch 10, Rest -> A
gf_div10:
        lda #0
        STAL GFT2
        ldx #32
@l:     LDAL GFT3
        asl
        STAL GFT3
        LDAL GFT4
        rol
        STAL GFT4
        LDAL GFT2
        rol
        STAL GFT2
        cmp #10
        bcc @n
        sbc #10
        STAL GFT2
        INCL GFT3
@n:     dex
        bne @l
        LDAL GFT2
        rts

; ---------- Knopf "Datei..." ----------
gf_button:
        LDAL GFST               ; schon etwas im Gange: nichts
        beq *+3
        rts
        jsr ms_ck
        bcc *+3
        rts
        STAL GFCI
        asl
        tax
        LDALX MSCF              ; nur an GS-Messenger-Teilnehmer
        and #MSF_GS
        bne @g
        ldx #gf_t_nogs
        ldy #gf_t_nogs_en
        LDAL MSCV
        STAL GFCV
        lda #0
        STAL GFNM
        jmp gf_line
@g:     LDAL MSCV
        STAL GFCV
        lda #1
        STAL GFST
        LDAL GFP                ; Ordner wie zuletzt, sonst "*"
        bne @o
        lda #1
        STAL GFP
        lda #'*'
        STAL GFP+2
@o:     jsr gf_read
        CALL redraw_win
        rts

; ---------- Ordner GFP lesen ----------
gf_read:
        lda #0
        STAL GFLN
        STAL GFSEL
        STAL GFTOP
        jsr gf_bank
        STAL GFPO+6
        lda #GFP
        STAL GFPO+4
        lda #3
        STAL GFPO
        lda #1
        STAL GFPO+8
        lda #$2010              ; Open
        ldx #GFPO
        jsr yA_gsos
        bcc *+3
        rts
        LDAL GFPO+2
        STAL GFPD+2
        jsr gf_bank
        STAL GFPD+12
        lda #GFRB
        STAL GFPD+10
        lda #20
        STAL GFRB
        lda #14
        STAL GFPD
        lda #0
        STAL GFPD+4
        STAL GFPD+6             ; Basis 0: Abstand = Nummer
        lda #1
        STAL GFI
@l:     LDAL GFLN
        cmp #GF_LMAX
        bcc *+5
        jmp @c
        LDAL GFI
        STAL GFPD+8
        lda #$201C              ; GetDirEntry
        ldx #GFPD
        jsr yA_gsos
        bcc *+5
        jmp @c
        LDAL GFLN               ; Eintrag ablegen
        ldx #GF_ES
        CALL gmul
        STAL GFT2
        LDAL GFRB+2
        cmp #16
        bcc *+5
        lda #15
        STAL GFT3
        LDAL GFT2
        tax
        LDAL GFT3
        sep #$20
        STALX GFL
        rep #$20
        lda #0
        STAL GFJ
@n:     LDAL GFJ
        CMPL GFT3
        bcs @nd
        tax
        LDALX GFRB+4
        pha
        LDAL GFJ
        clc
        ADCL GFT2
        tax
        pla
        sep #$20
        STALX GFL+1
        rep #$20
        INCL GFJ
        bra @n
@nd:    LDAL GFT2
        tax
        LDAL GFPD+16
        STALX GFL+16
        LDAL GFPD+44
        STALX GFL+18
        LDAL GFPD+18
        STALX GFL+20
        LDAL GFPD+20
        STALX GFL+22
        INCL GFLN
        INCL GFI
        jmp @l
@c:     LDAL GFPO+2
        STAL GFPC+2
        lda #1
        STAL GFPC
        lda #$2014              ; Close
        ldx #GFPC
        jsr yA_gsos
        rts

; ---------- Zeichnen: Liste oder Frage statt Verlauf. C=1 gezeichnet ----------
gf_ovl:
        jsr gf_mine
        bcs *+3
        rts
        cmp #1
        beq gf_dlist
        cmp #4
        bne @n
        jmp gf_dask
@n:     clc
        rts
gf_dlist:
        jsr uA_clr              ; erste Zeile: Ordner
        LDAL GFP
        cmp #36
        bcc @p
        lda #'.'
        jsr uA_ch
        lda #'.'
        jsr uA_ch
        LDAL GFP
        sec
        sbc #34
        bra @p2
@p:     lda #0
@p2:    STAL GFI
@pl:    LDAL GFI
        CMPL GFP
        bcs @pd
        tax
        LDALX GFP+2
        and #$00FF
        jsr uA_ch
        INCL GFI
        bra @pl
@pd:    lda #WX+7
        sta SX
        lda #MC_HY+2
        sta SY
        lda #DKGRAY
        CALL setcolor
        jsr uA_draw
        lda #0
        STAL GFI
@r:     LDAL GFI
        cmp #GF_VIS
        bcc *+5
        jmp @x
        clc
        ADCL GFTOP
        STAL GFJ
        CMPL GFLN
        bcc *+5
        jmp @x
        LDAL GFI                ; Zeilenlage
        inc a
        ldx #MC_LH
        CALL gmul
        clc
        adc #MC_HY+2
        sta SY
        LDAL GFJ
        CMPL GFSEL
        bne @nm
        lda #WX+5               ; Auswahl: blau hinterlegt
        sta RX
        lda SY
        sta RY
        lda #MC_W-22
        sta RW
        lda #MC_LH
        sta RH
        lda #4
        jsr yA_fill
        lda #WHITE
        bra @col
@nm:    lda #BLACK
@col:   CALL setcolor
        jsr uA_clr
        LDAL GFJ
        ldx #GF_ES
        CALL gmul
        STAL GFT2
        tax
        LDALX GFL
        and #$00FF
        STAL GFT3
        lda #0
        STAL GFK
@c:     LDAL GFK
        CMPL GFT3
        bcs @cd
        clc
        ADCL GFT2
        tax
        LDALX GFL+1
        and #$00FF
        jsr uA_ch
        INCL GFK
        bra @c
@cd:    LDAL GFT2
        tax
        LDALX GFL+16
        cmp #$0F
        bne @dw
        lda #':'                ; Ordner
        jsr uA_ch
@dw:    lda #WX+9
        sta SX
        jsr uA_draw
        INCL GFI
        jmp @r
@x:     sec
        rts
; Frage beim Empfaenger
gf_dask:
        jsr uA_clr
        LDAL GFCI
        jsr ms_unm
        lda #gf_t_ask
        ldx #gf_t_ask_en
        jsr uA_sl
        lda #WX+8
        sta SX
        lda #MC_HY+12
        sta SY
        lda #BLACK
        CALL setcolor
        jsr uA_draw
        jsr uA_clr
        lda #0
        STAL GFI
@l:     LDAL GFI
        CMPL GFNM
        bcs @d
        tax
        LDALX GFNM+2
        and #$00FF
        jsr uA_ch
        INCL GFI
        bra @l
@d:     lda #' '
        jsr uA_ch
        lda #'('
        jsr uA_ch
        jsr gf_kb               ; Groesse in KB
        ldx #1
        jsr uA_num
        lda #gf_t_kb
        ldx #gf_t_kb
        jsr uA_sl
        lda #WX+8
        sta SX
        lda #MC_HY+26
        sta SY
        jsr uA_draw
        lda #0                  ; zwei Knoepfe
        jsr gf_abr
        jsr uA_clr
        lda #gf_t_yes
        ldx #gf_t_yes_en
        jsr uA_sl
        jsr yA_btn
        lda #1
        jsr gf_abr
        jsr uA_clr
        lda #gf_t_no
        ldx #gf_t_no_en
        jsr uA_sl
        jsr yA_btn
        sec
        rts
; Knopf A der Frage -> RX/RY/RW/RH
gf_abr: asl
        tax
        LDALX gf_abx
        sta RX
        lda #MC_HY+46
        sta RY
        lda #80
        sta RW
        lda #13
        sta RH
        rts
gf_abx: .word WX+14, WX+MC_W-98
; Groesse GFSZ in KB (aufgerundet) -> A
gf_kb:  LDAL GFSZ
        clc
        adc #1023
        LDAL GFSZ+2
        STAL GFT4
        LDAL GFSZ
        clc
        adc #1023
        STAL GFT3
        bcc *+11
        INCL GFT4
        ldx #10
@s:     LDAL GFT4
        lsr
        STAL GFT4
        LDAL GFT3
        ror
        STAL GFT3
        dex
        bne @s
        LDAL GFT3
        rts

; ---------- Statuszeile bei laufender Uebertragung. C=1 Text in UAT ----------
gf_stat:
        jsr gf_mine
        bcs *+3
        rts
        cmp #1
        bne @s
        lda #gf_t_pick
        ldx #gf_t_pick_en
        jsr uA_sl
        sec
        rts
@s:     cmp #2
        bne @s3
        lda #gf_t_wait
        ldx #gf_t_wait_en
        jsr uA_sl
        sec
        rts
@s3:    cmp #4
        bne @s5
        clc
        rts
@s5:    pha
        lda #gf_t_snd
        ldx #gf_t_snd_en
        jsr uA_sl
        pla
        cmp #3
        beq @p
        jsr uA_clr
        lda #gf_t_rcv
        ldx #gf_t_rcv_en
        jsr uA_sl
@p:     lda #0
        STAL GFI
@n:     LDAL GFI
        CMPL GFNM
        bcs @nd
        tax
        LDALX GFNM+2
        and #$00FF
        jsr uA_ch
        INCL GFI
        bra @n
@nd:    lda #':'
        jsr uA_ch
        lda #' '
        jsr uA_ch
        jsr gf_pct
        ldx #1
        jsr uA_num
        lda #' '
        jsr uA_ch
        lda #'%'
        jsr uA_ch
        sec
        rts
; Prozent GFOF von GFSZ -> A
gf_pct: LDAL GFOF
        STAL GFT3
        LDAL GFOF+2
        STAL GFT4
        LDAL GFSZ
        STAL GFT2
        LDAL GFSZ+2
        STAL GFK
@s:     LDAL GFK                ; beide verkleinern, bis Groesse < 600
        bne @sh
        LDAL GFT2
        cmp #600
        bcc @c
@sh:    LDAL GFK
        lsr
        STAL GFK
        LDAL GFT2
        ror
        STAL GFT2
        LDAL GFT4
        lsr
        STAL GFT4
        LDAL GFT3
        ror
        STAL GFT3
        bra @s
@c:     LDAL GFT2
        bne *+5
        lda #100
        rts
        LDAL GFT3
        ldx #100
        CALL gmul
        pha
        LDAL GFT2
        tax
        pla
        CALL gdiv
        cmp #101
        bcc *+5
        lda #100
        rts

; ---------- Tasten. C=1 verarbeitet ----------
gf_key: jsr gf_mine
        bcs *+3
        rts
        cmp #1
        beq @l
        cmp #4
        beq @q
        lda KEYC              ; laufend: Esc bricht ab
        cmp #$1B
        bne @no
        jsr gf_cancel
        sec
        rts
@no:    clc
        rts
@q:     lda KEYC              ; Frage: Return/J/A annehmen, Esc/N ablehnen
        cmp #$0D
        beq @ja
        and #$00DF
        cmp #'J'
        beq @ja
        cmp #'A'
        beq @ja
        cmp #'Y'
        beq @ja
        cmp #'N'
        beq @nein
        lda KEYC
        cmp #$1B
        beq @nein
        sec
        rts
@ja:    jsr gf_accept
        sec
        rts
@nein:  jsr gf_decline
        sec
        rts
@l:     lda KEYC              ; Liste
        cmp #$1B
        bne @l1
        lda #0
        STAL GFST
        bra @rd
@l1:    cmp #$0B
        bne @l2
        LDAL GFSEL
        beq @rd
        dec a
        STAL GFSEL
        bra @vis
@l2:    cmp #$0A
        bne @l3
        LDAL GFSEL
        inc a
        CMPL GFLN
        bcs @rd
        STAL GFSEL
        bra @vis
@l3:    cmp #$0D
        bne @l4
        jsr gf_pick
        bra @rd
@l4:    cmp #$08
        beq @up
        cmp #$7F
        bne @rx
@up:    jsr gf_up
        bra @rd
@vis:   LDAL GFSEL              ; Auswahl sichtbar halten
        CMPL GFTOP
        bcs @v1
        STAL GFTOP
        bra @rd
@v1:    sec
        SBCL GFTOP
        cmp #GF_VIS
        bcc @rd
        LDAL GFSEL
        sec
        sbc #GF_VIS-1
        STAL GFTOP
@rd:    CALL redraw_win
@rx:    sec
        rts
; Ordner hoch
gf_up:  LDAL GFP
        STAL GFI
@l:     LDAL GFI
        beq @r
        dec a
        STAL GFI
        tax
        LDALX GFP+2
        and #$00FF
        cmp #':'
        bne @l
        LDAL GFI
        STAL GFP
        jmp gf_read
@r:     rts
; Eintrag GFSEL: Ordner oeffnen oder Datei anbieten
gf_pick:
        LDAL GFSEL
        CMPL GFLN
        bcc *+3
        rts
        ldx #GF_ES
        CALL gmul
        STAL GFT2
        tax
        LDALX GFL
        and #$00FF
        STAL GFT3
        LDAL GFP                ; Pfad + ":" + Name
        clc
        ADCL GFT3
        cmp #120
        bcc *+3
        rts
        LDAL GFP
        tax
        lda #':'
        sep #$20
        STALX GFP+2
        rep #$20
        INCL GFP
        lda #0
        STAL GFK
@c:     LDAL GFK
        CMPL GFT3
        bcs @cd
        clc
        ADCL GFT2
        tax
        LDALX GFL+1
        pha
        LDAL GFP
        tax
        pla
        sep #$20
        STALX GFP+2
        rep #$20
        INCL GFP
        INCL GFK
        bra @c
@cd:    LDAL GFT2
        tax
        LDALX GFL+16
        cmp #$0F
        bne @f
        jmp gf_read             ; Ordner
@f:     STAL GFTY               ; Datei: Angaben merken, anbieten
        LDALX GFL+18
        STAL GFAX
        LDALX GFL+20
        STAL GFSZ
        LDALX GFL+22
        STAL GFSZ+2
        LDAL GFT3
        STAL GFNM
        lda #0
        STAL GFK
@n:     LDAL GFK
        CMPL GFT3
        bcs @nd
        clc
        ADCL GFT2
        tax
        LDALX GFL+1
        pha
        LDAL GFK
        tax
        pla
        sep #$20
        STALX GFNM+2
        rep #$20
        INCL GFK
        bra @n
@nd:    jsr gf_up               ; Pfad wieder auf den Ordner (Liste bleibt)
        lda #2
        STAL GFST
        jsr gf_obeg             ; O <Bytes> <Typ> <Aux> <Name>
        lda #'O'
        jsr ms_oc
        lda #' '
        jsr ms_oc
        LDAL GFSZ
        STAL GFT3
        LDAL GFSZ+2
        STAL GFT4
        jsr gf_odec
        lda #' '
        jsr ms_oc
        LDAL GFTY
        jsr gf_ohex
        lda #' '
        jsr ms_oc
        LDAL GFAX
        jsr gf_ohex
        lda #' '
        jsr ms_oc
        lda #0
        STAL GFK
@o:     LDAL GFK
        CMPL GFNM
        bcs @od
        tax
        LDALX GFNM+2
        jsr ms_oc
        INCL GFK
        bra @o
@od:    jsr gf_oend
        ldx #gf_t_off
        ldy #gf_t_off_en
        jmp gf_line

; ---------- Klicks. C=1 verarbeitet ----------
gf_click:
        lda #3                  ; Knopf "Datei..."
        jsr ms_cbr
        CALL inrect
        bcc @o
        jsr gf_mine
        bcc @b
        cmp #1                  ; Liste offen: zu
        bne @ok
        lda #0
        STAL GFST
        CALL redraw_win
        bra @ok
@b:     jsr gf_button
@ok:    sec
        rts
@o:     jsr gf_mine
        bcs *+3
        rts
        cmp #4
        beq @q
        cmp #1
        beq @li
        clc
        rts
@q:     lda #0
        jsr gf_abr
        CALL inrect
        bcc @q2
        jsr gf_accept
        sec
        rts
@q2:    lda #1
        jsr gf_abr
        CALL inrect
        bcc @ok
        jsr gf_decline
        sec
        rts
@li:    lda #WX+4               ; Klick in die Liste
        sta RX
        lda #MC_HY+2+MC_LH
        sta RY
        lda #MC_W-20
        sta RW
        lda #GF_VIS*MC_LH
        sta RH
        CALL inrect
        bcs *+3
        rts
        CALL lmy
        sec
        sbc #MC_HY+2+MC_LH
        ldx #MC_LH
        CALL gdiv
        clc
        ADCL GFTOP
        CMPL GFLN
        bcs @ok
        CMPL GFSEL              ; zweiter Klick: oeffnen/anbieten
        beq @pk
        STAL GFSEL
        CALL redraw_win
        sec
        rts
@pk:    jsr gf_pick
        CALL redraw_win
        sec
        rts

; ---------- Empfaenger: annehmen / ablehnen ----------
gf_decline:
        lda #'D'
        jsr gf_scmd
        lda #0
        STAL GFST
        ldx #gf_t_dec
        ldy #gf_t_dec_en
        jmp gf_line
gf_accept:
        jsr gf_bank             ; *:EMPFANGEN anlegen (gibt es ihn, egal)
        STAL GFPK+4
        lda #gf_dirp
        STAL GFPK+2
        lda #5
        STAL GFPK
        lda #$C3
        STAL GFPK+6
        lda #$0F
        STAL GFPK+8
        lda #0
        STAL GFPK+10
        STAL GFPK+12
        lda #$0D
        STAL GFPK+14
        lda #$2001
        ldx #GFPK
        jsr yA_gsos
        lda #0                  ; Pfad *:EMPFANGEN:NAME
        STAL GFI
@c:     LDAL GFI
        cmp #11
        bcs @cd
        tax
        LDALX gf_dirp+2
        sep #$20
        STALX GFP+2
        rep #$20
        INCL GFI
        bra @c
@cd:    lda #':'
        sep #$20
        STAL GFP+2+11
        rep #$20
        lda #0
        STAL GFI
@n:     LDAL GFI
        CMPL GFNM
        bcs @nd
        tax
        LDALX GFNM+2
        pha
        LDAL GFI
        clc
        adc #12
        tax
        pla
        sep #$20
        STALX GFP+2
        rep #$20
        INCL GFI
        bra @n
@nd:    LDAL GFNM
        clc
        adc #12
        STAL GFP
        lda #'1'                ; gibt es den Namen schon: letztes Zeichen 1..9
        STAL GFK
@try:   lda #GFP                ; Datei anlegen
        STAL GFPK+2
        LDAL GFTY
        STAL GFPK+8
        LDAL GFAX
        STAL GFPK+10
        lda #1
        STAL GFPK+14
        lda #$2001
        ldx #GFPK
        jsr yA_gsos
        bcc @op
        cmp #$47
        bne @fail
        LDAL GFK
        cmp #'9'+1
        bcs @fail
        pha
        LDAL GFP
        inc a
        tax
        pla
        sep #$20
        STALX GFP
        rep #$20
        INCL GFK
        bra @try
@op:    jsr gf_open
        bcs @fail
        lda #0
        STAL GFOF
        STAL GFOF+2
        STAL GFCK
        lda #5
        STAL GFST
        lda #'A'
        jsr gf_scmd
        CALL redraw_win
        rts
@fail:  lda #'D'
        jsr gf_scmd
        lda #0
        STAL GFST
        ldx #gf_t_err
        ldy #gf_t_err_en
        jmp gf_line
; Datei GFP oeffnen -> GFRF. C=1 Fehler
gf_open:
        jsr gf_bank
        STAL GFPO+6
        lda #GFP
        STAL GFPO+4
        lda #3
        STAL GFPO
        lda #3
        STAL GFPO+8
        lda #$2010
        ldx #GFPO
        jsr yA_gsos
        bcs @r
        LDAL GFPO+2
        STAL GFRF
@r:     rts
gf_close:
        LDAL GFRF
        STAL GFPC+2
        lda #1
        STAL GFPC
        lda #$2014
        ldx #GFPC
        jmp yA_gsos
; Abbruch durch den Benutzer
gf_cancel:
        lda #'C'
        jsr gf_scmd
        jsr gf_stop
        ldx #gf_t_can
        ldy #gf_t_can_en
        jmp gf_line
; laufende Uebertragung beenden (Empfaenger: halbe Datei loeschen)
gf_stop:
        LDAL GFST
        cmp #3
        beq @c
        cmp #5
        bne @z
        jsr gf_close
        jsr gf_bank
        STAL GFPK+4
        lda #GFP
        STAL GFPK+2
        lda #1
        STAL GFPK
        lda #$2002              ; Destroy
        ldx #GFPK
        jsr yA_gsos
        bra @z
@c:     jsr gf_close
@z:     lda #0
        STAL GFST
        CALL redraw_win
        rts

; ---------- je Bild: senden ----------
gf_tick:
        LDAL GFST
        cmp #3
        beq @s
        cmp #5                  ; Empfang: Verbindung weg -> halbe Datei weg
        bne @x
        LDAL MSON
        cmp #2
        bcs @x
        jsr gf_stop
        ldx #gf_t_can
        ldy #gf_t_can_en
        jmp gf_line
@x:     rts
@s:     LDAL MSON               ; Verbindung weg: aufhoeren
        cmp #2
        bcs @on
        jsr gf_stop
        ldx #gf_t_can
        ldy #gf_t_can_en
        jmp gf_line
@on:    lda FRAMES
        sec
        SBCL GFT
        cmp #60                 ; eine Zeile je Sekunde
        bcs *+3
        rts
        lda FRAMES
        STAL GFT
        jsr gf_bank             ; 192 Bytes lesen
        STAL GFPR+6
        lda #GFBF
        STAL GFPR+4
        LDAL GFRF
        STAL GFPR+2
        lda #4
        STAL GFPR
        lda #GF_BLK
        STAL GFPR+8
        lda #0
        STAL GFPR+10
        STAL GFPR+12
        lda #$2012
        ldx #GFPR
        jsr yA_gsos
        bcc @rd
        cmp #$4C                ; Dateiende
        beq @end
        jsr gf_cancel
        rts
@rd:    LDAL GFPR+12
        beq @end
        STAL GFN
        clc                     ; Fortschritt
        ADCL GFOF
        STAL GFOF
        bcc *+11
        INCL GFOF+2
        jsr gf_obeg             ; B <Base64>
        lda #'B'
        jsr ms_oc
        lda #' '
        jsr ms_oc
        lda #0
        STAL GFI
@b:     LDAL GFI                ; je 3 Bytes 4 Zeichen
        CMPL GFN
        bcs @bd
        jsr gf_g3
        jsr gf_e4
        LDAL GFI
        clc
        adc #3
        STAL GFI
        bra @b
@bd:    jsr gf_oend
        lda #1
        STAL MSDIRTY
        LDAL GFN
        cmp #GF_BLK
        bcc @end
        rts
@end:   jsr gf_close            ; E <Pruefsumme>
        jsr gf_obeg
        lda #'E'
        jsr ms_oc
        lda #' '
        jsr ms_oc
        LDAL GFCK
        jsr gf_ohex
        jsr gf_oend
        lda #0
        STAL GFST
        ldx #gf_t_sent
        ldy #gf_t_sent_en
        jmp gf_line
; 3 Bytes ab GFI (hinter GFN: 0) -> GFT2 (24 Bit in GFT2/GFT3), Pruefsumme
gf_g3:  lda #0
        STAL GFT3
        STAL GFT2
        ldy #0
@l:     tya
        clc
        ADCL GFI
        CMPL GFN
        bcs @z
        tax
        LDALX GFBF
        and #$00FF
        pha
        clc
        ADCL GFCK
        STAL GFCK
        pla
        bra @p
@z:     lda #0
@p:     pha                     ; GFT3:GFT2 = (GFT3:GFT2 << 8) | A
        LDAL GFT2
        xba
        and #$FF00
        STAL GFT2
        pla
        ORAL GFT2
        STAL GFT2
        iny
        cpy #3
        bcc @l
        rts
; 24 Bit in GFT2 (+ hoechstes Byte in GFT3 nicht noetig: GFT2 haelt 16,
; deshalb Bytes einzeln) - siehe gf_e4
gf_e4:  LDAL GFI                ; Zeichen aus den drei Bytes direkt bilden
        tax
        jsr @byte
        STAL GFK                ; b0
        inx
        jsr @byte
        STAL GFT3               ; b1
        inx
        jsr @byte
        STAL GFT4               ; b2
        LDAL GFK                ; c0 = b0 >> 2
        lsr
        lsr
        jsr @put
        LDAL GFK                ; c1 = (b0 & 3) << 4 | b1 >> 4
        and #3
        asl
        asl
        asl
        asl
        STAL GFJ
        LDAL GFT3
        lsr
        lsr
        lsr
        lsr
        ORAL GFJ
        jsr @put
        LDAL GFI                ; c2: nur wenn b1 vorhanden
        inc a
        CMPL GFN
        bcc @c2
        lda #'='
        jsr ms_oc
        lda #'='
        jmp ms_oc
@c2:    LDAL GFT3               ; (b1 & 15) << 2 | b2 >> 6
        and #15
        asl
        asl
        STAL GFJ
        LDAL GFT4
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        ORAL GFJ
        jsr @put
        LDAL GFI
        inc a
        inc a
        CMPL GFN
        bcc @c3
        lda #'='
        jmp ms_oc
@c3:    LDAL GFT4
        and #63
@put:   tax
        LDALX gf_b64
        and #$00FF
        jmp ms_oc
@byte:  txa
        CMPL GFN
        bcs @bz
        LDALX GFBF
        and #$00FF
        rts
@bz:    lda #0
        rts
gf_b64: .byte "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"

; ---------- CTCP GSFILE (MSTS zeigt hinter \1, MSCI = Absender) ----------
gf_ctcp:
        LDAL MSTS               ; Befehl hinter "GSFILE "
        clc
        adc #7
        STAL GFQ
        LDAL MSTS
        clc
        ADCL MSTL
        STAL GFQE
        jsr gf_qc
        STAL GFCMD
        INCL GFQ                ; Leerzeichen
        INCL GFQ
        LDAL GFCMD
        cmp #'O'
        bne *+5
        jmp gf_offer
        LDAL GFST               ; sonst nur vom Partner der laufenden
        bne *+3
        rts
        LDAL MSCI
        CMPL GFCI
        beq *+3
        rts
        LDAL GFCMD
        cmp #'A'
        beq @a
        cmp #'D'
        bne *+5
        jmp @d
        cmp #'C'
        bne *+5
        jmp @c
        cmp #'B'
        bne *+5
        jmp gf_data
        cmp #'E'
        bne *+5
        jmp gf_end
        rts
@a:     LDAL GFST               ; angenommen: Datei oeffnen, los
        cmp #2
        beq *+3
        rts
        LDAL GFP                ; Pfad = Ordner + ":" + Name
        tax
        lda #':'
        sep #$20
        STALX GFP+2
        rep #$20
        INCL GFP
        lda #0
        STAL GFK
@an:    LDAL GFK
        CMPL GFNM
        bcs @ao
        tax
        LDALX GFNM+2
        pha
        LDAL GFP
        tax
        pla
        sep #$20
        STALX GFP+2
        rep #$20
        INCL GFP
        INCL GFK
        bra @an
@ao:    jsr gf_open
        php
        jsr gf_up               ; Pfad wieder der Ordner
        plp
        bcc @go
        lda #'C'
        jsr gf_scmd
        lda #0
        STAL GFST
        ldx #gf_t_err
        ldy #gf_t_err_en
        jmp gf_line
@go:    lda #0
        STAL GFOF
        STAL GFOF+2
        STAL GFCK
        lda FRAMES
        STAL GFT
        lda #3
        STAL GFST
        ldx #gf_t_acc
        ldy #gf_t_acc_en
        jmp gf_line
@d:     LDAL GFST
        cmp #2
        beq *+3
        rts
        lda #0
        STAL GFST
        ldx #gf_t_rej
        ldy #gf_t_rej_en
        jmp gf_line
@c:     jsr gf_stop
        ldx #gf_t_can
        ldy #gf_t_can_en
        jmp gf_line
; Zeichen GFQ (hinter dem Ende: 1) -> A
gf_qc:  LDAL GFQ
        CMPL GFQE
        bcs @e
        tax
        LDALX MSL
        and #$00FF
        rts
@e:     lda #1
        rts
; Dezimalzahl ab GFQ -> GFT3/GFT4
gf_qdec:
        lda #0
        STAL GFT3
        STAL GFT4
@l:     jsr gf_qc
        sec
        sbc #'0'
        cmp #10
        bcs @r
        pha                     ; *10 + Ziffer
        LDAL GFT3
        STAL GFT2
        LDAL GFT4
        STAL GFK
        ldx #3                  ; *8
@m:     LDAL GFT3
        asl
        STAL GFT3
        LDAL GFT4
        rol
        STAL GFT4
        dex
        bne @m
        LDAL GFT2               ; + 2 * alt
        asl
        pha
        LDAL GFK
        rol
        tax
        pla
        clc
        ADCL GFT3
        STAL GFT3
        txa
        ADCL GFT4
        STAL GFT4
        pla
        clc
        ADCL GFT3
        STAL GFT3
        bcc *+11
        INCL GFT4
        INCL GFQ
        bra @l
@r:     INCL GFQ                ; Leerzeichen
        rts
; Hexzahl ab GFQ -> A
gf_qhex:
        lda #0
        STAL GFT2
@l:     jsr gf_qc
        cmp #'0'
        bcc @r
        cmp #'9'+1
        bcc @d
        and #$00DF
        cmp #'A'
        bcc @r
        cmp #'F'+1
        bcs @r
        sbc #'A'-11             ; C=0: -1 mehr
        bra @a
@d:     sec
        sbc #'0'
@a:     pha
        LDAL GFT2
        asl
        asl
        asl
        asl
        STAL GFT2
        pla
        ORAL GFT2
        STAL GFT2
        INCL GFQ
        bra @l
@r:     INCL GFQ
        LDAL GFT2
        rts
; Angebot
gf_offer:
        LDAL GFST               ; beschaeftigt: ablehnen
        beq @f
        LDAL GFCI
        pha
        LDAL MSCI
        STAL GFCI
        lda #'D'
        jsr gf_scmd
        pla
        STAL GFCI
        rts
@f:     LDAL MSCI
        jsr ms_conv
        bcc *+3
        rts
        STAL GFCV
        LDAL MSCI
        STAL GFCI
        jsr gf_qdec
        LDAL GFT3
        STAL GFSZ
        LDAL GFT4
        STAL GFSZ+2
        jsr gf_qhex
        STAL GFTY
        jsr gf_qhex
        STAL GFAX
        lda #0                  ; Name: nur Buchstaben, Ziffern, Punkt
        STAL GFNM
@n:     jsr gf_qc
        cmp #'!'
        bcc @nd
        LDAL GFNM
        cmp #15
        bcs @nd
        jsr gf_qc
        jsr gf_okc
        pha
        LDAL GFNM
        tax
        pla
        sep #$20
        STALX GFNM+2
        rep #$20
        INCL GFNM
        INCL GFQ
        bra @n
@nd:    LDAL GFNM
        bne @n1
        lda #'D'                ; ohne Namen: DATEI
        STAL GFNM+2
        lda #1
        STAL GFNM
@n1:    LDAL GFNM+2             ; erstes Zeichen ein Buchstabe
        and #$00FF
        and #$00DF
        cmp #'A'
        bcc @fx
        cmp #'Z'+1
        bcc @ok
@fx:    lda #'X'
        sep #$20
        STAL GFNM+2
        rep #$20
@ok:    lda #4
        STAL GFST
        LDAL GFCV
        jsr ms_cwin
        lda #0                  ; Ding
        JSLF xf_snd_fx
        lda #1
        STAL MSDIRTY
        rts
; Zeichen A fuer ProDOS-Namen zulassen (sonst '.')
gf_okc: cmp #'.'
        beq @y
        cmp #'0'
        bcc @x
        cmp #'9'+1
        bcc @y
        and #$00DF
        cmp #'A'
        bcc @x
        cmp #'Z'+1
        bcc @y
@x:     lda #'.'
@y:     rts
; Datenzeile: Base64 ab GFQ dekodieren und schreiben
gf_data:
        LDAL GFST
        cmp #5
        beq *+3
        rts
        lda #0
        STAL GFN
@g:     jsr @c6                 ; vier Zeichen -> drei Bytes
        bcs @w
        STAL GFK
        jsr @c6
        bcs @w
        STAL GFJ
        LDAL GFK
        asl
        asl
        STAL GFK
        LDAL GFJ
        lsr
        lsr
        lsr
        lsr
        ORAL GFK
        jsr @put
        jsr @c6
        bcs @w
        STAL GFK
        LDAL GFJ
        and #15
        asl
        asl
        asl
        asl
        STAL GFJ
        LDAL GFK
        lsr
        lsr
        ORAL GFJ
        jsr @put
        jsr @c6
        bcs @w
        STAL GFJ
        LDAL GFK
        and #3
        xba
        lsr
        lsr
        ORAL GFJ
        jsr @put
        bra @g
@w:     LDAL GFN                ; schreiben
        beq @r
        jsr gf_bank
        STAL GFPR+6
        lda #GFBF
        STAL GFPR+4
        LDAL GFRF
        STAL GFPR+2
        lda #4
        STAL GFPR
        LDAL GFN
        STAL GFPR+8
        lda #0
        STAL GFPR+10
        lda #$2013              ; Write
        ldx #GFPR
        jsr yA_gsos
        bcc @ok
        jmp gf_cancel
@ok:    LDAL GFN
        clc
        ADCL GFOF
        STAL GFOF
        bcc *+11
        INCL GFOF+2
        lda #1
        STAL MSDIRTY
@r:     rts
@put:   and #$00FF
        pha
        clc
        ADCL GFCK
        STAL GFCK
        LDAL GFN
        cmp #GF_BLK+3
        bcs @px
        tax
        pla
        sep #$20
        STALX GFBF
        rep #$20
        INCL GFN
        rts
@px:    pla
        rts
; naechstes Base64-Zeichen -> A (0..63), C=1 Ende/'='
@c6:    jsr gf_qc
        INCL GFQ
        jsr gf_qc6
        rts
; Base64-Zeichen... A -> 0..63, C=1 kein Zeichen
gf_qc6: LDAL GFQ
        dec a
        CMPL GFQE
        bcs @no
        tax
        LDALX MSL
        and #$00FF
        cmp #'+'
        beq @p
        cmp #'/'
        beq @s
        cmp #'0'
        bcc @no
        cmp #'9'+1
        bcc @d
        cmp #'A'
        bcc @no
        cmp #'Z'+1
        bcc @u
        cmp #'a'
        bcc @no
        cmp #'z'+1
        bcs @no
        sec
        sbc #'a'-26
        clc
        rts
@u:     sec
        sbc #'A'
        clc
        rts
@d:     clc
        adc #52-'0'
        clc
        rts
@p:     lda #62
        clc
        rts
@s:     lda #63
        clc
        rts
@no:    sec
        rts
; Ende: Pruefsumme vergleichen
gf_end: LDAL GFST
        cmp #5
        beq *+3
        rts
        jsr gf_close
        jsr gf_qhex
        CMPL GFCK
        bne @bad
        lda #0
        STAL GFST
        lda #0                  ; Name -> Pfad fuer die Meldung
        STAL GFK
@c:     LDAL GFK
        CMPL GFP
        bcs @cd
        cmp #15
        bcs @cd
        tax
        LDALX GFP+2+2           ; ohne "*:"
        pha
        LDAL GFK
        tax
        pla
        sep #$20
        STALX GFNM+2
        rep #$20
        INCL GFK
        bra @c
@cd:    LDAL GFP                ; ganzer Pfad (bis 15 Zeichen hinter "*:")
        dec a
        dec a
        cmp #16
        bcc *+5
        lda #15
        STAL GFNM
        ldx #gf_t_got
        ldy #gf_t_got_en
        jmp gf_line
@bad:   lda #5                  ; Datei loeschen
        STAL GFST
        jsr gf_stop
        ldx #gf_t_bad
        ldy #gf_t_bad_en
        jmp gf_line

gf_s_hd: .byte 10," :",1,"GSFILE "
gf_dirp: .word 11
        .byte "*:EMPFANGEN"
; Texte (Laengenbyte)
gf_t_nogs: .byte 44,"Dateien gehen nur an GS-Messenger-Kontakte. "
gf_t_nogs_en: .byte 41,"Files can only go to GS Messenger users. "
gf_t_off: .byte 23,"Warte auf Annahme von: "
gf_t_off_en: .byte 23,"Waiting for accept of: "
gf_t_acc: .byte 19,"Angenommen, sende: "
gf_t_acc_en: .byte 19,"Accepted, sending: "
gf_t_rej: .byte 11,"Abgelehnt: "
gf_t_rej_en: .byte 10,"Declined: "
gf_t_dec: .byte 18,"Nicht angenommen: "
gf_t_dec_en: .byte 14,"Not accepted: "
gf_t_can: .byte 21,133,98,101,114,116,114,97,103,117,110,103,32,98,101,101,110,100,101,116,58,32
gf_t_can_en: .byte 18,"Transfer stopped: "
gf_t_sent: .byte 16,"Datei gesendet: "
gf_t_sent_en: .byte 11,"File sent: "
gf_t_got: .byte 19,"Datei gespeichert: "
gf_t_got_en: .byte 12,"File saved: "
gf_t_bad: .byte 28,68,97,116,101,105,32,102,101,104,108,101,114,104,97,102,116,44,32,103,101,108,129,115,99,104,116,58,32
gf_t_bad_en: .byte 23,"File damaged, deleted: "
gf_t_err: .byte 31,68,97,116,101,105,32,108,128,115,115,116,32,115,105,99,104,32,110,105,99,104,116,32,129,102,102,110,101,110,58,32
gf_t_err_en: .byte 22,"Cannot open the file: "
gf_t_ask: .byte 21,32,109,129,99,104,116,101,32,73,104,110,101,110,32,115,101,110,100,101,110,58
gf_t_ask_en: .byte 19," wants to send you:"
gf_t_kb: .byte 4," KB)"
gf_t_yes: .byte 8,"Annehmen"
gf_t_yes_en: .byte 6,"Accept"
gf_t_no: .byte 8,"Ablehnen"
gf_t_no_en: .byte 7,"Decline"
gf_t_pick: .byte 40,82,101,116,117,114,110,47,68,111,112,112,101,108,107,108,105,99,107,58,32,115,101,110,100,101,110,44,32,69,110,116,102,58,32,122,117,114,130,99,107
gf_t_pick_en: .byte 36,"Return/double-click: send, Del: back"
gf_t_wait: .byte 26,87,97,114,116,101,32,97,117,102,32,100,101,110,32,69,109,112,102,128,110,103,101,114,46,46,46
gf_t_wait_en: .byte 27,"Waiting for the receiver..."
gf_t_snd: .byte 7,"Sende: "
gf_t_snd_en: .byte 9,"Sending: "
gf_t_rcv: .byte 10,"Empfange: "
gf_t_rcv_en: .byte 11,"Receiving: "
gf_t_btn: .byte 8,"Datei..."
gf_t_btn_en: .byte 7,"File..."

; Variablen
GFST:   .word 0
GFCV:   .res 2
GFCI:   .res 2
GFTY:   .res 2
GFAX:   .res 2
GFSZ:   .res 4
GFOF:   .res 4
GFCK:   .res 2
GFRF:   .res 2
GFT:    .res 2
GFN:    .res 2
GFI:    .res 2
GFJ:    .res 2
GFK:    .res 2
GFT2:   .res 2
GFT3:   .res 2
GFT4:   .res 2
GFQ:    .res 2
GFQE:   .res 2
GFCMD:  .res 2
GFLN:   .res 2
GFSEL:  .res 2
GFTOP:  .res 2
GFNM:   .res 18
GFP:    .word 0
        .res 128
GFRB:   .res 24
GFPO:   .res 10
GFPC:   .res 4
GFPD:   .res 48
GFPR:   .res 16
GFPK:   .res 16
GFBF:   .res GF_BLK+8
GFL:    .res GF_LMAX*GF_ES
