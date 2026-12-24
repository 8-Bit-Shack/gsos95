; ================================================================
; GS/OS95: Bluescreen wie bei Windows 95 (nur zum Spass, nichts stuerzt ab)
; Wahl-Apfel-C auf dem Schreibtisch ("Chef kommt"). Eine Taste oder ein
; Klick holt den Schreibtisch zurueck. XCODE4 (x4.s).
; ================================================================
BS_X = 22                       ; linker Rand des Textes
xf_bsod:
        CALL cur_hide
        ldx #$1E                ; Palette 0: blau, weiss, grau
@p:     TBL bs_pal
        sta f:$E19E00,x
        dex
        dex
        bpl @p
        ldx #198
        lda #0
@s:     sta f:$E19D00,x         ; alle Zeilen: 320er-Modus, Palette 0
        dex
        dex
        bpl @s
        ldx #0                  ; Schirm blau
        lda #0
@c:     sta f:$E12000,x
        inx
        inx
        cpx #32000
        bcc @c
        lda DXO                 ; Ursprung = Schirm, ganzer Schirm
        pha
        lda DYO
        pha
        stz DXO
        stz DYO
        stz KL
        stz KT
        lda #320
        sta KR
        sta CLIPR
        lda #200
        sta KB
        lda #130                ; Kasten mit "GS/OS95"
        sta RX
        lda #44
        sta RY
        lda #60
        sta RW
        lda #11
        sta RH
        lda #2
        CALL setcolor
        CALL fillrect
        lda #0
        CALL setcolor
        lda #141
        sta SX
        lda #46
        sta SY
        lda #bs_title
        jsr bs_str
        lda #1                  ; Text weiss
        CALL setcolor
        lda #64
        sta SY
        lda #bs_de
        ldx LANG
        beq @l0
        lda #bs_en
@l0:    sta BSP
        JSLF xf_cr_gen          ; Ausnahme, Adresse, Modul: jedes Mal anders
        lda #BS_X
        sta SX
        lda #0
        JSLF xf_cr_bsl
        lda #BS_X
        sta SX
        lda #74
        sta SY
        lda #1
        JSLF xf_cr_bsl
        lda #84
        sta SY
@l:     lda #BS_X
        sta SX
        lda BSP
        jsr x4_kb
        lda [LP2]
        and #$00FF
        cmp #$FF
        beq @w
        pha
        lda BSP
        jsr bs_str
        pla
        sec
        adc BSP
        sta BSP
        lda SY
        clc
        adc #10
        sta SY
        bra @l
@w:     pla
        sta DYO
        pla
        sta DXO
@ev:    pha                     ; warten: Taste oder Klick
        pea $FFFF
        pea $0000
        lda EVPTR
        pha
        TOOL $0A06              ; GetNextEvent
        CALL bz_ok              ; 2.2.6: wartet auf Eingabe, keine Sanduhr
        pla
        beq @ev
        lda EVREC
        cmp #1
        beq @go
        cmp #3
        bne @ev
@go:
        JSLF xf_set_palettes
        CALL desktop_scb
        CALL clip_full
        CALL redraw_all
        CALL cur_show
        rtl

; Text A (Laenge + Zeichen, diese Bank) bei SX/SY
bs_str: sta PDST
        phk
        sep #$20
        pla
        rep #$20
        and #$00FF
        sta PDST+2
        JSLF xf_ui_s2
        rts

bs_pal:   .word $000A,$0FFF,$0AAA,$0000,$0000,$0000,$0000,$0000
          .word $0000,$0000,$0000,$0000,$0000,$0000,$0000,$0FFF
bs_title: .byte 7,"GS/OS95"
bs_de:
        .byte 36,$44,$69,$65,$20,$61,$6B,$74,$75,$65,$6C,$6C,$65,$20,$41,$6E,$77,$65,$6E,$64,$75,$6E,$67,$20,$77,$69,$72,$64,$20,$62,$65,$65,$6E,$64,$65,$74,$2E
        .byte 0
        .byte 43,$2A,$20,$20,$44,$72,$82,$63,$6B,$65,$6E,$20,$53,$69,$65,$20,$65,$69,$6E,$65,$20,$62,$65,$6C,$69,$65,$62,$69,$67,$65,$20,$54,$61,$73,$74,$65,$2C,$20,$75,$6D,$20,$64,$69,$65
        .byte 33,$20,$20,$20,$61,$6B,$74,$75,$65,$6C,$6C,$65,$20,$41,$6E,$77,$65,$6E,$64,$75,$6E,$67,$20,$7A,$75,$20,$62,$65,$65,$6E,$64,$65,$6E,$2E
        .byte 48,$2A,$20,$20,$44,$72,$82,$63,$6B,$65,$6E,$20,$53,$69,$65,$20,$53,$74,$72,$67,$2B,$41,$70,$66,$65,$6C,$2B,$52,$65,$73,$65,$74,$2C,$20,$75,$6D,$20,$64,$65,$6E,$20,$43,$6F,$6D,$70,$75,$74,$65,$72
        .byte 43,$20,$20,$20,$6E,$65,$75,$20,$7A,$75,$20,$73,$74,$61,$72,$74,$65,$6E,$2E,$20,$4E,$69,$63,$68,$74,$20,$67,$65,$73,$70,$65,$69,$63,$68,$65,$72,$74,$65,$20,$44,$61,$74,$65,$6E
        .byte 24,$20,$20,$20,$67,$65,$68,$65,$6E,$20,$64,$61,$62,$65,$69,$20,$76,$65,$72,$6C,$6F,$72,$65,$6E,$2E
        .byte 0
        .byte 51,$44,$72,$82,$63,$6B,$65,$6E,$20,$53,$69,$65,$20,$65,$69,$6E,$65,$20,$62,$65,$6C,$69,$65,$62,$69,$67,$65,$20,$54,$61,$73,$74,$65,$2C,$20,$75,$6D,$20,$66,$6F,$72,$74,$7A,$75,$66,$61,$68,$72,$65,$6E,$20,$5F
        .byte $FF
bs_en:
        .byte 31,$61,$70,$70,$6C,$69,$63,$61,$74,$69,$6F,$6E,$20,$77,$69,$6C,$6C,$20,$62,$65,$20,$74,$65,$72,$6D,$69,$6E,$61,$74,$65,$64,$2E
        .byte 0
        .byte 41,$2A,$20,$20,$50,$72,$65,$73,$73,$20,$61,$6E,$79,$20,$6B,$65,$79,$20,$74,$6F,$20,$74,$65,$72,$6D,$69,$6E,$61,$74,$65,$20,$74,$68,$65,$20,$63,$75,$72,$72,$65,$6E,$74
        .byte 15,$20,$20,$20,$61,$70,$70,$6C,$69,$63,$61,$74,$69,$6F,$6E,$2E
        .byte 51,$2A,$20,$20,$50,$72,$65,$73,$73,$20,$43,$74,$72,$6C,$2B,$41,$70,$70,$6C,$65,$2B,$52,$65,$73,$65,$74,$20,$74,$6F,$20,$72,$65,$73,$74,$61,$72,$74,$20,$79,$6F,$75,$72,$20,$63,$6F,$6D,$70,$75,$74,$65,$72,$2E
        .byte 47,$20,$20,$20,$59,$6F,$75,$20,$77,$69,$6C,$6C,$20,$6C,$6F,$73,$65,$20,$61,$6E,$79,$20,$75,$6E,$73,$61,$76,$65,$64,$20,$69,$6E,$66,$6F,$72,$6D,$61,$74,$69,$6F,$6E,$20,$69,$6E,$20,$61,$6C,$6C
        .byte 16,$20,$20,$20,$61,$70,$70,$6C,$69,$63,$61,$74,$69,$6F,$6E,$73,$2E
        .byte 0
        .byte 27,$50,$72,$65,$73,$73,$20,$61,$6E,$79,$20,$6B,$65,$79,$20,$74,$6F,$20,$63,$6F,$6E,$74,$69,$6E,$75,$65,$20,$5F
        .byte $FF
        .pushseg
        .segment "BSS"
BSP:    .res 2
        .popseg
