; ================================================================
; GS/OS95 Netzwerkumgebung (Bank X6, Fensterart 45)
; Rechner finden: UDP-Rundsendung an Port 6502 (nur Uthernet II, Socket 1
; wird zwischen DHCP/DNS/FTP-Daten mitbenutzt) und TCP-Anfrage an Port
; 6502 (jede Karte, fuer gespeicherte/eingetragene Adressen).
;   Anfrage: "GSOS95-WER" CR Name CR Merkmale CR
;   Antwort: "GSOS95-HIER" CR Name CR Merkmale CR
; Merkmale: C = Chat-Empfang, W = Webserver an.
; Jeder Rechner mit Chat-Empfang antwortet (UDP und TCP).
; Liste NBT: 12 Eintraege zu 24 Bytes: IP(4) Name(16) Merkmale(2) Zustand(2)
; Zustand 0 leer, 1 erreichbar, 2 unbekannt/nicht erreichbar.
; ================================================================
NBKIND = 45
NB_W   = 318
NB_H   = 156
NBN    = 12
NBE    = 24
NB_GY  = WY+32                  ; Raster
NB_GH  = NB_H-60
NB_BY  = WY+NB_H-22             ; Adresszeile

; ================= Protokoll (DB = X6) =================
; Feld aus CHRQ ab X bis CR nach A (Laenge + Zeichen, diese Bank), hoechstens Y
ch_cpf: sty CHMX
        jsr x6_kb
        ldy #0
@l:     cpx CHRL
        bcs @e
        lda CHRQ,x
        and #$00FF
        inx
        cmp #13
        beq @e
        cpy CHMX
        bcs @l
        iny
        sep #$20
        sta [LP2],y
        rep #$20
        bra @l
@e:     tya
        sep #$20
        sta [LP2]
        rep #$20
        rts
; Merkmale aus CHFB -> CHFL (Bits)
ch_flp: stz CHFL
        lda CHFB
        and #$00FF
        tay
@l:     cpy #0
        beq @r
        lda CHFB,y
        and #$00FF
        cmp #'C'
        bne @w
        lda #1
        tsb CHFL
@w:     cmp #'W'
        bne @n
        lda #2
        tsb CHFL
@n:     dey
        bra @l
@r:     rts
; Adresse der Gegenstelle -> CHRIP
ch_rip: lda CHMR
        bne @m
        lda #SN_DIPR
        jsr ch_r16
        xba
        sta CHRIP
        lda #SN_DIPR+2
        jsr ch_r16
        xba
        sta CHRIP+2
        rts
@m:     jsr cm_stat
        lda CHSRB+12
        sta CHRIP
        lda CHSRB+14
        sta CHRIP+2
        rts

; Rechner CHRIP, Name CHNB, Merkmale CHFL eintragen (erreichbar)
nb_seen:
        lda CHRIP
        ora CHRIP+2
        bne *+3
        rts
        LDAL NCUR               ; das sind wir selbst
        cmp CHRIP
        bne @f
        LDAL NCUR+2
        cmp CHRIP+2
        bne @f
        rts
@f:     ldx #0                  ; gleiche Adresse?
@l:     lda NBT+22,x
        beq @n
        lda NBT,x
        cmp CHRIP
        bne @n
        lda NBT+2,x
        cmp CHRIP+2
        beq @u
@n:     txa
        clc
        adc #NBE
        tax
        cpx #NBN*NBE
        bcc @l
        ldx #0                  ; freier Platz?
@l2:    lda NBT+22,x
        beq @u
        txa
        clc
        adc #NBE
        tax
        cpx #NBN*NBE
        bcc @l2
        ldx #(NBN-1)*NBE        ; voll: letzten ersetzen
@u:     lda CHRIP
        sta NBT,x
        lda CHRIP+2
        sta NBT+2,x
        lda CHNB
        and #$00FF
        beq @nn                 ; ohne Namen: alten behalten
        phx
        ldy #0
@c:     lda CHNB,y
        sta NBT+4,x
        inx
        inx
        iny
        iny
        cpy #16
        bcc @c
        plx
@nn:    lda CHFL
        sta NBT+20,x
        lda #1
        sta NBT+22,x
        sta NBCHG
        rts

; ---------- Ausgabepuffer CHOB ----------
ch_oc:  ldx CHOL
        cpx #120
        bcs @r
        sep #$20
        sta CHOB,x
        rep #$20
        inc CHOL
@r:     rts
; X = Text (Laenge + Zeichen, diese Bank) anhaengen
ch_ost: lda a:0,x
        and #$00FF
        sta CHMX
@l:     lda CHMX
        beq @r
        inx
        phx
        lda a:0,x
        and #$00FF
        jsr ch_oc
        plx
        dec CHMX
        bra @l
@r:     rts
; feste Zeichen ab X, A Stueck
ch_ofix:
        sta CHMX
@l:     lda CHMX
        beq @r
        phx
        lda a:0,x
        and #$00FF
        jsr ch_oc
        plx
        inx
        dec CHMX
        bra @l
@r:     rts
; Anfrage (A = 0) oder Antwort (A = 1) nach CHOB
ch_owho:
        stz CHOL
        cmp #0
        bne @h
        ldx #ch_mwer
        lda #11
        bra @g
@h:     ldx #ch_mhier
        lda #12
@g:     jsr ch_ofix
        ldx #CHNM_
        jsr ch_ost
        lda #13
        jsr ch_oc
        LDAL CHON
        beq @nw
        lda #'C'
        jsr ch_oc
@nw:    LDAL WVON
        beq @nx
        lda #'W'
        jsr ch_oc
@nx:    lda #13
        jmp ch_oc

; CHOB senden: Uthernet II ueber den gewaehlten Socket (TCP oder UDP)
ch_tx:  lda CHMR
        beq *+5
        jmp cm_tx
        lda #SN_TXWR
        jsr ch_r16
        sta CHRR
        and CHMK
        sta CHO
        clc
        adc CHTXB
        jsr ch_set
        ldy #0
@l:     cpy CHOL
        bcs @e
        lda CHOB,y
        jsr wv_put
        inc CHO
        lda CHO
        cmp CHMK
        beq @n
        bcc @n
        stz CHO
        lda CHTXB
        jsr ch_set
@n:     ldx CHLX
        iny
        bra @l
@e:     lda CHRR
        clc
        adc CHOL
        sta CHV
        lda #SN_TXWR
        jsr ch_w16
        lda #$20                ; SEND
        jmp ch_cmd
; ueber Marinetti (angenommene Verbindung CHCI)
cm_tx:  phb
        phk
        phk
        pla
        and #$00FF
        sta CHT3
        jsr wv_mdb
        pha
        LDAL CHCI
        pha
        LDAL CHT3
        pha
        pea CHOB
        pea $0000
        LDAL CHOL
        pha
        pea $0001
        pea $0000
        TOOL $2D36              ; TCPIPWriteTCP
        pla
        plb
        ldy #40                 ; etwas Zeit zum Abschicken
@w:     phy
        jsr wm_poll
        ply
        dey
        bne @w
        rts

; TCP-Anfrage "WER" bekommen: eintragen, antworten
ch_gwer:
        ldx #11
        lda #CHNB
        ldy #CHNM
        jsr ch_cpf
        lda #CHFB
        ldy #4
        jsr ch_cpf
        jsr ch_flp
        jsr nb_seen
        lda #1
        jsr ch_owho
        jmp ch_tx

; ================= UDP, Socket 1 (DB = X6, ch_s1 gewaehlt) =================
; eigener UDP-Socket auf Port 6502? sonst oeffnen, wenn frei. C=1 belegt
cu_own: lda #SN_SR
        jsr ch_r8
        cmp #0
        beq @op
        cmp #$22
        bne @no                 ; TCP (FTP-Daten): nicht anfassen
        lda #SN_PORT
        jsr ch_r16
        cmp #CHPORT
        bne @op
        clc
        rts
@no:    sec
        rts
@op:    lda #$10                ; CLOSE
        jsr ch_cmd
        lda #$02                ; UDP
        sta CHV
        lda #SN_MR
        jsr ch_w8
        lda #CHPORT
        sta CHV
        lda #SN_PORT
        jsr ch_w16
        lda #$01                ; OPEN
        jsr ch_cmd
        clc
        rts
cu_step:
        jsr cu_own
        bcc *+3
        rts
        jsr ch_rsr
        cmp #8
        bcs *+3
        rts
        stz CHRL
        lda #8                  ; Kopf: IP, Port, Laenge
        jsr ch_rx
        lda CHRQ+6
        xba
        jsr ch_rx
        jsr cu_got
        stz CHRL
        rts
cu_got: ldx #0                  ; "GSOS95-" ab 8
@p:     lda CHRQ+8,x
        and #$00FF
        sta CHT
        lda ch_mwer,x
        and #$00FF
        cmp CHT
        beq *+3
        rts
        inx
        cpx #7
        bcc @p
        lda CHRQ                ; Absender
        sta CHRIP
        lda CHRQ+2
        sta CHRIP+2
        lda CHRQ+4
        xba
        sta CHUP
        lda CHRQ+15
        and #$00FF
        cmp #'W'
        beq @w
        cmp #'H'
        beq @h
        rts
@h:     ldx #20
        bra @g
@w:     ldx #19
@g:     phx
        lda #CHNB
        ldy #CHNM
        jsr ch_cpf
        lda #CHFB
        ldy #4
        jsr ch_cpf
        jsr ch_flp
        jsr nb_seen
        plx
        cpx #19
        beq *+3
        rts
        lda #1                  ; Anfrage: direkt antworten
        jsr ch_owho
cu_to:  ldx #0                  ; an CHRIP:CHUP
@d:     phx
        lda CHRIP,x
        and #$00FF
        sta CHV
        txa
        clc
        adc #SN_DIPR
        jsr ch_w8
        plx
        inx
        cpx #4
        bcc @d
        lda CHUP
        sta CHV
        lda #SN_DPORT
        jsr ch_w16
        jmp ch_tx

; ================= Einspruenge (DB = Hauptbank) =================
; Rundsendung "WER" an alle (nur Uthernet II)
nb_bcast:
        LDAL CHON
        beq @r
        LDAL CHMR
        bne @r
        phb
        phk
        plb
        jsr ch_s1
        jsr cu_own
        bcs @x
        lda #$FFFF
        sta CHRIP
        sta CHRIP+2
        lda #CHPORT
        sta CHUP
        lda #0
        jsr ch_owho
        jsr cu_to
@x:     jsr ch_s3
        plb
@r:     rts

; TCP-Anfrage an Eintrag X (Versatz): Zustand 1 oder 2
nb_probe:
        txa
        STAL NBPX
        LDALX NBT
        sta DIP
        LDALX NBT+2
        sta DIP+2
        lda #CHPORT
        sta DPORT
        stz NTLS
        stz NABORT
        JSLF xf_tcp_open
        bcc *+5
        jmp @no
        lda NWB
        sta PSRC+2
        stz PSRC
        phb
        phk
        plb
        lda #0
        jsr ch_owho
        plb
        ldy #WB_REQ
        ldx #0
@c:     txa
        CMPL CHOL
        bcs @ce
        LDALX CHOB
        sep #$20
        sta [PSRC],y
        rep #$20
        inx
        iny
        bra @c
@ce:    LDAL CHOL
        sta WCNT
        lda #WB_REQ
        sta WPTR
        JSLF xf_tcp_write
        bcc *+5
        jmp @cl
        lda #WB_UDP
        sta WPTR
        lda #WB_UDP+$100
        sta NLIM
        pha                     ; hoechstens 3 s warten
        pha
        TOOL $2503              ; GetTick
        pla
        STAL NBTK2
        pla
@rl:    JSLF xf_tcp_poll        ; lesen, bis drei CR da sind oder zu
        php
        jsr nb_ncr
        plp
        bcs @rd
        cmp #3
        bcs @rd
        JSLF xf_net_esc
        bcs @rd
        pha
        pha
        TOOL $2503
        pla
        sec
        SBCL NBTK2
        sta TMP
        pla
        lda TMP
        cmp #180
        bcc @rl
@rd:    lda WPTR                ; Antwort nach CHRQ
        sec
        sbc #WB_UDP
        cmp #CHRQM
        bcc *+5
        lda #CHRQM
        STAL CHRL
        ldy #WB_UDP
        ldx #0
@r:     txa
        CMPL CHRL
        bcs @re
        lda [PSRC],y
        sep #$20
        STALX CHRQ
        rep #$20
        inx
        iny
        bra @r
@re:    JSLF xf_tcp_close
        phb
        phk
        plb
        jsr nb_phier
        plb
        bcs @no
        rts
@cl:    JSLF xf_tcp_close
@no:    LDAL NBPX               ; nicht erreichbar
        tax
        lda #2
        STALX NBT+22
        rts
; CR in NWB:WB_UDP..WPTR zaehlen -> A
nb_ncr: lda NWB
        sta PSRC+2
        stz PSRC
        ldx #0
        ldy #WB_UDP
@l:     cpy WPTR
        bcs @e
        lda [PSRC],y
        and #$00FF
        cmp #13
        bne @n
        inx
@n:     iny
        bra @l
@e:     txa
        rts
; Antwort "HIER" in CHRQ auswerten (DB = X6). C=1 keine
nb_phier:
        ldx #0
@p:     lda CHRQ,x
        and #$00FF
        sta CHT
        lda ch_mhier,x
        and #$00FF
        cmp CHT
        bne @no
        inx
        cpx #12
        bcc @p
        ldx NBPX
        lda NBT,x
        sta CHRIP
        lda NBT+2,x
        sta CHRIP+2
        ldx #12
        lda #CHNB
        ldy #CHNM
        jsr ch_cpf
        lda #CHFB
        ldy #4
        jsr ch_cpf
        jsr ch_flp
        jsr nb_seen
        clc
        rts
@no:    sec
        rts

; ---------- Fenster oeffnen ----------
xf_nb_open:
        jsr ch_cfgload
        jsr nb_load
        lda #NBKIND
        ldx #NB_W
        ldy #NB_H
        jsr x6_open
        LDAL CHON               ; sichtbar werden (Chat-Empfang)
        bne @s
        jsr ch_start
@s:     jsr nb_refresh
        rtl

; Aktualisieren: alle unbekannt, Rundsendung, gespeicherte fragen
nb_refresh:
        ldx #0
@m:     LDALX NBT+22
        beq @n
        lda #2
        STALX NBT+22
@n:     txa
        clc
        adc #NBE
        tax
        cpx #NBN*NBE
        bcc @m
        lda #1
        STAL NBMSG              ; "Suche ..."
        CALL redraw_win
        LDAL CHON
        beq @tcp
        LDAL CHMR
        bne @tcp
        jsr nb_bcast            ; Uthernet II: Antworten kommen im Bildtakt
        pha
        pha
        TOOL $2503              ; GetTick
        pla
        STAL NBTK
        pla
        lda #1
        STAL NBWT
        rts
@tcp:   jsr nb_askall
        bra nb_done
; alle unbekannten Eintraege per TCP fragen
nb_askall:
        ldx #0
@a:     LDALX NBT+22
        cmp #2
        bne @n
        phx
        jsr nb_probe
        JSLF xf_net_esc
        plx
        bcs @r
@n:     txa
        clc
        adc #NBE
        tax
        cpx #NBN*NBE
        bcc @a
@r:     rts
nb_done:
        lda #0
        STAL NBWT
        lda #2
        STAL NBMSG
        jsr nb_save
        lda WIN
        cmp #NBKIND
        bne @r
        CALL redraw_win
@r:     rts
; jedes Bild (aus xf_ch_poll): Wartezeit der Rundsendung, Neuzeichnen
nb_tick:
        jsr zw_tick             ; gemeinsame Zwischenablage angekommen?
        LDAL NBWT
        beq @c
        pha
        pha
        TOOL $2503              ; GetTick
        pla
        sec
        SBCL NBTK
        sta TMP
        pla
        lda TMP
        cmp #150                ; 2,5 s
        bcc @c
        jsr nb_askall           ; wer nicht geantwortet hat: per TCP
        jmp nb_done
@c:     LDAL NBCHG
        beq @r
        lda #0
        STAL NBCHG
        lda WIN
        cmp #NBKIND
        bne @r
        CALL redraw_win
@r:     rts

; ---------- Liste speichern/laden: *:SYSTEM:GSOS95.NETZ ----------
nb_load:
        LDAL NBLD
        bne @r
        lda #1
        STAL NBLD
        lda #nb_cfgp
        STAL X6FP
        lda #NBT
        STAL X6FB
        lda #NBN*NBE
        STAL X6FL
        jsr x6_fload
        bcc @r
        ldx #NBN*NBE-2
        lda #0
@z:     STALX NBT
        dex
        dex
        bpl @z
@r:     rts
nb_save:
        lda #nb_cfgp
        STAL X6FP
        lda #NBT
        STAL X6FB
        lda #NBN*NBE
        STAL X6FL
        jmp x6_fsave
nb_cfgp: .word 20
        .byte "*:SYSTEM:GSOS95.NETZ"

; ================= Fenster (DB = Hauptbank) =================
nbw_title:
        lda #nb_ttl
        ldx #nb_ttl_en
        jmp t6_sl
nb_btx:  .word WX+6, WX+68, WX+130, WX+192, WX+254
nb_btt:  .addr nb_tref, nb_tchat, nb_tdir, nb_tgame, nb_tclip
nb_btte: .addr nb_tref_en, nb_tchat_en, nb_tdir_en, nb_tgame_en, nb_tclip_en
nbw_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #NB_W-4
        sta RW
        lda #NB_H-16
        sta RH
        lda #GRAY
        jsr x6_fill
        lda #0                  ; Knoepfe
        STAL CHI
@b:     LDAL CHI
        cmp #5
        bcs @be
        asl
        tax
        LDALX nb_btx
        sta RX
        lda #WY+16
        sta RY
        lda #58
        sta RW
        lda #13
        sta RH
        lda #GRAY
        jsr x6_fill
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        CALL bevel
        LDAL CHI
        asl
        tax
        lda LANG
        beq @de
        LDALX nb_btte
        bra @t
@de:    LDALX nb_btt
@t:     pha
        jsr t6_clr
        pla
        jsr t6_s
        lda RX
        clc
        adc #4
        sta SX
        lda #WY+18
        sta SY
        LDAL CHI                ; Knopf ohne Auswahl grau
        beq @bk
        LDAL NBSEL
        beq @gr
        bmi @gr
@bk:    lda #BLACK
        bra @bc
@gr:    lda #DKGRAY
@bc:    CALL setcolor
        jsr t6_draw
        INCL CHI
        jmp @b
@be:    lda #WX+6               ; Raster
        sta RX
        lda #NB_GY
        sta RY
        lda #NB_W-12
        sta RW
        lda #NB_GH
        sta RH
        lda #WHITE
        jsr x6_fill
        jsr ch_sunk
        lda #0
        STAL CHI
        STAL NBNS
@g:     LDAL CHI
        cmp #NBN+1
        bcc *+5
        jmp @ge
        jsr nb_cell
        INCL CHI
        bra @g
@ge:    jsr t6_clr              ; Zustandszeile
        LDAL NBMSG
        cmp #2                  ; 2.. : gemeinsame Zwischenablage
        bcc @m1
        jsr zw_msg
        jmp @md
@m1:    cmp #1
        bne @m2
        lda #nb_tsrch
        ldx #nb_tsrch_en
        jsr t6_sl
        bra @md
@m2:    LDAL NBNS
        ldx #0
        jsr t6_num
        lda #nb_tfound
        ldx #nb_tfound_en
        jsr t6_sl
@md:    lda #WX+6
        sta SX
        lda #NB_BY-11
        sta SY
        jsr ch_blk
        jsr t6_clr              ; Adresszeile
        lda #nb_tadr
        ldx #nb_tadr_en
        jsr t6_sl
        lda #WX+6
        sta SX
        lda #NB_BY+2
        sta SY
        jsr ch_blk
        lda #WX+52
        sta RX
        lda #108
        sta RW
        lda #NB_BY
        sta RY
        lda #12
        sta RH
        lda #3
        jsr ch_fld
        lda #WX+166             ; Knopf Hinzufuegen
        sta RX
        lda #NB_BY-1
        sta RY
        lda #84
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
        lda #nb_tadd
        ldx #nb_tadd_en
        jsr t6_sl
        lda #WX+172
        sta SX
        lda #NB_BY+2
        sta SY
        jmp ch_blk
; Zelle CHI (0 = dieser Rechner, 1.. = NBT); 4 Spalten zu 60, 3 Reihen zu 32
nb_cell:
        LDAL CHI
        beq @me
        dec a
        ldx #NBE
        CALL gmul
        STAL NBX
        tax
        LDALX NBT+22
        bne *+3
        rts
        LDAL NBNS
        inc a
        STAL NBNS
@me:    LDAL NBNS               ; Platz = laufende Nummer (Luecken schliessen)
        LDAL CHI
        beq @p0
        LDAL NBNS
@p0:    STAL NBPOS
        cmp #12
        bcc *+3
        rts
        and #$0003
        ldx #60
        CALL gmul
        clc
        adc #WX+10
        STAL NBCX
        LDAL NBPOS
        lsr
        lsr
        ldx #31
        CALL gmul
        clc
        adc #NB_GY+3
        STAL NBCY
        LDAL NBCX               ; Symbol
        clc
        adc #20
        sta SX
        LDAL NBCY
        sta SY
        lda #i_comp
        sta SPR
        CALL blit4
        jsr t6_clr              ; Name
        LDAL CHI
        bne @o
        lda #CHNM_
        bra @nm
@o:     LDAL NBX
        clc
        adc #NBT+4
@nm:    jsr x6_kb
        lda [LP2]
        and #$00FF
        beq @ip
        cmp #9
        bcc *+5
        lda #8
        STAL CHN2
        ldy #0
@nc:    tya
        CMPL CHN2
        bcs @nd
        iny
        lda [LP2],y
        jsr t6_ch
        bra @nc
@ip:    jsr nb_ipt              ; ohne Namen: Adresse
@nd:    LDAL NBCX
        clc
        adc #2
        sta SX
        LDAL NBCY
        clc
        adc #18
        sta SY
        LDAL NBPOS              ; Auswahl blau hinterlegt
        CMPL NBSEL
        bne @ns
        LDAL CHI
        beq @ns
        lda SX
        dec a
        sta RX
        lda SY
        dec a
        sta RY
        lda #58
        sta RW
        lda #10
        sta RH
        lda #NAVY
        jsr x6_fill
        lda #WHITE
        bra @co
@ns:    lda #BLACK
        LDAL CHI
        beq @co0
        LDAL NBX                ; nicht erreichbar: grau
        tax
        LDALX NBT+22
        cmp #1
        beq @co0
        lda #DKGRAY
        bra @co
@co0:   lda #BLACK
@co:    CALL setcolor
        jsr t6_draw
        LDAL NBPOS              ; Platz -> Eintrag merken (fuer Klicks)
        asl
        tax
        LDAL CHI
        STALX NBMAP
        rts
; Adresse des Eintrags NBX (oder eigene bei CHI = 0) als Text an t6
nb_ipt: ldx #0
@l:     phx
        LDAL CHI
        bne @e
        txa
        tay
        lda NCUR,y
        bra @v
@e:     txa
        clc
        ADCL NBX
        tax
        LDALX NBT
@v:     and #$00FF
        ldx #1
        jsr t6_num
        plx
        inx
        cpx #4
        bcs @r
        phx
        lda #'.'
        jsr t6_ch
        plx
        bra @l
@r:     rts

; ---------- Klicks ----------
nbw_click:
        CALL lmy
        STAL CHT3
        cmp #WY+16
        bcc @r
        cmp #WY+29
        bcs @g
        CALL lmx                ; Knopfreihe
        sec
        sbc #WX+6
        bcc @r
        ldx #62
        CALL gdiv
        cmp #5
        bcs @r
        asl
        tax
        jmp (@bt,x)
@bt:    .addr nb_refresh, nb_chat, nb_dir, nb_game, nb_clip
@r:     rts
@g:     cmp #NB_GY
        bcc @r
        cmp #NB_GY+NB_GH
        bcs @a
        CALL lmx                ; Raster
        sec
        sbc #WX+10
        bcc @r
        ldx #60
        CALL gdiv
        cmp #4
        bcs @r
        STAL NBX
        LDAL CHT3
        sec
        sbc #NB_GY+3
        bcc @r
        ldx #31
        CALL gdiv
        cmp #3
        bcs @r
        asl
        asl
        ORAL NBX
        STAL NBX
        CMPL NBNS               ; nur belegte Plaetze (0 = wir selbst)
        beq @ok
        bcs @no
@ok:    LDAL NBX
        beq @no
        lda #$4E00              ; Doppelklick: Chat
        ORAL NBX
        JSLF xf_dblclick
        bcc @s
        jmp nb_chat
@s:     LDAL NBX
        STAL NBSEL
        CALL redraw_win
        rts
@no:    lda #$FFFF
        STAL NBSEL
        CALL redraw_win
        rts
@a:     cmp #NB_BY-1            ; Adresszeile
        bcc @r2
        CALL lmx
        cmp #WX+166
        bcs nb_add
        lda #3
        STAL CHF
        CALL redraw_win
@r2:    rts
; eingetragene Adresse hinzufuegen und fragen
nb_add: jsr nb_pip
        bcs @r
        phb
        phk
        plb
        stz CHNB
        lda NBNEW
        sta CHRIP
        lda NBNEW+2
        sta CHRIP+2
        stz CHFL
        jsr nb_seen
        plb
        ldx #0                  ; als unbekannt markieren und fragen
@f:     LDALX NBT
        CMPL NBNEW
        bne @n
        LDALX NBT+2
        CMPL NBNEW+2
        beq @p
@n:     txa
        clc
        adc #NBE
        tax
        cpx #NBN*NBE
        bcc @f
        rts
@p:     lda #2
        STALX NBT+22
        lda #0
        sep #$20
        STAL NBADR
        rep #$20
        lda #1
        STAL NBMSG
        CALL redraw_win
        jsr nb_askall
        jmp nb_done
@r:     rts
; Text an A (Laenge + Zeichen, diese Bank) als Adresse -> NBNEW. C=1 ungueltig
nb_pips:
        jsr x6_kb
        ldy #0
@c:     lda [LP2],y
        tyx
        STALX NBADR
        iny
        iny
        cpy #16
        bcc @c
; NBADR "a.b.c.d" -> NBNEW (4 Bytes). C=1 ungueltig
nb_pip: lda #0
        STAL NBNEW
        STAL NBNEW+2
        STAL CHT                ; Stelle
        STAL CHN2               ; Zahl
        LDAL NBADR
        and #$00FF
        beq @bad
        STAL CHT3
        ldy #0
@l:     tya
        CMPL CHT3
        bcs @end
        iny
        tyx
        LDALX NBADR
        and #$00FF
        cmp #'.'
        beq @dot
        sec
        sbc #'0'
        cmp #10
        bcs @bad
        pha
        LDAL CHN2
        ldx #10
        CALL gmul
        STAL CHN2
        pla
        clc
        ADCL CHN2
        STAL CHN2
        cmp #256
        bcs @bad
        bra @l
@dot:   jsr @st
        bcs @bad
        bra @l
@end:   jsr @st
        bcs @bad
        LDAL CHT
        cmp #4
        bne @bad
        clc
        rts
@bad:   sec
        rts
@st:    LDAL CHT
        cmp #4
        bcs @x
        tax
        LDAL CHN2
        sep #$20
        STALX NBNEW
        rep #$20
        INCL CHT
        lda #0
        STAL CHN2
        clc
@x:     rts

; gewaehlter Eintrag -> NBX (Versatz). C=1 keiner
nb_selx:
        LDAL NBSEL
        bmi @no
        beq @no
        asl
        tax
        LDALX NBMAP
        beq @no
        dec a
        ldx #NBE
        CALL gmul
        STAL NBX
        clc
        rts
@no:    sec
        rts
; Adresse des Eintrags NBX als Text nach CHTO_
nb_tocht:
        lda #0
        STAL CHTO_
        ldx #0
@l:     phx
        txa
        clc
        ADCL NBX
        tax
        LDALX NBT
        and #$00FF
        jsr nb_dnum
        plx
        inx
        cpx #4
        bcs @r
        phx
        lda #'.'
        jsr nb_tc
        plx
        bra @l
@r:     rts
nb_dnum:
        STAL CHBV
        lda #0
        STAL CHBF
        lda #100
        jsr @d
        lda #10
        jsr @d
        LDAL CHBV
        clc
        adc #'0'
        jmp nb_tc
@d:     STAL CHBD
        lda #0
        STAL CHBC
@l:     LDAL CHBV
        CMPL CHBD
        bcc @o
        SBCL CHBD
        STAL CHBV
        INCL CHBC
        bra @l
@o:     LDAL CHBC
        ORAL CHBF
        beq @r
        lda #1
        STAL CHBF
        LDAL CHBC
        clc
        adc #'0'
        jmp nb_tc
@r:     rts
nb_tc:  pha
        LDAL CHTO_
        and #$00FF
        inc a
        sep #$20
        STAL CHTO_
        rep #$20
        tax
        pla
        sep #$20
        STALX CHTO_
        rep #$20
        rts
nb_chat:
        jsr nb_selx
        bcs @r
        jsr nb_tocht
        lda #2
        STAL CHF
        JSLF xf_ch_open
@r:     rts
nb_dir: jsr nb_selx
        bcs @r
        jsr nb_tocht
        JSLF xf_fr_open         ; Freigabe des anderen Rechners
@r:     rts
; ================================================================
; Gemeinsame Zwischenablage: Text der Ablage (Editor, hoechstens ZW_MAX
; Zeichen) an den gewaehlten Rechner. Nachricht wie beim Spiel:
; "GSOS95-ABLAG" CR Name CR Text CR, Zeilenenden im Text als $01.
; ================================================================
ZW_MAX = 200
nb_clip:
        jsr nb_selx
        bcs @r
        JSLF xf_ed_getclip      ; A = Laenge, [PDST] = Text
        cmp #0
        bne @t
        lda #4                  ; Ablage leer
        STAL NBMSG
        CALL redraw_win
@r:     rts
@t:     cmp #ZW_MAX+1
        bcc *+5
        lda #ZW_MAX
        STAL ZWL
        ldy #0
@c:     tya
        CMPL ZWL
        bcs @ce
        lda [PDST],y
        and #$00FF
        cmp #13
        bne *+5
        lda #1
        tyx
        sep #$20
        STALX ZWB
        rep #$20
        iny
        bra @c
@ce:    LDAL NBX                ; Adresse des Rechners
        tax
        LDALX NBT
        sta DIP
        LDALX NBT+2
        sta DIP+2
        LDAL NBX                ; Name fuer die Meldung (Laengenbyte + Text)
        tax
        ldy #0
@nm:    LDALX NBT+4
        phx
        tyx
        STALX ZWNM
        plx
        inx
        inx
        iny
        iny
        cpy #16
        bcc @nm
@op:    lda #CHPORT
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
@m:     LDALX zw_mag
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
@x:     txa
        CMPL ZWL
        bcs @xe
        LDALX ZWB
        jsr ch_bput
        inx
        bra @x
@xe:    lda #13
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
        bcs @f
        lda #2                  ; gesendet
        bra @s
@f:     lda #5                  ; nicht erreichbar
@s:     STAL NBMSG
        CALL redraw_win
        rts
zw_mag: .byte "GSOS95-ABLAG",13

; Nachricht bekommen (aus ch_got, DB = X6): Text in die Ablage
ch_gzw: ldx #13
        lda #CHNB
        ldy #CHNM
        jsr ch_cpf
        lda #1
        sta CHFL
        phx
        jsr nb_seen
        plx
        ldy #0                  ; Text bis CR, $01 -> CR
@l:     cpx CHRL
        bcs @e
        lda CHRQ,x
        and #$00FF
        inx
        cmp #13
        beq @e
        cmp #1
        bne *+5
        lda #13
        cpy #ZW_MAX
        bcs @l
        sep #$20
        sta ZWB,y
        rep #$20
        iny
        bra @l
@e:     sty ZWL
        phk
        phk
        pla
        and #$00FF
        sta PSRC+2
        lda #ZWB
        sta PSRC
        phb
        jsr wv_mdb              ; Editor-Ablage liegt in der Hauptbank
        tya
        JSLF xf_ed_setclip
        plb
        ldx #14                 ; Absender fuer die Meldung
@cn:    lda CHNB,x
        sta ZWNM,x
        dex
        dex
        bpl @cn
        lda #3
        sta NBMSG
        lda #1
        sta ZWGOT
        rts

; Zustandszeile fuer NBMSG 2..5 an T6
zw_msg: cmp #4
        bne @1
        lda #zw_tleer
        ldx #zw_tleer_en
        jmp t6_sl
@1:     cmp #5
        bne @2
        lda #zw_tnot
        ldx #zw_tnot_en
        jmp t6_sl
@2:     pha
        cmp #2
        bne @3
        lda #zw_tsent
        ldx #zw_tsent_en
        bra @4
@3:     lda #zw_tgot
        ldx #zw_tgot_en
@4:     jsr t6_sl
        pla
        lda #ZWNM
        jmp t6_s

; nb_tick: empfangene Ablage melden (Netzwerkumgebung nach vorn, Ding)
zw_tick:
        LDAL ZWGOT
        bne *+3
        rts
        lda #0
        STAL ZWGOT
        jsr ch_cfgload          ; Netzwerkumgebung zeigen (ohne neue Suche)
        jsr nb_load
        lda #NBKIND
        ldx #NB_W
        ldy #NB_H
        jsr x6_open
        lda #3
        STAL NBMSG
        CALL redraw_win
        lda #0                  ; Ding
        JSLF xf_snd_fx
        rts

ZWB:    .res ZW_MAX+2
ZWL:    .res 2
ZWNM:   .res 18
ZWGOT:  .res 2

nb_game:
        jsr nb_selx
        bcs @r
        jsr nb_tocht
        JSLF xf_sv_open         ; Schiffe versenken
@r:     rts

; ---------- Tasten ----------
nbw_key:
        lda EVREC+2
        and #$007F
        cmp #$1B
        bne @1
        CALL close_win
        CALL redraw_all
        rts
@1:     cmp #$0D
        bne @2
        LDAL NBADR
        and #$00FF
        beq @c
        jmp nb_add
@c:     jmp nb_chat
@2:     pha
        lda #NBADR
        jsr x6_kb
        pla
        cmp #$08
        beq @bs
        cmp #$7F
        beq @bs
        cmp #'.'
        beq @ok
        cmp #'0'
        bcc @r
        cmp #'9'+1
        bcs @r
@ok:    pha
        lda [LP2]
        and #$00FF
        cmp #15
        pla
        bcs @r
        pha
        lda [LP2]
        and #$00FF
        inc a
        sep #$20
        sta [LP2]
        rep #$20
        tay
        pla
        sep #$20
        sta [LP2],y
        rep #$20
        bra @dr
@bs:    lda [LP2]
        and #$00FF
        beq @r
        dec a
        sep #$20
        sta [LP2]
        rep #$20
@dr:    CALL redraw_win
@r:     rts

; ---------- Variablen ----------
NBT:    .res NBN*NBE
NBMAP:  .res 2*13
NBADR:  .res 18
NBNEW:  .res 4
NBSEL:  .res 2
NBX:    .res 2
NBPX:   .res 2
NBNS:   .res 2
NBPOS:  .res 2
NBCX:   .res 2
NBCY:   .res 2
NBMSG:  .res 2
NBWT:   .res 2
NBTK:   .res 2
NBTK2:  .res 2
NBCHG:  .res 2
NBLD:   .res 2
CHNB:   .res 16
CHFB:   .res 6
CHFL:   .res 2
CHRIP:  .res 4
CHUP:   .res 2
CHNEED: .res 2
CHMX:   .res 2
CHOB:   .res 128
CHOL:   .res 2
CHSB:   .res 2
CHRXB:  .res 2
CHTXB:  .res 2
CHMK:   .res 2
