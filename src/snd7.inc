; ================================================================
; GS/OS95: Klaenge (Bank X7)
; 1) Systemklaenge, zur Laufzeit erzeugt (11 kHz, 8 Bit) und mit dem
;    Free-Form-Synthesizer (Generator 2) gespielt: Ding (Chat-Nachricht),
;    Bumm (Treffer/versenkt), Platsch (Wasser), Tada (fertig).
;    Aus, wenn in den Einstellungen der Ton aus ist (SNDOFF).
; 2) Medienwiedergabe (Fensterart 50): Doppelklick auf eine .WAV-Datei
;    (8 oder 16 Bit, Mono/Stereo) laedt den Klang in einen Griff und spielt
;    ihn; Knoepfe Abspielen/Stopp. (IIgs-Klangdateien $D8 spielt der
;    Explorer wie bisher selbst.)
; Der DOC beendet einen Klang bei einem Nullbyte: Daten 1..255.
; ================================================================
MPKIND = 50
MP_W   = 224
MP_H   = 74

; ---------- Systemklang A (0 Ding, 1 Bumm, 2 Platsch, 3 Tada, 4 Auf, 5 Zu, 6 Meldung) ----------
xf_snd_fx:
        STAL FXSEL
        lda SNDOFF
        beq *+5
        jmp @r
        JSLF xf_snd_up
        bcc *+5
        jmp @r
        jsr fx_buf              ; Puffer (8 KB, einmal)
        bcc *+5
        jmp @r
        jsr fx_gen              ; Klang erzeugen -> FXN Bytes
        pea $0004               ; laufenden Effekt beenden (Generator 2)
        TOOL $0F08              ; FFStopSound
        LDAL FXHND              ; Wellenform
        STAL FXPB
        LDAL FXHND+2
        STAL FXPB+2
        LDAL FXN                ; Seiten
        xba
        and #$00FF
        inc a
        STAL FXPB+4
        LDAL FXFRQ              ; 11 kHz (2.4.12: das Klavier stellt die Tonhoehe)
        STAL FXPB+6
        lda #214
        STAL FXFRQ
        lda #$A000              ; DOC-Speicher ab $A000 (der Startklang nutzt $8000)
        STAL FXPB+8
        lda #3
        STAL FXPB+10
        lda #0
        STAL FXPB+12
        STAL FXPB+14
        lda #220
        STAL FXPB+16
        JSLF xf_mu_dtoff        ; 2.3.0: die Musik gibt den Ton-Einsprung solange frei
        bcs @r                  ; (gestreamtes Stueck: kein Klang)
        pea $0201               ; Generator 2, Free-Form
        jsr fx_bank
        pha
        pea FXPB
        TOOL $0E08              ; FFStartSound
@r:     rtl
fx_bank:
        phk
        phk
        pla
        and #$00FF
        rts
; Griff fuer die Effekte (8 KB)
fx_buf: LDAL FXHD
        ORAL FXHD+2
        bne @p
        pha
        pha
        pea $0000
        pea $2000
        lda USERID
        pha
        pea $C014
        pea $0000
        pea $0000
        TOOL $0902
        pla
        STAL FXHD
        pla
        STAL FXHD+2
        bcc @p
        lda #0
        STAL FXHD
        STAL FXHD+2
        sec
        rts
@p:     LDAL FXHD
        sta PSRC
        LDAL FXHD+2
        sta PSRC+2
        ldy #2
        lda [PSRC],y
        tax
        lda [PSRC]
        sta PSRC
        stx PSRC+2
        STAL FXHND
        txa
        STAL FXHND+2
        clc
        rts
; Klang FXSEL nach [PSRC] erzeugen; FXN = Laenge
; Tabelle je Klang: Laenge, Periode 1, Periode 2 (0 = Rauschen), Wechsel nach, Abklingen alle n
fx_tab: .word 4400, 12, 9, 1400, 18   ; Ding: 920 Hz, dann 1225 Hz
        .word 5500, 0, 0, 0, 22       ; Bumm: tiefes Rauschen
        .word 2800, 0, 0, 0, 11       ; Platsch: helles Rauschen
        .word 7600, 21, 14, 2600, 30  ; Tada: 525 Hz, dann 787 Hz
        .word 1300, 20, 13, 550, 11   ; 2.4.0 Klangschema - Auf: 551 Hz, dann 848 Hz
        .word 1300, 13, 20, 550, 11   ; Zu: 848 Hz, dann 551 Hz
        .word 3600, 50, 67, 1500, 30  ; Meldung: 220 Hz, dann 165 Hz
        .word 500, 8, 6, 250, 5       ; 2.4.11 Tick (Spiele): kurz, 1378 Hz, dann 1837 Hz
fx_gen: LDAL FXSEL
        and #$0007
        asl
        sta TMP
        asl
        asl
        clc
        adc TMP                 ; * 10
        tax
        LDALX fx_tab
        STAL FXN
        LDALX fx_tab+2
        STAL FXP1
        LDALX fx_tab+4
        STAL FXP2
        LDALX fx_tab+6
        STAL FXSW
        LDALX fx_tab+8
        STAL FXDK
        lda #100                ; Lautstaerke (Ausschlag um 128)
        STAL FXA
        lda #0
        STAL FXPH
        STAL FXDC
        STAL FXLP
        lda #$ACE1
        STAL FXRN
        ldy #0
@l:     tya
        CMPL FXN
        bcc *+5
        jmp @e
        CMPL FXSW               ; zweiter Ton
        bne @np
        LDAL FXP2
        STAL FXP1
@np:    LDAL FXP1
        beq @noise
        INCL FXPH               ; Rechteck
        LDAL FXPH
        CMPL FXP1
        bcc @h
        lda #0
        STAL FXPH
@h:     LDAL FXP1
        lsr
        CMPL FXPH
        bcc @lo
        lda #128
        clc
        ADCL FXA
        jmp @put
@lo:    lda #128
        sec
        SBCL FXA
        bra @put
@noise: LDAL FXRN               ; Rauschen (Galois-LFSR), geglaettet
        lsr
        bcc @nn
        eor #$B400
@nn:    STAL FXRN
        and #$00FF
        sec
        sbc #128
        STAL FXT
        LDAL FXSEL                ; Bumm: staerker glaetten (tiefer)
        cmp #1
        bne @n2
        LDAL FXLP
        asl
        asl
        sec
        SBCL FXLP
        clc
        ADCL FXT
        cmp #$8000
        ror
        cmp #$8000
        ror
        STAL FXLP
        bra @n3
@n2:    LDAL FXLP
        clc
        ADCL FXT
        cmp #$8000
        ror
        STAL FXLP
@n3:    LDAL FXLP               ; * Lautstaerke / 128
        STAL FXT
        LDAL FXA
        cmp #64
        bcs @n4
        LDAL FXT                ; leiser: halbieren
        cmp #$8000
        ror
        STAL FXT
@n4:    LDAL FXT
        clc
        adc #128
@put:   cmp #1                  ; 1..255
        bpl *+5
        lda #1
        cmp #256
        bcc *+5
        lda #255
        sep #$20
        sta [PSRC],y
        rep #$20
        INCL FXDC               ; abklingen
        LDAL FXDC
        CMPL FXDK
        bcc @nx
        lda #0
        STAL FXDC
        LDAL FXA
        beq @nx
        dec a
        STAL FXA
@nx:    iny
        jmp @l
@e:     lda #0                  ; Ende: Nullbyte (Stopp) und Rest still
@z:     cpy #$2000
        bcs @r
        sep #$20
        sta [PSRC],y
        rep #$20
        iny
        bra @z
@r:     rts

; ================= Medienwiedergabe =================
; Einsprung aus dem Explorer (xf_sx_try): C=1 behandelt
xf_mp_try:
        jsr mp_kind
        bcc *+4
        clc
        rtl
        ldx #0
@c:     lda srcpath,x
        STALX MPPATH
        inx
        inx
        cpx #200
        bcc @c
        jsr mp_load
        lda #MPKIND
        ldx #MP_W
        ldy #MP_H
        JSLF xf_x6open
        LDAL MPST
        cmp #1
        bne @d
        jsr mp_play
@d:     CALL redraw_win
        sec
        rtl
; .WAV am Namen. C=1 nein
mp_kind:
        lda srcpath
        cmp #5
        bcc @t
        tax
        lda srcpath,x           ; "AV"
        ora #$2020
        cmp #$7661
        bne @t
        lda srcpath-1,x
        and #$00FF
        ora #$0020
        cmp #'w'
        bne @t
        lda srcpath-2,x
        and #$00FF
        cmp #'.'
        bne @t
        lda #1
        STAL MPWAV
        clc
        rts
@t:     sec                     ; ($D8-Dateien spielt der Explorer selbst)
        rts
; Datei laden: Griff MPHD, Klangdaten ab MPDO, Laenge MPLEN (32 Bit), Rate MPRATE
mp_load:
        lda #0
        STAL MPST
        jsr mp_stop
        jsr mp_free
        lda #2                  ; Open
        STAL MPPB
        lda #MPPATH
        STAL MPPB+4
        jsr fx_bank
        STAL MPPB+6
        lda #$2010
        jsr mp_gsos
        bcc *+5
        jmp @bad
        LDAL MPPB+2
        STAL MPREF
        lda #$2019              ; GetEOF
        lda #2
        STAL MPPB
        lda #$2019
        jsr mp_gsos
        LDAL MPPB+4
        STAL MPEOF
        LDAL MPPB+6
        STAL MPEOF+2
        cmp #8                  ; hoechstens 512 KB
        bcc *+5
        jmp @bc
        LDAL MPEOF
        ORAL MPEOF+2
        bne *+5
        jmp @bc
        pha                     ; Griff
        pha
        LDAL MPEOF+2
        pha
        LDAL MPEOF
        pha
        lda USERID
        pha
        pea $C004               ; fest, seitenbuendig
        pea $0000
        pea $0000
        TOOL $0902
        pla
        STAL MPHD
        pla
        STAL MPHD+2
        bcc *+5
        jmp @bc
        jsr mp_ptr
        lda #4                  ; alles lesen
        STAL MPPB
        lda PSRC
        STAL MPPB+4
        lda PSRC+2
        STAL MPPB+6
        LDAL MPEOF
        STAL MPPB+8
        LDAL MPEOF+2
        STAL MPPB+10
        lda #$2012
        jsr mp_gsos
        php
        jsr mp_close
        plp
        bcc *+5
        jmp @bf
        lda #11025
        STAL MPRATE
        lda #0
        STAL MPDO
        STAL MPDO+2
        LDAL MPEOF
        STAL MPLEN
        LDAL MPEOF+2
        STAL MPLEN+2
        lda #1                  ; 1 Kanal, 8 Bit ohne Vorzeichen
        STAL MPCH
        lda #8
        STAL MPBITS
        LDAL MPWAV
        beq @cv
        jsr mp_wav              ; Kopf auswerten
        bcc *+5
        jmp @bf
@cv:    jsr mp_conv             ; nach 8 Bit Mono 1..255 umrechnen
        lda #1
        STAL MPST
        rts
@bc:    jsr mp_close
@bad:   lda #3                  ; nicht lesbar
        STAL MPST
        rts
@bf:    jsr mp_free
        lda #3
        STAL MPST
        rts
; WAV: "RIFF" .. "WAVE", Teile durchgehen bis "fmt " und "data"
mp_wav: jsr mp_ptr
        ldy #0
        lda [PSRC],y
        cmp #$4952              ; "RI"
        beq *+5
        jmp @no
        ldy #8
        lda [PSRC],y
        cmp #$4157              ; "WA"
        beq *+5
        jmp @no
        lda #12                 ; erster Teil
        STAL MPT
@ch:    LDAL MPT
        clc
        adc #8
        CMPL MPEOF
        bcc *+5
        jmp @no
        LDAL MPEOF+2
        bne @g
        LDAL MPT
        clc
        adc #8
        CMPL MPEOF
        bcc *+5
        jmp @no
@g:     LDAL MPT
        tay
        lda [PSRC],y
        cmp #$6D66              ; "fm"
        bne @d
        tya                     ; Kanaele, Rate, Bits
        clc
        adc #10
        tay
        lda [PSRC],y
        STAL MPCH
        iny
        iny
        lda [PSRC],y
        STAL MPRATE
        tya
        clc
        adc #10
        tay
        lda [PSRC],y
        STAL MPBITS
        bra @nx
@d:     cmp #$6164              ; "da"
        bne @nx
        tya                     ; Daten ab T+8, Laenge
        clc
        adc #8
        STAL MPDO
        lda #0
        STAL MPDO+2
        iny
        iny
        iny
        iny
        lda [PSRC],y
        STAL MPLEN
        iny
        iny
        lda [PSRC],y
        STAL MPLEN+2
        LDAL MPBITS             ; Format plausibel?
        cmp #8
        beq @ok
        cmp #16
        bne @no
@ok:    LDAL MPCH
        beq @no
        cmp #3
        bcs @no
        clc
        rts
@nx:    LDAL MPT                ; naechster Teil (Laenge +4, gerade)
        tay
        iny
        iny
        iny
        iny
        lda [PSRC],y
        inc a
        and #$FFFE
        clc
        adc #8
        clc
        ADCL MPT
        bcs @no
        STAL MPT
        jmp @ch
@no:    sec
        rts
; ab MPDO nach Griffanfang: je Bild ein Byte (Mono, 8 Bit, 1..255), Laenge -> MPN (32 Bit)
mp_conv:
        jsr mp_ptr
        LDAL MPBITS             ; Bytes je Bild: Kanaele * Bits/8
        lsr
        lsr
        lsr
        STAL MPT
        LDAL MPCH
        cmp #2
        bne @1
        LDAL MPT
        asl
        STAL MPT
@1:     lda #0                  ; Quelle Q = MPDO (32 Bit), Ziel Z = 0
        STAL MPZ
        STAL MPZ+2
        LDAL MPDO
        STAL MPQ
        LDAL MPDO+2
        STAL MPQ+2
        LDAL MPLEN              ; Ende der Quelle
        clc
        ADCL MPDO
        STAL MPQE
        LDAL MPLEN+2
        ADCL MPDO+2
        STAL MPQE+2
@l:     LDAL MPQ+2              ; Q < Ende?
        CMPL MPQE+2
        bcc @g
        bne @e
        LDAL MPQ
        CMPL MPQE
        bcs @e
@g:     jsr mp_qrd              ; Byte an Q (bei 16 Bit das obere)
        STAL MPV
        LDAL MPBITS
        cmp #16
        bne @8
        LDAL MPQ                ; 16 Bit: oberes Byte mit Vorzeichen -> +128
        inc a
        STAL MPQ1
        jsr mp_q1rd
        clc
        adc #128
        and #$00FF
        STAL MPV
@8:     LDAL MPV
        bne @nz
        lda #1
@nz:    jsr mp_zwr
        clc                     ; Q += Bytes je Bild
        LDAL MPQ
        ADCL MPT
        STAL MPQ
        bcc @l
        INCL MPQ+2
        bra @l
@e:     LDAL MPZ
        STAL MPN
        LDAL MPZ+2
        STAL MPN+2
        rts
; Byte an [PSRC]+MPQ (32 Bit)
mp_qrd: LDAL MPQ
        STAL MPA
        LDAL MPQ+2
        STAL MPA+2
        bra mp_ard
mp_q1rd:
        LDAL MPQ1
        STAL MPA
        LDAL MPQ+2
        STAL MPA+2
        LDAL MPQ1
        bne mp_ard
        INCL MPA+2
mp_ard: jsr mp_lp
        lda [LP2]
        and #$00FF
        rts
; Byte A nach [PSRC]+MPZ, MPZ++
mp_zwr: pha
        LDAL MPZ
        STAL MPA
        LDAL MPZ+2
        STAL MPA+2
        jsr mp_lp
        pla
        sep #$20
        sta [LP2]
        rep #$20
        INCL MPZ
        bne @r
        INCL MPZ+2
@r:     rts
; LP2 = PSRC + MPA (32 Bit)
mp_lp:  LDAL MPA
        clc
        adc PSRC
        sta LP2
        LDAL MPA+2
        adc PSRC+2
        sta LP2+2
        rts
; abspielen / anhalten
mp_play:
        LDAL MPHD
        ORAL MPHD+2
        bne *+5
        jmp @r
        lda SNDOFF
        beq *+5
        jmp @r
        JSLF xf_snd_up
        bcc *+5
        jmp @r
        jsr mp_stop
        jsr mp_ptr
        LDAL MPN                ; Nullbyte ans Ende (Stopp)
        STAL MPZ
        LDAL MPN+2
        STAL MPZ+2
        lda #0
        jsr mp_zwr
        lda PSRC
        STAL MPFP
        lda PSRC+2
        STAL MPFP+2
        LDAL MPN+1              ; Seiten
        inc a
        STAL MPFP+4
        LDAL MPRATE             ; Frequenz: Rate * 32 / 1645 = Rate / 51,4
        ldx #51
        CALL gdiv
        STAL MPFP+6
        lda #$8000
        STAL MPFP+8
        lda #4                  ; Puffer 4 KB
        STAL MPFP+10
        lda #0
        STAL MPFP+12
        STAL MPFP+14
        lda #255
        STAL MPFP+16
        JSLF xf_mu_dtoff        ; 2.3.0: die Musik gibt den Ton-Einsprung solange frei
        bcs @r                  ; (gestreamtes Stueck: kein Klang)
        pea $0101               ; Generator 1 (2.2.8: Oszillatoren 2/3; ab 6 spielt die Musik mit bis zu 12 Kanaelen)
        jsr fx_bank
        pha
        pea MPFP
        TOOL $0E08              ; FFStartSound
        lda #2
        STAL MPST
@r:     rts
mp_stop:
        pea $0002               ; Generator 1
        TOOL $0F08              ; FFStopSound
        LDAL MPST
        cmp #2
        bne @r
        lda #1
        STAL MPST
@r:     rts
mp_close:
        LDAL MPREF
        beq @r
        STAL MPPB+2
        lda #1
        STAL MPPB
        lda #$2014
        jsr mp_gsos
        lda #0
        STAL MPREF
@r:     rts
mp_free:
        LDAL MPHD
        ORAL MPHD+2
        beq @r
        LDAL MPHD+2
        pha
        LDAL MPHD
        pha
        TOOL $1002
        lda #0
        STAL MPHD
        STAL MPHD+2
@r:     rts
mp_ptr: LDAL MPHD
        sta PSRC
        LDAL MPHD+2
        sta PSRC+2
        ldy #2
        lda [PSRC],y
        tax
        lda [PSRC]
        sta PSRC
        stx PSRC+2
        rts
mp_gsos:
        STAL MPGN
        jsr fx_bank
        pha
        pea MPPB
        LDAL MPGN
        pha
        CALL bz_io              ; 2.2.7: Zugriff zaehlen (Sanduhr)
        jsl $E100B0
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        rts
; GetFileInfo mit dem Pfad in der Hauptbank (MPPB+2/+4 schon gesetzt)
mp_gsos0:
        STAL MPGN
        jsr fx_bank
        pha
        pea MPPB
        LDAL MPGN
        pha
        CALL bz_io              ; 2.2.7: Zugriff zaehlen (Sanduhr)
        jsl $E100B0
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        rts

; ---------- Fenster ----------
xf_mpw_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #MP_W-4
        sta RW
        lda #MP_H-16
        sta RH
        lda #GRAY
        jsr x7_fill
        jsr t7_clr              ; Name
        LDAL MPPATH
        tax
@f:     dex
        bmi @f0
        LDALX MPPATH+2
        and #$00FF
        cmp #':'
        bne @f
@f0:    inx
@fn:    txa
        CMPL MPPATH
        bcs @fe
        LDALX MPPATH+2
        jsr t7_ch
        inx
        bra @fn
@fe:    lda #WX+6
        sta SX
        lda #WY+18
        sta SY
        jsr mp_blk
        jsr t7_clr              ; Laenge in Sekunden, Rate
        LDAL MPST
        cmp #3
        bne @in
        lda #mp_tbad
        ldx #mp_tbad_en
        jsr t7_sl
        bra @id
@in:    LDAL MPN                ; Sekunden = Bilder / Rate
        STAL MPA
        LDAL MPN+2
        STAL MPA+2
        lda #0
        STAL MPSEC
@sl:    LDAL MPA+2
        bne @ss
        LDAL MPA
        CMPL MPRATE
        bcc @sd
@ss:    LDAL MPA
        sec
        SBCL MPRATE
        STAL MPA
        LDAL MPA+2
        sbc #0
        STAL MPA+2
        INCL MPSEC
        bra @sl
@sd:    LDAL MPSEC
        jsr t7_num
        lda #mp_tsec
        ldx #mp_tsec_en
        jsr t7_sl
        LDAL MPRATE
        jsr t7_num
        lda #mp_thz
        ldx #mp_thz_en
        jsr t7_sl
        LDAL MPST
        cmp #2
        bne @id
        lda #mp_tplay
        ldx #mp_tplay_en
        jsr t7_sl
@id:    lda #WX+6
        sta SX
        lda #WY+31
        sta SY
        jsr mp_blk
        lda #0                  ; Knoepfe Abspielen, Stopp
        STAL MPI
@b:     LDAL MPI
        cmp #2
        bcs @r
        ldx #100
        CALL gmul
        clc
        adc #WX+6
        sta RX
        lda #WY+MP_H-22
        sta RY
        lda #94
        sta RW
        lda #14
        sta RH
        lda #GRAY
        jsr x7_fill
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        CALL bevel
        jsr t7_clr
        LDAL MPI
        asl
        tax
        lda LANG
        beq @bd
        LDALX mp_bte
        bra @bs
@bd:    LDALX mp_btt
@bs:    jsr t7_s
        lda RX
        clc
        adc #6
        sta SX
        lda #WY+MP_H-19
        sta SY
        jsr mp_blk
        INCL MPI
        bra @b
@r:     rtl
mp_blk: lda #BLACK
        CALL setcolor
        jmp t7_draw
mp_btt: .addr mp_tpl, mp_tst
mp_bte: .addr mp_tpl_en, mp_tst_en
xf_mpw_click:
        CALL lmy
        cmp #WY+MP_H-22
        bcc @r
        CALL lmx
        sec
        sbc #WX+6
        bcc @r
        ldx #100
        CALL gdiv
        cmp #2
        bcs @r
        cmp #0
        bne @s
        jsr mp_play
        bra @d
@s:     jsr mp_stop
@d:     CALL redraw_win
@r:     rtl
xf_mpw_key:
        lda EVREC+2
        and #$007F
        cmp #$1B
        bne @1
        jsr mp_stop
        jsr mp_free
        CALL close_win
        CALL redraw_all
        rtl
@1:     cmp #' '                ; Leertaste: abspielen/anhalten
        bne @r
        LDAL MPST
        cmp #2
        beq @st
        jsr mp_play
        bra @d
@st:    jsr mp_stop
@d:     CALL redraw_win
@r:     rtl

; ---------- Variablen ----------
MPPATH: .res 262
MPPB:   .res 48
MPFP:   .res 20
FXPB:   .res 20
MPHD:   .res 4
MPEOF:  .res 4
MPDO:   .res 4
MPLEN:  .res 4
MPN:    .res 4
MPQ:    .res 4
MPQE:   .res 4
MPZ:    .res 4
MPA:    .res 4
FXHD:   .res 4
FXHND:  .res 4
MPST:   .res 2                  ; 0 -, 1 bereit, 2 spielt, 3 nicht lesbar
MPWAV:  .res 2
MPREF:  .res 2
MPRATE: .res 2
MPCH:   .res 2
MPBITS: .res 2
MPT:    .res 2
MPV:    .res 2
MPQ1:   .res 2
MPSEC:  .res 2
MPI:    .res 2
MPGN:   .res 2
FXSEL:    .res 2
FXFRQ:  .word 214
FXN:    .res 2
FXP1:   .res 2
FXP2:   .res 2
FXSW:   .res 2
FXDK:   .res 2
FXA:    .res 2
FXPH:   .res 2
FXDC:   .res 2
FXLP:   .res 2
FXRN:   .res 2
FXT:    .res 2
