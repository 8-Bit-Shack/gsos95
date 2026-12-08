; ---------- 2.1.96: XM (FastTracker 2) -> MOD, siehe tools/cvref.py xm() ----------
XM_MP  = 256                    ; Muster der Datei
xm_scan:
        lda #17
        STAL CVTO
        lda #0
        STAL CVO
        STAL CVO+2
        ldx #CV_MAXSMP*2-2
@cz:    STALX CVSF
        STALX CVSL
        STALX CVSXR
        STALX CVSXF
        dex
        dex
        bpl @cz
        ldx #8*6-2              ; Effektgedaechtnis (8 Kanaele x A/1/2)
@mz:    STALX ZXMM
        dex
        dex
        bpl @mz
        ldy #60
        jsr cv_w
        STAL ZXHS
        ldy #64
        jsr cv_w
        STAL ZXSL
        ldy #68
        jsr cv_w
        STAL ZXNC
        ldy #70
        jsr cv_w
        STAL ZXNP
        ldy #72
        jsr cv_w
        STAL ZXNI
        ldy #76
        jsr cv_w
        STAL CVSPD
        ldy #78
        jsr cv_w
        STAL CVTMP
        LDAL ZXNC                ; Kanaele: hoechstens 8
        cmp #CV_MAXCH+1
        bcc *+5
        lda #CV_MAXCH
        bne *+5
        lda #1
        STAL ZXNCO
        jsr cv_nch
        LDAL ZXSL                ; Reihenfolge: hoechstens 256
        cmp #257
        bcc *+5
        lda #256
        STAL ZXSL
        LDAL ZXNP
        cmp #XM_MP+1
        bcc *+5
        lda #XM_MP
        STAL ZXNP
        LDAL ZXHS                ; Muster durchgehen: Lage, Zeilen, Groesse
        clc
        adc #60
        STAL ZXO
        lda #0
        STAL ZXO+2
        STAL CVI
@pl:    LDAL CVI
        CMPL ZXNP
        bcs @pd
        jsr xm_o2cvo
        ldy #0
        jsr cv_w
        STAL ZXT                 ; Kopflaenge
        ldy #5
        jsr cv_w
        pha
        LDAL CVI
        asl
        tax
        pla
        STALX ZXPR
        ldy #7
        jsr cv_w
        STALX ZXPS
        LDAL ZXO                 ; Daten = Lage + Kopflaenge
        clc
        ADCL ZXT
        STAL ZXO
        LDAL ZXO+2
        adc #0
        STAL ZXO+2
        LDAL ZXO
        STALX ZXPD
        LDAL ZXO+2
        STALX ZXPD+XM_MP*2
        LDAL ZXO
        clc
        ADCLX ZXPS
        STAL ZXO
        LDAL ZXO+2
        adc #0
        STAL ZXO+2
        INCL CVI
        bra @pl
@pd:    jsr xm_ord              ; Reihenfolge und Teilmuster
        lda #0                  ; Instrumente
        STAL CVI
@il:    LDAL CVI
        CMPL ZXNI
        bcc *+5
        jmp @id
        jsr xm_o2cvo
        ldy #0
        jsr cv_w
        STAL ZXIH                ; Kopfgroesse
        ldy #27
        jsr cv_w
        STAL ZXNS
        bne @hs
        LDAL ZXO                 ; keine Samples
        clc
        ADCL ZXIH
        STAL ZXO
        LDAL ZXO+2
        adc #0
        STAL ZXO+2
        jmp @in
@hs:    ldy #29
        jsr cv_w
        STAL ZXSH
        LDAL ZXO                 ; Name des Instruments bei +4
        clc
        adc #4
        STAL ZXNM
        LDAL ZXO+2
        adc #0
        STAL ZXNM+2
        LDAL ZXO
        clc
        ADCL ZXIH
        STAL ZXO
        LDAL ZXO+2
        adc #0
        STAL ZXO+2
        lda #0                  ; Summe der Datenlaengen
        STAL ZXSUM
        STAL ZXSUM+2
        STAL ZXK
@sh:    LDAL ZXK
        CMPL ZXNS
        bcc *+5
        jmp @sd
        jsr xm_o2cvo
        ldy #0
        jsr cv_w
        STAL ZXLN
        clc
        ADCL ZXSUM
        STAL ZXSUM
        ldy #2
        jsr cv_w
        STAL ZXLN+2
        ADCL ZXSUM+2
        STAL ZXSUM+2
        LDAL ZXK                 ; nur das erste Sample der ersten 31 Instrumente
        beq *+5
        jmp @sn
        LDAL CVI
        cmp #CV_MAXSMP
        bcc *+5
        jmp @sn
        asl
        tax
        ldy #14                 ; Art
        jsr cv_b
        STAL ZXTY
        ldy #4
        jsr cv_w
        STAL ZXLS
        ldy #6
        jsr cv_w
        STAL ZXLS+2
        ldy #8
        jsr cv_w
        STAL ZXLL
        ldy #10
        jsr cv_w
        STAL ZXLL+2
        ldy #12
        jsr cv_b
        STALX CVSV
        ldy #13                 ; Fein (mit Vorzeichen)
        jsr cv_b
        cmp #$80
        bcc *+5
        ora #$FF00
        STALX CVSXF
        ldy #16                 ; relative Note
        jsr cv_b
        cmp #$80
        bcc *+5
        ora #$FF00
        STALX CVSXR
        LDAL ZXNM
        STALX CVSN
        LDAL ZXNM+2
        STALX CVSN+64
        LDAL ZXTY                ; 16 Bit: Laengen halbieren
        and #16
        beq @b8
        lda #1|2|8
        STALX CVSF
        jsr xm_half
        bra @bl
@b8:    lda #1|8
        STALX CVSF
@bl:    LDAL ZXLN+2              ; Laenge hoechstens 65534
        bne @mx
        LDAL ZXLN
        cmp #CV_MAXLEN+1
        bcc @lk
@mx:    lda #CV_MAXLEN
@lk:    STALX CVSL
        lda #0
        STALX CVSLS
        STALX CVSLL
        LDAL ZXTY                ; Schleife: Art 1/2, Laenge >= 2, innerhalb
        and #3
        beq @sn
        LDAL ZXLS+2
        ORAL ZXLL+2
        bne @sn
        LDAL ZXLL
        cmp #2
        bcc @sn
        clc
        ADCL ZXLS
        bcs @sn
        CMPLX CVSL
        beq @ok
        bcs @sn
@ok:    LDAL ZXLS
        STALX CVSLS
        LDAL ZXLL
        STALX CVSLL
@sn:    LDAL ZXO                 ; naechster Samplekopf
        clc
        ADCL ZXSH
        STAL ZXO
        LDAL ZXO+2
        adc #0
        STAL ZXO+2
        INCL ZXK
        jmp @sh
@sd:    LDAL CVI                ; Daten: das erste Sample beginnt hier
        cmp #CV_MAXSMP
        bcs @sk
        asl
        tax
        LDALX CVSF
        beq @sk
        LDAL ZXO
        STALX CVSO
        LDAL ZXO+2
        STALX CVSO+64
@sk:    LDAL ZXO                 ; alle Daten ueberspringen
        clc
        ADCL ZXSUM
        STAL ZXO
        LDAL ZXO+2
        ADCL ZXSUM+2
        STAL ZXO+2
@in:    INCL CVI
        jmp @il
@id:    clc
        rts
; CVO = ZXO
xm_o2cvo:
        LDAL ZXO
        STAL CVO
        LDAL ZXO+2
        STAL CVO+2
        rts
; 16 Bit: Laenge, Schleife / 2
xm_half:
        LDAL ZXLN+2
        lsr
        STAL ZXLN+2
        LDAL ZXLN
        ror
        STAL ZXLN
        LDAL ZXLS+2
        lsr
        STAL ZXLS+2
        LDAL ZXLS
        ror
        STAL ZXLS
        LDAL ZXLL+2
        lsr
        STAL ZXLL+2
        LDAL ZXLL
        ror
        STAL ZXLL
        rts
; Reihenfolge: je Muster beim ersten Auftreten Teilmuster (je 64 Zeilen)
; vergeben (ZXPF erstes, ZXPN Anzahl), Reihenfolge der MOD-Muster in CVORD
xm_ord: ldx #XM_MP*2-2
        lda #$FFFF
@c:     STALX ZXPF
        dex
        dex
        bpl @c
        lda #0
        STAL CVNORD
        STAL CVNPAT
        STAL ZXK
@l:     LDAL ZXK
        CMPL ZXSL
        bcc *+3
        rts
        clc
        adc #80
        tay
        lda #0
        STAL CVO
        STAL CVO+2
        jsr cv_b
        STAL ZXT
        CMPL ZXNP
        bcc *+5
        jmp @n
        asl
        tax
        LDALX ZXPF
        cmp #$FFFF
        bne @add
        LDAL CVNPAT             ; neu: Teilmuster vergeben
        STALX ZXPF
        lda #0
        STALX ZXPN
        LDALX ZXPR               ; Zeilen (0 -> 1)
        bne *+5
        lda #1
        STAL ZXR
@ch:    LDAL CVNPAT
        cmp #CV_MAXPAT
        bcs @add
        INCL CVNPAT
        LDALX ZXPN
        inc a
        STALX ZXPN
        LDAL ZXR
        sec
        sbc #64
        STAL ZXR
        beq @add
        bpl @ch
@add:   LDALX ZXPN               ; Teilmuster in die Reihenfolge
        STAL ZXR
        LDALX ZXPF
        STAL ZXT
@a:     LDAL ZXR
        beq @n
        LDAL CVNORD
        cmp #128
        bcs @n
        phx
        tax
        LDAL ZXT
        sep #$20
        STALX CVORD
        rep #$20
        plx
        INCL CVNORD
        INCL ZXT
        LDAL ZXR
        dec a
        STAL ZXR
        bra @a
@n:     INCL ZXK
        jmp @l

; Muster umsetzen (Reihenfolge des ersten Auftretens)
xm_pats:
        ldx #XM_MP*2-2          ; schon umgesetzt?
        lda #0
@c:     STALX ZXDN
        dex
        dex
        bpl @c
        lda #0
        STAL ZXK
@l:     LDAL ZXK
        CMPL ZXSL
        bcc *+3
        rts
        clc
        adc #80
        tay
        lda #0
        STAL CVO
        STAL CVO+2
        jsr cv_b
        CMPL ZXNP
        bcs @n
        asl
        tax
        LDALX ZXDN
        bne @n
        lda #1
        STALX ZXDN
        txa
        STAL ZXPI
        jsr xm_pat1
@n:     INCL ZXK
        bra @l
; ein Muster (Index*2 in ZXPI)
xm_pat1:
        ldx #62
        lda #0
@lz:    STALX ZXLI
        dex
        dex
        bpl @lz
        LDAL ZXPI
        tax
        LDALX ZXPD
        STAL CVO
        LDALX ZXPD+XM_MP*2
        STAL CVO+2
        jsr cv_seek
        LDALX ZXPS
        STAL ZXPSZ
        LDALX ZXPR
        STAL ZXROWS
        lda #0
        STAL ZXUSED
        STAL ZXR0
        STAL ZXK2
@ck:    LDAL ZXPI                ; Teilmuster k2 < ZXPN
        tax
        LDAL ZXK2
        CMPLX ZXPN
        bcc *+3
        rts
        clc
        ADCLX ZXPF
        STAL CVP
        LDAL ZXROWS              ; n = min(64, Zeilen - r0)
        sec
        SBCL ZXR0
        bcs *+5
        lda #0
        cmp #65
        bcc *+5
        lda #64
        STAL ZXN
        lda #0
        STAL CVR
@rl:    LDAL CVR
        CMPL ZXN
        bcs @re
        lda #0
        STAL ZXC
@cl:    LDAL ZXC
        CMPL ZXNC
        bcs @cn
        jsr xm_cell
        INCL ZXC
        bra @cl
@cn:    INCL CVR
        bra @rl
@re:    LDAL ZXN                 ; 0 < n < 64: Ende markieren
        beq @nx
        cmp #64
        bcs @nx
        dec a
        STAL CVR
        jsr cv_free
        bcs @nx
        lda #$0D
        STAL CVE
        lda #0
        STAL CVPR
        jsr cv_seff
@nx:    LDAL ZXR0
        clc
        adc #64
        STAL ZXR0
        INCL ZXK2
        jsr cv_pgp              ; 2.1.97: Fortschritt
        jmp @ck
; eine Zelle lesen (Kanal ZXC) und schreiben (wenn ZXC < 8)
xm_cell:
        lda #0
        STAL ZXNT
        STAL ZXIS
        STAL ZXVL
        STAL ZXE
        STAL ZXP
        LDAL ZXPSZ
        bne *+5
        jmp @g
        LDAL ZXUSED
        CMPL ZXPSZ
        bcs @g
        jsr xm_nb
        bit #$80
        bne @pk
        STAL ZXNT                ; ungepackt: Note, Instr., Lautst., Effekt, Param.
        jsr xm_nb
        STAL ZXIS
        jsr xm_nb
        STAL ZXVL
        jsr xm_nb
        STAL ZXE
        jsr xm_nb
        STAL ZXP
        bra @g
@pk:    STAL ZXB
        lsr
        bcc @p1
        jsr xm_nb
        STAL ZXNT
@p1:    LDAL ZXB
        and #2
        beq @p2
        jsr xm_nb
        STAL ZXIS
@p2:    LDAL ZXB
        and #4
        beq @p3
        jsr xm_nb
        STAL ZXVL
@p3:    LDAL ZXB
        and #8
        beq @p4
        jsr xm_nb
        STAL ZXE
@p4:    LDAL ZXB
        and #16
        beq @g
        jsr xm_nb
        STAL ZXP
@g:     LDAL ZXC
        cmp #CV_MAXCH
        bcc *+3
        rts
        STAL CVC
        LDAL ZXIS
        beq @ni
        pha
        LDAL ZXC
        asl
        tax
        pla
        STALX ZXLI
@ni:    LDAL ZXIS
        cmp #CV_MAXSMP+1
        bcc *+5
        lda #0
        STAL CVSM
        lda #0
        STAL CVPE
        lda #$FFFF
        STAL CVE
        LDAL ZXNT
        beq @ef
        cmp #97
        bcc @nt
        bne @ef
        lda #$0C                ; Note aus
        STAL CVE
        lda #0
        STAL CVPR
        bra @ef
@nt:    lda #0                  ; relativ/Fein des letzten Instruments
        STAL CVXR
        STAL CVXF
        LDAL ZXC
        asl
        tax
        LDALX ZXLI
        beq @np
        cmp #CV_MAXSMP+1
        bcs @np
        dec a
        asl
        tax
        LDALX CVSF
        beq @np
        LDALX CVSXR
        STAL CVXR
        LDALX CVSXF
        STAL CVXF
@np:    LDAL ZXNT
        jsr cv_pxm
        STAL CVPE
@ef:    LDAL ZXE
        ORAL ZXP
        beq @vc
        jsr xm_eff
@vc:    LDAL CVE
        cmp #$FFFF
        bne @w
        LDAL ZXVL
        cmp #$10
        bcc @w0
        cmp #$51
        bcs @w0
        sec
        sbc #$10
        STAL CVPR
        lda #$0C
        STAL CVE
        bra @w
@w0:    lda #0
        STAL CVE
        STAL CVPR
@w:     jsr cv_cell
        LDAL ZXVL               ; 2.1.97: Lautstaerkespalte $10..$50 in die Ebene
        sec
        sbc #$10
        bcs *+3
        rts
        jmp cv_vset
; Byte vom Lesezeiger (zaehlt ZXUSED)
xm_nb:  INCL ZXUSED
        jmp cv_nb
; XM-Effekt ZXE/ZXP (Kanal ZXC < 8) -> CVE/CVPR
xm_eff: LDAL ZXE                 ; Gedaechtnis fuer 1, 2, A
        cmp #1
        beq @m
        cmp #2
        beq @m
        cmp #$0A
        bne @go
@m:     LDAL ZXE                 ; Lage: (Kanal * 3 + 0/1/2) * 2
        cmp #$0A
        bne *+5
        lda #3
        dec a
        STAL ZXT
        LDAL ZXC
        asl
        clc
        ADCL ZXC
        clc
        ADCL ZXT
        asl
        tax
        LDAL ZXP
        bne @ms
        LDALX ZXMM
        STAL ZXP
        bra @go
@ms:    STALX ZXMM
@go:    LDAL ZXE
        cmp #16
        bcs @x
        bne @s
        LDAL ZXP                 ; 0 00: nichts
        bne @s
        rts
@s:     STAL CVE
        LDAL ZXP
        STAL CVPR
        rts
@x:     cmp #20                 ; K: Note aus
        bne @r
        lda #$0C
        STAL CVE
        lda #0
        STAL CVPR
        rts
@r:     cmp #27                 ; R: Retrigger
        bne @xx
        LDAL ZXP
        and #15
        ora #$90
        bra @e
@xx:    cmp #33                 ; X: extra fein
        beq *+3
        rts
        LDAL ZXP
        lsr
        lsr
        lsr
        lsr
        cmp #1
        beq @x1
        cmp #2
        beq @x2
        rts
@x1:    lda #$10
        bra @xf
@x2:    lda #$20
@xf:    STAL ZXT
        LDAL ZXP
        and #15
        lsr
        lsr
        ORAL ZXT
@e:     STAL CVPR
        lda #$0E
        STAL CVE
        rts

ZXHS:    .res 2
ZXSL:    .res 2
ZXNC:    .res 2
ZXNCO:   .res 2
ZXNP:    .res 2
ZXNI:    .res 2
ZXO:     .res 4
ZXT:     .res 2
ZXR:     .res 2
ZXIH:    .res 2
ZXNS:    .res 2
ZXSH:    .res 2
ZXNM:    .res 4
ZXSUM:   .res 4
ZXK:     .res 2
ZXK2:    .res 2
ZXLN:    .res 4
ZXLS:    .res 4
ZXLL:    .res 4
ZXTY:    .res 2
ZXPI:    .res 2
ZXPSZ:   .res 2
ZXROWS:  .res 2
ZXUSED:  .res 2
ZXR0:    .res 2
ZXN:     .res 2
ZXC:     .res 2
ZXB:     .res 2
ZXNT:    .res 2
ZXIS:    .res 2
ZXVL:    .res 2
ZXE:     .res 2
ZXP:     .res 2
ZXPR:    .res XM_MP*2
ZXPS:    .res XM_MP*2
ZXPD:    .res XM_MP*4
ZXPF:    .res XM_MP*2
ZXPN:    .res XM_MP*2
ZXDN:    .res XM_MP*2
ZXLI:    .res 64
ZXMM:    .res 8*6
