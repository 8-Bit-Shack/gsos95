; ================================================================
; GS/OS95: ProDOS-Eingabe (Teil der Eingabeaufforderung, XCODE4)
; Start > Programme > Werkzeuge > ProDOS: Bereitschaftszeichen "]",
; CAT/CATALOG, PREFIX, -PROGRAMM (SYS, S16, EXE), BYE, HELP, MSDOS.
; Pfade wie bei ProDOS mit "/" (/SYSTEM.DISK/ORDNER), relativ zum Praefix.
; Nur lesend wie die MS-DOS-Eingabeaufforderung.
; ================================================================
p_exec: inc DSNOBL_               ; keine Leerzeile vor "]"
        ldx #0
@sp:    cpx DSLN_
        bcc @s1
        rts
@s1:    LDALX DSUP_
        and #$00FF
        cmp #' '
        bne @w
        inx
        bra @sp
@w:     cmp #'-'
        bne @w0
        inx
        stx DSA_
        jmp p_run
@w0:    stx DSI_
@we:    cpx DSLN_
        bcs @wd
        LDALX DSUP_
        and #$00FF
        cmp #' '
        beq @wd
        inx
        bra @we
@wd:    stx DSE_
@as:    cpx DSLN_
        bcs @ad
        LDALX DSUP_
        and #$00FF
        cmp #' '
        bne @ad
        inx
        bra @as
@ad:    stx DSA_
        lda DSE_
        sec
        sbc DSI_
        sta DSCL_
        lda #pro_cmds
        jsr x4_kb
        stz DSCI_
@cl:    lda [LP2]
        and #$00FF
        bne @c0
        lda #DS_PSYN
        jmp d_msg
@c0:    sta DST_
        cmp DSCL_
        bne @nx
        ldy #1
        ldx DSI_
@cc:    lda [LP2],y
        EORLX DSUP_
        and #$00FF
        bne @nx
        inx
        iny
        dec DST_
        bne @cc
        lda DSCI_
        asl
        tax
        jmp (pro_jt,x)
@nx:    lda [LP2]
        and #$00FF
        sec
        adc LP2
        sta LP2
        inc DSCI_
        bra @cl
pro_cmds:
        .byte 3,"CAT",7,"CATALOG",6,"PREFIX",3,"BYE",4,"EXIT",4,"HELP",1,"?",5,"MSDOS",4,"HOME",0
pro_jt: .addr p_cat, p_cat, p_prefix, d_exit, d_exit, p_help, p_help, p_msdos, d_cls

p_help: lda #DS_PHELP
        jmp d_msg
p_msdos:
        stz DSPRO_
        lda #DS_BANNER
        jmp d_msg

; Praefix: "/VOL/ORDNER/"
p_prefix:
        ldx DSA_
        cpx DSLN_
        bcc p_setp
p_showp:
        ldx #0
@l:     cpx DSPATH_
        bcs @e
        lda DSPATH_+2,x
        and #$00FF
        cmp #':'
        bne @p
        lda #'/'
@p:     phx
        jsr x4_put
        plx
        inx
        bra @l
@e:     lda #'/'
        jsr x4_put
        jmp x4_nl
p_setp: jsr p_mkarg
        jsr d_ftype
        bcs @bad
        cmp #$000F
        bne @bad
        ldx #0                  ; uebernehmen, Volume-Teil neu bestimmen
@cp:    lda DSARG_,x
        sta DSPATH_,x
        inx
        inx
        cpx #82
        bcc @cp
        ldx #1
@r:     cpx DSPATH_
        bcs @rs
        lda DSPATH_+2,x
        and #$00FF
        cmp #':'
        beq @rs
        inx
        bra @r
@rs:    stx DSROOT_
        rts
@bad:   lda #DS_PPATH
        jmp d_msg

; Argument ab DSA_ (ProDOS-Pfad) -> DSARG_ (GS/OS-Pfad)
; "/VOL/X" absolut, sonst relativ zum Praefix; "/" am Ende weg
p_mkarg:
        lda #DSUP_              ; [LP2] = DSUP_ (Bank X4)
        jsr x4_kb
        ldx DSA_
        LDALX DSUP_
        and #$00FF
        cmp #'/'
        bne @rel
        stz DST_                ; absolut
        bra @go
@rel:   lda DSPATH_
        sta DST_
@go:    ldx #0
        sep #$20
@c:     cpx DST_
        bcs @c2
        lda DSPATH_+2,x
        sta DSARG_+2,x
        inx
        bra @c
@c2:    ldy DSA_
        lda [LP2],y
        cmp #'/'
        beq @c3
        lda #':'
        sta DSARG_+2,x
        inx
@c3:    cpy DSLN_
        bcs @e
        lda [LP2],y
        cmp #' '
        beq @e
        cmp #'/'
        bne @s
        lda #':'
@s:     sta DSARG_+2,x
        inx
        iny
        cpx #78
        bcc @c3
@e:     dex
        lda DSARG_+2,x
        cmp #':'
        beq @e2
        inx
@e2:    rep #$20
        stx DSARG_
        rts

; -PROGRAMM: SYS, S16, EXE starten (zurueck zu GS/OS95 danach)
p_run:  ldx DSA_
        cpx DSLN_
        bcc @a
        lda #DS_PSYN
        jmp d_msg
@a:     jsr p_mkarg
        jsr d_ftype
        bcc @t
        lda #DS_PPATH
        jmp d_msg
@t:     cmp #$00FF
        beq @go
        cmp #$00B3
        beq @go
        cmp #$00B5
        beq @go
        lda #DS_PTYPE
        jmp d_msg
@go:    ldx #0
@cp:    lda DSARG_,x
        sta launchbuf,x
        inx
        inx
        cpx #80
        bcc @cp
        CALL launch
        rts

; CAT
p_cat:  jsr x4_nl
        jsr p_showp
        lda #DS_PHDR
        jsr d_msg
        lda #DSPATH_
        jsr d_open
        bcc @ok
        lda #DS_PPATH
        jmp d_msg
@ok:    stz DSCNT_
        lda #3
        sta DSMODE_
        jmp d_cont

; ein Eintrag (aus d_cont, DSMODE_ = 3). C=1 am Ende
p_cstep:
        lda #11
        sta DSPB_
        lda DSREF_
        sta DSPB_+2
        stz DSPB_+4
        lda #1
        sta DSPB_+6
        sta DSPB_+8
        lda #DSRES_
        sta DSPB_+10
        lda MYBANK
        sta DSPB_+12
        lda #36
        sta DSRES_
        lda #$201C              ; GetDirEntry
        ldx #DSPB_
        jsr d_gs
        bcc @ok
        sec
        rts
@ok:    lda #' '
        jsr x4_put
        ldx #0
@n:     cpx DSRES_+2
        bcs @ne
        cpx #15
        bcs @ne
        lda DSRES_+4,x
        and #$00FF
        jsr d_upc
        phx
        jsr x4_put
        plx
        inx
        bra @n
@ne:    txa
        eor #$FFFF
        sec
        adc #16
        jsr d_spc
        lda DSPB_+16            ; Typ
        and #$00FF
        jsr p_typ
        lda DSPB_+22            ; Bloecke
        sta DSN_
        stz DSN_+2
        lda #8
        jsr d_num
        lda #2
        jsr d_spc
        lda DSPB_+38            ; Tag (ab 0), Monat (ab 0)
        and #$00FF
        inc a
        jsr d_2d
        lda #'-'
        jsr x4_put
        lda DSPB_+39
        and #$00FF
        cmp #12
        bcc @m
        lda #0
@m:     sta DST3_
        asl
        clc
        adc DST3_
        sta DST3_
        lda #DS_PMON
        jsr p_str
        ldy DST3_
        jsr p_3
        lda #'-'
        jsr x4_put
        lda DSPB_+37            ; Jahr - 1900
        and #$00FF
@y:     cmp #100
        bcc @y2
        sbc #100
        bra @y
@y2:    jsr d_2d
        inc DSCNT_
        jsr d_nl
        clc
        rts
; Typ A als drei Buchstaben (oder $xx)
p_typ:  sta DST3_
        ldx #0
@l:     cpx #p_tce-p_tc
        bcs @hx
        TBL p_tc
        and #$00FF
        cmp DST3_
        beq @f
        inx
        bra @l
@f:     txa
        sta DST3_
        asl
        clc
        adc DST3_
        sta DST3_
        lda #DS_PTYPS
        jsr p_str
        ldy DST3_
        jsr p_3
        lda #' '
        jmp x4_put
@hx:    lda #'$'
        jsr x4_put
        lda DST3_
        jsr p_hex2
        lda #' '
        jmp x4_put
p_hex2: pha
        lsr
        lsr
        lsr
        lsr
        jsr @d
        pla
@d:     and #$000F
        cmp #10
        bcc @n
        adc #6
@n:     adc #'0'
        jmp x4_put
p_tc:   .byte $01,$06,$0F,$04,$FC,$FD,$FF,$B3,$B5,$C1,$C0,$B0,$B8,$B9,$BA,$C8,$FA,$F0,$1A,$19,$1B,$EF
p_tce:
; LP2 = Text Nr. A (Deutsch, nur Zeichen ab 1)
p_str:  asl
        tax
        TBL ds_de
        jmp x4_kb
; drei Zeichen ab [LP2]+1+Y ausgeben
p_3:    iny
        ldx #3
@l:     lda [LP2],y
        and #$00FF
        phx
        phy
        jsr x4_put
        ply
        plx
        iny
        dex
        bne @l
        rts

; Ende von CAT: Bloecke frei / belegt / gesamt
p_cfin: lda #1                  ; GetDevNumber(Volume)
        sta DSPB_
        ldx DSROOT_
        stx DSARG_
@c:     dex
        bmi @c2
        lda DSPATH_+2,x
        sta DSARG_+2,x
        bra @c
@c2:    lda #DSARG_
        sta DSPB_+2
        lda MYBANK
        sta DSPB_+4
        lda #2
        sta DSPB_
        lda #$2020
        ldx #DSPB_
        jsr d_gs
        bcc *+5
        jmp @r
        lda DSPB_+6             ; DInfo -> Geraetename
        sta DSPB_+2
        lda #DSRES_
        sta DSPB_+4
        lda MYBANK
        sta DSPB_+6
        lda #36
        sta DSRES_
        lda #2
        sta DSPB_
        lda #$202C
        ldx #DSPB_
        jsr d_gs
        bcc *+5
        jmp @r
        lda #4                  ; Volume(Geraet)
        sta DSPB_
        lda #DSRES_+2
        sta DSPB_+2
        lda MYBANK
        sta DSPB_+4
        phk
        phk
        pla
        and #$00FF
        sta DSPB_+8
        lda #DSBUF_
        sta DSPB_+6
        lda #64
        STAL DSBUF_
        lda #$2008
        ldx #DSPB_
        jsr d_gs
        bcs @r
        lda #DS_PFREE
        jsr d_msg
        lda DSPB_+14
        sta DSN_
        lda DSPB_+16
        sta DSN_+2
        lda #6
        jsr d_num
        lda #DS_PUSED
        jsr d_msg
        lda DSPB_+10
        sec
        sbc DSPB_+14
        sta DSN_
        lda DSPB_+12
        sbc DSPB_+16
        sta DSN_+2
        lda #6
        jsr d_num
        lda #DS_PTOT
        jsr d_msg
        lda DSPB_+10
        sta DSN_
        lda DSPB_+12
        sta DSN_+2
        lda #6
        jsr d_num
        jsr x4_nl
@r:     rts
