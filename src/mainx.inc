; Aus der Hauptbank verschobene Fenster (tools/movefar.py), Bank X7

; ---- aus app.s ----
xf_mf_wc_quit:  jsr mf_wc_quit
        rtl
xf_mf_wc_lies:  jsr mf_wc_lies
        rtl
xf_mf_wc_info:  jsr mf_wc_info
        rtl
xf_mf_okbtn:  jsr mf_okbtn
        rtl
mf_wc_quit:
        ICON WX+14,WY+28,i_comp
        TEXT WX+40,WY+32,t_q1,BLACK
        BUTTON WX+60,WY+50,120,15
        TEXTC WX+120,WY+54,t_bshut,BLACK
        BUTTON WX+60,WY+70,120,15
        TEXTC WX+120,WY+74,t_brest,BLACK
        BUTTON WX+60,WY+90,120,15
        TEXTC WX+120,WY+94,t_bfind,BLACK
        BUTTON WX+WW-72,WY+WH-26,62,15
        TEXTC WX+WW-41,WY+WH-22,t_abbr,BLACK
        jmp dm_qwarn            ; RAM-Laufwerk: Hinweis (dm.inc)
mf_wc_lies:
        TEXT WX+7,WY+18,t_menubar,BLACK
        SUNKEN WX+4,WY+28,WW-8,WH-32
        FILL WX+6,WY+30,WW-12,WH-36,WHITE
        lda #BLACK
        CALL setcolor
        lda #WY+33
        sta IY
        ldx #0
@l:     phx
        lda LANG
        beq @nde
        lda note_tab_en,x
        bra @nst
@nde:   lda note_tab,x
@nst:
        beq @skip
        sta SPR
        lda #WX+9
        sta SX
        lda IY
        sta SY
        CALL blit1
@skip:  lda IY
        clc
        adc #10
        sta IY
        plx
        inx
        inx
        cpx #NOTE_LINES*2
        bcc @l
        rts
mf_wc_info:
        ICON WX+14,WY+26,i_comp
        TEXT WX+40,WY+28,t_i1,BLACK
        TEXT WX+40,WY+44,t_i2,BLACK
        TEXT WX+40,WY+56,t_i3,BLACK
        FILL WX+40,WY+72,WW-52,1,DKGRAY
        FILL WX+40,WY+73,WW-52,1,WHITE
        TEXT WX+40,WY+82,t_i4,BLACK
        TEXT WX+40,WY+94,t_i5,BLACK
mf_okbtn:  BUTTON WX+WW/2-28,WY+WH-26,56,15
        DEFBTN
        TEXTC WX+WW/2,WY+WH-22,t_ok,BLACK
        rts

; ---- aus desk.s ----
xf_mf_wc_access:  jsr mf_wc_access
        rtl
xf_mf_access_click:  jsr mf_access_click
        rtl
xf_mf_access_key:  jsr mf_access_key
        rtl
mf_wc_access:
        ICON WX+14,WY+24,i_sys
        TEXT WX+40,WY+28,t_acc1,BLACK
        SUNKEN WX+8,ACCY-2,WW-16,WH-ACCY+WY-30
        FILL WX+10,ACCY,WW-20,WH-ACCY+WY-34,WHITE
        lda NDAN
        bne @l0
        TEXT WX+14,ACCY+4,t_acc0,BLACK
        jmp @btn
@l0:    stz NDAI
        lda #ACCY+3
        sta IY
@l:     lda NDAI
        cmp NDAN
        bcc *+5
        jmp @btn
        cmp #ACCROWS
        bcc *+5
        jmp @btn
        ; kleines Symbol (Raute) und Name
        lda #WX+14
        sta RX
        lda IY
        clc
        adc #2
        sta RY
        lda #4
        sta RW
        sta RH
        lda #NAVY
        CALL setcolor
        CALL fillrect
        lda #WX+24
        sta SX
        lda IY
        sta SY
        lda NDAI
        asl
        asl
        asl
        asl
        asl
        tax
        clc
        adc #ndanames+1
        sta STRP
        lda ndanames,x
        and #$00FF
        sta STRN
        lda NDAI
        cmp ACCSEL
        bne @ns
        lda #WX+22
        sta RX
        lda IY
        dec a
        sta RY
        lda #WW-34
        sta RW
        lda #10
        sta RH
        lda #NAVY
        CALL setcolor
        CALL fillrect
        lda #WHITE
        bra @sc
@ns:    lda #BLACK
@sc:    CALL setcolor
        CALL drawstr
        lda IY
        clc
        adc #ACCRH
        sta IY
        inc NDAI
        jmp @l
@btn:   BUTTON WX+WW-72,WY+WH-26,62,15
        TEXTC WX+WW-41,WY+WH-22,t_abbr,BLACK
        rts

mf_access_click:
        HIT WX+WW-72,WY+WH-26,62,15
        bcc @n
        CALL close_win
        rts
@n:     HIT WX+10,ACCY,WW-20,ACCROWS*ACCRH
        bcs @in
        rts
@in:    CALL lmy
        sec
        sbc #ACCY
        ldx #0
@dv:    cmp #ACCRH
        bcc @dd
        sbc #ACCRH
        inx
        bra @dv
@dd:    txa
        cmp NDAN
        bcs @dx
        CALL access_go
        rts
@dx:    rts

; Tasten im Zubehoer-Fenster: Pfeile, Eingabe, Escape
mf_access_key:
        lda KEYC
        cmp #$1B
        bne @k1
        CALL close_win
        rts
@k1:    cmp #$0A
        bne @k2
        lda ACCSEL
        inc a
        cmp NDAN
        bcc @set
        cmp #ACCROWS
        bcc @set
        lda #0
        bra @set
@k2:    cmp #$0B
        bne @k3
        lda ACCSEL
        dec a
        bpl @set
        lda NDAN
        dec a
        bmi @r
        bra @set
@k3:    cmp #$0D
        bne @r
        lda ACCSEL
        bmi @r
        cmp NDAN
        bcs @r
        CALL access_go
        rts
@set:   cmp NDAN
        bcs @r
        sta ACCSEL
        CALL redraw_win
        rts
@r:     rts


; ---- aus finder.s ----
xf_mf_wc_props:  jsr mf_wc_props
        rtl
mf_wc_props:
        JSLF xf_ptd_strip        ; 2.1.83: Registerkarten (pt.inc)
        JSLF xf_ptd_isdet
        bcc @gen
        JSLF xf_ptd_draw
        jsr mf_okbtn
        rts
@gen:   lda SEL2
        CALL entep
        lda [EP]
        CALL type_icon
        sta SPR
        lda #WX+14
        sta SX
        lda #WY+28
        sta SY
        CALL blit4
        TEXT WX+40,WY+32,p_name,BLACK
        CALL ep_nm
        ldy #2
        lda [EP],y
        and #$00FF
        sta STRN
        lda #WX+100
        sta SX
        lda #WY+32
        sta SY
        CALL drawstr
        TEXT WX+40,WY+46,p_type,BLACK
        ; Typbeschreibung
        lda [EP]
        CALL type_icon
        lda TYPN
        sta SPR
@tt:    lda #WX+100
        sta SX
        lda #WY+46
        sta SY
        CALL blit1
        ; ($XX), nicht bei Laufwerken
        lda [EP]
        cmp #$0100
        bcc @hx
        jmp @nosz
@hx:    lda SX
        clc
        adc W
        adc #6
        sta SX
        lda #'$'
        CALL putch
        lda [EP]
        and #$00FF
        CALL puthex2
        ; Groesse (nur Dateien)
        lda [EP]
        cmp #$000F
        beq @nosz
        cmp #$0100
        bcc *+5
        jmp @nosz
        TEXT WX+40,WY+60,p_size,BLACK
        lda #WX+100
        sta SX
        lda #WY+60
        sta SY
        lda gfi_pb+36
        sta NUMLO
        lda gfi_pb+38
        sta NUMHI
        CALL putdec32
        LSPR p_bytes
        CALL blit1
@nosz:  lda [EP]                ; Laufwerk ohne Datentraeger: kein Datum
        cmp #$0101
        bcc @dt
        jmp @nodt
@dt:    ; Aenderungsdatum
        TEXT WX+40,WY+74,p_mod,BLACK
        lda #WX+100
        sta SX
        lda #WY+74
        sta SY
        lda gfi_pb+28           ; Tag (0-basiert) / Monat (0-basiert)
        and #$00FF
        inc a
        CALL put2dec
        lda #'.'
        CALL putch
        lda gfi_pb+29
        and #$00FF
        inc a
        CALL put2dec
        lda #'.'
        CALL putch
        lda gfi_pb+27           ; Jahr seit 1900
        and #$00FF
        clc
        adc #1900
        sta NUMLO
        stz NUMHI
        CALL putdec32
        lda #' '
        CALL putch
        lda #' '
        CALL putch
        lda gfi_pb+26           ; Stunde
        and #$00FF
        CALL put2dec
        lda #':'
        CALL putch
        lda gfi_pb+25           ; Minute
        and #$00FF
        CALL put2dec
@nodt:  JSLF xf_props_lock_draw
        JSLF xf_props_type_draw
        JSLF xf_pv_draw
        jsr mf_okbtn
        rts

; Zeichen A an SX,SY

; ---- aus finder.s ----
xf_mf_wc_confirm:  jsr mf_wc_confirm
        rtl
xf_mf_confirm_btns:  jsr mf_confirm_btns
        rtl
xf_mf_confirm_click:  jsr mf_confirm_click
        rtl
mf_wc_confirm:
        lda CONFACT
        cmp #6
        bne @c6
        JSLF xf_wc_sys
        rts
@c6:    cmp #5
        bne @c5
        JSLF xf_wc_dcopy
        rts
@c5:    cmp #4
        bne @c0
        ICON WX+14,WY+30,i_hdd
        TEXT WX+40,WY+34,t_cerase,BLACK
        TEXT WX+40,WY+46,t_cerase2,BLACK
        jmp mf_confirm_btns
@c0:    ICON WX+14,WY+30,i_bin
        lda CONFACT
        cmp #3
        bne @c1
        TEXT WX+40,WY+34,t_cempty,BLACK
        jmp mf_confirm_btns
@c1:    cmp #1
        bne @c2
        TEXT WX+40,WY+34,t_cbin,BLACK
        bra @nm
@c2:    TEXT WX+40,WY+34,t_cdel,BLACK
@nm:    lda MSELN
        beq @nm1
        lda #WX+40
        sta SX
        lda #WY+46
        sta SY
        lda #BLACK
        CALL setcolor
        lda MSELN
        CALL drawnum
        LSPR t_nobj
        CALL blit1
        jmp mf_confirm_btns
@nm1:   lda SEL2
        CALL entep
        CALL ep_nm
        ldy #2
        lda [EP],y
        and #$00FF
        sta STRN
        lda #WX+40
        sta SX
        lda #WY+50
        sta SY
        lda #NAVY
        CALL setcolor
        CALL drawstr
@btn:
mf_confirm_btns:
        BUTTON WX+WW-136,WY+WH-26,56,15
        DEFBTN
        TEXTC WX+WW-108,WY+WH-22,t_yes,BLACK
        BUTTON WX+WW-72,WY+WH-26,62,15
        TEXTC WX+WW-41,WY+WH-22,t_no,BLACK
        rts

mf_confirm_click:
        HIT WX+WW-136,WY+WH-26,56,15
        bcc @n
        CALL confirm_yes
        rts
@n:     HIT WX+WW-72,WY+WH-26,62,15
        bcc @r
        CALL confirm_no
        rts
@r:     rts

; "Nein": beim Systemordner trotzdem ablegen (nicht einsortiert)
