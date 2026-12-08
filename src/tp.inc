; ================================================================
; GS/OS95 2.1.81: Tempo pro Programm (Bank X8)
; *:SYSTEM:GSOS95.TEMPO (Textdatei, im Editor bearbeiten), je Zeile
;   NAME=MHz        z. B.  LODE.RUNNER=2.8   oder   ARKANOID.SYS16=7
; NAME ist der Name der Programmdatei (Gross/klein egal), Zeilen mit ';'
; sind Bemerkungen. Beim Start eines Programms aus GS/OS95 stellt die
; AppleSqueezer die naechste Stufe ein, die nicht schneller ist. Beim
; naechsten Start von GS/OS95 kommt wieder das gewohnte Tempo (acc.inc).
; ================================================================
xf_tp_launch:
        jsr hm_off              ; 2.1.83: HDMI-Anzeige aus
        lda #2                  ; Datei lesen
        STAL TPOP
        lda #tp_path
        STAL TPOP+4
        jsr x8_bank
        STAL TPOP+6
        lda #$2010
        ldx #TPOP
        jsr x8_gsos
        bcc *+3
        rtl
        LDAL TPOP+2
        STAL TPRD+2
        STAL TPCL+2
        lda #TPBUF
        STAL TPRD+4
        jsr x8_bank
        STAL TPRD+6
        lda #2047
        STAL TPRD+8
        lda #0
        STAL TPRD+10
        lda #4
        STAL TPRD
        lda #$2012
        ldx #TPRD
        jsr x8_gsos
        php
        lda #1
        STAL TPCL
        lda #$2014
        ldx #TPCL
        jsr x8_gsos
        plp
        bcc *+3
        rtl
        LDAL TPRD+12
        STAL TPLEN
        lda launchbuf           ; Name: hinter dem letzten ':'
        STAL TPT
        tax
@b:     dex
        bmi @b0
        lda launchbuf+2,x
        and #$00FF
        cmp #':'
        bne @b
@b0:    inx
        txa
        STAL TPNS               ; Anfang des Namens in launchbuf+2
        lda #0
        STAL TPI
@line:  LDAL TPI                ; Zeilenanfang
        CMPL TPLEN
        bcc *+3
        rtl
        tax
        LDALX TPBUF
        and #$00FF
        cmp #';'
        beq @skip
        jsr tp_cmp              ; Name gleich bis '='?
        bcc @skip
        jsr tp_num              ; A = MHz * 10
        beq @skip
        JSLF xf_acc_setspd
        bcs @r
        lda ASZPREF             ; beim naechsten Start zuruecknehmen
        ora #$0080
        sep #$20
        sta ASZPREF
        rep #$20
        CALL save_prefs
@r:     rtl
@skip:  LDAL TPI                ; bis hinter das Zeilenende
        tax
@s:     txa
        CMPL TPLEN
        bcs @e
        LDALX TPBUF
        inx
        and #$00FF
        cmp #13
        beq @nl
        cmp #10
        bne @s
@nl:    txa
        STAL TPI
        bra @line
@e:     rtl

; C=1 wenn die Zeile ab TPI mit NAME= beginnt; TPI danach hinter '='
tp_cmp: LDAL TPI
        STAL TPJ
        LDAL TPNS
        tay
@c:     tya
        CMPL TPT                ; Ende des Programmnamens
        bcs @end
        LDAL TPJ
        CMPL TPLEN
        bcs @no
        tax
        LDALX TPBUF
        jsr tp_up
        STAL TPCH
        lda launchbuf+2,y
        jsr tp_up
        CMPL TPCH
        bne @no
        INCL TPJ
        iny
        bra @c
@end:   LDAL TPJ                ; jetzt '='?
        tax
        LDALX TPBUF
        and #$00FF
        cmp #'='
        bne @no
        inx
        txa
        STAL TPI
        sec
        rts
@no:    clc
        rts
tp_up:  and #$00FF
        cmp #'a'
        bcc @r
        cmp #'z'+1
        bcs @r
        and #$00DF
@r:     rts
; Zahl ab TPI: Ganzzahl und eine Nachkommastelle -> A = Wert * 10 (Z=1: keine)
tp_num: lda #0
        STAL TPV
        STAL TPF
@l:     LDAL TPI
        CMPL TPLEN
        bcs @e
        tax
        LDALX TPBUF
        and #$00FF
        cmp #'.'
        beq @p
        cmp #','
        beq @p
        sec
        sbc #'0'
        bcc @e
        cmp #10
        bcs @e
        pha
        LDAL TPF                ; Nachkommastelle schon gelesen: Ende
        cmp #2
        pla
        bcs @e
        pha
        LDAL TPV                ; * 10 + Ziffer
        asl
        STAL TPT2
        asl
        asl
        clc
        ADCL TPT2
        STAL TPV
        pla
        clc
        ADCL TPV
        STAL TPV
        LDAL TPF
        beq @n
        lda #2
        STAL TPF
@n:     INCL TPI
        bra @l
@p:     lda #1
        STAL TPF
        INCL TPI
        bra @l
@e:     LDAL TPF                ; ohne Nachkommastelle: * 10
        cmp #2
        beq @r
        LDAL TPV
        asl
        STAL TPT2
        asl
        asl
        clc
        ADCL TPT2
        STAL TPV
@r:     LDAL TPV
        rts

tp_path: .word 21
         .byte "*:SYSTEM:GSOS95.TEMPO"
TPOP:   .res 8
TPRD:   .res 16
TPCL:   .res 4
TPLEN:  .res 2
TPI:    .res 2
TPJ:    .res 2
TPNS:   .res 2
TPT:    .res 2
TPT2:   .res 2
TPCH:   .res 2
TPV:    .res 2
TPF:    .res 2
TPBUF:  .res 2048
