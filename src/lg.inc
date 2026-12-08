; ================================================================
; GS/OS95 2.1.84: Protokoll-Betrachter (Fensterart 56, Bank X5)
; Zeigt *:SYSTEM:GSOS95.LOG (Ereignisse, log.inc) und, falls vorhanden,
; *:SYSTEM:GSOS95.ABSTURZ (letzter Absturz). Pfeile/Seite blaettern,
; Taste 1/2 waehlt die Datei, K schreibt beide in *:FEHLERBERICHT.TXT
; (fuer den Entwickler), Esc schliesst.
; ================================================================
LGKIND = 56
LG_W   = 304
LG_H   = 180
LG_VIS = 15

xf_lg_open:
        lda #0
        STAL LGF
        STAL LGMSG
        jsr lg_read
        lda #LGKIND
        ldx #LG_W
        ldy #LG_H
        jsr x5_open
        rtl

; Datei LGF (0 Protokoll, 1 Absturz) lesen, ans Ende blaettern
lg_read:
        lda #0
        STAL G9L
        LDAL LGF
        bne @a
        lda #lg_plog
        bra @l
@a:     lda #lg_pabs
@l:     jsr g9_load
        bcc @ok
        jsr t5_clr              ; nicht vorhanden
        lda #lg_none
        ldx #lg_none_en
        jsr t5_sl
        jsr g9_t5
@ok:    jsr g9_count
        LDAL G9NL               ; die letzten Zeilen zeigen
        sec
        sbc #LG_VIS
        bpl *+5
        lda #0
        STAL G9TOP
        rts
lg_plog: .word 19
        .byte "*:SYSTEM:GSOS95.LOG"
lg_pabs: .word 23
        .byte "*:SYSTEM:GSOS95.ABSTURZ"
lg_prep: .word 19
        .byte "*:FEHLERBERICHT.TXT"

lg_draw:
        lda #LG_W
        ldx #LG_H
        jsr x5_bg
        lda #WX+4               ; Reiter-Zeile: welche Datei
        sta SX
        lda #WY+16
        sta SY
        jsr t5_clr
        LDAL LGF
        bne @b
        lda #lgv_t1
        ldx #lgv_t1_en
        bra @s
@b:     lda #lgv_t2
        ldx #lgv_t2_en
@s:     jsr t5_sl
        lda #NAVY
        CALL setcolor
        jsr t5_draw
        lda #WX+4
        sta RX
        lda #WY+27
        sta RY
        lda #LG_W-8
        sta RW
        lda #LG_VIS*9+4
        sta RH
        lda #WHITE
        jsr x5_fill
        jsr x5_sunk
        lda #WX+7
        sta SX
        lda #WY+29
        sta SY
        lda #LG_VIS
        STAL G9VIS
        lda #48
        STAL G9CW
        jsr g9_show
        lda #WX+6
        sta SX
        lda #WY+LG_H-12
        sta SY
        jsr t5_clr
        LDAL LGMSG
        beq @f
        cmp #1
        bne @e
        lda #lg_ok
        ldx #lg_ok_en
        bra @m
@e:     lda #lg_err
        ldx #lg_err_en
        bra @m
@f:     lda #lg_foot
        ldx #lg_foot_en
@m:     jsr t5_sl
        lda #DKGRAY
        CALL setcolor
        jmp t5_draw

lg_click:
        rts

lg_key: lda KEYC
        cmp #$1B
        bne @1
        jmp g9_esc
@1:     cmp #$0A
        bne @2
        LDAL G9TOP
        clc
        adc #LG_VIS
        CMPL G9NL
        bcc *+5
        jmp @rd
        INCL G9TOP
        jmp @rd
@2:     cmp #$0B
        bne @3
        LDAL G9TOP
        beq @rd
        DECL G9TOP
        bra @rd
@3:     cmp #'1'
        bne @4
        lda #0
        bra @f
@4:     cmp #'2'
        bne @5
        lda #1
@f:     STAL LGF
        lda #0
        STAL LGMSG
        jsr lg_read
        bra @rd
@5:     ora #$20
        cmp #'k'                ; Bericht: beide Dateien in eine
        bne @rd
        lda #0
        STAL G9L
        jsr t5_clr
        lda #lgv_t1
        ldx #lgv_t1_en
        jsr t5_sl
        jsr g9_t5
        lda #lg_plog
        jsr g9_load
        jsr t5_clr
        lda #lgv_t2
        ldx #lgv_t2_en
        jsr t5_sl
        jsr g9_t5
        lda #lg_pabs
        jsr g9_load
        lda #lg_prep
        jsr g9_save
        lda #1
        bcc *+5
        lda #2
        STAL LGMSG
        jsr lg_read
@rd:    CALL redraw_win
        rts

LGF:    .res 2
LGMSG:  .res 2
