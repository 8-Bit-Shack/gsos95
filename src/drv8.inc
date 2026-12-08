; 2.1.83: nach X8 verlegt (vorher X5)
; ================================================================
; GS/OS95: Laufwerkseigenschaften (Fensterart 31), Bank X5
; Name, Dateisystem, belegt/frei/Kapazitaet und eine Torte in 3D wie bei
; Windows 95 (blau belegt, rosa frei). < > wechselt das Laufwerk.
; Knoepfe: ScanDisk, Defragmentieren (Fensterart 32), OK.
; ================================================================
LWKIND = 31
LW_W   = 244
LW_H   = 172
LW_CX  = WX+122                 ; Mitte der Torte
LW_CY  = WY+107
LW_B   = 24                     ; halbe Hoehe (halbe Breite 48)
LW_D   = 8                      ; Dicke
LWMAX  = 10                     ; Laufwerke

xf_lw_open:
        jsr lw_scan
        lda #LWKIND
        ldx #LW_W
        ldy #LW_H
        jsr y8_open
        rtl

lw_title:
        lda #lw_ttl
        ldx #lw_ttl_en
        jsr u8_sl
        LDAL LWN
        beq @n
        jmp lw_name
@n:     rts

; Name des gewaehlten Laufwerks an U8T
lw_name:
        LDAL LWSEL
        jsr lw_rec
        lda #0
        STAL LWI
@l:     LDAL LWI
        cmp #16
        bcs @e
        clc
        ADCL LWP
        tax
        LDALX LWNM
        and #$00FF
        beq @e
        jsr u8_ch
        INCL LWI
        bra @l
@e:     rts
; Satz A -> LWP = A*16 (Name), LWQ = A*2 (Woerter), LWR = A*4 (lange Werte)
lw_rec: asl
        STAL LWQ
        asl
        STAL LWR
        asl
        asl
        STAL LWP
        rts

; ---------- Laufwerke suchen (DInfo, Volume) ----------
lw_scan:
        lda #0
        STAL LWN
        STAL LWSEL
        lda #1
        STAL LWDEV
        phk                     ; Zeiger der Parameterbloecke auf diese Bank
        phk
        pla
        and #$00FF
        STAL LWPI+6
        STAL LWPV+4
        STAL LWPV+8
        lda #LWDN
        STAL LWPI+4
        lda #LWDN+2
        STAL LWPV+2
        lda #LWVN
        STAL LWPV+6
@l:     LDAL LWN
        cmp #LWMAX
        bcc *+5
        jmp @r
        lda #36
        STAL LWDN
        STAL LWVN
        lda #2
        STAL LWPI
        LDAL LWDEV
        STAL LWPI+2
        lda #$202C              ; DInfo
        ldx #LWPI
        jsr y8_gsos
        bcc @ok
        cmp #$0011              ; keine weiteren Geraete
        bne *+5
        jmp @r
        jmp @nx
@ok:    lda #6
        STAL LWPV
        lda #$2008              ; Volume
        ldx #LWPV
        jsr y8_gsos
        bcc *+5
        jmp @nx
        LDAL LWN
        jsr lw_rec
        LDAL LWQ
        tax
        LDAL LWDEV
        STALX LWDV
        LDAL LWPV+18            ; Dateisystem
        STALX LWFS
        LDAL LWPV+20
        STALX LWBS
        LDAL LWR
        tax
        LDAL LWPV+10
        STALX LWTOT
        LDAL LWPV+12
        STALX LWTOT+2
        LDAL LWPV+14
        STALX LWFRE
        LDAL LWPV+16
        STALX LWFRE+2
        ; Name ohne ':' (hoechstens 15 Zeichen)
        lda #0
        STAL LWI
        STAL LWJ
@nl:    LDAL LWI
        CMPL LWVN+2
        bcs @ne
        tax
        LDALX LWVN+4
        and #$00FF
        cmp #':'
        beq @ns
        pha
        LDAL LWJ
        cmp #15
        bcs @nf
        clc
        ADCL LWP
        tax
        pla
        sep #$20
        STALX LWNM
        rep #$20
        INCL LWJ
        bra @ns
@nf:    pla
@ns:    INCL LWI
        bra @nl
@ne:    LDAL LWJ
        clc
        ADCL LWP
        tax
        lda #0
        sep #$20
        STALX LWNM
        rep #$20
        INCL LWN
@nx:    INCL LWDEV
        cmp #33
        bcs @r
        jmp @l
@r:     rts

; ---------- Werte des gewaehlten Laufwerks: KB belegt/frei/gesamt ----------
; X5A/X5A+2 = Bloecke -> KB (Blockgroesse 512 oder 1024)
lw_kb:  ldx LWQ
        LDALX LWBS
        cmp #1024
        beq @r
        LDAL X5A+2
        lsr
        STAL X5A+2
        LDAL X5A
        ror
        STAL X5A
@r:     rts
lw_load:
        LDAL LWSEL
        jsr lw_rec
        LDAL LWR
        tax
        LDALX LWTOT
        STAL LWT
        LDALX LWTOT+2
        STAL LWT+2
        LDALX LWFRE
        STAL LWF
        LDALX LWFRE+2
        STAL LWF+2
        LDAL LWT                ; belegt = gesamt - frei
        sec
        SBCL LWF
        STAL LWU
        LDAL LWT+2
        SBCL LWF+2
        STAL LWU+2
        rts

; ---------- Zeichnen ----------
lw_draw:
        lda #LW_W
        ldx #LW_H
        jsr y8_bg
        LDAL LWN
        bne @g
        lda #WX+8
        sta SX
        lda #WY+24
        sta SY
        lda #lw_none
        ldx #lw_none_en
        jsr u8_at
        jmp lw_btns
@g:     jsr lw_load
        lda #BLACK
        CALL setcolor
        jsr u8_clr              ; Name
        jsr lw_name
        lda #WX+8
        sta SX
        lda #WY+20
        sta SY
        jsr u8_draw
        lda #0                  ; < >
        jsr lw_srect
        jsr u8_clr
        lda #'<'
        jsr u8_ch
        jsr y8_btn
        lda #1
        jsr lw_srect
        jsr u8_clr
        lda #'>'
        jsr u8_ch
        jsr y8_btn
        lda #WX+8               ; Trennlinie
        sta RX
        lda #WY+31
        sta RY
        lda #LW_W-16
        sta RW
        lda #1
        sta RH
        lda #DKGRAY
        jsr y8_fill
        inc RY
        lda #WHITE
        jsr y8_fill
        jsr u8_clr              ; Dateisystem
        lda #lw_fs
        ldx #lw_fs_en
        jsr u8_sl
        LDAL LWQ
        tax
        LDALX LWFS
        cmp #14
        bcc @f
        lda #0
@f:     asl
        tax
        LDALX lw_fst
        jsr u8_s
        lda #WX+8
        sta SX
        lda #WY+36
        sta SY
        lda #BLACK
        CALL setcolor
        jsr u8_draw
        ; belegt / frei / Kapazitaet
        lda #4
        ldx #WY+49
        ldy #0
        jsr lw_row
        lda #8
        ldx #WY+60
        ldy #1
        jsr lw_row
        lda #$FFFF
        ldx #WY+73
        ldy #2
        jsr lw_row
        jsr lw_pie
lw_btns:
        lda #0
@l:     pha
        jsr lw_brect
        jsr u8_clr
        lda 1,s
        asl
        tax
        lda LANG
        beq @d
        LDALX lw_btxe
        bra @s
@d:     LDALX lw_btx
@s:     jsr u8_s
        jsr y8_btn
        pla
        inc a
        cmp #3
        bcc @l
        rts
lw_btx:  .addr lw_tsd, lw_tdf, y8_tok
lw_btxe: .addr lw_tsd_en, lw_tdf_en, y8_tok
lw_bx:   .word WX+8, WX+86, WX+176
lw_bw:   .word 72, 84, 60
lw_brect:
        asl
        tax
        LDALX lw_bx
        sta RX
        LDALX lw_bw
        sta RW
        lda #WY+LW_H-20
        sta RY
        lda #14
        sta RH
        rts
; < (0) und > (1)
lw_srect:
        asl
        asl
        asl
        asl
        clc
        adc #WX+LW_W-42
        sta RX
        lda #WY+17
        sta RY
        lda #14
        sta RW
        lda #12
        sta RH
        rts
; Zeile: Farbe A ($FFFF keine), Hoehe X, Y = 0 belegt, 1 frei, 2 Kapazitaet
lw_row: phy
        phx
        cmp #$FFFF
        beq @nc
        pha
        lda #WX+8
        sta RX
        txa
        sta RY
        lda #9
        sta RW
        lda #8
        sta RH
        pla
        jsr y8_fill
        lda #BLACK
        sta C1
        sta C2
        CALL bevel
@nc:    pla
        sta SY
        lda #WX+22
        sta SX
        jsr u8_clr
        lda 1,s
        asl
        tax
        lda LANG
        beq @d
        LDALX lw_rte
        bra @s
@d:     LDALX lw_rt
@s:     jsr u8_s
        lda #BLACK
        CALL setcolor
        jsr u8_draw
        lda #WX+116             ; Bytes
        sta SX
        jsr u8_clr
        lda 1,s
        asl
        asl
        tax
        LDALX lw_rv
        STAL X5A
        LDALX lw_rv+2
        STAL X5A+2
        jsr lw_kb
        jsr u8_n32
        lda #y8_kb_s
        jsr u8_s
        jsr u8_draw
        pla
        rts
lw_rt:  .addr lw_tus, lw_tfr, lw_tca
lw_rte: .addr lw_tus_en, lw_tfr_en, lw_tca_en
lw_rv = LWU                     ; LWU, LWF, LWT liegen hintereinander

; ---------- Torte ----------
lw_pie: ; Winkel 0..64 (Anteil belegt)
        LDAL LWU
        STAL X5A
        LDAL LWU+2
        STAL X5A+2
        LDAL LWT
        STAL X5B
        LDAL LWT+2
        STAL X5B+2
@sh:    LDAL X5B+2              ; beide verkleinern, bis gesamt < 1024
        bne @dn
        LDAL X5B
        cmp #1024
        bcc @ok
@dn:    LDAL X5B+2
        lsr
        STAL X5B+2
        LDAL X5B
        ror
        STAL X5B
        LDAL X5A+2
        lsr
        STAL X5A+2
        LDAL X5A
        ror
        STAL X5A
        bra @sh
@ok:    LDAL X5B
        bne @nz
        lda #0
        bra @th
@nz:    LDAL X5A
        asl
        asl
        asl
        asl
        asl
        asl
        pha                     ; runden: (u*64 + t/2) / t
        LDAL X5B
        lsr
        clc
        adc 1,s
        plx
        pha
        LDAL X5B
        tax
        pla
        CALL gdiv
        cmp #64
        bcc @th
        LDAL X5A                ; ganz voll nur wenn wirklich voll
        CMPL X5B
        bcs @full
        lda #63
        bra @th
@full:  lda #64
@th:    STAL LWTH
        asl                     ; Endstrahl: ex = sin, ey = -cos
        tax
        LDALX lw_sin
        STAL LWEX
        LDALX lw_sin+32
        eor #$FFFF
        inc a
        STAL LWEY
        ; Seite: Schichten LW_D..1, nur untere Haelfte, dunkle Farben
        lda #LW_D
        STAL LWK
@sl:    lda #NAVY
        STAL LWCU
        lda #3
        STAL LWCF
        lda #0
        STAL LWDY
@sr:    LDAL LWDY
        cmp #LW_B+1
        bcs @sn
        jsr lw_span
        INCL LWDY
        bra @sr
@sn:    DECL LWK
        bne @sl
        ; Oberseite
        lda #4
        STAL LWCU
        lda #8
        STAL LWCF
        lda #$10000-LW_B
        STAL LWDY
@tr:    LDAL LWDY
        cmp #LW_B+1
        bcc @t1
        cmp #$8000
        bcc @te
@t1:    jsr lw_span
        INCL LWDY
        bra @tr
@te:    rts

; eine Zeile LWDY (Versatz LWK nach unten) der Ellipse in Abschnitten fuellen
lw_span:
        LDAL LWDY
        bpl @p
        eor #$FFFF
        inc a
@p:     tax
        LDALX lw_wt
        and #$00FF
        STAL LWW
        LDAL LWDY
        clc
        ADCL LWK
        clc
        adc #LW_CY
        sta RY
        lda #1
        sta RH
        ; c = dx*ey - 2*dy*ex, Start dx = -w
        LDAL LWDY
        asl
        ldx #0
        jsr y8_smul0
        LDAL LWEX
        jsr y8_smulb
        STAL LWC2               ; 2*dy*ex
        LDAL LWW
        eor #$FFFF
        inc a
        STAL LWX                ; dx
        jsr y8_smul0
        LDAL LWEY
        jsr y8_smulb
        sec
        SBCL LWC2
        STAL LWC
        LDAL LWX
        STAL LWS                ; Anfang des Abschnitts
        jsr lw_cls
        STAL LWCL
@l:     LDAL LWX                ; naechster Punkt
        inc a
        STAL LWX
        LDAL LWC
        clc
        ADCL LWEY
        STAL LWC
        LDAL LWX
        dec a
        CMPL LWW
        beq @end
        jsr lw_cls
        CMPL LWCL
        beq @l
        pha
        jsr lw_fl
        pla
        STAL LWCL
        LDAL LWX
        STAL LWS
        bra @l
@end:   ; letzter Abschnitt bis dx = w
lw_fl:  LDAL LWS
        clc
        adc #LW_CX
        sta RX
        LDAL LWX
        sec
        SBCL LWS
        sta RW
        beq @r
        LDAL LWCL
        bne @u
        LDAL LWCF
        bra @c
@u:     LDAL LWCU
@c:     CALL setcolor
        CALL fillrect
@r:     rts
; Klasse des Punktes LWX (C = LWC): 1 belegt, 0 frei
lw_cls: LDAL LWTH
        beq @f
        cmp #64
        bcs @u
        cmp #33
        bcs @big
        LDAL LWX
        bmi @f
        LDAL LWC
        bmi @f
@u:     lda #1
        rts
@big:   LDAL LWX
        bpl @u
        LDAL LWC
        bpl @u
@f:     lda #0
        rts

; vorzeichenbehaftet: y8_smul0 merkt A, y8_smulb rechnet gemerkt * A
y8_smul0:
        STAL X5MA
        rts
y8_smulb:
        STAL X5MB
        EORL X5MA
        STAL X5MS               ; Vorzeichen des Ergebnisses (Bit 15)
        LDAL X5MA
        bpl @a
        eor #$FFFF
        inc a
@a:     pha
        LDAL X5MB
        bpl @b
        eor #$FFFF
        inc a
@b:     tax
        pla
        CALL gmul
        pha
        LDAL X5MS
        bpl @r
        pla
        eor #$FFFF
        inc a
        rts
@r:     pla
        rts

; ---------- 32-Bit-Zahl X5A mit Tausenderpunkten an U8T ----------
u8_n32: lda #0
        STAL Y8ND               ; Ziffern auf dem Stapel
@d:     lda #0                  ; X5A / 10, Rest in X5R
        STAL X5R
        ldx #32
@b:     LDAL X5A
        asl
        STAL X5A
        LDAL X5A+2
        rol
        STAL X5A+2
        LDAL X5R
        rol
        STAL X5R
        cmp #10
        bcc @n
        sbc #10
        STAL X5R
        LDAL X5A
        inc a
        STAL X5A
@n:     dex
        bne @b
        LDAL X5R
        pha
        INCL Y8ND
        LDAL X5A
        ORAL X5A+2
        bne @d
@o:     LDAL Y8ND               ; ausgeben, Punkt vor jeder Dreiergruppe
        tax
        pla
        clc
        adc #'0'
        jsr u8_ch
        dex
        txa
        STAL Y8ND
        beq @r
        ldx #3
        CALL gdiv
        lda GMR
        bne @o
        lda #'.'
        ldx LANG
        beq @p
        lda #','
@p:     jsr u8_ch
        bra @o
@r:     rts

; ---------- Klicks und Tasten ----------
lw_click:
        LDAL LWN
        beq @b
        lda #0
@sl:    pha
        jsr lw_srect
        CALL inrect
        bcs @sw
        pla
        inc a
        cmp #2
        bcc @sl
@b:     lda #0
@bl:    pha
        jsr lw_brect
        CALL inrect
        bcs @hit
        pla
        inc a
        cmp #3
        bcc @bl
        rts
@sw:    pla
        beq lw_prev
        bra lw_next
@hit:   lda #1
        jsr y8_bev
        pla
        cmp #2
        beq @ok
        tax
        LDAL LWN
        beq @r
        inx
        txa
        jmp sk_open
@ok:    CALL close_win
@r:     rts
lw_prev:
        LDAL LWSEL
        bne @d
        LDAL LWN
@d:     dec a
        STAL LWSEL
        CALL redraw_win
        rts
lw_next:
        LDAL LWSEL
        inc a
        CMPL LWN
        bcc @s
        lda #0
@s:     STAL LWSEL
        CALL redraw_win
        rts
lw_key: lda KEYC
        cmp #$1B
        beq @c
        cmp #$0D
        beq @c
        cmp #$08
        beq lw_prev
        cmp #$15
        beq lw_next
        rts
@c:     CALL close_win
        rts

lw_fst: .addr lw_f0, lw_f1, lw_f2, lw_f2, lw_f4, lw_f0, lw_f6, lw_f0, lw_f0, lw_f0, lw_f10, lw_f0, lw_f12, lw_f13
lw_wt:  .byte 48,48,48,48,47,47,47,46,45,45,44,43,42,41,39,38,36,35,33,30,28,25,21,17,10
lw_sin: .word 0,6,12,19,24,30,36,41,45,49,53,56,59,61,63,64,64,64,63,61,59,56,53,49,45,41,36,30,24,19,12,6
        .word 0,65530,65524,65517,65512,65506,65500,65495,65491,65487,65483,65480,65477,65475,65473,65472
        .word 65472,65472,65473,65475,65477,65480,65483,65487,65491,65495,65500,65506,65512,65517,65524,65530
        .word 0,6,12,19,24,30,36,41,45,49,53,56,59,61,63,64,64

LWN:    .res 2
LWP:    .res 2
LWQ:    .res 2
LWR:    .res 2
LWSEL:  .res 2
LWDEV:  .res 2
LWI:    .res 2
LWJ:    .res 2
LWPI:   .res 8                  ; DInfo: pCount, devNum, devName
LWPV:   .res 22                 ; Volume
LWDN:   .res 36                 ; Geraetename (Ergebnispuffer)
LWVN:   .res 36                 ; Datentraegername
LWDV:   .res 2*LWMAX
LWFS:   .res 2*LWMAX
LWBS:   .res 2*LWMAX
LWTOT:  .res 4*LWMAX
LWFRE:  .res 4*LWMAX
LWNM:   .res 16*LWMAX
LWU:    .res 4                  ; belegt, frei, gesamt (Bloecke)
LWF:    .res 4
LWT:    .res 4
LWTH:   .res 2
LWEX:   .res 2
LWEY:   .res 2
LWK:    .res 2
LWDY:   .res 2
LWW:    .res 2
LWX:    .res 2
LWS:    .res 2
LWC:    .res 2
LWC2:   .res 2
LWCL:   .res 2
LWCU:   .res 2
LWCF:   .res 2
X5A:    .res 4
X5B:    .res 4
X5R:    .res 2
X5MA:   .res 2
X5MB:   .res 2
X5MS:   .res 2
