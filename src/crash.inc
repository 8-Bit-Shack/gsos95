; ================================================================
; GS/OS95: simulierte Abstuerze (nur zum Spass, abschaltbar im
; Systemmonitor; Standard aus). Jede Minute mit kleiner Wahrscheinlichkeit:
; Dialog "Programm reagiert nicht" (Fensterart 33), selten der Bluescreen.
; "Beenden" schliesst das Fenster darunter - ausser Editor und Paint
; (dort koennten ungesicherte Daten sein: das Programm "erholt sich").
; ================================================================
CRKIND = 33
CR_W   = 236
CR_H   = 98

cr_tick:
        lda CRPREF
        and #$00FF
        beq @r
        lda NWIN
        beq @r
        lda NDAWAS
        bne @r
        lda VTON
        bne @r
        lda NWIN
        dec a
        CALL recaddr
        sta PB
        lda (PB)                ; oben: Ordner oder Programm, kein Dialog
        cmp #CRKIND
        beq @r
        cmp #20
        bcs @ok
        cmp #1
        beq @ok
        cmp #4
        bne @r
@ok:    lda #24                 ; etwa jede halbe Stunde einmal
        jsr x5_rndn
        bne @r
        lda #6
        jsr x5_rndn
        bne @dlg
        JSLF xf_bsod
        rts
@dlg:   lda #CRKIND
        ldx #CR_W
        ldy #CR_H
        jmp x5_open
@r:     rts
; zum Ausprobieren (Systemmonitor, Taste C)
cr_now: lda #CRKIND
        ldx #CR_W
        ldy #CR_H
        jmp x5_open

cr_title:
        lda #cr_ttl
        ldx #cr_ttl_en
        jmp t5_sl

cr_draw:
        lda #CR_W
        ldx #CR_H
        jsr x5_bg
        lda #WX+12              ; Zeichen: rotes Achteck mit X
        sta RX
        lda #WY+22
        sta RY
        lda #20
        sta RW
        sta RH
        lda #7
        jsr x5_fill
        lda #GRAY
        CALL setcolor
        lda #1
        sta RW
        sta RH
        CALL fillrect           ; Ecken abschneiden
        lda #WX+31
        sta RX
        CALL fillrect
        lda #WY+41
        sta RY
        CALL fillrect
        lda #WX+12
        sta RX
        CALL fillrect
        lda #WHITE              ; X
        CALL setcolor
        lda #0
        STAL CRI
@x:     LDAL CRI
        clc
        adc #WX+16
        sta RX
        LDAL CRI
        clc
        adc #WY+26
        sta RY
        lda #2
        sta RW
        sta RH
        CALL fillrect
        lda #WX+28
        sec
        SBCL CRI
        sta RX
        CALL fillrect
        INCL CRI
        cmp #11
        bcc @x
        lda #0                  ; Text
        STAL CRI
@t:     LDAL CRI
        cmp #4
        bcs @te
        asl
        tax
        lda LANG
        beq @de
        LDALX cr_lte
        bra @s
@de:    LDALX cr_lt
@s:     jsr cr_line
        INCL CRI
        bra @t
@te:    lda #0
@bl:    pha
        jsr cr_brect
        jsr t5_clr
        lda 1,s
        bne @b1
        lda #cr_tq
        ldx #cr_tq_en
        bra @b2
@b1:    lda #cr_tw
        ldx #cr_tw_en
@b2:    jsr t5_sl
        jsr x5_btn
        pla
        inc a
        cmp #2
        bcc @bl
        rts
; Zeile CRI: Text A
cr_line:
        pha
        jsr t5_clr
        pla
        jsr t5_s
        lda #WX+44
        sta SX
        LDAL CRI
        ldx #10
        CALL gmul
        clc
        adc #WY+20
        sta SY
        lda #BLACK
        CALL setcolor
        jmp t5_draw
cr_lt:  .addr cr_l1, cr_l2, cr_l3, cr_l4
cr_lte: .addr cr_l1_en, cr_l2_en, cr_l3_en, cr_l4_en
cr_brect:
        asl
        tax
        LDALX cr_bx
        sta RX
        lda #68
        sta RW
        lda #WY+CR_H-21
        sta RY
        lda #14
        sta RH
        rts
cr_bx:  .word WX+CR_W-152, WX+CR_W-78

cr_click:
        lda #0
@bl:    pha
        jsr cr_brect
        CALL inrect
        bcs @hit
        pla
        inc a
        cmp #2
        bcc @bl
        rts
@hit:   lda #1
        jsr x5_bev
        pla
        bne @w
        jmp cr_quit
@w:     CALL close_win
        rts
cr_key: lda KEYC
        cmp #$1B
        beq @w
        cmp #$0D
        beq cr_quit
        rts
@w:     CALL close_win
        rts
; Beenden: Dialog zu, dann das Fenster darunter (nicht Editor/Paint)
cr_quit:
        CALL close_win
        lda NWIN
        beq @r
        dec a
        CALL recaddr
        sta PB
        lda (PB)                ; nur Fenster ohne eigene Aufraeumarbeit
        sep #$20
        ldx #cr_kl_e-cr_kl-1
@k:     CMPLX cr_kl
        beq @c
        dex
        bpl @k
        rep #$20
        bra @rd
@c:     rep #$20
        CALL close_win
@rd:    CALL redraw_all
@r:     rts

cr_kl:  .byte 1,4,20,24,25,27,29,30,31,32,34,35
cr_kl_e:
CRI:    .res 2
