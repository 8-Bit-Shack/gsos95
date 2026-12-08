; ================================================================
; GS/OS95 Chat (Bank X6, Fensterart 44): Nachrichten zwischen zwei IIgs,
; im Stil von WinPopup. Jede Nachricht ist eine kurze TCP-Verbindung zu
; Port 6502 der Gegenstelle:
;     "GSOS95-CHAT" CR  Antwortadresse CR  Name CR  Text CR
; Empfang: Uthernet II (Socket 3, 1 KB, $5C00/$7C00) oder Marinetti
; (eigenes Listen auf Port 6502). Senden geht ueber die normale
; TCP-Schicht (alle Karten). Kommt eine Nachricht und das Fenster ist
; nicht vorn, springt es nach vorn und piept.
; Gegenstelle und eigener Name stehen in *:SYSTEM:GSOS95.CHAT.
; Netzwerkteil mit DB = diese Bank (Variablen absolut), Fensterteil mit
; DB = Hauptbank (Variablen ueber LDAL/STAL).
; ================================================================
CHKIND = 44
CH_W   = 256
CH_H   = 150
CHPORT = 6502
CHS    = $0700                  ; Register Socket 3
CHRX   = $7C00
CHMASK = $03FF
CHRQM  = 250                    ; Nachricht hoechstens so lang
CHHN   = 8                      ; Zeilen im Verlauf
CHHL   = 36                     ; je Zeile: Laenge, Art, 34 Zeichen
CHWR   = 33                     ; umbrechen nach so vielen Zeichen
CHTM   = 31                     ; Gegenstelle hoechstens
CHNM   = 15                     ; Name hoechstens
CHXM   = 80                     ; Nachricht hoechstens
CH_FY  = WY+16                  ; Felder An/Name
CH_HY  = WY+40                  ; Verlauf
CH_IY  = WY+CH_H-22             ; Eingabe

; ---------- Fenster oeffnen ----------
xf_ch_open:
        jsr ch_cfgload
        lda #CHKIND
        ldx #CH_W
        ldy #CH_H
        jsr x6_open
        LDAL CHTO_              ; Gegenstelle bekannt: gleich schreiben
        and #$00FF
        beq @nf
        lda #2
        STAL CHF
@nf:    LDAL CHON               ; gleich empfangsbereit
        bne @r
        jsr ch_start
@r:     rtl

; ---------- jedes Bild (DB = Hauptbank) ----------
xf_ch_poll:
        jsr nb_tick             ; Netzwerkumgebung
        jsr sv_tick             ; Schiffe versenken
        jsr sc6_tick            ; 2.1.90: Schach
        LDAL CHON
        bne @g
        rtl
@g:     LDAL CHMR
        bne @go
        lda NCARD
        cmp #NC_W5100
        bne @off
        lda NSLOTX
        beq @off
        STAL CHLX
@go:    phb
        phk
        plb
        jsr ch_step
        plb
        LDAL CHGOT              ; Nachricht angekommen?
        bne @new
        rtl
@new:   lda #0
        STAL CHGOT
        lda WIN
        cmp #CHKIND
        beq @dr
        lda #CHKIND             ; nach vorn holen (wie WinPopup)
        ldx #CH_W
        ldy #CH_H
        jsr x6_open
        lda #0                  ; Ding
        JSLF xf_snd_fx
        rtl
@dr:    CALL redraw_win
        rtl
@off:   lda #0
        STAL CHON
        rtl

; ---------- Empfang einschalten (DB = Hauptbank) ----------
ch_start:
        lda #0
        STAL CHMSG
        STAL CHST
        STAL CHMR
        stz NABORT
        JSLF xf_net_start
        bcs @nn
        lda NCARD
        cmp #NC_W5100
        beq @w
        cmp #NC_MARI
        bne @oc
        phb
        phk
        plb
        jsr cm_listen
        plb
        bcs @nn
        lda #1
        STAL CHMR
        bra @on
@w:     lda NSLOTX
        STAL CHLX
        phb
        phk
        plb
        jsr ch_s3
        jsr ch_listen
        plb
@on:    lda #1
        STAL CHON
        rts
@oc:    lda #1                  ; andere Karte: nur senden
        bra @m
@nn:    lda #2
@m:     STAL CHMSG
        rts

; ================= Uthernet II, Socket 3 (DB = X6) =================
ch_set: ldx CHLX
        sep #$20
        xba
        sta f:UIO+1,x
        xba
        sta f:UIO+2,x
        rep #$20
        rts
ch_r8:  clc
        adc CHSB
        jsr ch_set
        jmp wv_get
ch_w8:  clc
        adc CHSB
        jsr ch_set
        lda CHV
        jmp wv_put
ch_r16: clc
        adc CHSB
        jsr ch_set
        jsr wv_get
        xba
        sta CHT
        jsr wv_get
        ora CHT
        rts
ch_w16: clc
        adc CHSB
        jsr ch_set
        lda CHV
        xba
        jsr wv_put
        lda CHV
        jmp wv_put
ch_cmd: sta CHV
        lda #SN_CR
        jsr ch_w8
        ldy #0
@w:     lda #SN_CR
        jsr ch_r8
        beq @r
        dey
        bne @w
@r:     rts
ch_rsr: lda #SN_RSR
        jsr ch_r16
        sta CHT2
        lda #SN_RSR
        jsr ch_r16
        cmp CHT2
        bne ch_rsr
        rts
; Socket 3 auf Port 6502 lauschen lassen
ch_listen:
        lda #$10                ; CLOSE
        jsr ch_cmd
        lda #$01                ; TCP
        sta CHV
        lda #SN_MR
        jsr ch_w8
        lda #CHPORT
        sta CHV
        lda #SN_PORT
        jsr ch_w16
        lda #$01                ; OPEN
        jsr ch_cmd
        ldy #0
@w:     phy
        lda #SN_SR
        jsr ch_r8
        ply
        cmp #$13
        beq @l
        dey
        bne @w
        rts
@l:     lda #$02                ; LISTEN
        jsr ch_cmd
        stz CHST
        rts
; Verbindung beenden, wieder lauschen
ch_close:
        lda CHMR
        beq *+5
        jmp cm_cclose
        lda #$08                ; DISCON
        jsr ch_cmd
        ldy #0
@w:     phy
        lda #SN_SR
        jsr ch_r8
        ply
        cmp #0
        beq @c
        dey
        bne @w
@c:     stz CHST
        jmp ch_listen
; Socket waehlen: 3 = Chat (TCP), 1 = Netzwerkumgebung (UDP)
ch_s3:  lda #CHS
        sta CHSB
        lda #CHRX
        sta CHRXB
        lda #$5C00
        sta CHTXB
        lda #CHMASK
        sta CHMK
        rts
ch_s1:  lda #$0500
        sta CHSB
        lda #$7000
        sta CHRXB
        lda #$5000
        sta CHTXB
        lda #$07FF
        sta CHMK
        rts
; Schritt
ch_step:
        lda CHMR
        beq *+5
        jmp cm_step
        jsr ch_s3
        jsr ch_tstep
        lda CHST                ; UDP nur zwischen zwei Verbindungen
        bne @r
        jsr ch_s1
        jsr cu_step
        jsr ch_s3
@r:     rts
ch_tstep:
        lda #SN_SR
        jsr ch_r8
        sta CHSR
        lda CHST
        bne @rd
        lda CHSR
        cmp #$14                ; LISTEN
        beq @r
        cmp #$17                ; ESTABLISHED
        beq @new
        cmp #$1C                ; CLOSE_WAIT (schon alles da)
        beq @new
        jmp ch_listen
@new:   lda #1
        sta CHST
        stz CHRL
        stz CHTO
@rd:    jsr ch_rsr
        cmp #0
        beq @em
        jsr ch_rx
        jsr ch_full
        bcc @r
        jsr ch_got
        jmp ch_close
@em:    lda CHSR
        cmp #$17
        bne @end
        inc CHTO
        lda CHTO
        cmp #2000
        bcs @end
@r:     rts
@end:   jsr ch_full             ; Gegenstelle hat beendet
        bcc @x
        jsr ch_got
@x:     jmp ch_close
; A Bytes nach CHRQ (Rest verwerfen)
ch_rx:  sta CHN
        lda #SN_RXRD
        jsr ch_r16
        sta CHRR
        and CHMK
        sta CHO
        clc
        adc CHRXB
        jsr ch_set
        ldy #0
@l:     cpy CHN
        bcs @e
        jsr wv_get
        ldx CHRL
        cpx #CHRQM
        bcs @sk
        sep #$20
        sta CHRQ,x
        rep #$20
        inc CHRL
@sk:    inc CHO
        lda CHO
        cmp CHMK
        beq @n
        bcc @n
        stz CHO
        lda CHRXB
        jsr ch_set
@n:     ldx CHLX
        iny
        bra @l
@e:     lda CHRR
        clc
        adc CHN
        sta CHV
        lda #SN_RXRD
        jsr ch_w16
        lda #$40                ; RECV
        jmp ch_cmd
; vollstaendig? Chat vier CR, Anfrage/Spiel drei CR. C=1
ch_full:
        lda CHRL
        cmp #8
        bcc @no
        lda CHRQ+7
        and #$00FF
        ldx #4
        cmp #'C'
        beq @nc
        ldx #3
@nc:    stx CHNEED
        ldx #0
        ldy #0
@l:     cpx CHRL
        bcs @no
        lda CHRQ,x
        and #$00FF
        cmp #13
        bne @n
        iny
        cpy CHNEED
        bcs @y
@n:     inx
        bra @l
@no:    clc
        rts
@y:     sec
        rts

; ================= Marinetti (DB = X6) =================
cm_listen:
        phb
        jsr wv_mdb
        pha
        lda USERID
        pha
        pea $0000
        pea $0000
        pea $0000
        pea $0000
        pea $0040
        TOOL $2336              ; TCPIPLogin
        pla
        bcs @e
        STAL CHLI
        pha
        pea CHPORT
        TOOL $3736              ; TCPIPSetSourcePort
        pha
        LDAL CHLI
        pha
        TOOL $4E36              ; TCPIPListenTCP
        pla
        bcs @e
        plb
        clc
        rts
@e:     plb
        sec
        rts
cm_end: STAL CHT3
        phb
        jsr wv_mdb
        pha
        LDAL CHT3
        pha
        TOOL $2F36              ; TCPIPCloseTCP
        pla
        LDAL CHT3
        pha
        TOOL $2436              ; TCPIPLogout
        plb
        rts
cm_stat:
        phb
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
        pea CHSRB
        TOOL $3136              ; TCPIPStatusTCP
        pla
        plb
        rts
cm_step:
        jsr wm_poll
        lda CHCI
        bne @have
        phb
        jsr wv_mdb
        pha
        LDAL CHLI
        pha
        pea $0000
        TOOL $4F36              ; TCPIPAcceptTCP
        pla
        plb
        bcc *+5
        jmp @r
        cmp #0
        bne *+5
        jmp @r
        sta CHCI
        lda #1
        sta CHST
        stz CHRL
        stz CHTO
@have:  lda #CHRQM
        sec
        sbc CHRL
        beq @ck
        sta CHN
        phb
        phk
        phk
        pla
        and #$00FF
        sta CHT3
        jsr wv_mdb
        pha
        LDAL CHCI
        pha
        pea $0000
        LDAL CHT3
        pha
        LDAL CHRL
        clc
        adc #CHRQ
        pha
        pea $0000
        LDAL CHN
        pha
        LDAL CHT3
        pha
        pea CHRRB
        TOOL $2E36              ; TCPIPReadTCP
        pla
        plb
        lda CHRRB
        beq @ck
        clc
        adc CHRL
        sta CHRL
        stz CHTO
        jsr ch_full
        bcc @r
        jsr ch_got
        jmp cm_cclose
@ck:    jsr cm_stat
        lda CHSRB
        cmp #MR_ESTAB
        bne @cl
        inc CHTO
        lda CHTO
        cmp #2000
        bcs @cl
@r:     rts
@cl:    jsr ch_full
        bcc @x
        jsr ch_got
@x:     jmp cm_cclose
cm_cclose:
        lda CHCI
        beq @z
        jsr cm_end
        stz CHCI
@z:     stz CHST
        rts

; ---------- Nachricht auswerten (DB = X6) ----------
; CHRQ: "GSOS95-CHAT" CR Adresse CR Name CR Text CR
ch_got: ldx #0                  ; "GSOS95-" ?
@p:     lda CHRQ,x
        and #$00FF
        sta CHT
        lda ch_magic,x
        and #$00FF
        cmp CHT
        beq *+3
        rts
        inx
        cpx #7
        bcc @p
        jsr ch_rip              ; Adresse der Gegenstelle
        lda CHRQ+7
        and #$00FF
        cmp #'W'
        bne @nw
        jmp ch_gwer
@nw:    cmp #'S'
        bne @na
        jmp ch_gsv
@na:    cmp #'A'                ; gemeinsame Zwischenablage (netz.inc)
        bne @nz
        jmp ch_gzw
@nz:    cmp #'Z'                ; 2.1.90: Schach (sc6.inc)
        bne @ch
        jmp ch_gsc
@ch:    ldx #12                 ; Chat: Absender in die Netzwerkumgebung
        lda #CHFROM
        ldy #CHTM
        jsr ch_cpf
        lda #CHNB
        ldy #CHNM
        jsr ch_cpf
        lda #1
        sta CHFL
        jsr nb_seen
        ldx #0
@k:     lda CHRQ,x
        and #$00FF
        sta CHT
        lda ch_magic,x
        and #$00FF
        cmp CHT
        beq *+3
        rts
        inx
        cpx #12
        bcc @k
        ldy #0                  ; Antwortadresse -> CHFROM
@a:     lda CHRQ,x
        and #$00FF
        inx
        cmp #13
        beq @ae
        cpy #CHTM
        bcs @a
        sep #$20
        sta CHFROM+1,y
        rep #$20
        iny
        bra @a
@ae:    tya
        sep #$20
        sta CHFROM
        rep #$20
        stz CHLB                ; Zeile: "Name: Text"
        ldy #0
@n:     lda CHRQ,x
        and #$00FF
        inx
        cmp #13
        beq @ne
        cpy #CHNM
        bcs @n
        jsr ch_lbc
        iny
        bra @n
@ne:    cpy #0                  ; ohne Namen: Adresse
        bne @nc
        phx
        ldx #0
@fc:    txa
        sep #$20
        cmp CHFROM
        rep #$20
        bcs @fe
        lda CHFROM+1,x
        and #$00FF
        jsr ch_lbc
        inx
        bra @fc
@fe:    plx
@nc:    lda #':'
        jsr ch_lbc
        lda #' '
        jsr ch_lbc
@t:     cpx CHRL
        bcs @te
        lda CHRQ,x
        and #$00FF
        inx
        cmp #13
        beq @te
        cmp #' '
        bcc @t
        jsr ch_lbc
        bra @t
@te:    lda #0                  ; empfangen
        jsr ch_hadd
        sep #$20                ; Gegenstelle leer: Antwortadresse uebernehmen
        lda CHTO_
        rep #$20
        and #$00FF
        bne @g
        ldx #CHTM
        sep #$20
@cp:    lda CHFROM,x
        sta CHTO_,x
        dex
        bpl @cp
        rep #$20
        lda #2                  ; gleich antworten
        sta CHF
@g:     inc CHCNT
        lda #1
        sta CHGOT
        rts
ch_magic: .byte "GSOS95-CHAT",13
ch_mwer:  .byte "GSOS95-WER",13
ch_mhier: .byte "GSOS95-HIER",13
; Zeichen A an CHLB anhaengen (absolut oder lang egal: DB beliebig)
ch_lbc: phx
        and #$00FF
        pha
        LDAL CHLB
        cmp #CHXM+CHNM+4
        bcs @x
        tax
        pla
        sep #$20
        STALX CHLB+2
        rep #$20
        INCL CHLB
        plx
        rts
@x:     pla
        plx
        rts

; ---------- Verlauf (DB beliebig) ----------
; CHLB (Laenge + Zeichen) als Zeilen zu CHWR Zeichen anhaengen, Art A
; (0 empfangen, 1 eigene, 2 Hinweis)
ch_hadd:
        STAL CHK
        lda #0
        STAL CHI
@ch:    LDAL CHI
        CMPL CHLB
        bcc @s
        rts
@s:     ldx #0                  ; nach oben schieben
@sc:    LDALX CHH+CHHL
        STALX CHH
        inx
        inx
        cpx #(CHHN-1)*CHHL
        bcc @sc
        LDAL CHLB               ; Stueck: bis CHWR Zeichen
        sec
        SBCL CHI
        cmp #CHWR+1
        bcc @ln
        lda #CHWR               ; an einem Leerzeichen umbrechen
        STAL CHN2
@ws:    LDAL CHI
        clc
        ADCL CHN2
        tax
        LDALX CHLB+2
        and #$00FF
        cmp #' '
        beq @wf
        LDAL CHN2
        dec a
        STAL CHN2
        cmp #CHWR/2
        bcs @ws
        lda #CHWR               ; kein Leerzeichen: hart umbrechen
        bra @ln
@wf:    LDAL CHN2
@ln:    STAL CHN2
        sep #$20
        STAL CHH+(CHHN-1)*CHHL
        LDAL CHK
        STAL CHH+(CHHN-1)*CHHL+1
        rep #$20
        ldy #0
@cc:    tya
        CMPL CHN2
        bcs @nx
        LDAL CHI
        tax
        LDALX CHLB+2
        pha
        tya
        tax
        pla
        sep #$20
        STALX CHH+(CHHN-1)*CHHL+2
        rep #$20
        INCL CHI
        iny
        bra @cc
@nx:    LDAL CHI                ; Leerzeichen am Umbruch auslassen
        CMPL CHLB
        bcs @nz
        tax
        LDALX CHLB+2
        and #$00FF
        cmp #' '
        bne @nz
        INCL CHI
@nz:    jmp @ch

; ---------- Senden (DB = Hauptbank) ----------
ch_send:
        LDAL CHTX
        and #$00FF
        bne *+3
        rts
        LDAL CHTO_
        and #$00FF
        bne @h
        lda #3                  ; keine Gegenstelle
        STAL CHMSG
        CALL redraw_win
        rts
@h:     lda #4                  ; "Sende ..."
        STAL CHMSG
        CALL redraw_win
        LDAL CHON
        bne @up
        stz NABORT
        JSLF xf_net_start
        bcc @up
        lda #2
        STAL CHMSG
        CALL redraw_win
        rts
@up:    lda NWB                 ; Rechnername nach WB_HOST (Laengenbyte + Zeichen)
        sta PSRC+2
        stz PSRC
        LDAL CHTO_
        and #$00FF
        STAL CHN2
        ldx #0                  ; Laengenbyte + Zeichen
        ldy #WB_HOST
@hc:    LDALX CHTO_
        sep #$20
        sta [PSRC],y
        rep #$20
        txa
        CMPL CHN2
        bcs @he
        inx
        iny
        bra @hc
@he:
        lda NCAPS
        and #CAP_NAME
        bne @o
        JSLF xf_net_resolve
        bcc *+5
        jmp @f
@o:     lda #CHPORT
        sta DPORT
        stz NTLS
        JSLF xf_tcp_open
        bcs @f
        jsr ch_build            ; Nachricht nach WB_REQ
        lda #WB_REQ
        sta WPTR
        JSLF xf_tcp_write
        php
        JSLF xf_tcp_close
        plp
        bcs @f
        lda #0                  ; eigene Zeile in den Verlauf
        STAL CHLB
        ldx #0
@mn:    txa
        sep #$20
        CMPL CHNM_
        rep #$20
        bcs @me
        LDALX CHNM_+1
        jsr ch_lbc
        inx
        bra @mn
@me:    lda #':'
        jsr ch_lbc
        lda #' '
        jsr ch_lbc
        ldx #0
@mt:    txa
        sep #$20
        CMPL CHTX
        rep #$20
        bcs @mx
        LDALX CHTX+1
        jsr ch_lbc
        inx
        bra @mt
@mx:    lda #1
        jsr ch_hadd
        lda #0
        sep #$20
        STAL CHTX
        rep #$20
        STAL CHMSG
        INCL CHSNT
        jsr ch_cfgsave
        CALL redraw_win
        rts
@f:     lda #5                  ; nicht erreichbar
        STAL CHMSG
        CALL redraw_win
        rts
; "GSOS95-CHAT" CR eigene Adresse CR Name CR Text CR nach NWB:WB_REQ, WCNT
ch_build:
        lda NWB
        sta PSRC+2
        stz PSRC
        ldy #WB_REQ
        ldx #0
@m:     LDALX ch_magic
        jsr ch_bput
        inx
        cpx #12
        bcc @m
        ldx #0                  ; a.b.c.d
@ip:    phx
        lda NCUR,x
        and #$00FF
        jsr ch_bnum
        plx
        inx
        cpx #4
        bcs @ipe
        lda #'.'
        jsr ch_bput
        bra @ip
@ipe:   lda #13
        jsr ch_bput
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
@t:     txa
        sep #$20
        CMPL CHTX
        rep #$20
        bcs @te
        LDALX CHTX+1
        jsr ch_bput
        inx
        bra @t
@te:    lda #13
        jsr ch_bput
        tya
        sec
        sbc #WB_REQ
        sta WCNT
        rts
ch_bput:
        sep #$20
        sta [PSRC],y
        rep #$20
        iny
        rts
; Zahl A (0..255) ohne fuehrende Nullen
ch_bnum:
        STAL CHBV
        lda #0
        STAL CHBF
        lda #100
        jsr ch_bdig
        lda #10
        jsr ch_bdig
        LDAL CHBV
        clc
        adc #'0'
        jmp ch_bput
ch_bdig:
        STAL CHBD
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
        jmp ch_bput
@r:     rts

; ================= Fenster (DB = Hauptbank) =================
chw_title:
        lda #ch_ttl
        ldx #ch_ttl_en
        jmp t6_sl
chw_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #CH_W-4
        sta RW
        lda #CH_H-16
        sta RH
        lda #GRAY
        jsr x6_fill
        jsr t6_clr              ; Beschriftungen
        lda #ch_tto
        ldx #ch_tto_en
        jsr t6_sl
        lda #WX+6
        sta SX
        lda #CH_FY+2
        sta SY
        jsr ch_blk
        jsr t6_clr
        lda #ch_tnm
        ldx #ch_tnm_en
        jsr t6_sl
        lda #WX+148
        sta SX
        lda #CH_FY+2
        sta SY
        jsr ch_blk
        lda #WX+30              ; Feld Gegenstelle
        sta RX
        lda #112
        sta RW
        lda #CH_FY
        sta RY
        lda #12
        sta RH
        lda #0
        jsr ch_fld
        lda #WX+184             ; Feld Name
        sta RX
        lda #CH_W-190
        sta RW
        lda #CH_FY
        sta RY
        lda #12
        sta RH
        lda #1
        jsr ch_fld
        jsr ch_stline           ; Zustand
        lda #WX+6               ; Verlauf
        sta RX
        lda #CH_HY
        sta RY
        lda #CH_W-12
        sta RW
        lda #CHHN*10+4
        sta RH
        lda #WHITE
        jsr x6_fill
        jsr ch_sunk
        lda #0
        STAL CHI
@hl:    LDAL CHI
        cmp #CHHN
        bcs @he
        ldx #CHHL
        CALL gmul
        STAL CHT
        tax
        LDALX CHH
        and #$00FF
        beq @hn
        STAL CHN2
        jsr t6_clr
        ldy #0
@hc:    tya
        CMPL CHN2
        bcs @hd
        LDAL CHT
        STAL CHT3
        tya
        clc
        ADCL CHT3
        tax
        LDALX CHH+2
        jsr t6_ch
        iny
        bra @hc
@hd:    LDAL CHT
        tax
        LDALX CHH+1
        and #$00FF
        asl
        tax
        LDALX ch_hcol
        CALL setcolor
        lda #WX+9
        sta SX
        LDAL CHI
        ldx #10
        CALL gmul
        clc
        adc #CH_HY+2
        sta SY
        jsr t6_draw
@hn:    INCL CHI
        jmp @hl
@he:    lda #WX+6               ; Eingabe
        sta RX
        lda #CH_W-74
        sta RW
        lda #CH_IY
        sta RY
        lda #13
        sta RH
        lda #2
        jsr ch_fld
        lda #WX+CH_W-62         ; Knopf Senden
        sta RX
        lda #CH_IY-1
        sta RY
        lda #56
        sta RW
        lda #15
        sta RH
        lda #GRAY
        jsr x6_fill
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        CALL bevel
        jsr t6_clr
        lda #ch_tsend
        ldx #ch_tsend_en
        jsr t6_sl
        lda #WX+CH_W-55
        sta SX
        lda #CH_IY+2
        sta SY
        jmp ch_blk
ch_hcol: .word BLACK, NAVY, 7
ch_blk: lda #BLACK
        CALL setcolor
        jmp t6_draw
ch_sunk:
        lda #DKGRAY
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        rts
; Eingabefeld A (0 Gegenstelle, 1 Name, 2 Nachricht) im Rechteck RX..
ch_fld: STAL CHFI
        lda #WHITE
        jsr x6_fill
        jsr ch_sunk
        lda RX
        clc
        adc #3
        sta SX
        lda RY
        clc
        adc #2
        sta SY
        jsr t6_clr
        LDAL CHFI
        asl
        tax
        LDALX ch_fa
        jsr x6_kb
        lda [LP2]
        and #$00FF
        STAL CHN2
        LDAL CHFI               ; sichtbare Zeichen: Feldbreite / 7
        asl
        tax
        LDALX ch_fvis
        STAL CHT3
        LDAL CHN2
        sec
        SBCL CHT3
        bcs @s
        lda #0
@s:     tay
@l:     tya
        CMPL CHN2
        bcs @e
        iny
        lda [LP2],y
        jsr t6_ch
        bra @l
@e:     LDAL CHFI
        CMPL CHF
        bne @d
        lda #'_'
        jsr t6_ch
@d:     jmp ch_blk
ch_fa:   .addr CHTO_, CHNM_, CHTX, NBADR
ch_fmax: .word CHTM, CHNM, CHXM, 15
ch_fvis: .word 14, 8, 24, 14
; Zustandszeile
ch_stline:
        jsr t6_clr
        LDAL CHMSG
        bne @m
        LDAL CHON
        bne @on
        lda #ch_toff
        ldx #ch_toff_en
        jsr t6_sl
        bra @d
@on:    lda #ch_ton
        ldx #ch_ton_en
        jsr t6_sl
        ldx #0
@ip:    phx
        lda NCUR,x
        and #$00FF
        ldx #1
        jsr t6_num
        plx
        inx
        cpx #4
        bcs @ipd
        phx
        lda #'.'
        jsr t6_ch
        plx
        bra @ip
@ipd:   lda #ch_tport
        ldx #ch_tport_en
        jsr t6_sl
        bra @d
@m:     asl
        tax
        lda LANG
        beq @de
        LDALX ch_mte-2
        bra @t
@de:    LDALX ch_mt-2
@t:     jsr t6_s
@d:     lda #WX+6
        sta SX
        lda #CH_FY+16
        sta SY
        LDAL CHMSG
        cmp #2
        bcc @k
        cmp #4
        beq @k
        lda #7
        bra @c
@k:     lda #BLACK
@c:     CALL setcolor
        jmp t6_draw
ch_mt:  .addr ch_tm1, ch_tm2, ch_tm3, ch_tm4, ch_tm5
ch_mte: .addr ch_tm1_en, ch_tm2_en, ch_tm3_en, ch_tm4_en, ch_tm5_en

; Klick: Felder waehlen, Senden
chw_click:
        CALL lmy
        STAL CHT3
        cmp #CH_FY
        bcc @r
        cmp #CH_FY+12
        bcs @i
        CALL lmx
        cmp #WX+146
        bcc @f0
        lda #1
        bra @f
@f0:    lda #0
@f:     STAL CHF
        CALL redraw_win
@r:     rts
@i:     LDAL CHT3
        cmp #CH_IY-1
        bcc @r
        cmp #CH_IY+14
        bcs @r
        CALL lmx
        cmp #WX+CH_W-62
        bcc @f2
        jmp ch_send
@f2:    lda #2
        bra @f
; Tasten: Pfeil hoch/runter wechselt das Feld, Return sendet (sonst naechstes Feld), Esc schliesst
chw_key:
        lda EVREC+2
        and #$007F
        cmp #$1B
        bne @1
        CALL close_win
        CALL redraw_all
        rts
@1:     cmp #$0A                ; Pfeil runter: naechstes Feld
        bne @1b
        LDAL CHF
        inc a
        cmp #3
        bcc @f
        lda #0
@f:     STAL CHF
        bra @dr
@1b:    cmp #$0B                ; Pfeil hoch: voriges Feld
        bne @2
        LDAL CHF
        dec a
        bpl @f
        lda #2
        bra @f
@2:     cmp #$0D
        bne @3
        LDAL CHF
        cmp #2
        bne *+5
        jmp ch_send
        inc a
        bra @f
@3:     pha
        LDAL CHF
        asl
        tax
        LDALX ch_fmax
        STAL CHT3
        LDALX ch_fa
        jsr x6_kb
        pla
        cmp #$08
        beq @bs
        cmp #$7F
        beq @bs
        cmp #' '
        bcc @r
        pha
        lda [LP2]
        and #$00FF
        CMPL CHT3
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

; ---------- Einstellungen: Gegenstelle und Name (48 Bytes ab CHTO_) ----------
ch_cfgload:
        LDAL CHCFL
        bne @r
        lda #1
        STAL CHCFL
        lda #4                  ; Standardname "IIgs"
        STAL CHNM_
        lda #$4949
        STAL CHNM_+1
        lda #$7367
        STAL CHNM_+3
        lda #ch_cfgp
        STAL X6FP
        lda #CHTO_
        STAL X6FB
        lda #48
        STAL X6FL
        jsr x6_fload
        bcs @d
        LDAL X6FL
        cmp #48
        beq @r
@d:     lda #0                  ; unbrauchbar: Standard
        STAL CHTO_
        lda #4
        STAL CHNM_
        lda #$4949
        STAL CHNM_+1
        lda #$7367
        STAL CHNM_+3
@r:     rts
ch_cfgsave:
        lda #ch_cfgp
        STAL X6FP
        lda #CHTO_
        STAL X6FB
        lda #48
        STAL X6FL
        jmp x6_fsave
ch_cfgp: .word 20
        .byte "*:SYSTEM:GSOS95.CHAT"

; ---------- Variablen ----------
CHTO_:  .res 32                 ; Gegenstelle (Laenge + Zeichen)  } zusammen
CHNM_:  .res 16                 ; eigener Name                     } gespeichert
CHTX:   .res CHXM+2             ; Nachricht in Arbeit
CHFROM: .res CHTM+2
CHLB:   .res CHXM+CHNM+8        ; Zeile fuer den Verlauf (Laenge 16 Bit)
CHH:    .res CHHN*CHHL
CHRQ:   .res CHRQM+2
CHSRB:  .res 24
CHRRB:  .res 12
CHON:   .res 2                  ; empfangsbereit
CHMR:   .res 2                  ; ueber Marinetti
CHMSG:  .res 2                  ; 0 -, 1 nur senden, 2 kein Netz, 3 keine Gegenstelle, 4 sende, 5 nicht erreichbar
CHLX:   .res 2
CHST:   .res 2
CHSR:   .res 2
CHRL:   .res 2
CHTO:   .res 2
CHV:    .res 2
CHT:    .res 2
CHT2:   .res 2
CHT3:   .res 2
CHN:    .res 2
CHN2:   .res 2
CHO:    .res 2
CHRR:   .res 2
CHLI:   .res 2
CHCI:   .res 2
CHGOT:  .res 2
CHCNT:  .res 2                  ; empfangen
CHSNT:  .res 2                  ; gesendet
CHK:    .res 2
CHI:    .res 2
CHF:    .res 2                  ; Feld mit der Eingabe (0, 1, 2)
CHFI:   .res 2
CHCFL:  .res 2
CHBV:   .res 2
CHBD:   .res 2
CHBC:   .res 2
CHBF:   .res 2
