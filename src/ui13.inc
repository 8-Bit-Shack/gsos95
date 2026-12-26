; ================================================================
; GS/OS95 2.4.12: Programme der Bank X13 - Fensterarten 84..88.
; g9.inc (X5) leitet Zeichnen, Klick und Taste hierher (u13_draw ...).
; ================================================================
U13K0  = 84
xf_u13_draw:
        lda WIN
        sec
        sbc #U13K0
        asl
        tax
        jsr (u13_dt,x)
        rtl
xf_u13_click:
        lda WIN
        sec
        sbc #U13K0
        asl
        tax
        jsr (u13_ct,x)
        rtl
xf_u13_key:
        lda WIN
        sec
        sbc #U13K0
        asl
        tax
        jsr (u13_kt,x)
        rtl
u13_dt: .addr ko_draw, hg_draw, td_draw, kv_draw, uh_draw, ly_draw, mj_draw, kk_draw, hw_draw
u13_ct: .addr ko_click, hg_click, td_click, kv_click, uh_click, ly_click, mj_click, kk_click, hw_click
u13_kt: .addr ko_key, hg_key, td_key, kv_key, uh_key, ly_key, mj_key, kk_key, hw_key
; aus xf_ui_tick (ui12.inc)
xf_u13_tick:
        lda VTON                ; 2.4.12: nichts zeichnen, solange ein Menue offen ist (sonst
        ora SHUT                ; malt das Fenster seine Raender ueber das Startmenue)
        ora MENU
        beq *+3
        rtl
        jsr uh_tick
        jsr ly_tick
        jsr hw_tick
        rtl
u13_esc0:
        jsr u13_esc
        rts
; Esc schliesst (fuer alle)
u13_esc:
        lda KEYC
        and #$00FF
        cmp #$1B
        bne @n
        jsr yD_close
        sec
        rts
@n:     clc
        rts
; Uhrzeit -> QKT (Sekunde, Minute, Stunde ...)
QKT:    .res 8
uh_time:
        pha
        pha
        pha
        pha
        TOOL $0D03
        pla
        STAL QKT
        pla
        STAL QKT+2
        pla
        STAL QKT+4
        pla
        STAL QKT+6
        rts
; ---------- Datei lesen/schreiben: C3P Pfad, C3B Puffer, C3L Laenge (wie cf_load in ui12.inc) ----------
C3P:    .res 2
C3B:    .res 2
C3L:    .res 2
c3_ptr: cmp #0
        bne @back
        phk
        phk
        pla
        and #$00FF
        sta wcr_pb+4
        sta wop_pb+6
        sta wrw_pb+6
        LDAL C3P
        sta wcr_pb+2
        sta wop_pb+4
        LDAL C3B
        sta wrw_pb+4
        LDAL C3L
        sta wrw_pb+8
        rts
@back:  lda MYBANK
        sta wcr_pb+4
        sta wop_pb+6
        sta wrw_pb+6
        lda #wpath
        sta wcr_pb+2
        sta wop_pb+4
        lda #winbuf
        sta wrw_pb+4
        rts
c3_load:
        lda #0
        jsr c3_ptr
        GSOS $2010,wop_pb
        bcs @r
        lda wop_pb+2
        sta wrw_pb+2
        sta wcl_pb+2
        GSOS $2012,wrw_pb       ; Read
        GSOS $2014,wcl_pb
@r:     lda #1
        jmp c3_ptr
c3_save:
        lda #0
        jsr c3_ptr
        GSOS $2001,wcr_pb       ; Create (Fehler egal)
        GSOS $2010,wop_pb
        bcs @r
        lda wop_pb+2
        sta wrw_pb+2
        sta wcl_pb+2
        GSOS $2013,wrw_pb       ; Write
        GSOS $2014,wcl_pb
@r:     lda #1
        jmp c3_ptr

; ================================================================
; 2.4.12: Sokoban (Art 84). Zehn mal acht Felder, fuenf Level (alle mit einem
; Loeser geprueft, tneu4.py). Feld: Bit 0 Wand, 1 Ziel, 2 Kiste. Pfeile schieben,
; U nimmt einen Zug zurueck, R von vorn, N/P naechstes/voriges Level.
; ================================================================
KOKIND = 84
KO_W   = 168
KO_H   = 142
KO_X   = WX+14
KO_Y   = WY+18
KO_NL  = 5
OKB:    .res 82
OKU:    .res 82
OKP:    .word 0
OKUP:   .word 0
OKUM:   .word 0
OKL:    .word 0
OKM:    .word 0
OKW:    .word 0
OKI:    .word 0
OKD:    .word 0
OKN:    .word 0
OKT:    .word 0
ko_lv:
        .byte 1,1,1,1,1,1,1,1,1,1
        .byte 1,0,0,0,0,0,0,0,0,1
        .byte 1,0,8,0,4,0,0,2,0,1
        .byte 1,0,0,0,0,0,0,0,0,1
        .byte 1,0,0,0,4,0,0,2,0,1
        .byte 1,0,0,0,0,0,0,0,0,1
        .byte 1,0,0,0,0,0,0,0,0,1
        .byte 1,1,1,1,1,1,1,1,1,1
        .byte 1,1,1,1,1,1,1,1,1,1
        .byte 1,0,0,0,1,1,0,0,0,1
        .byte 1,0,4,0,0,0,0,4,0,1
        .byte 1,0,2,1,0,0,1,2,0,1
        .byte 1,0,2,1,0,0,1,2,0,1
        .byte 1,0,4,0,0,8,0,4,0,1
        .byte 1,0,0,0,1,1,0,0,0,1
        .byte 1,1,1,1,1,1,1,1,1,1
        .byte 1,1,1,1,1,1,1,1,1,1
        .byte 1,0,0,1,1,0,0,0,0,1
        .byte 1,0,0,4,0,0,2,0,0,1
        .byte 1,0,8,1,4,0,1,2,0,1
        .byte 1,0,0,4,0,0,2,0,0,1
        .byte 1,0,0,1,1,0,0,0,0,1
        .byte 1,0,0,0,0,0,0,0,0,1
        .byte 1,1,1,1,1,1,1,1,1,1
        .byte 1,1,1,1,1,1,1,1,1,1
        .byte 1,0,0,2,0,0,1,0,0,1
        .byte 1,0,4,1,4,0,1,0,0,1
        .byte 1,0,0,2,0,0,0,0,0,1
        .byte 1,1,0,1,0,1,1,4,0,1
        .byte 1,0,8,0,0,2,0,4,0,1
        .byte 1,0,0,0,0,1,2,0,0,1
        .byte 1,1,1,1,1,1,1,1,1,1
        .byte 1,1,1,1,1,1,1,1,1,1
        .byte 1,0,0,0,1,0,0,0,0,1
        .byte 1,0,4,0,1,0,2,2,0,1
        .byte 1,0,0,4,0,0,2,0,0,1
        .byte 1,0,0,4,1,1,1,0,0,1
        .byte 1,0,0,8,0,0,0,0,0,1
        .byte 1,0,0,0,0,0,0,0,0,1
        .byte 1,1,1,1,1,1,1,1,1,1
ko_open:
        jsr ko_load
        lda #KOKIND
        ldx #KO_W
        ldy #KO_H
        jmp yD_open
ko_load:
        lda #0
        STAL OKM
        STAL OKW
        STAL OKUM
        LDAL OKL
        ldx #80
        CALL gmul
        STAL OKI
        ldx #0
@c:     phx
        LDAL OKI
        tax
        LDALX ko_lv
        and #$00FF
        plx
        bit #8
        beq @n
        txa
        STAL OKP
        lda #0
@n:     sep #$20
        STALX OKB
        rep #$20
        LDAL OKI
        inc a
        STAL OKI
        inx
        cpx #80
        bcc @c
        rts
ko_key: jsr u13_esc
        bcc *+3
        rts
        lda KEYC
        and #$00FF
        cmp #$08
        bne @k1
        lda #$FFFF
        jmp ko_mv
@k1:    cmp #$15
        bne @k2
        lda #1
        jmp ko_mv
@k2:    cmp #$0B
        bne @k3
        lda #$FFF6
        jmp ko_mv
@k3:    cmp #$0A
        bne @k4
        lda #10
        jmp ko_mv
@k4:    and #$00DF
        cmp #'R'
        bne @k5
@re:    jsr ko_load
        jmp @rd
@k5:    cmp #'N'
        bne @k6
        LDAL OKL
        inc a
        cmp #KO_NL
        bcc *+5
        lda #0
        STAL OKL
        bra @re
@k6:    cmp #'P'
        bne @k7
        LDAL OKL
        bne *+5
        lda #KO_NL
        dec a
        STAL OKL
        bra @re
@k7:    cmp #'U'
        bne @r
        LDAL OKUM
        beq @r
        ldx #78
@u:     LDALX OKU
        STALX OKB
        dex
        dex
        bpl @u
        LDAL OKUP
        STAL OKP
        lda #0
        STAL OKUM
        STAL OKW
        LDAL OKM
        dec a
        STAL OKM
@rd:    CALL redraw_win
@r:     rts
; Schritt um A (-1, 1, -10, 10)
ko_mv:  STAL OKD
        LDAL OKW
        beq *+3
        rts
        LDAL OKP
        clc
        ADCL OKD
        STAL OKN
        tax
        LDALX OKB
        and #$00FF
        STAL OKI
        bit #1
        beq *+3
        rts
        bit #4
        beq @go
        LDAL OKN
        clc
        ADCL OKD
        tax
        LDALX OKB
        bit #5
        beq *+3
        rts
        phx
        jsr ko_sv
        plx
        LDALX OKB
        ora #4
        sep #$20
        STALX OKB
        rep #$20
        LDAL OKN
        tax
        LDALX OKB
        and #$FFFB
        sep #$20
        STALX OKB
        rep #$20
        bra @mv
@go:    jsr ko_sv
@mv:    LDAL OKN
        STAL OKP
        LDAL OKM
        inc a
        STAL OKM
        ldx #0
@w:     LDALX OKB
        and #6
        cmp #2
        beq @nw
        inx
        cpx #80
        bcc @w
        lda #1
        STAL OKW
@nw:    CALL redraw_win         ; (einzelne Felder direkt zeichnen geht am echten System nicht sicher)
        rts
ko_sv:  ldx #78
@l:     LDALX OKB
        STALX OKU
        dex
        dex
        bpl @l
        LDAL OKP
        STAL OKUP
        lda #1
        STAL OKUM
        rts
; Feld OKI -> RX..RH
ko_rc:  LDAL OKI
        ldx #10
        CALL gdiv
        pha
        lda GMR
        ldx #14
        CALL gmul
        clc
        adc #KO_X
        sta RX
        pla
        ldx #12
        CALL gmul
        clc
        adc #KO_Y
        sta RY
        lda #14
        sta RW
        lda #12
        sta RH
        rts
; Feld A zeichnen
ko_cell:
        STAL OKI
        jsr ko_rc
        LDAL OKI
        tax
        LDALX OKB
        and #$00FF
        STAL OKT
        bit #1
        beq @f
        lda #DKGRAY
        jsr yD_fill
        lda #GRAY
        sta C1
        lda #BLACK
        sta C2
        CALL bevel
        rts
@f:     lda #GRAY
        jsr yD_fill
        LDAL OKT
        bit #2
        beq @g
        jsr ko_rc
        lda RX
        clc
        adc #5
        sta RX
        lda RY
        clc
        adc #4
        sta RY
        lda #4
        sta RW
        sta RH
        lda #BLACK
        jsr yD_fill
@g:     LDAL OKT
        bit #4
        beq @p
        jsr ko_rc
        inc RX
        inc RY
        lda #12
        sta RW
        lda #10
        sta RH
        LDAL OKT
        bit #2
        beq *+7
        lda #YELLOW
        bra *+5
        lda #ORANGE
        jsr yD_fill
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        CALL bevel
@p:     LDAL OKI
        CMPL OKP
        bne @r
        jsr ko_rc
        lda RX
        clc
        adc #4
        sta RX
        lda RY
        clc
        adc #2
        sta RY
        lda #6
        sta RW
        lda #8
        sta RH
        lda #NAVY
        jsr yD_fill
        lda RX
        inc a
        sta RX
        inc RY
        lda #4
        sta RW
        lda #2
        sta RH
        lda #WHITE
        jsr yD_fill
@r:     rts
ko_stat:
        lda #WX+6
        sta RX
        lda #WY+116
        sta RY
        lda #KO_W-12
        sta RW
        lda #10
        sta RH
        lda #GRAY
        jsr yD_fill
        lda #WX+8
        sta SX
        lda #WY+117
        sta SY
        jsr uD_clr
        lda #so_tl
        ldx #so_tl_en
        jsr uD_sl
        LDAL OKL
        inc a
        ldx #1
        jsr uD_num
        lda #so_tm
        ldx #so_tm_en
        jsr uD_sl
        LDAL OKM
        ldx #1
        jsr uD_num
        LDAL OKW
        beq @d
        lda #so_tw
        ldx #so_tw_en
        jsr uD_sl
@d:     lda #BLACK
        CALL setcolor
        jmp uD_draw
ko_draw:
        lda #KO_W
        ldx #KO_H
        jsr yD_bg
        lda #0
        STAL OKN
@c:     LDAL OKN
        jsr ko_cell
        LDAL OKN
        inc a
        STAL OKN
        cmp #80
        bcc @c
        jsr ko_stat
        lda #WX+8
        sta SX
        lda #WY+128
        sta SY
        jsr uD_clr
        lda #so_th
        ldx #so_th_en
        jsr uD_sl
        lda #DKGRAY
        CALL setcolor
        jmp uD_draw
ko_click:
        rts

; ================================================================
; 2.4.12: Galgenmaennchen (Art 85). Zwanzig Woerter je Sprache, sieben Fehler.
; ================================================================
HGKIND = 85
HG_W   = 230
HG_H   = 126
HG_NW  = 20
HGC:    .res 14
HGG:    .res 28
HGF:    .word 0
HGST:   .word 0
HGI:    .word 0
HGT:    .word 0
hg_de:
        .byte 8,"COMPUTER"
        .byte 8,"DISKETTE"
        .byte 8,"TASTATUR"
        .byte 10,"BILDSCHIRM"
        .byte 8,"SPEICHER"
        .byte 7,"DRUCKER"
        .byte 7,"FENSTER"
        .byte 8,"PROGRAMM"
        .byte 8,"JOYSTICK"
        .byte 4,"MAUS"
        .byte 5,"APFEL"
        .byte 10,"REGENBOGEN"
        .byte 8,"KASSETTE"
        .byte 7,"MONITOR"
        .byte 8,"LAUFWERK"
        .byte 8,"SCHALTER"
        .byte 7,"PLATINE"
        .byte 5,"MODEM"
        .byte 5,"SPIEL"
        .byte 5,"MUSIK"
hg_en:
        .byte 8,"COMPUTER"
        .byte 8,"KEYBOARD"
        .byte 6,"FLOPPY"
        .byte 7,"MONITOR"
        .byte 6,"MEMORY"
        .byte 7,"PRINTER"
        .byte 6,"WINDOW"
        .byte 7,"PROGRAM"
        .byte 8,"JOYSTICK"
        .byte 5,"MOUSE"
        .byte 5,"APPLE"
        .byte 7,"RAINBOW"
        .byte 8,"CASSETTE"
        .byte 6,"SCREEN"
        .byte 5,"DRIVE"
        .byte 6,"SWITCH"
        .byte 7,"CIRCUIT"
        .byte 5,"MODEM"
        .byte 4,"GAME"
        .byte 5,"MUSIC"
HG_GX = WX+14
HG_GY = WY+22
hg_r:   .word 0, HG_GX, HG_GY+70, 50, 2
        .word 1, HG_GX+10, HG_GY, 2, 70
        .word 2, HG_GX+10, HG_GY, 30, 2
        .word 2, HG_GX+38, HG_GY, 1, 10
        .word 3, HG_GX+34, HG_GY+10, 9, 8
        .word 4, HG_GX+38, HG_GY+18, 2, 22
        .word 5, HG_GX+30, HG_GY+24, 18, 2
        .word 6, HG_GX+35, HG_GY+39, 8, 2
        .word 6, HG_GX+35, HG_GY+40, 2, 16
        .word 7, HG_GX+41, HG_GY+40, 2, 16
        .word $FFFF
hg_mt:  .addr hg_m0, hg_m1, hg_m2
hg_mte: .addr hg_m0_en, hg_m1_en, hg_m2_en
hg_open:
        jsr hg_new
        lda #HGKIND
        ldx #HG_W
        ldy #HG_H
        jmp yD_open
hg_new: lda #0
        STAL HGF
        STAL HGST
        ldx #26
@z:     STALX HGG
        dex
        dex
        bpl @z
        lda #HG_NW
        jsr yD_rndn
        STAL HGI
        ldx #0
        lda LANG
        beq *+5
        ldx #hg_en-hg_de
@s:     LDAL HGI
        beq @cp
        dec a
        STAL HGI
        LDALX hg_de
        and #$00FF
        STAL HGT
        txa
        sec
        ADCL HGT
        tax
        bra @s
@cp:    LDALX hg_de
        and #$00FF
        STAL HGT
        ldy #0
@c:     LDALX hg_de
        phx
        tyx
        sep #$20
        STALX HGC
        rep #$20
        plx
        inx
        iny
        tya
        dec a
        CMPL HGT
        bcc @c
        rts
hg_key: jsr u13_esc
        bcc *+3
        rts
        lda KEYC
        and #$00FF
        cmp #$0D
        bne @k
        jsr hg_new
        jmp @rd
@k:     STAL HGT
        LDAL HGST
        beq *+3
        rts
        LDAL HGT
        and #$00DF
        cmp #'A'
        bcs *+5
        jmp @r
        cmp #'Z'+1
        bcc *+5
        jmp @r
        sec
        sbc #'A'
        tax
        LDALX HGG
        and #$00FF
        beq *+5
        jmp @r
        sep #$20
        lda #1
        STALX HGG
        rep #$20
        txa
        clc
        adc #'A'
        STAL HGT
        LDAL HGC
        and #$00FF
        tay
        ldx #1
        lda #0
        STAL HGI
@f:     LDALX HGC
        and #$00FF
        CMPL HGT
        bne @n
        lda #1
        STAL HGI
@n:     inx
        dey
        bne @f
        LDAL HGI
        bne @hit
        LDAL HGF
        inc a
        STAL HGF
        cmp #7
        bcc @rd
        lda #2
        STAL HGST
        bra @rd
@hit:   LDAL HGC
        and #$00FF
        tay
        ldx #1
@a:     phx
        LDALX HGC
        and #$00FF
        sec
        sbc #'A'
        tax
        LDALX HGG
        plx
        and #$00FF
        beq @rd
        inx
        dey
        bne @a
        lda #1
        STAL HGST
@rd:    CALL redraw_win
@r:     rts
hg_row: STAL HGI
        clc
        adc #13
        STAL HGT
        jsr uD_clr
@l:     LDAL HGI
        tax
        LDALX HGG
        and #$00FF
        beq @sh
        lda #'.'
        bra @pc
@sh:    LDAL HGI
        clc
        adc #'A'
@pc:    jsr uD_ch
        LDAL HGI
        inc a
        STAL HGI
        CMPL HGT
        bcc @l
        lda #DKGRAY
        CALL setcolor
        jmp uD_draw
hg_draw:
        lda #HG_W
        ldx #HG_H
        jsr yD_bg
        ldx #0
@g:     LDALX hg_r
        bmi @ge
        CMPL HGF
        beq @d
        bcs @sk
@d:     LDALX hg_r+2
        sta RX
        LDALX hg_r+4
        sta RY
        LDALX hg_r+6
        sta RW
        LDALX hg_r+8
        sta RH
        phx
        lda #BLACK
        jsr yD_fill
        plx
@sk:    txa
        clc
        adc #10
        tax
        bra @g
@ge:    lda #WX+84
        sta SX
        lda #WY+34
        sta SY
        jsr uD_clr
        lda #1
        STAL HGI
@w:     LDAL HGI
        tax
        LDALX HGC
        and #$00FF
        STAL HGT
        sec
        sbc #'A'
        tax
        LDALX HGG
        and #$00FF
        bne @sh
        LDAL HGST
        cmp #2
        beq @sh
        lda #'_'
        bra @pc
@sh:    LDAL HGT
@pc:    jsr uD_ch
        lda #' '
        jsr uD_ch
        LDAL HGC
        and #$00FF
        CMPL HGI
        beq @we
        LDAL HGI
        inc a
        STAL HGI
        bra @w
@we:    lda #BLACK
        CALL setcolor
        jsr uD_draw
        lda #WX+84
        sta SX
        lda #WY+60
        sta SY
        lda #0
        jsr hg_row
        lda #WX+84
        sta SX
        lda #WY+72
        sta SY
        lda #13
        jsr hg_row
        lda #WX+10
        sta SX
        lda #WY+106
        sta SY
        LDAL HGST
        asl
        tax
        LDALX hg_mt
        pha
        LDALX hg_mte
        tax
        pla
        jmp uD_at
hg_click:
        rts

; ================================================================
; 2.4.12: Aufgaben (Art 86). Zehn Zeilen mit Kaestchen, in *:System:AUFGABEN.DAT.
; Eintrag: 32 Bytes - erledigt, Laenge, 30 Zeichen.
; ================================================================
TDKIND = 86
TD_W   = 214
TD_H   = 152
TD_MAX = 10
TDN:    .word 0
TDD:    .res TD_MAX*32
TDL:    .word 0
TDS:    .word 0
TDE:    .word 0
TDI:    .word 0
TDO:    .word 0
TDT:    .word 0
tdpath: .word 21
        .byte "*:System:AUFGABEN.DAT"
td_set: lda #tdpath
        STAL C3P
        lda #TDN
        STAL C3B
        lda #TD_MAX*32+2
        STAL C3L
        rts
td_open:
        LDAL TDL
        bne @o
        lda #1
        STAL TDL
        jsr td_set
        jsr c3_load
        LDAL TDN
        cmp #TD_MAX+1
        bcc @o
        lda #0
        STAL TDN
@o:     lda #0
        STAL TDE
        STAL TDS
        lda #TDKIND
        ldx #TD_W
        ldy #TD_H
        jmp yD_open
td_sv:  jsr td_set
        jmp c3_save
td_x:   LDAL TDS
td_xa:  asl
        asl
        asl
        asl
        asl
        tax
        rts
td_key: lda KEYC
        and #$00FF
        STAL TDI
        LDAL TDE
        beq *+5
        jmp @edit
        jsr u13_esc
        bcc *+3
        rts
        LDAL TDI
        cmp #$0B
        bne @k1
        LDAL TDS
        beq @r0
        dec a
        STAL TDS
        jmp @rd
@k1:    cmp #$0A
        bne @k2
        LDAL TDS
        inc a
        CMPL TDN
        bcs @r0
        STAL TDS
        jmp @rd
@k2:    cmp #' '
        bne @k3
        jsr td_tgl
        jmp @rd
@k3:    cmp #$0D
        bne @k4
        LDAL TDN
        beq @r0
        lda #1
        STAL TDE
        jmp @rd
@r0:    rts
@k4:    cmp #$7F
        bne @k5
        jsr td_purge
        jsr td_sv
        jmp @rd
@k5:    and #$00DF
        cmp #'N'
        bne @r0
        LDAL TDN
        cmp #TD_MAX
        bcs @r0
        STAL TDS
        inc a
        STAL TDN
        jsr td_x
        ldy #16
        lda #0
@z:     STALX TDD
        inx
        inx
        dey
        bne @z
        lda #1
        STAL TDE
        jmp @rd
@edit:  LDAL TDI
        cmp #$1B
        beq @done
        cmp #$0D
        beq @done
        cmp #$7F
        beq @bs
        cmp #$08
        bne @ch
@bs:    jsr td_x
        LDALX TDD+1
        and #$00FF
        beq @r0
        dec a
        sep #$20
        STALX TDD+1
        rep #$20
        jmp @rd
@ch:    cmp #$20
        bcc @r0
        jsr td_x
        LDALX TDD+1
        and #$00FF
        cmp #30
        bcc *+5
        jmp @r0
        inc a
        sep #$20
        STALX TDD+1
        rep #$20
        STAL TDT
        txa
        clc
        ADCL TDT
        tax
        LDAL TDI
        sep #$20
        STALX TDD+1
        rep #$20
        jmp @rd
@done:  lda #0
        STAL TDE
        jsr td_x                ; leer und der letzte: wieder weg
        LDALX TDD+1
        and #$00FF
        bne @sv
        LDAL TDS
        inc a
        CMPL TDN
        bne @sv
        LDAL TDS
        STAL TDN
        beq @sv
        dec a
        STAL TDS
@sv:    jsr td_sv
@rd:    CALL redraw_win
        rts
; Haken des gewaehlten Eintrags umschalten
td_tgl: LDAL TDN
        beq @r
        jsr td_x
        LDALX TDD
        eor #1
        sep #$20
        STALX TDD
        rep #$20
        jsr td_sv
@r:     rts
; alle erledigten entfernen
td_purge:
        lda #0
        STAL TDI
        STAL TDO
@l:     LDAL TDI
        CMPL TDN
        bcs @e
        jsr td_xa
        LDALX TDD
        and #$0001
        bne @nx
        ldy #16
@c:     LDALX TDD
        pha
        phx
        LDAL TDO
        tax
        lda 3,s
        STALX TDD
        inx
        inx
        txa
        STAL TDO
        plx
        pla
        inx
        inx
        dey
        bne @c
@nx:    LDAL TDI
        inc a
        STAL TDI
        bra @l
@e:     LDAL TDO
        lsr
        lsr
        lsr
        lsr
        lsr
        STAL TDN
        lda #0
        STAL TDS
        rts
; Zeile TDI -> RX..RH
td_row: lda #WX+6
        sta RX
        LDAL TDI
        ldx #11
        CALL gmul
        clc
        adc #WY+19
        sta RY
        lda #TD_W-12
        sta RW
        lda #11
        sta RH
        rts
td_click:
        LDAL TDE
        bne @r
        lda #0
        STAL TDI
@l:     LDAL TDI
        CMPL TDN
        bcs @r
        jsr td_row
        CALL inrect
        bcs @hit
        LDAL TDI
        inc a
        STAL TDI
        bra @l
@r:     rts
@hit:   LDAL TDI
        STAL TDS
        lda #14
        sta RW
        CALL inrect
        bcc @rd
        jsr td_tgl
@rd:    CALL redraw_win
        rts
td_draw:
        lda #TD_W
        ldx #TD_H
        jsr yD_bg
        LDAL TDN
        bne @rows
        lda #WX+10
        sta SX
        lda #WY+22
        sta SY
        lda #td_none
        ldx #td_none_en
        jsr uD_at
        jmp @help
@rows:  lda #0
        STAL TDI
@l:     jsr td_row
        LDAL TDI
        CMPL TDS
        bne @ns
        lda #WHITE
        jsr yD_fill
@ns:    jsr td_row
        inc RX
        inc RX
        inc RY
        LDAL TDI
        jsr td_xa
        LDALX TDD
        and #$0001
        jsr yD_chk
        jsr td_row
        lda RX
        clc
        adc #16
        sta SX
        lda RY
        inc a
        inc a
        sta SY
        jsr uD_clr
        LDAL TDI
        jsr td_xa
        LDALX TDD+1
        and #$00FF
        STAL TDT
@t:     LDAL TDT
        beq @te
        dec a
        STAL TDT
        inx
        phx
        LDALX TDD+1
        jsr uD_ch
        plx
        bra @t
@te:    LDAL TDE
        beq @col
        LDAL TDI
        CMPL TDS
        bne @col
        lda #'_'
        jsr uD_ch
@col:   LDAL TDI
        jsr td_xa
        LDALX TDD
        and #$0001
        beq *+7
        lda #DKGRAY
        bra *+5
        lda #BLACK
        CALL setcolor
        jsr uD_draw
        LDAL TDI
        inc a
        STAL TDI
        CMPL TDN
        bcs *+5
        jmp @l
@help:  lda #WX+8
        sta SX
        lda #WY+TD_H-28
        sta SY
        LDAL TDE
        bne @he
        lda #td_hl
        ldx #td_hl_en
        jsr uD_at
        lda #WX+8
        sta SX
        lda #WY+TD_H-17
        sta SY
        lda #td_hl2
        ldx #td_hl2_en
        jmp uD_at
@he:    lda #td_he
        ldx #td_he_en
        jmp uD_at

; ================================================================
; 2.4.12: Klavier (Art 87). Eine Oktave; die Toene sind der Systemklang "Ding"
; in dreizehn Tonhoehen (FXFRQ, snd7.inc). Tasten A S D F G H J K weiss,
; W E T Z U schwarz (Y statt Z geht auch), oder mit der Maus.
; ================================================================
KVKIND = 87
KV_W   = 190
KV_H   = 104
KV_X   = WX+15
KV_Y   = WY+22
KVL:    .word $FFFF
KVI:    .word 0
kv_f:   .word 214,227,240,254,270,286,303,321,340,360,381,404,428
kv_wn:  .byte 0,2,4,5,7,9,11,12         ; weisse Tasten -> Halbton
kv_bn:  .byte 1,3,6,8,10                ; schwarze
kv_bx:  .byte 14,34,74,94,114           ; Lage der schwarzen
kv_kc:  .byte "AWSEDFTGZHUJK"           ; Halbton -> Taste
kv_open:
        lda #$FFFF
        STAL KVL
        lda #KVKIND
        ldx #KV_W
        ldy #KV_H
        jmp yD_open
; Halbton A spielen
kv_play:
        STAL KVI
        asl
        tax
        LDALX kv_f
        STAL FXFRQ
        lda #0
        JSLF xf_snd_fx
        LDAL KVI
        CMPL KVL
        beq @r
        STAL KVL
        CALL redraw_win
@r:     rts
kv_key: jsr u13_esc
        bcc *+3
        rts
        lda KEYC
        and #$00DF
        cmp #'Y'
        bne *+5
        lda #'Z'
        STAL KVI
        ldx #0
@l:     LDALX kv_kc
        and #$00FF
        CMPL KVI
        beq @hit
        inx
        cpx #13
        bcc @l
        rts
@hit:   txa
        jmp kv_play
; schwarze Taste X (0..4) -> RX..
kv_br:  LDALX kv_bx
        and #$00FF
        clc
        adc #KV_X
        sta RX
        lda #KV_Y
        sta RY
        lda #12
        sta RW
        lda #30
        sta RH
        rts
; weisse Taste X (0..7)
kv_wr:  txa
        asl
        asl
        STAL KVI
        asl
        asl
        clc
        ADCL KVI                ; * 20
        clc
        adc #KV_X
        sta RX
        lda #KV_Y
        sta RY
        lda #20
        sta RW
        lda #52
        sta RH
        rts
kv_click:
        ldx #0
@b:     phx
        jsr kv_br
        CALL inrect
        plx
        bcs @hb
        inx
        cpx #5
        bcc @b
        ldx #0
@w:     phx
        jsr kv_wr
        CALL inrect
        plx
        bcs @hw
        inx
        cpx #8
        bcc @w
        rts
@hb:    LDALX kv_bn
        and #$00FF
        jmp kv_play
@hw:    LDALX kv_wn
        and #$00FF
        jmp kv_play
kv_draw:
        lda #KV_W
        ldx #KV_H
        jsr yD_bg
        ldx #0
@w2:     phx
        jsr kv_wr
        plx
        phx
        LDALX kv_wn
        and #$00FF
        CMPL KVL
        bne *+7
        lda #YELLOW
        bra *+5
        lda #WHITE
        jsr yD_fill
        lda #BLACK
        sta C1
        sta C2
        CALL bevel
        lda RX
        clc
        adc #7
        sta SX
        lda #KV_Y+40
        sta SY
        jsr uD_clr
        lda 1,s
        tax
        LDALX kv_wn
        and #$00FF
        tax
        LDALX kv_kc
        jsr uD_ch
        lda #DKGRAY
        CALL setcolor
        jsr uD_draw
        plx
        inx
        cpx #8
        bcc @w2
        ldx #0
@b2:     phx
        jsr kv_br
        plx
        phx
        LDALX kv_bn
        and #$00FF
        CMPL KVL
        bne *+7
        lda #ORANGE
        bra *+5
        lda #BLACK
        jsr yD_fill
        lda RX
        clc
        adc #3
        sta SX
        lda #KV_Y+18
        sta SY
        jsr uD_clr
        lda 1,s
        tax
        LDALX kv_bn
        and #$00FF
        tax
        LDALX kv_kc
        jsr uD_ch
        lda #WHITE
        CALL setcolor
        jsr uD_draw
        plx
        inx
        cpx #5
        bcc @b2
        lda #WX+8
        sta SX
        lda #WY+KV_H-22
        sta SY
        lda #pn_th
        ldx #pn_th_en
        jmp uD_at

; ================================================================
; 2.4.12: Uhr (Art 88). Zeiger fuer Stunde und Minute; neu gezeichnet wird jede
; Minute (uh_tick aus xf_ui_tick). Sinus fuer 0..90 Grad in Schritten von 6 Grad.
; Die Bildpunkte sind hoeher als breit, deshalb senkrecht * 5 / 6.
; ================================================================
CKKIND = 88
CK_W   = 112
CK_H   = 116
CK_CX  = WX+52
CK_CY  = WY+62
QKPX:    .word 0
QKRX:    .word 0
QKQX:    .word 0
QKKX:    .word 0
QKAX:    .word 0
QKBX:    .word 0
QKSX:    .word 0
QKEX:    .word 0
QKMX:    .word $FFFF
uh_s:   .word 0,27,53,79,104,128,150,171,190,207,222,234,243,250,255,256
uh_open:
        lda #CKKIND
        ldx #CK_W
        ldy #CK_H
        jmp yD_open
uh_key: jmp u13_esc0
uh_click:
        rts
uh_tick:
        lda WIN
        cmp #CKKIND
        bne @r
        jsr uh_time
        LDAL QKT+1
        and #$00FF
        CMPL QKMX
        beq @r
        CALL redraw_win
@r:     rts
; Punkt: Lage QKPX (0..59), Halbmesser QKRX -> RX, RY
uh_pt:  LDAL QKPX
        ldx #15
        CALL gdiv
        STAL QKQX
        lda GMR
        STAL QKKX
        asl
        tax
        LDALX uh_s
        tax
        LDAL QKRX
        CALL gmul
        xba
        and #$00FF
        STAL QKAX
        lda #15
        sec
        SBCL QKKX
        asl
        tax
        LDALX uh_s
        tax
        LDAL QKRX
        CALL gmul
        xba
        and #$00FF
        STAL QKBX
        LDAL QKQX                ; ungerades Viertel: tauschen
        and #1
        beq @ns
        LDAL QKAX
        pha
        LDAL QKBX
        STAL QKAX
        pla
        STAL QKBX
@ns:    LDAL QKBX                ; senkrecht * 5 / 6
        ldx #5
        CALL gmul
        ldx #6
        CALL gdiv
        STAL QKBX
        LDAL QKQX
        cmp #2
        bcs @xl
        lda #CK_CX
        clc
        ADCL QKAX
        bra @x
@xl:    lda #CK_CX
        sec
        SBCL QKAX
@x:     sta RX
        LDAL QKQX
        beq @yu
        cmp #3
        beq @yu
        lda #CK_CY
        clc
        ADCL QKBX
        bra @y
@yu:    lda #CK_CY
        sec
        SBCL QKBX
@y:     sta RY
        rts
; Zeiger: Lage QKPX, Laenge A, Dicke X
uh_hand:
        STAL QKEX
        txa
        STAL QKSX
        lda #0
        STAL QKRX
@l:     jsr uh_pt
        LDAL QKSX
        sta RW
        sta RH
        lda #BLACK
        CALL setcolor
        CALL fillrect
        LDAL QKRX
        inc a
        inc a
        STAL QKRX
        CMPL QKEX
        bcc @l
        rts
uh_draw:
        lda #CK_W
        ldx #CK_H
        jsr yD_bg
        lda #CK_CX-48
        sta RX
        lda #CK_CY-42
        sta RY
        lda #98
        sta RW
        lda #86
        sta RH
        lda #WHITE
        jsr yD_fill
        jsr yD_sunk
        lda #0                  ; zwoelf Marken
        STAL QKPX
@m:     lda #43
        STAL QKRX
        jsr uh_pt
        lda #2
        sta RW
        sta RH
        lda #NAVY
        CALL setcolor
        CALL fillrect
        LDAL QKPX
        clc
        adc #5
        STAL QKPX
        cmp #60
        bcc @m
        jsr uh_time
        LDAL QKT+1
        and #$00FF
        STAL QKMX
        STAL QKPX
        lda #38
        ldx #2
        jsr uh_hand
        LDAL QKT+2             ; Stunde: (h mod 12) * 5 + Minute / 12
        and #$00FF
        cmp #12
        bcc *+5
        sbc #12
        STAL QKPX
        asl
        asl
        clc
        ADCL QKPX
        STAL QKPX
        LDAL QKMX
        ldx #12
        CALL gdiv
        clc
        ADCL QKPX
        STAL QKPX
        lda #25
        ldx #3
        jmp uh_hand
; ================================================================
; 2.4.12: Labyrinth (Art 89). 15 x 11 Felder; alle Punkte fressen, zwei Verfolger.
; Pfeile lenken (die Richtung wird gemerkt, bis sie frei ist). Die Verfolger setzen
; jeden vierten Schritt aus und waehlen den Weg, der naeher heranfuehrt (manchmal
; einen zufaelligen). Je Schritt werden nur die geaenderten Felder gezeichnet.
; ================================================================
LYKIND = 89
LY_W   = 170
LY_H   = 152
LY_X   = WX+10
LY_Y   = WY+18
LY_P0  = 9*15+7
LY_G0  = 5*15+7
LY_G1  = 1*15+7
LYB:    .res 166
LYP:    .word 0
LYD:    .word $FFFF
LYW:    .word $FFFF
LYG:    .res 4
LYGD:   .res 4
LYSC:   .word 0
LYLV:   .word 3
LYST:   .word 0
LYN:    .word 0
LYT:    .word 0
LYK:    .word 0
LYLVL:  .word 0
LYI:    .word 0
LYC:    .word 0
LYBD:   .word 0
LYBK:   .word 0
LYPX:   .word 0
LYPY:   .word 0
LYTT:   .word 0
LYGI:   .word 0
LYDL:   .res 16
LYDN:   .word 0
LYPART: .word 0
ly_dd:  .word $FFFF, 1, $FFF1, 15
ly_mz:
        .byte 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1
        .byte 1,2,2,2,2,2,2,2,2,2,2,2,2,2,1
        .byte 1,2,1,1,2,1,1,1,1,1,2,1,1,2,1
        .byte 1,2,1,2,2,2,2,2,2,2,2,2,1,2,1
        .byte 1,2,2,2,1,1,2,1,2,1,1,2,2,2,1
        .byte 1,2,1,2,1,2,2,2,2,2,1,2,1,2,1
        .byte 1,2,2,2,1,1,2,1,2,1,1,2,2,2,1
        .byte 1,2,1,2,2,2,2,2,2,2,2,2,1,2,1
        .byte 1,2,1,1,2,1,1,1,1,1,2,1,1,2,1
        .byte 1,2,2,2,2,2,2,2,2,2,2,2,2,2,1
        .byte 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1
ly_rn:  ; Laeufe freier Felder: Spalte, Zeile, Breite
        .byte 1,1,13
        .byte 1,2,1
        .byte 4,2,1
        .byte 10,2,1
        .byte 13,2,1
        .byte 1,3,1
        .byte 3,3,9
        .byte 13,3,1
        .byte 1,4,3
        .byte 6,4,1
        .byte 8,4,1
        .byte 11,4,3
        .byte 1,5,1
        .byte 3,5,1
        .byte 5,5,5
        .byte 11,5,1
        .byte 13,5,1
        .byte 1,6,3
        .byte 6,6,1
        .byte 8,6,1
        .byte 11,6,3
        .byte 1,7,1
        .byte 3,7,9
        .byte 13,7,1
        .byte 1,8,1
        .byte 4,8,1
        .byte 10,8,1
        .byte 13,8,1
        .byte 1,9,13
        .byte $FF
ly_mt:  .addr ly_m0, ly_m1, ly_m2, ly_m3
ly_mte: .addr ly_m0_en, ly_m1_en, ly_m2_en, ly_m3_en
ly_open:
        jsr ly_new
        lda #LYKIND
        ldx #LY_W
        ldy #LY_H
        jmp yD_open
ly_new: lda #0
        STAL LYSC
        STAL LYLVL
        lda #3
        STAL LYLV
ly_lvl: lda #0
        STAL LYN
        ldx #0
@c:     LDALX ly_mz
        and #$00FF
        sep #$20
        STALX LYB
        rep #$20
        cmp #2
        bne @n
        LDAL LYN
        inc a
        STAL LYN
@n:     inx
        cpx #165
        bcc @c
        ldx #LY_P0              ; Startfeld ohne Punkt
        sep #$20
        lda #0
        STALX LYB
        rep #$20
        LDAL LYN
        dec a
        STAL LYN
ly_pos: lda #LY_P0
        STAL LYP
        lda #$FFFF
        STAL LYD
        STAL LYW
        lda #LY_G0
        STAL LYG
        lda #LY_G1
        STAL LYG+2
        lda #0
        STAL LYGD
        STAL LYST
        STAL LYPART
        inc a
        STAL LYGD+2
        rts
ly_key: jsr u13_esc
        bcc *+3
        rts
        lda KEYC
        and #$00FF
        ldx #0
        cmp #$08
        beq @dir
        inx
        cmp #$15
        beq @dir
        inx
        cmp #$0B
        beq @dir
        inx
        cmp #$0A
        beq @dir
        cmp #$0D
        bne @r
        LDAL LYST
        cmp #2
        bcc @r
        beq @ng
        LDAL LYLVL
        inc a
        STAL LYLVL
        jsr ly_lvl
        bra @rd
@ng:    jsr ly_new
@rd:    CALL redraw_win
@r:     rts
@dir:   txa
        STAL LYW
        LDAL LYST
        bne @r
        lda #1
        STAL LYST
        bra @rd
; aus xf_u13_tick
ly_tick:
        lda WIN
        cmp #LYKIND
        beq @top
        LDAL LYST               ; nicht vorn: Pause
        cmp #1
        bne @r
        lda #0
        STAL LYST
@r:     rts
@top:   LDAL LYST
        cmp #1
        bne @r
        pha
        pha
        TOOL $2503
        pla
        plx
        STAL LYTT
        sec
        SBCL LYT
        STAL LYC
        LDAL LYLVL
        cmp #5
        bcc *+5
        lda #4
        eor #$FFFF
        sec
        adc #9                  ; 9 - Stufe
        CMPL LYC
        beq *+4
        bcs @r
        LDAL LYTT
        STAL LYT
        jsr ly_step
        CALL redraw_win
        rts
ly_dirty:
        pha
        LDAL LYDN
        asl
        tax
        pla
        STALX LYDL
        LDAL LYDN
        inc a
        STAL LYDN
        rts
; C=1: ein Verfolger hat die Figur
ly_hit: LDAL LYP
        CMPL LYG
        beq @h
        CMPL LYG+2
        beq @h
        clc
        rts
@h:     LDAL LYLV
        dec a
        STAL LYLV
        bne @l
        lda #2
        STAL LYST
        lda #0
        STAL LYPART
        sec
        rts
@l:     jsr ly_pos
        sec
        rts
ly_step:
        lda #0
        STAL LYDN
        STAL LYPART             ; (Teilzeichnen geht nicht: redraw_win baut das Fenster neu auf)
        LDAL LYP
        jsr ly_dirty
        LDAL LYG
        jsr ly_dirty
        LDAL LYG+2
        jsr ly_dirty
        LDAL LYW                ; gewuenschte Richtung frei?
        bmi @nw
        asl
        tax
        LDALX ly_dd
        clc
        ADCL LYP
        tax
        LDALX LYB
        and #$00FF
        cmp #1
        beq @nw
        LDAL LYW
        STAL LYD
@nw:    LDAL LYD
        bmi @nm
        asl
        tax
        LDALX ly_dd
        clc
        ADCL LYP
        tax
        LDALX LYB
        and #$00FF
        cmp #1
        beq @nm
        pha
        txa
        STAL LYP
        pla
        cmp #2
        bne @nm
        sep #$20
        lda #0
        STALX LYB
        rep #$20
        LDAL LYSC
        inc a
        STAL LYSC
        LDAL LYN
        dec a
        STAL LYN
@nm:    jsr ly_hit
        bcs @r
        LDAL LYK
        inc a
        STAL LYK
        and #3
        beq @ng
        lda #0
        jsr ly_gm
        lda #2
        jsr ly_gm
        jsr ly_hit
        bcs @r
@ng:    LDAL LYP
        jsr ly_dirty
        LDAL LYG
        jsr ly_dirty
        LDAL LYG+2
        jsr ly_dirty
        LDAL LYN
        bne @r
        lda #3
        STAL LYST
        lda #0
        STAL LYPART
@r:     rts
; Verfolger A (0 oder 2) ziehen
ly_gm:  STAL LYGI
        LDAL LYP
        ldx #15
        CALL gdiv
        STAL LYPY
        lda GMR
        STAL LYPX
        lda #$7FFF
        STAL LYBD
        lda #$FFFF
        STAL LYBK
        lda #0
        STAL LYC
@k:     LDAL LYGI
        tax
        LDALX LYGD
        eor #1
        CMPL LYC
        beq @nx
        jsr ly_gt
        bcs @nx
        jsr yD_rnd
        and #7
        bne @ds
        lda #0
        bra @tk
@ds:    LDAL LYI
        ldx #15
        CALL gdiv
        sec
        SBCL LYPY
        bpl *+6
        eor #$FFFF
        inc a
        STAL LYTT
        lda GMR
        sec
        SBCL LYPX
        bpl *+6
        eor #$FFFF
        inc a
        clc
        ADCL LYTT
        CMPL LYBD
        bcs @nx
@tk:    STAL LYBD
        LDAL LYC
        STAL LYBK
@nx:    LDAL LYC
        inc a
        STAL LYC
        cmp #4
        bcc @k
        LDAL LYBK
        bpl @go
        LDAL LYGI               ; Sackgasse: umkehren
        tax
        LDALX LYGD
        eor #1
        STAL LYC
        STAL LYBK
        jsr ly_gt
        bcc @go
        rts
@go:    LDAL LYBK
        STAL LYC
        jsr ly_gt
        LDAL LYGI
        tax
        LDAL LYI
        STALX LYG
        LDAL LYBK
        STALX LYGD
        rts
; Zielfeld des Verfolgers LYGI in Richtung LYC -> LYI; C=1 Wand
ly_gt:  LDAL LYC
        asl
        tax
        LDALX ly_dd
        pha
        LDAL LYGI
        tax
        pla
        clc
        ADCLX LYG
        STAL LYI
        tax
        LDALX LYB
        and #$00FF
        cmp #1
        beq @w
        clc
        rts
@w:     sec
        rts
; Feld LYI -> RX..RH
ly_rc:  LDAL LYI
        ldx #15
        CALL gdiv
        pha
        lda GMR
        ldx #10
        CALL gmul
        clc
        adc #LY_X
        sta RX
        pla
        ldx #10
        CALL gmul
        clc
        adc #LY_Y
        sta RY
        lda #10
        sta RW
        sta RH
        rts
; innen: 8 x 8
ly_in:  jsr ly_rc
        inc RX
        inc RY
        lda #8
        sta RW
        sta RH
        rts
; zwei Augen in Farbe A
ly_eyes:
        pha
        jsr ly_rc
        inc RX
        inc RX
        lda RY
        clc
        adc #3
        sta RY
        lda #2
        sta RW
        sta RH
        lda 1,s
        jsr yD_fill
        lda RX
        clc
        adc #4
        sta RX
        pla
        jmp yD_fill
ly_cell:
        STAL LYI
        jsr ly_rc
        LDAL LYI
        tax
        LDALX LYB
        and #$00FF
        cmp #1
        bne @f
        lda #NAVY
        jmp yD_fill
@f:     pha
        lda #BLACK
        jsr yD_fill
        pla
        cmp #2
        bne @p
        jsr ly_rc
        lda RX
        clc
        adc #4
        sta RX
        lda RY
        clc
        adc #4
        sta RY
        lda #2
        sta RW
        sta RH
        lda #YELLOW
        jsr yD_fill
@p:     LDAL LYI
        CMPL LYP
        bne @g0
        jsr ly_in
        lda #YELLOW
        jsr yD_fill
        jsr ly_rc
        lda RX
        clc
        adc #5
        sta RX
        lda RY
        clc
        adc #4
        sta RY
        lda #4
        sta RW
        lda #2
        sta RH
        lda #BLACK
        jsr yD_fill
@g0:    LDAL LYI
        CMPL LYG
        bne @g1
        jsr ly_in
        lda #ORANGE
        jsr yD_fill
        lda #BLACK
        jsr ly_eyes
@g1:    LDAL LYI
        CMPL LYG+2
        bne @r
        jsr ly_in
        lda #WHITE
        jsr yD_fill
        lda #NAVY
        jsr ly_eyes
@r:     rts
ly_stat:
        lda #WX+6
        sta RX
        lda #WY+130
        sta RY
        lda #LY_W-12
        sta RW
        lda #10
        sta RH
        lda #GRAY
        jsr yD_fill
        lda #WX+10
        sta SX
        lda #WY+131
        sta SY
        jsr uD_clr
        lda #ly_ts
        ldx #ly_ts_en
        jsr uD_sl
        LDAL LYSC
        ldx #1
        jsr uD_num
        lda #ly_tv
        ldx #ly_tv_en
        jsr uD_sl
        LDAL LYLV
        ldx #1
        jsr uD_num
        lda #BLACK
        CALL setcolor
        jmp uD_draw
ly_draw:
        LDAL LYPART
        beq @full
        lda #0
        STAL LYPART
        STAL LYC
@d:     LDAL LYC
        CMPL LYDN
        bcs @de
        asl
        tax
        LDALX LYDL
        jsr ly_cell
        LDAL LYC
        inc a
        STAL LYC
        bra @d
@de:    jmp ly_stat
@full:  lda #LY_W
        ldx #LY_H
        jsr yD_bg
        lda #LY_X               ; Waende: eine Flaeche, die Gaenge als Laeufe darueber
        sta RX
        lda #LY_Y
        sta RY
        lda #150
        sta RW
        lda #110
        sta RH
        lda #NAVY
        jsr yD_fill
        ldx #0
@rn:    LDALX ly_rn
        and #$00FF
        cmp #$00FF
        beq @re
        phx
        ldx #10
        CALL gmul
        clc
        adc #LY_X
        sta RX
        lda 1,s
        tax
        LDALX ly_rn+1
        and #$00FF
        ldx #10
        CALL gmul
        clc
        adc #LY_Y
        sta RY
        lda 1,s
        tax
        LDALX ly_rn+2
        and #$00FF
        ldx #10
        CALL gmul
        sta RW
        lda #10
        sta RH
        lda #BLACK
        jsr yD_fill
        plx
        inx
        inx
        inx
        bra @rn
@re:    lda #LY_X+4             ; Punkte: zeilenweise, ohne Teilen
        STAL LYPX
        lda #LY_Y+4
        STAL LYPY
        lda #YELLOW
        CALL setcolor
        lda #2
        sta RW
        sta RH
        lda #0
        STAL LYC
        STAL LYTT
@c:     LDAL LYC
        tax
        LDALX LYB
        and #$00FF
        cmp #2
        bne @nd
        LDAL LYPX
        sta RX
        LDAL LYPY
        sta RY
        CALL fillrect
@nd:    LDAL LYPX
        clc
        adc #10
        STAL LYPX
        LDAL LYTT
        inc a
        STAL LYTT
        cmp #15
        bcc @nc
        lda #0
        STAL LYTT
        lda #LY_X+4
        STAL LYPX
        LDAL LYPY
        clc
        adc #10
        STAL LYPY
@nc:    LDAL LYC
        inc a
        STAL LYC
        cmp #165
        bcc @c
        LDAL LYP
        jsr ly_cell
        LDAL LYG
        jsr ly_cell
        LDAL LYG+2
        jsr ly_cell
        jsr ly_stat
        lda #WX+10
        sta SX
        lda #WY+141
        sta SY
        jsr uD_clr
        LDAL LYST
        asl
        tax
        LDALX ly_mt
        pha
        LDALX ly_mte
        tax
        pla
        jsr uD_sl
        lda #DKGRAY
        CALL setcolor
        jmp uD_draw
ly_click:
        rts
xf_ui_ly:
        jsr ly_open
        rtl
; ================================================================
; 2.4.12: Mahjong (Art 90). 84 Steine: unten 12 x 6, darauf 6 x 2 in der Mitte;
; 21 Sorten zu je vier. Frei ist ein Stein, auf dem keiner liegt und der links
; oder rechts keinen Nachbarn hat. Zwei gleiche freie Steine anklicken nimmt sie
; weg. H zeigt ein Paar, M mischt die restlichen, N teilt neu aus.
; MJT: Sorte 1..21, 0 = weg. 0..71 unten (Zeile * 12 + Spalte), 72..83 oben.
; ================================================================
MJKIND = 90
MJ_W   = 216
MJ_H   = 164
MJ_X   = WX+12
MJ_Y   = WY+20
MJT:    .res 86
MJS:    .word $FFFF
MJH:    .word $FFFF
MJH2:   .word $FFFF
MJN:    .word 0
MJNM:   .word 0
MJI:    .word 0
MJJ:    .word 0
MJR:    .word 0
MJC:    .word 0
MJK:    .word 0
mj_ch:  .byte "123456789ABCDEFGHIXYZ"
mj_open:
        jsr mj_new
        lda #MJKIND
        ldx #MJ_W
        ldy #MJ_H
        jmp yD_open
mj_new: ldx #0
@f:     txa
        phx
        ldx #21
        CALL gdiv
        plx
        lda GMR
        inc a
        sep #$20
        STALX MJT
        rep #$20
        inx
        cpx #84
        bcc @f
        lda #84
        STAL MJN
; die vorhandenen Steine mischen
mj_shuf:
        lda #$FFFF
        STAL MJS
        STAL MJH
        STAL MJH2
        lda #0
        STAL MJNM
        lda #83
        STAL MJI
@l:     LDAL MJI
        tax
        LDALX MJT
        and #$00FF
        beq @nx
        lda #20
        STAL MJK
@t:     lda #84
        jsr yD_rndn
        STAL MJJ
        tax
        LDALX MJT
        and #$00FF
        bne @sw
        LDAL MJK
        dec a
        STAL MJK
        bne @t
        bra @nx
@sw:    pha
        LDAL MJI
        tax
        LDALX MJT
        and #$00FF
        pha
        LDAL MJJ
        tax
        pla
        sep #$20
        STALX MJT
        rep #$20
        LDAL MJI
        tax
        pla
        sep #$20
        STALX MJT
        rep #$20
@nx:    LDAL MJI
        dec a
        STAL MJI
        bpl @l
        rts
; Stein A: Zeile MJR, Spalte MJC (oben: 0..1, 0..5)
mj_rc:  cmp #72
        bcs @up
        ldx #12
        CALL gdiv
        STAL MJR
        lda GMR
        STAL MJC
        rts
@up:    sec
        sbc #72
        ldx #6
        CALL gdiv
        STAL MJR
        lda GMR
        STAL MJC
        rts
; C=1: Stein MJI ist frei
mj_free:
        LDAL MJI
        jsr mj_rc
        LDAL MJI
        cmp #72
        bcs @up
        LDAL MJR                ; liegt einer drauf?
        cmp #2
        bcc @lr
        cmp #4
        bcs @lr
        LDAL MJC
        cmp #3
        bcc @lr
        cmp #9
        bcs @lr
        LDAL MJR
        dec a
        dec a
        asl
        STAL MJK
        asl
        clc
        ADCL MJK                ; * 6
        clc
        ADCL MJC
        clc
        adc #72-3
        tax
        LDALX MJT
        and #$00FF
        beq @lr
        clc
        rts
@lr:    lda #11
        bra @n
@up:    lda #5
@n:     STAL MJK
        LDAL MJC
        beq @free
        CMPL MJK
        beq @free
        LDAL MJI
        tax
        LDALX MJT-1
        and #$00FF
        beq @free
        LDALX MJT+1
        and #$00FF
        beq @free
        clc
        rts
@free:  sec
        rts
; Stein MJI -> RX..RH
mj_rect:
        LDAL MJI
        jsr mj_rc
        LDAL MJI
        cmp #72
        bcs @up
        LDAL MJC
        asl
        asl
        asl
        asl
        clc
        adc #MJ_X
        sta RX
        LDAL MJR
        ldx #18
        CALL gmul
        clc
        adc #MJ_Y
        sta RY
        bra @s
@up:    LDAL MJC
        asl
        asl
        asl
        asl
        clc
        adc #MJ_X+3*16-3
        sta RX
        LDAL MJR
        ldx #18
        CALL gmul
        clc
        adc #MJ_Y+2*18-3
        sta RY
@s:     lda #16
        sta RW
        lda #18
        sta RH
        rts
; Sorte -> Farbe
mj_col: cmp #10
        bcs *+6
        lda #BLACK
        rts
        cmp #19
        bcs *+6
        lda #NAVY
        rts
        lda #ORANGE
        rts
mj_tile:
        STAL MJI
        tax
        LDALX MJT
        and #$00FF
        bne *+3
        rts
        STAL MJK
        jsr mj_rect
        LDAL MJI
        CMPL MJS
        beq @y
        CMPL MJH
        beq @y
        CMPL MJH2
        beq @y
        lda #WHITE
        bra @f
@y:     lda #YELLOW
@f:     jsr yD_fill
        lda #GRAY
        sta C1
        lda #BLACK
        sta C2
        CALL bevel
        lda RX
        clc
        adc #5
        sta SX
        lda RY
        clc
        adc #5
        sta SY
        jsr uD_clr
        LDAL MJK
        tax
        LDALX mj_ch-1
        jsr uD_ch
        LDAL MJK
        jsr mj_col
        CALL setcolor
        jmp uD_draw
mj_draw:
        lda #MJ_W
        ldx #MJ_H
        jsr yD_bg
        lda #0
        STAL MJJ
@l:     LDAL MJJ
        jsr mj_tile
        LDAL MJJ
        inc a
        STAL MJJ
        cmp #84
        bcc @l
        lda #WX+10
        sta SX
        lda #WY+MJ_H-30
        sta SY
        jsr uD_clr
        lda #mj_ts
        ldx #mj_ts_en
        jsr uD_sl
        LDAL MJN
        ldx #1
        jsr uD_num
        LDAL MJN
        bne @nw
        lda #mj_tw
        ldx #mj_tw_en
        jsr uD_sl
@nw:    LDAL MJNM
        beq @nn
        lda #mj_tn
        ldx #mj_tn_en
        jsr uD_sl
@nn:    lda #BLACK
        CALL setcolor
        jsr uD_draw
        lda #WX+10
        sta SX
        lda #WY+MJ_H-19
        sta SY
        jsr uD_clr
        lda #mj_th
        ldx #mj_th_en
        jsr uD_sl
        lda #DKGRAY
        CALL setcolor
        jmp uD_draw
mj_key: jsr u13_esc
        bcc *+3
        rts
        lda KEYC
        and #$00DF
        cmp #'N'
        bne @k1
        jsr mj_new
        bra @rd
@k1:    cmp #'M'
        bne @k2
        jsr mj_shuf
        bra @rd
@k2:    cmp #'H'
        bne @r
        jsr mj_hint
@rd:    CALL redraw_win
@r:     rts
; ein freies Paar suchen -> MJS, MJH (keins: MJNM = 1)
mj_hint:
        lda #$FFFF
        STAL MJS
        STAL MJH
        STAL MJH2
        lda #0
        STAL MJNM
        STAL MJJ
@a:     LDAL MJJ
        tax
        LDALX MJT
        and #$00FF
        beq @an
        LDAL MJJ
        STAL MJI
        jsr mj_free
        bcc @an
        LDAL MJJ
        inc a
@b:     cmp #84
        bcs @an
        pha
        tax
        LDALX MJT
        and #$00FF
        STAL MJK
        LDAL MJJ
        tax
        LDALX MJT
        and #$00FF
        CMPL MJK
        bne @bn
        lda 1,s
        STAL MJI
        jsr mj_free
        bcc @bn
        pla
        STAL MJH
        LDAL MJJ
        STAL MJH2
        rts
@bn:    pla
        inc a
        bra @b
@an:    LDAL MJJ
        inc a
        STAL MJJ
        cmp #84
        bcc @a
        lda #1
        STAL MJNM
        rts
mj_click:
        lda #83                 ; von oben nach unten suchen
        STAL MJJ
@l:     LDAL MJJ
        tax
        LDALX MJT
        and #$00FF
        beq @nx
        LDAL MJJ
        STAL MJI
        jsr mj_rect
        CALL inrect
        bcs @hit
@nx:    LDAL MJJ
        dec a
        STAL MJJ
        bpl @l
        rts
@hit:   lda #0
        STAL MJNM
        lda #$FFFF
        STAL MJH
        STAL MJH2
        jsr mj_free
        bcs *+3
        rts
        LDAL MJS
        bmi @sel
        CMPL MJJ
        beq @un
        tax
        LDALX MJT
        and #$00FF
        STAL MJK
        LDAL MJJ
        tax
        LDALX MJT
        and #$00FF
        CMPL MJK
        bne @sel
        sep #$20                ; Paar: beide weg
        lda #0
        STALX MJT
        rep #$20
        LDAL MJS
        tax
        sep #$20
        lda #0
        STALX MJT
        rep #$20
        LDAL MJN
        dec a
        dec a
        STAL MJN
@un:    lda #$FFFF
        STAL MJS
        bra @rd
@sel:   LDAL MJJ
        STAL MJS
@rd:    CALL redraw_win
        rts
xf_ui_mj:
        jsr mj_open
        rtl
; ================================================================
; 2.4.12: Tabelle (Art 91). Vier Spalten, zwoelf Zeilen; jede Zelle haelt bis zu
; elf Zeichen. Steht eine Zahl darin (auch mit Komma, zwei Stellen), zaehlt sie
; zur Summe der Spalte in der letzten Zeile. Gespeichert in *:System:TABELLE.DAT.
; Gerechnet wird in Hundertsteln mit 32 Bit.
; ================================================================
KKKIND = 91
KK_W   = 250
KK_H   = 180
KK_X   = WX+22
KK_Y   = WY+29
KK_N   = 48
KKD:    .res KK_N*12
KKL:    .word 0
KKS:    .word 0
KKE:    .word 0
KKB:    .res 14
KKV:    .res 4
KKQ:    .res 4
KKSUM:  .res 4
KKNG:   .word 0
KKI:    .word 0
KKJ:    .word 0
KKT:    .word 0
KKR:    .word 0
KKCN:   .word 0
KKDC:   .word 0
KKKY:   .word 0
KKCL:   .word 0
kkpath: .word 20
        .byte "*:System:TABELLE.DAT"
kk_set: lda #kkpath
        STAL C3P
        lda #KKD
        STAL C3B
        lda #KK_N*12
        STAL C3L
        rts
kk_open:
        LDAL KKL
        bne @o
        lda #1
        STAL KKL
        jsr kk_set
        jsr c3_load
        ldx #0                  ; Laengen pruefen (fremde oder kaputte Datei)
@c:     LDALX KKD
        and #$00FF
        cmp #12
        bcc @n
        sep #$20
        lda #0
        STALX KKD
        rep #$20
@n:     txa
        clc
        adc #12
        tax
        cpx #KK_N*12
        bcc @c
@o:     lda #0
        STAL KKE
        lda #KKKIND
        ldx #KK_W
        ldy #KK_H
        jmp yD_open
; X = Anfang der Zelle A
kk_x:   asl
        asl
        STAL KKT
        asl
        clc
        ADCL KKT
        tax
        rts
; Zelle KKI -> RX..RH
kk_rect:
        LDAL KKI
        and #3
        ldx #55
        CALL gmul
        clc
        adc #KK_X
        sta RX
        LDAL KKI
        lsr
        lsr
        ldx #10
        CALL gmul
        clc
        adc #KK_Y
        sta RY
        lda #54
        sta RW
        lda #9
        sta RH
        rts
; KKV = KKV * 10
kk_m10: LDAL KKV
        asl
        STAL KKQ
        LDAL KKV+2
        rol
        STAL KKQ+2
        LDAL KKQ
        asl
        STAL KKV
        LDAL KKQ+2
        rol
        STAL KKV+2
        LDAL KKV
        asl
        STAL KKV
        LDAL KKV+2
        rol
        STAL KKV+2
        LDAL KKV
        clc
        ADCL KKQ
        STAL KKV
        LDAL KKV+2
        ADCL KKQ+2
        STAL KKV+2
        rts
; Zelle ab X als Zahl lesen -> KKV (Hundertstel, mit Vorzeichen). C=1: keine Zahl
kk_parse:
        lda #0
        STAL KKV
        STAL KKV+2
        STAL KKNG
        STAL KKDC
        STAL KKJ                ; Ziffern gesehen
        LDALX KKD
        and #$00FF
        bne *+4
        sec
        rts
        STAL KKCN
        lda #$FFFF
        STAL KKR                ; Nachkommastellen (-1: noch kein Komma)
        inx
        LDALX KKD
        and #$00FF
        cmp #'-'
        bne @l
        lda #1
        STAL KKNG
        bra @nx
@l:     LDALX KKD
        and #$00FF
        cmp #','
        beq @sep
        cmp #'.'
        beq @sep
        sec
        sbc #'0'
        cmp #10
        bcc *+5
        jmp @bad
        pha
        LDAL KKR
        bmi @dg
        cmp #2
        bcc *+5
        pla
        bra @bad
        inc a
        STAL KKR
@dg:    phx
        jsr kk_m10
        plx
        pla
        clc
        ADCL KKV
        STAL KKV
        LDAL KKV+2
        adc #0
        STAL KKV+2
        lda #1
        STAL KKJ
        bra @nx
@sep:   LDAL KKR
        bpl @bad
        lda #0
        STAL KKR
@nx:    inx
        LDAL KKCN
        dec a
        STAL KKCN
        bne @l
        LDAL KKJ
        beq @bad
        LDAL KKR                ; auf zwei Stellen bringen
        bpl *+5
        lda #0
        STAL KKR
@sc:    LDAL KKR
        cmp #2
        bcs @sg
        inc a
        STAL KKR
        jsr kk_m10
        bra @sc
@sg:    LDAL KKNG
        beq @ok
        jsr kk_neg
@ok:    clc
        rts
@bad:   sec
        rts
; KKV = -KKV
kk_neg: LDAL KKV
        eor #$FFFF
        clc
        adc #1
        STAL KKV
        LDAL KKV+2
        eor #$FFFF
        adc #0
        STAL KKV+2
        rts
; KKV / 10 -> KKV, Rest KKR
kk_d10: lda #0
        STAL KKR
        ldx #32
@l:     LDAL KKV
        asl
        STAL KKV
        LDAL KKV+2
        rol
        STAL KKV+2
        LDAL KKR
        rol
        STAL KKR
        cmp #10
        bcc @n
        sbc #10
        STAL KKR
        LDAL KKV
        ora #1
        STAL KKV
@n:     dex
        bne @l
        rts
; KKV (Hundertstel) als Text anhaengen
kk_fmt: LDAL KKV+2
        bpl @p
        jsr kk_neg
        lda #'-'
        jsr uD_ch
@p:     lda #0
        STAL KKJ
@d:     jsr kk_d10
        LDAL KKR
        pha
        LDAL KKJ
        inc a
        STAL KKJ
        cmp #3
        bcc @d
        LDAL KKV
        ORAL KKV+2
        bne @d
@o:     LDAL KKJ
        cmp #2
        bne @z
        lda #','
        ldx LANG
        beq *+5
        lda #'.'
        jsr uD_ch
@z:     pla
        clc
        adc #'0'
        jsr uD_ch
        LDAL KKJ
        dec a
        STAL KKJ
        bne @o
        rts
kk_sv:  jsr kk_set
        jmp c3_save
kk_key: lda KEYC
        and #$00FF
        STAL KKKY
        LDAL KKE
        beq *+5
        jmp @edit
        jsr u13_esc
        bcc *+3
        rts
        LDAL KKKY
        cmp #$08
        bne @k1
        LDAL KKS
        and #3
        beq @r0
        lda #$FFFF
        bra @mv
@k1:    cmp #$15
        bne @k2
        LDAL KKS
        and #3
        cmp #3
        beq @r0
        lda #1
        bra @mv
@k2:    cmp #$0B
        bne @k3
        LDAL KKS
        cmp #4
        bcc @r0
        lda #$FFFC
        bra @mv
@k3:    cmp #$0A
        bne @k4
        LDAL KKS
        cmp #KK_N-4
        bcs @r0
        lda #4
@mv:    clc
        ADCL KKS
        STAL KKS
        jmp @rd
@r0:    rts
@k4:    cmp #$7F
        bne @k5
        LDAL KKS
        jsr kk_x
        sep #$20
        lda #0
        STALX KKD
        rep #$20
        jsr kk_sv
        jmp @rd
@k5:    cmp #$0D
        bne @k6
        LDAL KKS                ; Return: Inhalt bearbeiten
        jsr kk_x
        ldy #0
@cb:    LDALX KKD
        phx
        tyx
        sep #$20
        STALX KKB
        rep #$20
        plx
        inx
        iny
        cpy #12
        bcc @cb
        lda #1
        STAL KKE
        jmp @rd
@k6:    cmp #$20
        bcc @r0
        lda #0                  ; Zeichen: neu schreiben
        STAL KKB
        lda #1
        STAL KKE
@edit:  LDAL KKKY
        cmp #$1B
        bne @e1
        lda #0
        STAL KKE
        jmp @rd
@e1:    cmp #$0D
        bne @e2
        LDAL KKS
        jsr kk_x
        ldy #0
@cc:    phx
        tyx
        LDALX KKB
        plx
        sep #$20
        STALX KKD
        rep #$20
        inx
        iny
        cpy #12
        bcc @cc
        lda #0
        STAL KKE
        jsr kk_sv
        LDAL KKS                ; weiter in die naechste Zeile
        cmp #KK_N-4
        bcs @rd
        adc #4
        STAL KKS
        bra @rd
@e2:    cmp #$7F
        beq @bs
        cmp #$08
        bne @e3
@bs:    LDAL KKB
        and #$00FF
        beq @rd
        dec a
        sep #$20
        STAL KKB
        rep #$20
        bra @rd
@e3:    cmp #$20
        bcc @rd
        LDAL KKB
        and #$00FF
        cmp #11
        bcs @rd
        inc a
        sep #$20
        STAL KKB
        rep #$20
        tax
        LDAL KKKY
        sep #$20
        STALX KKB
        rep #$20
@rd:    CALL redraw_win
        rts
kk_click:
        LDAL KKE
        bne @r
        lda #0
        STAL KKI
@l:     jsr kk_rect
        CALL inrect
        bcs @hit
        LDAL KKI
        inc a
        STAL KKI
        cmp #KK_N
        bcc @l
@r:     rts
@hit:   LDAL KKI
        STAL KKS
        CALL redraw_win
        rts
; Text im Puffer rechtsbuendig in RX.. zeichnen (Farbe gesetzt)
kk_rt:  jsr uD_wid
        eor #$FFFF
        sec
        adc RX
        clc
        adc #52
        sta SX
        jmp uD_draw
kk_draw:
        lda #KK_W
        ldx #KK_H
        jsr yD_bg
        lda #0                  ; Spaltenkoepfe A..D
        STAL KKI
@h:     jsr kk_rect
        lda RX
        clc
        adc #24
        sta SX
        lda #WY+19
        sta SY
        jsr uD_clr
        LDAL KKI
        clc
        adc #'A'
        jsr uD_ch
        lda #DKGRAY
        CALL setcolor
        jsr uD_draw
        LDAL KKI
        inc a
        STAL KKI
        cmp #4
        bcc @h
        lda #0
        STAL KKI
@c:     LDAL KKI
        and #3
        bne @nr
        jsr kk_rect             ; Zeilennummer
        lda #WX+7
        sta SX
        lda RY
        inc a
        sta SY
        jsr uD_clr
        LDAL KKI
        lsr
        lsr
        inc a
        ldx #1
        jsr uD_num
        lda #DKGRAY
        CALL setcolor
        jsr uD_draw
@nr:    jsr kk_rect
        LDAL KKI
        CMPL KKS
        bne @w
        lda #YELLOW
        bra @f
@w:     lda #WHITE
@f:     jsr yD_fill
        lda RY
        inc a
        sta SY
        jsr uD_clr
        LDAL KKE
        beq @cell
        LDAL KKI
        CMPL KKS
        bne @cell
        LDAL KKB                ; in Arbeit: Puffer mit Schreibmarke, linksbuendig
        and #$00FF
        STAL KKJ
        ldx #0
@eb:    LDAL KKJ
        beq @ee
        dec a
        STAL KKJ
        inx
        phx
        LDALX KKB
        jsr uD_ch
        plx
        bra @eb
@ee:    lda #'_'
        jsr uD_ch
        bra @left
@cell:  LDAL KKI
        jsr kk_x
        LDALX KKD
        and #$00FF
        beq @nx
        STAL KKJ
@t:     inx
        phx
        LDALX KKD
        jsr uD_ch
        plx
        LDAL KKJ
        dec a
        STAL KKJ
        bne @t
        LDAL KKI
        jsr kk_x
        jsr kk_parse
        bcs @left
        jsr kk_rect
        lda #BLACK
        CALL setcolor
        jsr kk_rt
        bra @nx
@left:  jsr kk_rect
        lda RX
        inc a
        inc a
        sta SX
        lda #NAVY
        CALL setcolor
        jsr uD_draw
@nx:    LDAL KKI
        inc a
        STAL KKI
        cmp #KK_N
        bcs *+5
        jmp @c
        lda #WX+4               ; Summen
        sta SX
        lda #KK_Y+123
        sta SY
        jsr uD_clr
        lda #'='
        jsr uD_ch
        lda #BLACK
        CALL setcolor
        jsr uD_draw
        lda #0
        STAL KKCL
@s:     lda #0
        STAL KKSUM
        STAL KKSUM+2
        LDAL KKCL
        STAL KKI
@sl:    LDAL KKI
        jsr kk_x
        jsr kk_parse
        bcs @sn
        LDAL KKSUM
        clc
        ADCL KKV
        STAL KKSUM
        LDAL KKSUM+2
        ADCL KKV+2
        STAL KKSUM+2
@sn:    LDAL KKI
        clc
        adc #4
        STAL KKI
        cmp #KK_N
        bcc @sl
        LDAL KKSUM
        STAL KKV
        LDAL KKSUM+2
        STAL KKV+2
        LDAL KKCL
        STAL KKI
        jsr kk_rect
        lda #KK_Y+122
        sta RY
        lda #GRAY
        jsr yD_fill
        jsr yD_sunk
        lda RY
        inc a
        sta SY
        jsr uD_clr
        jsr kk_fmt
        LDAL KKCL
        STAL KKI
        jsr kk_rect
        lda #BLACK
        CALL setcolor
        jsr kk_rt
        LDAL KKCL
        inc a
        STAL KKCL
        cmp #4
        bcs *+5
        jmp @s
        lda #WX+6
        sta SX
        lda #WY+KK_H-15
        sta SY
        LDAL KKE
        bne @he
        lda #kk_hl
        ldx #kk_hl_en
        jmp uD_at
@he:    lda #kk_he
        ldx #kk_he_en
        jmp uD_at
xf_ui_kk:
        jsr kk_open
        rtl
; ================================================================
; 2.4.12: drei weitere Bildschirmschoner (aus xf_ss_pick, ssfw.inc): Zeichenregen,
; Feuerwerk, Schneefall. Gemeinsam: sx_begin (Schirm schwarz, Maus merken),
; sx_evt (C=1 bei Taste, Klick oder Mausbewegung), sx_end, sx_rnd.
; ================================================================
SXMX:   .word 0
SXMY:   .word 0
SXR:    .word 1
SXI:    .word 0
SXK:    .word 0
SXY:    .word 0
SXC:    .word 0
SXB:    .word 0
SXP:    .word 0
SXCX:   .word 0
SXCY:   .word 0
sx_begin:
        CALL cur_hide
        CALL org0
        CALL clip_full
        lda #320
        sta CLIPR
        FILL 0,0,320,200,BLACK
        lda EVREC+12
        STAL SXMX
        eor #$3C5A
        ora #1
        STAL SXR
        lda EVREC+10
        STAL SXMY
        rts
sx_evt: pha
        pea $002A
        pea $0000
        lda EVPTR
        pha
        TOOL $0A06              ; GetNextEvent
        CALL bz_ok
        pla
        bne @e
        lda EVREC+12
        CMPL SXMX
        bne @e
        lda EVREC+10
        CMPL SXMY
        bne @e
        clc
        rts
@e:     sec
        rts
sx_end: CALL desktop_scb
        CALL orgr
        CALL redraw_all
        CALL cur_show
        rts
sx_rnd: LDAL SXR
        asl
        asl
        asl
        asl
        asl
        asl
        asl
        EORL SXR
        STAL SXR
        xba
        and #$00FF
        lsr
        EORL SXR
        STAL SXR
        xba
        and #$FF00
        EORL SXR
        STAL SXR
        rts
; ---------- Zeichenregen: 40 Spalten, Kopf weiss, Spur gruen ----------
RG_L   = 10
RG_P   = 25+RG_L+3
RGY:    .res 80
RGC:    .res 80
xf_ss_rain:
        jsr sx_begin
        ldx #78
@i:     phx
        jsr sx_rnd
        and #$001F
        plx
        STALX RGY
        lda #'A'
        STALX RGC
        dex
        dex
        bpl @i
@loop:  CALL waitvbl
        lda #8
        STAL SXK
@c:     jsr sx_rnd
        and #$003F
        cmp #40
        bcs @c2
        asl
        STAL SXI
        jsr rg_step
@c2:    LDAL SXK
        dec a
        STAL SXK
        bne @c
        jsr sx_evt
        bcc @loop
        jsr sx_end
        rtl
rg_step:
        LDAL SXI
        tax
        LDALX RGY
        STAL SXY
        cmp #25
        bcs @h
        lda #10                 ; alter Kopf wird Spur (gruen)
        STAL SXC
        LDALX RGC
        jsr rg_put
@h:     LDAL SXY
        inc a
        cmp #RG_P
        bcc *+5
        lda #0
        STAL SXY
        LDAL SXI
        tax
        LDAL SXY
        STALX RGY
        cmp #25
        bcs @t
        jsr sx_rnd
        and #$003F
        clc
        adc #33
        pha
        LDAL SXI
        tax
        lda 1,s
        STALX RGC
        lda #WHITE
        STAL SXC
        pla
        jsr rg_put
@t:     LDAL SXY
        sec
        sbc #RG_L
        bpl *+6
        clc
        adc #RG_P
        cmp #25
        bcs @r
        STAL SXY
        jsr rg_rect
        lda #BLACK
        CALL setcolor
        CALL fillrect
@r:     rts
rg_rect:
        LDAL SXI
        asl
        asl
        sta RX
        LDAL SXY
        asl
        asl
        asl
        sta RY
        lda #8
        sta RW
        sta RH
        rts
rg_put: pha
        jsr rg_rect
        lda #BLACK
        CALL setcolor
        CALL fillrect
        lda RX
        inc a
        sta SX
        lda RY
        sta SY
        jsr uD_clr
        pla
        jsr uD_ch
        LDAL SXC
        CALL setcolor
        jmp uD_draw
; ---------- Feuerwerk: zwei Garben zu 16 Funken, Lage in Sechzehnteln ----------
FKX:    .res 64
FKY:    .res 64
FKVX:   .res 64
FKVY:   .res 64
FKOX:   .res 64
FKOY:   .res 64
FKL:    .res 4
FKC:    .res 4
fk_col: .byte 9, 6, 7, 10, 11, 15, 3, 9
fk_dir:
        .word 40, 0
        .word 37, 13
        .word 28, 24
        .word 15, 31
        .word 0, 33
        .word 65521, 31
        .word 65508, 24
        .word 65499, 13
        .word 65496, 0
        .word 65499, 65523
        .word 65508, 65512
        .word 65521, 65505
        .word 0, 65503
        .word 15, 65505
        .word 28, 65512
        .word 37, 65523
xf_ss_fire:
        jsr sx_begin
        lda #0
        STAL FKL
        STAL FKL+2
        ldx #62
@i:     lda #$FFFF
        STALX FKOX
        dex
        dex
        bpl @i
@loop:  CALL waitvbl
        lda #0
        jsr fk_burst
        lda #2
        jsr fk_burst
        jsr sx_evt
        bcc @loop
        jsr sx_end
        rtl
fk_burst:
        STAL SXB
        asl
        asl
        asl
        asl
        STAL SXP
        LDAL SXB
        tax
        LDALX FKL
        beq *+5
        jmp @run
        jsr sx_rnd              ; neue Garbe
        and #$00FF
        clc
        adc #32
        asl
        asl
        asl
        asl
        STAL SXCX
        jsr sx_rnd
        and #$007F
        clc
        adc #16
        asl
        asl
        asl
        asl
        STAL SXCY
        jsr sx_rnd
        and #7
        tax
        LDALX fk_col
        and #$00FF
        pha
        LDAL SXB
        tax
        pla
        STALX FKC
        jsr sx_rnd
        and #$000F
        clc
        adc #40
        STALX FKL
        lda #0
        STAL SXK
@n:     LDAL SXK
        asl
        clc
        ADCL SXP
        tax
        LDAL SXCX
        STALX FKX
        LDAL SXCY
        STALX FKY
        phx
        LDAL SXK
        asl
        asl
        tax
        LDALX fk_dir
        STAL SXI
        LDALX fk_dir+2
        STAL SXY
        jsr sx_rnd
        and #1
        beq @fs
        LDAL SXI
        cmp #$8000
        ror
        STAL SXI
        LDAL SXY
        cmp #$8000
        ror
        STAL SXY
@fs:    plx
        LDAL SXI
        STALX FKVX
        LDAL SXY
        STALX FKVY
        LDAL SXK
        inc a
        STAL SXK
        cmp #16
        bcc @n
        rts
@run:   dec a
        STALX FKL
        STAL SXC                ; 0 = letztes Bild: nur loeschen
        lda #0
        STAL SXK
@p:     LDAL SXK
        asl
        clc
        ADCL SXP
        STAL SXI
        tax
        LDALX FKOX
        bmi @ne
        sta RX
        LDALX FKOY
        sta RY
        lda #2
        sta RW
        sta RH
        lda #BLACK
        CALL setcolor
        CALL fillrect
        LDAL SXI
        tax
@ne:    lda #$FFFF
        STALX FKOX
        LDALX FKX
        clc
        ADCLX FKVX
        STALX FKX
        LDALX FKVY
        inc a
        STALX FKVY
        clc
        ADCLX FKY
        STALX FKY
        LDAL SXC
        beq @nx
        LDALX FKY
        bmi @nx
        lsr
        lsr
        lsr
        lsr
        cmp #198
        bcs @nx
        sta RY
        LDALX FKX
        bmi @nx
        lsr
        lsr
        lsr
        lsr
        cmp #318
        bcs @nx
        sta RX
        STALX FKOX
        lda RY
        STALX FKOY
        lda #2
        sta RW
        sta RH
        LDAL SXB
        tax
        LDALX FKC
        CALL setcolor
        CALL fillrect
@nx:    LDAL SXK
        inc a
        STAL SXK
        cmp #16
        bcs *+5
        jmp @p
        rts
; ---------- Schneefall: 48 Flocken, grosse fallen schneller ----------
WT_N   = 48
WTX:    .res WT_N*2
WTY:    .res WT_N*2
xf_ss_snow:
        jsr sx_begin
        ldx #WT_N*2-2
@i:     phx
        jsr wt_x
        plx
        STALX WTX
        phx
        jsr sx_rnd
        and #$007F
        plx
        STALX WTY
        dex
        dex
        bpl @i
@loop:  CALL waitvbl
        ldx #WT_N*2-2
@f:     txa
        STAL SXI
        jsr wt_rect
        lda #BLACK
        CALL setcolor
        CALL fillrect
        LDAL SXI
        tax
        and #2                  ; jede zweite Flocke ist gross und schnell
        lsr
        inc a
        clc
        ADCLX WTY
        cmp #198
        bcc @y
        phx
        jsr wt_x
        plx
        STALX WTX
        lda #0
@y:     STALX WTY
        phx
        jsr sx_rnd
        plx
        and #3
        beq @l
        cmp #1
        bne @d
        LDALX WTX
        inc a
        cmp #318
        bcc *+5
        lda #0
        bra @sx
@l:     LDALX WTX
        bne *+5
        lda #318
        dec a
@sx:    STALX WTX
@d:     jsr wt_rect
        lda #WHITE
        CALL setcolor
        CALL fillrect
        LDAL SXI
        tax
        dex
        dex
        bpl @f
        jsr sx_evt
        bcs *+5
        jmp @loop
        jsr sx_end
        rtl
; zufaellige Spalte 0..317
wt_x:   jsr sx_rnd
        and #$01FF
        cmp #318
        bcc *+6
        sec
        sbc #200
        rts
; Flocke SXI -> RX.. (1 oder 2 Punkte gross)
wt_rect:
        LDAL SXI
        tax
        LDALX WTX
        sta RX
        LDALX WTY
        sta RY
        txa
        and #2
        lsr
        inc a
        sta RW
        sta RH
        rts
; ================================================================
; 2.4.12: Dateiliste des MOD-Players sortieren (aus mu_scan, mu.inc). Reihenfolge:
; [..], dann Ordner, dann Dateien - je nach dem Alphabet, Gross/Klein gleich.
; Eintraege: MUNM (32 Bytes: Laenge, Name), MUTY (Art: 4 "..", 1 Ordner, 2 Datei).
; ================================================================
ZMSI:    .word 0
ZMSSW:   .word 0
ZMSA:    .word 0
ZMSB:    .word 0
ZMSK:    .word 0
ZMSC:    .word 0
xf_mu_sort:
@pass:  lda #0
        STAL ZMSSW
        STAL ZMSI
@l:     LDAL ZMSI
        inc a
        CMPL MUN
        bcs @pe
        jsr ms_cmp
        bcc @nx
        jsr ms_swap
        lda #1
        STAL ZMSSW
@nx:    LDAL ZMSI
        inc a
        STAL ZMSI
        bra @l
@pe:    LDAL ZMSSW
        bne @pass
        rtl
ms_ty:  cmp #4
        bne *+5
        lda #0
        rts
ms_up:  and #$00FF
        cmp #'a'
        bcc @r
        cmp #'z'+1
        bcs @r
        and #$00DF
@r:     rts
; C=1: Eintrag ZMSI gehoert hinter ZMSI+1
ms_cmp: LDAL ZMSI
        asl
        tax
        LDALX MUTY
        jsr ms_ty
        STAL ZMSA
        LDALX MUTY+2
        jsr ms_ty
        CMPL ZMSA
        beq @nm
        bcs @no
        sec
        rts
@no:    clc
        rts
@nm:    LDAL ZMSI
        asl
        asl
        asl
        asl
        asl
        tax
        LDALX MUNM
        and #$00FF
        STAL ZMSA
        LDALX MUNM+32
        and #$00FF
        STAL ZMSB
        lda #1
        STAL ZMSK
@c:     LDAL ZMSA
        CMPL ZMSK
        bcc @no
        LDAL ZMSB
        CMPL ZMSK
        bcc @yes
        inx
        LDALX MUNM+32
        jsr ms_up
        STAL ZMSC
        LDALX MUNM
        jsr ms_up
        CMPL ZMSC
        bcc @no
        bne @yes
        LDAL ZMSK
        inc a
        STAL ZMSK
        bra @c
@yes:   sec
        rts
ms_swap:
        LDAL ZMSI
        asl
        tax
        LDALX MUTY
        pha
        LDALX MUTY+2
        STALX MUTY
        pla
        STALX MUTY+2
        LDAL ZMSI
        asl
        asl
        asl
        asl
        asl
        tax
        ldy #16
@s:     LDALX MUNM
        pha
        LDALX MUNM+32
        STALX MUNM
        pla
        STALX MUNM+32
        inx
        inx
        dey
        bne @s
        rts
; ================================================================
; 2.4.12: Hardwaretest (Art 92). Vier Teile: 1 Bildschirm (Testbilder im Vollbild),
; 2 Speicher (jede freie 64-KB-Bank mit zwei Mustern beschreiben und zuruecklesen),
; 3 Eingabe (Tastencode, Maus, Joystick), 4 Laufwerk (jeden Block lesen, nur lesen).
; Speicher- und Laufwerkstest laufen schrittweise aus xf_u13_tick, damit die
; Oberflaeche bedienbar bleibt; Esc bricht ab.
; ================================================================
HWKIND = 92
HW_W   = 230
HW_H   = 142
HW_NH  = 120                    ; hoechstens so viele Baenke (7,5 MB)
HWPG:   .word 0                 ; 0 Auswahl, 2 Speicher, 3 Eingabe, 4 Laufwerk
HWRUN:  .word 0                 ; 1 laeuft, 2 fertig
HWN:    .word 0                 ; Baenke
HWERR:  .word 0
HWH:    .res HW_NH*4
HWI:    .word 0
HWT:    .word 0
HWPT:   .word 0
HWKEY:  .word 0
HWPD:   .res 4
HWBT:   .word 0
HWTK:   .word 0
HWDV:   .word 1                 ; Geraet
HWBL:   .res 4                  ; naechster Block
HWTOT:  .res 4                  ; Bloecke des Geraets
HWDI:   .word 8, 0
        .addr HWDN
        .word 0
        .res 16
HWDN:   .word 36, 0
        .res 34
HWRB:   .word 6, 0
        .addr HWBUF
        .word 0
        .word 0, 0, 0, 0, 512, 0, 0
HWBUF:  .res 16384
hw_open:
        lda #0
        STAL HWPG
        STAL HWRUN
        lda #HWKIND
        ldx #HW_W
        ldy #HW_H
        jmp yD_open
hw_click:
        rts
; ---------- Tasten ----------
hw_key: lda KEYC
        and #$00FF
        STAL HWKEY
        cmp #$1B
        bne @k
        LDAL HWPG
        bne @back
        jmp yD_close
@back:  jsr hw_stop
        lda #0
        STAL HWPG
        jmp @rd
@k:     LDAL HWPG
        bne @pg
        LDAL HWKEY
        cmp #'1'
        bne @k2
        jmp hw_scr
@k2:    cmp #'2'
        bne @k3
        lda #2
        STAL HWPG
        lda #0
        STAL HWN
        STAL HWERR
        inc a
        STAL HWRUN
        brl @rd
@k3:    cmp #'3'
        bne @k4
        lda #3
        STAL HWPG
        brl @rd
@k4:    cmp #'4'
        bne @k4b
        lda #4
        STAL HWPG
        lda #0
        STAL HWRUN
        jsr hw_dinfo
        brl @rd
@k4b:   cmp #'5'
        beq *+5
        jmp @r
        lda #5
        STAL HWPG
        lda #$FFFF
        STAL HWDE
        jsr hw_chips
        brl @rd
@pg:    cmp #5
        bne @pg4
        LDAL HWKEY
        and #$00DF
        cmp #'K'
        bne @kt
        jsr hw_doc
        brl @rd
@kt:    cmp #'T'
        bne @kb
        lda #1
        STAL HWTN
        bra @rd
@kb:    cmp #'B'
        bne @rd
        jsr hw_beep
        bra @rd
@pg4:   cmp #4
        bne @rd                 ; (Eingabe: jede Taste wird nur angezeigt)
        LDAL HWRUN
        cmp #1
        beq @r
        LDAL HWKEY
        cmp #'+'
        beq @up
        cmp #'='
        beq @up
        cmp #'-'
        bne @k5
        LDAL HWDV
        cmp #2
        bcc @r
        dec a
        bra @dv
@up:    LDAL HWDV
        cmp #32
        bcs @r
        inc a
@dv:    STAL HWDV
        lda #0
        STAL HWRUN
        jsr hw_dinfo
        bra @rd
@k5:    cmp #$0D
        bne @r
        LDAL HWTOT
        ORAL HWTOT+2
        beq @r
        lda #0
        STAL HWBL
        STAL HWBL+2
        STAL HWERR
        STAL HWKBS
        inc a
        STAL HWRUN
        jsr hw_gt
        STAL HWT0
@rd:    CALL redraw_win
@r:     rts
; laufenden Test beenden, Speicher zurueckgeben
hw_stop:
        LDAL HWPG
        cmp #2
        bne @n
        jsr hw_free
@n:     lda #0
        STAL HWRUN
        rts
hw_free:
        LDAL HWN
        STAL HWI
@l:     LDAL HWI
        beq @r
        dec a
        STAL HWI
        asl
        asl
        tax
        LDALX HWH+2
        pha
        LDALX HWH
        pha
        TOOL $1002              ; DisposeHandle
        bra @l
@r:     rts
; ---------- aus xf_u13_tick ----------
hw_tick:
        lda WIN
        cmp #HWKIND
        beq *+3
        rts
        LDAL HWPG
        cmp #5
        bne @n5
        jsr hw_hz
        jsr hw_scale
        bra @in
@n5:    cmp #3
        bne @t2
@in:
        LDAL HWTK               ; Eingabe, Chips: etwa fuenfmal je Sekunde neu
        inc a
        STAL HWTK
        and #7
        bne @r
        CALL redraw_win
@r:     rts
@t2:    LDAL HWRUN
        cmp #1
        bne @r
        LDAL HWPG
        cmp #2
        bne @t4
        jsr hw_bank
        CALL redraw_win
        rts
@t4:    cmp #4
        bne @r
        jsr hw_read
        CALL redraw_win
        rts
; ---------- Speicher: eine Bank holen und pruefen ----------
hw_bank:
        LDAL HWN
        cmp #HW_NH
        bcs @done
        pha
        pha
        pea $0001               ; 64 KB
        pea $0000
        lda USERID
        pha
        pea $C018               ; gesperrt, fest, nicht ueber eine Bankgrenze
        pea $0000
        pea $0000
        TOOL $0902              ; NewHandle
        pla
        STAL HWT
        pla
        STAL HWPT
        bcc @got
@done:  jsr hw_free             ; kein Speicher mehr: fertig, alles zurueckgeben
        lda #2
        STAL HWRUN
        rts
@got:   LDAL HWN
        asl
        asl
        tax
        LDAL HWT
        STALX HWH
        LDAL HWPT
        STALX HWH+2
        LDAL HWN
        inc a
        STAL HWN
        lda PDST                ; Zeiger auf den Block (PDST nur hier geliehen)
        pha
        lda PDST+2
        pha
        LDAL HWT
        sta PDST
        LDAL HWPT
        sta PDST+2
        ldy #2
        lda [PDST],y
        tax
        lda [PDST]
        sta PDST
        stx PDST+2
        lda #$55AA
        jsr hw_pat
        lda #$AA55
        jsr hw_pat
        jsr hw_adr
        pla
        sta PDST+2
        pla
        sta PDST
        rts
; Muster A in die Bank schreiben und zuruecklesen
hw_pat: STAL HWT
        ldy #0
@w:     sta [PDST],y
        iny
        iny
        bne @w
        ldy #0
@v:     lda [PDST],y
        CMPL HWT
        beq @o
        LDAL HWERR
        inc a
        beq @o
        STAL HWERR
@o:     iny
        iny
        bne @v
        rts
; jedes Wort traegt seine eigene Adresse: findet vertauschte oder haengende Adressleitungen
hw_adr: ldy #0
@w:     tya
        sta [PDST],y
        iny
        iny
        bne @w
        ldy #0
@v:     tya
        cmp [PDST],y
        beq @o
        LDAL HWERR
        inc a
        beq @o
        STAL HWERR
@o:     iny
        iny
        bne @v
        rts
; Lautsprecher: 400 Umschaltungen an $C030 (der eingebaute Weg, ohne Klangchip)
hw_beep:
        ldy #400
@l:     sep #$20
        lda f:$E0C030
        rep #$20
        ldx #150
@d:     dex
        bne @d
        dey
        bne @l
        rts
HWTN:   .word 0                 ; Tonleiter: naechster Ton + 1
HWTT:   .word 0
HWPAL:  .res 32
; Tonleiter ueber den Klangchip: alle 12 Bildwechsel der naechste von 13 Toenen
hw_scale:
        LDAL HWTN
        bne *+3
        rts
        jsr hw_gt
        pha
        sec
        SBCL HWTT
        cmp #12
        pla
        bcs *+3
        rts
        STAL HWTT
        LDAL HWTN
        dec a
        asl
        tax
        LDALX kv_f
        STAL FXFRQ
        lda #0
        JSLF xf_snd_fx
        LDAL HWTN
        inc a
        cmp #14
        bcc *+5
        lda #0
        STAL HWTN
        rts
; A/X (32 Bit Bytes) als KB an den Text
hw_kb:  STAL HWT
        txa
        asl
        asl
        asl
        asl
        asl
        asl
        STAL HWT8
        LDAL HWT
        xba
        and #$00FF
        lsr
        lsr
        clc
        ADCL HWT8
        ldx #1
        jmp uD_num
; ---------- Laufwerk ----------
; Groesse des Geraets HWDV -> HWTOT (0: nicht da / kein Blockgeraet)
hw_dinfo:
        lda #0
        STAL HWTOT
        STAL HWTOT+2
        STAL HWDN+2
        LDAL HWDV
        STAL HWDI+2
        jsr hw_bk
        STAL HWDI+6
        lda #$202C
        ldx #HWDI
        jsr yD_gsos
        bcs @r
        LDAL HWDI+10
        STAL HWTOT
        LDAL HWDI+12
        STAL HWTOT+2
@r:     rts
hw_bk:  phk
        phk
        pla
        and #$00FF
        rts
; A Bloecke ab HWBL lesen. C=1 Fehler
hw_rd:  xba                     ; * 512
        asl
        STAL HWRB+8
        LDAL HWDV
        STAL HWRB+2
        jsr hw_bk
        STAL HWRB+6
        LDAL HWBL
        STAL HWRB+12
        LDAL HWBL+2
        STAL HWRB+14
        lda #$202F
        ldx #HWRB
        jmp yD_gsos
; ein Schritt: bis zu 32 Bloecke; bei einem Fehler dieselben einzeln (zaehlt jeden)
hw_read:
        LDAL HWTOT              ; Rest
        sec
        SBCL HWBL
        STAL HWT
        LDAL HWTOT+2
        SBCL HWBL+2
        bne @full
        LDAL HWT
        bne @some
        lda #2                  ; fertig: KB je Sekunde (nur wenn die Zeit in 16 Bit passt)
        STAL HWRUN
        jsr hw_gt
        sec
        SBCL HWT0
        ldx #60
        CALL gdiv
        cmp #0
        bne *+3
        inc a
        tax
        LDAL HWBL
        lsr
        CALL gdiv
        STAL HWKBS
        rts
@some:  cmp #32
        bcc @n
@full:  lda #32
@n:     STAL HWI
        jsr hw_rd
        bcs @one
        LDAL HWI
        jmp @adv
@one:   lda #1
        jsr hw_rd
        bcc @o1
        LDAL HWERR
        inc a
        beq @o1
        STAL HWERR
@o1:    lda #1
        jsr @adv
        LDAL HWI
        dec a
        STAL HWI
        bne @one
        rts
@adv:   clc
        ADCL HWBL
        STAL HWBL
        LDAL HWBL+2
        adc #0
        STAL HWBL+2
        rts
; ---------- Joystick ----------
; Drehregler X (0, 1) -> A = 0..255
hw_pdl: php
        sei
        sep #$30
        .a8
        .i8
        lda f:$E0C070
        ldy #0
        nop
        nop
@l:     lda f:$E0C064,x
        bpl @d
        iny
        bne @l
        dey
@d:     tya
        rep #$30
        .a16
        .i16
        and #$00FF
        plp
        rts
; ---------- Bildschirm: Testbilder ----------
hw_wait:
        pha
        pea $002A
        pea $0000
        lda EVPTR
        pha
        TOOL $0A06              ; GetNextEvent
        CALL bz_ok
        pla
        beq hw_wait
        rts
hw_full:
        pha
        lda #0
        sta RX
        sta RY
        lda #320
        sta RW
        lda #200
        sta RH
        pla
        CALL setcolor
        CALL fillrect
        rts
hw_fc:  .word 15, 7, 10, 4, 0
hw_scr: jsr sx_begin
        lda #0                  ; 16 Farbbalken
        STAL HWI
@b:     LDAL HWI
        asl
        asl
        STAL HWT
        asl
        asl
        clc
        ADCL HWT
        sta RX
        lda #0
        sta RY
        lda #20
        sta RW
        lda #200
        sta RH
        LDAL HWI
        CALL setcolor
        CALL fillrect
        LDAL HWI
        inc a
        STAL HWI
        cmp #16
        bcc @b
        jsr hw_wait
        jsr hw_esc
        bcc *+5
        jmp @end
        ldx #30                 ; dieselben Balken als Graustufen: Palette kurz ersetzen
@ps:    lda f:$E19E00,x
        STALX HWPAL
        dex
        dex
        bpl @ps
        ldx #0
        lda #0
@pg:    sta f:$E19E00,x
        clc
        adc #$0111
        inx
        inx
        cpx #32
        bcc @pg
        jsr hw_wait
        ldx #30
@pr:    LDALX HWPAL
        sta f:$E19E00,x
        dex
        dex
        bpl @pr
        jsr hw_esc
        bcc *+5
        jmp @end
        lda #BLACK              ; Gitter
        jsr hw_full
        lda #WHITE
        CALL setcolor
        lda #0
        STAL HWI
@gv:    LDAL HWI
        sta RX
        lda #0
        sta RY
        lda #1
        sta RW
        lda #200
        sta RH
        CALL fillrect
        LDAL HWI
        clc
        adc #20
        STAL HWI
        cmp #320
        bcc @gv
        lda #319
        sta RX
        CALL fillrect
        lda #0
        STAL HWI
@gh:    lda #0
        sta RX
        LDAL HWI
        sta RY
        lda #320
        sta RW
        lda #1
        sta RH
        CALL fillrect
        LDAL HWI
        clc
        adc #20
        STAL HWI
        cmp #200
        bcc @gh
        lda #199
        sta RY
        CALL fillrect
        jsr hw_wait
        jsr hw_esc
        bcs @end
        sep #$20                ; Rahmen: alle 16 Farben nacheinander ($C034, obere Bits bleiben)
        lda f:$E0C034
        STAL HWT8
        rep #$20
        lda #0
        STAL HWI
@bo:    sep #$20
        LDAL HWT8
        and #$F0
        ORAL HWI
        sta f:$E0C034
        rep #$20
        ldx #12
@wv:    phx
        CALL waitvbl
        plx
        dex
        bne @wv
        LDAL HWI
        inc a
        STAL HWI
        cmp #16
        bcc @bo
        sep #$20
        LDAL HWT8
        sta f:$E0C034
        rep #$20
        lda #0                  ; weiss, rot, gruen, blau, schwarz
        STAL HWI
@f:     LDAL HWI
        asl
        tax
        LDALX hw_fc
        jsr hw_full
        jsr hw_wait
        jsr hw_esc
        bcs @end
        LDAL HWI
        inc a
        STAL HWI
        cmp #5
        bcc @f
@end:   jmp sx_end
; C=1: das letzte Ereignis war Esc
hw_esc: lda EVREC
        cmp #3
        bne @n
        lda EVREC+2
        and #$00FF
        cmp #$1B
        bne @n
        sec
        rts
@n:     clc
        rts
; ---------- Zeichnen ----------
; Zeile A (0..) des Fensters: SX, SY
hw_ln:  ldx #11
        CALL gmul
        clc
        adc #WY+20
        sta SY
        lda #WX+10
        sta SX
        rts
; 32-Bit-Zahl ab X (in dieser Bank, hoechstens 65535 * 65536) als KB: hier nur 16 Bit genutzt
hw_draw:
        lda #HW_W
        ldx #HW_H
        jsr yD_bg
        LDAL HWPG
        bne @p2
        lda #0                  ; Auswahl
        STAL HWI
@m:     LDAL HWI
        jsr hw_ln
        LDAL HWI
        asl
        tax
        LDALX hw_mt
        pha
        LDALX hw_mte
        tax
        pla
        jsr uD_at
        LDAL HWI
        inc a
        STAL HWI
        cmp #7
        bcc @m
        rts
@p2:    cmp #5
        bne *+5
        jmp hw_d5
        cmp #2
        beq *+5
        jmp @p3
        lda #0
        jsr hw_ln
        lda #hw_t2
        ldx #hw_t2_en
        jsr uD_at
        ldy #1                  ; Speicher gesamt und frei (Memory Manager)
        lda #hw_mg
        ldx #hw_mg_en
        jsr hw_l0
        pha
        pha
        TOOL $1D02              ; TotalMem
        pla
        plx
        jsr hw_kb
        lda #hw_mf
        ldx #hw_mf_en
        jsr uD_sl
        pha
        pha
        TOOL $1B02              ; FreeMem
        pla
        plx
        jsr hw_kb
        lda #hw_tkb
        ldx #hw_tkb_en
        jsr uD_sl
        jsr hw_dr
        lda #2
        jsr hw_ln
        jsr uD_clr
        lda #hw_tb
        ldx #hw_tb_en
        jsr uD_sl
        LDAL HWN
        ldx #1
        jsr uD_num
        lda #hw_tk
        ldx #hw_tk_en
        jsr uD_sl
        LDAL HWN
        asl
        asl
        asl
        asl
        asl
        asl
        ldx #1
        jsr uD_num
        lda #hw_tkb
        ldx #hw_tkb_en
        jsr uD_sl
        lda #BLACK
        CALL setcolor
        jsr uD_draw
        jmp @err
@p3:    cmp #3
        beq *+5
        jmp @p4
        lda #0
        jsr hw_ln
        lda #hw_t3
        ldx #hw_t3_en
        jsr uD_at
        lda #2                  ; Taste
        jsr hw_ln
        jsr uD_clr
        lda #hw_ky
        ldx #hw_ky_en
        jsr uD_sl
        LDAL HWKEY
        ldx #1
        jsr uD_num
        lda #' '
        jsr uD_ch
        LDAL HWKEY
        cmp #$21
        bcc *+5
        jsr uD_ch
        lda #BLACK
        CALL setcolor
        jsr uD_draw
        lda #3                  ; Maus
        jsr hw_ln
        jsr uD_clr
        lda #hw_ms
        ldx #hw_ms_en
        jsr uD_sl
        lda MX
        ldx #1
        jsr uD_num
        lda #','
        jsr uD_ch
        lda MY
        ldx #1
        jsr uD_num
        lda #BLACK
        CALL setcolor
        jsr uD_draw
        ldx #0                  ; Joystick
        jsr hw_pdl
        STAL HWPD
        ldx #1
        jsr hw_pdl
        STAL HWPD+2
        lda f:$E0C061
        and #$0080
        STAL HWBT
        lda f:$E0C062
        and #$0080
        lsr
        ORAL HWBT
        STAL HWBT
        lda #4
        jsr hw_ln
        jsr uD_clr
        lda #hw_js
        ldx #hw_js_en
        jsr uD_sl
        LDAL HWPD
        ldx #1
        jsr uD_num
        lda #','
        jsr uD_ch
        LDAL HWPD+2
        ldx #1
        jsr uD_num
        lda #hw_jb
        ldx #hw_jb_en
        jsr uD_sl
        LDAL HWBT
        and #$0080
        beq *+5
        lda #1
        clc
        adc #'0'
        jsr uD_ch
        lda #' '
        jsr uD_ch
        LDAL HWBT
        and #$0040
        beq *+5
        lda #1
        clc
        adc #'0'
        jsr uD_ch
        lda #BLACK
        CALL setcolor
        jsr uD_draw
        lda #5                  ; Sondertasten ($C025)
        jsr hw_ln
        jsr uD_clr
        lda #hw_md
        ldx #hw_md_en
        jsr uD_sl
        lda f:$E0C025
        and #$00FF
        STAL HWT8
        ldx #0
@md:    LDAL HWT8
        lsr
        STAL HWT8
        bcc @mn
        phx
        LDALX hw_mc
        jsr uD_ch
        lda #' '
        jsr uD_ch
        plx
@mn:    inx
        cpx #8
        bcc @md
        lda #BLACK
        CALL setcolor
        jsr uD_draw
        lda #7
        jsr hw_ln
        lda #hw_bk0
        ldx #hw_bk0_en
        jmp uD_at
@p4:    lda #0                  ; Laufwerk
        jsr hw_ln
        lda #hw_t4
        ldx #hw_t4_en
        jsr uD_at
        lda #2
        jsr hw_ln
        jsr uD_clr
        lda #hw_dv
        ldx #hw_dv_en
        jsr uD_sl
        LDAL HWDV
        ldx #1
        jsr uD_num
        lda #' '
        jsr uD_ch
        LDAL HWDN+2             ; Geraetename
        and #$00FF
        cmp #24
        bcc *+5
        lda #23
        STAL HWT
        ldx #0
@dn:    txa
        CMPL HWT
        bcs @de
        phx
        LDALX HWDN+4
        jsr uD_ch
        plx
        inx
        bra @dn
@de:    lda #BLACK
        CALL setcolor
        jsr uD_draw
        lda #3
        jsr hw_ln
        jsr uD_clr
        LDAL HWTOT
        ORAL HWTOT+2
        bne @hb
        lda #hw_nd
        ldx #hw_nd_en
        jsr uD_sl
        bra @bd
@hb:    lda #hw_bl
        ldx #hw_bl_en
        jsr uD_sl
        LDAL HWBL
        ldx #1
        jsr uD_num
        lda #'/'
        jsr uD_ch
        LDAL HWTOT+2
        beq @lo
        lda #$FFFF              ; (mehr als 65535 Bloecke: Anzeige gedeckelt)
        bra @nn
@lo:    LDAL HWTOT
@nn:    ldx #1
        jsr uD_num
        LDAL HWKBS
        beq @bd
        pha
        lda #hw_ks
        ldx #hw_ks_en
        jsr uD_sl
        pla
        ldx #1
        jsr uD_num
        lda #hw_ks2
        ldx #hw_ks2_en
        jsr uD_sl
@bd:    lda #BLACK
        CALL setcolor
        jsr uD_draw
        lda #7
        jsr hw_ln
        lda #hw_h4
        ldx #hw_h4_en
        jsr uD_at
@err:   lda #4                  ; Fehler und Zustand
        jsr hw_ln
        jsr uD_clr
        lda #hw_er
        ldx #hw_er_en
        jsr uD_sl
        LDAL HWERR
        ldx #1
        jsr uD_num
        LDAL HWERR
        beq *+7
        lda #7
        bra *+5
        lda #BLACK
        CALL setcolor
        jsr uD_draw
        lda #5
        jsr hw_ln
        LDAL HWRUN
        asl
        tax
        LDALX hw_rt
        pha
        LDALX hw_rte
        tax
        pla
        jsr uD_at
        LDAL HWPG
        cmp #2
        bne @x
        lda #7
        jsr hw_ln
        lda #hw_bk0
        ldx #hw_bk0_en
        jmp uD_at
@x:     rts
; ---------- 5: Chips und ROM ----------
; ROM-Version ($FF:FB59, wie settings.s) und Summe aller ROM-Worte; Takt des Prozessors
; (Schleife bekannter Laenge ueber eine halbe Sekunde); Bildchip: laeuft der Zeilenzaehler
; $C02E; Uhr: Zeit laeuft im Fenster mit; Klangchip: K schreibt ein Muster in die 64 KB
; Klang-RAM und liest es zurueck (nur wenn keine Musik spielt - die Samples sind danach weg).
HWROM:  .word 0
HWSUM:  .word 0
HWMHZ:  .word 0
HWVGC:  .word 0
HWDE:   .word $FFFF             ; Fehler im Klang-RAM ($FFFF: nicht geprueft, $FFFE: Musik spielt)
HWT8:   .word 0
HWO:    .word 0
hw_chips:
        lda f:$FFFB59
        and #$00FF
        STAL HWROM
        lda PDST                ; Summe: ROM 01 = Baenke $FE, $FF; ROM 3 = $FC..$FF
        pha
        lda PDST+2
        pha
        stz PDST
        lda #$00FE
        sta PDST+2
        LDAL HWROM
        cmp #3
        bcc @r01
        lda #$00FC
        sta PDST+2
@r01:   lda #0
        STAL HWSUM
@bk:    ldy #0
        LDAL HWSUM
@s:     clc
        adc [PDST],y
        iny
        iny
        bne @s
        STAL HWSUM
        inc PDST+2
        lda PDST+2
        cmp #$0100
        bcc @bk
        pla
        sta PDST+2
        pla
        sta PDST
        lda #0                  ; Zeilenzaehler: aendert er sich?
        STAL HWVGC
        ldx #400
        lda f:$E0C02E
        and #$00FF
        STAL HWT8
@v:     lda f:$E0C02E
        and #$00FF
        CMPL HWT8
        beq @vn
        lda #1
        STAL HWVGC
@vn:    dex
        bne @v
        jsr hw_mhz
        STAL HWMHZ
        sep #$20                ; dasselbe im langsamen Takt ($C036 Bit 7 aus): schaltet der Rechner um?
        lda f:$E0C036
        STAL HWSPD
        and #$7F
        sta f:$E0C036
        rep #$20
        jsr hw_mhz
        STAL HWMHZ2
        sep #$20
        LDAL HWSPD
        sta f:$E0C036
        rep #$20
        lda #0
        STAL HWHC
        rts
HWSPD:  .word 0
HWMHZ2: .word 0
HWHZ:   .word 0
HWHC:   .word 0
HWLS:   .word 0
HWLT:   .word 0
HWKBS:  .word 0
HWT0:   .word 0
; Takt messen -> A = MHz * 10
hw_mhz:
        lda #30                 ; Takt: Schleifen zu je 20000 Zyklen in 30 Bildwechseln (PAL: 25)
        STAL HWT8
        lda f:$E0C02B
        and #$0010
        beq @ntsc
        lda #25
        STAL HWT8
@ntsc:  jsr hw_gt
        STAL HWT
@w0:    jsr hw_gt               ; auf den Anfang eines Bildwechsels warten
        CMPL HWT
        beq @w0
        STAL HWT
        lda #0
        STAL HWO
@o:     ldx #4000
@i:     dex
        bne @i
        LDAL HWO
        inc a
        STAL HWO
        jsr hw_gt
        sec
        SBCL HWT
        CMPL HWT8
        bcc @o
        LDAL HWO                ; MHz * 10 = Schleifen * 13 / 32
        ldx #13
        CALL gmul
        lsr
        lsr
        lsr
        lsr
        lsr
        rts
; Bildwechsel je Sekunde: Ticks zwischen zwei Sekundenwechseln der Uhr (aus hw_tick)
hw_hz:  jsr uh_time
        LDAL QKT
        and #$00FF
        CMPL HWLS
        beq @r
        STAL HWLS
        jsr hw_gt
        pha
        LDAL HWHC
        beq @first
        lda 1,s
        sec
        SBCL HWLT
        STAL HWHZ
@first: lda #1
        STAL HWHC
        pla
        STAL HWLT
@r:     rts
; A (MHz * 10) als "2,8" an den Text
hw_pm:  ldx #10
        CALL gdiv
        pha
        lda GMR
        STAL HWT8
        pla
        ldx #1
        jsr uD_num
        lda #','
        ldx LANG
        beq *+5
        lda #'.'
        jsr uD_ch
        LDAL HWT8
        ldx #1
        jmp uD_num
hw_gt:  pha
        pha
        TOOL $2503              ; GetTick
        pla
        plx
        rts
; Klang-RAM pruefen -> HWDE
hw_doc: JSLF xf_mu_ison
        beq @go
        lda #$FFFE
        STAL HWDE
        rts
@go:    lda #0
        STAL HWDE
        STAL HWI
@wp:    jsr hw_dset
        .a8
        ldx #0
@w:     jsr hw_dw8
        txa
        EORL HWI
        eor #$5A
        sta f:$E0C03D
        inx
        cpx #256
        bcc @w
        rep #$20
        plp
        LDAL HWI
        inc a
        STAL HWI
        cmp #256
        bcc @wp
        lda #0
        STAL HWI
@vp:    jsr hw_dset
        .a8
        jsr hw_dw8
        lda f:$E0C03D            ; (das erste Lesen nach dem Setzen der Adresse gilt nicht)
        ldx #0
@v:     jsr hw_dw8
        lda f:$E0C03D
        STAL HWT8
        txa
        EORL HWI
        eor #$5A
        CMPL HWT8
        beq @ok
        rep #$20
        LDAL HWDE
        inc a
        STAL HWDE
        sep #$20
@ok:    inx
        cpx #256
        bcc @v
        rep #$20
        plp
        LDAL HWI
        inc a
        STAL HWI
        cmp #256
        bcc @vp
        rts
; Seite HWI des Klang-RAMs waehlen (Auto-Inkrement). Kommt mit gesperrten
; Unterbrechungen und 8-Bit-Akku zurueck; der Aufrufer macht rep #$20, plp
hw_dset:
        pla                     ; Ruecksprung unter das gesicherte P legen
        php
        pha
        sei
        sep #$20
        jsr hw_dw8
        lda f:$E0C03C
        and #$0F
        ora #$60
        sta f:$E0C03C
        lda #0
        sta f:$E0C03E
        LDAL HWI
        sta f:$E0C03F
        rts
; warten, bis der Sound-GLU frei ist (8-Bit-Akku; gibt nach 65536 Versuchen auf)
hw_dw8: ldy #0
@b:     lda f:$E0C03C
        bpl @r
        dey
        bne @b
@r:     rts
        rep #$20
; Zeile A: Text A/X, danach bleibt der Puffer offen (kein Zeichnen)
hw_l0:  pha
        phx
        tya
        jsr hw_ln
        jsr uD_clr
        plx
        pla
        jmp uD_sl
hw_dr:  lda #BLACK
        CALL setcolor
        jmp uD_draw
hw_d5:  lda #0
        jsr hw_ln
        lda #hw_t5
        ldx #hw_t5_en
        jsr uD_at
        ldy #1                  ; ROM
        lda #hw_c1
        ldx #hw_c1_en
        jsr hw_l0
        LDAL HWROM
        ldx #2
        jsr uD_num
        lda #hw_c1b
        ldx #hw_c1b_en
        jsr uD_sl
        LDAL HWSUM
        ldx #1
        jsr uD_num
        jsr hw_dr
        ldy #2                  ; Takt
        lda #hw_c2
        ldx #hw_c2_en
        jsr hw_l0
        LDAL HWMHZ
        jsr hw_pm
        lda #hw_c2b
        ldx #hw_c2b_en
        jsr uD_sl
        LDAL HWMHZ2
        jsr hw_pm
        jsr hw_dr
        ldy #3                  ; Bildchip
        lda #hw_c3
        ldx #hw_c3_en
        jsr hw_l0
        LDAL HWVGC
        jsr hw_yn
        jsr hw_dr
        ldy #4                  ; Uhr
        lda #hw_c4
        ldx #hw_c4_en
        jsr hw_l0
        jsr uh_time
        LDAL QKT+2
        and #$00FF
        ldx #2
        jsr uD_num
        lda #':'
        jsr uD_ch
        LDAL QKT+1
        and #$00FF
        ldx #2
        jsr uD_num
        lda #':'
        jsr uD_ch
        LDAL QKT
        and #$00FF
        ldx #2
        jsr uD_num
        lda #hw_c4b
        ldx #hw_c4b_en
        jsr uD_sl
        LDAL HWHZ
        ldx #1
        jsr uD_num
        jsr hw_dr
        ldy #5                  ; Klangchip
        lda #hw_c5
        ldx #hw_c5_en
        jsr hw_l0
        LDAL HWDE
        cmp #$FFFF
        bne @d1
        lda #hw_c5a
        ldx #hw_c5a_en
        bra @d3
@d1:    cmp #$FFFE
        bne @d2
        lda #hw_c5b
        ldx #hw_c5b_en
        bra @d3
@d2:    lda #hw_c5c
        ldx #hw_c5c_en
        jsr uD_sl
        LDAL HWDE
        ldx #1
        jsr uD_num
        bra @d4
@d3:    jsr uD_sl
@d4:    jsr hw_dr
        ldy #6                  ; Streamen: Messwert des MOD-Players
        lda #hw_c6
        ldx #hw_c6_en
        jsr hw_l0
        LDAL STCB
        ldx #1
        jsr uD_num
        lda #hw_c6b
        ldx #hw_c6b_en
        jsr uD_sl
        LDAL STMAXC
        ldx #1
        jsr uD_num
        jsr hw_dr
        lda #8
        jsr hw_ln
        lda #hw_h5
        ldx #hw_h5_en
        jmp uD_at
; A <> 0: "ja", sonst "nein" an den Text
hw_yn:  cmp #0
        beq @n
        lda #hw_ja
        ldx #hw_ja_en
        jmp uD_sl
@n:     lda #hw_no
        ldx #hw_no_en
        jmp uD_sl
hw_mc:  .byte "SCL-K-OA"         ; Umschalt, Control, Feststell, -, Ziffernblock, -, Option, Apfel
hw_mt:  .addr hw_m0, hw_m1, hw_m2, hw_m3, hw_m4, hw_m6, hw_m5
hw_mte: .addr hw_m0_en, hw_m1_en, hw_m2_en, hw_m3_en, hw_m4_en, hw_m6_en, hw_m5_en
hw_rt:  .addr hw_r0, hw_r1, hw_r2
hw_rte: .addr hw_r0_en, hw_r1_en, hw_r2_en
xf_ui_hw:
        jsr hw_open
        rtl
xf_ui_sok:
        jsr ko_open
        rtl
xf_ui_hg:
        jsr hg_open
        rtl
xf_ui_td:
        jsr td_open
        rtl
xf_ui_pn:
        jsr kv_open
        rtl
xf_ui_ck:
        jsr uh_open
        rtl
