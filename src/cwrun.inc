; ================================================================
; GS/OS95: starting CoGS Web (the full-screen browser for the CoGS card,
; *:CoGS.Web), part of x4.s. The program itself is not part of GS/OS95;
; without it Start > Programs > Internet > CoGS Web says it was not found.
; ================================================================
; ---------- a black desktop while CoGS Web starts and quits ----------
; The Window Manager draws its desktop when a program starts it and when
; the program's window closes. For CoGS.Web that was a second of the
; system's desktop before the first page, and after Quit all the time
; GS/OS95 takes to load again. A desktop message (Message Center type 2,
; format 0 = pattern) makes that black. The message is 42 bytes; the word
; behind the pattern marks it as this one, so the next start of GS/OS95
; takes it out again and no other program gets a black desktop.
CWD_LEN = 42
CWD_SIG = $9595

; before a program is launched (launchbuf): is it CoGS.Web? Then the message
xf_cw_desk:
        ldx launchbuf
        cpx #8
        bcs @n1
@no:    rtl
@n1:    lda launchbuf+2-8,x     ; capitals, '.' comes out as $0E
        and #$DFDF
        cmp #$4F43              ; "CO"
        bne @no
        lda launchbuf+2-6,x
        and #$DFDF
        cmp #$5347              ; "GS"
        bne @no
        lda launchbuf+2-4,x
        and #$DFDF
        cmp #$570E              ; ".W"
        bne @no
        lda launchbuf+2-2,x
        and #$DFDF
        cmp #$4245              ; "EB"
        bne @no
        lda #CWD_LEN
        jsr cwd_new
        bcc @h
        rtl
@h:     lda [LP]                ; the message: all zero is a black pattern
        sta PSRC
        ldy #2
        lda [LP],y
        sta PSRC+2
        ldy #CWD_LEN-2
        lda #CWD_SIG
        sta [PSRC],y
        lda #0
@z:     dey
        dey
        sta [PSRC],y
        bne @z
        pea 1                   ; add
        pea 2                   ; type 2: the desktop
        lda MSGH+2
        pha
        lda MSGH
        pha
        TOOL $1501              ; MessageCenter
        jsr cwd_free
        rtl

; at the start of GS/OS95: the message of xf_cw_desk goes, if it is there
xf_cw_undesk:
        lda #2
        jsr cwd_new
        bcc @h
        rtl
@h:     pea 2                   ; get
        pea 2
        lda MSGH+2
        pha
        lda MSGH
        pha
        TOOL $1501              ; MessageCenter
        bcs @f
        lda [LP]                ; (a shorter message: the word read is not ours)
        sta PSRC
        ldy #2
        lda [LP],y
        sta PSRC+2
        ldy #CWD_LEN-2
        lda [PSRC],y
        cmp #CWD_SIG
        bne @f
        pea 3                   ; delete
        pea 2
        pea 0
        pea 0
        TOOL $1501              ; MessageCenter
@f:     jsr cwd_free
        rtl

; a handle of A bytes -> MSGH and LP. C=1: none
cwd_new:
        sta RUNN
        pha
        pha
        pea $0000
        lda RUNN
        pha
        lda USERID
        pha
        pea $0000               ; not locked: the Message Center sets its size
        pea $0000
        pea $0000
        TOOL $0902              ; NewHandle
        pla
        sta LP
        sta MSGH
        pla
        sta LP+2
        sta MSGH+2
        rts
cwd_free:
        lda MSGH+2
        pha
        lda MSGH
        pha
        TOOL $1002              ; DisposeHandle
        rts

; Start > Programs > Internet > CoGS Web: *:CoGS.Web, as a shortcut to it
xf_cw_start:
        jsr cw_try
        bcs @nf
        lda gfi_pb+8
        sta runent
        lda gfi_pb+10
        sta runent+2
        lda #runent
        JSLF xf_path_open
        rtl
@nf:    lda #RUNMSG
        CALL show_msg
        rtl
; C=0: CoGS.Web is on the start volume
xf_cw_have:
        jsr cw_try
        rtl
cw_try: lda #10
        sta boss
        lda #$3A2A              ; "*:"
        sta boss+2
        lda #$6F43              ; "Co"
        sta boss+4
        lda #$5347              ; "GS"
        sta boss+6
        lda #$572E              ; ".W"
        sta boss+8
        lda #$6265              ; "eb"
        sta boss+10
        ldx #boss
        jmp run_try
