; ================================================================
; GS/OS95 Terminal: Datei per ZMODEM senden (Apfel-Z), Teil von xfer.inc
; Ablauf: "rz" + ZRQINIT; auf ZRINIT ZFILE (Name, Groesse); auf ZRPOS
; ZDATA und die Daten in 512-Byte-Stuecken (ZCRCG, das letzte ZCRCE), dann
; ZEOF; auf ZRINIT ZFIN; auf ZFIN "OO". Ueber Telnet fehlerfrei: Kopfzeilen
; der Gegenstelle werden nur hexadezimal ausgewertet, CRC nicht geprueft.
; XST: 0 warten auf ZRINIT, 1 ZFILE gesendet, 3 Daten fertig (ZEOF),
;      4 ZFIN gesendet
; ================================================================
ZRPOS_ = 9
ZDATA_ = 10
ZEOF_  = 11
ZSKIP_ = 5

xf_zm_send:
        lda XMON
        bne @r
        lda #1
        sta ZUP
        lda #2
        jmp xm_ask
@r:     rtl

zu_start:
        jsr xs_open
        bcc *+3
        rts
        lda #2                  ; GetEOF -> XSIZ
        sta dl_wr
        lda DLREF
        sta dl_wr+2
        GSOS $2019,dl_wr
        lda dl_wr+4
        sta XSIZ
        lda dl_wr+6
        sta XSIZ+2
        jsr net_ptr
        lda #6
        sta XMON
        stz XST
        stz XRTY
        stz XCANS
        stz XTOT
        stz XTOT+2
        stz XKB
        stz ZSCN
        jsr t_now
        sta XT0
        jsr xo_beg              ; "rz" CR, ZRQINIT
        lda #'r'
        jsr xo_c
        lda #'z'
        jsr xo_c
        lda #13
        jsr xo_c
        jsr zu_t0
        lda #ZRQINIT
        jsr zu_hhex
        jsr xo_send
        lda #zu_rdy
        ldx #zu_rdy_en
        jmp xv_line

; ZTX = 0
zu_t0:  stz ZTX
        stz ZTX+2
        rts

; Kopf A hexadezimal ("**" ZDLE "B" ...), Flaggen ZTX
zu_hhex:
        sta XB1
        lda #'*'
        jsr xo_c
        lda #'*'
        jsr xo_c
        lda #ZDLE
        jsr xo_c
        lda #'B'
        jsr xo_c
        stz XCV
        lda XB1
        jsr crc_b
        lda XB1
        jsr zu_hx
        ldx #0
@f:     phx
        lda ZTX,x
        and #$00FF
        pha
        jsr crc_b
        pla
        jsr zu_hx
        plx
        inx
        cpx #4
        bcc @f
        lda XCV
        xba
        jsr zu_hx
        lda XCV
        jsr zu_hx
        lda #13
        jsr xo_c
        lda #$8A
        jsr xo_c
        lda XB1
        cmp #ZFIN
        beq @r
        lda #$11                ; XON
        jsr xo_c
@r:     rts
zu_hx:  and #$00FF
        pha
        lsr
        lsr
        lsr
        lsr
        jsr @d
        pla
        and #$000F
@d:     tax
        lda zu_hexd,x
        and #$00FF
        jmp xo_c
        .pushseg
        .segment "RODATA"
zu_hexd: .byte "0123456789abcdef"
        .popseg
; Kopf A binaer (ZDLE "A", CRC-16)
zu_hbin:
        sta XB1
        lda #'*'
        jsr xo_c
        lda #ZDLE
        jsr xo_c
        lda #'A'
        jsr xo_c
        stz XCV
        lda XB1
        jsr crc_b
        lda XB1
        jsr zu_e
        ldx #0
@f:     phx
        lda ZTX,x
        and #$00FF
        pha
        jsr crc_b
        pla
        jsr zu_e
        plx
        inx
        cpx #4
        bcc @f
zu_crc: lda XCV                 ; CRC (hoch, tief) geschuetzt
        xba
        jsr zu_e
        lda XCV
        jmp zu_e
; Byte A mit ZDLE-Schutz
zu_e:   and #$00FF
        cmp #$18
        beq @x
        cmp #$10
        beq @x
        cmp #$90
        beq @x
        cmp #$11
        beq @x
        cmp #$91
        beq @x
        cmp #$13
        beq @x
        cmp #$93
        beq @x
        jmp xo_c
@x:     pha
        lda #ZDLE
        jsr xo_c
        pla
        eor #$40
        jmp xo_c

; Byte A der Gegenstelle (XMON = 6)
zu_byte:
        lda XB0
        cmp #X_CAN
        bne @nc
        inc XCANS               ; fuenfmal CAN: Abbruch (einzeln ist es ZDLE)
        lda XCANS
        cmp #5
        bcc @sc
        jsr xm_fclose
        stz XMON
        lda #xs_rab
        ldx #xs_rab_en
        jmp xv_line
@nc:    stz XCANS
@sc:    lda ZSCN
        bne @s1
        lda XB0
        cmp #'*'
        bne @r
        inc ZSCN
@r:     rts
@s1:    cmp #1
        bne @s2
        lda XB0
        cmp #'*'
        beq @r
        cmp #ZDLE
        bne @z0
        inc ZSCN
        rts
@s2:    cmp #2
        bne @s3
        lda XB0
        cmp #'B'
        bne @z0
        inc ZSCN
        stz ZHN
        stz ZHB
        stz ZHB+2
        stz ZHB+4
        rts
@z0:    stz ZSCN
        rts
@s3:    lda XB0                 ; zehn Hexziffern: Art und vier Flaggen
        jsr zu_hval
        bcs @z0
        sta XB1
        lda ZHN
        lsr
        tax
        lda ZHN
        and #1
        bne @lo
        lda XB1
        asl
        asl
        asl
        asl
        sep #$20
        sta ZHB,x
        rep #$20
        bra @n
@lo:    sep #$20
        lda ZHB,x
        ora XB1
        sta ZHB,x
        rep #$20
@n:     inc ZHN
        lda ZHN
        cmp #10
        bcc @r2
        stz ZSCN
        jmp zu_hdr
@r2:    rts
zu_hval:
        and #$00FF
        cmp #'0'
        bcc @no
        cmp #'9'+1
        bcc @d
        ora #$20
        cmp #'a'
        bcc @no
        cmp #'f'+1
        bcs @no
        sbc #'a'-10-1
        clc
        rts
@d:     sbc #'0'-1
        clc
        rts
@no:    sec
        rts

; Kopf der Gegenstelle: ZHB = Art, ZHB+1.. = P0..P3
zu_hdr: jsr t_now
        sta XT0
        lda ZHB
        and #$00FF
        cmp #ZRINIT
        bne @n1
        lda XST
        bne @f
        jmp zu_file             ; Name und Groesse
@f:     cmp #3
        bne @r
        jsr xo_beg              ; fertig: ZFIN
        jsr zu_t0
        lda #ZFIN
        jsr zu_hhex
        jsr xo_send
        lda #4
        sta XST
@r:     rts
@n1:    cmp #ZRPOS_
        bne @n2
        lda XST
        beq @r
        cmp #3
        bcs @r
        jmp zu_data
@n2:    cmp #ZSKIP_
        bne @n3
        lda #3                  ; uebersprungen: weiter mit ZFIN
        sta XST
        jsr xm_fclose
        lda #1
        sta XFO                 ; (schon zu)
        stz XFO
        jsr xo_beg
        jsr zu_t0
        lda #ZFIN
        jsr zu_hhex
        jsr xo_send
        lda #4
        sta XST
        rts
@n3:    cmp #ZFIN
        bne @r
        lda XST
        cmp #4
        bne @r
        jsr xo_beg              ; "OO", fertig
        lda #'O'
        jsr xo_c
        lda #'O'
        jsr xo_c
        jsr xo_send
        jsr xm_fclose
        stz XMON
        lda #xs_sent
        ldx #xs_sent_en
        jmp xv_line

; ZFILE: Kopf (binaer, ZCBIN) und Datenpaket "name" 0 "groesse" 0, ZCRCW
zu_file:
        jsr xo_beg
        jsr zu_t0
        lda #1                  ; ZF0 = ZCBIN (binaer)
        sep #$20
        sta ZTX+3
        rep #$20
        lda #ZFILE
        jsr zu_hbin
        stz XCV
        ldx XPATH               ; Name: hinter dem letzten ':'
@b:     dex
        bmi @nm
        lda XPATH+2,x
        and #$00FF
        cmp #':'
        bne @b
@nm:    inx
@c:     cpx XPATH
        bcs @ce
        lda XPATH+2,x
        and #$00FF
        phx
        pha
        jsr crc_b
        pla
        jsr zu_e
        plx
        inx
        bra @c
@ce:    lda #0
        jsr crc_b
        lda #0
        jsr zu_e
        lda XSIZ                ; Groesse dezimal (bis 65535 genau)
        ldx XSIZ+2
        beq @sz
        lda #$FFFF
@sz:    jsr zu_dec
        lda #0
        jsr crc_b
        lda #0
        jsr zu_e
        lda #ZDLE               ; Ende: ZDLE ZCRCW
        jsr xo_c
        lda #'k'
        jsr xo_c
        lda #'k'
        jsr crc_b
        jsr zu_crc
        lda #$11
        jsr xo_c
        jsr xo_send
        lda #1
        sta XST
        rts
; Zahl A dezimal (mit CRC) senden
zu_dec: ldx #0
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
        phx
        pha
        jsr crc_b
        pla
        jsr zu_e
        plx
        dex
        bne @o
        rts

; ZRPOS: ab P0..P3 (hier: Anfang oder Stelle bis 64 KB) die Daten senden
zu_data:
        lda ZHB+1               ; Stelle setzen (SetMark)
        sta XTOT
        lda ZHB+3
        sta XTOT+2
        lda #3
        sta dl_wr
        lda DLREF
        sta dl_wr+2
        stz dl_wr+4             ; base 0
        lda XTOT
        sta dl_wr+6
        lda XTOT+2
        sta dl_wr+8
        GSOS $2016,dl_wr
        jsr net_ptr
        jsr xo_beg              ; ZDATA mit Stelle
        lda XTOT
        sta ZTX
        lda XTOT+2
        sta ZTX+2
        lda #ZDATA_
        jsr zu_hbin
        jsr xo_send
        lda #2
        sta XST
@l:     lda #4                  ; 512 Bytes lesen
        sta dl_wr
        lda DLREF
        sta dl_wr+2
        lda #XB_FW
        sta dl_wr+4
        lda NWB
        sta dl_wr+6
        lda #512
        sta dl_wr+8
        stz dl_wr+10
        stz dl_wr+12
        GSOS $2012,dl_wr
        jsr net_ptr
        lda dl_wr+12
        beq @eof
        sta XN
        jsr xo_beg
        stz XCV
        stz XLEN
@b:     ldy XLEN
        cpy XN
        bcs @fe
        tya
        clc
        adc #XB_FW
        tay
        BRD8
        pha
        jsr crc_b
        pla
        jsr zu_e
        inc XLEN
        bra @b
@fe:    lda XTOT                ; letztes Stueck (Stelle + n >= Groesse): ZCRCE,
        clc                     ; sonst ZCRCG (es geht weiter)
        adc XN
        tax
        lda XTOT+2
        adc #0
        cmp XSIZ+2
        bcc @gi
        bne @la
        txa
        cmp XSIZ
        bcc @gi
@la:    lda #'h'
        bra @g
@gi:    lda #'i'
@g:     sta ZFE
        lda #ZDLE
        jsr xo_c
        lda ZFE
        jsr xo_c
        lda ZFE
        jsr crc_b
        jsr zu_crc
        jsr xo_send
        lda XN
        jsr x_addtot
        jsr xv_prog
        lda ZFE
        cmp #'h'
        beq @eof
        jmp @l
@eof:   jsr xo_beg              ; ZEOF mit der Groesse
        lda XSIZ
        sta ZTX
        lda XSIZ+2
        sta ZTX+2
        lda #ZEOF_
        jsr zu_hbin
        jsr xo_send
        lda #3
        sta XST
        rts

zu_tick:
        lda XB1                 ; 60 s keine Antwort: Ende
        cmp #3600
        bcc @r
        jsr xm_abort
        lda #xs_to
        ldx #xs_to_en
        jmp xv_line
@r:     rts
