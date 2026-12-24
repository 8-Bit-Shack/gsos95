; ================================================================
; GS/OS95 2.1.98: GS Messenger (Bank X10) - Sofortnachrichten im Stil
; eines Messengers um 2002, ueber IRC: irc.libera.chat, Kanal #gsos95.
; Fensterart 65 Kontaktliste, 66 Gespraech (bis 4, R_MODE = Platz).
; Eigene Verbindung: Socket 2 (Uthernet II), MRIP2 (Marinetti), Socket 2
; (CoGS); dafuer werden NWB/NSOCK und die Zeiger der Netzschicht kurz
; auf eine eigene Pufferbank (MSQB) umgestellt (ms_in / ms_out).
; Kontakte = alle im Kanal; Status ueber AWAY (away-notify, WHO),
; GS-Messenger-Teilnehmer am Realnamen; CTCP NUDGE/TYPING unter ihnen.
; ================================================================
MSKIND = 65
MCKIND = 66
MS_W   = 150
MS_H   = 170
MC_W   = 232
MC_H   = 164
MS_MAXC = 40                    ; Kontakte
MS_NL  = 18                     ; Namen: Laenge + 17
MC_N   = 4                      ; Gespraeche
MC_HL  = 8                      ; sichtbare Verlaufszeilen
MC_HN  = 100                    ; gespeicherte Verlaufszeilen je Gespraech (2.2.1)
MC_LL  = 40                     ; je Zeile: Art + Laenge + 38
MC_IL  = 82                     ; Eingabe: Laenge + 80
MS_RH  = 10                     ; Zeilenhoehe der Liste
MS_LY  = WY+52                  ; Liste oben
MS_LN  = 9                      ; sichtbare Zeilen
; Flags je Kontakt (MSCF)
MSF_ON = 1
MSF_GS = 8                      ; benutzt GS Messenger
; Status (Bits 1-2): 0 online, 1 beschaeftigt, 2 abwesend

; ---------- Start: Fenster oeffnen ----------
xf_msn_open:
        LDAL MSNK               ; Name noch leer: aus der Uhr
        and #$00FF
        bne @o
        jsr ms_defnick
@o:     lda #MSKIND
        ldx #MS_W
        ldy #MS_H
        jsr yA_open
        rtl

; Standardname "IIgs" + 3 Ziffern
ms_defnick:
        lda #4
        STAL MSNK
        lda #$4949              ; "II"
        STAL MSNK+1
        lda #$7367              ; "gs"
        STAL MSNK+3
        lda FRAMES
        STAL MSQT
        ldx #0
@d:     LDAL MSQT
        and #7
        clc
        adc #'0'
        sep #$20
        STALX MSNK+5
        rep #$20
        LDAL MSQT
        lsr
        lsr
        lsr
        STAL MSQT
        inx
        cpx #3
        bcc @d
        lda #7
        sep #$20
        STAL MSNK
        rep #$20
        rts

; ================= Netz =================
; Netzschicht auf die eigene Bank und Socket 2 umstellen / zurueck
ms_in:  lda NWB
        STAL MSSV
        lda NSOCK
        STAL MSSV+2
        lda WPTR
        STAL MSSV+4
        lda WCNT
        STAL MSSV+6
        lda NLIM
        STAL MSSV+8
        lda DIP
        STAL MSSV+10
        lda DIP+2
        STAL MSSV+12
        lda DPORT
        STAL MSSV+14
        lda NTLS
        STAL MSSV+16
        lda PSRC
        STAL MSSV+18
        lda PSRC+2
        STAL MSSV+20
        lda PDST
        STAL MSSV+22
        lda PDST+2
        STAL MSSV+24
        LDAL MSQB
        sta NWB
        LDAL MSSOCK             ; 2 (eigener Socket) oder 0 (Rueckfall, 2.2.0)
        sta NSOCK
        LDAL MSDIP
        sta DIP
        LDAL MSDIP+2
        sta DIP+2
        rts
ms_out: LDAL MSSV
        sta NWB
        LDAL MSSV+2
        sta NSOCK
        LDAL MSSV+4
        sta WPTR
        LDAL MSSV+6
        sta WCNT
        LDAL MSSV+8
        sta NLIM
        LDAL MSSV+10
        sta DIP
        LDAL MSSV+12
        sta DIP+2
        LDAL MSSV+14
        sta DPORT
        LDAL MSSV+16
        sta NTLS
        LDAL MSSV+18
        sta PSRC
        LDAL MSSV+20
        sta PSRC+2
        LDAL MSSV+22
        sta PDST
        LDAL MSSV+24
        sta PDST+2
        rts

; Anmelden: Karte starten, eigene Bank, Verbindung, NICK/USER
ms_login:
        LDAL MSON
        beq *+3
        rts
        lda #1
        STAL MSON
        lda #0
        STAL MSERR
        STAL MSNC
        STAL MSLL
        STAL MSTOP
        lda #1
        STAL MSSEL
        lda #2                  ; 2.2.0: erst Socket 2 versuchen
        STAL MSSOCK
        lda #1                  ; 2.1.98: Schritte anzeigen
        jsr ms_step
        stz NABORT
        stz NERR
        JSLF xf_net_start       ; Karte (legt auch NWB an)
        bcc *+5
        jmp @f1
        lda NCARD               ; FujiNet / WLAN-Modem: nur eine Verbindung
        cmp #NC_FUJI
        bne *+5
        jmp @f2
        cmp #NC_MODEM
        bne *+5
        jmp @f2
        LDAL MSQB                ; eigene Pufferbank
        bne @hb
        pha
        pha
        pea $0001
        pea $0000
        lda USERID
        pha
        pea $C018
        pea $0000
        pea $0000
        TOOL $0902
        pla
        STAL MSH
        pla
        STAL MSH+2
        bcc *+5
        jmp @f3
        LDAL MSH
        sta PSRC
        LDAL MSH+2
        sta PSRC+2
        ldy #2
        lda [PSRC],y
        and #$00FF
        STAL MSQB
@hb:    lda #2
        jsr ms_step
        jsr ms_in
        jsr ms_ptr              ; Rechnername nach WB_HOST
        ldy #WB_HOST
        ldx #0
@hc:    LDALX ms_host
        sep #$20
        sta [PSRC],y
        rep #$20
        iny
        inx
        cpx #ms_host_e-ms_host
        bcc @hc
        lda NCAPS
        and #CAP_NAME
        bne @o
        JSLF xf_net_resolve
        bcc *+5
        jmp @fo
        lda DIP
        STAL MSDIP
        lda DIP+2
        STAL MSDIP+2
@o:     jsr ms_out
        lda #3
        jsr ms_step
        jsr ms_in
        lda #6667
        sta DPORT
        stz NTLS
        JSLF xf_tcp_open
        bcc @up
        lda NCARD               ; 2.1.100: Uthernet II, Socket 2 geht nicht (GSSquared):
        cmp #NC_W5100           ; noch einmal ueber Socket 0 (dann teilt sich der
        beq *+5                 ; Messenger die Verbindung mit dem Browser)
        jmp @fo
        LDAL MSSOCK
        bne *+5
        jmp @fo
        jsr ms_out
        lda #0
        STAL MSSOCK
        jsr ms_in
        lda #6667
        sta DPORT
        stz NTLS
        stz NERR
        JSLF xf_tcp_open
        bcc @up
        jmp @fo
@up:
        jsr ms_out
        lda #2                  ; angemeldet (Registrierung laeuft)
        STAL MSON
        lda #0
        STAL MSREG
        ldx #ms_s_cap           ; away-notify erbitten, dann NICK/USER
        jsr ms_sendk
        jsr ms_snick
        ldx #ms_s_user
        jsr ms_sendk
        CALL redraw_win
        rts
@fo:    jsr ms_out
        lda #4
        bra @fe
@f1:    lda #1                  ; keine Karte
        bra @fe
@f2:    lda #2                  ; Karte kann nur eine Verbindung
        bra @fe
@f3:    lda #3                  ; kein Speicher
@fe:    STAL MSERR
        lda NERR
        STAL MSNERR
        lda #0
        STAL MSON
        CALL redraw_win
        rts
; Schritt A anzeigen (1 Netz, 2 Name, 3 Verbinden)
ms_step:
        STAL MSSTP
        lda #MSKIND
        jsr yA_find
        bcc @r
        CALL redraw_all
@r:     rts
ms_host: .byte 15,"irc.libera.chat"
ms_host_e:

; Abmelden
ms_logout:
        LDAL MSON
        bne *+3
        rts
        ldx #ms_s_quit
        jsr ms_sendk
        jsr ms_in
        JSLF xf_tcp_close
        jsr ms_out
        lda #0
        STAL MSON
        STAL MSNC
        jsr ms_redrawall
        rts

; PSRC = eigene Bank
ms_ptr: LDAL MSQB
        sta PSRC+2
        stz PSRC
        rts

; ---------- Senden ----------
; Text X (diese Bank, Laengenbyte + Zeichen) an MSO anhaengen
ms_ok:  phx
        jsr ms_kb
        lda [LP2]
        and #$00FF
        STAL MSQT
        ldy #1
@l:     tya
        dec a
        CMPL MSQT
        bcs @e
        lda [LP2],y
        jsr ms_oc
        iny
        bra @l
@e:     plx
        rts
ms_kb:  txa
        sta LP2
        phk
        phk
        pla
        and #$00FF
        sta LP2+2
        rts
; Zeichen A an MSO (Umlaute der Schrift $80..$86 als UTF-8)
ms_oc:  and #$00FF
        cmp #$80
        bcc @a
        cmp #$87
        bcs @a
        sec
        sbc #$80
        tax
        lda #$C3
        jsr @a
        LDALX msq_utf
        and #$00FF
@a:     pha
        LDAL MSOL
        cmp #500
        bcs @x
        tax
        pla
        sep #$20
        STALX MSO
        rep #$20
        INCL MSOL
        rts
@x:     pla
        rts
msq_utf: .byte $A4,$B6,$BC,$84,$96,$9C,$9F
; Name A (Index) an MSO
ms_onm: jsr ms_nmx
        LDALX MSCN
        and #$00FF
        STAL MSQT
        txa
        STAL MSTX_
        tax
        ldy #0
@l:     tya
        CMPL MSQT
        bcs @r
        phy
        tya
        clc
        ADCL MSTX_
        tax
        LDALX MSCN+1
        jsr ms_oc
        ply
        iny
        bra @l
@r:     rts
; X = Index A * MS_NL
ms_nmx: ldx #MS_NL
        CALL gmul
        tax
        rts
; eigener Name an MSO
ms_omy: LDAL MSNK
        and #$00FF
        STAL MSQT
        ldx #0
@l:     txa
        CMPL MSQT
        bcs @r
        phx
        LDALX MSNK+1
        jsr ms_oc
        plx
        inx
        bra @l
@r:     rts
; feste Zeile X (Laengenbyte + Text mit CR LF) senden
ms_sendk:
        lda #0
        STAL MSOL
        jsr ms_ok
; MSO (MSOL Bytes) senden
ms_send:
        LDAL MSON
        cmp #2
        bcs *+3
        rts
        jsr ms_in
        jsr ms_ptr
        LDAL MSOL
        STAL MSQT
        ldx #0
        ldy #WB_REQ
@c:     txa
        CMPL MSQT
        bcs @w
        LDALX MSO
        sep #$20
        sta [PSRC],y
        rep #$20
        inx
        iny
        bra @c
@w:     lda #WB_REQ
        sta WPTR
        LDAL MSOL
        sta WCNT
        JSLF xf_tcp_write
        jsr ms_out
        rts
; NICK
ms_snick:
        lda #0
        STAL MSOL
        ldx #ms_s_nick
        jsr ms_ok
        jsr ms_omy
        jsr ms_crlf
        jmp ms_send
ms_crlf:
        lda #13
        jsr ms_oc
        lda #10
        jmp ms_oc
ms_s_cap: .byte 22,"CAP REQ :away-notify",13,10
           .byte 0,0,0
ms_s_nick: .byte 5,"NICK "
ms_s_user: .byte 31,"USER gsos95 0 * :GS Messenger",13,10
ms_s_quit: .byte 25,"QUIT :GS Messenger Ende",13,10
ms_s_join: .byte 14,"JOIN #gsos95",13,10
ms_s_who: .byte 13,"WHO #gsos95",13,10
ms_s_cend: .byte 9,"CAP END",13,10
ms_s_pong: .byte 5,"PONG "
ms_s_priv: .byte 8,"PRIVMSG "
ms_s_away0: .byte 6,"AWAY",13,10
ms_s_away1: .byte 20,"AWAY :Beschaeftigt",13,10
ms_s_away2: .byte 16,"AWAY :Abwesend",13,10
ms_s_nudge: .byte 9," :",1,"NUDGE",1
ms_s_typ: .byte 10," :",1,"TYPING",1

; 2.1.98: Eingabemarke blinkt (halbe Sekunde an, halbe aus)
ms_blink:
        LDAL MSBLK
        bne @r
        lda #'|'
        jmp uA_ch
@r:     rts
; Eingabefeld des obersten Fensters (Art in MSQT) neu aufbauen
ms_bfld:
        lda PB
        pha
        lda NWIN
        dec a
        CALL recaddr
        sta PB
        LDAL MSQT
        cmp #MCKIND
        beq @c
        ldy #R_X
        lda (PB),y
        clc
        adc #8
        sta KL
        clc
        adc #MS_W-18
        sta KR
        ldy #R_Y
        lda (PB),y
        clc
        adc #63
        bra @y
@c:     ldy #R_X
        lda (PB),y
        clc
        adc #4
        sta KL
        clc
        adc #MC_W-8
        sta KR
        ldy #R_Y
        lda (PB),y
        clc
        adc #MC_HY-WY+MC_HL*MC_LH+18
@y:     sta KT
        clc
        adc #14
        sta KB
        pla
        sta PB
        lda #1
        sta RRCH                ; 2.2.3: Zeiger nur verstecken, wenn er ueber dem Feld steht
        CALL redraw_rect
        stz RRCH
        rts
; ---------- je Durchlauf der Hauptschleife ----------
xf_msn_frame:
        jsr gf_tick             ; 2.2.2: Datei senden
        jsr ms_toast            ; Hinweis ausblenden?
        lda FRAMES              ; Marke blinken lassen: oberstes Fenster mit Eingabe
        and #$0020
        CMPL MSBLK
        beq @nb
        STAL MSBLK
        lda NWIN
        beq @nb
        lda PB
        pha
        lda NWIN
        dec a
        CALL recaddr
        sta PB
        lda (PB)
        STAL MSQT
        pla
        sta PB
        LDAL MSQT
        cmp #MCKIND
        beq @bw
        cmp #MSKIND
        bne @nb
        LDAL MSON
        bne @nb
@bw:    lda MENU
        bne @nb
        jsr ms_bfld             ; nur das Eingabefeld neu zeichnen
@nb:
        LDAL MSON
        cmp #2
        bcs *+3
        rtl
        LDAL MSPF               ; hoechstens jedes zweite Bild abfragen
        cmp FRAMES
        bne *+3
        rtl
        lda FRAMES
        STAL MSPF
        jsr ms_in
        lda #$1000
        sta WPTR
        lda #$1800
        sta NLIM
        JSLF xf_tcp_poll
        php
        lda WPTR
        STAL MSRE
        jsr ms_out
        plp
        bcc @ok
        lda #5                  ; Verbindung weg
        STAL MSERR
        lda #0
        STAL MSON
        STAL MSNC
        jsr ms_redrawall
        rtl
@ok:    LDAL MSRE               ; Bytes in Zeilen zerlegen
        cmp #$1000
        bne *+3
        rtl
        lda PSRC
        STAL MSP0
        lda PSRC+2
        STAL MSP0+2
        lda #$1000
        STAL MSRP
@b:     LDAL MSRP
        CMPL MSRE
        bcc *+5
        jmp ms_after
        jsr ms_ptr
        LDAL MSRP
        tay
        lda [PSRC],y
        and #$00FF
        pha
        INCL MSRP
        pla
        cmp #13
        beq @b
        cmp #10
        beq @ln
        tax
        LDAL MSLL
        cmp #500
        bcs @b
        phx
        tax
        pla
        sep #$20
        STALX MSL
        rep #$20
        INCL MSLL
        bra @b
@ln:    jsr ms_line
        lda #0
        STAL MSLL
        bra @b
ms_after:
        LDAL MSP0
        sta PSRC
        LDAL MSP0+2
        sta PSRC+2
        LDAL MSDIRTY            ; etwas geaendert: Fenster neu
        beq @r
        lda #0
        STAL MSDIRTY
        jsr ms_redrawall
@r:     rtl

; alle Messenger-Fenster neu zeichnen (wenn sichtbar)
ms_redrawall:
        lda #MSKIND
        jsr yA_find
        bcs @y
        lda #MCKIND
        jsr yA_find
        bcs @y
        rts
@y:     CALL redraw_all
        rts

; ================= IRC-Zeile MSL (MSLL) =================
; Teile: Absender (MSPS/MSPL, nur Name bis '!'), Befehl, Parameter
ms_line:
        lda #0
        STAL MSQP
        STAL MSPL
        jsr ms_lb
        cmp #':'
        bne @nc
        INCL MSQP                ; Absender
        LDAL MSQP
        STAL MSPS
@pf:    jsr ms_lb
        cmp #'!'
        beq @pe
        cmp #' '
        beq @pe
        cmp #0
        beq @pe
        INCL MSQP
        INCL MSPL
        bra @pf
@pe:    jsr ms_skipw            ; Rest des Absenders
        jsr ms_sp
@nc:    jsr ms_tok              ; Befehl -> MSCS/MSCL
        LDAL MSTS
        STAL MSCS
        LDAL MSTL
        STAL MSCL
        ldx #ms_k_ping
        jsr ms_isc
        bcc *+5
        jmp ms_ping
        ldx #ms_k_001
        jsr ms_isc
        bcc *+5
        jmp ms_001
        ldx #ms_k_433
        jsr ms_isc
        bcc *+5
        jmp ms_433
        ldx #ms_k_353
        jsr ms_isc
        bcc *+5
        jmp ms_353
        ldx #ms_k_352
        jsr ms_isc
        bcc *+5
        jmp ms_352
        ldx #ms_k_join
        jsr ms_isc
        bcc *+5
        jmp ms_join
        ldx #ms_k_part
        jsr ms_isc
        bcc *+5
        jmp ms_part
        ldx #ms_k_quit
        jsr ms_isc
        bcc *+5
        jmp ms_part
        ldx #ms_k_kick
        jsr ms_isc
        bcc *+5
        jmp ms_kick
        ldx #ms_k_nick
        jsr ms_isc
        bcc *+5
        jmp ms_nickc
        ldx #ms_k_priv
        jsr ms_isc
        bcc *+5
        jmp ms_priv
        ldx #ms_k_away
        jsr ms_isc
        bcc *+5
        jmp ms_away
        ldx #ms_k_cap
        jsr ms_isc
        bcc *+5
        jmp ms_cap
        rts
ms_k_ping: .byte 4,"PING"
ms_k_001: .byte 3,"001"
ms_k_433: .byte 3,"433"
ms_k_353: .byte 3,"353"
ms_k_352: .byte 3,"352"
ms_k_join: .byte 4,"JOIN"
ms_k_part: .byte 4,"PART"
ms_k_quit: .byte 4,"QUIT"
ms_k_kick: .byte 4,"KICK"
ms_k_nick: .byte 4,"NICK"
ms_k_priv: .byte 7,"PRIVMSG"
ms_k_away: .byte 4,"AWAY"
ms_k_cap: .byte 3,"CAP"

; Byte an MSQP (0 am Ende)
ms_lb:  LDAL MSQP
        CMPL MSLL
        bcs @z
        tax
        LDALX MSL
        and #$00FF
        rts
@z:     lda #0
        rts
; bis zum Leerzeichen / Ende
ms_skipw:
@l:     jsr ms_lb
        cmp #' '
        beq @r
        cmp #0
        beq @r
        INCL MSQP
        bra @l
@r:     rts
; Leerzeichen ueberspringen
ms_sp:
@l:     jsr ms_lb
        cmp #' '
        bne @r
        INCL MSQP
        bra @l
@r:     rts
; naechstes Wort (oder ":Rest") -> MSTS/MSTL
ms_tok: jsr ms_sp
        jsr ms_lb
        cmp #':'
        bne @w
        INCL MSQP                ; Rest der Zeile
        LDAL MSQP
        STAL MSTS
        LDAL MSLL
        sec
        SBCL MSQP
        STAL MSTL
        LDAL MSLL
        STAL MSQP
        rts
@w:     LDAL MSQP
        STAL MSTS
        jsr ms_skipw
        LDAL MSQP
        sec
        SBCL MSTS
        STAL MSTL
        rts
; Befehl MSCS/MSCL gleich Text X? C=1
ms_isc: jsr ms_kb
        lda [LP2]
        and #$00FF
        CMPL MSCL
        bne @n
        STAL MSQT
        ldy #0
@l:     tya
        CMPL MSQT
        bcs @y
        clc
        ADCL MSCS
        tax
        LDALX MSL
        and #$00DF
        STAL MST2
        iny
        lda [LP2],y
        and #$00DF
        CMPL MST2
        bne @n
        bra @l
@y:     sec
        rts
@n:     clc
        rts

; PING :x -> PONG :x
ms_ping:
        lda #0
        STAL MSOL
        ldx #ms_s_pong
        jsr ms_ok
        jsr ms_sp
        LDAL MSQP
@l:     CMPL MSLL
        bcs @e
        tax
        LDALX MSL
        jsr ms_oc
        INCL MSQP
        LDAL MSQP
        bra @l
@e:     jsr ms_crlf
        jmp ms_send
; CAP ... -> CAP END
ms_cap: ldx #ms_s_cend
        jmp ms_sendk
; angemeldet: Kanal betreten, Status nachfragen
ms_001: lda #1
        STAL MSREG
        ldx #ms_s_join
        jsr ms_sendk
        ldx #ms_s_who
        jsr ms_sendk
        jsr ms_saway
        lda #1
        STAL MSDIRTY
        rts
; Name belegt: "_" anhaengen
ms_433: LDAL MSNK
        and #$00FF
        cmp #16
        bcs @r
        inc a
        sep #$20
        STAL MSNK
        rep #$20
        tax
        lda #'_'
        sep #$20
        STALX MSNK
        rep #$20
        jsr ms_snick
        lda #1
        STAL MSDIRTY
@r:     rts
; 353 ich = #kanal :name name ...
ms_353: jsr ms_tok              ; ich
        jsr ms_tok              ; = / @ / *
        jsr ms_tok              ; Kanal
        jsr ms_tok              ; Namen
        LDAL MSTS
        STAL MSQP
        clc
        ADCL MSTL
        STAL MSLL
@n:     jsr ms_sp
        jsr ms_lb
        bne *+3
        rts
        cmp #'@'                ; Rang weglassen
        beq @k
        cmp #'+'
        beq @k
        cmp #'%'
        beq @k
        cmp #'~'
        beq @k
        cmp #'&'
        bne @w
@k:     INCL MSQP
        bra @n
@w:     LDAL MSQP
        STAL MSPS
        jsr ms_skipw
        LDAL MSQP
        sec
        SBCL MSPS
        STAL MSPL
        jsr ms_add
        bra @n
; 352 ich #kanal user host server nick H|G[*@+] :hops realname
ms_352: jsr ms_tok
        jsr ms_tok
        jsr ms_tok
        jsr ms_tok
        jsr ms_tok
        jsr ms_tok              ; nick
        LDAL MSTS
        STAL MSPS
        LDAL MSTL
        STAL MSPL
        jsr ms_tok              ; H/G
        LDAL MSTS
        tax
        LDALX MSL
        and #$00FF
        STAL MST3
        jsr ms_tok              ; ":0 realname"
        jsr ms_add              ; X = Index*2
        bcs @r
        LDALX MSCF
        and #$FFF9
        STALX MSCF
        LDAL MST3
        cmp #'G'                ; weg
        bne @g
        LDALX MSCF
        ora #4                  ; abwesend
        STALX MSCF
@g:     LDAL MSTL               ; Realname enthaelt "GS Messenger"?
        cmp #14
        bcc @r
        LDAL MSTS
        clc
        ADCL MSTL
        sec
        sbc #12
        phx
        tax
        LDALX MSL
        plx
        cmp #$5347              ; "GS"
        bne @r
        LDALX MSCF
        ora #MSF_GS
        STALX MSCF
@r:     lda #1
        STAL MSDIRTY
        rts
; JOIN: wer kommt
ms_join:
        jsr ms_isme
        bcc *+3
        rts
        jsr ms_find             ; schon online? dann kein Hinweis
        bcs @nw
        LDALX MSCF
        and #MSF_ON
        bne @r
        bra @on
@nw:    jsr ms_add
        bcs @r
@on:    LDALX MSCF
        ora #MSF_ON
        and #$FFF9
        STALX MSCF
        txa                     ; Hinweis "... ist jetzt online"
        lsr
        jsr ms_tshow
        ldx #ms_s_who           ; Realname/Status nachfragen
        jsr ms_sendk
@r:     lda #1
        STAL MSDIRTY
        rts
; PART / QUIT: wer geht
ms_part:
        jsr ms_find
        bcs @r
        LDALX MSCF
        and #$FFFE
        STALX MSCF
@r:     lda #1
        STAL MSDIRTY
        rts
; KICK #kanal opfer
ms_kick:
        jsr ms_tok
        jsr ms_tok
        LDAL MSTS
        STAL MSPS
        LDAL MSTL
        STAL MSPL
        jmp ms_part
; NICK :neu
ms_nickc:
        jsr ms_isme
        bcs @me
        jsr ms_find
        bcs @r
        txa
        lsr
        STAL MST3
        jsr ms_tok
        LDAL MST3
        jsr ms_setnm
@r:     lda #1
        STAL MSDIRTY
        rts
@me:    jsr ms_tok              ; eigener neuer Name
        LDAL MSTL
        cmp #17
        bcc *+5
        lda #16
        STAL MSQT
        sep #$20
        STAL MSNK
        rep #$20
        ldx #0
@c:     txa
        CMPL MSQT
        bcs @r
        clc
        ADCL MSTS
        phx
        tax
        LDALX MSL
        plx
        sep #$20
        STALX MSNK+1
        rep #$20
        inx
        bra @c
; AWAY [:text] (away-notify)
ms_away:
        jsr ms_find
        bcs @r
        LDALX MSCF
        and #$FFF9
        STALX MSCF
        jsr ms_tok
        LDAL MSTL
        beq @r
        LDAL MSTS               ; "Besch..." = beschaeftigt, sonst abwesend
        phx
        tax
        LDALX MSL
        plx
        and #$00DF
        cmp #'B'
        bne @a
        LDALX MSCF
        ora #2
        STALX MSCF
        bra @r
@a:     LDALX MSCF
        ora #4
        STALX MSCF
@r:     lda #1
        STAL MSDIRTY
        rts
; PRIVMSG ziel :text
ms_priv:
        jsr ms_tok              ; Ziel
        LDAL MSTS
        tax
        LDALX MSL
        and #$00FF
        cmp #'#'                ; Kanal: im Messenger nicht gezeigt
        bne *+3
        rts
        jsr ms_tok              ; Text
        jsr ms_add              ; Absender (X = Index*2)
        bcc *+3
        rts
        LDALX MSCF
        ora #MSF_ON
        STALX MSCF
        txa
        lsr
        STAL MSCI
        LDAL MSTS               ; CTCP?
        tax
        LDALX MSL
        and #$00FF
        cmp #1
        beq ms_ctcp
        LDAL MSCI               ; Gespraech suchen/oeffnen
        jsr ms_conv
        bcc *+3
        rts
        STAL MSCV
        LDAL MSCI               ; "Name sagt:"
        jsr ms_hsays
        jsr ms_htext            ; Text MSTS/MSTL
        LDAL MSCV               ; tippt nicht mehr, Uhrzeit merken
        asl
        tax
        lda #0
        STALX MCTY
        lda HOUR
        xba
        ora MINUTE
        STALX MCTM
        lda #0                  ; Ding
        JSLF xf_snd_fx
        LDAL MSCV
        jsr ms_cwin             ; Fenster oeffnen / nach vorn
        rts
; CTCP: NUDGE, TYPING, VERSION
ms_ctcp:
        INCL MSTS
        LDAL MSTS
        tax
        LDALX MSL
        and #$00DF
        cmp #'N'
        beq @nu
        cmp #'T'
        beq @ty
        cmp #'G'                ; 2.2.2: GSFILE
        bne *+5
        jmp gf_ctcp
        rts
@ty:    LDAL MSCI
        jsr ms_cfind
        bcs @r
        asl
        tax
        lda FRAMES
        clc
        adc #300
        STALX MCTY
        lda #1
        STAL MSDIRTY
@r:     rts
@nu:    LDAL MSCI
        jsr ms_conv
        bcs @r
        STAL MSCV
        lda #2                  ; Zeile "Name hat Sie angestupst."
        STAL MSHK
        LDAL MSCI
        jsr ms_hname
        LDAL MSCV
        jsr ms_cwin
        lda #1                  ; Bumm
        JSLF xf_snd_fx
        jmp ms_shake

; Absender MSPS/MSPL ist man selbst? C=1
ms_isme:
        LDAL MSNK
        and #$00FF
        CMPL MSPL
        bne @n
        STAL MSQT
        ldx #0
@l:     txa
        CMPL MSQT
        bcs @y
        clc
        ADCL MSPS
        phx
        tax
        LDALX MSL
        plx
        and #$00DF
        STAL MST2
        LDALX MSNK+1
        and #$00DF
        CMPL MST2
        bne @n
        inx
        bra @l
@y:     sec
        rts
@n:     clc
        rts
; Kontakt MSPS/MSPL suchen: C=0 gefunden, X = Index*2
ms_find:
        lda #0
        STAL MSFI
@l:     LDAL MSFI
        CMPL MSNC
        bcs @n
        jsr ms_nmx
        LDALX MSCN
        and #$00FF
        CMPL MSPL
        bne @nx
        txa
        STAL MSTX_
        tax
        ldy #0
@c:     tya
        CMPL MSPL
        bcs @y
        clc
        ADCL MSPS
        tax
        LDALX MSL
        and #$00DF
        STAL MST2
        tya
        clc
        ADCL MSTX_
        tax
        LDALX MSCN+1
        and #$00DF
        CMPL MST2
        bne @nx
        iny
        bra @c
@nx:    INCL MSFI
        bra @l
@y:     LDAL MSFI
        asl
        tax
        clc
        rts
@n:     sec
        rts
; Kontakt MSPS/MSPL aufnehmen (falls neu; nicht man selbst), online.
; C=0, X = Index*2. C=1 man selbst oder voll
ms_add: LDAL MSPL
        bne *+4
        sec
        rts
        jsr ms_isme
        bcc *+3
        rts
        jsr ms_find
        bcs @new
        rts
@new:   LDAL MSNC
        cmp #MS_MAXC
        bcc *+3
        rts
        STAL MST3
        INCL MSNC
        LDAL MST3
        asl
        tax
        lda #MSF_ON
        STALX MSCF
        LDAL MST3
        jsr ms_setnm0
        LDAL MST3
        asl
        tax
        clc
        rts
; Name von Kontakt A = MSPS/MSPL bzw. MSTS/MSTL (ms_setnm)
ms_setnm0:
        pha
        LDAL MSPS
        STAL MSTS
        LDAL MSPL
        STAL MSTL
        pla
ms_setnm:
        jsr ms_nmx
        txa
        STAL MSTX_
        tax
        LDAL MSTL
        cmp #MS_NL
        bcc *+5
        lda #MS_NL-1
        STAL MSQT
        sep #$20
        STALX MSCN
        rep #$20
        ldy #0
@c:     tya
        CMPL MSQT
        bcs @r
        clc
        ADCL MSTS
        tax
        LDALX MSL
        pha
        tya
        clc
        ADCL MSTX_
        tax
        pla
        sep #$20
        STALX MSCN+1
        rep #$20
        iny
        bra @c
@r:     rts

; ================= Gespraeche =================
; Platz fuer Kontakt A suchen: C=0, A = Platz
ms_cfind:
        STAL MSQT
        ldx #0
@l:     LDALX MCC
        CMPL MSQT
        beq @y
        inx
        inx
        cpx #MC_N*2
        bcc @l
        sec
        rts
@y:     txa
        lsr
        clc
        rts
; Platz fuer Kontakt A suchen oder anlegen (aeltesten ersetzen)
ms_conv:
        STAL MSCK
        jsr ms_cfind
        bcs *+3
        rts
        ldx #0                  ; freier Platz?
@l:     LDALX MCC
        cmp #$FFFF
        beq @f
        inx
        inx
        cpx #MC_N*2
        bcc @l
        LDAL MCRR               ; reihum
        inc a
        and #MC_N-1
        STAL MCRR
        asl
        tax
@f:     LDAL MSCK
        STALX MCC
        lda #0
        STALX MCTY
        STALX MCTM
        STALX MCIN
        txa
        lsr
        pha
        jsr ms_hclr
        pla
        clc
        rts
; Verlauf von Platz A leeren
ms_hclr:
        pha
        asl
        tax
        lda #0
        STALX MCHC              ; keine Zeilen, ganz unten
        STALX MCSC
        pla
        ldx #MC_HN*MC_LL
        CALL gmul
        tax
        ldy #MC_HN*MC_LL/2
        lda #0
@l:     STALX MCH
        inx
        inx
        dey
        bne @l
        rts
; Zeile an Verlauf von Platz MSCV: Art MSHK (0 Text, 1 "sagt", 2 Hinweis),
; Inhalt in MSHB (MSHN Zeichen). Aelteste Zeile faellt weg.
ms_hput:
        cld
        LDAL MSCV               ; Zeilen zaehlen; beim Zurueckblaettern Ansicht festhalten
        asl
        tax
        LDALX MCHC
        cmp #MC_HN
        bcs @full
        inc a
        STALX MCHC
@full:  LDALX MCSC
        beq @nsc
        inc a
        STALX MCSC
        jsr ms_sclim
@nsc:   LDAL MSCV
        ldx #MC_HN*MC_LL
        CALL gmul
        STAL MST3               ; Anfang
        ldy #0                  ; hochschieben
@m:     cpy #(MC_HN-1)*MC_LL
        bcs @w
        tya
        clc
        ADCL MST3
        tax
        LDALX MCH+MC_LL
        STALX MCH
        iny
        iny
        bra @m
@w:     LDAL MST3
        clc
        adc #(MC_HN-1)*MC_LL
        tax
        LDAL MSHK
        sep #$20
        STALX MCH
        rep #$20
        LDAL MSHN
        sep #$20
        STALX MCH+1
        rep #$20
        txa
        STAL MSTX_
        tax
        ldy #0
@c:     tya
        CMPL MSHN
        bcs @r
        tyx
        LDALX MSHB
        pha
        tya
        clc
        ADCL MSTX_
        tax
        pla
        sep #$20
        STALX MCH+2
        rep #$20
        iny
        bra @c
@r:     lda #1
        STAL MSDIRTY
        rts
; "Name sagt:" (Kontakt A, $FFFF = man selbst)
ms_hsays:
        pha
        lda #1
        STAL MSHK
        pla
ms_hname:
        STAL MST3
        lda #0
        STAL MSHN
        LDAL MST3
        cmp #$FFFF
        beq @me
        jsr ms_nmx
        LDALX MSCN
        and #$00FF
        STAL MSQT
        txa
        STAL MSTX_
        tax
        ldy #0
@l:     tya
        CMPL MSQT
        bcs @t
        clc
        ADCL MSTX_
        tax
        LDALX MSCN+1
        jsr ms_hc
        iny
        bra @l
@me:    ldx #0
@m:     txa
        LDAL MSNK
        and #$00FF
        STAL MSQT
        txa
        CMPL MSQT
        bcs @t
        phx
        LDALX MSNK+1
        jsr ms_hc
        plx
        inx
        bra @m
@t:     LDAL MSHK
        cmp #2
        beq @nu
        ldx #ms_t_says
        lda LANG
        beq *+5
        ldx #ms_t_says_en
        jsr ms_hs
        jmp ms_hput
@nu:    ldx #ms_t_nudge
        lda LANG
        beq *+5
        ldx #ms_t_nudge_en
        jsr ms_hs
        jmp ms_hput
; Zeichen A an MSHB
ms_hc:  and #$00FF
        pha
        LDAL MSHN
        cmp #MC_LL-2
        bcs @x
        tax
        pla
        sep #$20
        STALX MSHB
        rep #$20
        INCL MSHN
        rts
@x:     pla
        rts
; Text X (Laengenbyte) an MSHB
ms_hs:  jsr ms_kb
        lda [LP2]
        and #$00FF
        STAL MSQT
        ldy #1
@l:     tya
        dec a
        CMPL MSQT
        bcs @r
        lda [LP2],y
        jsr ms_hc
        iny
        bra @l
@r:     rts
ms_t_says: .byte 6," sagt:"
ms_t_says_en: .byte 6," says:"
ms_t_nudge: .byte 20," hat Sie angestupst."
ms_t_nudge_en: .byte 18," sent you a nudge."
; Text MSL[MSTS..+MSTL] als Textzeilen (umbrechen, Umlaute, Smileys) an Platz MSCV
ms_htext:
        cld                     ; 2.2.1: Rechnen nie im Dezimalmodus
        LDAL MSTS
        STAL MSQP
        clc
        ADCL MSTL
        STAL MSPE
        lda #0
        STAL MSHK
        STAL MSHN
        lda #' '                ; eingerueckt
        jsr ms_hc
        lda #' '
        jsr ms_hc
@l:     LDAL MSQP
        CMPL MSPE
        bcc *+5
        jmp @e
        tax
        LDALX MSL
        and #$00FF
        pha
        INCL MSQP
        pla
        cmp #$C3                ; UTF-8-Umlaut
        bne @sm
        LDAL MSQP
        tax
        LDALX MSL
        and #$00FF
        pha
        INCL MSQP
        pla
        ldx #0
@u:     STAL MSQT
        LDALX msq_utf
        and #$00FF
        CMPL MSQT
        beq @uf
        LDAL MSQT
        inx
        cpx #7
        bcc @u
        lda #'?'
        bra @put
@uf:    txa
        clc
        adc #$80
        bra @put
@sm:    cmp #$80                ; anderes UTF-8
        bcc @as
        cmp #$E0                ; 3/4 Bytes: Emoji?
        bcc @sm2
        jsr ms_emo
        bcs @q
        cmp #0
        bne @put
        jmp @l                  ; unsichtbar (Variante, Hautfarbe, Verbinder)
@sm2:   cmp #$C0                ; Folgebytes weg
        bcs @q
        jmp @l
@q:     lda #'?'
        bra @put
@as:    cmp #' '                ; Steuerzeichen (IRC-Fett, -Farbe ...) weg
        bcs *+5
        jmp @l
        jsr ms_emo              ; :-) <3 (y) ... -> Bildchen 1..30
@put:   jsr ms_hc
        LDAL MSHN
        cmp #MC_LL-6            ; Platz fuer die Bildlaufleiste lassen
        bcs *+5
        jmp @l
        jsr ms_wrap             ; Zeile voll: am Wortende umbrechen (2.2.1)
        jmp @l
@e:     LDAL MSHN
        cmp #3
        bcc @r
        jmp ms_hput
@r:     rts
; Zeile MSHB voll: bis zum letzten Leerzeichen ausgeben, angefangenes Wort
; in die naechste (eingerueckte) Zeile mitnehmen. Ohne Leerzeichen hart trennen.
ms_wrap:
        LDAL MSHN
        dec a
        STAL MSEY
@f:     LDAL MSEY
        cmp #3
        bcc @hard
        tax
        LDALX MSHB
        and #$00FF
        cmp #' '
        beq @sp
        LDAL MSEY
        dec a
        STAL MSEY
        bra @f
@hard:  jsr ms_hput
        lda #0
        STAL MSHN
        bra @ind
@sp:    LDAL MSHN               ; Rest hinter dem Leerzeichen merken
        sec
        SBCL MSEY
        dec a
        STAL MSEL
        lda #0
        STAL MSEI
@c:     LDAL MSEI
        CMPL MSEL
        bcs @cd
        clc
        ADCL MSEY
        inc a
        tax
        LDALX MSHB
        pha
        LDAL MSEI
        tax
        pla
        sep #$20
        STALX MSWB
        rep #$20
        INCL MSEI
        bra @c
@cd:    LDAL MSEY               ; Zeile endet vor dem Leerzeichen
        STAL MSHN
        jsr ms_hput
        lda #0
        STAL MSHN
        jsr @ind
        lda #0
        STAL MSEI
@r:     LDAL MSEI
        CMPL MSEL
        bcs @x
        tax
        LDALX MSWB
        jsr ms_hc
        INCL MSEI
        bra @r
@x:     rts
@ind:   lda #' '
        jsr ms_hc
        lda #' '
        jmp ms_hc

; Zeichen A (MSQP dahinter) + folgende -> Bildchen aus ms_emt.
; C=0: Treffer, A = Code (0 = unsichtbar weglassen), MSQP weiter. C=1: A = Zeichen.
ms_emo:
        STAL MSEC
        LDAL MSQP
        dec a
        STAL MSEP
        lda #0
        STAL MSEI
@t:     LDAL MSEI
        tax
        LDALX ms_emt
        and #$00FF
        bne *+5
        jmp @no
        STAL MSEL
        LDALX ms_emt+3          ; erstes Zeichen
        and #$00FF
        CMPL MSEC
        bne @nx
        LDAL MSEP               ; passt es noch hinein?
        clc
        ADCL MSEL
        dec a
        CMPL MSPE
        bcs @nx
        LDAL MSEI
        tax
        LDALX ms_emt+1          ; nur am Wortanfang?
        and #$0001
        beq @cm
        LDAL MSEP
        CMPL MSTS
        beq @cm
        dec a
        tax
        LDALX MSL
        and #$00FF
        cmp #' '+1
        bcs @nx
@cm:    lda #1
        STAL MSEY
@c:     LDAL MSEY
        CMPL MSEL
        bcs @hit
        clc
        ADCL MSEP
        tax
        LDALX MSL
        and #$00FF
        STAL MSET
        LDAL MSEY
        clc
        ADCL MSEI
        tax
        LDALX ms_emt+3
        and #$00FF
        CMPL MSET
        bne @nx
        INCL MSEY
        bra @c
@nx:    LDAL MSEI
        clc
        ADCL MSEL
        clc
        adc #3
        STAL MSEI
        jmp @t
@hit:   LDAL MSEP
        clc
        ADCL MSEL
        STAL MSQP
        LDAL MSEI
        tax
        LDALX ms_emt+2
        and #$00FF
        clc
        rts
@no:    LDAL MSEC
        sec
        rts

; Gespraechsfenster fuer Platz A oeffnen oder nach vorn
ms_cwin:
        STAL MSCV
        lda #0                  ; schon offen?
        STAL MSFI
@l:     LDAL MSFI
        cmp NWIN
        bcs @new
        CALL recaddr
        sta PB
        lda (PB)
        cmp #MCKIND
        bne @nx
        ldy #R_MODE
        lda (PB),y
        CMPL MSCV
        bne @nx
        LDAL MSFI               ; nach vorn
        CALL win_unmin
        LDAL MSFI
        CALL win_front
        CALL redraw_all
        rts
@nx:    INCL MSFI
        bra @l
@new:   lda #MCKIND
        CALL win_open
        bcc @o
        rts
@o:     lda NWIN
        dec a
        CALL recaddr
        sta PB
        LDAL MSCV               ; versetzt je Platz
        asl
        asl
        asl
        clc
        adc #(320-MC_W)/2-12
        ldy #R_X
        sta (PB),y
        LDAL MSCV
        asl
        asl
        asl
        clc
        adc #10
        ldy #R_Y
        sta (PB),y
        lda #MC_W
        ldy #R_W
        sta (PB),y
        lda #MC_H
        ldy #R_H
        sta (PB),y
        LDAL MSCV
        ldy #R_MODE
        sta (PB),y
        lda NWIN
        dec a
        CALL win_load
        CALL redraw_all
        rts

; ---------- Fenster wackeln (Anstupsen) ----------
ms_shake:
        jsr ms_topb
        ldy #R_X
        lda (PB),y
        STAL MSSX
        lda #0
        STAL MSSK
@l:     LDAL MSSK
        and #1
        beq @m
        lda #4
        bra @a
@m:     lda #$FFFC
@a:     clc
        ADCL MSSX
        pha
        jsr ms_topb             ; (redraw_all verstellt PB)
        pla
        ldy #R_X
        sta (PB),y
        CALL redraw_all
        INCL MSSK
        LDAL MSSK
        cmp #6
        bcc @l
        jsr ms_topb
        LDAL MSSX
        ldy #R_X
        sta (PB),y
        CALL redraw_all
        rts
ms_topb:
        lda NWIN
        dec a
        CALL recaddr
        sta PB
        rts

; ---------- Hinweis unten rechts ("... ist jetzt online") ----------
MS_TX = 206
MS_TY = 152
MS_TW = 112
MS_TH = 32
ms_tshow:
        STAL MSTC               ; Kontakt
        LDAL MSQTO
        beq @d
        jsr ms_tgone
@d:     lda FRAMES
        clc
        adc #240                ; 4 s
        ora #1
        STAL MSQTO
        lda #0                  ; Ding
        JSLF xf_snd_fx
        jsr ms_gin
        lda #MS_TX
        sta RX
        lda #MS_TY
        sta RY
        lda #MS_TW
        sta RW
        lda #MS_TH
        sta RH
        lda #WHITE
        jsr yA_fill
        lda #BLACK
        sta C1
        sta C2
        CALL bevel
        lda #MS_TX+1            ; blaue Kopfzeile
        sta RX
        lda #MS_TY+1
        sta RY
        lda #MS_TW-2
        sta RW
        lda #8
        sta RH
        lda #4
        jsr yA_fill
        lda #MS_TX+4
        sta SX
        lda #MS_TY+11
        sta SY
        jsr ms_man0
        jsr uA_clr
        LDAL MSTC
        jsr ms_unm
        lda #MS_TX+16
        sta SX
        lda #MS_TY+11
        sta SY
        lda #BLACK
        CALL setcolor
        jsr uA_draw
        lda #ms_t_on
        ldx #ms_t_on_en
        jsr uA_sl0
        lda #MS_TX+16
        sta SX
        lda #MS_TY+21
        sta SY
        lda #DKGRAY
        CALL setcolor
        jsr uA_draw
        jmp ms_gout
uA_sl0: pha
        phx
        jsr uA_clr
        plx
        pla
        jmp uA_sl
ms_t_on: .byte 16,"ist jetzt online"
ms_t_on_en: .byte 13,"has signed in"
; je Bild: Zeit um? -> weg
ms_toast:
        LDAL MSQTO
        bne *+3
        rts
        sec
        sbc FRAMES
        bmi ms_tgone
        rts
ms_tgone:
        lda #0
        STAL MSQTO
        jsr ms_gin
        lda #MS_TX
        sta KL
        clc
        adc #MS_TW
        sta KR
        lda #MS_TY
        sta KT
        clc
        adc #MS_TH
        sta KB
        CALL redraw_rect
        jmp ms_gout
ms_gin: lda PSRC
        STAL MSGS
        lda PSRC+2
        STAL MSGS+2
        lda PDST
        STAL MSGS+4
        lda PDST+2
        STAL MSGS+6
        lda PB
        STAL MSGS+8
        CALL cur_hide
        CALL org0
        CALL clip_full
        rts
ms_gout:
        CALL orgr
        CALL cur_show
        LDAL MSGS
        sta PSRC
        LDAL MSGS+2
        sta PSRC+2
        LDAL MSGS+4
        sta PDST
        LDAL MSGS+6
        sta PDST+2
        LDAL MSGS+8
        sta PB
        rts

; ================= Zeichnen =================
; Name von Kontakt A an UAT
ms_unm: jsr ms_nmx
        LDALX MSCN
        and #$00FF
        STAL MSQT
        txa
        STAL MSTX_
        tax
        ldy #0
@l:     tya
        CMPL MSQT
        bcs @r
        clc
        ADCL MSTX_
        tax
        LDALX MSCN+1
        jsr uA_ch
        iny
        bra @l
@r:     rts
; Maennchen 9x9 bei SX/SY (oben links); A = Farbe Koerper
ms_man0:
        lda #10
ms_man: STAL MSMC
        lda #0
        STAL MSQT
@r:     lda #0
        STAL MST2
@c:     LDAL MSQT
        tax
        LDALX ms_manp
        and #$00FF
        cmp #16
        bcs @n
        cmp #1                  ; 1 = Koerperfarbe
        bne @f
        LDAL MSMC
@f:     CALL setcolor
        LDAL MST2
        clc
        adc SX
        sta RX
        LDAL MSQT
        ldx #9
        CALL gdiv
        clc
        adc SY
        sta RY
        lda #1
        sta RW
        sta RH
        CALL fillrect
@n:     INCL MSQT
        INCL MST2
        LDAL MST2
        cmp #9
        bcc @c
        LDAL MSQT
        cmp #81
        bcc @r
        rts
; 16 = durchsichtig, 0 schwarz, 1 Koerper, 8 Haut
ms_manp: .byte 16,16,16,0,0,0,16,16,16
         .byte 16,16,0,8,8,8,0,16,16
         .byte 16,16,0,8,8,8,0,16,16
         .byte 16,16,16,0,0,0,16,16,16
         .byte 16,0,0,1,1,1,0,0,16
         .byte 0,1,1,1,1,1,1,1,0
         .byte 0,1,1,1,1,1,1,1,0
         .byte 0,1,1,1,1,1,1,1,0
         .byte 16,0,0,0,0,0,0,0,16
; Farbe des Maennchens fuer Kontakt-Flags A
ms_mcol:
        bit #MSF_ON
        bne @on
        lda #DKGRAY
        rts
@on:    and #6
        beq @g
        cmp #2
        beq @b
        lda #YELLOW             ; abwesend
        rts
@b:     lda #7                  ; beschaeftigt: rot
        rts
@g:     lda #10                 ; online: gruen
        rts

; ---------- Kontaktliste (Art 65) ----------
xf_msn_draw:
        lda #MS_W
        ldx #MS_H
        jsr yA_bg
        lda #WX+4               ; Kopf: blau (2.1.98: wie die Liste eingerueckt)
        sta RX
        lda #WY+17
        sta RY
        lda #MS_W-8
        sta RW
        lda #30
        sta RH
        lda #4
        jsr yA_fill
        lda #WX+5
        sta SX
        lda #WY+21
        sta SY
        LDAL MSON
        cmp #2
        bcc @noi
        jsr ms_myst
        jsr ms_man
@noi:   jsr uA_clr              ; eigener Name
        jsr ms_umy
        lda #WX+17
        sta SX
        lda #WY+18
        sta SY
        lda #WHITE
        CALL setcolor
        jsr uA_draw
        jsr ms_sttx             ; (Online) / Status
        lda #WX+17
        sta SX
        lda #WY+30
        sta SY
        lda #YELLOW
        CALL setcolor
        jsr uA_draw
        LDAL MSON
        cmp #2
        bcs @lst
        jmp ms_dlogin
@lst:   lda #WX+4               ; Liste
        sta RX
        lda #MS_LY-2
        sta RY
        lda #MS_W-8
        sta RW
        lda #MS_LN*MS_RH+4
        sta RH
        lda #WHITE
        jsr yA_fill
        jsr yA_sunk
        jsr ms_rows             ; Zeilenliste aufbauen
        lda #0
        STAL MSRI
@r:     LDAL MSRI
        cmp #MS_LN
        bcc *+5
        jmp @bt
        clc
        ADCL MSTOP
        CMPL MSRN
        bcc *+5
        jmp @bt
        STAL MSRK
        LDAL MSRI               ; Zeile y
        ldx #MS_RH
        CALL gmul
        clc
        adc #MS_LY
        STAL MSRY
        LDAL MSRK               ; markiert?
        CMPL MSSEL
        bne @nm
        lda #WX+6
        sta RX
        LDAL MSRY
        sta RY
        lda #MS_W-12
        sta RW
        lda #MS_RH
        sta RH
        lda #NAVY
        jsr yA_fill
@nm:    LDAL MSRK
        asl
        tax
        LDALX MSRW
        bmi @grp
        STAL MSRC               ; Kontakt
        lda #WX+10
        sta SX
        LDAL MSRY
        inc a
        sta SY
        LDAL MSRC
        asl
        tax
        LDALX MSCF
        jsr ms_mcol
        jsr ms_man
        jsr uA_clr
        LDAL MSRC
        jsr ms_unm
        LDAL MSRC
        asl
        tax
        LDALX MSCF
        and #6
        beq @ns
        cmp #2
        bne @aw
        lda #ms_t_bz
        ldx #ms_t_bz_en
        bra @st
@aw:    lda #ms_t_aw
        ldx #ms_t_aw_en
@st:    jsr uA_sl
@ns:    lda #WX+22
        sta SX
        LDAL MSRY
        sta SY
        jsr ms_rowcol
        jsr uA_draw
        jmp @nx
@grp:   and #1                  ; Gruppe: 0 online, 1 nicht online
        STAL MSRC
        jsr uA_clr
        LDAL MSRC
        bne @g1
        lda #ms_t_gon
        ldx #ms_t_gon_en
        jsr uA_sl
        LDAL MSNON
        bra @g2
@g1:    lda #ms_t_goff
        ldx #ms_t_goff_en
        jsr uA_sl
        LDAL MSNOFF
@g2:    ldx #0
        jsr uA_num
        lda #')'
        jsr uA_ch
        lda #WX+8
        sta SX
        LDAL MSRY
        sta SY
        jsr ms_rowcol
        jsr uA_draw
@nx:    INCL MSRI
        jmp @r
@bt:    lda #WX+4               ; Knoepfe
        sta RX
        lda #WY+MS_H-20
        sta RY
        lda #68
        sta RW
        lda #14
        sta RH
        jsr uA_clr
        lda #ms_t_msg
        ldx #ms_t_msg_en
        jsr uA_sl
        jsr yA_btn
        lda #WX+76
        sta RX
        lda #WY+MS_H-20
        sta RY
        lda #68
        sta RW
        lda #14
        sta RH
        jsr uA_clr
        lda #ms_t_out
        ldx #ms_t_out_en
        jsr uA_sl
        jsr yA_btn
        rtl
; Textfarbe der Zeile MSRK (markiert: weiss)
ms_rowcol:
        LDAL MSRK
        CMPL MSSEL
        bne @n
        lda #WHITE
        bra @s
@n:     LDAL MSRK
        asl
        tax
        LDALX MSRW
        bmi @g
        asl
        tax
        LDALX MSCF
        and #MSF_ON
        bne @b
        lda #DKGRAY
        bra @s
@g:     lda #NAVY
        bra @s
@b:     lda #BLACK
@s:     CALL setcolor
        rts
; eigener Name an UAT
ms_umy: LDAL MSNK
        and #$00FF
        STAL MSQT
        ldx #0
@l:     txa
        CMPL MSQT
        bcs @r
        phx
        LDALX MSNK+1
        jsr uA_ch
        plx
        inx
        bra @l
@r:     rts
; eigene Maennchen-Farbe
ms_myst:
        LDAL MSST
        asl
        ora #MSF_ON
        jmp ms_mcol
; Statuszeile im Kopf an UAT
ms_sttx:
        jsr uA_clr
        LDAL MSON
        bne @a
        lda #ms_t_off
        ldx #ms_t_off_en
        jmp uA_sl
@a:     cmp #2
        bcs @b
        LDAL MSSTP
        asl
        tax
        LDALX ms_stpt
        pha
        LDALX ms_stpte
        tax
        pla
        jmp uA_sl
@b:     LDAL MSREG
        bne @c
        lda #ms_t_con
        ldx #ms_t_con_en
        jmp uA_sl
@c:     LDAL MSST
        asl
        tax
        LDALX ms_stt
        pha
        LDALX ms_stte
        tax
        pla
        jmp uA_sl
ms_stpt:  .addr ms_t_con, ms_t_st1, ms_t_st2, ms_t_st3
ms_stpte: .addr ms_t_con_en, ms_t_st1_en, ms_t_st2_en, ms_t_st3_en
ms_stt:  .addr ms_t_son, ms_t_sbz, ms_t_saw
ms_stte: .addr ms_t_son_en, ms_t_sbz_en, ms_t_saw_en
; Zeilen der Liste: MSRW = $8000 Gruppe online, $8001 Gruppe offline, sonst Kontakt
ms_rows:
        lda #0
        STAL MSRN
        STAL MSNON
        STAL MSNOFF
        lda #$8000
        jsr ms_rput
        lda #MSF_ON
        STAL MST3
        jsr @add
        lda #$8001
        jsr ms_rput
        lda #0
        STAL MST3
@add:   lda #0
        STAL MSFI
@l:     LDAL MSFI
        CMPL MSNC
        bcs @r
        asl
        tax
        LDALX MSCF
        and #MSF_ON
        CMPL MST3
        bne @n
        LDAL MSFI
        jsr ms_rput
        LDAL MST3
        beq @off
        INCL MSNON
        bra @n
@off:   INCL MSNOFF
@n:     INCL MSFI
        bra @l
@r:     rts
ms_rput:
        pha
        LDAL MSRN
        cmp #MS_MAXC+2
        bcs @x
        asl
        tax
        pla
        STALX MSRW
        INCL MSRN
        rts
@x:     pla
        rts
; Anmeldebild (nicht angemeldet)
ms_dlogin:
        lda #WX+8
        sta SX
        lda #WY+52
        sta SY
        lda #ms_t_name
        ldx #ms_t_name_en
        jsr uA_at
        lda #WX+8               ; Eingabefeld Name
        sta RX
        lda #WY+63
        sta RY
        lda #MS_W-18
        sta RW
        lda #14
        sta RH
        lda #WHITE
        jsr yA_fill
        jsr yA_sunk
        jsr uA_clr
        jsr ms_umy
        jsr ms_blink
        lda #WX+11
        sta SX
        lda #WY+66
        sta SY
        lda #BLACK
        CALL setcolor
        jsr uA_draw
        lda #WX+30              ; Anmelden
        sta RX
        lda #WY+84
        sta RY
        lda #88
        sta RW
        lda #14
        sta RH
        jsr uA_clr
        lda #ms_t_in
        ldx #ms_t_in_en
        jsr uA_sl
        jsr yA_btn
        lda #WX+8               ; Hinweis / Fehler
        sta SX
        lda #WY+114
        sta SY
        jsr uA_clr
        LDAL MSERR
        asl
        tax
        LDALX ms_errt
        pha
        LDALX ms_errte
        tax
        pla
        jsr uA_sl
        LDAL MSERR
        beq @ne
        LDAL MSNERR
        beq @ne
        lda #' '
        jsr uA_ch
        lda #'('
        jsr uA_ch
        LDAL MSNERR
        ldx #0
        jsr uA_num
        lda #')'
        jsr uA_ch
@ne:    lda #7
        CALL setcolor
        jsr uA_draw
        lda #WX+8
        sta SX
        lda #WY+126
        sta SY
        lda #ms_t_srv
        ldx #ms_t_srv
        jsr uA_at
        rtl
ms_errt:  .addr ms_t_e0, ms_t_e1, ms_t_e2, ms_t_e3, ms_t_e4, ms_t_e5
ms_errte: .addr ms_t_e0_en, ms_t_e1_en, ms_t_e2_en, ms_t_e3_en, ms_t_e4_en, ms_t_e5_en

; ---------- Klicks / Tasten Kontaktliste ----------
xf_msn_click:
        LDAL MSON
        cmp #2
        bcs @on
        lda #WX+30              ; Anmelden
        sta RX
        lda #WY+84
        sta RY
        lda #88
        sta RW
        lda #14
        sta RH
        CALL inrect
        bcc @r
        jsr ms_login
@r:     rtl
@on:    lda #WX+2               ; Kopf: Status wechseln
        sta RX
        lda #WY+15
        sta RY
        lda #MS_W-4
        sta RW
        lda #32
        sta RH
        CALL inrect
        bcc @l
        LDAL MSST
        inc a
        cmp #3
        bcc *+5
        lda #0
        STAL MSST
        jsr ms_saway
        CALL redraw_win
        rtl
@l:     lda #WX+6               ; Liste
        sta RX
        lda #MS_LY
        sta RY
        lda #MS_W-12
        sta RW
        lda #MS_LN*MS_RH
        sta RH
        CALL inrect
        bcc @b
        lda MY
        sec
        sbc DYO
        sec
        sbc #MS_LY
        ldx #MS_RH
        CALL gdiv
        clc
        ADCL MSTOP
        CMPL MSRN
        bcs @r2
        STAL MST3
        CMPL MSSEL              ; Doppelklick: gleiche Zeile, kurz danach
        bne @one
        lda FRAMES
        sec
        SBCL MSCT
        cmp #30
        bcs @one
        lda FRAMES
        STAL MSCT
        jsr ms_opensel
        rtl
@one:   LDAL MST3
        STAL MSSEL
        lda FRAMES
        STAL MSCT
        CALL redraw_win
@r2:    rtl
@b:     lda #WX+4               ; Nachricht
        sta RX
        lda #WY+MS_H-20
        sta RY
        lda #68
        sta RW
        lda #14
        sta RH
        CALL inrect
        bcc @b2
        jsr ms_opensel
        rtl
@b2:    lda #WX+76              ; Abmelden
        sta RX
        CALL inrect
        bcc @r3
        jsr ms_logout
@r3:    rtl
; markierte Zeile: Gespraech oeffnen
ms_opensel:
        jsr ms_rows
        LDAL MSSEL
        CMPL MSRN
        bcs @r
        asl
        tax
        LDALX MSRW
        bmi @r
        jsr ms_conv
        bcs @r
        jsr ms_cwin
@r:     rts
; eigenen Status senden
ms_saway:
        LDAL MSST
        asl
        tax
        LDALX ms_awt
        tax
        jmp ms_sendk
ms_awt: .addr ms_s_away0, ms_s_away1, ms_s_away2

xf_msn_key:
        lda KEYC
        cmp #$1B
        bne @k
        CALL close_win
        CALL redraw_all
        rtl
@k:     LDAL MSON
        cmp #2
        bcs @on
        lda KEYC                ; Name eintippen
        cmp #$0D
        bne @bs
        jsr ms_login
        rtl
@bs:    cmp #$08
        beq @del
        cmp #$7F
        beq @del
        cmp #'0'
        bcc @r
        cmp #$7B
        bcs @r
        pha
        LDAL MSNK
        and #$00FF
        cmp #16
        bcs @x
        inc a
        sep #$20
        STAL MSNK
        rep #$20
        tax
        pla
        sep #$20
        STALX MSNK
        rep #$20
        CALL redraw_win
@r:     rtl
@x:     pla
        rtl
@del:   LDAL MSNK
        and #$00FF
        beq @r
        dec a
        sep #$20
        STAL MSNK
        rep #$20
        CALL redraw_win
        rtl
@on:    lda KEYC
        cmp #$0D
        bne @ud
        jsr ms_opensel
        rtl
@ud:    cmp #$0B                ; hoch
        bne @dn
        LDAL MSSEL
        beq @r
        dec a
        STAL MSSEL
        bra @sc
@dn:    cmp #$0A                ; runter
        bne @r
        jsr ms_rows
        LDAL MSSEL
        inc a
        CMPL MSRN
        bcs @r
        STAL MSSEL
@sc:    LDAL MSSEL              ; sichtbar halten
        CMPL MSTOP
        bcs @s1
        STAL MSTOP
@s1:    LDAL MSTOP
        clc
        adc #MS_LN
        CMPL MSSEL
        beq @s2
        bcs @s3
@s2:    LDAL MSSEL
        sec
        sbc #MS_LN-1
        STAL MSTOP
@s3:    CALL redraw_win
        rtl

; ---------- Gespraechsfenster (Art 66, MODE = Platz) ----------
MC_HY = WY+30
MC_LH = 10                      ; Zeilenabstand im Verlauf
xf_msc_draw:
        lda MODE
        STAL MSCV
        lda #MC_W
        ldx #MC_H
        jsr yA_bg
        LDAL MSCV               ; Kontakt
        asl
        tax
        LDALX MCC
        STAL MSRC
        cmp #MS_MAXC
        bcc *+3
        rtl
        jsr uA_clr              ; "An: Name (Status)"
        lda #ms_t_to
        ldx #ms_t_to_en
        jsr uA_sl
        LDAL MSRC
        jsr ms_unm
        lda #WX+6
        sta SX
        lda #WY+17
        sta SY
        lda #BLACK
        CALL setcolor
        jsr uA_draw
        lda #WX+4               ; Verlauf
        sta RX
        lda #MC_HY
        sta RY
        lda #MC_W-8
        sta RW
        lda #MC_HL*MC_LH+4
        sta RH
        lda #WHITE
        jsr yA_fill
        jsr yA_sunk
        jsr gf_ovl              ; 2.2.2: Dateiliste / Frage statt Verlauf
        bcs @hd
        jsr ms_pkon
        bcc @h0
        jsr ms_pkdraw           ; Smiley-Auswahl statt Verlauf
        bra @hd
@h0:    lda #0
        STAL MSRI
@h:     LDAL MSRI
        cmp #MC_HL
        bcs @hb
        jsr ms_dhl
        INCL MSRI
        bra @h
@hb:    jsr ms_sbdraw
@hd:    jsr uA_clr              ; Statuszeile
        jsr gf_stat             ; 2.2.2: Uebertragung
        bcc *+5
        jmp @sd
        LDAL MSCV
        asl
        tax
        LDALX MCTY
        beq @lt
        sec
        sbc FRAMES
        bmi @lt
        LDAL MSRC
        jsr ms_unm
        lda #ms_t_typ
        ldx #ms_t_typ_en
        jsr uA_sl
        bra @sd
@lt:    LDAL MSCV
        asl
        tax
        LDALX MCTM
        beq @sd
        pha
        lda #ms_t_last
        ldx #ms_t_last_en
        jsr uA_sl
        pla
        pha
        xba
        and #$00FF
        ldx #2
        jsr uA_num
        lda #':'
        jsr uA_ch
        pla
        and #$00FF
        ldx #2
        jsr uA_num
        lda #'.'
        jsr uA_ch
@sd:    lda #WX+6
        sta SX
        lda #MC_HY+MC_HL*MC_LH+6
        sta SY
        lda #DKGRAY
        CALL setcolor
        jsr uA_draw
        lda #WX+4               ; Eingabe
        sta RX
        lda #MC_HY+MC_HL*MC_LH+18
        sta RY
        lda #MC_W-8
        sta RW
        lda #14
        sta RH
        lda #WHITE
        jsr yA_fill
        jsr yA_sunk
        jsr uA_clr
        jsr ms_ipos
        STAL MST3               ; Laenge
        sec                     ; die letzten 34 Zeichen
        sbc #34
        bpl *+5
        lda #0
        STAL MSQT
@i:     LDAL MSQT
        CMPL MST3
        bcs @ie
        clc
        ADCL MSQIX
        tax
        LDALX MCI+1
        jsr uA_ch
        INCL MSQT
        bra @i
@ie:    jsr ms_blink
        lda #WX+7
        sta SX
        lda #MC_HY+MC_HL*MC_LH+21
        sta SY
        lda #BLACK
        CALL setcolor
        jsr uA_draw
        jsr ms_cbtn             ; Knoepfe
        lda #0
        jsr ms_cbr
        jsr uA_clr
        lda #ms_t_send
        ldx #ms_t_send_en
        jsr uA_sl
        jsr yA_btn
        lda #1
        jsr ms_cbr
        jsr uA_clr
        lda #ms_t_nud
        ldx #ms_t_nud_en
        jsr uA_sl
        jsr yA_btn
        lda #2                  ; Smiley-Knopf
        jsr ms_cbr
        jsr ms_pkon
        lda #0
        rol a
        jsr yA_bev
        lda #0
        STAL MSSM
        lda RX
        clc
        adc #11
        sta SX
        lda RY
        clc
        adc #1
        STAL MSRY
        jsr ms_smd
        lda #3                  ; 2.2.2: Knopf "Datei..."
        jsr ms_cbr
        jsr uA_clr
        lda #gf_t_btn
        ldx #gf_t_btn_en
        jsr uA_sl
        jsr yA_btn
        rtl
ms_cbtn: rts
; Knopf A (0 Senden, 1 Anstupsen) -> RX..
ms_cbr: asl
        tax
        LDALX ms_cbx
        sta RX
        lda #MC_HY+MC_HL*MC_LH+35
        sta RY
        LDALX ms_cbw
        sta RW
        lda #13
        sta RH
        rts
ms_cbx: .word WX+MC_W-70, WX+4, WX+70, WX+104
ms_cbw: .word 62, 62, 30, 54
; Eingabe von Platz MSCV: MSQIX = Anfang in MCI, A = Laenge
ms_ipos:
        LDAL MSCV
        ldx #MC_IL
        CALL gmul
        STAL MSQIX
        tax
        LDALX MCI
        and #$00FF
        rts
; Verlaufszeile MSRI zeichnen
ms_dhl: LDAL MSCV
        ldx #MC_HN*MC_LL
        CALL gmul
        STAL MST3
        LDAL MSCV
        asl
        tax
        LDAL MSRI               ; Zeile = MSRI + (MC_HN-MC_HL) - Bildlauf
        clc
        adc #MC_HN-MC_HL
        sec
        SBCLX MCSC
        ldx #MC_LL
        CALL gmul
        clc
        ADCL MST3
        STAL MSHX
        tax
        LDALX MCH+1
        and #$00FF
        bne *+3
        rts
        STAL MSHN
        LDAL MSHX
        tax
        LDALX MCH
        and #$00FF
        STAL MSHK
        lda #WX+7
        sta SX
        LDAL MSRI
        ldx #MC_LH
        CALL gmul
        clc
        adc #MC_HY+2
        STAL MSRY
        sta SY
        LDAL MSHK               ; Farbe: sagt grau, Hinweis rot, Text schwarz
        beq @t
        cmp #1
        beq @s
        cmp #3                  ; 2.2.2: Datei-Hinweis blau
        bne @rd
        lda #4
        bra @c
@rd:    lda #7
        bra @c
@s:     lda #DKGRAY
        bra @c
@t:     lda #BLACK
@c:     STAL MSMC2
        CALL setcolor
        lda #0                  ; in Stuecken bis zum naechsten Smiley
        STAL MSQT
@sg:    jsr uA_clr
@l:     LDAL MSQT
        CMPL MSHN
        bcs @fl
        clc
        ADCL MSHX
        tax
        LDALX MCH+2
        and #$00FF
        pha
        INCL MSQT
        pla
        cmp #32                 ; 1..31: Bildchen
        bcc @sm
        jsr uA_ch
        bra @l
@fl:    jmp ms_flush
@sm:    pha                     ; Smiley: Text davor zeichnen, dann Bild
        jsr ms_flush
        pla
        dec a
        ldx #81
        CALL gmul
        STAL MSSM
        jsr ms_smd
        lda SX
        clc
        adc #10
        sta SX
        LDAL MSMC2
        CALL setcolor
        bra @sg
; UAT zeichnen und SX weiter
ms_flush:
        jsr uA_wid
        clc
        adc SX
        pha
        LDAL MSRY
        sta SY
        jsr uA_draw
        pla
        sta SX
        rts
; Smiley MSSM (Versatz) bei SX, MSRY-7
ms_smd: lda #0
        STAL MST2
        STAL MSSY
@r:     lda #0
        STAL MSSX2
@c:     LDAL MSSM
        clc
        ADCL MST2
        tax
        LDALX ms_smp
        and #$00FF
        cmp #16
        bcs @n
        CALL setcolor
        LDAL MSSX2
        clc
        adc SX
        sta RX
        LDAL MSRY
        inc a
        clc
        ADCL MSSY
        sta RY
        lda #1
        sta RW
        sta RH
        CALL fillrect
@n:     INCL MST2
        INCL MSSX2
        LDAL MSSX2
        cmp #9
        bcc @c
        INCL MSSY
        LDAL MSSY
        cmp #9
        bcc @r
        rts
; Smileys 9x9: lachen, zwinkern, traurig, breit
        .include "msemo.inc"

; ---------- Bildlauf im Verlauf (2.2.1) ----------
MS_SBX = WX+MC_W-15             ; Leiste rechts im Verlauf
MS_SBW = 10
MS_SBT = MC_HY+2                ; oben (Pfeil hoch)
MS_SBH = MC_HL*MC_LH            ; ganze Hoehe
MS_SBL = MS_SBH-20              ; Spur zwischen den Pfeilen
; Bildlauf von Platz MSCV auf 0 .. MCHC-MC_HL begrenzen
ms_sclim:
        LDAL MSCV
        asl
        tax
        LDALX MCHC
        sec
        sbc #MC_HL
        bcs @p
        lda #0
@p:     STAL MSET               ; hoechster Wert
        LDALX MCSC
        bmi @z
        CMPL MSET
        bcc @r
        beq @r
        LDAL MSET
        bra @s
@z:     lda #0
@s:     STALX MCSC
@r:     rts
; um A Zeilen blaettern (positiv = aelter)
ms_scroll:
        STAL MSET
        LDAL MSCV
        asl
        tax
        LDALX MCSC
        clc
        ADCL MSET
        STALX MCSC
        jsr ms_sclim
        CALL redraw_win
        rts
; Daumen: MSEY = Hoehe, MSEL = Abstand von oben in der Spur
ms_sbgeo:
        LDAL MSCV
        asl
        tax
        LDALX MCHC
        sec
        sbc #MC_HL
        bcs *+5
        lda #0
        STAL MSEI               ; hoechster Bildlauf
        bne @g
        lda #MS_SBL             ; alles sichtbar: Daumen fuellt die Spur
        STAL MSEY
        lda #0
        STAL MSEL
        rts
@g:     LDALX MCHC              ; Hoehe = Spur * MC_HL / Zeilen, mind. 6
        tax
        lda #MS_SBL*MC_HL
        CALL gdiv
        cmp #6
        bcs *+5
        lda #6
        STAL MSEY
        lda #MS_SBL             ; Lage = (Spur-Hoehe) * (max-Bildlauf) / max
        sec
        SBCL MSEY
        pha
        LDAL MSCV
        asl
        tax
        LDAL MSEI
        sec
        SBCLX MCSC
        plx
        CALL gmul
        pha
        LDAL MSEI
        tax
        pla
        CALL gdiv
        STAL MSEL
        rts
ms_sbdraw:
        lda #MS_SBX
        sta RX
        lda #MS_SBT
        sta RY
        lda #MS_SBW
        sta RW
        lda #MS_SBH
        sta RH
        lda #GRAY*16+WHITE      ; 2.4.2: Spur gerastert
        JSLF xf_ras
        lda #MS_SBT             ; Pfeil hoch
        sta RY
        lda #10
        sta RH
        lda #0
        jsr yA_bev
        lda #MS_SBT+3
        ldx #0
        jsr ms_sbar
        lda #MS_SBX             ; Pfeil runter
        sta RX
        lda #MS_SBT+MS_SBH-10
        sta RY
        lda #MS_SBW
        sta RW
        lda #10
        sta RH
        lda #0
        jsr yA_bev
        lda #MS_SBT+MS_SBH-8
        ldx #1
        jsr ms_sbar
        jsr ms_sbgeo            ; Daumen
        lda #MS_SBX
        sta RX
        lda #MS_SBW
        sta RW
        LDAL MSEL
        clc
        adc #MS_SBT+10
        sta RY
        LDAL MSEY
        sta RH
        lda #0
        jmp yA_bev
; kleines Dreieck bei Y = A, X = 0 Spitze oben / 1 unten
ms_sbar:
        STAL MSET
        txa
        STAL MSEC
        lda #BLACK
        CALL setcolor
        lda #0
        STAL MSEI
@l:     LDAL MSEC               ; Breite 1,3,5 bzw. 5,3,1
        beq @u
        lda #2
        sec
        SBCL MSEI
        bra @w
@u:     LDAL MSEI
@w:     asl
        inc a
        sta RW
        lsr
        eor #$FFFF
        inc a
        clc
        adc #MS_SBX+5
        sta RX
        LDAL MSET
        clc
        ADCL MSEI
        sta RY
        lda #1
        sta RH
        CALL fillrect
        INCL MSEI
        cmp #3
        bcc @l
        rts
; Klick in die Leiste? C=1 wenn behandelt
ms_sbclick:
        lda #MS_SBX
        sta RX
        lda #MS_SBT
        sta RY
        lda #MS_SBW
        sta RW
        lda #MS_SBH
        sta RH
        CALL inrect
        bcs @in
        rts
@in:    CALL lmy
        sec
        sbc #MS_SBT
        STAL MSEP               ; y in der Leiste
        cmp #10
        bcs @n1
        lda #1                  ; Pfeil hoch
        bra @go
@n1:    cmp #MS_SBH-10
        bcc @n2
        lda #$FFFF              ; Pfeil runter
        bra @go
@n2:    jsr ms_sbgeo            ; ueber oder unter dem Daumen: Seite
        LDAL MSEL
        clc
        adc #10
        CMPL MSEP
        bcc @dn
        lda #MC_HL-1
        bra @go
@dn:    lda #$10000-(MC_HL-1)
@go:    jsr ms_scroll
        JSLF xf_sb_hold         ; 2.4.1: gedrueckt halten rollt weiter
        bcc *+5
        jmp ms_sbclick
        sec
        rts
; ---------- Smiley-Auswahl (2.2.1) ----------
; C=1 wenn die Auswahl in diesem Gespraech offen ist
ms_pkon:
        LDAL MSPK
        beq @n
        dec a
        CMPL MSCV
        bne @n
        sec
        rts
@n:     clc
        rts
MS_PKC = 10                     ; Spalten
MS_PKW = 21
MS_PKH = 26
ms_pkdraw:
        lda #0
        STAL MSEI
@l:     LDAL MSEI
        cmp #MS_NEMO
        bcs @r
        ldx #81
        CALL gmul
        STAL MSSM
        jsr ms_pkxy
        jsr ms_smd
        INCL MSEI
        bra @l
@r:     rts
; Feld MSEI -> SX / MSRY (linke obere Ecke des Bildchens)
ms_pkxy:
        LDAL MSEI               ; Zeile/Spalte ohne Division
        ldy #0
@d:     cmp #MS_PKC
        bcc @c
        sbc #MS_PKC
        iny
        bra @d
@c:     ldx #MS_PKW
        CALL gmul
        clc
        adc #WX+12
        sta SX
        tya
        ldx #MS_PKH
        CALL gmul
        clc
        adc #MC_HY+8
        STAL MSRY
        rts
; Klick in die Auswahl: Kuerzel ins Eingabefeld, Auswahl zu
ms_pkclick:
        CALL lmx
        sec
        sbc #WX+8
        bmi @zu
        ldx #MS_PKW
        CALL gdiv
        cmp #MS_PKC
        bcs @zu
        STAL MSEP               ; Spalte
        CALL lmy
        sec
        sbc #MC_HY+4
        bmi @zu
        ldx #MS_PKH
        CALL gdiv
        cmp #3
        bcs @zu
        ldx #MS_PKC
        CALL gmul
        clc
        ADCL MSEP
        cmp #MS_NEMO
        bcs @zu
        jsr ms_pkins
@zu:    lda #0
        STAL MSPK
        CALL redraw_win
        rts
; Kuerzel von Bildchen A (0..) ans Eingabefeld anhaengen
ms_pkins:
        STAL MSEI
        asl                     ; 5 Bytes je Eintrag
        asl
        clc
        ADCL MSEI
        STAL MSEI
        jsr ms_ipos             ; davor ein Leerzeichen, wenn noetig
        beq @k
        clc
        ADCL MSQIX
        tax
        LDALX MCI
        and #$00FF
        cmp #' '
        beq @k
        lda #' '
        jsr ms_iadd
@k:     LDAL MSEI
        tax
        LDALX ms_emk
        and #$00FF
        STAL MSEL
        lda #0
        STAL MSEY
@l:     LDAL MSEY
        CMPL MSEL
        bcs @r
        clc
        ADCL MSEI
        tax
        LDALX ms_emk+1
        and #$00FF
        jsr ms_iadd
        INCL MSEY
        bra @l
@r:     lda #' '
        jmp ms_iadd
; Zeichen A ans Eingabefeld von Platz MSCV
ms_iadd:
        and #$00FF
        STAL MSET
        jsr ms_ipos
        cmp #MC_IL-2
        bcs @x
        inc a
        STAL MSEC
        LDAL MSQIX
        tax
        LDAL MSEC
        sep #$20
        STALX MCI
        rep #$20
        LDAL MSQIX
        clc
        ADCL MSEC
        tax
        LDAL MSET
        sep #$20
        STALX MCI
        rep #$20
@x:     rts

xf_msc_click:
        lda MODE
        STAL MSCV
        jsr gf_click            ; 2.2.2: Datei senden
        bcc *+3
        rtl
        lda #2                  ; Smiley-Knopf: Auswahl auf/zu
        jsr ms_cbr
        CALL inrect
        bcc @k2
        jsr ms_pkon
        lda #0
        bcs @pz
        LDAL MSCV
        inc a
@pz:    STAL MSPK
        CALL redraw_win
        rtl
@k2:    jsr ms_pkon
        bcc @k3
        jsr ms_pkclick
        rtl
@k3:    jsr ms_sbclick
        bcc *+3
        rtl
        lda #0
        jsr ms_cbr
        CALL inrect
        bcc @n
        jsr ms_csend
        rtl
@n:     lda #1
        jsr ms_cbr
        CALL inrect
        bcc @r
        jsr ms_cnudge
@r:     rtl
xf_msc_key:
        lda MODE
        STAL MSCV
        jsr gf_key              ; 2.2.2: Dateiliste/Frage/Abbruch
        bcc *+3
        rtl
        lda KEYC
        cmp #$1B
        bne @k
        CALL close_win
        CALL redraw_all
        rtl
@k:     cmp #$0D
        bne @ku
        jsr ms_csend
        rtl
@ku:    cmp #$0B                ; Pfeil hoch: zurueckblaettern
        bne @kd
        lda #1
        jsr ms_scroll
        rtl
@kd:    cmp #$0A                ; Pfeil runter
        bne @bs
        lda #$FFFF
        jsr ms_scroll
        rtl
@bs:    cmp #$08
        beq @del
        cmp #$7F
        beq @del
        cmp #' '
        bcc @r
        cmp #$87                ; Umlaute der Schrift bis $86
        bcs @r
        pha
        jsr ms_ipos
        cmp #MC_IL-2
        bcs @x
        inc a
        STAL MSQT
        LDAL MSQIX
        tax
        LDAL MSQT
        sep #$20
        STALX MCI
        rep #$20
        LDAL MSQIX
        clc
        ADCL MSQT
        tax
        pla
        sep #$20
        STALX MCI
        rep #$20
        jsr ms_ctyp
        CALL redraw_win
@r:     rtl
@x:     pla
        rtl
@del:   jsr ms_ipos
        beq @r
        dec a
        STAL MSQT
        LDAL MSQIX
        tax
        LDAL MSQT
        sep #$20
        STALX MCI
        rep #$20
        CALL redraw_win
        rtl
; Kontakt von Platz MSCV -> A (C=1 keiner)
ms_ck:  LDAL MSCV
        asl
        tax
        LDALX MCC
        cmp #MS_MAXC
        rts
; Eingabe senden
ms_csend:
        LDAL MSCV               ; eigene Nachricht: wieder ganz nach unten
        asl
        tax
        lda #0
        STALX MCSC
        jsr ms_ck
        bcc *+3
        rts
        STAL MSRC
        jsr ms_ipos
        bne *+3
        rts
        lda #0                  ; PRIVMSG name :text
        STAL MSOL
        ldx #ms_s_priv
        jsr ms_ok
        LDAL MSRC
        jsr ms_onm
        lda #' '
        jsr ms_oc
        lda #':'
        jsr ms_oc
        jsr ms_ipos
        STAL MST3
        lda #0
        STAL MSQT
@c:     LDAL MSQT
        CMPL MST3
        bcs @e
        clc
        ADCL MSQIX
        tax
        LDALX MCI+1
        jsr ms_oc
        INCL MSQT
        bra @c
@e:     jsr ms_crlf
        jsr ms_send
        lda #$FFFF              ; in den eigenen Verlauf: "Ich sagt:" + Text
        jsr ms_hsays
        jsr ms_ipos             ; Eingabe nach MSL kopieren (fuer ms_htext)
        STAL MSTL
        lda #0
        STAL MSTS
        STAL MSQT
        STAL MSUL
@k:     LDAL MSQT
        CMPL MSTL
        bcs @h
        clc
        ADCL MSQIX
        tax
        LDALX MCI+1
        pha
        LDAL MSQT
        tax
        pla
        jsr ms_utf8             ; Schrift-Umlaut -> UTF-8 in MSL (wie empfangen)
        INCL MSQT
        bra @k
@h:     LDAL MSUL
        STAL MSTL
        lda #0
        STAL MSUL
        STAL MSTS
        jsr ms_htext
        LDAL MSQIX               ; Eingabe leeren
        tax
        lda #0
        sep #$20
        STALX MCI
        rep #$20
        CALL redraw_win
        rts
; Zeichen A nach MSL[MSUL] (Umlaute als C3 xx)
ms_utf8:
        and #$00FF
        cmp #$80
        bcc @a
        cmp #$87
        bcs @a
        sec
        sbc #$80
        tax
        LDALX msq_utf
        and #$00FF
        pha
        lda #$C3
        jsr @a
        pla
@a:     pha
        LDAL MSUL
        tax
        pla
        sep #$20
        STALX MSL
        rep #$20
        INCL MSUL
        rts
; Anstupsen
ms_cnudge:
        jsr ms_ck
        bcc *+3
        rts
        STAL MSRC
        lda #0
        STAL MSOL
        ldx #ms_s_priv
        jsr ms_ok
        LDAL MSRC
        jsr ms_onm
        ldx #ms_s_nudge
        jsr ms_ok
        jsr ms_crlf
        jsr ms_send
        lda #2
        STAL MSHK
        lda #0
        STAL MSHN
        ldx #ms_t_younud
        lda LANG
        beq *+5
        ldx #ms_t_younud_en
        jsr ms_hs
        jsr ms_hput
        jsr ms_shake
        rts
; beim Tippen: hoechstens alle 3 s "TYPING" an GS-Messenger-Kontakte
ms_ctyp:
        jsr ms_ck
        bcc *+3
        rts
        STAL MSRC
        asl
        tax
        LDALX MSCF
        and #MSF_GS
        bne *+3
        rts
        lda FRAMES
        sec
        SBCL MSTYS
        cmp #180
        bcs *+3
        rts
        lda FRAMES
        STAL MSTYS
        lda #0
        STAL MSOL
        ldx #ms_s_priv
        jsr ms_ok
        LDAL MSRC
        jsr ms_onm
        ldx #ms_s_typ
        jsr ms_ok
        jsr ms_crlf
        jmp ms_send

; ---------- Texte ----------
ms_t_gon: .byte 8,"Online ("
ms_t_gon_en: .byte 8,"Online ("
ms_t_goff: .byte 14,"Nicht online ("
ms_t_goff_en: .byte 12,"Not online ("
ms_t_bz: .byte 14," (Besch",$80,"ftigt)"
ms_t_bz_en: .byte 7," (Busy)"
ms_t_aw: .byte 11," (Abwesend)"
ms_t_aw_en: .byte 7," (Away)"
ms_t_son: .byte 8,"(Online)"
ms_t_son_en: .byte 8,"(Online)"
ms_t_sbz: .byte 13,"(Besch",$80,"ftigt)"
ms_t_sbz_en: .byte 6,"(Busy)"
ms_t_saw: .byte 10,"(Abwesend)"
ms_t_saw_en: .byte 6,"(Away)"
ms_t_off: .byte 18,"(nicht angemeldet)"
ms_t_off_en: .byte 15,"(Not signed in)"
ms_t_con: .byte 13,"Anmeldung ..."
ms_t_con_en: .byte 13,"Signing in..."
ms_t_st1: .byte 16,"Netzwerk startet"
ms_t_st1_en: .byte 16,"Starting network"
ms_t_st2: .byte 15,"Suche Server..."
ms_t_st2_en: .byte 16,"Finding server.."
ms_t_st3: .byte 12,"Verbinde ..."
ms_t_st3_en: .byte 13,"Connecting..."
ms_t_msg: .byte 9,"Nachricht"
ms_t_msg_en: .byte 7,"Message"
ms_t_out: .byte 8,"Abmelden"
ms_t_out_en: .byte 8,"Sign out"
ms_t_in: .byte 8,"Anmelden"
ms_t_in_en: .byte 7,"Sign in"
ms_t_name: .byte 16,"Ihr Anzeigename:"
ms_t_name_en: .byte 13,"Display name:"
ms_t_srv: .byte 23,"irc.libera.chat #gsos95"
ms_t_e0:     .byte 0
ms_t_e0_en:  .byte 0
ms_t_e1: .byte 20,"Keine Netzwerkkarte."
ms_t_e1_en: .byte 16,"No network card."
ms_t_e2: .byte 23,"Karte: nur 1 Verbindung"
ms_t_e2_en: .byte 20,"Card: one connection"
ms_t_e3: .byte 17,"Zu wenig Speicher"
ms_t_e3_en: .byte 17,"Not enough memory"
ms_t_e4: .byte 22,"Server nicht erreicht."
ms_t_e4_en: .byte 19,"Server not reached."
ms_t_e5: .byte 18,"Verbindung beendet"
ms_t_e5_en: .byte 16,"Connection lost."
ms_t_to: .byte 4,"An: "
ms_t_to_en: .byte 4,"To: "
ms_t_typ: .byte 31," schreibt gerade eine Nachricht"
ms_t_typ_en: .byte 21," is typing a message."
ms_t_last: .byte 30,"Letzte Nachricht empfangen um "
ms_t_last_en: .byte 25,"Last message received at "
ms_t_send: .byte 6,"Senden"
ms_t_send_en: .byte 4,"Send"
ms_t_nud: .byte 9,"Anstupsen"
ms_t_nud_en: .byte 5,"Nudge"
ms_t_younud: .byte 21,"Sie haben angestupst."
ms_t_younud_en: .byte 17,"You sent a nudge."
; ---------- Variablen ----------
MSON:   .res 2                  ; 0 aus, 1 verbindet, 2 verbunden
MSREG:  .res 2                  ; 1 = 001 erhalten
MSERR:  .res 2
MSST:   .res 2                  ; eigener Status 0..2
MSQB:    .res 2                  ; Pufferbank
MSH:    .res 4
MSDIP:  .res 4
MSSV:   .res 26
MSP0:   .res 4
MSGS:   .res 10
MSNK:   .res 18
MSNC:   .res 2
MSCN:   .res MS_MAXC*MS_NL
MSCF:   .res MS_MAXC*2
MSL:    .res 512
MSLL:   .res 2
MSO:    .res 512
MSOL:   .res 2
MSRP:   .res 2
MSRE:   .res 2
MSPF:   .res 2
MSQP:    .res 2
MSPE:   .res 2
MSPS:   .res 2
MSPL:   .res 2
MSCS:   .res 2
MSCL:   .res 2
MSTS:   .res 2
MSTL:   .res 2
MSQT:    .res 2
MST2:   .res 2
MST3:   .res 2
MSTX_:  .res 2
MSFI:   .res 2
MSDIRTY: .res 2
MSCI:   .res 2
MSCK:   .res 2
MSCV:   .res 2
MSHK:   .res 2
MSHN:   .res 2
MSHB:   .res MC_LL
MSHX:   .res 2
MSUL:   .res 2
MSQTO:   .res 2
MSTC:   .res 2
MSMC:   .res 2
MSMC2:  .res 2
MSRN:   .res 2
MSRW:   .res (MS_MAXC+2)*2
MSRI:   .res 2
MSRK:   .res 2
MSRY:   .res 2
MSRC:   .res 2
MSNON:  .res 2
MSNOFF: .res 2
MSSEL:  .res 2
MSTOP:  .res 2
MSCT:   .res 2
MSSX:   .res 2
MSSK:   .res 2
MSBLK:  .res 2
MSSTP:  .res 2
MSNERR: .res 2
MSSOCK: .res 2
MSSM:   .res 2
MSSY:   .res 2
MSSX2:  .res 2
MSQIX:   .res 2
MSTYS:  .res 2
MCRR:   .res 2
MCC:    .word $FFFF, $FFFF, $FFFF, $FFFF
MCTY:   .res MC_N*2
MCTM:   .res MC_N*2
MCIN:   .res MC_N*2
MCH:    .res MC_N*MC_HN*MC_LL
MCHC:   .res MC_N*2             ; belegte Verlaufszeilen (2.2.1)
MCSC:   .res MC_N*2             ; Bildlauf: Zeilen von unten (2.2.1)
MSPK:   .res 2                  ; Smiley-Auswahl offen (2.2.1)
MSEC:   .res 2
MSEP:   .res 2
MSEI:   .res 2
MSEL:   .res 2
MSEY:   .res 2
MSET:   .res 2
MSWB:   .res MC_LL
MCI:    .res MC_N*MC_IL
