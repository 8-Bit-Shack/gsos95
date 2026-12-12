; ================================================================
; GS/OS95: CoGS-Karte (Raspberry Pi Pico 2 W, Teil von net.s)
; 16 Register ab $C080+n*16: +0 DATA, +1 STATUS, +2/+3 RXLO/RXHI, +4 CONTROL,
; +5 ID ($A2), +6 VERSION. Rahmen: Code, Laenge (2, LE), Inhalt.
; Die Karte erledigt DNS, TCP und TLS selbst (Socket 0 fuer den Browser).
; Alle Zugriffe absolut lang indiziert (keine Blindlesezyklen auf DATA).
; Hier (Hauptbank): Karte suchen, Variablen, Sprungstellen. Der Treiber
; selbst steht in cogsdrv.inc (Bank X11).
; ================================================================
CIO     = $E0C080
C_DATA  = 0
C_STAT  = 1
C_CTRL  = 4
C_ID    = 5
C_VER   = 6

        .pushseg
        .segment "BSS"
CGOP:   .res 2
CGLEN:  .res 2
CGI:    .res 2
CGWANT: .res 2
CGTMO:  .res 2
CGBUF:  .res 34
CGFW:   .res 2                  ; Firmware: Haupt-/Nebennummer
CGLNK:  .res 2                  ; 2 = verbunden
CGWIFI: .res 2                  ; 1 = WLAN, 0 = Kabel
CGSMALL: .res 2                 ; FTP-Steuerung: kleiner Puffer reicht (Antwortzeilen)
CXOP:   .res 2                  ; cg_tool: command code
CXPN:   .res 2                  ; bytes from CXPRE sent first (0..4)
CXPRE:  .res 4
CXHOST: .res 2                  ; 1 = the name in WB_HOST follows
CXTMO:  .res 2                  ; ticks to wait for each reply byte
CXERR:  .res 2                  ; the card's error code from $93 (0 = none)
CXLEN:  .res 2                  ; length of the reply
CXI:    .res 2
CXRAW:  .res 2                  ; bytes sent after CXPRE from the buffer bank at CXSRC
CXSRC:  .res 2
CXDST:  .res 2                  ; not 0: the reply goes to the buffer bank at CXDST
CXDMAX: .res 2                  ; and this many bytes of it are kept
CGSK:   .res 2                  ; cogsdrv.inc: the socket of the DATA frame being read
CGQX:   .res 2                  ; and its work cells for the store of kept frames
CGQR:   .res 2
CGQC:   .res 2
CGQD:   .res 2
CGADD:  .res 2                  ; 1 = the caller's buffer got bytes
CGBAD:  .res 2                  ; 1 = the card took no byte: the command did not go out whole
CGRETRY: .res 2
        .popseg
CXMAX   = 96                    ; reply bytes kept (CXBUF, in bank X11 with the tools that read it)

; CoGS im Slot NCSLOT? C=0 ja (nur Lesezugriffe)
cg_probe:
        lda NCSLOT
        and #$0007
        beq @no
        asl
        asl
        asl
        asl
        sta NSLOTX
        tax
        sep #$20
        lda f:CIO+C_ID,x
        cmp #$A2
        bne @no8
        lda f:CIO+C_VER,x
        beq @no8
        lda f:CIO+C_STAT,x
        cmp #$FF
        beq @no8
        rep #$20
        clc
        rts
@no8:   rep #$20
@no:    sec
        rts

; CoGS suchen: erst der Slot aus NCSLOT, dann 7, 5, 4, 3, 2, 1 (von Rob Perissi).
; Slot 6 nicht (die IWM antwortet bei $C0E0-$C0EF, ein Lesen bewegt ihre
; Phasenleitungen). Gefunden: NCSLOT = Slot, NSLOTX gesetzt, C=0. Sonst NCSLOT wie vorher, C=1
cg_find:
        jsr cg_probe
        bcc @r
        lda NCSLOT
        pha
        ldx #0
@l:     lda cg_slots,x
        and #$00FF
        beq @no
        phx
        sta NCSLOT
        jsr cg_probe
        plx
        bcc @ok
        inx
        bra @l
@no:    pla
        sta NCSLOT
        sec
        rts
@ok:    pla
        clc
@r:     rts
        .pushseg
        .segment "RODATA"
cg_slots: .byte 7, 5, 4, 3, 2, 1, 0
        .popseg

; ---------- the driver is in bank X11 (cogsdrv.inc) ----------
cg_flush:       JSLF xf_cg_flush
                rts
cg_tool:        JSLF xf_cg_tool
                rts
cg_start:       JSLF xf_gc_start
                rts
cg_resolve:     JSLF xf_gc_resolve
                rts
cg_open:        JSLF xf_gc_open
                rts
cg_write:       JSLF xf_gc_write
                rts
cg_readall:     JSLF xf_gc_readall
                rts
cg_poll:        JSLF xf_gc_poll
                rts
cg_close:       JSLF xf_gc_close
                rts
cg_close1:      JSLF xf_gc_close1
                rts
