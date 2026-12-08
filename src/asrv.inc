; ================================================================
; GS/OS95: Treiber der AppleSqueezer beim Start ein- oder ausschalten
; (Bank X8; 2.1.79 in acc.inc, 2.1.80 hierher und erweitert).
; Auf dem Abbild liegen abgeschaltet (Aux-Bit 15) in SYSTEM:DRIVERS:
;   ASRAMDISK  RAM-Laufwerk 32 MB (ProDOS), korrigiert (asram/asram.s)
;   ASRAM224   RAM-Laufwerk 224 MB (HFS), gleiche Quelle mit BIG=1
;   ASSDDRIVER SD-Karte (Brutal Deluxe), unveraendert
; AppleSqueezer mit Kern >= 7: eines der RAM-Laufwerke (Einstellung
; ASZPREF Bit 0: 224 MB) einschalten, das andere aus; SD-faehig: ASSDDRIVER
; ein. Ohne Karte: alle aus. A = 1: etwas eingeschaltet (Hinweis zeigen).
; ASRST: 0 keine AppleSqueezer, 1 eben eingeschaltet, 2 aktiv,
;        3 Treiberdatei fehlt
; ================================================================
ASZPREF = NPREF+2047

xf_asr_boot:
        lda #0
        STAL ASRST
        STAL ASRON
        STAL ASRF32
        STAL ASRF224
        JSLF xf_asr_isas
        lda #0
        rol
        STAL ASRAS              ; 1 = Karte mit Kern >= 7
        JSLF xf_asr_issd
        lda #0
        rol
        ANDL ASRAS
        STAL ASRSD
        lda ASZPREF             ; RAM-Laufwerk 32 oder 224 MB
        and #$0001
        STAL ASRBG
        LDAL ASRAS              ; ASRAMDISK: Karte und nicht 224
        beq @a0
        LDAL ASRBG
        eor #1
@a0:    pha
        lda #asr_p32
        jsr asr_drv
        pla
        LDAL ASRAS              ; ASRAM224: Karte und 224
        beq @b0
        LDAL ASRBG
@b0:    pha
        lda #asr_p224
        jsr asr_drv
        pla
        LDAL ASRSD              ; ASSDDRIVER
        pha
        lda #asr_psd
        jsr asr_drv
        pla
        LDAL ASRAS              ; Zustand fuer den Geraete-Manager
        beq @r
        LDAL ASRF32
        ORAL ASRF224
        bne @st
        lda #3                  ; keine RAM-Treiberdatei
        STAL ASRST
        bra @r
@st:    LDAL ASRON
        bne @on
        lda #2
        STAL ASRST
        bra @r
@on:    lda #1
        STAL ASRST
@r:     LDAL ASRON
        rtl

; Treiberdatei A (Pfad, diese Bank) gewuenscht = 1,s+2 (1 an, 0 aus)
asr_drv:
        STAL ASRPB+2
        jsr asr_bank
        STAL ASRPB+4
        lda #4
        STAL ASRPB
        lda #$2006              ; GetFileInfo
        ldx #ASRPB
        jsr yA_gsos
        lda #0
        rol                     ; 1 = Datei fehlt
        eor #1
        jsr asr_found           ; vorhanden merken (fuer ASRST)
        LDAL ASRFND
        beq @r
        lda 3,s                 ; gewuenscht
        bne @on
        LDAL ASRPB+10           ; aus
        bit #$8000
        bne @r
        ora #$8000
        bra @set
@on:    LDAL ASRPB+10
        bit #$8000
        beq @r
        and #$7FFF
        pha
        lda #1
        STAL ASRON
        pla
@set:   STAL ASRPB+10
        lda #4
        STAL ASRPB
        lda #$2005              ; SetFileInfo
        ldx #ASRPB
        jsr yA_gsos
@r:     rts
; vorhanden (A=1) fuer den Pfad in ASRPB+2 merken
asr_found:
        STAL ASRFND
        LDAL ASRPB+2
        cmp #asr_p32
        bne @b
        LDAL ASRFND
        STAL ASRF32
        rts
@b:     cmp #asr_p224
        bne @r
        LDAL ASRFND
        STAL ASRF224
@r:     rts

; Geraete-Manager, Taste G: 32 <-> 224 MB, gleich umschalten
xf_asr_size:
        lda ASZPREF
        eor #1
        and #$0081
        sep #$20
        sta ASZPREF
        rep #$20
        CALL save_prefs
        JSLF xf_asr_boot
        rtl
; A = 1 bei 224 MB
xf_asr_big:
        lda ASZPREF
        and #$0001
        rtl
xf_asr_st:
        LDAL ASRST
        rtl

; Hinweis im Meldungsfenster (ERRMSG 25)
xf_asr_msg:
        lda #WY+34
        sta SY
        lda #asr_m1
        ldx #asr_m1_en
        jsr @ln
        lda #WY+46
        sta SY
        lda #asr_m2
        ldx #asr_m2_en
        jsr @ln
        lda #WY+58
        sta SY
        lda #asr_m3
        ldx #asr_m3_en
        jsr @ln
        rtl
@ln:    pha
        lda #WX+40
        sta SX
        jsr uA_clr
        pla
        jsr uA_sl
        lda #BLACK
        CALL setcolor
        jmp uA_draw

asr_bank:                       ; 2.2.2: nach X10 verlegt
        phk
        phk
        pla
        and #$00FF
        rts

asr_p32:  .word 26
          .byte "*:SYSTEM:DRIVERS:ASRAMDISK"
asr_p224: .word 25
          .byte "*:SYSTEM:DRIVERS:ASRAM224"
asr_psd:  .word 27
          .byte "*:SYSTEM:DRIVERS:ASSDDRIVER"
ASRPB:  .res 48
ASRST:  .res 2
ASRON:  .res 2
ASRAS:  .res 2
ASRSD:  .res 2
ASRBG:  .res 2
ASRFND: .res 2
ASRF32: .res 2
ASRF224: .res 2
