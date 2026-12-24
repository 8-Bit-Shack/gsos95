; ================================================================
; GS/OS95 2.1.81: Task-Manager (Fensterart 54, Bank X8, seit 2.1.97 Bank X10)
; Apfel-Entf oder Start > Programme > Zubehoer > Task-Manager.
; Listet die offenen Fenster (Titel wie in der Taskleiste), Pfeile waehlen,
; Return oder Entf beendet das gewaehlte Fenster. Dazu freier Speicher
; und die Zahl der Fenster.
; ================================================================
QMKIND  = 54
QM_W    = 260
QM_H    = 160
QM_VIS  = 9

xf_qm_open:
        lda #0
        STAL QMSEL
        lda #QMKIND
        ldx #QM_W
        ldy #QM_H
        JSLF xf_x6open
        CALL redraw_win
        rtl

qm_drawr:
        jsr qm_draw
        rtl
qm_keyr:
        jsr qm_key
        rtl
; 2.1.97: Helfer (vorher t8_num / im_line in X8)
qm_num: ldx #0
        jmp uA_num
qm_line:
        sta SY
        lda #WX+6
        sta SX
        lda #BLACK
        CALL setcolor
        jmp uA_draw

; Fenster ausser dem Task-Manager -> QMIX (Indizes), QMN
qm_list:
        lda #0
        STAL QMN
        STAL QMI
@l:     LDAL QMI
        cmp NWIN
        bcs @r
        CALL recaddr
        sta PB
        lda (PB)
        cmp #QMKIND
        beq @n
        LDAL QMN
        cmp #16
        bcs @r
        asl
        tax
        LDAL QMI
        STALX QMIX
        INCL QMN
@n:     INCL QMI
        bra @l
@r:     LDAL QMSEL
        CMPL QMN
        bcc @k
        lda #0
        STAL QMSEL
@k:     rts

qm_draw:
        jsr qm_list
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #QM_W-4
        sta RW
        lda #QM_H-16
        sta RH
        lda #WHITE
        jsr yA_fill
        jsr uA_clr
        lda #qm_tapp
        ldx #qm_tapp_en
        jsr uA_sl
        lda #WY+17
        jsr qm_line
        lda #0
        STAL QMI
@l:     LDAL QMI
        cmp #QM_VIS
        bcs @inf
        CMPL QMN
        bcs @inf
        ldx #10                 ; Zeile
        CALL gmul
        clc
        adc #WY+29
        STAL QMY
        LDAL QMI
        CMPL QMSEL
        bne @nm
        LDAL QMY                ; markiert
        dec a
        sta RY
        lda #WX+4
        sta RX
        lda #QM_W-8
        sta RW
        lda #10
        sta RH
        lda #NAVY
        jsr yA_fill
        lda #WHITE
        bra @c
@nm:    lda #BLACK
@c:     CALL setcolor
        LDAL QMI                ; Titel dieses Fensters (Art kurz einsetzen)
        asl
        tax
        LDALX QMIX
        CALL recaddr
        sta PB
        lda WIN
        pha
        lda (PB)
        sta WIN
        lda #WX+8
        sta SX
        LDAL QMY
        sta SY
        CALL draw_title
        pla
        sta WIN
        INCL QMI
        jmp @l
@inf:   jsr uA_clr              ; freier Speicher
        lda #qm_tmem
        ldx #qm_tmem_en
        jsr uA_sl
        pha
        pha
        TOOL $1B02              ; FreeMem
        pla
        STAL QMT
        pla
        STAL QMT2
        LDAL QMT                ; Bytes / 1024
        xba
        lsr
        lsr
        and #$003F
        STAL QMT
        LDAL QMT2
        asl
        asl
        asl
        asl
        asl
        asl
        ORAL QMT
        jsr qm_num
        lda #qm_tkb
        jsr uA_s
        lda #WY+QM_H-36
        jsr qm_line
        jsr uA_clr              ; Zahl der Fenster
        lda #qm_twin
        ldx #qm_twin_en
        jsr uA_sl
        LDAL QMN
        jsr qm_num
        lda #WY+QM_H-24
        jsr qm_line
        jsr uA_clr
        lda #qm_tfoot
        ldx #qm_tfoot_en
        jsr uA_sl
        lda #WY+QM_H-12
        sta SY
        lda #WX+6
        sta SX
        lda #DKGRAY
        CALL setcolor
        jsr uA_draw
        JSLF xf_ui_cpug         ; 2.4.10: Verlauf der Auslastung (ui12.inc)
        rts

qm_key: lda EVREC+2
        and #$007F
        cmp #$1B
        bne @1
        CALL close_win
        CALL redraw_all
        rts
@1:     cmp #$0A
        bne @2
        LDAL QMSEL
        inc a
        CMPL QMN
        bcs @rd
        STAL QMSEL
        bra @rd
@2:     cmp #$0B
        bne @3
        LDAL QMSEL
        beq @rd
        dec a
        STAL QMSEL
        bra @rd
@3:     cmp #$0D
        beq @x
        cmp #$7F
        beq @x
        cmp #$08
        bne @rd
@x:     LDAL QMN                ; gewaehltes Fenster nach vorn und schliessen
        beq @rd
        LDAL QMSEL
        asl
        tax
        LDALX QMIX
        CALL win_front
        CALL close_win
        lda #QMKIND             ; Task-Manager wieder nach vorn
        jsr qm_find
        bcc @ra
        CALL win_front
@ra:    CALL redraw_all
        rts
@rd:    CALL redraw_win
        rts
qm_find:
        STAL QMT
        lda #0
        STAL QMI
@l:     LDAL QMI
        cmp NWIN
        bcs @no
        CALL recaddr
        sta PB
        lda (PB)
        CMPL QMT
        beq @y
        INCL QMI
        bra @l
@y:     LDAL QMI
        sec
        rts
@no:    clc
        rts

QMN:    .res 2
QMI:    .res 2
QMSEL:  .res 2
QMY:    .res 2
QMT:    .res 2
QMT2:   .res 2
QMIX:   .res 32
