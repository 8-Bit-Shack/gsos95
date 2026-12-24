; ================================================================
; GS/OS95 2.1.89: Mini-Player (Fensterart 62, Bank X9)
; Klick auf die Note im Infobereich: kleines Fenster ueber der Uhr mit
; Titel, Position, Fortschritt und Pause/Weiter/Stopp/Player.
; Tasten: Leertaste Pause, N naechstes Stueck, S Stopp, P grosser Player.
; Die Musik laeuft ohnehin weiter, wenn die Fenster zu sind.
; ================================================================
MMKIND = 62
MM_W   = 180
MM_H   = 76                     ; 2.4.4: eine Zeile mehr fuer den Lautstaerkeregler (ui12.inc)
MM_BY  = WY+MM_H-17

xf_mm_open:
        pha
        INCL MULOCK
        pla
        phk
        pea .loword(*+5)
        jmp xm_mmopen
        jmp mu_unl
xf_mm_draw:
        pha
        INCL MULOCK
        pla
        phk
        pea .loword(*+5)
        jmp xm_mmdraw
        jmp mu_unl
xf_mm_click:
        pha
        INCL MULOCK
        pla
        phk
        pea .loword(*+5)
        jmp xm_mmclick
        jmp mu_unl
xf_mm_key:
        pha
        INCL MULOCK
        pla
        phk
        pea .loword(*+5)
        jmp xm_mmkey
        jmp mu_unl

; oeffnen: ohne Musik gleich den grossen Player
xm_mmopen:
        LDAL MUON
        bne @m
        jmp xm_open
@m:     lda #MUKIND             ; 2.1.92: grossen Player ausblenden
        jsr y9_find
        bcc @nb
        CALL win_front
        CALL win_min1
@nb:    lda #MMKIND
        ldx #MM_W
        ldy #MM_H
        jsr y9_open
        bcs @r
        lda NWIN                ; rechts unten ueber der Uhr
        dec a
        CALL recaddr
        sta PB
        ldy #R_X
        lda (PB),y
        cmp #320-MM_W-2
        beq @r                  ; (lag schon dort)
        lda #320-MM_W-2
        sta (PB),y
        ldy #R_Y
        lda #186-MM_H-1
        sta (PB),y
        lda NWIN
        dec a
        CALL win_load
        CALL redraw_all
@r:     rtl

; Knopf A: RX/RY/RW/RH
mm_bpos:
        asl
        tax
        LDALX mm_bx
        sta RX
        LDALX mm_bw
        sta RW
        lda #MM_BY
        sta RY
        lda #13
        sta RH
        rts
mm_bx:  .word WX+6, WX+52, WX+94, WX+132
mm_bw:  .word 44, 40, 36, 42
MM_NB = 4

xm_mmdraw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #MM_W-4
        sta RW
        lda #MM_H-16
        sta RH
        lda #GRAY
        jsr y9_fill
        jsr mm_info
        JSLF xf_ui_vol          ; 2.4.4: Lautstaerkeregler
        lda #0                  ; Knoepfe
        STAL MUI
@b:     LDAL MUI
        cmp #MM_NB
        bcs @r
        jsr mm_bpos
        LDAL MUI
        asl
        tax
        LDALX mm_bt
        pha
        LDALX mm_bte
        tax
        pla
        jsr mu_btn
        INCL MUI
        bra @b
@r:     rtl
mm_bt:  .addr mm_tpa, mu_tb2, mu_tb1, mm_tpl
mm_bte: .addr mm_tpa_en, mu_tb2_en, mu_tb1_en, mm_tpl_en

; Titel, Position, Fortschritt (auch fuer die Live-Anzeige)
mm_info:
        LDAL MUPAU              ; Knopftext Pause / Spielen
        beq @pt
        lda #mm_tgo
        STAL mm_bt
        lda #mm_tgo_en
        STAL mm_bte
        bra @t
@pt:    lda #mm_tpa
        STAL mm_bt
        lda #mm_tpa_en
        STAL mm_bte
@t:     lda #WX+4               ; 2.1.92: Titel und Position erst loeschen
        sta RX                  ; (Live zeichnet ohne Hintergrund)
        lda #WY+16
        sta RY
        lda #MM_W-8
        sta RW
        lda #21
        sta RH
        lda #GRAY
        jsr y9_fill
        lda #WX+6               ; Titel: letzter Teil von MUPATH
        sta SX
        lda #WY+17
        sta SY
        jsr u9_clr
        LDAL MUON
        bne @n
        lda #mu_tnone
        ldx #mu_tnone_en
        jsr u9_sl
        lda #DKGRAY
        CALL setcolor
        jsr u9_draw
        rts
@n:     LDAL MUPATH
        and #$00FF
        STAL MUT                ; Laenge (Pascal, 1 Byte)
        tax
@f:     cpx #1                  ; letzten ':' suchen (Laenge 2 Bytes)
        bcc @s
        LDALX MUPATH+1
        and #$00FF
        cmp #':'
        beq @s
        dex
        bra @f
@s:     inx                     ; X = erstes Zeichen des Namens
        lda #0
        STAL MUT2
@c:     txa
        CMPL MUT
        beq *+4
        bcs @ce
        LDAL MUT2
        cmp #30
        bcs @ce
        phx
        LDALX MUPATH+1
        and #$00FF
        jsr u9_ch
        plx
        inx
        INCL MUT2
        bra @c
@ce:    lda #NAVY
        CALL setcolor
        jsr u9_draw
        lda #WX+6               ; Position x/y (Pause)
        sta SX
        lda #WY+27
        sta SY
        jsr u9_clr
        lda #mu_tpos
        ldx #mu_tpos_en
        jsr u9_sl
        LDAL MUPOS
        inc a
        ldx #0
        jsr u9_num
        lda #'/'
        jsr u9_ch
        LDAL MULEN
        ldx #0
        jsr u9_num
        LDAL MUPAU
        beq @np
        lda #mm_tpz
        ldx #mm_tpz_en
        jsr u9_sl
@np:    lda #BLACK
        CALL setcolor
        jsr u9_draw
        lda #WX+6               ; Fortschritt
        sta RX
        lda #WY+37
        sta RY
        lda #MM_W-12
        sta RW
        lda #6
        sta RH
        lda #WHITE
        jsr mu_box
        LDAL MULEN              ; (Pos * B + Zeile * B / 64) / Laenge
        bne *+5
        jmp @r
        LDAL MUPOS
        ldx #MM_W-16
        jsr mu_gmul
        STAL MUT
        LDAL MUROW
        ldx #MM_W-16
        jsr mu_gmul
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        clc
        ADCL MUT
        pha
        LDAL MULEN
        tax
        pla
        jsr mu_gdiv
        cmp #MM_W-16
        bcc *+5
        lda #MM_W-16
        sta RW
        beq @r
        lda #WX+8
        sta RX
        lda #WY+39
        sta RY
        lda #2
        sta RH
        lda #NAVY
        jmp y9_fill
@r:     rts

xm_mmclick:
        lda #0
        STAL MUI
@l:     LDAL MUI
        cmp #MM_NB
        bcs @r
        jsr mm_bpos
        CALL inrect
        bcs @hit
        INCL MUI
        bra @l
@hit:   LDAL MUI
        jsr mm_cmd
        rtl
@r:     JSLF xf_ui_volclk       ; 2.4.4: Klick auf den Lautstaerkeregler
        bcc @r2
        jsr mu_av
        CALL redraw_win
@r2:    rtl
; Befehl A: 0 Pause/Weiter, 1 naechstes, 2 Stopp, 3 grosser Player
mm_cmd: asl
        tax
        jmp (mm_ct,x)
mm_ct:  .addr mm_c0, mm_c1, mm_c2, mm_c3
mm_c0:  jsr mu_pause
        jmp mm_rd
mm_c1:  jsr mu_c2
        jmp mm_rd
mm_c2:  jsr mu_stop
mm_rd:  CALL redraw_win
        rts
mm_c3:  CALL close_win
        phk
        pea .loword(*+5)
        jmp xm_open
        rts

xm_mmkey:
        lda KEYC
        cmp #$1B                ; Esc: nur schliessen, Musik laeuft weiter
        bne @k
        CALL close_win
        CALL redraw_all
        rtl
@k:     lda KEYC
        and #$00DF              ; gross
        cmp #'N'
        bne @s
        lda #1
        bra @c
@s:     cmp #'S'
        bne @p
        lda #2
        bra @c
@p:     cmp #'P'
        bne @sp
        lda #3
        bra @c
@sp:    lda KEYC
        and #$00FF
        cmp #' '
        bne @r
        lda #0
@c:     jsr mm_cmd
@r:     rtl

; Pause an/aus: Takt ruht (MUPAU), alle Oszillatoren stumm bzw. wieder laut
mu_pause:
        LDAL MUON
        beq @r
        LDAL MUPAU
        eor #1
        STAL MUPAU
        beq @on
        lda #0
        STAL MUCH
@l:     LDAL MUCH
        CMPL MUNCH
        bcs @r
        asl                     ; 2.1.98: nach der Pause neu schreiben
        tax
        lda #$FFFF
        STALX MCHLV
        jsr mu_osc
        ora #$40
        tax
        lda #0
        jsr mu_wr
        jsr mu_oscb
        ora #$40
        tax
        lda #0
        jsr mu_wr
        INCL MUCH
        bra @l
@on:    jsr mu_av
@r:     rts

; Live: alle 15 Ticks Titel/Position/Fortschritt neu
mm_live:
        lda #MMKIND             ; 2.1.92: nur als oberstes Fenster
        jsr mu_istop
        bcc @r
        lda MENU
        bne @r
        LDAL MUNOW
        sec
        SBCL MMLR
        cmp #15
        bcc @r
        LDAL MUNOW
        STAL MMLR
        jsr mu_direct           ; 2.1.91: direkt zeichnen
        jsr mm_info
        jmp mu_dend
@r:     rts
MMLR:   .res 2

; 2.1.89: Pegel fuer den Bildschirmschoner: Summe der ersten 4 Kanaele (0..256),
; 0 wenn keine Musik spielt oder Pause ist
xf_mu_level:
        LDAL MUON
        beq @z
        LDAL MUPAU
        bne @z
        LDAL MCHD
        clc
        ADCL MCHD+2
        ADCL MCHD+4
        ADCL MCHD+6
        rtl
@z:     lda #0
        rtl
