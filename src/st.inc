; ================================================================
; GS/OS95 2.1.84: Selbsttest (Fensterart 55, Bank X5)
; Sammelt Werte der echten Maschine in einem Bericht: Systemmonitor-Zeilen
; (Prozessor, Speicher, Versionen, Uhr), Steckplaetze, AppleSqueezer
; (Kern, GS Turbo, HDMI), alle Geraete (Name, Kennung, Groesse, Datentraeger,
; CD-ROM laut SCSI-Abfrage), Absturzprotokoll. M misst RAM-Laufwerk und
; SD-Karte (bk.inc), S speichert den Bericht als *:GSOS95.TEST.
; ================================================================
STKIND = 55
ST_W   = 304
ST_H   = 180
ST_VIS = 15

xf_st_open:
        jsr st_run
        lda #STKIND
        ldx #ST_W
        ldy #ST_H
        jsr x5_open
        rtl

; Bericht neu aufbauen
st_run: lda #0
        STAL G9L
        STAL G9TOP
        STAL STMG
        jsr t5_clr              ; Kopf
        lda #st_h1
        jsr t5_s
        jsr g9_t5
        jsr mo_scan             ; Systemmonitor-Zeilen abgreifen
        lda #1
        STAL STCAP
        jsr mo_lines
        lda #0
        STAL STCAP
        lda #1                  ; Steckplaetze
        STAL STI
@sl:    LDAL STI
        cmp #8
        bcs @as
        jsr t5_clr
        lda #mo_slot
        jsr t5_s
        LDAL STI
        ldx #0
        jsr t5_num
        lda #':'
        jsr t5_ch
        lda #' '
        jsr t5_ch
        LDAL STI
        jsr mo_stype
        asl
        tax
        lda LANG
        beq @de
        LDALX mo_stab_en
        bra @st
@de:    LDALX mo_stab
@st:    jsr t5_s
        jsr g9_t5
        INCL STI
        bra @sl
@as:    jsr st_as               ; AppleSqueezer
        jsr st_devs             ; Geraete
        jsr st_crash            ; Absturzprotokoll
        LDAL STMV               ; Messung (Taste M)
        beq @r
        jsr st_meas
@r:     jsr g9_count
        rts

; Zeile aus dem Systemmonitor (mo_line mit STCAP)
st_cap: jsr g9_t5
        rts

; AppleSqueezer: Kern, GS Turbo, HDMI-Grafik
st_as:  jsr t5_clr
        lda #st_as0
        ldx #st_as0_en
        jsr t5_sl
        JSLF xf_asr_isas
        bcs @y
        lda #st_no
        ldx #st_no_en
        jsr t5_sl
        jmp g9_t5
@y:     lda #st_core
        ldx #st_core_en
        jsr t5_sl
        lda $E2000C
        and #$00FF
        ldx #0
        jsr t5_num
        lda $E2000C
        and #$00FF
        cmp #25
        bcc @nt
        lda #st_turbo
        ldx #st_turbo_en
        jsr t5_sl
@nt:    lda $E2000E
        and #$0008
        beq @ng
        lda #st_gfx
        ldx #st_gfx_en
        jsr t5_sl
@ng:    jmp g9_t5

; alle Geraete: Nummer, Name, Kennung, Groesse, Datentraeger
st_devs:
        jsr t5_clr
        lda #st_dv0
        ldx #st_dv0_en
        jsr t5_sl
        jsr g9_t5
        lda #1
        STAL STI
@l:     LDAL STI
        cmp #48
        bcc *+3
        rts
        STAL STDI+2
        lda #8                  ; DInfo
        STAL STDI
        lda #STDN
        STAL STDI+4
        jsr x5_bnk
        STAL STDI+6
        lda #34
        STAL STDN
        lda #$202C
        ldx #STDI
        jsr x5_gsos
        bcc *+3
        rts                     ; keine weiteren Geraete
        jsr t5_clr
        lda #' '
        jsr t5_ch
        LDAL STI
        ldx #2
        jsr t5_num
        lda #' '
        jsr t5_ch
        LDAL STDN+2             ; Name
        STAL STJ
        ldx #0
@n:     txa
        CMPL STJ
        bcs @nd
        cpx #18
        bcs @nd
        phx
        LDALX STDN+4
        jsr t5_ch
        plx
        inx
        bra @n
@nd:    lda #' '
        jsr t5_ch
        lda #'$'
        jsr t5_ch
        LDAL STDI+20            ; Kennung
        jsr st_hex4
        LDAL STDI+8             ; Blockgeraet: Groesse
        and #$0080
        beq @nb
        lda #' '
        jsr t5_ch
        LDAL STDI+12            ; Bloecke / 2 = KB (bis 32 MB genau)
        bne @mb
        LDAL STDI+10
        lsr
        ldx #0
        jsr t5_num
        lda #st_kb
        jsr t5_s
        bra @nb
@mb:    LDAL STDI+12            ; MB = Bloecke / 2048
        xba
        and #$FF00
        STAL STJ
        LDAL STDI+10
        xba
        and #$00FF
        ORAL STJ
        lsr
        lsr
        lsr
        ldx #0
        jsr t5_num
        lda #st_mb
        jsr t5_s
@nb:    LDAL STI                ; CD-ROM laut SCSI?
        JSLF xf_cd_isrom
        bcc @nc
        lda #st_cd
        jsr t5_s
@nc:    jsr st_vol              ; Datentraeger
        jsr g9_t5
        INCL STI
        jmp @l
; Name des Datentraegers im Geraet STDN anhaengen (Volume)
st_vol: lda #2
        STAL STVP
        lda #STDN+2
        STAL STVP+2
        jsr x5_bnk
        STAL STVP+4
        STAL STVP+8
        lda #STVB
        STAL STVP+6
        lda #36
        STAL STVB
        lda #$2008
        ldx #STVP
        jsr x5_gsos
        bcs @r
        lda #' '
        jsr t5_ch
        LDAL STVB+2
        STAL STJ
        ldx #0
@c:     txa
        CMPL STJ
        bcs @r
        cpx #17
        bcs @r
        phx
        LDALX STVB+4
        jsr t5_ch
        plx
        inx
        bra @c
@r:     rts
; A als 4 Hex-Ziffern
st_hex4:
        STAL STJ
        ldy #4
@l:     LDAL STJ
        xba
        lsr
        lsr
        lsr
        lsr
        and #$000F
        tax
        LDALX st_hx
        and #$00FF
        jsr t5_ch
        LDAL STJ
        asl
        asl
        asl
        asl
        STAL STJ
        dey
        bne @l
        rts
st_hx:  .byte "0123456789ABCDEF"

; Absturzprotokoll vorhanden?
st_crash:
        jsr t5_clr
        lda #st_cr0
        ldx #st_cr0_en
        jsr t5_sl
        lda #2
        STAL STGF
        lda #st_abs
        STAL STGF+2
        jsr x5_bnk
        STAL STGF+4
        lda #$2006
        ldx #STGF
        jsr x5_gsos
        bcs @n
        lda #st_cr1
        ldx #st_cr1_en
        bra @s
@n:     lda #st_cr2
        ldx #st_cr2_en
@s:     jsr t5_sl
        jmp g9_t5
st_abs: .word 23
        .byte "*:SYSTEM:GSOS95.ABSTURZ"

; Messung RAM/SD (bk.inc) und Zeile
st_meas:
        JSLF xf_bk_meas
        jsr t5_clr
        lda #st_m0
        ldx #st_m0_en
        jsr t5_sl
        LDAL BKV1
        ldx #0
        jsr t5_num
        lda #st_m1
        ldx #st_m1_en
        jsr t5_sl
        LDAL BKV2
        ldx #0
        jsr t5_num
        lda #st_m2
        ldx #st_m2_en
        jsr t5_sl
        LDAL BKV3
        ldx #0
        jsr t5_num
        lda #st_kbs
        jsr t5_s
        jmp g9_t5

; ---------- Fenster ----------
stt_draw:
        lda #ST_W
        ldx #ST_H
        jsr x5_bg
        lda #WX+4
        sta RX
        lda #WY+16
        sta RY
        lda #ST_W-8
        sta RW
        lda #ST_VIS*9+4
        sta RH
        lda #WHITE
        jsr x5_fill
        jsr x5_sunk
        lda #WX+7
        sta SX
        lda #WY+18
        sta SY
        lda #ST_VIS
        STAL G9VIS
        lda #48
        STAL G9CW
        jsr g9_show
        lda #WX+6               ; Fusszeile / Meldung
        sta SX
        lda #WY+ST_H-14
        sta SY
        jsr t5_clr
        LDAL STMG
        beq @f
        asl
        tax
        LDALX st_mt-2
        pha
        LDALX st_mte-2
        tax
        pla
        bra @s
@f:     lda #st_foot
        ldx #st_foot_en
@s:     jsr t5_sl
        lda #DKGRAY
        CALL setcolor
        jmp t5_draw
st_mt:  .addr st_ok, st_err
st_mte: .addr st_ok_en, st_err_en

st_key: lda KEYC
        cmp #$1B
        bne @1
        jmp g9_esc
@1:     cmp #$0A
        bne @2
        LDAL G9TOP
        clc
        adc #ST_VIS
        CMPL G9NL
        bcs @rd
        INCL G9TOP
        bra @rd
@2:     cmp #$0B
        bne @3
        LDAL G9TOP
        beq @rd
        DECL G9TOP
        bra @rd
@3:     ora #$20
        cmp #'s'                ; speichern
        bne @4
        lda #st_path
        jsr g9_save
        lda #1
        bcc *+5
        lda #2
        STAL STMG
        bra @rd
@4:     cmp #'m'                ; messen (dauert etwas)
        bne @rd
        lda #1
        STAL STMV
        jsr st_run
@rd:    CALL redraw_win
        rts
st_path: .word 13
        .byte "*:GSOS95.TEST"

STCAP:  .res 2
STMV:   .res 2
STMG:  .res 2
STI:    .res 2
STJ:    .res 2
STDI:   .res 24
STDN:   .res 36
STVP:   .res 10
STVB:   .res 40
STGF:   .res 64                 ; (GetFileInfo: Platz fuer alle Felder)
