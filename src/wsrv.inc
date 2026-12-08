; ================================================================
; GS/OS95 Webserver (Bank X6, Fensterart 43)
; Uthernet II (Socket 2, 1 KB Puffer, $5800/$7800) oder Marinetti
; (TCPIPListenTCP/AcceptTCP), Port 80. Ordner frei waehlbar (Standard *:WEB,
; gemerkt in *:SYSTEM:GSOS95.WEBSRV zusammen mit dem Besucherzaehler).
; Die Anfrage wird ohne Warten gesammelt (jedes Bild, xf_ws_poll aus der
; Hauptschleife), die Antwort dann in einem Zug geschickt.
; Besondere Seiten: /status (Uhrzeit, Laufzeit, Abrufe, Speicher ...),
; /guestbook bzw. /gaestebuch (Eintraege per POST, in GUESTBOOK.TXT).
; In .HTM(L)-Dateien wird <!--#counter--> durch den Besucherzaehler und
; <!--#date--> durch Datum und Uhrzeit ersetzt (dann ohne Content-Length).
; Waehrend der Arbeit ist DB = diese Bank (Variablen absolut);
; Hauptbank-Werte werden vorher mit DB = Hauptbank geholt.
; ================================================================
WVKIND = 43
WV_W   = 224
WV_H   = 112
WVS    = $0600                  ; Register Socket 2
WVTX   = $5800
WVRX   = $7800
WVMASK = $03FF
WVRQM  = 1000                   ; Anfrage hoechstens so lang
WVLOGN = 5                      ; Zeilen im Protokoll
WVLOGL = 36

; ---------- Fenster oeffnen ----------
xf_ws_open:
        jsr wv_cfgload
        lda #WVKIND
        ldx #WV_W
        ldy #WV_H
        jsr x6_open
        rtl

; ---------- jedes Bild aus der Hauptschleife (DB = Hauptbank) ----------
xf_ws_poll:
        LDAL WVON
        bne @g
        rtl
@g:     LDAL WVMR              ; Marinetti
        bne @go
        lda NCARD               ; sonst nur mit der Uthernet II
        cmp #NC_W5100
        bne @off
        lda NSLOTX
        beq @off
        STAL WVLX
@go:    phb
        phk
        plb
        jsr wv_step
        lda WVDRAW
        plb
        cmp #0
        beq @r
        lda #0
        STAL WVDRAW
        lda WIN                 ; Fenster vorn: neu zeichnen
        cmp #WVKIND
        bne @r
        CALL redraw_win
@r:     rtl
@off:   lda #0
        STAL WVON
        rtl

; ---------- Schritt (DB = X6) ----------
wv_step:
        lda WVMR
        beq *+5
        jmp wm_step
        lda #SN_SR
        jsr wv_r8
        sta WVSR
        lda WVST
        bne @rd
        lda WVSR                ; warten auf eine Verbindung
        cmp #$14                ; LISTEN
        beq @r
        cmp #$17                ; ESTABLISHED
        beq @new
        jmp wv_listen           ; zu oder fremder Zustand: neu lauschen
@new:   lda #1
        sta WVST
        stz WVRL
        stz WVTO
@rd:    jsr wv_rsr
        cmp #0
        beq @em
        jsr wv_rx
        jsr wv_reqend
        bcc @r
        jsr wv_serve
        jmp wv_close
@em:    lda WVSR
        cmp #$17
        bne @cl
        inc WVTO                ; zu lange still: aufgeben
        lda WVTO
        cmp #2000
        bcs @cl
@r:     rts
@cl:    jmp wv_close

; ---------- W5100 (X = WVLX) ----------
wv_set: ldx WVLX
        sep #$20
        xba
        sta f:UIO+1,x
        xba
        sta f:UIO+2,x
        rep #$20
        rts
wv_put: sep #$20
        sta f:UIO+3,x
        rep #$20
        rts
wv_get: sep #$20
        lda f:UIO+3,x
        rep #$20
        and #$00FF
        rts
wv_r8:  clc
        adc #WVS
        jsr wv_set
        jmp wv_get
wv_w8:  clc                     ; Register A = WVV
        adc #WVS
        jsr wv_set
        lda WVV
        jmp wv_put
wv_r16: clc
        adc #WVS
        jsr wv_set
        jsr wv_get
        xba
        sta WVT
        jsr wv_get
        ora WVT
        rts
wv_w16: clc
        adc #WVS
        jsr wv_set
        lda WVV
        xba
        jsr wv_put
        lda WVV
        jmp wv_put
wv_cmd: sta WVV
        lda #SN_CR
        jsr wv_w8
        ldy #0
@w:     lda #SN_CR
        jsr wv_r8
        beq @r
        dey
        bne @w
@r:     rts
wv_rsr: lda #SN_RSR
        jsr wv_r16
        sta WVT2
        lda #SN_RSR
        jsr wv_r16
        cmp WVT2
        bne wv_rsr
        rts

; Socket oeffnen und auf Port 80 lauschen
wv_listen:
        lda #$10                ; CLOSE
        jsr wv_cmd
        lda #$01                ; TCP
        sta WVV
        lda #SN_MR
        jsr wv_w8
        lda #80
        sta WVV
        lda #SN_PORT
        jsr wv_w16
        lda #$01                ; OPEN
        jsr wv_cmd
        ldy #0
@w:     phy
        lda #SN_SR
        jsr wv_r8
        ply
        cmp #$13                ; INIT
        beq @l
        dey
        bne @w
        rts
@l:     lda #$02                ; LISTEN
        jsr wv_cmd
        stz WVST
        rts

; Verbindung beenden (danach neu lauschen)
wv_close:
        lda WVMR
        beq *+5
        jmp wm_cclose
        ldy #0                  ; erst alles abschicken lassen (sonst schneidet FIN ab)
@s:     phy
        lda #SN_FSR
        jsr wv_r16
        ply
        cmp #WVMASK+1
        bcs @d
        phy
        lda #SN_SR
        jsr wv_r8
        ply
        cmp #$17
        bne @d
        dey
        bne @s
@d:     lda #$08                ; DISCON
        jsr wv_cmd
        ldy #0
@w:     phy
        lda #SN_SR
        jsr wv_r8
        ply
        cmp #0
        beq @c
        dey
        bne @w
@c:     stz WVST
        jmp wv_listen

; Empfangenes an WVRQ anhaengen (Rest verwerfen)
wv_rx:  sta WVN
        lda #SN_RXRD
        jsr wv_r16
        sta WVRR
        and #WVMASK
        sta WVO
        clc
        adc #WVRX
        jsr wv_set
        ldy #0
@l:     cpy WVN
        bcs @e
        jsr wv_get
        ldx WVRL
        cpx #WVRQM
        bcs @sk
        sep #$20
        sta WVRQ,x
        rep #$20
        inc WVRL
@sk:    inc WVO
        lda WVO
        cmp #WVMASK+1
        bcc @n
        stz WVO
        lda #WVRX
        jsr wv_set
@n:     ldx WVLX
        iny
        bra @l
@e:     lda WVRR
        clc
        adc WVN
        sta WVV
        lda #SN_RXRD
        jsr wv_w16
        lda #$40                ; RECV
        jmp wv_cmd

; Kopf vollstaendig (Leerzeile)? C=1
wv_reqend:
        ldx #0
@l:     txa
        inc a
        inc a
        inc a
        cmp WVRL
        bcc @c
        lda WVRL                ; Puffer voll: so nehmen
        sta WVBODY
        cmp #WVRQM
        rts
@c:     lda WVRQ,x
        cmp #$0A0D
        bne @n
        lda WVRQ+2,x
        cmp #$0A0D
        beq @y
@n:     lda WVRQ,x
        cmp #$0A0A
        beq @y
        inx
        bra @l
@y:     lda WVRQ,x              ; Kopf zu Ende: Inhalt ab hier
        cmp #$0A0A
        bne @y4
        txa
        inc a
        inc a
        bra @y2
@y4:    txa
        clc
        adc #4
@y2:    sta WVBODY
        lda WVRQ                ; POST: Content-Length abwarten
        cmp #$4F50
        bne @ok
        jsr wv_clen
        clc
        adc WVBODY
        cmp #WVRQM
        bcc @c2
        lda #WVRQM
@c2:    cmp WVRL
        beq @ok
        bcc @ok
        clc
        rts
@ok:    sec
        rts
; Content-Length aus dem Kopf -> A (0 wenn keins)
wv_clen:
        ldx #0
@l:     cpx WVBODY
        bcc *+5
        jmp @z
        lda WVRQ,x
        ora #$2020
        cmp #$6F63              ; "co"
        bne @n
        ldy #0
@c:     lda WVRQ,x
        and #$00FF
        cmp #'A'
        bcc @c1
        cmp #'Z'+1
        bcs @c1
        ora #$20
@c1:    sep #$20
        cmp wv_kcl,y
        rep #$20
        bne @n
        inx
        iny
        cpy #15
        bcc @c
        stz WVT                 ; Zahl
@sp:    lda WVRQ,x
        and #$00FF
        cmp #' '
        bne @d
        inx
        bra @sp
@d:     sec
        sbc #'0'
        cmp #10
        bcs @e
        pha
        lda WVT
        asl
        sta WVT2
        asl
        asl
        clc
        adc WVT2
        sta WVT
        pla
        clc
        adc WVT
        sta WVT
        inx
        lda WVRQ,x
        and #$00FF
        bra @d
@e:     lda WVT
        rts
@n:     inx
        bra @l
@z:     lda #0
        rts
wv_kcl: .byte "content-length:"

; ---------- Senden: WVBL Bytes aus WVB ----------
wv_flush:
        lda WVBL
        bne @g
        rts
@g:     ldx WVFOUT              ; Gaestebuch: in die Datei
        beq @g0
        jmp wv_fwrite
@g0:    clc                     ; gesendete Bytes zaehlen
        adc WVBYT
        sta WVBYT
        bcc @g1
        inc WVBYT+2
@g1:    lda WVMR
        beq *+5
        jmp wm_flush
        ldy #0                  ; warten, bis Platz ist
@w:     phy
        lda #SN_FSR
        jsr wv_r16
        ply
        cmp WVBL
        bcs @go
        phy
        lda #SN_SR
        jsr wv_r8
        ply
        cmp #$17
        beq @wt
        cmp #$1C
        bne @ab
@wt:    dey
        bne @w
@ab:    lda #1                  ; Gegenstelle weg: abbrechen
        sta WVERR
        stz WVBL
        rts
@go:    lda #SN_TXWR
        jsr wv_r16
        sta WVRR
        and #WVMASK
        sta WVO
        clc
        adc #WVTX
        jsr wv_set
        ldy #0
@l:     cpy WVBL
        bcs @e
        lda WVB,y
        jsr wv_put
        inc WVO
        lda WVO
        cmp #WVMASK+1
        bcc @n
        stz WVO
        lda #WVTX
        jsr wv_set
@n:     iny
        bra @l
@e:     lda WVRR
        clc
        adc WVBL
        sta WVV
        lda #SN_TXWR
        jsr wv_w16
        lda #$20                ; SEND
        jsr wv_cmd
        stz WVBL
        rts

; Zeichen A ausgeben
wv_oc:  ldx WVBL
        sep #$20
        sta WVB,x
        rep #$20
        inc WVBL
        lda WVBL
        cmp #512
        bcc @r
        jsr wv_flush
@r:     rts
; Text an X (Laenge + Zeichen, diese Bank)
wv_os:  lda a:0,x
        and #$00FF
        sta WVSN
        inx
@l:     lda WVSN
        beq @r
        dec WVSN
        lda a:0,x
        and #$00FF
        phx
        jsr wv_oc
        plx
        inx
        bra @l
@r:     rts
; Zahl A dezimal
wv_onum:
        ldx #0
@d:     phx
        ldx #10
        jsr wv_div
        plx
        pha                     ; Rest
        inx
        lda WVQ
        bne @d
@o:     pla
        clc
        adc #'0'
        phx
        jsr wv_oc
        plx
        dex
        bne @o
        rts
; A / X -> WVQ, A = Rest
wv_div: stx WVT
        stz WVQ
@l:     cmp WVT
        bcc @r
        sec
        sbc WVT
        inc WVQ
        bra @l
@r:     rts
; Pfad der Anfrage (WVP, Laenge WVPL) ausgeben, HTML-sicher
wv_opath:
        ldx #0
@l:     cpx WVPL
        bcs @r
        lda WVP,x
        and #$00FF
        phx
        jsr wv_ohc
        plx
        inx
        bra @l
@r:     rts
wv_ohc: cmp #'<'
        beq @q
        cmp #'>'
        beq @q
        cmp #'&'
        beq @q
        jmp wv_oc
@q:     lda #'_'
        jmp wv_oc

; ---------- Anfrage beantworten ----------
wv_serve:
        stz WVERR
        stz WVBL
        stz WVHEAD
        lda WVRQ                ; "GET " oder "HEAD "
        cmp #$4547              ; "GE"
        bne @h
        lda WVRQ+2
        cmp #$2054              ; "T "
        bne @bad
        ldx #4
        bra @p
@h:     cmp #$4F50              ; "PO"
        bne @h2
        lda WVRQ+2
        cmp #$5453              ; "ST"
        bne @bad
        lda #3
        sta WVHEAD
        ldx #5
        bra @p
@h2:    cmp #$4548              ; "HE"
        bne @bad
        lda WVRQ+2
        cmp #$4441              ; "AD"
        bne @bad
        lda #1
        sta WVHEAD
        ldx #5
        bra @p
@bad:   lda #2                  ; andere Methode
        sta WVHEAD
        stz WVPL
        lda #501
        sta WVCODE
        jsr wv_err
        jmp wv_logit
@p:     jsr wv_path             ; Pfad nach WVP, GS/OS-Pfad nach WVFP
        bcs @nf
        jsr wv_special          ; /status, /guestbook
        bcc *+5
        jmp wv_logit
        lda WVHEAD              ; POST nur fuers Gaestebuch
        cmp #3
        bne @p2
        lda #501
        sta WVCODE
        jsr wv_err
        jmp wv_logit
@p2:    jsr wv_info
        bcs @nf
        lda WVSTO               ; Ordner?
        cmp #$0D
        beq @dir
        cmp #$0F
        beq @dir
        jsr wv_file
        jmp wv_logit
@dir:   lda WVPL                ; ohne "/" am Ende: weiterleiten
        dec a
        tax
        lda WVP,x
        and #$00FF
        cmp #'/'
        beq @d2
        lda #301
        sta WVCODE
        ldx #wv_h301
        jsr wv_os
        jsr wv_opath
        lda #'/'
        jsr wv_oc
        ldx #wv_hend
        jsr wv_os
        jsr wv_flush
        jmp wv_logit
@d2:    lda WVRAW               ; Liste fuer GS/OS95: immer die Liste
        bne @list
        jsr wv_index            ; INDEX.HTML im Ordner?
        bcs @list
        jsr wv_file
        jmp wv_logit
@list:  jsr wv_dirlist
        jmp wv_logit
@nf:    lda #404
        sta WVCODE
        jsr wv_err
        jmp wv_logit

; Fehlerseite (WVCODE 404 oder 501)
wv_err: ldx #wv_h404
        lda WVCODE
        cmp #404
        beq @k
        ldx #wv_h501
@k:     phx
        jsr wv_os
        ldx #wv_hhtml
        jsr wv_os
        plx
        lda WVHEAD
        cmp #1
        beq @f
        ldx #wv_e404
        lda WVCODE
        cmp #404
        beq @b
        ldx #wv_e501
@b:     jsr wv_os
        ldx #wv_foot
        jsr wv_os
@f:     jmp wv_flush

; Pfad ab X in WVRQ: %XX, ohne Abfrage; WVP (Laenge WVPL) und
; WVFP (GS/OS: Laengenwort + "*:WEB" + Teile mit ':'). C=1 ungueltig
wv_path:
        stz WVPL
        stz WVRAW
@l:     lda WVRQ,x
        and #$00FF
        cmp #' '+1
        bcc @e
        cmp #'?'
        bne @nq
        lda WVRQ+1,x            ; "?gs95": Liste fuer die Netzwerkumgebung
        ora #$2020
        cmp #$7367              ; "gs"
        bne @e
        lda WVRQ+3,x
        cmp #$3539              ; "95"
        bne @e
        inc WVRAW
        bra @e
@nq:
        cmp #'#'
        beq @e
        cmp #'%'
        bne @c
        lda WVRQ+1,x
        and #$00FF
        jsr wv_hex
        asl
        asl
        asl
        asl
        sta WVT
        lda WVRQ+2,x
        and #$00FF
        jsr wv_hex
        ora WVT
        inx
        inx
@c:     ldy WVPL
        cpy #60
        bcc *+5
        jmp @bad
        sep #$20
        sta WVP,y
        rep #$20
        inc WVPL
        inx
        bra @l
@e:     ldy WVPL                ; Ende markieren (Pruefung "/." liest dahinter)
        lda #0
        sep #$20
        sta WVP,y
        rep #$20
        lda WVPL
        bne *+5
        jmp @bad
        lda WVP
        and #$00FF
        cmp #'/'
        beq *+5
        jmp @bad
        jsr wv_rootfp           ; Ordner der Seiten
        ldx #0
@q:     cpx WVPL                ; Zeichen pruefen und '/' -> ':'
        bcs @ok
        lda WVP,x
        and #$00FF
        cmp #'/'
        bne @q1
        lda WVP+1,x             ; "//" und "/." verboten
        and #$00FF
        cmp #'/'
        beq @bad
        cmp #'.'
        beq @bad
        lda #':'
        bra @put
@q1:    cmp #'.'
        beq @put
        cmp #'0'
        bcc @bad
        cmp #'9'+1
        bcc @put
        and #$00DF
        cmp #'A'
        bcc @bad
        cmp #'Z'+1
        bcs @bad
        lda WVP,x               ; Buchstabe wie geschrieben
        and #$00FF
@put:   ldy WVFPL
        sep #$20
        sta WVFP,y
        rep #$20
        inc WVFPL
        inx
        bra @q
@ok:    ldy WVFPL               ; ':' am Ende weg
        lda WVFP-1,y
        and #$00FF
        cmp #':'
        bne @o2
        dec WVFPL
@o2:    clc
        rts
@bad:   sec
        rts
wv_hex: cmp #'A'
        bcc @d
        and #$00DF
        sec
        sbc #'A'-10
        and #$000F
        rts
@d:     and #$000F
        rts
; WVFP = Ordner der Seiten
wv_rootfp:
        ldx #0
@r:     lda WVROOT,x
        sta WVFPL,x
        inx
        inx
        cpx #WVRMAX+2
        bcc @r
        rts

; GetFileInfo WVFP -> WVSTO, WVTY, WVEOF. C=1 nicht da
wv_info:
        lda #10
        sta WVPB
        lda #WVFPL
        sta WVPB+2
        phk
        phk
        pla
        and #$00FF
        sta WVPB+4
        stz WVPB+32             ; optionList = 0
        stz WVPB+34
        lda #$2006
        ldx #WVPB
        jsr x6_gsos
        bcs @r
        lda WVPB+14
        sta WVSTO
        lda WVPB+8
        sta WVTY
        lda WVPB+36
        sta WVEOF
        lda WVPB+38
        sta WVEOF+2
        clc
@r:     rts

; Ordner: WVFP + ":INDEX.HTML" (oder .HTM) vorhanden? C=0 ja (WVFP zeigt darauf)
wv_index:
        lda WVFPL
        sta WVSV
        ldx #wv_ix1
        jsr wv_fpadd
        jsr wv_info
        bcc @r
        lda WVSV
        sta WVFPL
        ldx #wv_ix2
        jsr wv_fpadd
        jsr wv_info
        bcc @r
        lda WVSV
        sta WVFPL
        sec
@r:     rts
wv_fpadd:
        lda a:0,x
        and #$00FF
        sta WVSN
        inx
@l:     lda WVSN
        beq @r
        dec WVSN
        lda a:0,x
        ldy WVFPL
        sep #$20
        sta WVFP,y
        rep #$20
        inc WVFPL
        inx
        bra @l
@r:     rts
wv_ix1: .byte 11,":INDEX.HTML"
wv_ix2: .byte 10,":INDEX.HTM"

; Datei WVFP senden (Kopf, dann Inhalt in Stuecken)
wv_file:
        lda #200
        sta WVCODE
        ldx #wv_h200
        jsr wv_os
        jsr wv_ctype
        stx WVCT
        jsr wv_os
        stz WVSSI               ; HTML: <!--#counter--> usw. ersetzen
        stz WVVC
        lda WVCT
        cmp #wv_chtml
        bne @ln
        inc WVSSI
        bra @nl
@ln:    ldx #wv_hlen
        jsr wv_os
        lda WVEOF+2             ; Laenge (bis 65535, sonst ohne)
        bne @nl
        lda WVEOF
        jsr wv_onum
@nl:    ldx #wv_hend
        jsr wv_os
        lda WVHEAD
        beq wv_fbody
        jmp wv_flush
; Inhalt der Datei WVFP senden (WVSSI: Ersetzungen)
wv_fbody:
        lda #2                  ; Open
        sta WVPB
        lda #WVFPL
        sta WVPB+4
        phk
        phk
        pla
        and #$00FF
        sta WVPB+6
        lda #$2010
        ldx #WVPB
        jsr x6_gsos
        bcc @g
        jmp wv_flush
@g:     lda WVPB+2
        sta WVREF
        stz WVPN
@rd:    lda WVSSI
        bne @rs
        jsr wv_flush            ; Puffer leer, dann 512 Bytes lesen
@rs:    lda WVERR
        bne @cl
        lda #4                  ; Read
        sta WVPB
        lda WVREF
        sta WVPB+2
        lda #WVB
        ldx WVSSI
        beq @rb
        lda #WVIN
@rb:    sta WVPB+4
        phk
        phk
        pla
        and #$00FF
        sta WVPB+6
        lda #512
        sta WVPB+8
        stz WVPB+10
        stz WVPB+12
        lda #$2012
        ldx #WVPB
        jsr x6_gsos
        lda WVPB+12
        beq @cl
        ldx WVSSI
        bne @sp
        sta WVBL
        bra @rd
@sp:    jsr wv_ssi              ; WVIN Zeichen fuer Zeichen
        bra @rd
@cl:    lda WVSSI
        beq @c0
        jsr wv_ssiend
        jsr wv_flush
@c0:    stz WVBL
        lda #1                  ; Close
        sta WVPB
        lda WVREF
        sta WVPB+2
        lda #$2014
        ldx #WVPB
        jmp x6_gsos

; Inhaltstyp nach Endung bzw. Dateityp -> X
wv_ctype:
        ldy WVFPL               ; Endung suchen
@l:     dey
        bmi @nx
        lda WVFP,y
        and #$00FF
        cmp #':'
        beq @nx
        cmp #'.'
        bne @l
        iny
        lda WVFP,y
        ora #$2020
        sta WVT
        stz WVT2
        tya                     ; nur zwei Zeichen (".js")?
        inc a
        inc a
        cmp WVFPL
        bcs @t0
        lda WVFP+2,y
        and #$00FF
        ora #$0020
        sta WVT2
@t0:
        ldx #0
@t:     lda wv_ext,x
        beq @nx
        cmp WVT
        bne @tn
        lda wv_ext+2,x
        cmp WVT2
        bne @tn
        lda wv_ext+4,x
        tax
        rts
@tn:    txa
        clc
        adc #6
        tax
        bra @t
@nx:    ldx #wv_ctxt            ; Textdatei ohne Endung
        lda WVTY
        cmp #$04
        beq @r
        cmp #$B0
        beq @r
        ldx #wv_cbin
@r:     rts
; erste zwei Buchstaben, dritter Buchstabe, Typ
wv_ext: .byte "ht"
        .word 'm', wv_chtml
        .byte "tx"
        .word 't', wv_ctxt
        .byte "gi"
        .word 'f', wv_cgif
        .byte "jp"
        .word 'g', wv_cjpg
        .byte "jp"
        .word 'e', wv_cjpg
        .byte "pn"
        .word 'g', wv_cpng
        .byte "cs"
        .word 's', wv_ccss
        .byte "js"
        .word 0, wv_cjs
        .word 0

; Ordnerliste (WVFP ist der Ordner)
wv_dirlist:
        lda WVRAW
        beq *+5
        jmp wv_rawlist
        lda #200
        sta WVCODE
        ldx #wv_h200
        jsr wv_os
        ldx #wv_chtml
        jsr wv_os
        ldx #wv_hend
        jsr wv_os
        lda WVHEAD
        beq @g
        jmp wv_flush
@g:     ldx #wv_l1
        jsr wv_os
        jsr wv_opath
        ldx #wv_l2
        jsr wv_os
        jsr wv_opath
        ldx #wv_l3
        jsr wv_os
        lda WVPL                ; nicht oben: ".."
        cmp #2
        bcc @o
        ldx #wv_lup
        jsr wv_os
@o:     lda #2                  ; Open
        sta WVPB
        lda #WVFPL
        sta WVPB+4
        phk
        phk
        pla
        and #$00FF
        sta WVPB+6
        lda #$2010
        ldx #WVPB
        jsr x6_gsos
        bcs @end
        lda WVPB+2
        sta WVREF
        lda #255                ; Puffer fuer den Namen
        sta WVNM
@ent:   lda #8                  ; GetDirEntry
        sta WVPB
        lda WVREF
        sta WVPB+2
        stz WVPB+4
        lda #1
        sta WVPB+6
        sta WVPB+8
        lda #WVNM
        sta WVPB+10
        phk
        phk
        pla
        and #$00FF
        sta WVPB+12
        lda #$201C
        ldx #WVPB
        jsr x6_gsos
        bcs @cl
        lda WVERR
        bne @cl
        jsr wv_dent
        bra @ent
@cl:    lda #1
        sta WVPB
        lda WVREF
        sta WVPB+2
        lda #$2014
        ldx #WVPB
        jsr x6_gsos
@end:   ldx #wv_l4
        jsr wv_os
        ldx #wv_foot
        jsr wv_os
        jmp wv_flush
; Liste fuer die Freigabe (?gs95): "GSOS95-LISTE" LF, je Eintrag
;   Art (D/F), Typ (2 hex), Zusatztyp (4 hex), Laenge (8 hex), Leer, Name, LF
wv_rawlist:
        lda #200
        sta WVCODE
        ldx #wv_h200
        jsr wv_os
        ldx #wv_ctxt
        jsr wv_os
        ldx #wv_hend
        jsr wv_os
        lda WVHEAD
        beq @g
        jmp wv_flush
@g:     ldx #wv_rl0
        jsr wv_os
        lda #2                  ; Open
        sta WVPB
        lda #WVFPL
        sta WVPB+4
        phk
        phk
        pla
        and #$00FF
        sta WVPB+6
        lda #$2010
        ldx #WVPB
        jsr x6_gsos
        bcc *+5
        jmp @end
        lda WVPB+2
        sta WVREF
        lda #255
        sta WVNM
@ent:   lda #13                 ; GetDirEntry mit Zusatztyp
        sta WVPB
        lda WVREF
        sta WVPB+2
        stz WVPB+4
        lda #1
        sta WVPB+6
        sta WVPB+8
        lda #WVNM
        sta WVPB+10
        phk
        phk
        pla
        and #$00FF
        sta WVPB+12
        lda #$201C
        ldx #WVPB
        jsr x6_gsos
        bcs @cl
        lda WVERR
        bne @cl
        lda #'F'
        ldx WVPB+16
        cpx #$0F
        bne @k
        lda #'D'
@k:     jsr wv_oc
        lda WVPB+16
        jsr wv_ohx2
        lda WVPB+44
        xba
        jsr wv_ohx2
        lda WVPB+44
        jsr wv_ohx2
        lda WVPB+20
        xba
        jsr wv_ohx2
        lda WVPB+20
        jsr wv_ohx2
        lda WVPB+18
        xba
        jsr wv_ohx2
        lda WVPB+18
        jsr wv_ohx2
        lda #' '
        jsr wv_oc
        jsr wv_oname
        lda #$0A
        jsr wv_oc
        jmp @ent
@cl:    lda #1
        sta WVPB
        lda WVREF
        sta WVPB+2
        lda #$2014
        ldx #WVPB
        jsr x6_gsos
@end:   jmp wv_flush
; Byte A (unten) als zwei Hexziffern
wv_ohx2:
        and #$00FF
        pha
        lsr
        lsr
        lsr
        lsr
        jsr @d
        pla
        and #$000F
@d:     cmp #10
        bcc @n
        adc #6
@n:     adc #'0'
        jmp wv_oc
wv_rl0: .byte 13,"GSOS95-LISTE",$0A

; ein Eintrag: <a href="NAME">NAME</a>  Groesse
wv_dent:
        ldx #wv_la1
        jsr wv_os
        jsr wv_oname
        lda WVPB+16             ; Ordner: "/"
        cmp #$0F
        bne @f
        lda #'/'
        jsr wv_oc
@f:     ldx #wv_la2
        jsr wv_os
        jsr wv_oname
        lda WVPB+16
        cmp #$0F
        bne @f2
        lda #'/'
        jsr wv_oc
@f2:    ldx #wv_la3
        jsr wv_os
        lda #18                 ; auf eine Spalte auffuellen
        sec
        sbc WVNM+2
        bcc @sz
        beq @sz
        tay
@sp:    phy
        lda #' '
        jsr wv_oc
        ply
        dey
        bne @sp
@sz:    lda WVPB+16
        cmp #$0F
        beq @nl
        lda WVPB+20             ; Groesse
        bne @kb
        lda WVPB+18
        cmp #10000
        bcs @kb
        jsr wv_onum
        ldx #wv_lby
        jsr wv_os
        bra @nl
@kb:    lda WVPB+18             ; KB = Laenge / 1024
        xba
        and #$00FF
        lsr
        lsr
        sta WVT
        lda WVPB+20
        asl
        asl
        asl
        asl
        asl
        asl
        ora WVT
        jsr wv_onum
        ldx #wv_lkb
        jsr wv_os
@nl:    lda #$0A
        jmp wv_oc
wv_oname:
        ldx #0
@l:     cpx WVNM+2
        bcs @r
        lda WVNM+4,x
        and #$00FF
        phx
        jsr wv_oc
        plx
        inx
        bra @l
@r:     rts

; ---------- Protokoll ----------
wv_logit:
        inc WVCNT
        lda #1
        sta WVDRAW
        ldx #0                  ; Zeilen eins nach oben
@m:     sep #$20
        lda WVLOG+WVLOGL,x
        sta WVLOG,x
        rep #$20
        inx
        cpx #WVLOGL*(WVLOGN-1)
        bcc @m
        ldy #0                  ; neue Zeile: Methode Pfad Code
        lda WVHEAD
        beq @g
        ldx #wv_mhead
        cmp #1
        beq @mt
        ldx #wv_mpost
        cmp #3
        beq @mt
        ldx #wv_moth
        bra @mt
@g:     ldx #wv_mget
@mt:    lda a:0,x
        and #$00FF
        sta WVSN
        inx
@ml:    lda WVSN
        beq @pa
        dec WVSN
        lda a:0,x
        jsr wv_lc
        inx
        bra @ml
@pa:    ldx #0
@pl:    cpx WVPL
        bcs @cd
        cpy #WVLOGL-6
        bcs @cd
        lda WVP,x
        jsr wv_lc
        inx
        bra @pl
@cd:    lda #' '
        jsr wv_lc
        lda WVCODE
        ldx #100
        jsr wv_div
        pha
        lda WVQ
        ora #'0'
        jsr wv_lc
        pla
        ldx #10
        jsr wv_div
        pha
        lda WVQ
        ora #'0'
        jsr wv_lc
        pla
        ora #'0'
        jsr wv_lc
        tya
        sep #$20
        sta WVLOG+WVLOGL*(WVLOGN-1)
        rep #$20
        rts
; Zeichen A in die neue Zeile (Lage Y+1)
wv_lc:  phx
        tyx
        sep #$20
        sta WVLOG+WVLOGL*(WVLOGN-1)+1,x
        rep #$20
        plx
        iny
        rts

; ---------- Fenster (DB = Hauptbank) ----------
wsw_title:
        lda #wv_ttl
        ldx #wv_ttl_en
        jmp t6_sl
wsw_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #WV_W-4
        sta RW
        lda #WV_H-16
        sta RH
        lda #GRAY
        jsr x6_fill
        jsr t6_clr              ; Zeile 1: Status
        LDAL WVON
        beq @off
        LDAL WVMR
        bne @sm
        lda #wv_ton
        ldx #wv_ton_en
        bra @s1
@sm:    lda #wv_tonm
        ldx #wv_tonm_en
        bra @s1
@off:   LDAL WVMSG
        beq @o2
        cmp #1
        bne @o3
        lda #wv_tcard
        ldx #wv_tcard_en
        bra @s1
@o3:    lda #wv_tnet
        ldx #wv_tnet_en
        bra @s1
@o2:    lda #wv_toff
        ldx #wv_toff_en
@s1:    jsr t6_sl
        lda #WY+18
        jsr wsw_line
        jsr t6_clr              ; Zeile 2: Adresse
        lda #wv_tadr
        ldx #wv_tadr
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
@ipd:   lda #'/'
        jsr t6_ch
        lda #' '                ; Abrufe
        jsr t6_ch
        jsr t6_ch
        LDAL WVCNT
        ldx #1
        jsr t6_num
        lda #wv_treq
        ldx #wv_treq_en
        jsr t6_sl
        lda #WY+29
        jsr wsw_line
        jsr t6_clr              ; Zeile 3: Ordner (Klick: eingeben)
        lda #wv_tdir
        ldx #wv_tdir_en
        jsr t6_sl
        LDAL WVED
        beq @rt
        LDAL WVEB               ; Eingabe: hoechstens die letzten 28 Zeichen, Marke
        sec
        sbc #28
        bcs @et
        lda #0
@et:    tax
@ec:    txa
        CMPL WVEB
        bcs @ee
        phx
        LDALX WVEB+2
        jsr t6_ch
        plx
        inx
        bra @ec
@ee:    lda #'_'
        jsr t6_ch
        bra @rd
@rt:    ldx #0
@rc:    txa
        CMPL WVROOT
        bcs @rd
        cpx #30
        bcs @rd
        phx
        LDALX WVROOT+2
        jsr t6_ch
        plx
        inx
        bra @rc
@rd:    lda #WY+40
        jsr wsw_line
        lda #0                  ; Protokoll
        STAL WVI
@lg:    LDAL WVI
        cmp #WVLOGN
        bcs @bt
        ldx #WVLOGL
        CALL gmul
        tax
        jsr t6_clr
        LDALX WVLOG
        and #$00FF
        STAL WVSN
@lc:    LDAL WVSN
        beq @ld
        dec a
        STAL WVSN
        inx
        phx
        LDALX WVLOG
        jsr t6_ch
        plx
        bra @lc
@ld:    LDAL WVI
        asl
        asl
        asl
        clc
        adc #WY+54
        sta SY
        lda #WX+6
        sta SX
        lda #BLACK
        CALL setcolor
        jsr t6_draw
        LDAL WVI
        inc a
        STAL WVI
        bra @lg
@bt:    lda #WX+WV_W-70         ; Knopf
        sta RX
        lda #WY+WV_H-20
        sta RY
        lda #62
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
        LDAL WVON
        beq @st
        lda #wv_tstop
        ldx #wv_tstop_en
        bra @bl
@st:    lda #wv_tstart
        ldx #wv_tstart_en
@bl:    jsr t6_sl
        lda #WX+WV_W-64
        sta SX
        lda #WY+WV_H-17
        sta SY
        lda #BLACK
        CALL setcolor
        jmp t6_draw
wsw_line:
        sta SY
        lda #WX+6
        sta SX
        lda #BLACK
        CALL setcolor
        jmp t6_draw

; Klick: Knopf unten rechts schaltet, Ordnerzeile: Ordner eingeben
wsw_click:
        CALL lmy
        cmp #WY+38
        bcc @k
        cmp #WY+50
        bcs @k
        LDAL WVED
        bne @r
        lda #1                  ; Eingabe beginnt mit dem jetzigen Ordner
        STAL WVED
        ldx #WVRMAX
@c:     LDALX WVROOT
        STALX WVEB
        dex
        dex
        bpl @c
        CALL redraw_win
        rts
@k:     cmp #WY+WV_H-21
        bcc @r
        CALL lmx
        cmp #WX+WV_W-72
        bcc @r
        jmp wv_toggle
@r:     rts
; Taste: S oder Return schaltet, Esc schliesst
wsw_key:
        LDAL WVED
        beq @n
        jmp wv_edkey
@n:     lda EVREC+2
        and #$007F
        cmp #$1B
        bne @k
        CALL close_win
        CALL redraw_all
        rts
@k:     cmp #$0D
        beq wv_toggle
        and #$005F
        cmp #'S'
        beq wv_toggle
        rts

; Starten / Anhalten (DB = Hauptbank)
wv_toggle:
        LDAL WVON
        beq @on
        lda #0                  ; anhalten
        STAL WVON
        lda NSLOTX
        STAL WVLX
        phb
        phk
        plb
        jsr wv_cfgsave          ; Besucherzaehler merken
        lda WVMR
        beq @w5
        jsr wm_cclose           ; Marinetti: Verbindungen zu
        lda WVLI
        jsr wm_end
        stz WVLI
        stz WVMR
        bra @w6
@w5:    lda #$08                ; Uthernet II: Socket zu
        jsr wv_cmd
        lda #$10
        jsr wv_cmd
@w6:    plb
        CALL redraw_win
        rts
@on:    lda #0
        STAL WVMSG
        STAL WVST
        stz NABORT
        JSLF xf_net_start       ; Karte bereit (DHCP)
        bcs @nn
        lda NCARD
        cmp #NC_W5100
        beq @ok
        cmp #NC_MARI
        bne @oc
        phb                     ; Marinetti: anmelden und lauschen
        phk
        plb
        jsr wv_mkdir
        jsr wm_listen
        plb
        bcs @nn
        lda #1
        STAL WVMR
        bra @st
@oc:    lda #1                  ; andere Karte
        bra @m
@nn:    lda #2
@m:     STAL WVMSG
        CALL redraw_win
        rts
@ok:    lda NSLOTX
        STAL WVLX
        phb
        phk
        plb
        jsr wv_mkdir            ; *:WEB mit Beispielseite, falls es fehlt
        jsr wv_listen
        plb
@st:    phb
        phk
        plb
        stz WVT0                ; Startzeit, Zaehler
        stz WVT0+2
        stz WVBYT
        stz WVBYT+2
        stz WVCI
        jsr wv_ticks
        lda WVD
        sta WVT0
        lda WVD+2
        sta WVT0+2
        plb
        lda #1
        STAL WVON
        CALL redraw_win
        rts
; Taste bei der Ordner-Eingabe (DB = Hauptbank)
wv_edkey:
        lda EVREC+2
        and #$007F
        cmp #$1B                ; Esc: abbrechen
        bne @1
        lda #0
        STAL WVED
        bra @dr
@1:     cmp #$0D                ; Return: uebernehmen
        bne @2
        jmp wv_edok
@2:     cmp #$08                ; Loeschen
        beq @bs
        cmp #$7F
        bne @3
@bs:    LDAL WVEB
        beq @dr
        dec a
        STAL WVEB
        bra @dr
@3:     cmp #' '+1
        bcc @dr
        cmp #'/'                ; '/' wie ':'
        bne @4
        lda #':'
@4:     pha
        LDAL WVEB
        cmp #WVRMAX
        pla
        bcs @dr
        pha
        LDAL WVEB
        tax
        pla
        sep #$20
        STALX WVEB+2
        rep #$20
        LDAL WVEB
        inc a
        STAL WVEB
@dr:    CALL redraw_win
        rts
wv_edok:
        lda #0
        STAL WVED
        LDAL WVEB               ; leer: Standard *:WEB
        bne @c
        lda #5
        STAL WVEB
        lda #$3A2A              ; "*:WEB"
        STAL WVEB+2
        lda #$4557
        STAL WVEB+4
        lda #$0042
        STAL WVEB+6
@c:     LDAL WVEB               ; ':' am Ende weg
        tax
        dex
        LDALX WVEB+2
        and #$00FF
        cmp #':'
        bne @k
        txa
        beq @k
        STAL WVEB
@k:     ldx #WVRMAX
@cp:    LDALX WVEB
        STALX WVROOT
        dex
        dex
        bpl @cp
        phb
        phk
        plb
        jsr wv_cfgsave
        plb
        CALL redraw_win
        rts

; *:WEB anlegen und INDEX.HTML hineinschreiben (DB = X6)
wv_mkdir:
        jsr wv_rootfp
        jsr wv_info
        bcs @mk
        rts
@mk:    lda #5                  ; Create Ordner
        sta WVPB
        lda #WVFPL
        sta WVPB+2
        phk
        phk
        pla
        and #$00FF
        sta WVPB+4
        lda #$00C3
        sta WVPB+6
        lda #$000F
        sta WVPB+8
        stz WVPB+10
        stz WVPB+12
        lda #$000D
        sta WVPB+14
        lda #$2001
        ldx #WVPB
        jsr x6_gsos
        bcc @f
        rts
@f:     ldx #wv_ix1             ; Datei anlegen
        jsr wv_fpadd
        lda #4
        sta WVPB
        lda #$0004
        sta WVPB+8              ; TXT
        lda #$0001
        sta WVPB+14
        lda #$2001
        ldx #WVPB
        jsr x6_gsos
        lda #2                  ; Open
        sta WVPB
        lda #WVFPL
        sta WVPB+4
        phk
        phk
        pla
        and #$00FF
        sta WVPB+6
        lda #$2010
        ldx #WVPB
        jsr x6_gsos
        bcs @e
        lda WVPB+2
        sta WVREF
        lda #4                  ; Write
        sta WVPB
        lda WVREF
        sta WVPB+2
        lda #wv_sample
        sta WVPB+4
        phk
        phk
        pla
        and #$00FF
        sta WVPB+6
        lda #wv_sampe-wv_sample
        sta WVPB+8
        stz WVPB+10
        lda #$2013
        ldx #WVPB
        jsr x6_gsos
        lda #1
        sta WVPB
        lda #$2014
        ldx #WVPB
        jsr x6_gsos
@e:     rts

; ================================================================
; Webserver 2.0: besondere Seiten, Ersetzungen, Gaestebuch, Marinetti,
; Ordnerwahl
; ================================================================
; Text X (deutsch) bzw. Y (englisch) nach Sprache ausgeben
wv_osl: lda LANG
        beq @d
        tyx
@d:     jmp wv_os
; Kopf "200 OK" fuer HTML
wv_hok: lda #200
        sta WVCODE
        ldx #wv_h200
        jsr wv_os
        ldx #wv_chtml
        jsr wv_os
        ldx #wv_hend
        jmp wv_os
; Zahl A zweistellig
wv_o2:  cmp #10
        bcs @n
        pha
        lda #'0'
        jsr wv_oc
        pla
@n:     jmp wv_onum
; Zeichen A HTML-sicher (& < > ")
wv_oe:  and #$00FF
        cmp #'<'
        bne @1
        ldx #wv_elt
        jmp wv_os
@1:     cmp #'>'
        bne @2
        ldx #wv_egt
        jmp wv_os
@2:     cmp #'&'
        bne @3
        ldx #wv_eamp
        jmp wv_os
@3:     cmp #'"'
        bne @4
        ldx #wv_equot
        jmp wv_os
@4:     jmp wv_oc
wv_elt:   .byte 4,"&lt;"
wv_egt:   .byte 4,"&gt;"
wv_eamp:  .byte 5,"&amp;"
wv_equot: .byte 6,"&quot;"

; DB = Hauptbank (nach phb), fuer TOOL
wv_mdb: sep #$20
        LDAL MYBANK
        pha
        plb
        rep #$20
        rts

; ---------- Uhrzeit (ReadTimeHex) -> WVTM: Sek, Min, Std, Jahr, Tag, Monat ----------
wv_rtime:
        phb
        jsr wv_mdb
        pha
        pha
        pha
        pha
        TOOL $0D03
        pla
        STAL WVTM
        pla
        STAL WVTM+2
        pla
        STAL WVTM+4
        pla
        plb
        rts
; "TT.MM.JJJJ HH:MM:SS"
wv_odate:
        jsr wv_rtime
        lda WVTM+4
        and #$00FF
        inc a
        jsr wv_o2
        lda #'.'
        jsr wv_oc
        lda WVTM+5
        and #$00FF
        inc a
        jsr wv_o2
        lda #'.'
        jsr wv_oc
        lda WVTM+3
        and #$00FF
        clc
        adc #1900
        jsr wv_onum
        lda #' '
        jsr wv_oc
        lda WVTM+2
        and #$00FF
        jsr wv_o2
        lda #':'
        jsr wv_oc
        lda WVTM+1
        and #$00FF
        jsr wv_o2
        lda #':'
        jsr wv_oc
        lda WVTM
        and #$00FF
        jmp wv_o2
; Ticks seit dem Start -> WVD
wv_ticks:
        phb
        jsr wv_mdb
        pha
        pha
        TOOL $2503
        pla
        STAL WVD
        pla
        STAL WVD+2
        plb
        lda WVD
        sec
        sbc WVT0
        sta WVD
        lda WVD+2
        sbc WVT0+2
        sta WVD+2
        rts
; WVD (32 Bit) / A -> WVD, Rest A
wv_d32: sta WVT
        stz WVT2
        ldx #32
@l:     asl WVD
        rol WVD+2
        rol WVT2
        lda WVT2
        cmp WVT
        bcc @n
        sbc WVT
        sta WVT2
        inc WVD
@n:     dex
        bne @l
        lda WVT2
        rts
; WVD Bytes -> KB ausgeben
wv_okb: lda #1024
        jsr wv_d32
        lda WVD
        jsr wv_onum
        ldx #wv_lkb
        jmp wv_os

; ---------- /status, /guestbook? C=1 erledigt ----------
wv_special:
        ldx #wv_pst
        jsr wv_pis
        bcc @g
        jsr wv_status
        sec
        rts
@g:     ldx #wv_pgb
        jsr wv_pis
        bcs @gb
        ldx #wv_pgb2
        jsr wv_pis
        bcc @no
@gb:    jsr wv_gbook
        sec
        rts
@no:    clc
        rts
; Pfad WVP gleich Text X (klein)? C=1
wv_pis: lda a:0,x
        and #$00FF
        cmp WVPL
        bne @n
        sta WVSN
        ldy #0
@l:     cpy WVSN
        bcs @y
        lda WVP,y
        and #$00FF
        cmp #'A'
        bcc @c
        cmp #'Z'+1
        bcs @c
        ora #$20
@c:     sta WVT
        lda a:1,x
        and #$00FF
        cmp WVT
        bne @n
        inx
        iny
        bra @l
@y:     sec
        rts
@n:     clc
        rts
wv_pst:  .byte 7,"/status"
wv_pgb:  .byte 10,"/guestbook"
wv_pgb2: .byte 11,"/gaestebuch"

; ---------- Statusseite ----------
wv_status:
        jsr wv_hok
        lda WVHEAD
        cmp #1
        bne @g
        jmp wv_flush
@g:     ldx #wv_s1
        jsr wv_os
        ldx #wv_s1d
        ldy #wv_s1e
        jsr wv_osl
        ldx #wv_s2
        jsr wv_os
        ldx #wv_s1d
        ldy #wv_s1e
        jsr wv_osl
        ldx #wv_s3
        jsr wv_os
        ldx #wv_r1d             ; Uhrzeit
        ldy #wv_r1e
        jsr wv_row0
        jsr wv_odate
        ldx #wv_r2d             ; Laufzeit H:MM:SS
        ldy #wv_r2e
        jsr wv_row
        jsr wv_ticks
        lda #60
        jsr wv_d32
        lda #3600
        jsr wv_d32
        pha                     ; Rest: Sekunden der Stunde
        lda WVD
        jsr wv_onum
        lda #':'
        jsr wv_oc
        pla
        ldx #60
        jsr wv_div
        pha
        lda WVQ
        jsr wv_o2
        lda #':'
        jsr wv_oc
        pla
        jsr wv_o2
        ldx #wv_r3d             ; Abrufe
        ldy #wv_r3e
        jsr wv_row
        lda WVCNT
        inc a
        jsr wv_onum
        ldx #wv_r4d             ; Besucher
        ldy #wv_r4e
        jsr wv_row
        lda WVVIS
        jsr wv_onum
        ldx #wv_r5d             ; gesendet
        ldy #wv_r5e
        jsr wv_row
        lda WVBYT
        sta WVD
        lda WVBYT+2
        sta WVD+2
        jsr wv_okb
        ldx #wv_r6d             ; freier Speicher
        ldy #wv_r6e
        jsr wv_row
        phb
        jsr wv_mdb
        pha
        pha
        TOOL $1B02              ; FreeMem
        pla
        STAL WVD
        pla
        STAL WVD+2
        plb
        jsr wv_okb
        ldx #wv_r7d             ; Ordner
        ldy #wv_r7e
        jsr wv_row
        ldx #0
@o:     cpx WVROOT
        bcs @od
        lda WVROOT+2,x
        phx
        jsr wv_oe
        plx
        inx
        bra @o
@od:    ldx #wv_r8d             ; Netz
        ldy #wv_r8e
        jsr wv_row
        ldx #wv_nu2
        lda WVMR
        beq @n
        ldx #wv_nmar
@n:     jsr wv_os
        ldx #wv_s4
        jsr wv_os
        ldx #wv_foot
        jsr wv_os
        jmp wv_flush
; Tabellenzeile: Name X/Y, dann Wert
wv_row0:
        phy
        phx
        ldx #wv_tr0
        bra wv_rw
wv_row: phy
        phx
        ldx #wv_tr1
wv_rw:  jsr wv_os
        plx
        ply
        jsr wv_osl
        ldx #wv_tr2
        jmp wv_os
wv_s1:  .byte 28,"<html><head><title>GS/OS95: "
wv_s2:  .byte 22,"</title></head><body>",10
wv_s3:  .byte 23,"</h1>",10,"<table border=1>",10
wv_s4:  .byte 20,"</td></tr>",10,"</table>",10
wv_tr0: .byte 8,"<tr><td>"
wv_s1d: .byte 13,"Server-Status"
wv_s1e: .byte 13,"Server status"
wv_tr1: .byte 19,"</td></tr>",10,"<tr><td>"
wv_tr2: .byte 9,"</td><td>"
wv_r1d: .byte 7,"Uhrzeit"
wv_r1e: .byte 4,"Time"
wv_r2d: .byte 8,"Laufzeit"
wv_r2e: .byte 6,"Uptime"
wv_r3d: .byte 6,"Abrufe"
wv_r3e: .byte 8,"Requests"
wv_r4d: .byte 8,"Besucher"
wv_r4e: .byte 8,"Visitors"
wv_r5d: .byte 8,"Gesendet"
wv_r5e: .byte 4,"Sent"
wv_r6d: .byte 15,"Freier Speicher"
wv_r6e: .byte 11,"Free memory"
wv_r7d: .byte 6,"Ordner"
wv_r7e: .byte 6,"Folder"
wv_r8d: .byte 4,"Netz"
wv_r8e: .byte 7,"Network"
wv_nu2:  .byte 11,"Uthernet II"
wv_nmar: .byte 9,"Marinetti"

; ---------- Ersetzungen in HTML-Dateien ----------
; Zeichen aus WVIN (WVPB+12 Stueck) pruefen: Muster beginnen mit "<!--#"
wv_ssi: sta WVSSN
        ldy #0
@l:     cpy WVSSN
        bcs @r
        lda WVIN,y
        and #$00FF
        phy
        jsr wv_sch
        ply
        iny
        bra @l
@r:     rts
wv_sch: ldx WVPN                ; an die angefangenen anhaengen
        sep #$20
        sta WVPD,x
        rep #$20
        inc WVPN
        ldx #wv_m1              ; passt es noch zu einem Muster?
        jsr wv_spre
        bcs @m1
        ldx #wv_m2
        jsr wv_spre
        bcs @m2
        lda WVPN                ; nein: alles ausser einem neuen '<' ausgeben
        dec a
        tax
        lda WVPD,x
        and #$00FF
        cmp #'<'
        bne @all
        stx WVPN
        jsr wv_spout
        lda #'<'
        sta WVPD
        lda #1
        sta WVPN
        rts
@all:   jsr wv_spout
        stz WVPN
        rts
@m1:    bne @r                  ; Muster 1 ganz: Zaehler
        stz WVPN
        lda WVVC
        bne @v
        inc WVVIS
        inc WVVC
@v:     lda WVVIS
        jmp wv_onum
@m2:    bne @r                  ; Muster 2 ganz: Datum
        stz WVPN
        jmp wv_odate
@r:     rts
; WVPD (WVPN) Anfang von Muster X? C=1 (Z=1: ganz)
wv_spre:
        lda a:0,x
        and #$00FF
        cmp WVPN
        bcc @n
        sta WVT
        ldy #0
@l:     cpy WVPN
        bcs @y
        lda WVPD,y
        eor a:1,x
        and #$00FF
        bne @n
        inx
        iny
        bra @l
@y:     lda WVT
        cmp WVPN
        sec
        rts
@n:     clc
        rts
; die ersten WVPN Zeichen von WVPD ausgeben
wv_spout:
        ldx #0
@l:     cpx WVPN
        bcs @r
        lda WVPD,x
        and #$00FF
        phx
        jsr wv_oc
        plx
        inx
        bra @l
@r:     rts
wv_ssiend:
        jmp wv_spout
wv_m1:  .byte 15,"<!--#counter-->"
wv_m2:  .byte 12,"<!--#date-->"

; ---------- Gaestebuch ----------
wv_gbook:
        lda WVHEAD
        cmp #3
        bne @sh
        jsr wv_gbpost
@sh:    jsr wv_hok
        lda WVHEAD
        cmp #1
        bne @g
        jmp wv_flush
@g:     ldx #wv_s1
        jsr wv_os
        ldx #wv_gtd
        ldy #wv_gte
        jsr wv_osl
        ldx #wv_s2
        jsr wv_os
        ldx #wv_gh1
        jsr wv_os
        ldx #wv_gtd
        ldy #wv_gte
        jsr wv_osl
        ldx #wv_gf1
        jsr wv_os
        ldx #wv_gf2d
        ldy #wv_gf2e
        jsr wv_osl
        ldx #wv_gf3
        jsr wv_os
        jsr wv_gbfp             ; Eintraege
        jsr wv_info
        bcs @leer
        stz WVSSI
        jsr wv_fbody
        lda WVERR
        bne @r
        bra @f
@leer:  ldx #wv_g0d
        ldy #wv_g0e
        jsr wv_osl
@f:     ldx #wv_foot
        jsr wv_os
        jmp wv_flush
@r:     rts
; WVFP = Ordner + ":GUESTBOOK.TXT"
wv_gbfp:
        jsr wv_rootfp
        ldx #wv_gfn
        jmp wv_fpadd
wv_gfn:  .byte 14,":GUESTBOOK.TXT"
wv_gtd:  .byte 14,"G&auml;stebuch"
wv_gte:  .byte 9,"Guestbook"
wv_gh1:  .byte 4,"<h1>"
wv_gf1:  .byte 130,"</h1>",10,"<form method=post action=",34,"/guestbook",34,">Name: <input name=name size=24><br>",10,"<textarea name=text rows=4 cols=40></textarea><br>"
wv_gf2d: .byte 35,"<input type=submit value=Eintragen>"
wv_gf2e: .byte 30,"<input type=submit value=Sign>"
wv_gf3:  .byte 12,"</form><hr>",10
wv_g0d:  .byte 32,"<p>Noch keine Eintr&auml;ge.</p>"
wv_g0e:  .byte 18,"<p>No entries.</p>"

; Eintrag aus dem Formular (name=, text=) an GUESTBOOK.TXT anhaengen
wv_gbpost:
        ldx #wv_kname
        lda #30
        jsr wv_fget
        ldx #0                  ; Name -> WVGN
@n:     lda WVFV,x
        sta WVGN,x
        inx
        inx
        cpx #34
        bcc @n
        ldx #wv_ktext
        lda #300
        jsr wv_fget
        lda WVFV
        bne *+3
        rts
        jsr wv_gbfp             ; Datei anlegen (Fehler egal), oeffnen, ans Ende
        lda #3
        sta WVPB
        lda #WVFPL
        sta WVPB+2
        phk
        phk
        pla
        and #$00FF
        sta WVPB+4
        lda #$00C3
        sta WVPB+6
        lda #$0004
        sta WVPB+8
        stz WVPB+10
        lda #$2001
        ldx #WVPB
        jsr x6_gsos
        lda #2
        sta WVPB
        lda #WVFPL
        sta WVPB+4
        phk
        phk
        pla
        and #$00FF
        sta WVPB+6
        lda #$2010
        ldx #WVPB
        jsr x6_gsos
        bcc *+3
        rts
        lda WVPB+2
        sta WVREF2
        lda #2                  ; GetEOF
        sta WVPB
        lda WVREF2
        sta WVPB+2
        lda #$2019
        ldx #WVPB
        jsr x6_gsos
        lda WVPB+6
        sta WVPB+8
        lda WVPB+4
        sta WVPB+6
        lda #3                  ; SetMark auf das Ende
        sta WVPB
        lda WVREF2
        sta WVPB+2
        stz WVPB+4
        lda #$2016
        ldx #WVPB
        jsr x6_gsos
        lda #1                  ; ab jetzt schreibt wv_flush in die Datei
        sta WVFOUT
        ldx #wv_ge1
        jsr wv_os
        ldx #0
@on:    cpx WVGN
        bcs @od
        lda WVGN+2,x
        phx
        jsr wv_oe
        plx
        inx
        bra @on
@od:    ldx #wv_ge2
        jsr wv_os
        jsr wv_odate
        ldx #wv_ge3
        jsr wv_os
        ldx #0
@ot:    cpx WVFV
        bcs @ote
        lda WVFV+2,x
        and #$00FF
        cmp #13
        beq @cr
        cmp #10
        beq @nx
        phx
        jsr wv_oe
        plx
        bra @nx
@cr:    phx
        ldx #wv_gbr
        jsr wv_os
        plx
@nx:    inx
        bra @ot
@ote:   ldx #wv_ge4
        jsr wv_os
        jsr wv_flush
        stz WVFOUT
        lda #1
        sta WVPB
        lda WVREF2
        sta WVPB+2
        lda #$2014
        ldx #WVPB
        jmp x6_gsos
wv_kname: .byte 5,"name="
wv_ktext: .byte 5,"text="
wv_ge1:   .byte 6,"<p><b>"
wv_ge2:   .byte 13,"</b> <small>("
wv_ge3:   .byte 13,")</small><br>"
wv_ge4:   .byte 5,"</p>",13
wv_gbr:   .byte 4,"<br>"
; Puffer WVB (WVBL) in die Datei WVREF2 schreiben
wv_fwrite:
        lda #4
        sta WVPB
        lda WVREF2
        sta WVPB+2
        lda #WVB
        sta WVPB+4
        phk
        phk
        pla
        and #$00FF
        sta WVPB+6
        lda WVBL
        sta WVPB+8
        stz WVPB+10
        lda #$2013
        ldx #WVPB
        jsr x6_gsos
        stz WVBL
        rts
; Feld X (z. B. "name=") aus dem Inhalt WVBODY..WVRL, hoechstens A Zeichen,
; dekodiert (+, %XX) -> WVFV (Laengenwort + Text)
wv_fget:
        sta WVT2
        stz WVFV
        stx WVSV
        ldy WVBODY
@s:     cpy WVRL                ; Feldanfang: am Inhaltsanfang oder nach '&'
        bcc *+3
        rts
        ldx WVSV
        lda a:0,x
        and #$00FF
        sta WVSN
        phy
@c:     lda WVSN
        beq @hit
        lda WVRQ,y
        eor a:1,x
        and #$00FF
        bne @no
        inx
        iny
        dec WVSN
        bra @c
@no:    ply
@sk:    lda WVRQ,y              ; bis hinter das naechste '&'
        and #$00FF
        iny
        cmp #'&'
        beq @s
        cpy WVRL
        bcc @sk
        rts
@hit:   pla
@v:     cpy WVRL
        bcs @e
        lda WVRQ,y
        and #$00FF
        cmp #'&'
        beq @e
        cmp #'+'
        bne @p
        lda #' '
        bra @put
@p:     cmp #'%'
        bne @put
        lda WVRQ+1,y
        and #$00FF
        jsr wv_hex
        asl
        asl
        asl
        asl
        sta WVT
        lda WVRQ+2,y
        and #$00FF
        jsr wv_hex
        ora WVT
        iny
        iny
@put:   ldx WVFV
        cpx WVT2
        bcs @nx
        sep #$20
        sta WVFV+2,x
        rep #$20
        inc WVFV
@nx:    iny
        bra @v
@e:     rts

; ---------- Marinetti ----------
; Server anmelden: Login, Port 80, Listen. C=1 Fehler
wm_listen:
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
        STAL WVLI
        pha
        pea 80
        TOOL $3736              ; TCPIPSetSourcePort
        pha
        LDAL WVLI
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
; Verbindung A schliessen und abmelden
wm_end: STAL WVT3
        phb
        jsr wv_mdb
        pha
        LDAL WVT3
        pha
        TOOL $2F36              ; TCPIPCloseTCP
        pla
        LDAL WVT3
        pha
        TOOL $2436              ; TCPIPLogout
        plb
        rts
wm_poll:
        phb
        jsr wv_mdb
        TOOL $2236              ; TCPIPPoll
        plb
        rts
; StatusTCP der laufenden Verbindung -> WVSRB (Zustand, Sendeschlange +4, Empfang +8)
wm_stat:
        phb
        phk
        phk
        pla
        and #$00FF
        sta WVT3
        jsr wv_mdb
        pha
        LDAL WVCI
        pha
        LDAL WVT3
        pha
        pea WVSRB
        TOOL $3136              ; TCPIPStatusTCP
        pla
        plb
        rts
; Schritt (DB = X6)
wm_step:
        jsr wm_poll
        lda WVCI
        bne @have
        phb                     ; neue Verbindung?
        jsr wv_mdb
        pha
        LDAL WVLI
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
        sta WVCI
        lda #1
        sta WVST
        stz WVRL
        stz WVTO
@have:  lda #WVRQM              ; lesen (hinter das schon Gelesene)
        sec
        sbc WVRL
        beq @ck
        sta WVN
        phb
        phk
        phk
        pla
        and #$00FF
        sta WVT3
        jsr wv_mdb
        pha
        LDAL WVCI
        pha
        pea $0000
        LDAL WVT3
        pha
        LDAL WVRL
        clc
        adc #WVRQ
        pha
        pea $0000
        LDAL WVN
        pha
        LDAL WVT3
        pha
        pea WVRRB
        TOOL $2E36              ; TCPIPReadTCP
        pla
        plb
        lda WVRRB
        beq @ck
        clc
        adc WVRL
        sta WVRL
        stz WVTO
        jsr wv_reqend
        bcc @r
        jsr wv_serve
        jmp wv_close
@ck:    jsr wm_stat             ; still: Gegenstelle weg oder zu lange?
        lda WVSRB
        cmp #MR_ESTAB
        bne @cl
        inc WVTO
        lda WVTO
        cmp #2000
        bcs @cl
@r:     rts
@cl:    jmp wv_close
; Senden ueber Marinetti (WVB, WVBL)
wm_flush:
        phb
        phk
        phk
        pla
        and #$00FF
        sta WVT3
        jsr wv_mdb
        pha
        LDAL WVCI
        pha
        LDAL WVT3
        pha
        pea WVB
        pea $0000
        LDAL WVBL
        pha
        pea $0001
        pea $0000
        TOOL $2D36              ; TCPIPWriteTCP
        pla
        plb
        stz WVBL
        bcc @w
        lda #1
        sta WVERR
        rts
@w:     ldy #0                  ; nicht zu viel ansammeln
@l:     phy
        jsr wm_poll
        jsr wm_stat
        ply
        lda WVSRB
        cmp #MR_ESTAB
        bne @ab
        lda WVSRB+6
        bne @nx
        lda WVSRB+4
        cmp #2048
        bcc @r
@nx:    dey
        bne @l
@ab:    lda #1
        sta WVERR
@r:     rts
; Verbindung beenden (Marinetti)
wm_cclose:
        lda WVCI
        beq @z
        ldy #0                  ; erst alles abschicken lassen
@l:     phy
        jsr wm_poll
        jsr wm_stat
        ply
        lda WVSRB
        cmp #MR_ESTAB
        bne @c
        lda WVSRB+4
        ora WVSRB+6
        beq @c
        dey
        bne @l
@c:     lda WVCI
        jsr wm_end
        stz WVCI
@z:     stz WVST
        rts

; ---------- Einstellungen: Ordner und Besucherzaehler ----------
wv_cfgload:
        LDAL WVCFL
        bne @r
        lda #1
        STAL WVCFL
        lda #wv_cfgp
        STAL X6FP
        lda #WVCFG
        STAL X6FB
        lda #WVCFGL
        STAL X6FL
        jsr x6_fload
        bcs @r
        LDAL X6FL
        cmp #WVCFGL
        bne @r
        LDAL WVCFG              ; uebernehmen
        beq @r
        cmp #WVRMAX+1
        bcs @r
        ldx #WVRMAX
@c:     LDALX WVCFG
        STALX WVROOT
        dex
        dex
        bpl @c
        LDAL WVCFG+WVRMAX+2
        STAL WVVIS
@r:     rts
wv_cfgsave:
        ldx #WVRMAX
@c:     LDALX WVROOT
        STALX WVCFG
        dex
        dex
        bpl @c
        LDAL WVVIS
        STAL WVCFG+WVRMAX+2
        lda #wv_cfgp
        STAL X6FP
        lda #WVCFG
        STAL X6FB
        lda #WVCFGL
        STAL X6FL
        jmp x6_fsave
wv_cfgp: .word 22
        .byte "*:SYSTEM:GSOS95.WEBSRV"

; ---------- Texte fuer HTTP ----------
wv_h200:  .byte 48,"HTTP/1.0 200 OK",13,10,"Server: GS/OS95",13,10,"Content-Type: "
wv_h404:  .byte 55,"HTTP/1.0 404 Not Found",13,10,"Server: GS/OS95",13,10,"Content-Type: "
wv_h501:  .byte 61,"HTTP/1.0 501 Not Implemented",13,10,"Server: GS/OS95",13,10,"Content-Type: "
wv_h301:  .byte 66,"HTTP/1.0 301 Moved",13,10,"Server: GS/OS95",13,10,"Content-Length: 0",13,10,"Location: "
wv_hhtml: .byte 32,"text/html",13,10,"Connection: close",13,10,13,10
wv_hlen:  .byte 18,13,10,"Content-Length: "
wv_hend:  .byte 23,13,10,"Connection: close",13,10,13,10
wv_chtml: .byte 9,"text/html"
wv_ctxt:  .byte 10,"text/plain"
wv_cgif:  .byte 9,"image/gif"
wv_cjpg:  .byte 10,"image/jpeg"
wv_cpng:  .byte 9,"image/png"
wv_ccss:  .byte 8,"text/css"
wv_cjs:   .byte 22,"application/javascript"
wv_cbin:  .byte 24,"application/octet-stream"
wv_e404:  .byte 61,"<html><head><title>404</title></head><body><h1>Not Found</h1>"
wv_e501:  .byte 67,"<html><head><title>501</title></head><body><h1>Not Implemented</h1>"
wv_foot:  .byte 72,"<hr><address>GS/OS95 Webserver on an Apple IIgs</address></body></html>",10
wv_l1:    .byte 28,"<html><head><title>Index of "
wv_l2:    .byte 34,"</title></head><body><h1>Index of "
wv_l3:    .byte 11,"</h1><pre>",10
wv_lup:   .byte 22,"<a href=",34,"../",34,">../</a>",10
wv_la1:   .byte 9,"<a href=",34
wv_la2:   .byte 2,34,">"
wv_la3:   .byte 4,"</a>"
wv_l4:    .byte 6,"</pre>"
wv_lby:   .byte 6," Bytes"
wv_lkb:   .byte 3," KB"
wv_mget:  .byte 4,"GET "
wv_mhead: .byte 5,"HEAD "
wv_moth:  .byte 2,"? "
wv_mpost: .byte 5,"POST "
wv_sample:
        .byte "<html><head><title>GS/OS95</title></head><body>",13
        .byte "<h1>Hallo vom Apple IIgs!</h1>",13
        .byte "<p>Diese Seite kommt vom GS/OS95-Webserver. Sie liegt im Ordner *:WEB",13
        .byte "als INDEX.HTML und l&auml;sst sich mit dem Editor &auml;ndern.</p>",13
        .byte "<p>This page is served by the GS/OS95 web server on an Apple IIgs.</p>",13
        .byte "<p>Besucher / visitors: <!--#counter--></p>",13
        .byte "<p><a href=",34,"/guestbook",34,">G&auml;stebuch / guestbook</a> | <a href=",34,"/status",34,">Status</a></p>",13
        .byte "</body></html>",13
wv_sampe:

; ---------- Variablen ----------
WVON:   .res 2                  ; Server laeuft
WVMSG:  .res 2                  ; Grund, warum nicht (1 Karte, 2 Netz)
WVDRAW: .res 2
WVLX:   .res 2                  ; NSLOTX
WVST:   .res 2                  ; 0 lauscht, 1 liest Anfrage
WVSR:   .res 2
WVTO:   .res 2
WVV:    .res 2
WVT:    .res 2
WVT2:   .res 2
WVN:    .res 2
WVO:    .res 2
WVRR:   .res 2
WVQ:    .res 2
WVSN:   .res 2
WVSV:   .res 2
WVI:    .res 2
WVERR:  .res 2
WVHEAD: .res 2
WVCODE: .res 2
WVCNT:  .res 2
WVREF:  .res 2
WVSTO:  .res 2
WVRAW:  .res 2
WVTY:   .res 2
WVEOF:  .res 4
WVRL:   .res 2
WVBL:   .res 2
WVPL:   .res 2
WVPB:   .res 48
WVNM:   .res 260                ; Name aus GetDirEntry (Puffer, Laenge, Text)
WVP:    .res 64                 ; Pfad der Anfrage
WVFPL:  .res 2                  ; GS/OS-Pfad (Laengenwort + Text)
WVFP:   .res 128
WVLOG:  .res WVLOGL*WVLOGN
WVRQ:   .res WVRQM+4
WVB:    .res 520
WVRMAX = 40                     ; Ordner: hoechstens so lang
WVROOT: .word 5                 ; Ordner der Seiten (Laengenwort + Text)
        .byte "*:WEB"
        .res WVRMAX-5
WVCFGL = WVRMAX+4
WVCFG:  .res WVCFGL             ; Einstellungsdatei: Ordner, Besucher
WVCFL:  .res 2                  ; Einstellungen geladen
WVED:   .res 2                  ; Ordner wird eingegeben
WVEB:   .res WVRMAX+2
WVVIS:  .res 2                  ; Besucherzaehler (<!--#counter-->)
WVVC:   .res 2                  ; in dieser Antwort schon gezaehlt
WVBYT:  .res 4                  ; gesendete Bytes
WVT0:   .res 4                  ; Startzeit (Ticks)
WVD:    .res 4
WVT3:   .res 2
WVTM:   .res 8                  ; Uhrzeit
WVCT:   .res 2                  ; Inhaltstyp
WVSSI:  .res 2                  ; HTML: Ersetzungen
WVSSN:  .res 2
WVPN:   .res 2                  ; angefangenes Muster
WVPD:   .res 16
WVBODY: .res 2                  ; Inhalt der Anfrage (POST) ab hier
WVFOUT: .res 2                  ; 1: wv_flush schreibt in die Datei WVREF2
WVREF2: .res 2
WVGN:   .res 34                 ; Gaestebuch: Name, Feldwert
WVFV:   .res 302
WVMR:   .res 2                  ; 1: ueber Marinetti
WVLI:   .res 2                  ; Marinetti: lauschende Verbindung
WVCI:   .res 2                  ;  laufende Verbindung
WVSRB:  .res 22
WVRRB:  .res 14
WVIN:   .res 512                ; Lesepuffer fuer HTML mit Ersetzungen
