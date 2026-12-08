; ================================================================
; GS/OS95 2.1.83: Eigenschaften mit Registerkarten "Allgemein" und
; "Details" (Bank X8). Details: Typ, Hilfstyp, Speicherart, Daten- und
; Ressourcenzweig, Bloecke, Fragmente (ProDOS: Bloecke der Datei ueber
; DRead ab dem Hauptverzeichnis verfolgt) und Zugriffsrechte.
; ================================================================
PD_TY   = WY+15
PD_X1   = WX+6
PD_W1   = 62
PD_X2   = WX+70
PD_W2   = 50

; beim Oeffnen des Fensters (act_props)
xf_ptd_reset:
        lda #0
        STAL PTTAB
        lda #$FFFF
        STAL PTFRG
        rtl
; beim Oeffnen (srcpath = Datei): Fragmente ermitteln
xf_ptd_calc:
        lda MODE
        beq @r
        jsr ptd_frag
@r:     rtl
; C=1 wenn die Karte Details gezeigt wird
xf_ptd_isdet:
        lda MODE                ; Laufwerke: keine Karten
        beq @n
        LDAL PTTAB
        beq @n
        sec
        rtl
@n:     clc
        rtl
; Kartenreiter zeichnen
xf_ptd_strip:
        lda MODE
        bne *+3
        rtl
        lda #0
        jsr ptd_tab
        lda #1
        jsr ptd_tab
        rtl
ptd_tab: pha
        asl
        tax
        LDALX pt_tx
        sta RX
        LDALX pt_tw
        sta RW
        lda #PD_TY
        sta RY
        lda #11
        sta RH
        pla
        pha
        CMPL PTTAB
        beq @a
        lda #GRAY
        bra @f
@a:     lda #WHITE
@f:     CALL setcolor
        CALL fillrect
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        CALL bevel
        jsr t8_clr
        pla
        asl
        tax
        LDALX pt_tt
        pha
        LDALX pt_tte
        tax
        pla
        jsr t8_sl
        lda RX
        clc
        adc #4
        sta SX
        lda #PD_TY+1
        sta SY
        lda #BLACK
        CALL setcolor
        jmp t8_draw
pt_tx:  .word PD_X1, PD_X2
pt_tw:  .word PD_W1, PD_W2
pt_tt:  .word pt_t1, pt_t2
pt_tte: .word pt_t1_en, pt_t2_en

; Klick: C=1 behandelt (Karte gewechselt)
xf_ptd_click:
        lda MODE
        beq @n
        HIT PD_X1,PD_TY,PD_W1,11
        bcc @k2
        lda #0
        bra @s
@k2:    HIT PD_X2,PD_TY,PD_W2,11
        bcc @n
        lda #1
@s:     STAL PTTAB
        CALL redraw_all
        sec
        rtl
@n:     clc
        rtl

; ---------- Karte Details (gfi_pb aktuell) ----------
xf_ptd_draw:
        lda #WY+32
        STAL PTLY
        jsr t8_clr              ; Typ $XX, Hilfstyp $XXXX
        lda #pt_l1
        ldx #pt_l1_en
        jsr t8_sl
        lda gfi_pb+8
        ldx #2
        jsr ptd_hex
        lda #pt_l2
        ldx #pt_l2_en
        jsr t8_sl
        lda gfi_pb+10
        ldx #4
        jsr ptd_hex
        jsr ptd_line
        jsr t8_clr              ; Speicherart
        lda #pt_l3
        ldx #pt_l3_en
        jsr t8_sl
        lda gfi_pb+14
        tax
        LDAL PTFRG              ; selbst gelesen? Dann das nehmen
        cmp #$FFFF
        beq @sg
        LDAL PTST
        tax
@sg:    txa
        cmp #$0D
        bne @s6
        lda #6
        bra @s7
@s6:    cmp #6
        bcc @s7
        lda #0
@s7:    asl
        tax
        LDALX pt_st
        pha
        LDALX pt_ste
        tax
        pla
        jsr t8_sl
        jsr ptd_line
        lda #pt_l4              ; Datenzweig
        ldx #pt_l4_en
        ldy #36
        jsr ptd_bytes
        lda gfi_pb+14
        cmp #5
        bne @nr
        lda #pt_l5              ; Ressourcenzweig
        ldx #pt_l5_en
        ldy #44
        jsr ptd_bytes
@nr:    jsr t8_clr              ; Bloecke
        lda #pt_l6
        ldx #pt_l6_en
        jsr t8_sl
        LDAL PTFRG
        cmp #$FFFF
        beq @bg
        LDAL PTNB
        bra @bn
@bg:    lda gfi_pb+40
        clc
        adc gfi_pb+48
@bn:    jsr t8_num
        jsr ptd_line
        jsr t8_clr              ; Fragmente
        lda #pt_l7
        ldx #pt_l7_en
        jsr t8_sl
        LDAL PTFRG
        cmp #$FFFF
        beq @fq
        jsr t8_num
        LDAL PTFRG
        cmp #2
        bcs @fz
        lda #pt_l7b             ; (am Stueck)
        ldx #pt_l7b_en
        jsr t8_sl
        bra @fl
@fz:    lda #pt_l7c
        ldx #pt_l7c_en
        jsr t8_sl
        bra @fl
@fq:    lda #'-'
        jsr t8_ch
@fl:    jsr ptd_line
        jsr t8_clr              ; Zugriff
        lda #pt_l8
        ldx #pt_l8_en
        jsr t8_sl
        ldx #0
@ac:    phx
        LDALX pt_abit
        and gfi_pb+6
        beq @an
        plx
        phx
        LDALX pt_at
        pha
        LDALX pt_ate
        tax
        pla
        jsr t8_sl
@an:    plx
        inx
        inx
        cpx #8
        bcc @ac
        jsr ptd_line
        rtl
pt_abit: .word $0001, $0002, $0040, $0080
pt_at:  .word pt_a1, pt_a2, pt_a3, pt_a4
pt_ate: .word pt_a1_en, pt_a2_en, pt_a3_en, pt_a4_en
pt_st:  .word pt_s0, pt_s1, pt_s2, pt_s3, pt_s4, pt_s5, pt_s6
pt_ste: .word pt_s0_en, pt_s1_en, pt_s2_en, pt_s3_en, pt_s4_en, pt_s5_en, pt_s6_en
; Zeile zeichnen und weiter
ptd_line:
        LDAL PTLY
        sta SY
        clc
        adc #12
        STAL PTLY
        lda #WX+14
        sta SX
        lda #BLACK
        CALL setcolor
        jmp t8_draw
; A/X Text, Y = Lage der Laenge in gfi_pb (32 Bit) -> "Text N Bytes"
ptd_bytes:
        phy
        pha
        phx
        jsr t8_clr
        plx
        pla
        jsr t8_sl
        jsr ptd_line
        ply                     ; Zahl mit CALL putdec32 hinter den Text
        lda gfi_pb,y
        sta NUMLO
        lda gfi_pb+2,y
        sta NUMHI
        LDAL PTLY
        sec
        sbc #12
        sta SY
        lda #WX+100
        sta SX
        CALL putdec32
        jsr t8_clr
        lda #pt_by
        ldx #pt_by_en
        jsr t8_sl
        jmp t8_draw
; A als Hex mit X Stellen, '$' davor
ptd_hex: STAL PTT
        txa
        STAL PTT2
        lda #'$'
        jsr t8_ch
@l:     LDAL PTT2
        beq @r
        dec a
        STAL PTT2
        asl
        asl
        tax
        LDAL PTT
@s:     cpx #0
        beq @d
        lsr
        dex
        bra @s
@d:     and #$000F
        tax
        LDALX pt_hx
        and #$00FF
        jsr t8_ch
        bra @l
@r:     rts
pt_hx:  .byte "0123456789ABCDEF"

; ---------- Fragmente ermitteln (ProDOS) -> PTFRG ----------
ptd_frag:
        lda #$FFFF
        STAL PTFRG
        ldx #1                  ; Volumenname ":VOL" aus srcpath
@v:     cpx srcpath
        bcs @vx
        lda srcpath+2,x
        and #$00FF
        cmp #':'
        beq @vx
        inx
        bra @v
@vx:    txa
        STAL PTVL
        STAL PTVN
        ldx #0
@vc:    lda srcpath+2,x
        STALX PTVN+2
        inx
        inx
        cpx #34
        bcc @vc
        lda #2                  ; GetDevNumber
        STAL PTGD
        lda #PTVN
        STAL PTGD+2
        jsr x8_bank
        STAL PTGD+4
        lda #$2020
        ldx #PTGD
        jsr x8_gsos
        bcc *+3
        rts
        LDAL PTGD+6
        STAL DFDEV
        pha                     ; Griff wie beim Defragmentieren
        pha
        pea $0000
        pea $5000
        lda USERID
        pha
        pea $C010
        pea $0000
        pea $0000
        TOOL $0902
        pla
        STAL DFHN
        pla
        STAL DFHN+2
        bcc *+3
        rts
        lda #2                  ; Hauptverzeichnis
        STAL PTKEY
        ldx #$2000
        jsr df_rd
        bcc *+5
        jmp @fe
        jsr df_p
        ldy #$2004
        lda [PSRC],y
        and #$00F0
        cmp #$00F0
        beq *+5
        jmp @fe
        ldy #$2029
        lda [PSRC],y
        STAL DFTOT
        ldy #$2023
        lda [PSRC],y
        and #$00FF
        STAL DFEN
        iny
        lda [PSRC],y
        and #$00FF
        STAL DFEPB
        LDAL PTVL               ; ab dem ':' nach dem Volume
@c:     inc a
        STAL PTP
        jsr ptd_comp             ; naechster Teil -> PTC
        jsr ptd_find             ; im Ordner PTKEY suchen -> DFSTY, DFKEY
        bcc *+5
        jmp @fe
        LDAL PTPE
        cmp srcpath
        bcs @last
        LDAL DFSTY
        cmp #$0D
        beq *+5
        jmp @fe
        LDAL DFKEY
        STAL PTKEY
        LDAL PTPE
        bra @c
@last:  LDAL DFSTY
        STAL PTST
        lda #0
        STAL DFN
        STAL DFFRG
        lda #1
        STAL DFCON
        LDAL DFKEY
        STAL DFEXP
        LDAL DFSTY
        cmp #5
        beq @ext
        cmp #4
        bcs @fe
        jsr df_cnt
        bcs @fe
        bra @ok
@ext:   LDAL DFKEY
        STAL DFFKEY
        jsr df_chk
        bcs @fe
        LDAL DFFKEY
        ldx #$2C00
        jsr df_rd
        bcs @fe
        lda #0
        STAL DFFK
@fk:    jsr df_fork
        bcs @fn
        jsr df_cnt
        bcs @fe
@fn:    LDAL DFFK
        bne @ok
        lda #$100
        STAL DFFK
        bra @fk
@ok:    LDAL DFFRG
        inc a
        STAL PTFRG
        LDAL DFN
        STAL PTNB
@fe:    LDAL DFHN+2
        pha
        LDAL DFHN
        pha
        TOOL $1002
        rts
; Teil des Pfads ab PTP bis ':' oder Ende -> PTC (gross), PTPE = Ende
ptd_comp:
        lda #0
        STAL PTCL
        LDAL PTP
        tax
@l:     cpx srcpath
        bcs @e
        lda srcpath+2,x
        and #$00FF
        cmp #':'
        beq @e
        cmp #'a'
        bcc @u
        cmp #'z'+1
        bcs @u
        and #$00DF
@u:     STAL PTT2
        INCL PTCL
        phx
        LDAL PTCL
        tax
        LDAL PTT2
        sep #$20
        STALX PTC
        rep #$20
        plx
        inx
        bra @l
@e:     txa
        STAL PTPE
        rts
; Eintrag PTC im Ordner PTKEY -> DFSTY, DFKEY. C=1 nicht gefunden
ptd_find:
        LDAL PTKEY
        STAL DFDB
        lda #1
        STAL DFDF
@b:     LDAL DFDB
        bne *+5
        jmp @no
        CMPL DFTOT
        bcc *+5
        jmp @no
        ldx #$2000
        jsr df_rd
        bcc *+5
        jmp @no
        LDAL DFDF
        STAL DFEI               ; erster Block: Kopf ueberspringen
        lda #0
        STAL DFDF
@ent:   LDAL DFEI
        CMPL DFEPB
        bcc *+5
        jmp @nb
        LDAL DFEI               ; Lage = 4 + DFEI * DFEN
        STAL DFT
        ldx #0
@m:     LDAL DFT
        beq @mx
        DECL DFT
        txa
        clc
        ADCL DFEN
        tax
        bra @m
@mx:    txa
        clc
        adc #$2004
        STAL DFEO
        tay
        jsr df_p
        lda [PSRC],y
        and #$00FF
        STAL PTT
        lsr
        lsr
        lsr
        lsr
        beq @nx                 ; geloescht
        LDAL PTT
        and #$000F
        CMPL PTCL
        bne @nx
        tax                     ; Namen vergleichen
@cm:    LDAL DFEO
        STAL PTT2
        txa
        clc
        ADCL PTT2
        tay
        lda [PSRC],y
        and #$00FF
        STAL PTT2
        LDALX PTC
        and #$00FF
        CMPL PTT2
        bne @nx
        dex
        bne @cm
        LDAL PTT
        lsr
        lsr
        lsr
        lsr
        STAL DFSTY
        LDAL DFEO
        clc
        adc #$11
        tay
        lda [PSRC],y
        STAL DFKEY
        clc
        rts
@nx:    INCL DFEI
        jmp @ent
@nb:    jsr df_p
        ldy #$2002
        lda [PSRC],y
        STAL DFDB
        jmp @b
@no:    sec
        rts

PTTAB:  .res 2
PTFRG:  .res 2
PTST:   .res 2
PTNB:   .res 2
PTLY:    .res 2
PTT:    .res 2
PTT2:   .res 2
PTVL:   .res 2
PTP:    .res 2
PTPE:   .res 2
PTKEY:  .res 2
PTGD:   .res 8
PTVN:   .res 36
PTC:    .res 34
PTCL:   .res 2
