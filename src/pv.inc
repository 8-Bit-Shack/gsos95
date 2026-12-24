; ================================================================
; GS/OS95: Bildbetrachter mit Diashow (Bank X6)
; Doppelklick auf ein Bild ($C0/$C1) im Explorer: Bild bildschirmfuellend.
; Pfeil rechts/runter oder Leertaste: naechstes Bild im Ordner, Pfeil
; links/hoch: voriges, D: Diashow an/aus (alle 5 Sekunden weiter),
; B: in Paint bearbeiten, Esc oder Klick: zurueck.
; ================================================================
xf_pv_slide:
        lda #0
        STAL QVDIA
        lda #0
        STAL QVFST
@show:  CALL entry_path
        JSLF xf_pic_load
        bcc @ok
        LDAL QVFST              ; erstes Bild geht nicht: Meldung wie bisher
        beq *+5
        jmp @next
        cmp #0
        beq @fmt
        CALL fail
        rtl
@fmt:   lda #9
        CALL show_msg
        rtl
@ok:    lda #1
        STAL QVFST
        lda PICP                ; Bild in den Bildschirm
        sta PSRC
        lda PICP+2
        sta PSRC+2
        ldy #0
@c:     lda [PSRC],y
        tyx
        sta f:$E12000,x
        iny
        iny
        bpl @c
        JSLF xf_pic_free
        pha                     ; Zeit fuer die Diashow
        pha
        TOOL $2503
        pla
        STAL QVT0
        pla
@w:     LDAL QVDIA              ; Diashow: nach 5 s weiter
        beq @ev
        pha
        pha
        TOOL $2503
        pla
        sec
        SBCL QVT0
        plx
        cmp #300
        bcc @ev
        bra @next
@ev:    pha
        pea $FFFF
        pea $0000
        lda EVPTR
        pha
        TOOL $0A06              ; GetNextEvent
        CALL bz_ok              ; 2.2.6: wartet auf Eingabe, keine Sanduhr
        pla
        beq @w
        lda EVREC
        cmp #1                  ; Klick: Ende
        beq @end
        cmp #3
        bne @w
        lda EVREC+2
        and #$00FF
        cmp #$1B
        beq @end
        cmp #' '
        beq @next
        cmp #$15
        beq @next
        cmp #$0A
        beq @next
        cmp #$08
        beq @prev
        cmp #$0B
        beq @prev
        and #$00DF
        cmp #'D'
        bne @k1
        LDAL QVDIA
        eor #1
        STAL QVDIA
        brl @w
@k1:    cmp #'B'
        beq *+5
        jmp @w
        JSLF xf_pt_screen
        rtl
@next:  lda #1
        bra @mv
@prev:  lda #$FFFF
@mv:    STAL QVD
        jsr pv_step
        bcc *+5                  ; kein anderes Bild
        jmp @w
        brl @show
@end:   JSLF xf_set_palettes
        CALL desktop_scb
        CALL redraw_all
        rtl
; IDX auf das naechste/vorige Bild im Ordner (QVD = +1/-1). C=1 keins
pv_step:
        lda IDX
        STAL QVI0
        lda COUNT
        STAL QVN
@l:     LDAL QVN
        bne @g
        sec
        rts
@g:     dec a
        STAL QVN
        lda IDX
        clc
        ADCL QVD
        bpl @a
        lda COUNT
        dec a
@a:     cmp COUNT
        bcc @b
        lda #0
@b:     sta IDX
        CMPL QVI0
        bne @t
        sec
        rts
@t:     CALL entep
        lda [EP]
        cmp #$00C1
        beq @y
        cmp #$00C0
        bne @l
@y:     clc
        rts
QVDIA:  .res 2
QVFST:  .res 2
QVT0:   .res 2
QVD:    .res 2
QVI0:   .res 2
QVN:    .res 2
