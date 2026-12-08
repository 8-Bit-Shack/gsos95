; ================================================================
; GS/OS95 Ordnerfreigabe (Bank X6, Fensterart 47)
; Zeigt den Ordner, den der Webserver eines anderen IIgs freigibt, und
; kopiert Dateien mit Typ und Zusatztyp nach *:Downloads.
; Liste: GET /pfad/?gs95 -> "GSOS95-LISTE" LF, je Eintrag
;   Art (D/F) Typ(2) Zusatz(4) Laenge(8, hex) Leer Name LF
; Eintraege FRE: 64 zu 24 Bytes: Art, Typ, Zusatz(2), Laenge(4), Name(16)
; ================================================================
FRKIND = 47
FR_W   = 256
FR_H   = 156
FRN    = 64
FRL    = 24
FR_LY  = WY+30                  ; Liste
FR_LR  = 9                      ; Zeilen
FR_BY  = WY+FR_H-20

; ---------- oeffnen: Adresse in CHTO_ (aus der Netzwerkumgebung) ----------
xf_fr_open:
        lda #CHTO_
        jsr nb_pips
        bcs @r
        LDAL NBNEW
        STAL FRIP
        LDAL NBNEW+2
        STAL FRIP+2
        lda #0                  ; Pfad "/"
        STAL FRPL
        lda #FRKIND
        ldx #FR_W
        ldy #FR_H
        jsr x6_open
        jsr fr_load
@r:     rtl

; ---------- Verbindung zu Port 80 und Anfrage "GET /pfad/X HTTP/1.0" ----------
; A = 0: Liste (?gs95), 1: Datei FRSEL. C=1 Fehler
fr_req: STAL FRMODE
        LDAL FRIP
        sta DIP
        LDAL FRIP+2
        sta DIP+2
        lda #80
        sta DPORT
        stz NTLS
        stz NABORT
        JSLF xf_tcp_open
        bcc *+3
        rts
        lda NWB
        sta PSRC+2
        stz PSRC
        ldy #WB_REQ
        ldx #0
@g:     LDALX fr_get
        jsr ch_bput
        inx
        cpx #5
        bcc @g
        ldx #0                  ; Pfad
@p:     txa
        CMPL FRPL
        bcs @pe
        LDALX FRP
        jsr ch_bput
        inx
        bra @p
@pe:    LDAL FRMODE
        bne @f
        ldx #0                  ; "?gs95"
@q:     LDALX fr_q
        jsr ch_bput
        inx
        cpx #5
        bcc @q
        bra @h
@f:     LDAL FRSX               ; Dateiname
        tax
        LDALX FRE+8
        and #$00FF
        STAL FRT
        ldx #0
@n:     txa
        CMPL FRT
        bcs @h
        phx
        txa
        clc
        ADCL FRSX
        tax
        LDALX FRE+9
        plx
        jsr ch_bput
        inx
        bra @n
@h:     ldx #0
@hh:    LDALX fr_http
        jsr ch_bput
        inx
        cpx #15
        bcc @hh
        tya
        sec
        sbc #WB_REQ
        sta WCNT
        lda #WB_REQ
        sta WPTR
        JSLF xf_tcp_write
        rts
fr_get:  .byte "GET /"
fr_q:    .byte "?gs95"
fr_http: .byte " HTTP/1.0",13,10,13,10,13,10

; ================================================================
; Update (2.1.76): Ein Update-Server (tools/updateserver.py auf dem Mac)
; meldet sich in der Netzwerkumgebung und gibt einen Ordner frei mit
; "GSOS95" (das Programm) und "BUILD a.b.c" (Kennung, leer). Ist der Build
; neuer als dieser, gibt es den Knopf "Update": GSOS95 nach *:Downloads
; kopieren, *:SYSTEM:GSOS95 -> GSOS95.ALT, Downloads:GSOS95 -> SYSTEM:GSOS95.
; ================================================================
fr_upchk:
        lda #0
        STAL FRUP
        LDAL FRPL               ; nur im obersten Ordner
        beq *+3
        rts
        lda #$FFFF
        STAL FRUPI
        lda #0
        STAL FRUPV
        STAL FRI
@l:     LDAL FRI
        CMPL FRCNT
        bcc *+5
        jmp @e
        ldx #FRL
        CALL gmul
        STAL FRX
        tax
        LDALX FRE+8             ; Laenge des Namens
        and #$00FF
        cmp #6
        bne @b
        ldy #0                  ; "GSOS95"?
@g:     phx
        tyx
        LDALX fr_ugs
        plx
        and #$00FF
        STAL FRT2
        LDALX FRE+9
        and #$00FF
        CMPL FRT2
        bne @nx0
        inx
        iny
        cpy #6
        bcc @g
        LDAL FRI
        STAL FRUPI
        bra @nx
@nx0:   bra @nx
@b:     cmp #8                  ; "BUILD a.b.c"
        bcc @nx
        STAL FRT
        ldy #0
@p:     phx
        tyx
        LDALX fr_ubd
        plx
        and #$00FF
        STAL FRT2
        LDALX FRE+9
        and #$00FF
        CMPL FRT2
        bne @nx
        inx
        iny
        cpy #6
        bcc @p
        LDAL FRT                ; Rest -> FRUPV (Laengenbyte + Text)
        sec
        sbc #6
        STAL FRT
        sep #$20
        STAL FRUPV
        rep #$20
        ldy #0
@c:     tya
        CMPL FRT
        bcs @nx
        LDALX FRE+9
        phx
        tyx
        sep #$20
        STALX FRUPV+1
        rep #$20
        plx
        inx
        iny
        bra @c
@nx:    INCL FRI
        jmp @l
@e:     LDAL FRUPI              ; beides gefunden und neuer?
        cmp #$FFFF
        beq @r
        LDAL FRUPV
        and #$00FF
        beq @r
        lda #FRUPV
        jsr fr_vpar
        ldx #4
@cv:    LDALX FRV
        STALX FRV2
        dex
        dex
        bpl @cv
        lda #fr_mybuild
        jsr fr_vpar
        ldx #0                  ; FRV2 (Server) > FRV (dieser)?
@k:     LDALX FRV2
        CMPLX FRV
        bne @d
        inx
        inx
        cpx #6
        bcc @k
@r:     rts                     ; gleich
@d:     bcc @r                  ; aelter
        lda #1
        STAL FRUP
        lda #6
        STAL FRMSG
        rts
fr_ugs: .byte "GSOS95"
fr_ubd: .byte "BUILD "

; Zeichenkette A (Laengenbyte + "a.b.c", diese Bank) -> FRV, FRV+2, FRV+4
fr_vpar:
        jsr x6_kb
        lda #0
        STAL FRV
        STAL FRV+2
        STAL FRV+4
        lda [LP2]
        and #$00FF
        STAL FRT
        ldy #1
        ldx #0
@l:     tya
        dec a
        CMPL FRT
        bcs @r
        lda [LP2],y
        and #$00FF
        iny
        cmp #'.'
        bne @dg
        inx
        inx
        cpx #6
        bcc @l
        rts
@dg:    sec
        sbc #'0'
        bcc @l
        cmp #10
        bcs @l
        pha
        LDALX FRV               ; *10 + Ziffer
        asl
        STAL FRT2
        asl
        asl
        clc
        ADCL FRT2
        clc
        adc 1,s
        STALX FRV
        pla
        bra @l
@r:     rts

; Knopf Update: herunterladen und einsetzen
fr_upd: LDAL FRUPI
        STAL FRSELI
        jsr fr_copy             ; -> *:Downloads:GSOS95, FRMSG 4 = fertig
        LDAL FRMSG
        cmp #4
        bne @f
        lda #1                  ; altes .ALT weg (Fehler egal)
        STAL fr_upd1
        lda #fr_palt
        STAL fr_upd1+2
        phk
        phk
        pla
        and #$00FF
        STAL fr_upd1+4
        lda #$2002
        ldx #fr_upd1
        jsr fr_gsos
        lda #fr_psys            ; SYSTEM:GSOS95 -> GSOS95.ALT
        ldx #fr_palt
        jsr fr_chp
        bcs @f
        lda #fr_pdl             ; Downloads:GSOS95 -> SYSTEM:GSOS95
        ldx #fr_psys
        jsr fr_chp
        bcc @ok
        lda #fr_palt            ; zurueck
        ldx #fr_psys
        jsr fr_chp
@f:     lda #8
        bra @m
@ok:    lda #0
        STAL FRUP
        lda #7
@m:     STAL FRMSG
        CALL redraw_win
        rts
; ChangePath A -> X (Pfade in dieser Bank). C=1 Fehler
fr_chp: STAL fr_upd2+2
        txa
        STAL fr_upd2+6
        phk
        phk
        pla
        and #$00FF
        STAL fr_upd2+4
        STAL fr_upd2+8
        lda #2
        STAL fr_upd2
        lda #$2004
        ldx #fr_upd2
        jmp fr_gsos
fr_psys: .word 15
         .byte "*:SYSTEM:GSOS95"
fr_palt: .word 19
         .byte "*:SYSTEM:GSOS95.ALT"
fr_pdl:  .word 18
         .byte "*:Downloads:GSOS95"
fr_upd1: .res 8
fr_upd2: .res 12
FRUP:   .res 2
FRUPI:  .res 2
FRUPV:  .res 18
FRV:    .res 6
FRV2:   .res 6
FRT2:   .res 2

; ---------- Liste laden ----------
fr_load:
        lda #0
        STAL FRCNT
        STAL FRTOP
        STAL FRSELI
        lda #1                  ; "Lade ..."
        STAL FRMSG
        CALL redraw_win
        lda #0
        jsr fr_req
        bcs @e
        lda #WB_RAW             ; alles in den Rohpuffer
        sta WPTR
        lda #WB_RAW+$7000
        sta NLIM
        JSLF xf_tcp_readall
        php
        JSLF xf_tcp_close
        plp
        bcs @e
        jsr fr_parse
        bcs @e
        lda #0
        STAL FRMSG
        jsr fr_upchk            ; Update-Server? (Eintraege "BUILD x" + "GSOS95")
        CALL redraw_win
        rts
@e:     lda #2                  ; nicht erreichbar
        STAL FRMSG
        CALL redraw_win
        rts
; Antwort in NWB:WB_RAW..WPTR auswerten. C=1 keine Liste
fr_parse:
        lda NWB
        sta PSRC+2
        stz PSRC
        ldy #WB_RAW             ; Kopfende (Leerzeile) suchen
@hd:    cpy WPTR
        bcc *+5
        jmp @no
        lda [PSRC],y
        cmp #$0A0D
        bne @hn
        iny
        iny
        lda [PSRC],y
        cmp #$0A0D
        beq @hb
        dey
        dey
@hn:    iny
        bra @hd
@hb:    iny
        iny
        ldx #0                  ; "GSOS95-LISTE"
@m:     lda [PSRC],y
        and #$00FF
        STAL FRT
        LDALX fr_mag
        and #$00FF
        CMPL FRT
        beq *+5
        jmp @no
        iny
        inx
        cpx #12
        bcc @m
        iny                     ; LF
@ent:   cpy WPTR
        bcc *+5
        jmp @ok
        LDAL FRCNT
        cmp #FRN
        bcc *+5
        jmp @ok
        ldx #FRL
        CALL gmul
        STAL FRX
        lda [PSRC],y            ; Art
        and #$00FF
        cmp #'D'
        beq @k
        cmp #'F'
        beq @k
        jmp @ok
@k:     LDAL FRX
        tax
        lda [PSRC],y
        sep #$20
        STALX FRE
        rep #$20
        iny
        jsr fr_hx2              ; Typ
        LDAL FRX
        tax
        LDAL FRT2
        sep #$20
        STALX FRE+1
        rep #$20
        jsr fr_hx2              ; Zusatztyp
        xba
        STAL FRT3
        jsr fr_hx2
        ORAL FRT3
        pha
        LDAL FRX
        tax
        pla
        STALX FRE+2
        jsr fr_hx2              ; Laenge
        xba
        STAL FRT3
        jsr fr_hx2
        ORAL FRT3
        pha
        LDAL FRX
        tax
        pla
        STALX FRE+6
        jsr fr_hx2
        xba
        STAL FRT3
        jsr fr_hx2
        ORAL FRT3
        pha
        LDAL FRX
        tax
        pla
        STALX FRE+4
        iny                     ; Leerzeichen
        lda #0                  ; Name bis LF
        STAL FRT3
@nm:    cpy WPTR
        bcs @ne
        lda [PSRC],y
        and #$00FF
        iny
        cmp #$0A
        beq @ne
        cmp #$0D
        beq @nm
        pha
        LDAL FRT3
        cmp #15
        pla
        bcs @nm
        pha
        LDAL FRT3
        clc
        ADCL FRX
        tax
        pla
        sep #$20
        STALX FRE+9
        rep #$20
        INCL FRT3
        bra @nm
@ne:    LDAL FRX
        tax
        LDAL FRT3
        sep #$20
        STALX FRE+8
        rep #$20
        INCL FRCNT
        jmp @ent
@ok:    clc
        rts
@no:    sec
        rts
fr_mag: .byte "GSOS95-LISTE"
; zwei Hexziffern ab [PSRC],y -> A (und FRT2), Y += 2
fr_hx2: jsr @d
        asl
        asl
        asl
        asl
        sta TMP
        jsr @d
        ora TMP
        STAL FRT2
        rts
@d:     lda [PSRC],y
        and #$00FF
        iny
        cmp #'A'
        bcc @n
        and #$00DF
        sec
        sbc #'A'-10
        rts
@n:     sec
        sbc #'0'
        and #$000F
        rts

; ---------- Datei FRSELI nach *:Downloads kopieren ----------
fr_copy:
        LDAL FRSELI
        ldx #FRL
        CALL gmul
        STAL FRSX
        tax
        LDALX FRE
        and #$00FF
        cmp #'D'
        bne *+5
        jmp fr_enter
        jsr fr_mkpath           ; *:Downloads:NAME
        lda #3                  ; "Kopiere ..."
        STAL FRMSG
        lda #0
        STAL FRDONE
        STAL FRDONE+2
        CALL redraw_win
        jsr fr_create
        bcc *+5
        jmp @ef
        lda #1
        jsr fr_req
        bcc *+5
        jmp @en
        lda #1
        STAL FRHDR              ; Kopf noch nicht ueberlesen
@lp:    lda #WB_RAW
        sta WPTR
        lda #WB_RAW+$2000
        sta NLIM
        JSLF xf_tcp_poll
        php
        lda WPTR
        sec
        sbc #WB_RAW
        STAL FRN2
        beq @nd
        jsr fr_body             ; Kopf ueberspringen, Rest schreiben
@nd:    plp
        bcs @end                ; Verbindung zu
        JSLF xf_net_esc
        bcs @end
        bra @lp
@end:   JSLF xf_tcp_close
        jsr fr_close
        lda #4                  ; fertig
        STAL FRMSG
        CALL redraw_win
        rts
@en:    jsr fr_close
        lda #2
        STAL FRMSG
        CALL redraw_win
        rts
@ef:    lda #5                  ; Datei nicht anlegbar
        STAL FRMSG
        CALL redraw_win
        rts
; FRN2 Bytes ab WB_RAW: bei FRHDR erst bis zur Leerzeile ueberspringen
fr_body:
        ldy #WB_RAW
        LDAL FRHDR
        beq @w
        lda NWB
        sta PSRC+2
        stz PSRC
@h:     tya
        sec
        sbc #WB_RAW
        CMPL FRN2
        bcc *+5                  ; Kopf geht weiter (selten): naechstes Stueck
        jmp @x
        lda [PSRC],y
        cmp #$0A0D
        bne @hn
        iny
        iny
        lda [PSRC],y
        cmp #$0A0D
        beq @hb
        dey
        dey
@hn:    iny
        bra @h
@hb:    iny
        iny
        lda #0
        STAL FRHDR
@w:     tya                     ; schreiben: ab Y bis Ende
        sec
        sbc #WB_RAW
        STAL FRT
        LDAL FRN2
        sec
        SBCL FRT
        beq @x
        STAL FRT3
        tya
        STAL FRPB+4             ; Puffer in NWB
        lda NWB
        STAL FRPB+6
        lda #4
        STAL FRPB
        LDAL FRREF
        STAL FRPB+2
        LDAL FRT3
        STAL FRPB+8
        lda #0
        STAL FRPB+10
        lda #$2013              ; Write
        ldx #FRPB
        jsr fr_gsos
        clc
        LDAL FRDONE
        ADCL FRT3
        STAL FRDONE
        bcc @x
        INCL FRDONE+2
@x:     rts
; GS/OS-Aufruf mit Parameterblock X in dieser Bank (DB = Hauptbank)
fr_gsos:
        phb
        phk
        plb
        jsr x6_gsos
        plb
        rts
; Pfad "*:Downloads:NAME" -> FRPATH (Laengenwort)
fr_mkpath:
        ldx #0
@a:     LDALX fr_dl
        STALX FRPATH+2
        inx
        inx
        cpx #12
        bcc @a
        LDAL FRSX
        tax
        LDALX FRE+8
        and #$00FF
        STAL FRT
        ldy #0
@n:     tya
        CMPL FRT
        bcs @e
        phy
        tya
        clc
        ADCL FRSX
        tax
        LDALX FRE+9
        and #$00FF
        cmp #'/'                ; ProDOS-tauglich halten
        bne @c
        lda #'.'
@c:     pha
        tya
        clc
        adc #12
        tax
        pla
        sep #$20
        STALX FRPATH+2
        rep #$20
        ply
        iny
        bra @n
@e:     tya
        clc
        adc #12
        STAL FRPATH
        rts
fr_dl:  .byte "*:Downloads:"
; Ordner *:Downloads anlegen (Fehler egal), Datei mit Typ anlegen und oeffnen
fr_create:
        lda #11                 ; "*:Downloads"
        STAL FRDIR
        ldx #0
@d:     LDALX fr_dl
        STALX FRDIR+2
        inx
        inx
        cpx #12
        bcc @d
        lda #5                  ; Create Ordner
        STAL FRPB
        lda #$0D
        STAL FRPB+14
        lda #FRDIR
        STAL FRPB+2
        phk
        phk
        pla
        and #$00FF
        STAL FRPB+4
        lda #$C3
        STAL FRPB+6
        lda #$0F
        STAL FRPB+8
        lda #0
        STAL FRPB+10
        STAL FRPB+12
        lda #$2001
        ldx #FRPB
        jsr fr_gsos
        lda #1                  ; alte Datei weg
        STAL FRPB
        lda #FRPATH
        STAL FRPB+2
        phk
        phk
        pla
        and #$00FF
        STAL FRPB+4
        lda #$2002              ; Destroy
        ldx #FRPB
        jsr fr_gsos
        lda #4                  ; Create mit Typ/Zusatztyp
        STAL FRPB
        lda #0
        STAL FRPB+14
        lda #$C3
        STAL FRPB+6
        LDAL FRSX
        tax
        LDALX FRE+1
        and #$00FF
        STAL FRPB+8
        LDALX FRE+2
        STAL FRPB+10
        lda #0
        STAL FRPB+12
        lda #$2001
        ldx #FRPB
        jsr fr_gsos
        bcs @r
        lda #FRPATH             ; Open: refNum +2, Pfad +4
        STAL FRPB+4
        phk
        phk
        pla
        and #$00FF
        STAL FRPB+6
        lda #2
        STAL FRPB
        lda #$2010
        ldx #FRPB
        jsr fr_gsos
        bcs @r
        LDAL FRPB+2
        STAL FRREF
        clc
@r:     rts
fr_close:
        LDAL FRREF
        beq @r
        STAL FRPB+2
        lda #1
        STAL FRPB
        lda #$2014
        ldx #FRPB
        jsr fr_gsos
        lda #0
        STAL FRREF
@r:     rts

; ---------- Ordner wechseln ----------
fr_enter:                       ; FRSX: Ordner -> Pfad + Name + "/"
        LDAL FRSX
        tax
        LDALX FRE+8
        and #$00FF
        STAL FRT
        clc
        ADCL FRPL
        cmp #60
        bcs @r
        ldy #0
@n:     tya
        CMPL FRT
        bcs @e
        phy
        tya
        clc
        ADCL FRSX
        tax
        LDALX FRE+9
        pha
        LDAL FRPL
        tax
        pla
        sep #$20
        STALX FRP
        rep #$20
        INCL FRPL
        ply
        iny
        bra @n
@e:     LDAL FRPL
        tax
        lda #'/'
        sep #$20
        STALX FRP
        rep #$20
        INCL FRPL
        jmp fr_load
@r:     rts
fr_up:  LDAL FRPL               ; letzten Teil weg
        beq @r
        dec a
@l:     STAL FRPL
        beq @d
        dec a
        tax
        LDALX FRP
        and #$00FF
        cmp #'/'
        beq @d
        txa
        bra @l
@d:     jmp fr_load
@r:     rts

; ================= Fenster (DB = Hauptbank) =================
frw_title:
        lda #fr_ttl
        ldx #fr_ttl_en
        jmp t6_sl
frw_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #FR_W-4
        sta RW
        lda #FR_H-16
        sta RH
        lda #GRAY
        jsr x6_fill
        jsr t6_clr              ; Adresse und Pfad: "\\a.b.c.d/pfad/"
        lda #$5C
        jsr t6_ch
        lda #$5C
        jsr t6_ch
        ldx #0
@ip:    phx
        LDALX FRIP
        and #$00FF
        ldx #1
        jsr t6_num
        plx
        inx
        cpx #4
        bcs @ipe
        phx
        lda #'.'
        jsr t6_ch
        plx
        bra @ip
@ipe:   lda #'/'
        jsr t6_ch
        ldx #0
@pp:    txa
        CMPL FRPL
        bcs @pd
        phx
        LDALX FRP
        jsr t6_ch
        plx
        inx
        cpx #24
        bcc @pp
@pd:    lda #WX+6
        sta SX
        lda #WY+17
        sta SY
        jsr ch_blk
        lda #WX+6               ; Liste
        sta RX
        lda #FR_LY
        sta RY
        lda #FR_W-12
        sta RW
        lda #FR_LR*10+4
        sta RH
        lda #WHITE
        jsr x6_fill
        jsr ch_sunk
        lda #0
        STAL FRI
@r:     LDAL FRI
        cmp #FR_LR
        bcc *+5
        jmp @re
        clc
        ADCL FRTOP
        CMPL FRCNT
        bcc *+5
        jmp @re
        STAL FRJ
        ldx #FRL
        CALL gmul
        STAL FRX
        LDAL FRI                ; Zeile y
        ldx #10
        CALL gmul
        clc
        adc #FR_LY+2
        STAL FRY
        LDAL FRJ                ; Auswahl
        CMPL FRSELI
        bne @ns
        lda #WX+8
        sta RX
        LDAL FRY
        sta RY
        lda #FR_W-16
        sta RW
        lda #10
        sta RH
        lda #NAVY
        jsr x6_fill
@ns:    LDAL FRX                ; Symbol: Ordner oder Datei (klein)
        tax
        LDALX FRE
        and #$00FF
        cmp #'D'
        bne @fi
        lda #i_tfold
        bra @ic
@fi:    lda #i_medit
@ic:    sta SPR
        lda #WX+9
        sta SX
        LDAL FRY
        sta SY
        CALL blit4
        jsr t6_clr              ; Name
        LDAL FRX
        tax
        LDALX FRE+8
        and #$00FF
        STAL FRT
        ldy #0
@nc:    tya
        CMPL FRT
        bcs @nd
        phy
        tya
        clc
        ADCL FRX
        tax
        LDALX FRE+9
        jsr t6_ch
        ply
        iny
        bra @nc
@nd:    lda #WX+22
        sta SX
        LDAL FRY
        inc a
        sta SY
        jsr @col
        jsr t6_draw
        LDAL FRX                ; Groesse (Dateien)
        tax
        LDALX FRE
        and #$00FF
        cmp #'D'
        beq @nx
        jsr t6_clr
        LDAL FRX
        tax
        LDALX FRE+6
        bne @kb
        LDALX FRE+4
        cmp #10000
        bcs @kb
        ldx #0
        jsr t6_num
        lda #fr_tby
        ldx #fr_tby_en
        jsr t6_sl
        bra @sz
@kb:    LDALX FRE+4             ; KB
        xba
        and #$00FF
        lsr
        lsr
        STAL FRT
        LDALX FRE+6
        asl
        asl
        asl
        asl
        asl
        asl
        ORAL FRT
        ldx #0
        jsr t6_num
        lda #fr_tkb
        ldx #fr_tkb_en
        jsr t6_sl
@sz:    lda #WX+190
        sta SX
        LDAL FRY
        inc a
        sta SY
        jsr @col
        jsr t6_draw
@nx:    INCL FRI
        jmp @r
@col:   LDAL FRJ
        CMPL FRSELI
        bne @cb
        lda #WHITE
        bra @cs
@cb:    lda #BLACK
@cs:    CALL setcolor
        rts
@re:    jsr t6_clr              ; Zustandszeile
        LDAL FRMSG
        bne @mm
        LDAL FRCNT
        ldx #0
        jsr t6_num
        lda #fr_tn
        ldx #fr_tn_en
        jsr t6_sl
        bra @md
@mm:    asl
        tax
        lda LANG
        beq @de
        LDALX fr_mte-2
        bra @mt
@de:    LDALX fr_mt-2
@mt:    jsr t6_s
        LDAL FRMSG
        cmp #6                  ; Update verfuegbar: Build dazu
        bne @m4
        lda #FRUPV
        jsr t6_s
        bra @md
@m4:    cmp #4                  ; fertig: Bytes dazu
        bne @md
        LDAL FRDONE
        ldx #0
        jsr t6_num
        lda #fr_tby
        ldx #fr_tby_en
        jsr t6_sl
@md:    lda #WX+6
        sta SX
        lda #FR_BY-11
        sta SY
        LDAL FRMSG
        cmp #2
        beq @red
        cmp #5
        beq @red
        jsr ch_blk
        bra @bt
@red:   lda #7
        CALL setcolor
        jsr t6_draw
@bt:    lda #0                  ; Knoepfe "Nach oben", "Kopieren" (+ "Update")
        STAL FRI
@b:     LDAL FRI
        cmp #2
        bcc @b2
        bne @b1
        LDAL FRUP
        bne @b2
@b1:    rts
@b2:    LDAL FRI
        ldx #82
        CALL gmul
        clc
        adc #WX+6
        sta RX
        lda #FR_BY
        sta RY
        lda #78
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
        LDAL FRI
        asl
        tax
        lda LANG
        beq @bd
        LDALX fr_bte
        bra @bs
@bd:    LDALX fr_btt
@bs:    jsr t6_s
        lda RX
        clc
        adc #5
        sta SX
        lda #FR_BY+3
        sta SY
        jsr ch_blk
        INCL FRI
        bra @b
fr_mt:  .addr fr_tm1, fr_tm2, fr_tm3, fr_tm4, fr_tm5, fr_tm6, fr_tm7, fr_tm8
fr_mte: .addr fr_tm1_en, fr_tm2_en, fr_tm3_en, fr_tm4_en, fr_tm5_en, fr_tm6_en, fr_tm7_en, fr_tm8_en
fr_btt: .addr fr_tup, fr_tcopy, fr_tupd
fr_bte: .addr fr_tup_en, fr_tcopy_en, fr_tupd_en

; ---------- Klicks und Tasten ----------
frw_click:
        CALL lmy
        STAL FRT3
        cmp #FR_BY
        bcc @l
        CALL lmx                ; Knoepfe
        sec
        sbc #WX+6
        bcc @r
        ldx #82
        CALL gdiv
        cmp #2
        beq @u
        bcs @r
        cmp #0
        bne @c
        jmp fr_up
@c:     jmp fr_copy
@u:     LDAL FRUP
        beq @r
        jmp fr_upd
@r:     rts
@l:     LDAL FRT3               ; Liste
        sec
        sbc #FR_LY+2
        bcc @r
        ldx #10
        CALL gdiv
        cmp #FR_LR
        bcs @r
        clc
        ADCL FRTOP
        CMPL FRCNT
        bcs @r
        STAL FRT
        ora #$4F00              ; Doppelklick: oeffnen/kopieren
        JSLF xf_dblclick
        bcc @s
        jmp fr_copy
@s:     LDAL FRT
        STAL FRSELI
        CALL redraw_win
        rts
frw_key:
        lda EVREC+2
        and #$007F
        cmp #$1B
        bne @1
        CALL close_win
        CALL redraw_all
        rts
@1:     cmp #$0D
        bne @2
        jmp fr_copy
@2:     cmp #$08                ; Ruecktaste: nach oben
        bne @2u
        jmp fr_up
@2u:    cmp #'u'                ; U: Update (wenn angeboten)
        beq @2v
        cmp #'U'
        bne @3
@2v:    LDAL FRUP
        bne *+3
        rts
        jmp fr_upd
@3:     cmp #$0A                ; Pfeile: Auswahl
        bne @4
        LDAL FRSELI
        inc a
        CMPL FRCNT
        bcs @r
        bra @set
@4:     cmp #$0B
        bne @r
        LDAL FRSELI
        beq @r
        dec a
@set:   STAL FRSELI
        CMPL FRTOP              ; sichtbar halten
        bcs @t1
        STAL FRTOP
        bra @dr
@t1:    sec
        SBCL FRTOP
        cmp #FR_LR
        bcc @dr
        LDAL FRSELI
        sec
        sbc #FR_LR-1
        STAL FRTOP
@dr:    CALL redraw_win
@r:     rts

; ---------- Variablen ----------
FRE:    .res FRN*FRL
FRP:    .res 64
FRPATH: .res 64
FRDIR:  .res 16
FRPB:   .res 20
FRIP:   .res 4
FRDONE: .res 4
FRPL:   .res 2
FRCNT:  .res 2
FRTOP:  .res 2
FRSELI: .res 2
FRSX:   .res 2
FRMSG:  .res 2                  ; 0 Liste, 1 lade, 2 nicht erreichbar, 3 kopiere, 4 fertig, 5 Datei-Fehler
FRMODE: .res 2
FRHDR:  .res 2
FRREF:  .res 2
FRN2:   .res 2
FRX:    .res 2
FRY:    .res 2
FRI:    .res 2
FRJ:    .res 2
FRT:    .res 2
FRT3:   .res 2
