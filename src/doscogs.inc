; ================================================================
; GS/OS95: the CoGS card's network tools in the MS-DOS prompt (Rob Perissi).
; Bank X11 (x11.s); the prompt itself is dos.inc in X4. The same tools as
; the card's Network Tools page and the CoGS CDA, with the Windows 95
; command names:
;   PING [-t] [-n count] host     ICMP echo; TCP port 80 if no echo comes back
;   TRACERT [-h hops] host        one hop per TRACEROUTE call
;   NSLOOKUP host                 every address the card's resolver returns
;   IPCONFIG [/ALL]               NETINFO, STATUS and the firmware version
;   PORTCHK host [port]           timed TCP connect (TCPING is the same)
;   MYIP                          LAN address and the public one (any card)
;   NETTEST                       DNS, TCP and TLS in one go (any card)
;   HELP NET                      lists them
; PING, NSLOOKUP and IPCONFIG hand over to GS/OS95's routines in dosnet.inc
; when the card is not a CoGS. The card does the work: one command frame
; out, one reply frame back (cg_tool in cogs.inc), reply bytes in CXBUF.
; Esc or Ctrl-C stops a running command.
;
; The prompt's own routines are in X4 and are called through k_ (below,
; far entries in doscogs4.inc). The typed line (DSUP_) is in X4 too and is
; read with LDALX. Texts: GS/OS95's by number through d_msg (DS_), the ones of
; these tools from this bank (CS_, doscstr.inc from mkwebstr.py).
; ================================================================
        .pushseg
        .segment "BSS"
CTOPT:  .res 2                  ; bit 0 -t, bit 1 /ALL
CTNUM:  .res 2
CTCNT:  .res 2                  ; -n count (0 = not given)
CTHOPS: .res 2                  ; -h hops (0 = not given)
CTSENT: .res 2
CTRECV: .res 2
CTMIN:  .res 2
CTMAX:  .res 2
CTSUM:  .res 4
CTRTT:  .res 2
CTIP:   .res 4                  ; address of the target
CTDEAD: .res 2                  ; the card has no ICMP: TCP only
CTTCP:  .res 2                  ; this reply came from the TCP probe
CTNOTCP: .res 2                 ; a TCP probe got no reply at all: no more of them
CTTTL:  .res 2
CTPORT: .res 2
CTV:    .res 2
CTW:    .res 2
CTN:    .res 2
CTB:    .res 8
CTIPT:  .res 4                  ; c_ipb: the address d_ip prints
        .popseg

; ---------- command line ----------
; skip the rest of a word, then the spaces after it. X = index into the line
c_skw:  cpx DSLN_
        bcs c_sks
        LDALX DSUP_
        and #$00FF
        cmp #' '
        beq c_sks
        inx
        bra c_skw
c_sks:  cpx DSLN_
        bcs @r
        LDALX DSUP_
        and #$00FF
        cmp #' '
        bne @r
        inx
        bra c_sks
@r:     rts

; decimal number at X -> CTNUM, X behind it
c_getn: stz CTNUM
@l:     cpx DSLN_
        bcs @r
        LDALX DSUP_
        and #$00FF
        sec
        sbc #'0'
        cmp #10
        bcs @r
        pha
        lda CTNUM
        asl
        asl
        clc
        adc CTNUM
        asl
        sta CTNUM
        pla
        clc
        adc CTNUM
        sta CTNUM
        inx
        bra @l
@r:     rts

; options: -t, -n count, -h hops, /all ('-' or '/'), in front of the host
; or behind it ("ping -t host", "ping host -t"). DSA_ ends up on the first
; word that is not an option
c_opts: stz CTOPT
        stz CTCNT
        stz CTHOPS
        ldx DSA_
@l:     jsr c_opt1
        bcs @h
        stx DSA_
        bra @l
@h:     jsr c_skw               ; past the host
@l2:    jsr c_opt1
        bcc @l2
        rts

; X at an option: it is taken, X is behind it and its spaces, C=0. C=1: no
; option there
c_opt1: cpx DSLN_
        bcs @no
        LDALX DSUP_
        and #$00FF
        cmp #'-'
        beq @o
        cmp #'/'
        beq @o
@no:    sec
        rts
@o:     inx
        LDALX DSUP_
        and #$00FF
        inx
        cmp #'T'
        bne @n
        lda #1
        tsb CTOPT
        bra @sk
@n:     cmp #'A'
        bne @c
        lda #2
        tsb CTOPT
        bra @sk
@c:     cmp #'N'
        bne @h
        jsr c_sks
        jsr c_getn
        lda CTNUM
        sta CTCNT
        bra @sk
@h:     cmp #'H'
        bne @sk
        jsr c_sks
        jsr c_getn
        lda CTNUM
        sta CTHOPS
@sk:    jsr c_skw
        clc
        rts

; a host is needed. C=1: message printed
c_need: lda DSA_
        cmp DSLN_
        bcc @r
        lda #DS_NEEDP
        jsr c_msg
        sec
@r:     rts

; ---------- output ----------
; A in decimal, no separators, right-aligned in X columns (0 = as wide as needed)
c_dec:  sta CTV
        stx CTW
        ldx #0
@dv:    lda #0
        ldy #16
@b:     asl CTV
        rol a
        cmp #10
        bcc @n
        sbc #10
        inc CTV
@n:     dey
        bne @b
        ora #'0'
        sta CTB,x
        inx
        lda CTV
        bne @dv
        stx CTN
        lda CTW
        sec
        sbc CTN
        jsr k_spc
        ldx CTN
@o:     dex
        lda CTB,x
        and #$00FF
        phx
        jsr k_put
        plx
        txa
        bne @o
        rts

; ", "
c_comma:
        lda #','
        jsr k_put
        lda #' '
        jmp k_put

; text (length + characters) at A in this bank -> buffer bank from Y on.
; Y ends up behind the copy
c_tobuf:
        jsr yB_kb
        lda NWB
        sta PSRC+2
        stz PSRC
        lda [LP2]
        and #$00FF
        sta DNN
@l:     lda DNN
        beq @r
        inc LP2
        lda [LP2]
        sep #$20
        sta [PSRC],y
        rep #$20
        iny
        dec DNN
        bra @l
@r:     rts

; host name (length + characters) at A in this bank -> WB_HOST
c_sethost:
        ldy #WB_HOST+1
        jsr c_tobuf
        tya
        sec
        sbc #WB_HOST+1
        ldy #WB_HOST
        sep #$20
        sta [PSRC],y
        rep #$20
        rts

; is WB_HOST a dotted number? C=1 yes
c_isip: lda NWB
        sta PSRC+2
        stz PSRC
        ldy #WB_HOST
        lda [PSRC],y
        and #$00FF
        tax
        beq @n
@l:     iny
        lda [PSRC],y
        and #$00FF
        cmp #'.'
        beq @k
        cmp #'0'
        bcc @n
        cmp #'9'+1
        bcs @n
@k:     dex
        bne @l
        sec
        rts
@n:     clc
        rts

; "name [a.b.c.d]", or just the number when that is what was typed
c_target:
        jsr k_phost
        jsr c_isip
        bcs @r
        lda #' '
        jsr k_put
        lda #'['
        jsr k_put
        ldx #CTIP
        jsr k_ip
        lda #']'
        jsr k_put
@r:     rts

; ---------- card and errors ----------
; network up. C=1: message printed
c_netup:
        stz NABORT
        JSLF xf_net_start
        bcc @r
        jmp c_nerr
@r:     rts

; message for NERR, with the ones d_neterr has no text for. C=1
c_nerr: lda NERR
        ldx #CS_NLINK
        cmp #8                  ; NE_LINK
        beq @m
        ldx #CS_NTLS
        cmp #9                  ; NE_TLS
        beq @m
        ldx #CS_NCERT
        cmp #10                 ; NE_CERT
        beq @m
        jmp k_neterr
@m:     txa
        jsr c_msg
        sec
        rts

; the card has to be a CoGS. C=1: message printed. Clears what an earlier,
; stopped command may have left on its way
c_cogs: lda NCARD
        cmp #2                  ; NC_COGS
        beq @y
        lda #CS_NEEDCG
        jsr c_msg
        sec
        rts
@y:     JSLF xf_cg_flush
        clc
        rts

; command A with X bytes from CXPRE and the name in WB_HOST (c_cmd), or
; with nothing after it (c_cmd0). Reply in CXBUF. C=1: see cg_tool.
; The card answers RESOLVE, ICMP_PING and TRACEROUTE within 3 to 5 s, so
; they get 15. TCP_PING has no deadline on the card (a filtered port only
; answers when the TCP stack gives up, a minute or more), so c_tcp waits
; 10 s like the card's own port check and then calls it "no answer"
c_cmd:  ldy #900
c_cmdy: sta CXOP
        stx CXPN
        sty CXTMO
        stz CXRAW               ; the panel's extras (cogspanel.inc) stay off
        stz CXDST
        lda #1
        sta CXHOST
        JSLF xf_cg_tool
        rts
c_cmd0: sta CXOP
        stz CXPN
        stz CXHOST
        stz CXRAW
        stz CXDST
        lda #900
        sta CXTMO
        JSLF xf_cg_tool
        rts

; TCP_PING to the port in CXPRE. C=0: reply in CXBUF (result, time,
; address). C=1 and A=3: nothing came in 10 s. C=1 and A=$FF: NERR, CXERR.
; A probe given up on is still open on the card; its late reply is thrown
; away by the flush at the start of the next command
c_tcp:  lda #$0C
        ldx #2
        ldy #600
        jsr c_cmdy
        bcc @r
        lda CXERR
        bne @f
        lda NERR
        cmp #5                  ; NE_TIME
        bne @f
        lda #3
        sec
        rts
@f:     lda #$FF
        sec
@r:     rts

; message for the card's result code A. C=0 for the two a probe can go on
; after (3 no answer, 4 refused), C=1 for the rest
c_cerr: cmp #3
        bne @1
        lda #DS_NTIME
        jsr c_msg
        clc
        rts
@1:     cmp #4
        bne @2
        lda #DS_NCONN
        jsr c_msg
        clc
        rts
@2:     ldx #CS_NLINK
        cmp #1
        beq @m
        ldx #DS_NDNS
        cmp #2
        beq @m
        ldx #CS_OLDFW
        cmp #11
        beq @m
        pha
        lda #DS_NOTH
        jsr c_msg
        pla
        ldx #0
        jsr c_dec
        jsr k_nl
        sec
        rts
@m:     txa
        jsr c_msg
        sec
        rts

; message after cg_tool came back with C=1
c_terr: lda CXERR
        bne @c
        jmp c_nerr
@c:     jsr c_cerr
        sec
        rts

; WB_HOST -> CTIP, all addresses in CXBUF+2, count in CXBUF+1.
; C=1: message printed
c_lookup:
        lda #$0B                ; RESOLVE
        ldx #0
        jsr c_cmd
        bcc @a
        jmp c_terr
@a:     LDAL CXBUF
        and #$00FF
        bne @bad
        LDAL CXBUF+1
        and #$00FF
        bne @ok
        lda #2
@bad:   jsr c_cerr
        sec
        rts
@ok:    LDAL CXBUF+2
        sta CTIP
        LDAL CXBUF+4
        sta CTIP+2
        clc
        rts

; ---------- time ----------
c_tick: pha
        pha
        TOOL $2503              ; GetTick
        pla
        sta DNT0
        pla
        sta DNT0+2
        rts

; wait until a second has gone by since c_tick. C=1: Esc or Ctrl-C
c_pace: JSLF xf_net_esc
        bcs @r
        pha
        pha
        TOOL $2503
        pla
        sec
        sbc DNT0
        tax
        pla
        txa
        cmp #60
        bcc c_pace
        clc
@r:     rts

; ---------- PING [-t] [-n count] host ----------
c_ping: jsr c_opts
        jsr c_need
        bcc *+3
        rts
        jsr c_netup
        bcc *+3
        rts
        lda NCARD
        cmp #2
        beq @cg
        jmp k_ping              ; other cards: GS/OS95's timed connect
@cg:    JSLF xf_cg_flush
        lda DSA_
        ldx DSLN_
        jsr k_host
        jsr c_lookup
        bcc *+3
        rts
        lda #DS_PING1
        jsr c_msg
        jsr c_target
        lda #':'
        jsr k_put
        jsr k_nl
        jsr k_nl
        lda CTCNT
        bne @c1
        lda #4
        sta CTCNT
@c1:    stz CTSENT
        stz CTRECV
        stz CTMAX
        stz CTSUM
        stz CTSUM+2
        stz CTDEAD
        stz CTNOTCP
        lda #$FFFF
        sta CTMIN
@loop:  jsr c_tick
        jsr c_echo
        bcc @rep
        cmp #$FF
        beq @tr
        inc CTSENT              ; the card answered: no echo, refused, ...
        jsr c_cerr
        bcc @next
        jmp c_pstat
@tr:    lda CXERR               ; no frame from the card, or Esc
        bne @te
        lda NERR
        cmp #6                  ; NE_ABRT
        beq @st
@te:    jsr c_terr
@st:    jmp c_pstat
@rep:   inc CTSENT
        inc CTRECV
        lda CTRTT
        cmp CTMIN
        bcs @m1
        sta CTMIN
@m1:    cmp CTMAX
        bcc @m2
        sta CTMAX
@m2:    clc
        adc CTSUM
        sta CTSUM
        bcc @m3
        inc CTSUM+2
@m3:    lda #DS_PREP
        jsr c_msg
        ldx #CTIP
        jsr k_ip
        lda #DS_PTIM
        jsr c_msg
        lda CTRTT
        ldx #0
        jsr c_dec
        lda #DS_PMS
        ldx CTTCP
        beq @m4
        lda #CS_PMSTCP
@m4:    jsr c_msg
@next:  lda CTOPT
        and #1
        bne @pace
        dec CTCNT
        beq @st
@pace:  jsr c_pace
        bcs @st
        jmp @loop

; one echo. C=0: time in CTRTT, address in CTIP. C=1: A = the card's result
; code, or $FF when no reply frame came (NERR, CXERR)
c_echo: stz CTTCP
        lda CTDEAD
        bne @tcp
        lda #$0D                ; ICMP_PING
        ldx #0
        jsr c_cmd
        bcc @rep
        lda CXERR
        cmp #11                 ; UNSUPPORTED: this card has no ICMP
        bne @fail
        inc CTDEAD
        bra @tcp
@rep:   LDAL CXBUF
        and #$00FF
        beq @ok
        cmp #3                  ; no echo came back: many hosts drop ICMP
        bne @bad
@tcp:   lda CTNOTCP             ; one unanswered TCP probe is enough: each
        beq @t1                 ; one holds a connection open on the card
        lda #3
        bra @bad
@t1:    inc CTTCP
        lda #80
        sta CXPRE
        jsr c_tcp
        bcc @t2
        cmp #$FF
        beq @fail
        inc CTNOTCP
        bra @bad
@t2:    LDAL CXBUF
        and #$00FF
        beq @ok
@bad:   sec
        rts
@ok:    LDAL CXBUF+1
        sta CTRTT
        LDAL CXBUF+3
        sta CTIP
        LDAL CXBUF+5
        sta CTIP+2
        clc
        rts
@fail:  lda #$FF
        sec
        rts

; statistics, also after Esc
c_pstat:
        lda CTSENT
        bne @go
        rts
@go:    lda #CS_PST1
        jsr c_msg
        ldx #CTIP
        jsr k_ip
        lda #CS_PST2
        jsr c_msg
        lda CTSENT
        ldx #0
        jsr c_dec
        lda #CS_PST3
        jsr c_msg
        lda CTRECV
        ldx #0
        jsr c_dec
        lda #CS_PST4
        jsr c_msg
        lda CTSENT
        sec
        sbc CTRECV
        pha
        ldx #0
        jsr c_dec
        lda #' '
        jsr k_put
        lda #'('
        jsr k_put
        pla
        ldx CTSENT              ; both under 600, so lost * 100 fits 16 bits
@sc:    cpx #600
        bcc @pc
        lsr
        pha
        txa
        lsr
        tax
        pla
        bra @sc
@pc:    phx
        ldx #100
        jsr k_mul
        plx
        jsr k_div
        ldx #0
        jsr c_dec
        lda #CS_PST5
        jsr c_msg
        lda CTRECV
        beq @r
        lda #CS_PST6
        jsr c_msg
        lda CTMIN
        ldx #0
        jsr c_dec
        lda #CS_PST7
        jsr c_msg
        lda CTMAX
        ldx #0
        jsr c_dec
        lda #CS_PST8
        jsr c_msg
        lda CTSUM               ; average = CTSUM / CTRECV
        sta DSN_
        lda CTSUM+2
        sta DSN_+2
        lda #0
        ldy #32
@l:     asl DSN_
        rol DSN_+2
        rol a
        bcs @s
        cmp CTRECV
        bcc @n
@s:     sbc CTRECV
        inc DSN_
@n:     dey
        bne @l
        lda DSN_
        ldx #0
        jsr c_dec
        lda #DS_PMS
        jmp c_msg
@r:     rts

; ---------- TRACERT [-h hops] host ----------
c_tracert:
        jsr c_opts
        jsr c_need
        bcc *+3
        rts
        jsr c_netup
        bcc *+3
        rts
        jsr c_cogs
        bcc *+3
        rts
        lda DSA_
        ldx DSLN_
        jsr k_host
        jsr c_lookup
        bcc *+3
        rts
        lda CTHOPS
        beq @d
        cmp #65
        bcc @h
@d:     lda #30
        sta CTHOPS
@h:     lda #CS_TRC1
        jsr c_msg
        jsr c_target
        lda #CS_TRC2
        jsr c_msg
        lda CTHOPS
        ldx #0
        jsr c_dec
        lda #CS_TRC3
        jsr c_msg
        lda #1
        sta CTTTL
@loop:  JSLF xf_net_esc
        bcs @abort
        lda CTTTL
        sta CXPRE
        lda #$0E                ; TRACEROUTE: one hop
        ldx #1
        jsr c_cmd
        bcc @rep
        lda CXERR
        bne @te
        lda NERR
        cmp #6
        beq @abort
@te:    jmp c_terr
@abort: lda #DS_NABRT
        jmp c_msg
@rep:   LDAL CXBUF
        and #$00FF
        beq @ok
        jmp c_cerr
@ok:    lda CTTTL
        ldx #3
        jsr c_dec
        LDAL CXBUF+8
        and #2                  ; nobody answered at this hop
        beq @hop
        lda #CS_TRC4
        jsr c_msg
        bra @nx
@hop:   LDAL CXBUF+6
        ldx #6
        jsr c_dec
        lda #CS_TRCMS
        jsr c_msg
        ldx #CXBUF+2
        jsr c_ipb
        jsr k_nl
@nx:    LDAL CXBUF+8
        and #1                  ; that was the target
        bne @done
        lda CTTTL
        cmp CTHOPS
        bcs @done
        inc CTTTL
        jmp @loop
@done:  lda #CS_TRC5
        jmp c_msg

; ---------- NSLOOKUP host ----------
c_nslook:
        jsr c_need
        bcc *+3
        rts
        jsr c_netup
        bcc *+3
        rts
        lda NCARD
        cmp #2
        beq @cg
        jmp k_nslook
@cg:    JSLF xf_cg_flush
        lda DSA_
        ldx DSLN_
        jsr k_host
        lda #CS_NSLS            ; the resolver the card asks
        jsr c_msg
        ldx #NCUR+12
        jsr k_ip
        jsr k_nl
        jsr k_nl
        jsr c_lookup
        bcc *+3
        rts
        LDAL CXBUF+1
        and #$00FF
        sta CTCNT
        lda #DS_NSL1
        jsr c_msg
        jsr k_phost
        jsr k_nl
        stz CTTTL
@l:     lda #DS_NSL2
        jsr c_msg
        lda CTTTL
        asl
        asl
        clc
        adc #CXBUF+2
        tax
        jsr c_ipb
        jsr k_nl
        inc CTTTL
        lda CTTTL
        cmp CTCNT
        bcc @l
        rts

; ---------- PORTCHK host [port] ----------
c_port: jsr c_need
        bcc *+3
        rts
        jsr c_netup
        bcc *+3
        rts
        jsr c_cogs
        bcc *+3
        rts
        lda DSA_
        ldx DSLN_
        jsr k_host
        ldx DSA_
        jsr c_skw
        jsr c_getn
        lda CTNUM
        bne @p
        lda #80
@p:     sta CTPORT
        sta CXPRE
        jsr c_tcp
        bcc @rep
        cmp #3
        beq @fil
        jmp c_terr
@rep:   LDAL CXBUF
        and #$00FF
        beq @open
        cmp #3
        beq @fil
        cmp #4
        beq @clo
        jmp c_cerr
@open:  jsr @pp
        lda #CS_PC1
        jsr c_msg
        ldx #CXBUF+3
        jsr c_ipb
        lda #CS_PC2
        jsr c_msg
        LDAL CXBUF+1
        ldx #0
        jsr c_dec
        lda #CS_PC3
        jmp c_msg
@clo:   jsr @pp
        lda #CS_PC4
        jmp c_msg
@fil:   jsr @pp
        lda #CS_PC5
        jmp c_msg
@pp:    lda #CS_PORT
        jsr c_msg
        lda CTPORT
        ldx #0
        jmp c_dec

; ---------- MYIP: the address here and the one the Internet sees ----------
c_myip: jsr c_netup
        bcc *+3
        rts
        lda #CS_MIP1
        jsr c_msg
        lda NCUR
        ora NCUR+2
        bne @lan
        lda #DS_IPCK
        jsr c_msg
        bra @pub
@lan:   ldx #NCUR
        jsr k_ip
@pub:   jsr k_nl
        lda #CS_MIP2
        jsr c_msg
        lda #c_ipsrv
        jsr c_sethost
        jsr k_resol
        bcc *+3
        rts
        lda #80
        sta DPORT
        stz NTLS
        JSLF xf_tcp_open
        bcc @o
        jmp c_nerr
@o:     lda #c_ipreq
        ldy #WB_REQ
        jsr c_tobuf
        tya
        sec
        sbc #WB_REQ
        sta WCNT
        lda #WB_REQ
        sta WPTR
        JSLF xf_tcp_write
        bcc @w
        JSLF xf_tcp_close
        jmp c_nerr
@w:     stz WPTR
        lda #$1000
        sta NLIM
        stz NSTRM
        inc NQUIET              ; no browser progress line
        JSLF xf_tcp_readall
        php
        stz NQUIET
        JSLF xf_tcp_close
        plp
        bcc @rd
        jmp c_nerr
@rd:    lda NWB
        sta PSRC+2
        stz PSRC
        ldy #0
@f:     tya                     ; the answer is the first line after the header
        clc
        adc #4
        cmp WPTR
        bcs @none
        lda [PSRC],y
        cmp #$0A0D
        bne @fn
        iny
        iny
        lda [PSRC],y
        dey
        dey
        cmp #$0A0D
        beq @body
@fn:    iny
        bra @f
@body:  iny
        iny
        iny
        iny
        stz DNN
@p:     cpy WPTR
        bcs @pe
        lda [PSRC],y
        and #$00FF
        cmp #'.'
        beq @ch
        cmp #':'
        beq @ch
        cmp #'0'
        bcc @pe
        cmp #'9'+1
        bcc @ch
        ora #$0020
        cmp #'a'
        bcc @pe
        cmp #'f'+1
        bcs @pe
@ch:    phy
        jsr k_put
        ply
        iny
        inc DNN
        lda DNN
        cmp #46
        bcc @p
@pe:    lda DNN
        beq @none
        jmp k_nl
@none:  lda #CS_MIPF
        jmp c_msg

c_ipsrv:  .byte 13,"icanhazip.com"
c_ipreq:  .byte c_ipreqe-c_ipreq-1
          .byte "GET / HTTP/1.0",13,10,"Host: icanhazip.com",13,10
          .byte "User-Agent: GSOS95",13,10,13,10
c_ipreqe:
c_tsthost: .byte 11,"example.com"

; ---------- NETTEST: name lookup, a TCP connect, a TLS handshake ----------
c_nettest:
        jsr c_netup
        bcc *+3
        rts
        lda #CS_NT0
        jsr c_msg
        lda #c_tsthost
        jsr c_sethost
        lda #CS_NT1
        jsr c_msg
        JSLF xf_net_resolve
        bcc @d1
        jmp c_nerr              ; no name, no point in the rest
@d1:    lda #CS_NTOK
        jsr c_msg
        lda DIP
        ora DIP+2
        beq @d2
        jsr c_comma
        ldx #DIP
        jsr k_ip
@d2:    jsr k_nl
        lda #CS_NT2
        jsr c_msg
        jsr c_tick
        lda #80
        sta DPORT
        stz NTLS
        JSLF xf_tcp_open
        php
        jsr k_ms
        JSLF xf_tcp_close
        plp
        bcc @t1
        jsr c_nerr
        bra @t3
@t1:    lda DSN_
        pha
        lda #CS_NTOK
        jsr c_msg
        jsr c_comma
        pla
        ldx #0
        jsr c_dec
        lda #CS_MS
        jsr c_msg
@t3:    lda #CS_NT3
        jsr c_msg
        lda NCAPS
        and #2                  ; CAP_TLS
        bne @tls
        lda #CS_NTNA
        jmp c_msg
@tls:   stz NABORT
        lda #443
        sta DPORT
        lda #1
        sta NTLS
        JSLF xf_tcp_open
        php
        JSLF xf_tcp_close
        stz NTLS
        plp
        bcc @t2
        jmp c_nerr
@t2:    lda #CS_NTOK
        jsr c_msg
        lda #CS_NTCRT
        jmp c_msg

; ---------- IPCONFIG [/ALL] ----------
c_ipcfg:
        jsr c_opts
        jsr c_netup
        bcc *+3
        rts
        lda NCARD
        cmp #2
        beq @cg
        jmp k_ipcfg
@cg:    JSLF xf_cg_flush
        lda #$00                ; PING: firmware version
        jsr c_cmd0
        bcc *+5
        jmp c_terr
        LDAL CXBUF
        sta CTSUM
        lda #$01                ; STATUS: free memory, open connections
        jsr c_cmd0
        bcc *+5
        jmp c_terr
        LDAL CXBUF+6
        sta CTMIN
        LDAL CXBUF+8
        and #$00FF
        sta CTMAX
        lda #$08                ; NETINFO: stays in CXBUF for the rest
        jsr c_cmd0
        bcc *+5
        jmp c_terr
        LDAL CXBUF+28           ; SSID length, 0 = cable
        and #$00FF
        cmp #33
        bcc *+5
        lda #32
        sta CTCNT
        lda #DS_IPC0
        jsr c_msg
        lda #DS_IPC1
        jsr c_msg
        lda #CS_IPCS
        jsr c_msg
        lda NCSLOT
        and #$0007
        ldx #0
        jsr c_dec
        lda #CS_IPCF
        jsr c_msg
        lda CTSUM
        and #$00FF
        ldx #0
        jsr c_dec
        lda #'.'
        jsr k_put
        lda CTSUM+1
        and #$00FF
        cmp #100
        bcs @v3
        jsr k_2d
        bra @v
@v3:    ldx #0
        jsr c_dec
@v:     jsr k_nl
        lda #CS_IPC8
        jsr c_msg
        lda CTCNT
        bne @wifi
        lda #CS_IPCE
        jsr c_msg
        bra @ad
@wifi:  lda #CS_IPCW
        jsr c_msg
        ldx #0
@s:     LDALX CXBUF+29
        and #$00FF
        phx
        jsr k_put
        plx
        inx
        cpx CTCNT
        bcc @s
        lda #'"'
        jsr k_put
        jsr c_comma
        LDAL CXBUF+27           ; signal, a signed byte
        and #$00FF
        cmp #$0080
        bcc @pos
        eor #$00FF
        inc a
        pha
        lda #'-'
        jsr k_put
        pla
@pos:   ldx #0
        jsr c_dec
        lda #CS_DBM
        jsr c_msg
@ad:    lda #DS_IPC2
        ldx #CXBUF+1
        jsr @line
        lda #DS_IPC3
        ldx #CXBUF+5
        jsr @line
        lda #DS_IPC4
        ldx #CXBUF+9
        jsr @line
        lda CTOPT
        and #2
        bne @all
        rts
@all:   lda #CS_IPC9
        ldx #CXBUF+13
        jsr @line
        LDAL CXBUF+17
        ORAL CXBUF+19
        beq @mac
        lda #25
        jsr k_spc
        ldx #CXBUF+17
        jsr c_ipb
        jsr k_nl
@mac:   lda #DS_IPC7
        jsr c_msg
        stz CTTTL
@m:     ldx CTTTL
        LDALX CXBUF+21
        and #$00FF
        jsr k_hex2
        inc CTTTL
        lda CTTTL
        cmp #6
        bcs @me
        lda #'-'
        jsr k_put
        bra @m
@me:    jsr k_nl
        ldx CTCNT               ; behind the SSID: Marinetti link, GS address
        LDALX CXBUF+29
        and #$00FF
        beq @mem
        lda #CS_IPCM
        jsr c_msg
        lda CTCNT
        clc
        adc #CXBUF+31
        tax
        jsr c_ipb
        jsr k_nl
@mem:   lda #CS_IPCH
        jsr c_msg
        lda CTMIN
        ldx #0
        jsr c_dec
        lda #CS_KB
        jsr c_msg
        lda #CS_IPCO
        jsr c_msg
        lda CTMAX
        ldx #0
        jsr c_dec
        jmp k_nl
@line:  phx
        jsr c_msg
        plx
        jsr c_ipb
        jmp k_nl

; ---------- far entries: the command table in dos.inc (X4) comes here ----------
xf_c_ping:      jsr c_ping
        rtl
xf_c_nslook:    jsr c_nslook
        rtl
xf_c_ipcfg:     jsr c_ipcfg
        rtl
xf_c_tracert:   jsr c_tracert
        rtl
xf_c_port:      jsr c_port
        rtl
xf_c_myip:      jsr c_myip
        rtl
xf_c_nettest:   jsr c_nettest
        rtl
; HELP NET: the lines for these commands (HELP itself fills the screen with
; GS/OS95's list, its last line names HELP NET). C=1: printed, C=0: plain HELP
xf_c_helpq:
        ldx DSA_
        cpx DSLN_
        bcs @no
        LDALX DSUP_
        cmp #'N'+'E'*256
        bne @no
        inx
        inx
        LDALX DSUP_
        and #$00FF
        cmp #'T'
        bne @no
        lda #CS_HELP
        jsr c_msg
        sec
        rtl
@no:    clc
        rtl

; ---------- the prompt's routines in X4 ----------
k_put:  JSLF xf_x4_put
        rts
k_nl:   JSLF xf_x4_nl
        rts
k_spc:  JSLF xf_d_spc
        rts
k_2d:   JSLF xf_d_2d
        rts
k_hex2: JSLF xf_d_hex2
        rts
k_ip:   JSLF xf_d_ip
        rts
k_host: JSLF xf_d_host
        rts
k_phost: JSLF xf_d_phost
        rts
k_resol: JSLF xf_d_resol
        rts
k_ms:   JSLF xf_d_ms
        rts
k_mul:  JSLF xf_d4_mul
        rts
k_div:  JSLF xf_d4_div
        rts
k_neterr: JSLF xf_d_neterr
        rts
k_ping: JSLF xf_d_ping
        rts
k_nslook: JSLF xf_d_nslook
        rts
k_ipcfg: JSLF xf_d_ipcfg
        rts

; text number A. Below $100: one of GS/OS95's (dosstr.inc, d_msg in X4).
; From $100 on: one of this bank's (doscstr.inc)
c_msg:  cmp #$0100
        bcs @own
        JSLF xf_d_msg
        rts
@own:   and #$00FF
        asl
        tax
        ldy LANG
        bne @en
        TBL cs_de
        bra @p
@en:    TBL cs_en
@p:     jsr yB_kb
        lda [LP2]
        and #$00FF
        sta CTN
        ldy #1
@l:     lda CTN
        beq @r
        lda [LP2],y
        and #$00FF
        phy
        jsr k_put
        ply
        iny
        dec CTN
        bra @l
@r:     rts

; four bytes at X in this bank (the reply buffer) as a.b.c.d
c_ipb:  txa
        jsr yB_kb
        lda [LP2]
        sta CTIPT
        ldy #2
        lda [LP2],y
        sta CTIPT+2
        ldx #CTIPT
        jmp k_ip

; the reply of the last command (cg_tool, cogs.inc), in this bank so that
; the main bank gives up no room for it
CXBUF:  .res CXMAX

        .include "doscstr.inc"
