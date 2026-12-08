; ================================================================
; GS/OS95 2.1.90: Schach - Netzteil (Bank X6), wie Schiffe versenken:
;   "GSOS95-ZUG" CR Name CR Befehl CR   an Port 6502
; Befehle: N neues Spiel (Einladender spielt Weiss), Zvvnn[p] Zug
; (z. B. Ze2e4, Ze7e8q), A aufgegeben. Gegner = Gegenstelle des Chats
; (CHTO_) bzw. Absender der letzten Nachricht. Die Brettlogik liegt in
; X8 (sc.inc); hier nur Senden/Empfangen.
; ================================================================
SC6Q:   .res 2                  ; Nachricht wartet
SC6IP:  .res 4                  ; Gegner
SC6OUT: .res 8                  ; Befehl zu senden
SC6OL:  .res 2
SC6IN:  .res 10                 ; empfangener Befehl (Laenge + Zeichen)
SC6GOT: .res 2
SC6ERR: .res 2                  ; 1: Gegner nicht erreichbar

; Gegner aus der Chat-Gegenstelle bestimmen, Empfang einschalten. C=1: keiner
xf_sc6_new:
        jsr ch_cfgload
        LDAL CHON
        bne @on
        jsr ch_start
@on:    LDAL CHTO_
        and #$00FF
        bne @a
        sec
        rtl
@a:     lda #CHTO_
        jsr nb_pips
        bcc @ok
        rtl
@ok:    LDAL NBNEW
        STAL SC6IP
        LDAL NBNEW+2
        STAL SC6IP+2
        clc
        rtl
; Empfang einschalten (Schachfenster offen), ohne Gegner zu suchen
xf_sc6_on:
        LDAL CHON
        bne @r
        jsr ch_cfgload
        jsr ch_start
@r:     rtl
; Befehl SC6OUT (SC6OL Zeichen) vormerken; gesendet wird im Bildtakt
xf_sc6_send:
        lda #1
        STAL SC6Q
        lda #0
        STAL SC6ERR
        rtl
; aus xf_ch_poll (DB = Hauptbank)
sc6_tick:
        LDAL SC6Q
        beq @nq
        jsr sc6_flush
@nq:    LDAL SC6GOT
        beq @r
        lda #0
        STAL SC6GOT
        JSLF xf_sc_net          ; Brett (X8)
@r:     rts
sc6_flush:
        lda #0
        STAL SC6Q
        LDAL SC6IP
        sta DIP
        LDAL SC6IP+2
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
@m:     LDALX sc6_mag
        jsr ch_bput
        inx
        cpx #11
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
        CMPL SC6OL
        bcs @ce
        LDALX SC6OUT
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
@f:     lda #1
        STAL SC6ERR
        lda #1                  ; Brett meldet "nicht erreichbar"
        STAL SC6GOT
@r:     rts
sc6_mag: .byte "GSOS95-ZUG",13

; Nachricht bekommen (aus ch_got, DB = X6): Name, Befehl, Absender merken
ch_gsc: ldx #11
        lda #CHNB
        ldy #CHNM
        jsr ch_cpf
        lda #SC6IN
        ldy #8
        jsr ch_cpf
        lda #1
        sta CHFL
        jsr nb_seen
        lda CHRIP               ; Antworten gehen an den Absender
        sta SC6IP
        lda CHRIP+2
        sta SC6IP+2
        stz SC6ERR
        lda #1
        sta SC6GOT
        rts
