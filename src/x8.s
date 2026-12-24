; ================================================================
; GS/OS95: neunte Codebank (XCODE8, Segment 9 "CODE8"), seit 2.1.80
; Enthaelt: Blocksicherung (bk.inc), Treiber der AppleSqueezer (asrv.inc),
; Baumsymbole (Hilfeseite seit 2.1.85 in X9).
; Wie X5..X7: Datenbank = Hauptbank, eigene Variablen mit LDAL/STAL ...
; ================================================================
        .segment "XCODE8"
FARMODE .set 8
; (2.4.7: Variablen vorn - Adressen, die als Wert geladen werden, muessen unter $FF00 liegen)
; ---------- Variablen dieser Bank ----------
X8SN:   .res 2
X8CN:   .res 2
T8:     .res 100
tk_tab: .word 0, tk_cd, tk_cda, tk_cd, tk_ram, tk_cd, 0, tk_fl
tk_cd: .byte 16,0,0,0,0,0,0,0,16,0,14,15,15,14,14,14,14,0,0,15,14,14,16,14,14,14,0,0,15,14,16,0,16,14,14,0,0,14,14,14,16,14,1,14,0,0,14,14,14,14,14,1,1,0,16,0,0,0,0,0,0,0,16
tk_cda: .byte 16,0,0,0,0,0,0,0,16,0,14,15,15,14,4,4,14,0,0,15,14,14,16,4,14,14,0,0,15,14,16,0,4,14,14,0,0,14,14,14,4,4,1,14,0,0,14,14,4,4,4,1,1,0,16,0,0,0,0,0,0,0,16
tk_ram: .byte 16,16,1,16,1,16,1,16,16,0,0,0,0,0,0,0,0,0,0,5,5,5,5,5,5,5,0,0,5,15,15,5,5,9,5,0,0,0,0,0,0,0,0,0,0,16,16,1,16,1,16,1,16,16,16,16,16,16,16,16,16,16,16
tk_fl: .byte 0,0,0,0,0,0,0,0,16,0,1,14,14,0,14,1,1,0,0,1,14,14,0,14,1,1,0,0,1,1,1,1,1,1,1,0,0,1,15,15,15,15,15,1,0,0,1,15,15,15,15,15,1,0,0,0,0,0,0,0,0,0,0
ss_ktab: .word ss_mon, ss_scan, ss_dfr, ss_dm, ss_find, ss_bak, ss_task, ss_note, ss_knt
ss_mon: .byte 0,0,0,0,0,0,0,0,0,0,13,13,13,13,13,13,10,0,0,13,13,13,13,13,10,13,0,0,13,10,13,13,10,13,13,0,0,13,13,10,10,13,13,13,0,0,0,0,0,0,0,0,0,0,16,16,16,0,0,0,16,16,16,16,0,0,0,0,0,0,0,16,16,16,16,16,16,16,16,16,16
ss_scan: .byte 16,16,16,16,16,16,16,16,10,16,16,16,16,16,16,16,10,10,10,16,16,16,16,16,10,10,16,10,10,16,16,16,10,10,16,16,16,10,10,16,10,10,16,16,16,16,16,10,10,10,16,16,16,16,0,0,0,0,0,0,0,0,0,0,14,14,14,14,14,10,1,0,0,0,0,0,0,0,0,0,0
ss_dfr: .byte 0,0,0,0,0,0,0,0,0,0,4,4,0,4,4,0,7,0,0,4,4,0,4,4,0,7,0,0,0,0,0,0,0,0,0,0,0,4,4,0,7,7,0,15,0,0,4,4,0,7,7,0,15,0,0,0,0,0,0,0,0,0,0,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16,16
ss_dm: .byte 16,0,16,0,16,0,16,0,16,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,0,0,1,1,9,9,9,1,1,0,0,1,1,9,9,9,1,1,0,0,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,16,0,16,0,16,0,16,0,16,16,16,16,16,16,16,16,16,16
ss_find: .byte 16,0,0,0,0,16,16,16,16,0,15,11,11,11,0,16,16,16,0,11,11,11,11,0,16,16,16,0,11,11,11,11,0,16,16,16,16,0,0,0,0,2,16,16,16,16,16,16,16,16,2,2,16,16,16,16,16,16,16,16,2,2,16,16,16,16,16,16,16,16,2,2,16,16,16,16,16,16,16,16,2
ss_bak: .byte 16,16,16,16,10,16,16,16,16,16,16,16,16,10,16,16,16,16,16,16,10,10,10,10,10,16,16,16,16,16,10,10,10,16,16,16,16,16,16,16,10,16,16,16,16,0,0,0,0,0,0,0,0,0,0,14,14,14,14,14,10,1,0,0,0,0,0,0,0,0,0,0,16,16,16,16,16,16,16,16,16
ss_task: .byte 0,0,0,0,0,0,0,0,0,0,13,13,13,13,13,13,15,0,0,15,15,15,15,15,15,15,0,0,15,15,15,15,15,10,15,0,0,15,10,15,15,15,10,15,0,0,15,10,15,10,15,10,15,0,0,15,10,10,10,10,10,15,0,0,0,0,0,0,0,0,0,0,16,16,16,16,16,16,16,16,16
ss_note: .byte 16,16,16,0,0,0,0,0,16,16,16,16,0,16,16,16,0,16,16,16,16,0,16,16,16,0,16,16,16,16,0,16,16,16,0,16,16,16,16,0,16,16,16,0,16,16,0,0,0,16,0,0,0,16,0,0,0,0,16,0,0,0,0,16,0,0,16,16,16,0,0,16,16,16,16,16,16,16,16,16,16
ss_knt: .byte 16,16,16,0,0,16,16,16,16,16,16,0,15,15,0,16,16,16,16,0,15,15,15,15,0,16,16,0,15,15,0,15,15,15,0,16,0,15,15,15,15,15,15,0,16,16,0,0,0,15,15,15,0,16,16,16,16,0,15,15,15,0,16,16,16,0,15,15,15,15,15,0,16,16,0,0,0,0,0,0,0
TKP:    .res 2
TKN:    .res 2
TKI:    .res 2
TKX:    .res 2
TKY:    .res 2



x8_kb:  sta LP2                 ; LP2 = A in dieser Bank
        phk
        phk
        pla
        and #$00FF
        sta LP2+2
        rts
x8_bank:
        phk
        phk
        pla
        and #$00FF
        rts

; ---------- Textpuffer T8 (Laengenbyte + Zeichen) ----------
t8_clr: lda #0
        sep #$20
        STAL T8
        rep #$20
        rts
t8_ch:  phx
        and #$00FF
        pha
        LDAL T8
        and #$00FF
        cmp #96
        bcs @x
        inc a
        sep #$20
        STAL T8
        rep #$20
        tax
        pla
        sep #$20
        STALX T8
        rep #$20
        plx
        rts
@x:     pla
        plx
        rts
; Text A (Laengenbyte + Zeichen, diese Bank) anhaengen
t8_s:   phx
        phy
        jsr x8_kb
        lda [LP2]
        and #$00FF
        STAL X8SN
        ldy #1
@l:     tya
        dec a
        CMPL X8SN
        bcs @e
        lda [LP2],y
        jsr t8_ch
        iny
        bra @l
@e:     ply
        plx
        rts
t8_sl:  ldy LANG
        beq @d
        txa
@d:     jmp t8_s
; Zahl A (16 Bit) dezimal
t8_num: ldx #0
@d:     phx
        ldx #10
        CALL gdiv
        plx
        lda GMR
        pha
        inx
        lda GMC
        bne @d
@o:     pla
        clc
        adc #'0'
        jsr t8_ch
        dex
        bne @o
        rts
t8_draw:
        lda #T8
        sta PDST
        jsr x8_bank
        sta PDST+2
        JSLF xf_ui_s2
        rts
x8_fill:
        CALL setcolor
        CALL fillrect
        rts
; GS/OS-Aufruf A mit Parameterblock X (diese Bank)
x8_gsos:
        STAL X8CN
        jsr x8_bank
        pha
        phx
        LDAL X8CN
        pha
        CALL bz_io              ; 2.2.7: Zugriff zaehlen (Sanduhr)
        jsl $E100B0
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        rts

        .include "x8str.inc"
        .include "bk.inc"
        .include "drvimg.inc"
        .include "tp.inc"
        .include "hd.inc"
        .include "df.inc"
        .include "hm.inc"
        .include "pt.inc"
        .include "x8h.inc"
        .include "drv8.inc"
        .include "scan8.inc"
        .include "sce.inc"              ; 2.1.90: Schach (Engine)
        .include "scu.inc"              ; 2.1.90: Schach (Fenster)
        .include "scdata.inc"
; Einspruenge aus X5 (dskst.inc)
xf_lw8_draw:  jsr lw_draw
              rtl
xf_lw8_click: jsr lw_click
              rtl
xf_lw8_key:   jsr lw_key
              rtl
xf_lw8_title: jsr u8_clr
              jsr lw_title
              jsr u8_draw
              rtl
xf_sk8_draw:  jsr sk_draw
              rtl
xf_sk8_click: jsr sk_click
              rtl
xf_sk8_key:   jsr sk_key
              rtl
xf_sk8_title: jsr u8_clr
              jsr sk_title
              jsr u8_draw
              rtl

; Hilfeseite Tastenkuerzel (about:keys): seit 2.1.85 in x9.s


; ---------- kleine Laufwerkssymbole im Ordnerbaum (tree.s, 9 x 7) ----------
; A = Merkmale der Zeile (Art in Bit 4-6). Zeichnet bei SX, SY+1 und
; rueckt SX um 11 weiter. C=1 gezeichnet, C=0 Standardsymbol nehmen.
xf_tr_kicon:
        lsr
        lsr
        lsr
        lsr
        and #7
        asl
        tax
        LDALX tk_tab
        bne *+4
        clc
        rtl
        STAL TKP
        lda SY
        inc a
        STAL TKY
        lda #63
        STAL TKN
        jsr k8_draw
        lda SX
        clc
        adc #11
        sta SX
        sec
        rtl
; Pixeltabelle TKP (9 breit, TKN Bytes, 16 = durchsichtig) bei SX, TKY
k8_draw:
        lda #0
        STAL TKI
@r:     lda #0
        STAL TKX
@c:     LDAL TKP
        jsr x8_kb
        LDAL TKI
        tay
        lda [LP2],y
        and #$00FF
        cmp #16
        bcs @n
        CALL setcolor
        LDAL TKX
        clc
        adc SX
        sta RX
        LDAL TKY
        sta RY
        lda #1
        sta RW
        sta RH
        CALL fillrect
@n:     INCL TKI
        INCL TKX
        LDAL TKX
        cmp #9
        bcc @c
        INCL TKY
        LDAL TKI
        CMPL TKN
        bcc @r
        rts
; 2.1.87: Startmenue-Symbole (9 x 9) Nr. A (1..) bei SX, SY; RX/RY bleiben
xf_ss_kicon:
        dec a
        asl
        tax
        LDALX ss_ktab
        STAL TKP
        lda RX
        pha
        lda RY
        pha
        lda SY
        STAL TKY
        lda #81
        STAL TKN
        jsr k8_draw
        pla
        sta RY
        pla
        sta RX
        rtl
; 2.1.87: Diskette (Art 7)
; Baum: Typ A, Art X -> Art A (leere Diskettenlaufwerke $0101/$0102 ohne Art: 7)
xf_tb_kfl:
        cpx #0
        bne @a
        sec
        sbc #$0101
        cmp #2
        bcs @a
        lda #7
        rtl
@a:     txa
        rtl
; Laufwerksliste: CDKND = 7, wenn das Geraet ein Diskettenlaufwerk ist
; (Kennung $0003 Apple 3,5 Zoll, $0014 Diskette allgemein, Name .APPLEDISK...)
xf_flkind:
        lda CDKND
        bne @r
        lda dinfo_pb+20
        cmp #$0003
        beq @y
        cmp #$0014
        beq @y
        lda devname_buf+5
        and #$DFDF
        cmp #$5041              ; "AP"
        bne @r
        lda devname_buf+7
        and #$DFDF
        cmp #$4C50              ; "PL"
        bne @r
        lda devname_buf+9
        and #$DFDF
        cmp #$4445              ; "ED"
        bne @r
@y:     lda #7
        sta CDKND
@r:     rtl
FARMODE .set 0
        .segment "CODE"
