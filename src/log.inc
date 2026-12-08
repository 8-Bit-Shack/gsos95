; ================================================================
; GS/OS95 2.1.80: Protokoll ("Schwarze Box", Bank X7)
; *:SYSTEM:GSOS95.LOG bekommt bei seltenen Ereignissen eine Zeile
; (Start, Ende, Datentraeger gewechselt, CD erkannt/abspielen, Meldungen,
; Programmstart). Jede Zeile wird sofort geschrieben und die Datei
; geschlossen, damit sie einen Absturz uebersteht. Fehlt beim naechsten
; Start die Zeile ENDE, wird die Datei zu *:SYSTEM:GSOS95.ABSTURZ
; (die vorige ABSTURZ-Datei wird ersetzt) und GS/OS95 meldet es.
; ================================================================
LOG_START = 0
LOG_ENDE  = 1

; Start: A = 1 wenn der letzte Lauf nicht sauber endete
xf_log_start:
        lda #0
        STAL LOGBAD
        lda #lg_path
        STAL LGOPB+4
        jsr lg_open
        bcc *+5
        jmp @new
        jsr lg_pcs
        lda #$2019              ; GetEOF
        ldx #LGEPB
        jsr lg_ref
        LDAL LGEPB+4
        STAL LGEOF
        cmp #5
        bcc @bad0
        sec
        sbc #5
        STAL LGMPB+6
        lda #0
        STAL LGMPB+4
        STAL LGMPB+8
        lda #$2016              ; SetMark auf EOF-5
        ldx #LGMPB
        jsr lg_ref
        lda #5
        STAL LGWPB+8
        lda #$2012              ; Read 5 Bytes
        jsr lg_rw
        jsr lg_close
        ldx #0
@c:     LDALX LGTAIL
        CMPLX lg_ende
        bne @bad
        inx
        inx
        cpx #4
        bcc @c
        LDALX LGTAIL            ; 5. Byte (CR) einzeln
        and #$00FF
        cmp #13
        bne @bad
        lda #$2002              ; sauber: alte Datei weg
        ldx #LGDPB
        jsr lg_path0
        bra @new
@bad0:  jsr lg_close
@bad:   lda #1
        STAL LOGBAD
        lda #lg_crash           ; alte ABSTURZ weg, LOG -> ABSTURZ
        STAL LGDPB+2
        jsr lg_bank
        STAL LGDPB+4
        lda #1
        STAL LGDPB
        lda #$2002
        ldx #LGDPB
        jsr rd_gsos
        lda #2
        STAL LGCPB
        lda #lg_path
        STAL LGCPB+2
        lda #lg_crash
        STAL LGCPB+6
        jsr lg_bank
        STAL LGCPB+4
        STAL LGCPB+8
        lda #$2004              ; ChangePath
        ldx #LGCPB
        jsr rd_gsos
@new:   lda #4                  ; Create Textdatei
        STAL LGRPB
        lda #lg_path
        STAL LGRPB+2
        jsr lg_bank
        STAL LGRPB+4
        lda #$C3
        STAL LGRPB+6
        lda #$04
        STAL LGRPB+8
        lda #0
        STAL LGRPB+10
        STAL LGRPB+12
        lda #$2001
        ldx #LGRPB
        jsr rd_gsos
        lda #LOG_START
        ldx #$FFFF
        jsr lg_add
        LDAL LOGBAD
        rtl

; Ereignis A (Nummer in lg_tab), X = Wert ($FFFF: keiner)
xf_log_ev:
        jsr lg_add
        rtl
; A = 1: letzter Lauf endete nicht sauber (Geraete-Manager)
xf_log_bad:
        LDAL LOGBAD
        rtl

lg_add: STAL LGEV
        txa
        STAL LGVAL
        jsr lg_line
        lda #lg_path
        STAL LGOPB+4
        jsr lg_open
        bcs @r
        jsr lg_pcs
        lda #$2019
        ldx #LGEPB
        jsr lg_ref
        LDAL LGEPB+4
        STAL LGMPB+6
        LDAL LGEPB+6
        STAL LGMPB+8
        lda #0
        STAL LGMPB+4
        lda #$2016
        ldx #LGMPB
        jsr lg_ref
        LDAL LGLEN
        STAL LGWPB+8
        lda #$2013              ; Write
        jsr lg_rw
        jsr lg_close
@r:     rts

; Zeile "hh:mm:ss TEXT $wert" + CR in LGBUF, Laenge LGLEN
lg_line:
        lda #0
        STAL LGLEN
        pha
        pha
        pha
        pha
        ldx #$0D03              ; ReadTimeHex
        jsl $E10000
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        pla                     ; Sekunde, Minute
        STAL LGT
        pla                     ; Stunde, Jahr
        and #$00FF
        jsr lg_dec2
        lda #':'
        jsr lg_ch
        LDAL LGT
        xba
        and #$00FF
        jsr lg_dec2
        lda #':'
        jsr lg_ch
        LDAL LGT
        and #$00FF
        jsr lg_dec2
        pla
        pla
        lda #' '
        jsr lg_ch
        LDAL LGEV
        asl
        tax
        LDALX lg_tab
        STAL LGT
        LDAL LGT                ; Text (Laengenbyte + Zeichen) anhaengen
        jsr x7_kb
        lda [LP2]
        and #$00FF
        STAL LGN
        ldy #1
@l:     tya
        dec a
        CMPL LGN
        bcs @e
        lda [LP2],y
        jsr lg_ch
        iny
        bra @l
@e:     LDAL LGEV               ; Start: Build anhaengen
        bne @v
        lda #lg_build
        jsr x7_kb
        lda [LP2]
        and #$00FF
        STAL LGN
        ldy #1
@l2:    tya
        dec a
        CMPL LGN
        bcs @v
        lda [LP2],y
        jsr lg_ch
        iny
        bra @l2
@v:     LDAL LGVAL
        cmp #$FFFF
        beq @cr
        lda #' '
        jsr lg_ch
        lda #'$'
        jsr lg_ch
        LDAL LGVAL
        xba
        jsr lg_hex2
        LDAL LGVAL
        jsr lg_hex2
@cr:    lda #13
        jmp lg_ch

lg_dec2:
        ldx #0
@t:     cmp #10
        bcc @e
        sbc #10
        inx
        bra @t
@e:     pha
        txa
        clc
        adc #'0'
        jsr lg_ch
        pla
        clc
        adc #'0'
        jmp lg_ch
lg_hex2:
        and #$00FF
        pha
        lsr
        lsr
        lsr
        lsr
        jsr @n
        pla
        and #$000F
@n:     cmp #10
        bcc @d
        adc #6                  ; C=1: +7
@d:     adc #'0'
lg_ch:  phx
        and #$00FF
        pha
        LDAL LGLEN
        cmp #78
        bcs @x
        tax
        inc a
        STAL LGLEN
        pla
        sep #$20
        STALX LGBUF
        rep #$20
        plx
        rts
@x:     pla
        plx
        rts

lg_bank:
        phk
        phk
        pla
        and #$00FF
        rts
; Open (Pfad in LGOPB+4 schon gesetzt), C=1 Fehler
lg_open:
        lda #2
        STAL LGOPB
        jsr lg_bank
        STAL LGOPB+6
        lda #$2010
        ldx #LGOPB
        jsr rd_gsos
        bcs @r
        LDAL LGOPB+2
        STAL LGREF
@r:     rts
; Aufruf A mit Block X, dessen +2 die Ref.-Nummer bekommt
lg_ref: pha
        phx
        LDAL LGREF
        plx
        pha
        txa
        jsr x7_kb               ; LP2 = Block
        pla
        ldy #2
        sta [LP2],y
        pla
        jmp rd_gsos
; Read/Write A mit LGBUF/LGTAIL
lg_rw:  pha
        cmp #$2012
        beq @rd
        lda #LGBUF
        bra @s
@rd:    lda #LGTAIL
@s:     STAL LGWPB+4
        jsr lg_bank
        STAL LGWPB+6
        lda #0
        STAL LGWPB+10
        pla
        ldx #LGWPB
        jmp lg_ref
lg_close:
        lda #1
        STAL LGKPB
        lda #$2014
        ldx #LGKPB
        jmp lg_ref
lg_pcs: lda #2
        STAL LGEPB
        lda #3
        STAL LGMPB
        lda #4
        STAL LGWPB
        rts
; pCount 1 + Pfad lg_path (Destroy)
lg_path0:
        lda #1
        STAL LGDPB
        lda #lg_path
        STAL LGDPB+2
        jsr lg_bank
        STAL LGDPB+4
        lda #$2002
        ldx #LGDPB
        jmp rd_gsos

lg_path:  .word 19
          .byte "*:SYSTEM:GSOS95.LOG"
lg_crash: .word 23
          .byte "*:SYSTEM:GSOS95.ABSTURZ"
lg_ende:  .byte "ENDE"
lg_tab:   .word lg_t0, lg_t1, lg_t2, lg_t3, lg_t4, lg_t5, lg_t6, lg_t7, lg_t8, lg_t9
          .word lg_t10, lg_t11, lg_t12, lg_t13
lg_t0:  .byte 14,"START GS/OS95 "
lg_t1:  .byte 4,"ENDE"
lg_t2:  .byte 19,"Datentraeger Geraet"
lg_t3:  .byte 15,"CD erkannt, Art"
lg_t4:  .byte 12,"CD abspielen"
lg_t5:  .byte 17,"Meldung Nr/Fehler"
lg_t6:  .byte 16,"Programm starten"
lg_t7:  .byte 8,"Neustart"
lg_t8:  .byte 22,"RAM-Laufwerk gesichert"
lg_t9:  .byte 14,"Update geladen"
lg_t10: .byte 17,"MSN Zeile Art/Len"
lg_t11: .byte 19,"MSN Doppelpunkt vor"
lg_t12: .byte 14,"MSN Text P-Reg"
lg_t13: .byte 18,"Dezimalmodus an! P"
LGBUF:  .res 80
LGTAIL: .res 8
LGLEN:  .res 2
LGEV:   .res 2
LGVAL:  .res 2
LGT:    .res 2
LGN:    .res 2
LGREF:  .res 2
LGEOF:  .res 2
LOGBAD: .res 2
LGOPB:  .res 8
LGEPB:  .res 48
LGMPB:  .res 10
LGWPB:  .res 16
LGDPB:  .res 6
LGKPB:  .res 4
LGCPB:  .res 10
LGRPB:  .res 16
