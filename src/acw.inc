; ================================================================
; GS/OS95 2.2.2: Systemsteuerung > Beschleuniger (Fensterart 67, Bank X6)
; Zeigt die erkannte Karte und stellt alles ein, was die Karte im
; laufenden Betrieb erlaubt:
;   AppleSqueezer: Tempo (Stufen des Kontrollfelds), HDMI-Anzeige;
;     Beschleunigung/RAM/XRAM nur im Kontrollfeld der Karte (Anzeige).
;   ZipGS: Tempo 6,25-100 %, Karte an/aus, Takt folgen, Paddle-,
;     Zaehler-, externe und Lautsprecher-Verzoegerung, Sprachkarten-Cache,
;     Verzoegerung je Steckplatz 1-7.
;   TransWarp GS: Tempo-Stufen der Firmware, Daten-Cache, IRQ-Logik,
;     Werte des Kontrollfelds der Karte.
; Dazu "beim Start einstellen" und der IIgs-Takt (schnell / 1 MHz).
; Die Register liegen in acc.inc (Bank X5).
; ================================================================
AWKIND = 67
AW_W   = 280
AW_H   = 178
AWX    = WX+8                   ; linker Rand
AWY    = WY+20                  ; erste Zeile
AWBX   = WX+AW_W-52             ; Knoepfe - +

xf_acw_open:
        lda #$FFFF
        STAL X6PX
        STAL X6PY
        lda #AWKIND
        ldx #AW_W
        ldy #AW_H
        jsr x6_open
        rtl

; ---------- Hilfen ----------
aw_bev: pha                     ; Knopf/Feld RX.., A = 1 eingedrueckt
        lda #GRAY
        CALL setcolor
        CALL fillrect
        pla
        bne @dn
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        bra @b
@dn:    lda #BLACK
        sta C1
        lda #WHITE
        sta C2
@b:     CALL bevel
        rts
aw_btn: lda #0                  ; Knopf mit Aufschrift T6, mittig
        jsr aw_bev
        lda #T6
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_w2
        eor #$FFFF
        sec
        adc RW
        lsr
        clc
        adc RX
        sta SX
        lda RY
        clc
        adc #2
        sta SY
        lda #BLACK
        CALL setcolor
        jmp t6_draw
aw_chk: pha                     ; Kaestchen an RX/RY, A = 1 angekreuzt
        lda #9
        sta RW
        sta RH
        lda #WHITE
        CALL setcolor
        CALL fillrect
        lda #DKGRAY
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        pla
        beq @r
        lda #BLACK
        CALL setcolor
        lda RX
        clc
        adc #2
        sta RX
        lda RY
        clc
        adc #2
        sta RY
        lda #5
        sta RW
        sta RH
        CALL fillrect
@r:     rts
; Text A/X (de/en) an SX/SY schwarz
aw_at:  pha
        phx
        jsr t6_clr
        plx
        pla
        jsr t6_sl
aw_dr:  lda #BLACK
        CALL setcolor
        jmp t6_draw
; A in 1/10 -> "14" / "2,8" an T6
aw_t10: ldx #10
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #0
        jsr t6_num
        pla
        beq @r
        pha
        lda #','
        ldx LANG
        beq @p
        lda #'.'
@p:     jsr t6_ch
        pla
        clc
        adc #'0'
        jsr t6_ch
@r:     rts
; Kaestchen-Tabelle: je Eintrag X, Y (relativ), Text de, Text en, Art, Bit
; Art 0: ZipGS $C059 Bit; 1: ZipGS $C059 Bit umgekehrt; 2: $C05C Bit;
;     3: Karte an; 4: TWGS-Konfiguration Bit; 5: beim Start einstellen
AWE = 12                        ; Bytes je Eintrag
aw_zip: .word AWX,     WY+82,  aw_t_on,   aw_t_on_en,   3, 0
        .word AWX+134, WY+82,  aw_t_cps,  aw_t_cps_en,  0, $08
        .word AWX,     WY+94,  aw_t_pdl,  aw_t_pdl_en,  0, $40
        .word AWX+134, WY+94,  aw_t_cnt,  aw_t_cnt_en,  0, $10
        .word AWX,     WY+106, aw_t_ext,  aw_t_ext_en,  0, $20
        .word AWX+134, WY+106, aw_t_spk,  aw_t_spk_en,  2, $01
        .word AWX,     WY+118, aw_t_lc,   aw_t_lc_en,   1, $80
        .word 0
aw_tw:  .word AWX,     WY+94,  aw_t_dc,   aw_t_dc_en,   4, $02
        .word AWX,     WY+106, aw_t_irq,  aw_t_irq_en,  4, $08
        .word 0
aw_kp:  .word AWX,     WY+46,  aw_t_keep, aw_t_keep_en, 5, 0
        .word 0
; Zustand des Eintrags X (Index in AWTB) -> A 0/1
aw_get: LDAL AWTB
        clc
        ADCL AWEI
        tax
        LDALX aw_zip+8
        cmp #3
        beq @on
        cmp #5
        beq @kp
        cmp #4
        beq @tw
        pha
        LDALX aw_zip+10
        STAL AWBIT
        pla
        cmp #2
        beq @c
        pha
        LDAL ACCZ9
        ANDL AWBIT
        tay
        pla
        cmp #1
        beq @inv
        tya
        bra @b
@inv:   tya
        beq @y1
        lda #0
        rts
@y1:    lda #1
        rts
@c:     LDAL ACCZC
        ANDL AWBIT
        bra @b
@tw:    LDALX aw_zip+10
        STAL AWBIT
        LDAL ACCTF
        ANDL AWBIT
        bra @b
@on:    LDAL ACCZ
        cmp #$FF
        beq @n
        lda #1
        rts
@kp:    lda ACPON
        and #$00FF
@b:     beq @n
        lda #1
        rts
@n:     lda #0
        rts

; ---------- Zeichnen ----------
xf_acw_draw:
        JSLF xf_acc_det
        lda #AW_W
        ldx #AW_H
        jsr aw_bg
        lda #AWX                ; Zeile 1: Karte
        sta SX
        lda #AWY
        sta SY
        jsr t6_clr
        lda #aw_t_card
        ldx #aw_t_card_en
        jsr t6_sl
        LDAL ACCT
        asl
        tax
        LDALX aw_names
        ldx #0
        jsr t6_s
        LDAL ACCT
        bne @k
        lda #aw_t_none
        ldx #aw_t_none_en
        jsr t6_sl
@k:     jsr aw_dr
        LDAL ACCT               ; Zeile 2: Tempo
        bne *+5
        jmp @sys
        lda #AWX
        sta SX
        lda #AWY+13
        sta SY
        jsr t6_clr
        lda #aw_t_spd
        ldx #aw_t_spd_en
        jsr t6_sl
        JSLF xf_ac_spd10
        pha
        LDAL ACCT
        cmp #4
        beq @zp
        pla
        jsr aw_t10
        lda #aw_t_mhz
        ldx #0
        jsr t6_s
        bra @sd
@zp:    pla
        bne @zn
        lda #aw_t_zoff
        ldx #aw_t_zoff_en
        jsr t6_sl
        bra @sd
@zn:    ldx #0
        jsr t6_num
        lda #'%'
        jsr t6_ch
@sd:    jsr aw_dr
        JSLF xf_acc_can         ; C=0: einstellbar
        bcs @nb
        lda #0                  ; Knoepfe - +
        jsr aw_pmr
        jsr t6_clr
        lda #'-'
        jsr t6_ch
        jsr aw_btn
        lda #1
        jsr aw_pmr
        jsr t6_clr
        lda #'+'
        jsr t6_ch
        jsr aw_btn
        lda #0                  ; beim Start einstellen
        STAL AWEI
        lda #aw_kp-aw_zip
        STAL AWTB
        jsr aw_dchk
@nb:    lda #AWX                ; DMA
        sta SX
        lda #AWY+40
        sta SY
        LDAL ACCDMA
        beq @nd
        lda #aw_t_dma
        ldx #aw_t_dma_en
        bra @dd
@nd:    lda #aw_t_nodma
        ldx #aw_t_nodma_en
@dd:    jsr aw_at
        lda #WX+6               ; Trennlinie
        sta RX
        lda #WY+72
        sta RY
        lda #AW_W-12
        sta RW
        lda #1
        sta RH
        lda #DKGRAY
        CALL setcolor
        CALL fillrect
        LDAL ACCT
        cmp #4
        bne @n4
        jsr aw_dzip
        bra @sys
@n4:    cmp #5
        bne @as
        jsr aw_dtw
        bra @sys
@as:    jsr aw_das
@sys:   lda #AWX                ; IIgs-Takt
        sta SX
        lda #WY+AW_H-24
        sta SY
        jsr t6_clr
        lda #aw_t_gs
        ldx #aw_t_gs_en
        jsr t6_sl
        lda $E0C036
        and #$0080
        bne @f
        lda #aw_t_slow
        ldx #aw_t_slow_en
        bra @g
@f:     lda #aw_t_fast
        ldx #aw_t_fast_en
@g:     jsr t6_sl
        jsr aw_dr
        jsr aw_sysr
        jsr t6_clr
        lda #aw_t_tog
        ldx #aw_t_tog_en
        jsr t6_sl
        jsr aw_btn
        rtl
; Hintergrund grau: A Breite, X Hoehe
aw_bg:  sec
        sbc #4
        sta RW
        txa
        sec
        sbc #17
        sta RH
        lda #WX+2
        sta RX
        lda #WY+15
        sta RY
        lda #GRAY
        CALL setcolor
        CALL fillrect
        rts
; Knopf - (A=0) / + (A=1)
aw_pmr: ldx #AWBX
        cmp #0
        beq *+5
        ldx #AWBX+22
        stx RX
        lda #AWY+12
        sta RY
        lda #20
        sta RW
        lda #12
        sta RH
        rts
aw_sysr:
        lda #WX+AW_W-90
        sta RX
        lda #WY+AW_H-26
        sta RY
        lda #80
        sta RW
        lda #13
        sta RH
        rts
; Kaestchen-Liste AWTB zeichnen
aw_dlist:
        lda #0
        STAL AWEI
@l:     LDAL AWTB
        clc
        ADCL AWEI
        tax
        LDALX aw_zip
        beq @r
        jsr aw_dchk
        LDAL AWEI
        clc
        adc #AWE
        STAL AWEI
        bra @l
@r:     rts
; ein Kaestchen (AWTB+AWEI)
aw_dchk:
        LDAL AWTB
        clc
        ADCL AWEI
        tax
        LDALX aw_zip
        sta RX
        clc
        adc #12
        sta SX
        LDALX aw_zip+2
        sta RY
        sta SY
        LDALX aw_zip+4
        pha
        LDALX aw_zip+6
        pha
        jsr aw_get
        jsr aw_chk
        plx
        pla
        jmp aw_at
; ZipGS
aw_dzip:
        lda #AWX
        sta SX
        lda #WY+130
        sta SY
        jsr t6_clr
        lda #aw_t_cache
        ldx #aw_t_cache_en
        jsr t6_sl
        LDAL ACCV
        tax
        lda #8
@c:     cpx #0
        beq @cn
        asl
        dex
        bra @c
@cn:    ldx #0
        jsr t6_num
        lda #aw_t_kb
        ldx #0
        jsr t6_s
        jsr aw_dr
        lda #0
        STAL AWTB
        jsr aw_dlist
        lda #AWX                ; Steckplaetze
        sta SX
        lda #WY+142
        sta SY
        lda #aw_t_slot
        ldx #aw_t_slot_en
        jsr aw_at
        lda #1
        STAL AWEI
@s:     jsr aw_slr
        LDAL ACCZC
        STAL AWBIT
        LDAL AWEI
        tax
        lda #0
        sec
@sh:    rol
        dex
        bpl @sh
        ANDL AWBIT
        beq *+5
        lda #1
        jsr aw_chk
        jsr aw_slr              ; Ziffer
        lda RX
        clc
        adc #11
        sta SX
        lda RY
        sta SY
        jsr t6_clr
        LDAL AWEI
        clc
        adc #'0'
        jsr t6_ch
        jsr aw_dr
        INCL AWEI
        cmp #8
        bcc @s
        rts
; Kaestchen Steckplatz AWEI -> RX/RY
aw_slr: LDAL AWEI
        ldx #22
        CALL gmul
        clc
        adc #AWX+110-22
        sta RX
        lda #WY+142
        sta RY
        rts
; TransWarp GS
aw_dtw: lda #AWX
        sta SX
        lda #WY+80
        sta SY
        jsr t6_clr
        lda #aw_t_fw
        ldx #aw_t_fw_en
        jsr t6_sl
        LDAL ACCV
        xba
        and #$00FF
        ldx #0
        jsr t6_num
        lda #'.'
        jsr t6_ch
        LDAL ACCV
        and #$00FF
        ldx #0
        jsr t6_num
        lda #aw_t_cache2
        ldx #aw_t_cache2_en
        jsr t6_sl
        LDAL ACCTC
        ldx #0
        jsr t6_num
        lda #aw_t_kb
        ldx #0
        jsr t6_s
        lda #aw_t_max
        ldx #aw_t_max_en
        jsr t6_sl
        LDAL ACCTM
        ldx #100
        CALL gdiv
        jsr aw_t10
        lda #aw_t_mhz
        ldx #0
        jsr t6_s
        jsr aw_dr
        lda #aw_tw-aw_zip
        STAL AWTB
        jsr aw_dlist
        jsr aw_twr
        jsr t6_clr
        lda #aw_t_twrst
        ldx #aw_t_twrst_en
        jsr t6_sl
        jmp aw_btn
aw_twr: lda #AWX
        sta RX
        lda #WY+122
        sta RY
        lda #150
        sta RW
        lda #13
        sta RH
        rts
; AppleSqueezer
aw_das: LDAL ACCT
        bne *+3
        rts
        lda #AWX
        sta SX
        lda #WY+80
        sta SY
        jsr t6_clr
        lda #aw_t_core
        ldx #aw_t_core_en
        jsr t6_sl
        LDAL ACCV
        ldx #0
        jsr t6_num
        jsr aw_dr
        lda #0                  ; Beschleunigung, RAM, XRAM (nur Anzeige)
        STAL AWEI
@l:     LDAL AWEI
        asl
        tax
        jsr t6_clr
        LDAL AWEI
        asl
        tax
        LDALX aw_asl
        pha
        LDALX aw_asl_en
        tax
        pla
        jsr t6_sl
        LDAL AWEI
        tax
        lda #1
@b:     cpx #0
        beq @bd
        asl
        dex
        bra @b
@bd:    STAL AWBIT
        LDAL ACCF
        ANDL AWBIT
        beq @of
        lda #aw_t_an
        ldx #aw_t_an_en
        bra @w
@of:    lda #aw_t_aus
        ldx #aw_t_aus_en
@w:     jsr t6_sl
        LDAL AWEI
        ldx #12
        CALL gmul
        clc
        adc #WY+92
        sta SY
        lda #AWX
        sta SX
        jsr aw_dr
        INCL AWEI
        cmp #3
        bcc @l
        lda #AWX                ; Hinweis
        sta SX
        lda #WY+128
        sta SY
        jsr t6_clr
        lda #aw_t_ashint
        ldx #aw_t_ashint_en
        jsr t6_sl
        lda #DKGRAY
        CALL setcolor
        jsr t6_draw
        JSLF xf_ac_asx          ; SD-Karte, Abbilder, Turbo-Schalter
        LDAL ACCSD
        cmp #$FF
        bne *+5
        jmp @nsd
        lda #AWX+134
        sta SX
        lda #WY+92
        sta SY
        jsr t6_clr
        lda #aw_t_sd
        ldx #aw_t_sd_en
        jsr t6_sl
        LDAL ACCSD
        beq @sd0
        lda #aw_t_sdin
        ldx #aw_t_sdin_en
        bra @sd1
@sd0:   lda #aw_t_sdno
        ldx #aw_t_sdno_en
@sd1:   jsr t6_sl
        jsr aw_dr
        LDAL ACCSDN
        cmp #$FF
        beq @nsd
        lda #AWX+134
        sta SX
        lda #WY+104
        sta SY
        jsr t6_clr
        lda #aw_t_sdn
        ldx #aw_t_sdn_en
        jsr t6_sl
        LDAL ACCSDN
        ldx #0
        jsr t6_num
        jsr aw_dr
@nsd:   LDAL ACCT               ; GS Turbo: Bruecke J2 / Notfall-Kern
        cmp #3
        bne @ss
        LDAL ACCFL
        and #$0005
        beq @ss
        lda #AWX+134
        sta SX
        lda #WY+116
        sta SY
        LDAL ACCFL
        and #$0004
        beq @fc
        lda #aw_t_j2
        ldx #aw_t_j2_en
        bra @j2
@fc:    lda #aw_t_fac
        ldx #aw_t_fac_en
@j2:    jsr aw_at
@ss:    LDAL ACCSET             ; Tempo vom Flash abweichend: zuruecksetzen
        beq @hd
        jsr aw_asr
        jsr t6_clr
        lda #aw_t_asrst
        ldx #aw_t_asrst_en
        jsr t6_sl
        jsr aw_btn
@hd:    jsr aw_cor              ; Kern aktualisieren (Kontrollfeld der Karte)
        jsr t6_clr
        lda #aw_t_core2
        ldx #aw_t_core2_en
        jsr t6_sl
        jsr aw_btn
        LDAL ACCT               ; GS Turbo: HDMI-Anzeige
        cmp #3
        bne @r
        jsr aw_hdr
        jsr t6_clr
        lda #aw_t_hdmi
        ldx #aw_t_hdmi_en
        jsr t6_sl
        jmp aw_btn
@r:     rts
aw_cor: lda #AWX+106
        sta RX
        lda #WY+137
        sta RY
        lda #110
        sta RW
        lda #13
        sta RH
        rts
aw_asr: lda #WX+AW_W-132
        sta RX
        lda #WY+44
        sta RY
        lda #122
        sta RW
        lda #13
        sta RH
        rts
aw_hdr: lda #AWX
        sta RX
        lda #WY+137
        sta RY
        lda #100
        sta RW
        lda #13
        sta RH
        rts

; ---------- Klicks ----------
xf_acw_click:
        JSLF xf_acc_det
        jsr aw_sysr             ; IIgs-Takt
        CALL inrect
        bcc @a
        JSLF xf_ac_sys
        jmp @rd
@a:     LDAL ACCT
        bne *+5
        jmp @r
        JSLF xf_acc_can
        bcs @b
        lda #0                  ; - / +
        jsr aw_pmr
        CALL inrect
        bcc @p
        lda #0
        bra @st
@p:     lda #1
        jsr aw_pmr
        CALL inrect
        bcc @kp
        lda #1
@st:    JSLF xf_ac_step
        jmp @rd
@kp:    lda #aw_kp-aw_zip       ; beim Start einstellen
        STAL AWTB
        jsr aw_hlist
        bcc @b
        JSLF xf_ac_keep
        jmp @rd
@b:     LDAL ACCT
        cmp #4
        beq @zip
        cmp #5
        beq @tw
        LDAL ACCSET             ; gespeichertes Tempo
        beq @h0
        jsr aw_asr
        CALL inrect
        bcc @h0
        JSLF xf_ac_asrst
        jmp @rd
@h0:    jsr aw_cor              ; Kern aktualisieren: Apples Kontrollfelder
        CALL inrect
        bcc @h1
        JSLF xf_cp_more
        rtl
@h1:    LDAL ACCT
        cmp #3                  ; AppleSqueezer GS Turbo: HDMI
        beq *+5
        jmp @r
        jsr aw_hdr
        CALL inrect
        bcs *+5
        jmp @r
        JSLF xf_hm_toggle
        jmp @rd
@tw:    jsr aw_twr              ; Werte des Kontrollfelds
        CALL inrect
        bcc @t2
        JSLF xf_ac_twrst
        jmp @rd
@t2:    lda #aw_tw-aw_zip
        STAL AWTB
        jsr aw_hlist
        bcs *+5
        jmp @r
        LDAL AWTB               ; Bit umschalten
        clc
        ADCL AWEI
        tax
        LDALX aw_zip+10
        EORL ACCTF
        JSLF xf_ac_twopt
        bra @rd
@zip:   lda #0
        STAL AWTB
        jsr aw_hlist
        bcs @zh
        jsr aw_slhit            ; Steckplaetze
        bcc @r
        bra @zw
@zh:    LDAL AWTB
        clc
        ADCL AWEI
        tax
        LDALX aw_zip+8
        cmp #3
        bne @z0
        LDAL ACCZ               ; Karte an/aus
        cmp #$FF
        beq @z1
        lda #0
        bra @zx
@z1:    lda #1
@zx:    JSLF xf_ac_zwr
        bra @rd
@z0:    cmp #2
        beq @zc
        LDALX aw_zip+10
        EORL ACCZ9
        STAL ACCZ9
        bra @zw
@zc:    LDALX aw_zip+10
        EORL ACCZC
        STAL ACCZC
@zw:    LDAL ACCZ               ; Schalter schreiben, Karte so lassen
        cmp #$FF
        beq @z1b
        lda #1
        bra @zy
@z1b:   lda #0
@zy:    JSLF xf_ac_zwr
@rd:    CALL redraw_win
@r:     rtl
; Klick auf ein Kaestchen der Liste AWTB? C=1, AWEI = Eintrag
aw_hlist:
        lda #0
        STAL AWEI
@l:     LDAL AWTB
        clc
        ADCL AWEI
        tax
        LDALX aw_zip
        beq @n
        sta RX
        LDALX aw_zip+2
        sta RY
        lda #120
        sta RW
        lda #10
        sta RH
        CALL inrect
        bcs @y
        LDAL AWEI
        clc
        adc #AWE
        STAL AWEI
        bra @l
@n:     clc
@y:     rts
; Klick auf Steckplatz 1..7? C=1 und Bit in ACCZC umgeschaltet
aw_slhit:
        lda #1
        STAL AWEI
@l:     jsr aw_slr
        lda #18
        sta RW
        lda #10
        sta RH
        CALL inrect
        bcs @y
        INCL AWEI
        cmp #8
        bcc @l
        clc
        rts
@y:     LDAL AWEI
        tax
        lda #0
        sec
@sh:    rol
        dex
        bpl @sh
        EORL ACCZC
        STAL ACCZC
        sec
        rts

; ---------- Tasten ----------
xf_acw_key:
        lda KEYC
        cmp #$1B
        bne @m
        CALL close_win
        CALL redraw_all
        rtl
@m:     JSLF xf_acc_det
        lda KEYC
        cmp #'-'
        beq @dn
        cmp #'+'
        beq @up
        cmp #$08
        beq @dn
        cmp #$15
        beq @up
        and #$00DF
        cmp #'T'                ; IIgs-Takt
        bne @r
        JSLF xf_ac_sys
        bra @rd
@dn:    lda #0
        bra @s
@up:    lda #1
@s:     JSLF xf_ac_step
@rd:    CALL redraw_win
@r:     rtl
aw_title:
        lda #aw_ttl
        ldx #aw_ttl_en
        jmp t6_sl

aw_names: .addr aw_n0, aw_n1, aw_n2, aw_n3, aw_n4, aw_n5
aw_asl:   .addr aw_t_acc, aw_t_ram, aw_t_xram
aw_asl_en: .addr aw_t_acc_en, aw_t_ram_en, aw_t_xram_en
aw_n0:  .byte 0
aw_n1:  .byte 14,"AppleSqueezer "
aw_n2:  .byte 17,"AppleSqueezer GS "
aw_n3:  .byte 23,"AppleSqueezer GS Turbo "
aw_n4:  .byte 6,"ZipGS "
aw_n5:  .byte 13,"TransWarp GS "
aw_t_mhz: .byte 4," MHz"
aw_t_kb:  .byte 3," KB"
AWTB:   .res 2
AWEI:   .res 2
AWBIT:  .res 2

; Beschriftung in der Systemsteuerung (Zelle IX/IY, markiert wenn CPSEL = 7)
xf_acw_lbl:
        jsr t6_clr
        lda #aw_ttl
        ldx #aw_ttl_en
        jsr t6_sl
        lda #T6
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_w2
        STAL AWBIT
        lsr
        eor #$FFFF
        sec
        adc IX
        clc
        adc #30
        sta SX
        lda IY
        clc
        adc #19
        sta SY
        lda CPSEL
        cmp #7
        bne @n
        lda SX
        dec a
        sta RX
        lda SY
        dec a
        sta RY
        LDAL AWBIT
        clc
        adc #2
        sta RW
        lda #10
        sta RH
        lda #NAVY
        CALL setcolor
        CALL fillrect
        lda #WHITE
        bra @c
@n:     lda #BLACK
@c:     CALL setcolor
        jmp t6_draw_l
t6_draw_l:
        jsr t6_draw
        rtl
