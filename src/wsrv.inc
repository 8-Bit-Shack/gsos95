; ================================================================
; GS/OS95 Webserver (Bank X6, Fensterart 43)
; Uthernet II, Socket 2 (1 KB Puffer, $5800/$7800), Port 80, Ordner *:WEB.
; Die Anfrage wird ohne Warten gesammelt (jedes Bild, xf_ws_poll aus der
; Hauptschleife), die Antwort dann in einem Zug geschickt.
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
@g:     lda NCARD               ; nur mit der Uthernet II
        cmp #NC_W5100
        bne @off
        lda NSLOTX
        beq @off
        STAL WVLX
        phb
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
@y:     sec
        rts

; ---------- Senden: WVBL Bytes aus WVB ----------
wv_flush:
        lda WVBL
        bne @g
        rts
@g:     ldy #0                  ; warten, bis Platz ist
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
@h:     cmp #$4548              ; "HE"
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
        jsr wv_info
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
@d2:    jsr wv_index            ; INDEX.HTML im Ordner?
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
@l:     lda WVRQ,x
        and #$00FF
        cmp #' '+1
        bcc @e
        cmp #'?'
        beq @e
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
@e:     lda WVPL
        bne *+5
        jmp @bad
        lda WVP
        and #$00FF
        cmp #'/'
        beq *+5
        jmp @bad
        ldx #0                  ; Ordner der Seiten
@r:     lda wv_root,x
        sta WVFPL,x
        inx
        inx
        cpx #8
        bcc @r
        lda #5
        sta WVFPL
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
wv_root: .word 5
        .byte "*:WEB "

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
        jsr wv_os
        ldx #wv_hlen
        jsr wv_os
        lda WVEOF+2             ; Laenge (bis 65535, sonst ohne)
        bne @nl
        lda WVEOF
        jsr wv_onum
@nl:    ldx #wv_hend
        jsr wv_os
        lda WVHEAD
        beq @o
        jmp wv_flush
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
        bcc @g
        jmp wv_flush
@g:     lda WVPB+2
        sta WVREF
@rd:    jsr wv_flush            ; Puffer leer, dann 512 Bytes lesen
        lda WVERR
        bne @cl
        lda #4                  ; Read
        sta WVPB
        lda WVREF
        sta WVPB+2
        lda #WVB
        sta WVPB+4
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
        sta WVBL
        bra @rd
@cl:    stz WVBL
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
        lda #wv_ton
        ldx #wv_ton_en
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
        lda #WY+29
        jsr wsw_line
        jsr t6_clr              ; Zeile 3: Ordner, Abrufe
        lda #wv_tdir
        ldx #wv_tdir_en
        jsr t6_sl
        LDAL WVCNT
        ldx #1
        jsr t6_num
        lda #WY+40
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

; Klick: Knopf unten rechts schaltet
wsw_click:
        CALL lmy
        cmp #WY+WV_H-21
        bcc @r
        CALL lmx
        cmp #WX+WV_W-72
        bcc @r
        jmp wv_toggle
@r:     rts
; Taste: S oder Return schaltet, Esc schliesst
wsw_key:
        lda EVREC+2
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
        lda #0                  ; anhalten: Socket zu
        STAL WVON
        lda NSLOTX
        STAL WVLX
        phb
        phk
        plb
        lda #$08
        jsr wv_cmd
        lda #$10
        jsr wv_cmd
        plb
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
        lda #1                  ; andere Karte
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
        lda #1
        STAL WVON
        CALL redraw_win
        rts

; *:WEB anlegen und INDEX.HTML hineinschreiben (DB = X6)
wv_mkdir:
        ldx #0
@r:     lda wv_root,x
        sta WVFPL,x
        inx
        inx
        cpx #8
        bcc @r
        lda #5
        sta WVFPL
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
wv_sample:
        .byte "<html><head><title>GS/OS95</title></head><body>",13
        .byte "<h1>Hallo vom Apple IIgs!</h1>",13
        .byte "<p>Diese Seite kommt vom GS/OS95-Webserver. Sie liegt im Ordner *:WEB",13
        .byte "als INDEX.HTML und l&auml;sst sich mit dem Editor &auml;ndern.</p>",13
        .byte "<p>This page is served by the GS/OS95 web server on an Apple IIgs.</p>",13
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
WVTY:   .res 2
WVEOF:  .res 4
WVRL:   .res 2
WVBL:   .res 2
WVPL:   .res 2
WVPB:   .res 48
WVNM:   .res 260                ; Name aus GetDirEntry (Puffer, Laenge, Text)
WVP:    .res 64                 ; Pfad der Anfrage
WVFPL:  .res 2                  ; GS/OS-Pfad (Laengenwort + Text)
WVFP:   .res 96
WVLOG:  .res WVLOGL*WVLOGN
WVRQ:   .res WVRQM+4
WVB:    .res 520
