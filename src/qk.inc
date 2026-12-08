; ================================================================
; GS/OS95 2.1.97: weitere Startmenue-Symbole (Bank X10), Nr. 10..19
; wie xf_ss_kicon in X8: Symbol A bei SX, SY; RX/RY bleiben
; ================================================================
xf_ss_kicon10:
        sec
        sbc #10
        ldx #81
        CALL gmul
        STAL QKP
        lda RX
        pha
        lda RY
        pha
        lda SY
        STAL QKY
        lda #0
        STAL QKI
@r:     lda #0
        STAL QKX
@c:     LDAL QKP
        clc
        ADCL QKI
        tax
        LDALX qk_all
        and #$00FF
        cmp #16
        bcs @n
        CALL setcolor
        LDAL QKX
        clc
        adc SX
        sta RX
        LDAL QKY
        sta RY
        lda #1
        sta RW
        sta RH
        CALL fillrect
@n:     INCL QKI
        INCL QKX
        LDAL QKX
        cmp #9
        bcc @c
        INCL QKY
        LDAL QKI
        cmp #81
        bcc @r
        pla
        sta RY
        pla
        sta RX
        rtl
        .include "qkicons.inc"
QKP:    .res 2
QKI:    .res 2
QKX:    .res 2
QKY:    .res 2
