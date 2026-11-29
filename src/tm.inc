; ================================================================
; GS/OS95: Termine und Wecker (Fensterart 39), Erinnerung (40), Bank X6
; Termine: eine Zeile je Termin, "TT.MM. Text" oder "TT.MM. HH:MM Text".
; Ohne Uhrzeit erinnert GS/OS95 einmal am Tag (bei der ersten Minute bzw.
; beim Start), mit Uhrzeit zu dieser Minute. Der Wecker klingelt taeglich.
; Tasten: tippen, Return, Loeschen; Strg-W Wecker an/aus, Pfeile hoch/
; runter +-5 Minuten, links/rechts +-1 Stunde; Esc speichert und schliesst.
; Gespeichert in *:SYSTEM:GSOS95.TERMINE (Text) und GSOS95.WECKER (4 Bytes).
; ================================================================
TMKIND = 39
TRKIND = 40
TM_W   = 236
TM_H   = 150
TM_MAX = 600
TM_CPL = 38
TM_VL  = 10

xf_tm_open:
        jsr tm_ld
        lda #TMKIND
        ldx #TM_W
        ldy #TM_H
        jsr x6_open
        rtl
tm_title:
        lda #tm_ttl
        ldx #tm_ttl_en
        jmp t6_sl
tq_title:
        lda #tr_ttl
        ldx #tr_ttl_en
        jmp t6_sl

; ---------- Dateien ----------
tm_ld:  LDAL QTMLD
        bne @r
        lda #1
        STAL QTMLD
        lda #QTMPATH
        STAL X6FP
        lda #QTMB
        STAL X6FB
        lda #TM_MAX
        STAL X6FL
        jsr x6_fload
        lda #0
        bcs @e
        LDAL X6FL
@e:     STAL QTMN
        lda #QTWPATH
        STAL X6FP
        lda #QTMAL
        STAL X6FB
        lda #4
        STAL X6FL
        jsr x6_fload
        bcc @r
        lda #7*60               ; Vorgabe 07:00, aus
        STAL QTMAL
        lda #0
        STAL QTMAON
@r:     rts
tm_save:
        LDAL QTMDY
        beq @r
        lda #0
        STAL QTMDY
        lda #QTMPATH
        STAL X6FP
        lda #QTMB
        STAL X6FB
        LDAL QTMN
        STAL X6FL
        jsr x6_fsave
        lda #QTWPATH
        STAL X6FP
        lda #QTMAL
        STAL X6FB
        lda #4
        STAL X6FL
        jsr x6_fsave
@r:     rts

; ---------- Zeichnen ----------
tm_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #TM_W-4
        sta RW
        lda #TM_H-28
        sta RH
        lda #WHITE
        jsr x6_fill
        lda #WX+2               ; Wecker-Zeile
        sta RX
        lda #WY+TM_H-14
        sta RY
        lda #TM_W-4
        sta RW
        lda #11
        sta RH
        lda #GRAY
        jsr x6_fill
        jsr t6_clr
        lda #tm_tal
        ldx #tm_tal_en
        jsr t6_sl
        LDAL QTMAL
        jsr tm_hm
        LDAL QTMAON
        bne @on
        lda #tm_toff
        ldx #tm_toff_en
        bra @o
@on:    lda #tm_ton
        ldx #tm_ton_en
@o:     jsr t6_sl
        lda #WX+5
        sta SX
        lda #WY+TM_H-13
        sta SY
        lda #BLACK
        CALL setcolor
        jsr t6_draw
        lda #0                  ; Zeilen zaehlen, dann die letzten zeigen
        STAL QTMDRW
        jsr tm_lines
        LDAL QTMLN
        sec
        sbc #TM_VL
        bpl @f
        lda #0
@f:     STAL QTMFST
        lda #1
        STAL QTMDRW
        jsr t6_clr              ; Hinweis, wenn leer
        LDAL QTMN
        bne @nh
        lda #WX+5
        sta SX
        lda #WY+TM_H-27
        sta SY
        lda #DKGRAY
        CALL setcolor
        lda #tm_thint
        ldx #tm_thint_en
        jsr t6_sl
        jsr t6_draw
@nh:    jmp tm_lines
; Minuten A -> "HH:MM" an T6
tm_hm:  ldx #60
        CALL gdiv
        pha
        lda GMR
        STAL QTMHM
        pla
        ldx #2
        jsr t6_num              ; (benutzt GMR)
        lda #':'
        jsr t6_ch
        LDAL QTMHM
        ldx #2
        jmp t6_num
tm_lines:
        lda #0
        STAL QTMLN
        STAL QTMI
        jsr t6_clr
@l:     LDAL QTMI
        CMPL QTMN
        bcs @end
        tax
        INCL QTMI
        LDALX QTMB
        and #$00FF
        cmp #13
        beq @nl
        jsr t6_ch
        LDAL T6
        and #$00FF
        cmp #TM_CPL
        bcc @l
@nl:    jsr tm_line
        INCL QTMLN
        jsr t6_clr
        bra @l
@end:   lda #'_'
        jsr t6_ch
        jsr tm_line
        INCL QTMLN
        rts
tm_line:
        LDAL QTMDRW
        beq @r
        LDAL QTMLN
        sec
        SBCL QTMFST
        bmi @r
        cmp #TM_VL+1
        bcs @r
        ldx #10
        CALL gmul
        clc
        adc #WY+16
        sta SY
        lda #WX+5
        sta SX
        lda #BLACK
        CALL setcolor
        jsr t6_draw
@r:     rts
tm_click:
        rts

; ---------- Tasten ----------
tm_key: lda KEYC
        cmp #$1B
        bne @k1
        lda #1
        STAL QTMDY
        jsr tm_save
        CALL close_win
        rts
@k1:    cmp #$17                ; Strg-W: Wecker an/aus
        bne @k2
        LDAL QTMAON
        eor #1
        STAL QTMAON
        brl @ch
@k2:    ldx #0                  ; Pfeile: Weckzeit
@ak:    LDALX tm_akeys
        beq @k3
        cmp KEYC
        beq @af
        inx
        inx
        inx
        inx
        bra @ak
@af:    LDALX tm_akeys+2
        clc
        ADCL QTMAL
        bpl @a1
        clc
        adc #24*60
@a1:    cmp #24*60
        bcc @a2
        sec
        sbc #24*60
@a2:    STAL QTMAL
        bra @ch
@k3:    lda KEYC
        cmp #$7F
        beq @bs
        cmp #$08
        bne @k4
@bs:    LDAL QTMN
        beq @r
        dec a
        STAL QTMN
        bra @ch
@k4:    cmp #$0D
        beq @ins
        cmp #' '
        bcc @r
        cmp #$87
        bcs @r
        cmp #$7F
        bcc @ins
        cmp #$80
        bcc @r
@ins:   pha
        LDAL QTMN
        cmp #TM_MAX
        bcc @ok
        pla
        rts
@ok:    tax
        pla
        pha
        sep #$20
        STALX QTMB
        rep #$20
        INCL QTMN
        pla
        cmp #$0D
        bne @ch
        lda #1
        STAL QTMDY
        jsr tm_save
        bra @rd
@ch:    lda #1
        STAL QTMDY
@rd:    CALL redraw_win
@r:     rts
tm_akeys: .word $0B, 5, $0A, $FFFB, $15, 60, $08, $FFC4, 0

; ---------- jede Minute: Wecker und Termine ----------
tm_tick:
        jsr tm_ld
        jsr tm_save
        jsr tm_now
        LDAL QTMAON              ; Wecker
        beq @t
        LDAL QTMNOW
        CMPL QTMAL
        bne @t
        jsr t6_clr
        lda #tm_tal
        ldx #tm_tal_en
        jsr t6_sl
        LDAL QTMAL
        jsr tm_hm
        jsr tq_show
@t:     lda #0                  ; Termine
        STAL QTMI
        LDAL QTMDAY              ; neuer Tag: ganztaegige Termine zeigen
        CMPL QTMLDAY
        beq @l
        STAL QTMLDAY
        lda #1
        STAL QTMALL
@l:     LDAL QTMI
        CMPL QTMN
        bcs @e
        jsr tm_parse            ; Zeile ab QTMI -> QTMPD (Datum), QTMPT (Zeit/FFFF), QTMI = naechste
        bcc @l
        LDAL QTMPD
        CMPL QTMDAY
        bne @l
        LDAL QTMPT
        cmp #$FFFF
        bne @tm
        LDAL QTMALL
        beq @l
        bra @show
@tm:    CMPL QTMNOW
        bne @l
@show:  jsr tm_ltext            ; Zeile nach T6
        jsr tq_show
        bra @l
@e:     lda #0
        STAL QTMALL
        rts
; Uhr -> QTMNOW (Minuten), QTMDAY (Monat*32 + Tag)
tm_now: pha
        pha
        pha
        pha
        TOOL $0D03
        pla
        xba
        and #$00FF
        STAL QTMT
        pla
        and #$00FF
        ldx #60
        CALL gmul
        clc
        ADCL QTMT
        STAL QTMNOW
        pla                     ; Tag (ab 0), Monat (ab 0)
        pha
        and #$00FF
        inc a
        STAL QTMT
        pla
        xba
        and #$00FF
        inc a
        asl
        asl
        asl
        asl
        asl
        ORAL QTMT
        STAL QTMDAY
        pla
        rts
; Zeile ab QTMI zerlegen. C=1: Datum gefunden. QTMLS = Zeilenanfang
tm_parse:
        LDAL QTMI
        STAL QTMLS
        lda #$FFFF
        STAL QTMPT
        jsr tm_num              ; Tag
        bcc @skip
        STAL QTMT
        jsr tm_get
        cmp #'.'
        bne @skip
        jsr tm_num              ; Monat
        bcc @skip
        asl
        asl
        asl
        asl
        asl
        ORAL QTMT
        STAL QTMPD
        jsr tm_get
        cmp #'.'
        bne @skip
@sp:    jsr tm_peek             ; Leerzeichen, dann evtl. HH:MM
        cmp #' '
        bne @hm
        INCL QTMI
        bra @sp
@hm:    LDAL QTMI
        STAL QTMT2
        jsr tm_num
        bcc @nt
        ldx #60
        CALL gmul
        STAL QTMT
        jsr tm_get
        cmp #':'
        bne @nt
        jsr tm_num
        bcc @nt
        clc
        ADCL QTMT
        STAL QTMPT
        bra @fin
@nt:    LDAL QTMT2               ; keine Uhrzeit
        STAL QTMI
@fin:   jsr tm_eol
        sec
        rts
@skip:  jsr tm_eol
        clc
        rts
; Zeichen bei QTMI (0 am Ende) / holen
tm_peek:
        LDAL QTMI
        CMPL QTMN
        bcs @z
        tax
        LDALX QTMB
        and #$00FF
        rts
@z:     lda #0
        rts
tm_get: jsr tm_peek
        pha
        INCL QTMI
        pla
        rts
; Zahl (1-2 Ziffern) bei QTMI -> A, C=1
tm_num: jsr tm_peek
        sec
        sbc #'0'
        cmp #10
        bcs @n
        STAL QTMQ
        INCL QTMI
        jsr tm_peek
        sec
        sbc #'0'
        cmp #10
        bcs @one
        pha
        INCL QTMI
        LDAL QTMQ
        asl
        STAL QTMQ2
        asl
        asl
        clc
        ADCL QTMQ2
        clc
        adc 1,s
        plx
        sec
        rts
@one:   LDAL QTMQ
        sec
        rts
@n:     clc
        rts
; QTMI hinter das naechste CR
tm_eol: jsr tm_peek
        beq @r
        INCL QTMI
        cmp #13
        bne tm_eol
@r:     rts
; Zeile ab QTMLS (bis CR) nach T6
tm_ltext:
        jsr t6_clr
        LDAL QTMLS
        tax
@l:     txa
        CMPL QTMN
        bcs @r
        LDALX QTMB
        and #$00FF
        cmp #13
        beq @r
        jsr t6_ch
        inx
        bra @l
@r:     rts

; ---------- Erinnerung (Fenster 40) mit Text T6 ----------
tq_show:
        lda #TRKIND             ; schon offen: Zeile dazu (hoechstens 3)
        jsr x6_find
        bcs @add
        lda #0
        STAL QTRN
@add:   LDAL QTRN
        cmp #3
        bcs @bp
        ldx #50
        CALL gmul
        tay
        ldx #0
@c:     LDALX T6
        phx
        tyx
        STALX QTRTX
        plx
        iny
        iny
        inx
        inx
        cpx #50
        bcc @c
        LDAL QTRN
        inc a
        STAL QTRN
@bp:    TOOL $2C03              ; SysBeep
        TOOL $2C03
        lda #TRKIND
        jsr x6_find
        bcc @o
        CALL redraw_all
        rts
@o:     lda #TRKIND
        ldx #220
        ldy #66
        jsr x6_open
        rts
tq_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #216
        sta RW
        lda #50
        sta RH
        lda #YELLOW
        jsr x6_fill
        lda #0
        STAL QTRI
@l:     LDAL QTRI
        CMPL QTRN
        bcs @ok
        ldx #50
        CALL gmul
        tay
        ldx #0
@c:     phx
        tyx
        LDALX QTRTX
        plx
        STALX T6
        iny
        iny
        inx
        inx
        cpx #50
        bcc @c
        LDAL QTRI
        ldx #10
        CALL gmul
        clc
        adc #WY+18
        sta SY
        lda #WX+8
        sta SX
        lda #BLACK
        CALL setcolor
        jsr t6_draw
        LDAL QTRI
        inc a
        STAL QTRI
        bra @l
@ok:    jsr t6_clr
        lda #tr_tok
        ldx #tr_tok_en
        jsr t6_sl
        lda #WX+8
        sta SX
        lda #WY+50
        sta SY
        lda #DKGRAY
        CALL setcolor
        jmp t6_draw
tq_click:
tq_key: CALL close_win
        rts

QTMPATH: .word 23
        .byte "*:SYSTEM:GSOS95.TERMINE"
QTWPATH: .word 22
        .byte "*:SYSTEM:GSOS95.WECKER"
QTMLD:   .res 2
QTMDY:   .res 2
QTMN:    .res 2
QTMI:    .res 2
QTMLN:   .res 2
QTMFST:  .res 2
QTMDRW:  .res 2
QTMAL:   .res 2                  ; Weckzeit (Minuten) - zusammen mit QTMAON gespeichert
QTMAON:  .res 2
QTMNOW:  .res 2
QTMDAY:  .res 2
QTMLDAY: .res 2
QTMALL:  .res 2
QTMT:    .res 2
QTMT2:   .res 2
QTMQ:    .res 2
QTMQ2:   .res 2
QTMLS:   .res 2
QTMPD:   .res 2
QTMPT:   .res 2
QTRTX:  .res 156
QTRN:   .res 2
QTMHM:  .res 2
QTRI:   .res 2
QTMB:    .res TM_MAX+2
