; ================================================================
; GS/OS95: the CoGS card's driver (bank X11, Rob Perissi and Marc Golombeck).
; cogs.inc in the main bank keeps the search for the card (cg_probe,
; cg_find), the variables, and one jump for each routine here.
;
; Frames as in the CoGS Technical Reference: code, length (2, low byte
; first), payload. Registers: cogs.inc.
;
; One program, several sockets (Technical Reference chapter 5,
; "Demultiplexing"). The browser, mail, FTP control and telnet use socket
; 0, FTP data socket 1, the GS Messenger socket 2, and the card puts the
; frames of all of them in one queue. A frame the caller is not waiting
; for is not thrown away:
;   DATA ($91)    is kept for its socket (gq_buf)
;   CLOSED ($92)  is noted for its socket (gq_cl)
;   ERROR ($93)   with a socket number is noted for that socket
; gc_readall and gc_poll hand over what is kept for their socket before
; they read the card, and report a noted CLOSED or ERROR after that.
;
; The data bank is the main one. Own variables (gq_*) with LDAL/STAL.
; ================================================================
CQSIZE  = 12288                 ; bytes kept for sockets nobody is reading at the moment
CQHDR   = 5                     ; a record: socket (1, $FF = handed over), length (2), handed over (2), data

gq_n:    .word 0                ; bytes of gq_buf in use
gq_live: .word 0                ; records with data still to hand over
gq_cl:   .word 0, 0, 0, 0       ; each socket: 0 open, 1 + reason after CLOSED, $8000 + code after ERROR
gq_buf:  .res CQSIZE

; ---------- far entries (the jumps in cogs.inc, the tools in this bank) ----------
xf_cg_flush:    jsr gc_sync
                rtl
xf_cg_tool:     jsr gc_tool
                rtl
xf_gc_start:    jsr gc_start
                rtl
xf_gc_resolve:  jsr gc_resolve
                rtl
xf_gc_open:     jsr gc_open
                rtl
xf_gc_write:    jsr gc_write
                rtl
xf_gc_readall:  jsr gc_readall
                rtl
xf_gc_poll:     jsr gc_poll
                rtl
xf_gc_close:    jsr gc_close
                rtl
xf_gc_close1:   jsr gc_close1
                rtl
; A = socket: C=1 when data of that socket is kept, or its CLOSED or
; ERROR has come (ftp.inc: file data is here, so "150" is not waited for)
xf_gc_kept:     jsr gq_has
                rtl
; PSRC = the buffer bank
gc_ptr: lda NWB
        sta PSRC+2
        stz PSRC
        rts
; the clock for the waits (NT0, as tm_start and t_elapsed in net.s)
gc_t0:  JSLF xf_net_tick
        sta NT0
        rts
gc_el:  JSLF xf_net_tick
        sec
        sbc NT0
        rts

; ---------- bytes ----------
; the byte A to the card. Waits for room. A card that takes no byte for
; 65,536 looks gets none: a byte written while TX_READY is clear is lost
; and the frame would be one short (chapter 2, "Rules for host code").
; CGBAD is set and the rest of the frame is left out; gc_sent sees it
gc_put: ldx CGBAD
        bne @r
        pha
        ldx NSLOTX
        ldy #0
@w:     sep #$20
        lda f:CIO+C_STAT,x
        rep #$20
        and #$0040
        bne @ok
        dey
        bne @w
        pla
        lda #1
        sta CGBAD
@r:     rts
@ok:    pla
        sep #$20
        sta f:CIO+C_DATA,x
        rep #$20
        rts
; after a command went out: C=1 when it did not go out whole. The parser
; forgets the part it has
gc_sent:
        lda CGBAD
        bne @bad
        clc
        rts
@bad:   stz CGBAD
        jsr gc_flush
        lda #NE_TIME
        sta NERR
        sec
        rts

; the card's next byte -> A. Waits CGTMO ticks at most, Esc ends it. C=1: none
gc_get: ldx NSLOTX
        sep #$20
        lda f:CIO+C_STAT,x
        bmi @rd
        rep #$20
        jsr gc_t0
@w:     ldx NSLOTX
        sep #$20
        lda f:CIO+C_STAT,x
        bmi @rd
        rep #$20
        JSLF xf_net_esc
        bcs @r
        jsr gc_el
        cmp CGTMO
        bcc @w
        lda #NE_TIME
        sta NERR
        sec
@r:     rts
@rd:    lda f:CIO+C_DATA,x
        rep #$20
        and #$00FF
        clc
        rts

; a frame's first three bytes out: A = code, X = length
gc_hdr_out:
        phx
        jsr gc_put
        lda 1,s
        jsr gc_put
        pla
        xba
        jmp gc_put

; a frame's first three bytes in -> CGOP, CGLEN. C=1: none
gc_hdr: jsr gc_get
        bcs @r
        sta CGOP
        jsr gc_get
        bcs @r
        sta CGLEN
        jsr gc_get
        bcs @r
        xba
        ora CGLEN
        sta CGLEN
        clc
@r:     rts

; CGLEN bytes in, the first 32 to CGBUF
gc_buf: stz CGI
@l:     lda CGI
        cmp CGLEN
        bcs @d
        jsr gc_get
        bcs @r
        ldx CGI
        cpx #32
        bcs @n
        sep #$20
        sta CGBUF,x
        rep #$20
@n:     inc CGI
        bra @l
@d:     clc
@r:     rts

; the card's error code A -> NERR
gc_err: ldx #NE_CONN
        cmp #1
        bne @1
        ldx #NE_LINK
@1:     cmp #2
        bne @2
        ldx #NE_DNS
@2:     cmp #3
        bne @3
        ldx #NE_TIME
@3:     cmp #5
        bne @5
        ldx #NE_TLS
@5:     cmp #6
        bne @6
        ldx #NE_CERT
@6:     stx NERR
        rts

; ---------- frames ----------
; The rest of a frame whose first three bytes are in CGOP and CGLEN.
; DATA: the socket goes to CGSK and CGLEN is what is still in the card;
; the caller reads it or keeps it (gq_take). Every other frame: payload
; to CGBUF, and CLOSED and ERROR are noted for their socket. C=1: the
; card stopped in the middle
gc_rest:
        lda CGOP
        cmp #$91
        bne @o
        lda #$00FF
        sta CGSK
        lda CGLEN
        beq @ok
        jsr gc_get
        bcs @r
        sta CGSK
        dec CGLEN
        clc
        rts
@o:     jsr gc_buf
        bcs @r
        lda CGLEN
        cmp #2
        bcc @ok
        lda CGBUF
        and #$00FF
        cmp #4
        bcs @ok
        asl
        tax
        lda CGOP
        cmp #$92
        beq @cl
        cmp #$93
        bne @ok
        lda CGBUF+1
        and #$00FF
        ora #$8000
        STALX gq_cl
        bra @ok
@cl:    LDALX gq_cl             ; (an ERROR before it stays)
        bmi @ok
        lda CGBUF+1
        and #$00FF
        inc a
        STALX gq_cl
@ok:    clc
@r:     rts
; the same, and DATA is kept for its socket
gc_restq:
        jsr gc_rest
        bcs @r
        lda CGOP
        cmp #$91
        beq gq_take
        clc
@r:     rts

; ---------- what is kept ----------
; the CGLEN bytes of a DATA frame for socket CGSK, still in the card, go
; to the store. With no room left that socket ends with an error (9, as
; the card's own BUF_OVERRUN): a connection that fails can be seen, a
; hole in its data cannot. C=1: the card stopped in the middle
gq_take:
        lda CGLEN
        bne @some
        clc
        rts
@some:  lda CGSK
        cmp #4
        bcs @drop
        lda CGLEN
        clc
        adc #CQHDR
        jsr gq_fit
        bcs @full
        LDAL gq_n
        tax
        sep #$20
        lda CGSK
        STALX gq_buf
        rep #$20
        lda CGLEN
        STALX gq_buf+1
        lda #0
        STALX gq_buf+3
        txa
        clc
        adc #CQHDR
        sta CGQX
@l:     jsr gc_get
        bcs @r                  ; (nothing of a frame that stopped short is kept)
        ldx CGQX
        sep #$20
        STALX gq_buf
        rep #$20
        inc CGQX
        dec CGLEN
        bne @l
        lda CGQX
        STAL gq_n
        INCL gq_live
        clc
@r:     rts
@full:  lda CGSK
        asl
        tax
        lda #$8009
        STALX gq_cl
@drop:  jsr gc_get
        bcs @r
        dec CGLEN
        bne @drop
        clc
        rts

; room for A bytes? Records that were handed over are taken out first
; if need be. C=1: no
gq_fit: sta CGQR
        LDAL gq_n
        clc
        adc CGQR
        cmp #CQSIZE+1
        bcc @r
        jsr gq_pack
        LDAL gq_n
        clc
        adc CGQR
        cmp #CQSIZE+1
@r:     rts
gq_pack:
        stz CGQX                ; from
        stz CGQC                ; to
@rec:   lda CGQX
        CMPL gq_n
        bcs @done
        tax
        LDALX gq_buf+1
        clc
        adc #CQHDR
        sta CGQD
        LDALX gq_buf
        and #$00FF
        cmp #$00FF
        beq @adv
        lda CGQX
        cmp CGQC
        beq @same
        ldy CGQD
        ldx CGQX
@c:     sep #$20
        LDALX gq_buf
        phx
        ldx CGQC
        STALX gq_buf
        plx
        rep #$20
        inx
        inc CGQC
        dey
        bne @c
        bra @adv
@same:  lda CGQC
        clc
        adc CGQD
        sta CGQC
@adv:   lda CGQX
        clc
        adc CGQD
        sta CGQX
        bra @rec
@done:  lda CGQC
        STAL gq_n
        rts

; socket A starts or ends a connection: nothing of the one before is left
gq_purge:
        cmp #4
        bcs gq_dr
        pha
        asl
        tax
        lda #0
        STALX gq_cl
        pla
; the data kept for socket A goes (a CLOSED or ERROR noted for it stays)
gq_drop:
        sta CGQD
        ldx #0
@rec:   txa
        CMPL gq_n
        bcs @e
        LDALX gq_buf
        and #$00FF
        cmp CGQD
        bne @n
        sep #$20
        lda #$FF
        STALX gq_buf
        rep #$20
        DECL gq_live
@n:     stx CGQX
        LDALX gq_buf+1
        clc
        adc #CQHDR
        adc CGQX
        tax
        bra @rec
@e:     LDAL gq_live
        bne gq_dr
        STAL gq_n
gq_dr:  rts

; A = socket: C=1 when a record of it is kept or its end is noted
gq_has: sta CGQD
        asl
        tax
        LDALX gq_cl
        bne @y
        ldx #0
@rec:   txa
        CMPL gq_n
        bcs @no
        LDALX gq_buf
        and #$00FF
        cmp CGQD
        beq @y
        stx CGQX
        LDALX gq_buf+1
        clc
        adc #CQHDR
        adc CGQX
        tax
        bra @rec
@no:    clc
        rts
@y:     sec
        rts

; what is kept for socket NSOCK goes to the caller's buffer, WPTR up to
; NLIM (PSRC = the buffer bank). A record that does not fit stays, with
; the part that went counted off. CGADD = 1 when anything went
gq_give:
        ldx #0
@rec:   txa
        CMPL gq_n
        bcc @in
        rts
@in:    LDALX gq_buf
        and #$00FF
        cmp NSOCK
        beq @mine
        jmp @next
@mine:  lda NLIM
        sec
        sbc WPTR
        bcc @r0
        beq @r0
        sta CGQR
        LDALX gq_buf+1
        sec
        SBCLX gq_buf+3
        cmp CGQR
        bcc @all
        lda CGQR
        bra @all
@r0:    rts
@all:   sta CGQC
        sta CGQD
        lda #1
        sta CGADD
        stx CGQX
        txa
        clc
        adc #CQHDR
        ADCLX gq_buf+3
        tax
        ldy WPTR
@c:     sep #$20
        LDALX gq_buf
        sta [PSRC],y
        rep #$20
        inx
        iny
        dec CGQC
        bne @c
        sty WPTR
        ldx CGQX
        LDALX gq_buf+3
        clc
        adc CGQD
        STALX gq_buf+3
        CMPLX gq_buf+1
        bcc @r                  ; the caller's buffer is full
        sep #$20
        lda #$FF
        STALX gq_buf
        rep #$20
        DECL gq_live
        LDAL gq_live
        bne @nx
        STAL gq_n
@r:     rts
@nx:    ldx CGQX
@next:  stx CGQX
        LDALX gq_buf+1
        clc
        adc #CQHDR
        adc CGQX
        tax
        jmp @rec

; ---------- replies ----------
; Wait for frame A. Other frames are kept, noted or passed over
; (gc_restq). Its payload is in CGBUF. CONNECTED, SEND_ACK and CLOSED
; count only when they name socket NSOCK. An ERROR ($93) for this socket
; or for none ends the wait with C=1
gc_wait:
        sta CGWANT
        jsr gc_sent
        bcs @r
@f:     jsr gc_hdr
        bcs @r
        jsr gc_restq
        bcs @r
        lda CGOP
        cmp CGWANT
        beq @got
        cmp #$93
        bne @f
        lda CGBUF
        and #$00FF
        cmp NSOCK
        beq @err
        cmp #$00FF
        bne @f
@err:   lda CGBUF+1
        and #$00FF
        jsr gc_err
        sec
        rts
@got:   cmp #$90
        beq @sk
        cmp #$9A
        beq @sk
        cmp #$92
        bne @ok
@sk:    lda CGBUF
        and #$00FF
        cmp NSOCK
        bne @f
@ok:    clc
@r:     rts

; The frame parser starts again (CONTROL bit 3, chapter 2). What the card
; has queued for the GS stays where it is: it may be another socket's
gc_flush:
        ldx NSLOTX
        sep #$20
        lda #$08
        sta f:CIO+C_CTRL,x
        rep #$20
        ldy #2000
@d:     dey
        bne @d
        rts
; the frames that are waiting are read (and kept, noted or passed over),
; so a reply that came too late for an earlier command is not taken for
; the next one's
gc_drain:
        lda #60
        sta CGTMO
        lda #64
        sta CGI+0
@l:     ldx NSLOTX
        sep #$20
        lda f:CIO+C_STAT,x
        rep #$20
        and #$0080
        beq @r
        jsr gc_hdr
        bcs @r
        lda CGI
        pha
        jsr gc_restq
        pla
        sta CGI
        bcs @r
        dec CGI+0
        bne @l
@r:     rts
; before a command with one reply (gc_tool, the Internet window's stream)
gc_sync:
        jsr gc_flush
        jmp gc_drain

; ---------- the card at the start: PING, NETINFO ----------
gc_start:
        lda #0
        STAL gq_n
        STAL gq_live
        STAL gq_cl
        STAL gq_cl+2
        STAL gq_cl+4
        STAL gq_cl+6
        stz CGBAD
        jsr gc_flush
        lda #120
        sta CGTMO
        lda #$00                ; PING
        ldx #0
        jsr gc_hdr_out
        lda #$80
        jsr gc_wait
        bcc @p
        lda #NE_CARD
        sta NERR
        rts
@p:     lda CGBUF
        sta CGFW
        lda #$08                ; NETINFO
        ldx #0
        jsr gc_hdr_out
        lda #$88
        jsr gc_wait
        bcs @r
        lda CGBUF
        and #$00FF
        sta CGLNK
        ldx #0                  ; address, mask, gateway, DNS
@c:     lda CGBUF+1,x
        sta NCUR,x
        inx
        inx
        cpx #16
        bcc @c
        lda CGBUF+28            ; length of the network's name: 0 = cable
        and #$00FF
        beq @k
        lda #1
@k:     sta CGWIFI
        lda #1
        sta NDHOK
        lda CGLNK
        cmp #2
        beq @ok
        lda #NE_LINK
        sta NERR
        sec
        rts
@ok:    clc
@r:     rts

; ---------- the name in WB_HOST -> DIP ----------
gc_resolve:
        jsr gc_drain            ; (an answer to a RESOLVE that was given up is not this one's)
        lda #600
        sta CGTMO
        jsr gc_ptr
        ldy #WB_HOST
        lda [PSRC],y
        and #$00FF
        tax
        lda #$0B
        jsr gc_hdr_out
        jsr gc_host
        lda #$8B
        jsr gc_wait
        bcs @r
        lda CGBUF
        and #$00FF
        bne @bad
        lda CGBUF+1
        and #$00FF
        beq @bad
        lda CGBUF+2
        sta DIP
        lda CGBUF+4
        sta DIP+2
        clc
        rts
@bad:   lda #NE_DNS
        sta NERR
        sec
@r:     rts

; the bytes of the name in WB_HOST out
gc_host:
        jsr gc_ptr
        ldy #WB_HOST
        lda [PSRC],y
        and #$00FF
        sta CGI+0
        beq @r
        iny
@l:     lda [PSRC],y
        phy
        jsr gc_put
        ply
        iny
        dec CGI+0
        bne @l
@r:     rts

; ---------- connect socket NSOCK to WB_HOST:DPORT, NTLS = with TLS ----------
gc_open:
        jsr gc_drain
        lda NSOCK               ; nothing of an earlier connection on this socket is left
        jsr gq_purge
        lda #2400               ; 40 s (the TLS handshake)
        sta CGTMO
        jsr gc_ptr
        ldy #WB_HOST
        lda [PSRC],y
        and #$00FF
        clc
        adc #5
        tax
        lda #$10                ; CONNECT
        jsr gc_hdr_out
        lda NSOCK
        jsr gc_put
        lda NTLS                ; bit 0: TLS (the certificate is checked)
        and #1
        jsr gc_put
        lda DPORT
        jsr gc_put
        lda DPORT
        xba
        jsr gc_put
        jsr gc_ptr
        ldy #WB_HOST
        lda [PSRC],y
        jsr gc_put
        jsr gc_host
        lda #$90                ; CONNECTED
        jsr gc_wait
        bcs @gone
        lda CGBUF+1
        and #$00FF
        bne @bad
        lda NSOCK               ; (a CLOSED of the connection before, read on the way here)
        jsr gq_purge
        clc
        rts
@bad:   jsr gc_err
        sec
        rts
; Esc, or no answer in 40 s. The card is still connecting and will answer
; (chapter 3, "Deferred replies and polling"). CLOSE frees the socket, so
; that CONNECTED does not come later and answer the next CONNECT with the
; connection to this host
@gone:  lda NERR
        pha
        jsr gc_close1
        pla
        sta NERR
        sec
        rts

; ---------- send WCNT bytes from WPTR ----------
gc_write:
        lda WCNT
        bne @go
        clc
        rts
@go:    lda #40
        sta CGRETRY
@again: lda #600
        sta CGTMO
        lda WCNT
        inc a
        tax
        lda #$11                ; SEND
        jsr gc_hdr_out
        lda NSOCK
        jsr gc_put
        jsr gc_ptr
        ldy WPTR
        lda WCNT
        sta CGI+0
@l:     lda [PSRC],y
        phy
        jsr gc_put
        ply
        iny
        dec CGI+0
        bne @l
        lda #$9A                ; SEND_ACK
        jsr gc_wait
        bcs @r
        lda CGBUF+1
        and #$00FF
        beq @ok
        cmp #9                  ; BUF_OVERRUN (Appendix A): the card's send buffer is full and
        bne @bad                ; took nothing of this SEND. The socket is open: the same bytes
        dec CGRETRY             ; again a little later
        beq @bad
        jsr gc_t0
@p:     JSLF xf_net_esc
        bcs @r
        jsr gc_el
        cmp #6
        bcc @p
        bra @again
@bad:   jsr gc_err
        sec
        rts
@ok:    clc
@r:     rts

; ---------- receive until CLOSED: to WPTR, up to NLIM at most ----------
; NSTRM (a file): returns with NFULL = 1 when there is no room for one
; more block, and is called again. Else what does not fit is cut
gc_readall:
        stz NFULL
        lda #1200               ; 20 s with nothing from the card
        sta CGTMO
        jsr gc_ptr
        stz CGADD
@top:   jsr gq_give             ; what was kept for this socket while another was read
        lda CGADD
        beq @cl
        stz CGADD
        lda NSTRM
        beq @cl
        lda NLIM
        sec
        sbc WPTR
        cmp #1025
        bcs @cl
        lda #1
        sta NFULL
        clc
        rts
@cl:    lda WPTR
        cmp NLIM
        bcc @c2
        lda NSTRM
        bne @c2
        lda NSOCK               ; full, and no file: the rest is cut
        jsr gq_drop
@c2:    lda NSOCK
        asl
        tax
        LDALX gq_cl
        beq @rd
        bmi @er
        clc                     ; CLOSED
        rts
@er:    and #$00FF
        jsr gc_err
        sec
        rts
@rd:    jsr gc_hdr
        bcc @h
        rts
@h:     jsr gc_rest
        bcc @h2
        rts
@h2:    lda CGOP
        cmp #$91
        beq @data
        cmp #$93
        bne @top
        lda CGBUF               ; an ERROR that names no socket
        and #$00FF
        cmp #$00FF
        bne @top
        lda CGBUF+1
        and #$00FF
        jsr gc_err
        sec
        rts
@data:  lda CGSK
        cmp NSOCK
        beq @own
        jsr gq_take             ; another socket's: kept for it
        bcs @dr
        jmp @top
@dr:    rts
@own:   lda CGLEN
        bne @o1
        jmp @top
@o1:    lda #1
        sta CGADD
@b:     jsr gc_get
        bcc @b1
        rts
@b1:    ldy WPTR
        cpy NLIM
        bcs @nx
        sep #$20
        sta [PSRC],y
        rep #$20
        inc WPTR
@nx:    dec CGLEN
        bne @b
        lda NQUIET
        beq @pg
        jmp @top
@pg:    JSLF xf_web_prog
        jsr gc_ptr
        jmp @top

; ---------- close (FTP data: then socket 0 as well) ----------
gc_close:
        jsr gc_close1
        lda NSOCK
        beq @r
        cmp #2                  ; the Messenger: its own only
        beq @r
        stz NSOCK
        bra gc_close
@r:     clc
        rts
; socket NSOCK only. The card answers every CLOSE with CLOSED for that
; socket (chapter 4); a second is waited for it, Esc or not, and frames
; of other sockets on the way are kept
gc_close1:
        lda NERR
        pha
        lda NABORT
        pha
        stz NABORT
        lda #60
        sta CGTMO
        lda #$12
        ldx #1
        jsr gc_hdr_out
        lda NSOCK
        jsr gc_put
        lda #$92
        jsr gc_wait
        lda NSOCK
        jsr gq_purge
        pla
        ora NABORT
        sta NABORT
        pla
        sta NERR
        clc
        rts

; ---------- without waiting: the frames that are there (telnet, the Messenger, mail) ----------
; To WPTR up to NLIM. What does not fit is kept for the next call.
; C=1: the connection is closed, or an error
gc_poll:
        lda #120
        sta CGTMO
        jsr gc_ptr
@top:   jsr gq_give
        lda WPTR
        cmp NLIM
        bcc @room
        clc                     ; the caller's buffer is full
        rts
@room:  lda NSOCK
        asl
        tax
        LDALX gq_cl
        bne @x
        ldx NSLOTX
        sep #$20
        lda f:CIO+C_STAT,x
        rep #$20
        and #$0080
        beq @ok
        jsr gc_hdr
        bcs @x
        jsr gc_rest
        bcs @x
        lda CGOP
        cmp #$91
        beq @data
        cmp #$93
        bne @top
        lda CGBUF
        and #$00FF
        cmp #$00FF
        bne @top
@x:     sec
        rts
@data:  lda CGSK
        cmp NSOCK
        bne @keep
        lda NLIM
        sec
        sbc WPTR
        cmp CGLEN
        bcc @keep               ; more than fits: through the store, where the rest stays
        lda CGLEN
        beq @top
@b:     jsr gc_get
        bcs @x
        ldy WPTR
        sep #$20
        sta [PSRC],y
        rep #$20
        inc WPTR
        dec CGLEN
        bne @b
        bra @top
@keep:  jsr gq_take
        bcs @x2
        lda CGSK                ; another socket's data: back to the caller,
        cmp NSOCK               ; who may want it first (FTP: the file before
        bne @ok                 ; the "226" line)
        jmp @top
@ok:    clc
        rts
@x2:    sec
        rts

; ---------- the IIgs clock from the card's (ntp_once) ----------
; LOCALTIME (chapter 4): valid, automatic, seconds since 1904 in the
; card's own time zone. A card with no time yet changes nothing, and
; neither does one whose owner switched its automatic clock off. NERR
; stays as it was
xf_gc_clock:
        lda NERR
        pha
        jsr gc_drain
        lda #180
        sta CXTMO
        stz CXRAW
        stz CXPN
        stz CXHOST
        stz CXDST
        lda #$0F
        sta CXOP
        jsr gc_tool
        bcs @r
        lda CXLEN
        cmp #6
        bcc @r
        LDAL CXBUF
        and #$00FF
        beq @r                  ; the card has no time yet
        LDAL CXBUF
        and #$FF00
        beq @r                  ; the owner switched the card's clock setting off
        LDAL CXBUF+2
        sta NT_S
        LDAL CXBUF+4
        sta NT_S+2
        JSLF xf_nt_write
@r:     pla
        sta NERR
        rtl

; ---------- one command, one reply (doscogs.inc, cogspanel.inc, netdlg.inc) ----------
; CXOP = code, CXPN bytes from CXPRE, then the name in WB_HOST if CXHOST,
; then CXRAW bytes from the buffer bank at CXSRC (the panel's Wi-Fi join).
; Waits for the frame CXOP+$80 and keeps its first CXMAX bytes in CXBUF,
; or with CXDST set its first CXDMAX bytes in the buffer bank at CXDST.
; Length in CXLEN. C=1: NERR is set; CXERR = the card's error code if it
; answered with ERROR ($93), 0 for a timeout or Esc
gc_tool:
        stz CXERR
        stz CXLEN
        lda CXTMO
        sta CGTMO
        lda CXPN
        clc
        adc CXRAW
        sta CXI
        lda CXHOST
        beq @n
        jsr gc_ptr
        ldy #WB_HOST
        lda [PSRC],y
        and #$00FF
        clc
        adc CXI
        sta CXI
@n:     ldx CXI
        stz CXI
        lda CXOP
        jsr gc_hdr_out
@p:     ldx CXI
        cpx CXPN
        bcs @h
        lda CXPRE,x
        jsr gc_put
        inc CXI
        bra @p
@h:     lda CXHOST
        beq @raw
        jsr gc_host
@raw:   stz CXI
@q:     lda CXI
        cmp CXRAW
        bcs @sn
        jsr gc_ptr
        lda CXI
        clc
        adc CXSRC
        tay
        lda [PSRC],y
        and #$00FF
        jsr gc_put
        inc CXI
        bra @q
@sn:    jsr gc_sent
        bcc @w
        rts
@w:     jsr gc_hdr
        bcc *+3
        rts
        lda CGOP
        eor CXOP
        cmp #$0080
        beq @got
        jsr gc_restq
        bcs @r
        lda CGOP
        cmp #$93
        bne @w
        lda CGBUF               ; an ERROR that names no socket is this command's (chapter 5)
        and #$00FF
        cmp #$00FF
        bne @w
        lda CGBUF+1
        and #$00FF
        sta CXERR
        jsr gc_err
        sec
        rts
@got:   stz CXI
@g:     lda CXI
        cmp CGLEN
        bcs @d
        jsr gc_get
        bcs @r
        ldx CXDST
        bne @big
        ldx CXI
        cpx #CXMAX
        bcs @s
        sep #$20
        STALX CXBUF
        rep #$20
        bra @s
@big:   ldx CXI
        cpx CXDMAX
        bcs @s
        pha
        jsr gc_ptr
        lda CXI
        clc
        adc CXDST
        tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
@s:     inc CXI
        bra @g
@d:     lda CGLEN
        sta CXLEN
        clc
@r:     rts
