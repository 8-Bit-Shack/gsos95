; ================================================================
; GS/OS95: simulierte Abstuerze (nur zum Spass, abschaltbar im
; Systemmonitor; Standard aus). Jede Minute mit kleiner Wahrscheinlichkeit:
; Dialog "Programm reagiert nicht" (Fensterart 33), selten der Bluescreen.
; "Beenden" schliesst das Fenster darunter - ausser Editor und Paint
; (dort koennten ungesicherte Daten sein: das Programm "erholt sich").
; ================================================================
CRKIND = 33
CR_W   = 236
CR_H   = 108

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
        lda #2                  ; 2.1.80: halb Bluescreen, halb Dialog
        jsr x5_rndn
        bne @dlg
        JSLF xf_bsod
        rts
@dlg:   jsr cr_gen
        lda #CRKIND
        ldx #CR_W
        ldy #CR_H
        jmp x5_open
@r:     rts
; zum Ausprobieren (Systemmonitor, Taste C)
cr_now: jsr cr_gen
        lda #CRKIND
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
        bcs @t4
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
@t4:    jsr cr_exl              ; Zeile 5: Ausnahme und 24-Bit-Adresse
        jsr cr_lined
        INCL CRI
        jsr t5_clr              ; Zeile 6: Modul
        lda #cr_tmod
        ldx #cr_tmod_en
        jsr t5_sl
        jsr cr_mod
        jsr cr_lined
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
cr_lined:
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

; ---------- Fehlerangaben auswuerfeln (jeder Absturz anders) ----------
; Ausnahme, 24-Bit-Adresse (Bank/Adresse), Modul, Versatz im Modul
cr_gen: lda #cr_xn
        jsr x5_rndn
        STAL CRX
        lda #cr_bn
        jsr x5_rndn
        tax
        LDALX cr_bks
        and #$00FF
        STAL CRBK
        jsr x5_rnd
        STAL CRAD
        lda #cr_mn
        jsr x5_rndn
        STAL CRMD
        jsr x5_rnd
        STAL CROF
        rts
; Ausnahme als zwei Hexziffern, Adresse "BB/AAAA", Modul, Versatz an T5
cr_ex:  LDAL CRX
        asl
        tax
        LDALX cr_xs
        pha
        and #$00FF
        jsr t5_ch
        pla
        xba
        and #$00FF
        jmp t5_ch
cr_adr: LDAL CRBK
        jsr cr_h2
        lda #'/'
        jsr t5_ch
        LDAL CRAD
cr_h4:  pha
        xba
        jsr cr_h2
        pla
cr_h2:  and #$00FF
        pha
        lsr
        lsr
        lsr
        lsr
        jsr cr_h1
        pla
cr_h1:  and #$000F
        cmp #10
        bcc @d
        adc #6
@d:     adc #'0'
        jmp t5_ch
cr_mod: LDAL CRMD
        asl
        tax
        LDALX cr_ms
        jmp t5_s
; Dialog: "Ausnahme 0E bei E1/2A3F"
cr_exl: jsr t5_clr
        lda #cr_tex
        ldx #cr_tex_en
        jsr t5_sl
        jsr cr_ex
        lda #cr_tat
        ldx #cr_tat_en
        jsr t5_sl
        jmp cr_adr

; Bluescreen (x4/bsod.inc): neue Angaben bzw. Zeile A (0, 1) bei SX/SY zeichnen
xf_cr_gen:
        jsr cr_gen
        rtl
xf_cr_bsl:
        pha
        jsr t5_clr
        pla
        bne @2
        lda #cr_tb1             ; "Ein schwerer Ausnahmefehler 0E ist bei E1/2A3F"
        ldx #cr_tb1_en
        jsr t5_sl
        jsr cr_ex
        lda #cr_tb2
        ldx #cr_tb2_en
        jsr t5_sl
        jsr cr_adr
        bra @d
@2:     lda #cr_tb3             ; "in VXD QUICKDRAW(02) + 00002A3E aufgetreten."
        jsr t5_s
        jsr cr_mod
        lda #cr_tb4
        jsr t5_s
        LDAL CROF
        jsr cr_h4
        lda #cr_tb5
        ldx #cr_tb5_en
        jsr t5_sl
@d:     jsr t5_draw
        rtl

cr_xs:  .byte "0E0D060C00"
cr_xn = 5
cr_bks: .byte $00,$01,$02,$05,$0B,$1F,$E0,$E1,$FE,$FF
cr_bn = 10
cr_ms:  .addr cr_m1, cr_m2, cr_m3, cr_m4, cr_m5, cr_m6, cr_m7, cr_m8
cr_mn = 8
cr_m1:  .byte 17,"VXD QUICKDRAW(02)"
cr_m2:  .byte 13,"VXD SOUND(03)"
cr_m3:  .byte 18,"WINDOW MANAGER(01)"
cr_m4:  .byte 17,"EVENT MANAGER(04)"
cr_m5:  .byte 9,"GS/OS(01)"
cr_m6:  .byte 17,"VXD MARINETTI(36)"
cr_m7:  .byte 16,"DESK MANAGER(05)"
cr_m8:  .byte 12,"TEXTEDIT(22)"
cr_tb3: .byte 3,"in "
cr_tb4: .byte 7," + 0000"

cr_kl:  .byte 1,4,20,24,25,27,29,30,31,32,34,35
cr_kl_e:
CRI:    .res 2
CRX:    .res 2                  ; Ausnahme (Nummer in cr_xs)
CRBK:   .res 2                  ; Adresse: Bank
CRAD:   .res 2                  ;  und Adresse in der Bank
CRMD:   .res 2                  ; Modul
CROF:   .res 2                  ; Versatz im Modul
