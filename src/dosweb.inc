; ================================================================
; GS/OS95: MS-DOS-Eingabe, Web als Text (Teil von dos.inc, XCODE4)
; CURL [http://]rechner[:port][/pfad]   HTTP/1.0 GET, Antwort als Text:
;   Kopf weg (bei Fehlern Statuszeile, bei Weiterleitung das Ziel), HTML
;   ohne Tags/Skripte, Absaetze als Zeilen, Entities und UTF-8 -> CP437.
; WETTER ort / WEATHER ort              wttr.in/ort?0Tm (Text, ohne Farben)
; ================================================================

d_curl: lda DSA_
        cmp DSLN_
        bcc @a
        lda #DS_NEEDP
        jmp d_msg
@a:     jsr dh_init
        jsr d_netup
        bcc d_curl2
        rts
d_curl2:
        lda #80
        sta DHPORT
        ldx DSA_
        ldy #dh_https
        jsr dh_pre
        bcc @a2
        lda NCAPS               ; https nur mit TLS-Karte
        and #CAP_TLS
        bne @tl
        lda #DS_NOTLS
        jmp d_msg
@tl:    lda #1
        sta DHTLS
        lda #443
        sta DHPORT
        bra @a3
@a2:    ldy #dh_http
        jsr dh_pre
@a3:    stx DHK                 ; Rechner bis / : Leerzeichen
@h:     cpx DSLN_
        bcs @he
        LDALX DSLINE_
        and #$00FF
        cmp #'/'
        beq @he
        cmp #':'
        beq @he
        cmp #' '
        beq @he
        inx
        bra @h
@he:    stx DHE
        cpx DSLN_
        bcs @np
        LDALX DSLINE_
        and #$00FF
        cmp #':'
        bne @np
        stz DHPORT
@pd:    inx
        cpx DSLN_
        bcs @np
        LDALX DSLINE_
        and #$00FF
        sec
        sbc #'0'
        cmp #10
        bcs @np
        pha
        lda DHPORT
        asl
        sta DHC
        asl
        asl
        clc
        adc DHC
        sta DHPORT
        pla
        clc
        adc DHPORT
        sta DHPORT
        bra @pd
@np:    stx DHP0                ; Pfad bis zum Leerzeichen
@pe:    cpx DSLN_
        bcs @pz
        LDALX DSLINE_
        and #$00FF
        cmp #' '
        beq @pz
        inx
        bra @pe
@pz:    stx DHP1
        stz DHM
        lda DHE
        cmp DHK
        bne @ok
        lda #DS_NEEDP
        jmp d_msg
@ok:    lda DHK
        ldx DHE
        jsr d_host
        jmp dh_run

d_wetter:
        lda DSA_
        cmp DSLN_
        bcc @a
        lda #DS_NEEDP
        jmp d_msg
@a:     jsr dh_init
        jsr d_netup
        bcc *+3
        rts
        ldx #dh_wttr
        lda #1
dh_named:                       ; Rechner X, Art A, Eingabe als Pfadteil
        sta DHM
        lda #80
        sta DHPORT
        jsr dq_seth
        lda DSA_
        sta DHP0
        lda DSLN_
        sta DHP1
dh_run: jsr dq_show
        jsr d_resol
        bcc *+3
        rts
        jsr dh_req              ; erst nach dem Aufloesen (DNS benutzt die Puffer)
        lda DHPORT
        sta DPORT
        lda DHTLS
        sta NTLS
        jsr dq_go
        bcs *+5
        jmp dh_print
        rts

; ---------- WIKI begriff (Wikipedia ueber den Lesemodus von FrogFind) ----------
d_wiki: lda DSA_
        cmp DSLN_
        bcc @a
        lda #DS_NEEDP
        jmp d_msg
@a:     jsr dh_init
        jsr d_netup
        bcc *+3
        rts
        lda #800                ; etwa zehn Zeilen
        sta DHLIM
        ldx #dh_ffh
        lda #2
        jmp dh_named

; ---------- NEWS [name | adresse]: Schlagzeilen eines Feeds ----------
d_news: jsr dh_init
        jsr d_netup
        bcc *+3
        rts
        lda #2
        sta DHFRC
        lda DSA_
        cmp DSLN_
        bcc @arg
        ldy #nf_bbc             ; ohne Wert: tagesschau (mit TLS) oder BBC
        lda LANG
        bne @set
        lda NCAPS
        and #CAP_TLS
        beq @set
        ldy #nf_ts
        bra @set
@arg:   ldx #0                  ; bekannter Name?
@tl:    LDALX nf_tab
        beq @url
        tay
        phx
        ldx DSA_
        jsr dh_pre
        bcc @nx
        cpx DSLN_
        bne @nx
        plx
        LDALX nf_tab+2
        tay
        bra @set
@nx:    plx
        inx
        inx
        inx
        inx
        bra @tl
@url:   jmp d_curl2
@set:   tyx                     ; Adresse in die Eingabezeile
        jsr ha_lp
        lda [LP2]
        and #$00FF
        sta DHN
        ldy #0
        ldx DSA_
@cp:    cpy DHN
        bcs @ce
        iny
        lda [LP2],y
        sep #$20
        STALX DSLINE_
        rep #$20
        inx
        bra @cp
@ce:    stx DSLN_
        jmp d_curl2

; ---------- TELNET rechner [port] / FTP rechner[/pfad]: im Browser oeffnen ----------
d_telnet:
        lda DSA_
        cmp DSLN_
        bcc @a
        lda #DS_NEEDP
        jmp d_msg
@a:     ldx #dt_tel
        jsr dt_beg
        ldx DSA_
@h:     cpx DSLN_
        bcs dt_go
        LDALX DSLINE_
        and #$00FF
        cmp #' '
        beq @p
        jsr dt_c
        inx
        bra @h
@p:     inx                     ; Port
        cpx DSLN_
        bcs dt_go
        LDALX DSLINE_
        and #$00FF
        cmp #' '
        beq @p
        lda #':'
        jsr dt_c
@pp:    cpx DSLN_
        bcs dt_go
        LDALX DSLINE_
        and #$00FF
        jsr dt_c
        inx
        bra @pp
dt_go:  lda #1                  ; Eingabe beenden, Adresse laden
        sta DOSGO
        inc DSQUIT_
        rts
d_ftp:  lda DSA_
        cmp DSLN_
        bcc @a
        lda #DS_NEEDP
        jmp d_msg
@a:     ldx #dt_ftp
        jsr dt_beg
        ldx DSA_
        ldy #dt_ftp
        jsr dh_pre              ; "ftp://" schon getippt?
@c:     cpx DSLN_
        bcs dt_go
        LDALX DSLINE_
        and #$00FF
        cmp #' '
        beq dt_go
        jsr dt_c
        inx
        bra @c
; WB_TURL = Text X (diese Bank)
dt_beg: jsr ha_lp
        lda NWB
        sta PSRC+2
        stz PSRC
        ldy #WB_TURL
        lda #0
        sep #$20
        sta [PSRC],y
        rep #$20
        lda [LP2]
        and #$00FF
        sta DHN
        stz DHT
@l:     lda DHT
        cmp DHN
        bcs @r
        inc a
        sta DHT
        tay
        lda [LP2],y
        and #$00FF
        jsr dt_c
        bra @l
@r:     rts
; Zeichen A an WB_TURL (X bleibt)
dt_c:   phx
        pha
        lda NWB
        sta PSRC+2
        stz PSRC
        ldy #WB_TURL
        lda [PSRC],y
        and #$00FF
        inc a
        sep #$20
        sta [PSRC],y
        rep #$20
        and #$00FF
        clc
        adc #WB_TURL
        tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
        plx
        rts

; Text X (diese Bank) am Anfang der Eingabe ab X? gross/klein egal. C=1: X dahinter
dh_pre: stx DHT
        tyx
        jsr ha_lp
        lda [LP2]
        and #$00FF
        sta DHN
        ldy #0
@l:     cpy DHN
        bcs @y
        tya
        clc
        adc DHT
        cmp DSLN_
        bcs @n
        tax
        LDALX DSLINE_
        and #$00FF
        jsr dh_lc
        sta DHC
        iny
        lda [LP2],y
        and #$00FF
        cmp DHC
        bne @n
        bra @l
@y:     lda DHT
        clc
        adc DHN
        tax
        sec
        rts
@n:     ldx DHT
        clc
        rts
dh_lc:  cmp #'A'
        bcc @r
        cmp #'Z'+1
        bcs @r
        ora #$20
@r:     rts

; Anfrage nach WB_REQ
dh_req: lda NWB
        sta PSRC+2
        stz PSRC
        lda #WB_REQ
        sta DQP
        ldx #dh_get
        jsr dq_add
        lda DHM
        beq @cp
        cmp #2
        bne @wt
        ldx #dh_wkde            ; WIKI: /read.php?a=https://de.wikipedia.org/wiki/
        lda LANG
        beq *+5
        ldx #dh_wken
        jsr dq_add
        ldx DHP0
@k:     cpx DHP1
        bcc *+5
        jmp @hd
        LDALX DSLINE_
        and #$00FF
        cmp #' '
        bne @k1
        lda #'_'
@k1:    jsr dh_c
        inx
        bra @k
@wt:    lda #'/'                ; WETTER: /ort?0Tm[&lang=de]
        jsr dh_c
        ldx DHP0
@w:     cpx DHP1
        bcs @we
        LDALX DSLINE_
        and #$00FF
        cmp #' '
        bne @w1
        lda #'+'
@w1:    jsr dh_c
        inx
        bra @w
@we:    ldx #dh_wq
        jsr dq_add
        lda LANG
        bne @hd
        ldx #dh_wde
        jsr dq_add
        bra @hd
@cp:    ldx DHP0
        cpx DHP1
        bcc @c
        lda #'/'
        jsr dh_c
        bra @hd
@c:     cpx DHP1
        bcs @hd
        LDALX DSLINE_
        and #$00FF
        jsr dh_c
        inx
        bra @c
@hd:    ldx #dh_h1
        jsr dq_add
        ldy #WB_HOST
        lda [PSRC],y
        and #$00FF
        sta DHN
        ldx #0
@hh:    cpx DHN
        bcs @h2
        txa
        clc
        adc #WB_HOST+1
        tay
        lda [PSRC],y
        and #$00FF
        jsr dh_c
        inx
        bra @hh
@h2:    ldx #dh_h2
        jsr dq_add
        lda DQP
        sec
        sbc #WB_REQ
        sta WCNT
        rts
dh_c:   phy
        ldy DQP
        sep #$20
        sta [PSRC],y
        rep #$20
        inc DQP
        ply
        rts

; ---------- Antwort (WB_RAW, WPTR Bytes) ausgeben ----------
dh_print:
        lda NWB
        sta PSRC+2
        stz PSRC
        stz DHH
        lda #200
        sta DHST
        ldy #0
        lda WPTR
        cmp #12
        bcc @body
        ldy #9                  ; "HTTP/1.x nnn"
        jsr dq_code
        ldy #0
        bcc @body
        sta DHST
        cmp #200
        beq @hl
        jsr dh_line             ; Statuszeile zeigen
        ldy #0
@hl:    cpy WPTR                ; Kopfzeilen
        bcc *+5
        jmp @end
        lda [PSRC],y
        and #$00FF
        cmp #13
        beq @blank
        cmp #10
        beq @blank1
        ldx #dh_ctyp
        jsr dh_hpre
        bcc @h2
        inc DHH
@h2:    ldx #dh_loc
        jsr dh_hpre
        bcc @h3
        lda DHST
        cmp #200
        beq @h3
        phy
        lda #DS_REDIR
        jsr d_msg
        ply
        tya                     ; Wert ab dem ':'
        clc
        adc #9
        tay
        jsr dh_line
        bra @hl
@h3:    jsr dh_skip
        bra @hl
@blank: iny
@blank1: iny
@body:  sty DHT                 ; HTML ohne Kopf? (erstes Zeichen '<')
@b0:    cpy WPTR
        bcs @b1
        lda [PSRC],y
        and #$00FF
        iny
        cmp #'!'
        bcc @b0
        cmp #'<'
        bne @b1
        lda DHH
        bne @b0x
        lda #1
        sta DHH
@b0x:
        lda [PSRC],y            ; "<?xml": Feed
        and #$00FF
        cmp #'?'
        bne @b1
        lda #2
        sta DHH
@b1:    lda DHFRC
        beq @b2
        sta DHH
@b2:    ldy DHT
        jmp dh_body
@end:   rts
; Zeile ab Y ueberspringen (Y hinter LF)
dh_skip:
@l:     cpy WPTR
        bcs @r
        lda [PSRC],y
        iny
        and #$00FF
        cmp #10
        bne @l
@r:     rts
; Zeile ab Y ausgeben (ohne Umwandlung), Y hinter LF
dh_line:
@l:     cpy WPTR
        bcs @e
        lda [PSRC],y
        iny
        and #$00FF
        cmp #10
        beq @e
        cmp #' '
        bcc @l
        cmp #$7F
        bcs @l
        jsr dh_o
        bra @l
@e:     phy
        jsr x4_nl
        ply
        rts
; Kopfzeile ab Y beginnt mit Text X (klein)? C=1. Y bleibt
dh_hpre:
        sty DHT
        jsr ha_lp
        lda [LP2]
        and #$00FF
        sta DHN
        ldx #0
@l:     cpx DHN
        bcs @y
        txa
        clc
        adc DHT
        tay
        lda [PSRC],y
        and #$00FF
        jsr dh_lc
        sta DHC
        txy
        iny
        lda [LP2],y
        and #$00FF
        cmp DHC
        bne @n
        inx
        bra @l
@y:     ldy DHT
        sec
        rts
@n:     ldy DHT
        clc
        rts

dh_o:   phy
        jsr x4_put
        ply
        rts
dh_nl:  lda DHNL                ; HTML: hoechstens eine Leerzeile
        cmp #2
        bcs @r
        inc DHNL
        phy
        jsr x4_nl
        ply
        lda #1
        sta DHSP
@r:     rts

; Inhalt ab Y; DHH = HTML
dh_body:
        lda #2
        sta DHNL
        stz DHSP
@l:     cpy WPTR
        bcc @g
        jmp @end
@g:     lda [PSRC],y
        and #$00FF
        iny
        ldx DHH
        beq @txt
        cmp #'<'
        bne @h1
        cpx #2
        bne @tg
        jsr dh_rtag             ; Feed: nur Titel
        lda DHCNT
        cmp #31
        bcc @l
        jmp @end
@tg:    jsr dh_tag
        bra @l
@h1:    cmp #'&'
        bne @h2
        jsr dh_ent
        cmp #0
        beq @l
        cmp #$80                ; schon CP437
        bcs @put
        bra @ch
@h2:    cmp #']'                ; Feed: "]]>" am Ende von CDATA
        bne @h2b
        cpx #2
        bne @h2b
        lda [PSRC],y
        and #$00FF
        cmp #']'
        bne @h2c
        iny
        iny
        brl @l
@h2c:   lda #']'
@h2b:   cmp #' '+1
        bcs @ch
        jsr dh_vis
        bcs *+5
        brl @l
        lda DHSP                ; Leerraum: ein Leerzeichen
        ora DHNL
        bne @l
        lda #' '
        jsr dh_o
        lda #1
        sta DHSP
        brl @l
@txt:   cmp #13
        bne *+5
        jmp @l
        cmp #10
        bne @ch
        phy
        jsr x4_nl
        ply
        lda #1
        sta DHNL
        brl @l
@ch:    cmp #$80
        bcc @asc
        jsr dh_utf
        cmp #0
        bne *+5
        jmp @l
        bra @put
@asc:   cmp #' '
        bcs *+5
        jmp @l
        cmp #$7F
        bcc *+5
        jmp @l
@put:   pha
        jsr dh_vis
        pla
        bcs *+5
        brl @l
        jsr dh_o
        stz DHSP
        stz DHNL
        lda DHLIM               ; WIKI: nach DHLIM Zeichen aufhoeren
        bne *+5
        brl @l
        inc DHCNT
        lda DHCNT
        cmp DHLIM
        bcs *+5
        brl @l
        ldx #dh_more
        jsr dh_os
        stz DHNL
@end:   lda DHNL
        bne @r
        jsr x4_nl
@r:     rts

; Zeichen zeigen? (im Feed nur im Titel) C=1 ja
dh_vis: lda DHH
        cmp #2
        bne @y
        lda DHIN
        beq @n
@y:     sec
        rts
@n:     clc
        rts
dh_init:
        stz DHTLS
        stz DHFRC
        stz DHLIM
        stz DHCNT
        stz DHIN
        rts
dh_os:  jsr ha_lp               ; Text X (diese Bank)
        lda [LP2]
        and #$00FF
        sta DHN
        ldy #1
@l:     cpy DHN
        beq @c
        bcs @r
@c:     lda [LP2],y
        and #$00FF
        jsr dh_o
        iny
        bra @l
@r:     rts
; Feed: Tag ab Y (hinter '<'); <title> ... </title>, CDATA
dh_rtag:
        lda [PSRC],y
        and #$00FF
        cmp #'!'                ; <![CDATA[ : Inhalt zaehlt
        bne @t
        tya
        clc
        adc #8
        tay
        rts
@t:     stz DHCL
        cmp #'/'
        bne @n
        iny
        inc DHCL
@n:     sty DHT
        ldx #0
@c:     txa
        clc
        adc DHT
        tay
        lda [PSRC],y
        and #$00FF
        jsr dh_lc
        sta DHC
        LDALX dh_ttl
        and #$00FF
        cmp DHC
        bne @sk
        inx
        cpx #5
        bcc @c
        ldy DHT
        lda DHCL
        bne @close
        lda #1                  ; Titel an
        sta DHIN
        lda DHCNT
        beq @first
        lda #'-'
        jsr dh_o
        lda #' '
        jsr dh_o
@first: inc DHCNT
        jmp dh_tag_sk
@close: lda DHIN
        beq @sk
        stz DHIN
        phy
        jsr x4_nl
        ply
        lda DHCNT               ; nach dem Namen des Feeds eine Leerzeile
        cmp #1
        bne @sk
        phy
        jsr x4_nl
        ply
@sk:    ldy DHT
        jmp dh_tag_sk
dh_ttl: .byte "title"
; Tag ab Y (hinter '<')
dh_tag: stz DHCL
        lda [PSRC],y
        and #$00FF
        cmp #'/'
        bne @n
        iny
        inc DHCL
@n:     lda [PSRC],y            ; erste zwei Buchstaben, klein
        and #$00FF
        jsr dh_lc
        sta DHW
        iny
        lda [PSRC],y
        dey
        and #$00FF
        jsr dh_lc
        sta DHV
        xba
        ora DHW
        sta DHW
        lda DHCL                ; <script>, <style>: Inhalt weg
        bne @nl
        lda DHW
        cmp #'s'+'c'*256
        beq @scr
        cmp #'s'+'t'*256
        bne @nl
        iny                     ; <style>, nicht <strong>
        iny
        lda [PSRC],y
        dey
        dey
        and #$00FF
        ora #$20
        cmp #'y'
        bne @nl
@scr:   cpy WPTR
        bcs @r
        lda [PSRC],y
        iny
        and #$00FF
        cmp #'<'
        bne @scr
        lda [PSRC],y
        and #$00FF
        cmp #'/'
        bne @scr
        bra @sk
@nl:    lda DHW                 ; Block-Tags: neue Zeile
        and #$00FF
        cmp #'p'
        bne @t1
        lda DHV
        cmp #'a'
        bcc @nw
        cmp #'z'+1
        bcs @nw
        bra @t2
@t1:    cmp #'h'
        bne @t2
        lda DHV
        cmp #'1'
        bcc @t2
        cmp #'7'
        bcc @nw
@t2:    ldx #0
@tl:    LDALX dh_nlt
        beq @sk
        cmp DHW
        beq @nw
        inx
        inx
        bra @tl
@nw:    jsr dh_nl
@sk:    jmp dh_tag_sk
@r:     rts
dh_tag_sk:
        cpy WPTR                ; bis '>'
        bcs @r
        lda [PSRC],y
        iny
        and #$00FF
        cmp #'>'
        bne dh_tag_sk
@r:     rts

; Entity ab Y (hinter '&') -> A Zeichen (0 = keins)
dh_ent: ldx #0
@l:     cpy WPTR
        bcs @e
        lda [PSRC],y
        and #$00FF
        cmp #';'
        beq @se
        cmp #'#'
        beq @c
        cmp #'0'
        bcc @e
@c:     cpx #8
        bcs @e
        sep #$20
        sta DHEB,x
        rep #$20
        inx
        iny
        bra @l
@se:    iny
@e:     stx DHN
        cpx #0
        bne @k
        lda #'&'                ; einzelnes '&'
        rts
@k:     lda DHEB
        and #$00FF
        cmp #'#'
        bne @nm
        jmp dh_num
@nm:    sta DHC
        lda DHN                 ; ?uml
        cmp #4
        bne @n4
        lda DHEB+1
        cmp #'u'+'m'*256
        bne @n4
        lda DHC
        ldx #0
@ul:    LDALX dh_umt
        and #$00FF
        beq @n4
        cmp DHC
        beq @uf
        inx
        inx
        bra @ul
@uf:    LDALX dh_umt+1
        and #$00FF
        rts
@n4:    ldx #0                  ; nach dem ersten Buchstaben
@fl:    LDALX dh_ent1
        and #$00FF
        beq @no
        cmp DHC
        beq @ff
        inx
        inx
        bra @fl
@ff:    LDALX dh_ent1+1
        and #$00FF
        rts
@no:    lda #0
        rts
; &#nnn; / &#xhh;
dh_num: stz DHV
        ldx #1
        lda DHEB+1
        and #$00FF
        ora #$20
        cmp #'x'
        beq @hx
@d:     cpx DHN
        bcs @m
        lda DHEB,x
        and #$00FF
        sec
        sbc #'0'
        cmp #10
        bcs @m
        pha
        lda DHV
        asl
        sta DHC
        asl
        asl
        clc
        adc DHC
        sta DHV
        pla
        clc
        adc DHV
        sta DHV
        inx
        bra @d
@hx:    inx
@h:     cpx DHN
        bcs @m
        lda DHEB,x
        and #$00FF
        ora #$20
        sec
        sbc #'0'
        cmp #10
        bcc @hd
        sbc #'a'-'0'-10
        cmp #16
        bcs @m
@hd:    asl DHV
        asl DHV
        asl DHV
        asl DHV
        ora DHV
        sta DHV
        inx
        bra @h
@m:     lda DHV
        cmp #$80
        bcc @r
        cmp #$100
        bcs @u
        jmp dh_l1
@u:     ldx #0                  ; Unicode: Striche, Anfuehrungszeichen
@ul:    LDALX dh_unt
        beq @q
        cmp DHV
        beq @uf
        inx
        inx
        inx
        bra @ul
@uf:    LDALX dh_unt+2
        and #$00FF
        rts
@q:     lda #'?'
@r:     rts

; UTF-8: A = erstes Byte, Y dahinter -> A Zeichen (0 = keins)
dh_utf: cmp #$C0
        bcs @lead
        cmp #$A0                ; Latin-1 (kein UTF-8)
        bcc @z
        jmp dh_l1
@z:     lda #0
        rts
@lead:  cmp #$E0
        bcs @three
        pha                     ; zwei Bytes
        lda [PSRC],y
        and #$00FF
        cmp #$80
        bcc @nb
        cmp #$C0
        bcs @nb
        iny
        and #$3F
        sta DHV
        pla
        and #$1F
        xba
        lsr
        lsr
        ora DHV
        cmp #$100
        bcs @q
        jmp dh_l1
@nb:    pla                     ; kein Folgebyte: Latin-1
        jmp dh_l1
@three: cmp #$F0                ; vier Bytes: weglassen
        bcc @t3
        iny
        iny
        iny
        bra @q
@t3:    and #$0F                ; drei Bytes -> Unicode
        xba
        asl
        asl
        asl
        asl
        sta DHV
        lda [PSRC],y
        iny
        and #$3F
        asl
        asl
        asl
        asl
        asl
        asl
        ora DHV
        sta DHV
        lda [PSRC],y
        iny
        and #$3F
        ora DHV
        sta DHV
        ldx #0
@ul:    LDALX dh_unt
        beq @q
        cmp DHV
        beq @uf
        inx
        inx
        inx
        bra @ul
@uf:    LDALX dh_unt+2
        and #$00FF
        rts
@q:     lda #'?'
        rts
; Latin-1 A ($A0..$FF) -> CP437
dh_l1:  sta DHC
        ldx #0
@l:     LDALX dh_l1t
        and #$00FF
        beq @q
        cmp DHC
        beq @f
        inx
        inx
        bra @l
@f:     LDALX dh_l1t+1
        and #$00FF
        rts
@q:     lda #'?'
        rts

; ---------- Texte und Tabellen ----------
dh_ffh:   .byte 12,"frogfind.com"
dh_wkde:  .byte 42,"/read.php?a=https://de.wikipedia.org/wiki/"
dh_wken:  .byte 42,"/read.php?a=https://en.wikipedia.org/wiki/"
dh_more:  .byte 5," ...",13,10
dt_tel:   .byte 9,"telnet://"
dt_ftp:   .byte 6,"ftp://"
nf_tab:   .addr nf_n_bbc, nf_bbc, nf_n_heise, nf_heise, nf_n_ts, nf_ts, nf_n_sd, nf_sd, nf_n_hn, nf_hn
          .word 0
nf_n_bbc: .byte 3,"bbc"
nf_n_heise: .byte 5,"heise"
nf_n_ts:  .byte 10,"tagesschau"
nf_n_sd:  .byte 8,"slashdot"
nf_n_hn:  .byte 2,"hn"
nf_bbc:   .byte 36,"http://feeds.bbci.co.uk/news/rss.xml"
nf_heise: .byte 39,"https://www.heise.de/rss/heise-atom.xml"
nf_ts:    .byte 40,"https://www.tagesschau.de/index~rss2.xml"
nf_sd:    .byte 45,"http://rss.slashdot.org/Slashdot/slashdotMain"
nf_hn:    .byte 27,"https://hnrss.org/frontpage"
dh_http:  .byte 7,"http://"
dh_https: .byte 8,"https://"
dh_wttr:  .byte 7,"wttr.in"
dh_get:   .byte 4,"GET "
dh_wq:    .byte 5,"?0Tm&"
dh_wde:   .byte 7,"lang=de"
dh_h1:    .byte 17," HTTP/1.0",13,10,"Host: "
dh_h2:    .byte dh_h2e-dh_h2-1,13,10,"User-Agent: curl/8.0 (GS/OS95)",13,10,"Accept: */*",13,10,"Connection: close",13,10,13,10
dh_h2e:
dh_ctyp:  .byte 23,"content-type: text/html"
dh_loc:   .byte 9,"location:"
; Tags mit neuer Zeile (erste zwei Buchstaben)
dh_nlt:   .byte "br","di","li","tr","ul","ol","ta","ti","pr","bl","dt","dd","hr","fo","se","ar","he","fi","ma","na"
          .word 0
; &?uml;
dh_umt:   .byte "a",$84,"o",$94,"u",$81,"A",$8E,"O",$99,"U",$9A,"e",$89,"i",$8B,0
; &name; nach dem ersten Buchstaben
dh_ent1:  .byte "a","&","l","<","g",">","q",$22,"n"," ","s",$E1,"m","-","h","-","r",$AF,"c","c","t","~",0
; Latin-1 -> CP437
dh_l1t:   .byte $A0," ",$E4,$84,$F6,$94,$FC,$81,$C4,$8E,$D6,$99,$DC,$9A,$DF,$E1
          .byte $E9,$82,$E8,$8A,$EA,$88,$E0,$85,$E2,$83,$E7,$87,$F1,$A4,$EB,$89
          .byte $EF,$8B,$EE,$8C,$F4,$93,$FB,$96,$F9,$97,$C9,$90,$C7,$80,$E5,$86
          .byte $C5,$8F,$E6,$91,$C6,$92,$D1,$A5,$B0,$F8,$AB,$AE,$BB,$AF,$B1,$F1
          .byte $B2,$FD,$B5,$E6,$B7,$FA,$BF,$A8,$A1,$AD,$A3,$9C,$A5,$9D,$A7,'S'
          .byte $BD,$AB,$BC,$AC,$D7,'x',$F7,$F6,$A9,'c',$AE,'r',$B4,$27,$AD,'-',0
; Unicode -> CP437 (Wort, Zeichen)
dh_unt:   .word $2013
          .byte '-'
          .word $2014
          .byte '-'
          .word $2015
          .byte '-'
          .word $2018
          .byte $27
          .word $2019
          .byte $27
          .word $201A
          .byte $27
          .word $201C
          .byte $22
          .word $201D
          .byte $22
          .word $201E
          .byte $22
          .word $2022
          .byte $07
          .word $2026
          .byte '.'
          .word $20AC
          .byte 'E'
          .word $2190
          .byte '<'
          .word $2191
          .byte '^'
          .word $2192
          .byte '>'
          .word $2193
          .byte 'v'
          .word $2196
          .byte '\'
          .word $2197
          .byte '/'
          .word $2198
          .byte '\'
          .word $2199
          .byte '/'
          .word $00B0
          .byte $F8
          .word 0
