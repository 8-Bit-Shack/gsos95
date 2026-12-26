; ================================================================
; GS/OS95 Schiffe versenken (Bank X6, Fensterart 46)
; gegen den Computer oder gegen einen zweiten IIgs im Netz. Netzspiel
; ueber dieselben kurzen TCP-Nachrichten an Port 6502 wie der Chat:
;   "GSOS95-SPIEL" CR Name CR Befehl CR
; Befehle: E Einladung (Einladender beginnt), J angenommen,
;          Sxy Schuss, Rxyr Ergebnis (0 Wasser, 1 Treffer, 2 versenkt,
;          3 versenkt und alle versenkt), A Abbruch.
; Treffer: noch einmal schiessen. Flotte 5, 4, 3, 3, 2 zufaellig verteilt.
; Felder: SVME eigene (0 Wasser, 1..5 Schiff, +$80 getroffen, $40 Fehlschuss)
;         SVEN Gegner (0 unbekannt, 1 Wasser, 2 Treffer, 3 versenkt)
;         SVCM Computerflotte (wie SVME)
; ================================================================
SVKIND = 46
SV_W   = 256
SV_H   = 156
SV_CW  = 11                     ; Zelle
SV_CH  = 9
SV_LX  = WX+8                   ; eigenes Feld
SV_RX  = WX+136                 ; Gegnerfeld
SV_GY  = WY+28
SV_SY  = SV_GY+10*SV_CH+6       ; Zustand
SV_BY  = WY+SV_H-20             ; Knoepfe

; ---------- oeffnen (DB = Hauptbank) ----------
; aus der Netzwerkumgebung: CHTO_ = Adresse; sonst gegen den Computer
xf_sv_open:                     ; aus der Netzwerkumgebung: Netzspiel an CHTO_
        jsr sv_win
        jsr sv_netnew
        rtl
xf_sv_menu:                     ; aus dem Startmenue: gegen den Computer
        jsr sv_win
        jsr sv_cpunew
        rtl
sv_win: jsr ch_cfgload
        lda #SVKIND
        ldx #SV_W
        ldy #SV_H
        jmp x6_open

; ---------- neue Spiele ----------
sv_clear:
        ldx #0
        lda #0
@z:     STALX SVME
        STALX SVEN
        STALX SVCM
        inx
        inx
        cpx #100
        bcc @z
        ldx #0
@h:     STALX SVHIT
        STALX SVCHT
        inx
        inx
        cpx #12
        bcc @h
        STAL SVSHOT
        STAL SVHTOT
        STAL SVCTOT
        STAL SVQ
        rts
sv_cpunew:
        jsr sv_clear
        lda #SVME
        jsr sv_place
        lda #SVCM
        jsr sv_place
        lda #0
        STAL SVNET
        lda #2                  ; Sie beginnen
        STAL SVST
        CALL redraw_win
        rts
; Netzspiel: Adresse aus CHTO_ (Ziffern) -> SVIP, Einladung schicken
sv_netnew:
        lda #CHTO_
        jsr nb_pips
        bcs sv_cpunew
        LDAL NBNEW
        STAL SVIP
        LDAL NBNEW+2
        STAL SVIP+2
        jsr sv_clear
        lda #SVME
        jsr sv_place
        lda #1
        STAL SVNET
        STAL SVST               ; warte auf Antwort
        lda #'E'
        jsr sv_send1
        CALL redraw_win
        rts

; ---------- Zufall ----------
sv_rnd: LDAL SVSEED
        bne @g
        pha
        pha
        TOOL $2503              ; GetTick
        pla
        ora #1
        STAL SVSEED
        pla
@g:     LDAL SVSEED             ; 16-Bit-Xorshift
        asl
        asl
        asl
        asl
        asl
        asl
        asl
        EORL SVSEED
        STAL SVSEED
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        EORL SVSEED
        STAL SVSEED
        asl
        asl
        asl
        asl
        asl
        asl
        asl
        asl
        EORL SVSEED
        STAL SVSEED
        rts
; Klang zum Ergebnis SVR: Wasser Platsch, sonst Bumm, gewonnen/verloren Tada
sv_fx:  LDAL SVR
        beq @w
        cmp #3
        beq @t
        lda #1
        bra @p
@w:     lda #2
        bra @p
@t:     lda #3
@p:     JSLF xf_snd_fx
        rts
; Zufall 0..A-1
sv_rn:  STAL SVT
        jsr sv_rnd
        and #$7FFF
        pha
        LDAL SVT
        tax
        pla
        CALL gdiv
        lda GMR
        rts

; Flotte in das Feld A (SVME oder SVCM) legen
sv_ships: .word 5, 4, 3, 3, 2
sv_place:
        STAL SVB
        lda #0
        STAL SVK                ; Schiff 0..4
@s:     LDAL SVK
        cmp #5
        bcc *+3
        rts
        asl
        tax
        LDALX sv_ships
        STAL SVL
@try:   lda #2
        jsr sv_rn
        STAL SVDIR                ; 0 waagrecht, 1 senkrecht
        sec
        lda #11
        SBCL SVL                ; Startplaetze: 11 - L
        STAL SVT2
        lda #10
        jsr sv_rn
        STAL SVCX
        LDAL SVT2
        jsr sv_rn
        STAL SVCY
        LDAL SVDIR
        bne @c                  ; senkrecht: X frei, Y begrenzt
        LDAL SVCY                ; waagrecht: Y frei, X begrenzt
        pha
        LDAL SVCX
        STAL SVCY
        pla
        STAL SVCX
@c:     lda #0                  ; frei?
        STAL SVI
@cl:    LDAL SVI
        CMPL SVL
        bcs @put
        jsr sv_idx
        tay
        LDAL SVB
        jsr x6_kb
        lda [LP2],y
        and #$00FF
        beq *+5
        jmp @try
        INCL SVI
        bra @cl
@put:   lda #0
        STAL SVI
@pl:    LDAL SVI
        CMPL SVL
        bcs @nx
        jsr sv_idx
        tay
        LDAL SVB
        jsr x6_kb
        LDAL SVK
        inc a
        sep #$20
        sta [LP2],y
        rep #$20
        INCL SVI
        bra @pl
@nx:    INCL SVK
        jmp @s
; Index der Zelle (SVCX,SVCY) + SVI in Richtung SVDIR
sv_idx: LDAL SVDIR
        beq @h
        LDAL SVCY
        clc
        ADCL SVI
        ldx #10
        CALL gmul
        clc
        ADCL SVCX
        rts
@h:     LDAL SVCY
        ldx #10
        CALL gmul
        clc
        ADCL SVCX
        clc
        ADCL SVI
        rts

; ---------- Schuss auf Feld A (SVME oder SVCM), Zelle X -> Ergebnis A ----------
; 0 Wasser, 1 Treffer, 2 versenkt, 3 alle versenkt; Zaehler SVHIT/SVCHT
sv_eval:
        STAL SVB
        txa
        STAL SVC
        tay
        LDAL SVB
        jsr x6_kb
        lda [LP2],y
        and #$00FF
        bne *+5
        jmp @w
        cmp #$40
        bne *+5                 ; schon Wasser
        jmp @w0
        bit #$0080
        beq *+5                ; schon getroffen: wie Wasser
        jmp @dup
        pha
        ora #$0080
        sep #$20
        sta [LP2],y
        rep #$20
        pla
        dec a                   ; Schiff 0..4
        asl
        STAL SVT
        LDAL SVB                ; Zaehler je Feld
        cmp #SVME
        bne @cm
        INCL SVHTOT
        LDAL SVT
        tax
        LDALX SVHIT
        inc a
        STALX SVHIT
        bra @cs
@cm:    INCL SVCTOT
        LDAL SVT
        tax
        LDALX SVCHT
        inc a
        STALX SVCHT
@cs:    STAL SVT2               ; Treffer dieses Schiffs
        LDAL SVT
        tax
        LDALX sv_ships
        CMPL SVT2
        beq @sunk
        lda #1
        rts
@sunk:  LDAL SVB                ; alle versenkt?
        cmp #SVME
        bne @c2
        LDAL SVHTOT
        bra @c3
@c2:    LDAL SVCTOT
@c3:    cmp #17
        bcc @s2
        lda #3
        rts
@s2:    lda #2
        rts
@w:     lda #$40
        sep #$20
        sta [LP2],y
        rep #$20
@w0:
@dup:   lda #0
        rts

; Ergebnis R fuer Zelle X ins Gegnerfeld SVEN eintragen
sv_mark:
        STAL SVT
        cmp #0
        bne @h
        lda #1
        sep #$20
        STALX SVEN
        rep #$20
        rts
@h:     lda #2
        sep #$20
        STALX SVEN
        rep #$20
        LDAL SVT
        cmp #2
        bcs *+3
        rts
        txa                     ; versenkt: zusammenhaengende Treffer -> 3
        STAL SVC
        jsr sv_sink
        rts
sv_sink:
        LDAL SVC
        tax
        lda #3
        sep #$20
        STALX SVEN
        rep #$20
        ldy #0
@d:     LDAL SVC                ; vier Richtungen
        STAL SVT2
@st:    LDAL SVT2
        phy
        jsr sv_step
        ply
        bcs @nd
        STAL SVT2
        tax
        LDALX SVEN
        and #$00FF
        cmp #2
        bcc @nd
        lda #3
        sep #$20
        STALX SVEN
        rep #$20
        bra @st
@nd:    iny
        cpy #4
        bcc @d
        rts
; Nachbar von Zelle A in Richtung Y (0 rechts, 1 links, 2 unten, 3 oben); C=1 Rand
sv_step:
        STAL SVT3
        cpy #0
        bne @1
        ldx #10
        CALL gdiv
        lda GMR
        cmp #9
        bcs @no
        LDAL SVT3
        inc a
        clc
        rts
@1:     cpy #1
        bne @2
        LDAL SVT3
        ldx #10
        CALL gdiv
        lda GMR
        beq @no
        LDAL SVT3
        dec a
        clc
        rts
@2:     cpy #2
        bne @3
        LDAL SVT3
        cmp #90
        bcs @no
        adc #10
        rts
@3:     LDAL SVT3
        cmp #10
        bcc @no
        sbc #10
        clc
        rts
@no:    sec
        rts

; ---------- Spielzug des Spielers: Zelle X im Gegnerfeld ----------
sv_shoot:
        LDALX SVEN
        and #$00FF
        beq *+3
        rts                     ; schon beschossen
        txa
        STAL SVSHOT
        LDAL SVNET
        bne @net
        LDAL SVSHOT             ; Computer: gleich auswerten
        tax
        lda #SVCM
        jsr sv_eval
        STAL SVR
        LDAL SVSHOT
        tax
        LDAL SVR
        jsr sv_mark
        jmp sv_after
@net:   lda #3                  ; warten auf Ergebnis
        STAL SVST
        LDAL SVSHOT             ; "Sxy"
        ldx #10
        CALL gdiv
        clc
        adc #'0'
        sep #$20
        STAL SVCMD+2            ; y
        rep #$20
        lda GMR
        clc
        adc #'0'
        sep #$20
        STAL SVCMD+1            ; x
        lda #'S'
        STAL SVCMD
        rep #$20
        lda #3
        jsr sv_sendn
        CALL redraw_win
        rts
; nach eigenem Schuss mit Ergebnis SVR
sv_after:
        jsr sv_fx
        LDAL SVR
        cmp #3
        bne @n
        lda #4                  ; gewonnen
        STAL SVST
        bra @d
@n:     cmp #0
        bne @ag                 ; Treffer: noch einmal
        lda #3                  ; Gegner ist dran
        STAL SVST
        LDAL SVNET
        bne @d
        pha                     ; Computer schiesst gleich (nach kurzer Pause)
        pha
        TOOL $2503
        pla
        STAL SVTK
        pla
        bra @d
@ag:    lda #2
        STAL SVST
@d:     CALL redraw_win
        rts

; ---------- Computer schiesst (jedes Bild, wenn dran) ----------
sv_tick:
        LDAL SVQ                ; Netz: Nachricht wartet
        beq @nq
        jsr sv_flush
@nq:    LDAL SVGOT              ; Netzzug angekommen
        beq @ng
        lda #0
        STAL SVGOT
        lda WIN
        cmp #SVKIND
        beq @rd
        jsr sv_win              ; nach vorn holen
        lda #0                  ; Ding
        JSLF xf_snd_fx
        rts
@rd:    CALL redraw_win
        rts
@ng:    lda WIN
        cmp #SVKIND
        beq *+3
        rts
        LDAL SVNET
        beq *+3
        rts
        LDAL SVST
        cmp #3
        beq *+3
        rts
        pha
        pha
        TOOL $2503
        pla
        sec
        SBCL SVTK
        sta TMP
        pla
        lda TMP
        cmp #25
        bcs *+3
        rts
        jsr sv_ai
        tax
        lda #SVME
        jsr sv_eval
        STAL SVR
        jsr sv_fx
        LDAL SVR                ; 2.4.11: das Ergebnis, nicht der Rueckgabewert des Klangs
        cmp #3                  ; (mit Ton schoss der Computer sonst endlos weiter)
        bne @n
        lda #5                  ; verloren
        STAL SVST
        bra @d
@n:     cmp #0
        bne @ag
        lda #2                  ; Sie sind dran
        STAL SVST
        bra @d
@ag:    pha                     ; Treffer: Computer noch einmal
        pha
        TOOL $2503
        pla
        STAL SVTK
        pla
@d:     CALL redraw_win
        rts
; Ziel waehlen: neben offenem Treffer (Schiff nicht versenkt), sonst Zufall
sv_ai:  ldx #0
@o:     LDALX SVME
        and #$00FF
        bit #$0080
        beq @on
        and #$000F              ; Schiff
        dec a
        asl
        tay
        phx
        tyx
        LDALX SVHIT
        STAL SVT2
        LDALX sv_ships
        plx
        CMPL SVT2
        beq @on                 ; versenkt
        txa                     ; offener Treffer: Nachbarn
        STAL SVC
        ldy #0
@nb:    LDAL SVC
        phy
        jsr sv_step
        ply
        bcs @nn
        STAL SVT3
        tax
        LDALX SVME
        and #$00C0
        bne @nn
        LDAL SVT3
        rts
@nn:    iny
        cpy #4
        bcc @nb
        LDAL SVC
        tax
@on:    inx
        cpx #100
        bcc @o
@r:     lda #100                ; Zufall: unbeschossen, Schachbrett zuerst
        jsr sv_rn
        STAL SVT3
        tax
        LDALX SVME
        and #$00C0
        bne @r
        LDAL SVT3
        rts

; ---------- Netz ----------
; Befehl A (ein Zeichen) senden
sv_send1:
        STAL SVCMD
        lda #1
; SVCMD (A Zeichen) als Nachricht vormerken; gesendet wird im Bildtakt
sv_sendn:
        STAL SVCL
        lda #1
        STAL SVQ
        rts
; vorgemerkte Nachricht senden (DB = Hauptbank)
sv_flush:
        lda #0
        STAL SVQ
        LDAL SVIP
        sta DIP
        LDAL SVIP+2
        sta DIP+2
        lda #CHPORT
        sta DPORT
        stz NTLS
        stz NABORT
        JSLF xf_tcp_open
        bcs @f
        lda NWB
        sta PSRC+2
        stz PSRC
        ldy #WB_REQ
        ldx #0
@m:     LDALX sv_mag
        jsr ch_bput
        inx
        cpx #13
        bcc @m
        ldx #0
@n:     txa
        sep #$20
        CMPL CHNM_
        rep #$20
        bcs @ne
        LDALX CHNM_+1
        jsr ch_bput
        inx
        bra @n
@ne:    lda #13
        jsr ch_bput
        ldx #0
@c:     txa
        CMPL SVCL
        bcs @ce
        LDALX SVCMD
        jsr ch_bput
        inx
        bra @c
@ce:    lda #13
        jsr ch_bput
        tya
        sec
        sbc #WB_REQ
        sta WCNT
        lda #WB_REQ
        sta WPTR
        JSLF xf_tcp_write
        php
        JSLF xf_tcp_close
        plp
        bcc @r
@f:     lda #6                  ; Gegner nicht erreichbar
        STAL SVST
        CALL redraw_win
@r:     rts
sv_mag: .byte "GSOS95-SPIEL",13

; Nachricht bekommen (aus ch_got, DB = X6): CHRQ, CHRIP
ch_gsv: ldx #13
        lda #CHNB
        ldy #CHNM
        jsr ch_cpf
        lda #CHFB
        ldy #4
        jsr ch_cpf
        lda #1
        sta CHFL
        jsr nb_seen             ; Gegner auch in die Netzwerkumgebung
        lda CHFB
        and #$00FF
        bne *+3
        rts
        lda CHFB+1
        and #$00FF
        cmp #'E'
        bne @j
        lda CHRIP               ; Einladung: neues Spiel, Gegner beginnt
        sta SVIP
        lda CHRIP+2
        sta SVIP+2
        ldy #14                 ; Name merken
@cn:    lda CHNB,y
        sta SVOPN,y
        dey
        dey
        bpl @cn
        phb
        jsr wv_mdb
        jsr sv_clear
        lda #SVME
        jsr sv_place
        plb
        lda #1
        sta SVNET
        lda #3
        sta SVST
        lda #'J'
        sta SVCMD
        lda #1
        sta SVCL
        sta SVQ
        jmp @pop
@j:     cmp #'J'                ; angenommen: wir beginnen
        bne @s
        lda SVST
        cmp #1
        beq *+5
        jmp @r
        ldx #14
@cj:    lda CHNB,x
        sta SVOPN,x
        dex
        dex
        bpl @cj
        lda #2
        sta SVST
        jmp @pop
@s:     cmp #'S'                ; Schuss auf uns
        bne @rr
        jsr sv_cxy
        bcc *+5
        jmp @r
        phb
        jsr wv_mdb
        txa
        tax
        lda #SVME
        jsr sv_eval
        plb
        sta SVR
        lda #'R'
        sta SVCMD
        lda CHFB+2
        sta SVCMD+1             ; x und y zurueck
        lda SVR
        clc
        adc #'0'
        sta SVCMD+3
        lda #4
        sta SVCL
        lda #1
        sta SVQ
        lda SVR
        cmp #3
        bne @s1
        lda #5                  ; verloren
        sta SVST
        bra @pop
@s1:    cmp #0
        bne @pop                ; Treffer: Gegner bleibt dran
        lda #2
        sta SVST
        bra @pop
@rr:    cmp #'R'                ; Ergebnis unseres Schusses
        bne @a
        jsr sv_cxy
        bcs @r
        lda CHFB+4
        and #$00FF
        sec
        sbc #'0'
        sta SVR
        phb
        jsr wv_mdb
        LDAL SVR
        jsr sv_mark
        jsr sv_after0
        plb
        bra @pop
@a:     cmp #'A'
        bne @r
        lda #7                  ; Gegner hat aufgegeben
        sta SVST
@pop:   lda #1
        sta SVGOT
@r:     rts
; x,y aus CHFB+2/+3 -> X = Zelle. C=1 ungueltig
sv_cxy: lda CHFB+2
        and #$00FF
        sec
        sbc #'0'
        cmp #10
        bcs @no
        sta SVT3
        lda CHFB+3
        and #$00FF
        sec
        sbc #'0'
        cmp #10
        bcs @no
        asl
        sta SVT2
        asl
        asl
        clc
        adc SVT2
        adc SVT3
        tax
        clc
        rts
@no:    sec
        rts
; wie sv_after, ohne Neuzeichnen (aus dem Empfang)
sv_after0:
        LDAL SVR
        cmp #3
        bne @n
        lda #4
        STAL SVST
        rts
@n:     cmp #0
        bne @ag
        lda #3
        STAL SVST
        rts
@ag:    lda #2
        STAL SVST
        rts

; ================= Fenster (DB = Hauptbank) =================
svw_title:
        lda #sv_ttl
        ldx #sv_ttl_en
        jmp t6_sl
svw_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #SV_W-4
        sta RW
        lda #SV_H-16
        sta RH
        lda #GRAY
        jsr x6_fill
        jsr t6_clr              ; Ueberschriften
        lda #sv_tme
        ldx #sv_tme_en
        jsr t6_sl
        lda #SV_LX
        sta SX
        lda #WY+17
        sta SY
        jsr ch_blk
        jsr t6_clr
        LDAL SVNET
        beq @cp
        ldx #0                  ; Name des Gegners
@on:    txa
        sep #$20
        CMPL SVOPN
        rep #$20
        bcs @oe
        LDALX SVOPN+1
        jsr t6_ch
        inx
        bra @on
@cp:    lda #sv_tcpu
        ldx #sv_tcpu_en
        jsr t6_sl
@oe:    lda #SV_RX
        sta SX
        lda #WY+17
        sta SY
        jsr ch_blk
        lda #SV_LX-1            ; zwei Felder
        sta RX
        lda #0
        jsr sv_grid
        lda #SV_RX-1
        sta RX
        lda #1
        jsr sv_grid
        jsr t6_clr              ; Zustand
        LDAL SVST
        asl
        tax
        lda LANG
        beq @de
        LDALX sv_ste
        bra @t
@de:    LDALX sv_stt
@t:     jsr t6_s
        lda #SV_LX
        sta SX
        lda #SV_SY
        sta SY
        LDAL SVST
        cmp #4
        beq @g
        cmp #5
        bcc @k
        lda #7
        bra @c
@g:     lda #GREEN
        bra @c
@k:     lda #BLACK
@c:     CALL setcolor
        jsr t6_draw
        lda #SV_LX              ; Knopf "Neues Spiel"
        sta RX
        lda #SV_BY
        sta RY
        lda #96
        sta RW
        lda #14
        sta RH
        lda #GRAY
        jsr x6_fill
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        CALL bevel
        jsr t6_clr
        lda #sv_tnew
        ldx #sv_tnew_en
        jsr t6_sl
        lda #SV_LX+6
        sta SX
        lda #SV_BY+3
        sta SY
        jmp ch_blk
sv_stt: .addr sv_s0, sv_s1, sv_s2, sv_s3, sv_s4, sv_s5, sv_s6, sv_s7
sv_ste: .addr sv_s0_en, sv_s1_en, sv_s2_en, sv_s3_en, sv_s4_en, sv_s5_en, sv_s6_en, sv_s7_en
; Feld zeichnen: A = 0 eigenes, 1 Gegner; RX = links
sv_grid:
        STAL SVGW
        lda #SV_GY-1
        sta RY
        lda #10*SV_CW+1
        sta RW
        lda #10*SV_CH+1
        sta RH
        lda #BLACK
        jsr x6_fill
        lda RX
        STAL SVGX
        lda #0
        STAL SVI
        STAL SVGR
        STAL SVGC
@c:     LDAL SVGR
        cmp #10
        bcc *+3
        rts
        ldx #SV_CH
        CALL gmul
        clc
        adc #SV_GY
        sta RY
        LDAL SVGC
        ldx #SV_CW
        CALL gmul
        clc
        ADCL SVGX
        inc a
        sta RX
        lda #SV_CW-1
        sta RW
        lda #SV_CH-1
        sta RH
        LDAL SVI
        tax
        LDAL SVGW
        bne @en
        LDALX SVME              ; eigenes Feld
        and #$00FF
        beq @wa
        cmp #$40
        beq @mi
        bit #$0080
        bne @hi
        lda #DKGRAY             ; Schiff
        bra @f
@en:    LDALX SVEN              ; Gegnerfeld
        and #$00FF
        beq @wa
        cmp #1
        beq @mi
        cmp #3
        beq @sk
@hi:    lda #7                  ; Treffer: rot
        bra @f
@sk:    lda #BLACK              ; versenkt
        bra @f
@mi:    lda #WHITE              ; Wasser getroffen
        bra @f
@wa:    lda #NAVY
@f:     jsr x6_fill
        INCL SVI
        INCL SVGC
        LDAL SVGC
        cmp #10
        bcc @n
        lda #0
        STAL SVGC
        INCL SVGR
@n:     jmp @c

; ---------- Klicks ----------
svw_click:
        CALL lmy
        STAL SVT3
        cmp #SV_BY
        bcc @g
        CALL lmx
        cmp #SV_LX+96
        bcs @r
        LDAL SVNET              ; Neues Spiel
        beq @nc
        LDAL SVST               ; Netz: laufendes Spiel aufgeben
        cmp #4
        bcs @nn
        lda #'A'
        jsr sv_send1
        jsr sv_flush
@nn:    jmp sv_netagain
@nc:    jmp sv_cpunew
@r:     rts
@g:     LDAL SVST               ; nur wenn dran
        cmp #2
        bne @r
        LDAL SVT3
        sec
        sbc #SV_GY
        bcc @r
        ldx #SV_CH
        CALL gdiv
        cmp #10
        bcs @r
        STAL SVCY
        CALL lmx
        sec
        sbc #SV_RX
        bcc @r
        ldx #SV_CW
        CALL gdiv
        cmp #10
        bcs @r
        STAL SVCX
        LDAL SVCY
        ldx #10
        CALL gmul
        clc
        ADCL SVCX
        tax
        jmp sv_shoot
; Netz: neue Einladung an denselben Gegner
sv_netagain:
        jsr sv_clear
        lda #SVME
        jsr sv_place
        lda #1
        STAL SVST
        lda #'E'
        jsr sv_send1
        CALL redraw_win
        rts
svw_key:
        lda EVREC+2
        and #$007F
        cmp #$1B
        bne @r
        CALL close_win
        CALL redraw_all
@r:     rts

; ---------- Variablen ----------
SVME:   .res 100
SVEN:   .res 100
SVCM:   .res 100
SVHIT:  .res 12
SVCHT:  .res 12
SVOPN:  .res 16
SVCMD:  .res 8
SVIP:   .res 4
SVST:   .res 2                  ; 0 -, 1 Einladung, 2 Sie, 3 Gegner, 4 gewonnen, 5 verloren, 6 nicht erreichbar, 7 aufgegeben
SVNET:  .res 2
SVQ:    .res 2
SVCL:   .res 2
SVGOT:  .res 2
SVHTOT: .res 2
SVCTOT: .res 2
SVSHOT: .res 2
SVR:    .res 2
SVTK:   .res 2
SVSEED: .res 2
SVB:    .res 2
SVK:    .res 2
SVL:    .res 2
SVDIR:    .res 2
SVCX:    .res 2
SVCY:    .res 2
SVI:    .res 2
SVC:    .res 2
SVT:    .res 2
SVT2:   .res 2
SVT3:   .res 2
SVTX:   .res 2
SVGW:   .res 2
SVGX:   .res 2
SVGR:   .res 2
SVGC:   .res 2
