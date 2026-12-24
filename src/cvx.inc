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
        STALX ZXEO              ; 2.2.9: Lage des Instrumentkopfs (Huellkurve)
        STALX ZXEO+64
        STALX CVSL
        STALX CVSXR
        STALX CVSXF
        STALX CVSK
        dex
        dex
        bpl @cz
        ldx #CV_MAXSMP*2-2
        lda #$FFFF
@cy:    STALX CVSMN
        dex
        dex
        bpl @cy
        ldx #CV_MAXCH*2-2
        lda #0
@cw:    STALX ZXCP
        STALX ZXCK
        dex
        dex
        bpl @cw
        STAL CVXK
        ldy #74                 ; Flags: Bit 0 = lineare Frequenzen
        jsr cv_w
        STAL ZXFL
        lda #0
        ldx #CV_MAXCH*6-2       ; Effektgedaechtnis (Kanaele x A/1/2)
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
        LDAL CVI                ; 2.2.9: Kopf merken (Huellkurve steht bei +129..+240)
        cmp #CV_MAXSMP
        bcs @he
        LDAL ZXIH
        cmp #241
        bcc @he
        LDAL CVI
        asl
        tax
        LDAL ZXO
        STALX ZXEO
        LDAL ZXO+2
        STALX ZXEO+64
@he:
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
        ldx #62                 ; 2.2.9: Instrument je Kanal gilt ueber die Mustergrenze
@lz:    lda #0                  ; weiter; klingendes Instrument noch keins
        STALX ZXLI
        lda #$FFFF
        STALX ZXSI
        dex
        dex
        bpl @lz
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
@re:    LDAL ZXPRE               ; (Vorlauf schreibt nichts)
        bne @nx
        LDAL ZXN                 ; 0 < n < 64: Ende markieren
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
        LDAL ZXPRE
        bne *+5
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
        lda #0                  ; 2.2.9
        STAL ZXKO
        LDAL ZXVL               ; Gleiten aus der Lautstaerkespalte ($Fx), wenn kein Effekt da ist
        cmp #$00F0
        bcc @nvp
        LDAL ZXE
        ORAL ZXP
        bne @nvp
        LDAL ZXVL
        and #$000F
        asl
        asl
        asl
        asl
        STAL ZXP
        lda #3
        STAL ZXE
@nvp:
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
        bne *+5
        jmp @ef
        cmp #97
        bcc @nt
        beq *+5
        jmp @ef
        lda #1                  ; Note aus (2.2.9: in die Ebene, der Effekt bleibt)
        STAL ZXKO
        jmp @ef
@nt:    lda #0                  ; relativ/Fein des letzten Instruments
        STAL CVXR
        STAL CVXF
        STAL CVXK
        lda #$FFFF
        STAL ZXIX
        LDAL ZXC
        asl
        tax
        LDAL ZXE                ; 2.2.9: zum Ton gleiten wechselt das Sample nicht:
        cmp #3                  ; Periode nach dem klingenden Instrument
        beq @pt
        cmp #5
        bne @npt
@pt:    LDALX ZXSI
        cmp #$FFFF
        bne @li
@npt:   LDALX ZXLI
        STALX ZXSI
@li:    cmp #0
        beq @np
        cmp #CV_MAXSMP+1
        bcs @np
        dec a
        asl
        tax
        LDALX CVSF
        beq @np
        txa
        STAL ZXIX
        LDALX CVSXR
        STAL CVXR
        LDALX CVSXF
        STAL CVXF
        LDALX CVSK
        STAL CVXK
@np:    LDAL ZXNT
        jsr cv_pxm
        STAL CVPE
        LDAL ZXPRE              ; 2.2.8 Vorlauf: kleinste Periode je Instrument merken
        beq @cp
        LDAL ZXIX
        bmi @pr
        tax
        LDAL CVRAW
        CMPLX CVSMN
        bcs @pr
        STALX CVSMN
@pr:    rts
@cp:    LDAL CVPE               ; Periode und Verschiebung des Kanals (fuer Gleiten/Vibrato)
        beq @ef
        LDAL ZXC
        asl
        tax
        LDAL CVPE
        STALX ZXCP
        LDAL CVXK
        STALX ZXCK
@ef:    LDAL ZXPRE
        beq *+3
        rts
        LDAL ZXE
        ORAL ZXP
        beq @vc
        LDAL ZXE                ; 2.2.9: K ohne Note = Note aus
        cmp #20
        bne @nko
        LDAL ZXNT
        bne @nko
        lda #1
        STAL ZXKO
@nko:   jsr xm_eff
        jsr xm_scale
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
        LDAL ZXKO               ; 2.2.9: Note aus = $FE in der Ebene
        beq @wv
        lda #$00FE
        jmp cv_vraw
@wv:    LDAL ZXVL               ; 2.1.97: Lautstaerkespalte $10..$50 in die Ebene
        cmp #$0010
        bcs *+3
        rts
        cmp #$0051
        bcs @wg
        sec
        sbc #$10
        jmp cv_vset
@wg:    cmp #$0060              ; 2.2.9: $6x-$9x (gleiten, fein) als $7x-$Ax
        bcs *+3
        rts
        cmp #$00A0
        bcc *+3
        rts
        and #$000F
        bne *+3
        rts
        LDAL ZXVL
        clc
        adc #$10
        jmp cv_vraw
; 2.2.8: Gleiten (1, 2, 3) und Vibrato (4) auf MOD-Perioden umrechnen.
; Lineare Frequenzen: je Takt P * xx * 0,0036 (xx/16 Halbton) -> xx * 237 * P >> 16;
; Amiga-Frequenzen: xx << Oktavverschiebung. P = Periode des Kanals (ZXCP)
xm_scale:
        LDAL CVE
        beq @r
        cmp #5
        bcs @r
        cmp #4
        beq @vib
        LDAL ZXFL               ; 2.2.9: linear rechnet die Wiedergabe je Takt
        and #1
        bne @r
        LDAL CVPR
        beq @r
        jsr @calc
        bne *+5
        lda #1
        cmp #256
        bcc *+5
        lda #255
        STAL CVPR
@r:     rts
@vib:   LDAL CVPR
        and #$000F
        beq @r
        jsr @calc
        bne *+5
        lda #1
        cmp #16
        bcc *+5
        lda #15
        STAL ZXT
        LDAL CVPR
        and #$00F0
        ORAL ZXT
        STAL CVPR
        rts
; A = Wert -> umgerechnet (Z nach A)
@calc:  STAL ZXT
        LDAL ZXC
        asl
        tax
        LDALX ZXCP
        bne @c1
        LDAL ZXT                ; noch keine Note auf dem Kanal: lassen
        rts
@c1:    LDAL ZXFL
        and #1
        beq @ami
        phx
        LDAL ZXT
        ldx #237
        jsr cv_mul
        plx
        LDALX ZXCP
        tax
        LDAL CVM32
        jsr cv_mul
        LDAL CVM32              ; runden
        clc
        adc #$8000
        lda #0
        ADCL CVM32+2
        rts
@ami:   LDALX ZXCK
        tax
        LDAL ZXT
@a1:    dex
        bmi @a2
        asl
        bra @a1
@a2:    cmp #0
        rts
; Oktavverschiebung je Instrument aus der kleinsten Periode des Vorlaufs:
; so oft verdoppeln, bis sie >= 113 ist (hoechstens 3)
xm_kcalc:
        ldx #CV_MAXSMP*2-2
@l:     lda #0
        STAL ZXT
        LDALX CVSMN
        cmp #$FFFF
        beq @s
@d:     cmp #113
        bcs @s
        pha
        LDAL ZXT
        cmp #3
        bcs @m
        inc a
        STAL ZXT
        pla
        asl
        bra @d
@m:     pla
@s:     LDAL ZXT
        STALX CVSK
        dex
        dex
        bpl @l
        rts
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
@x:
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

; ---------- 2.2.9: Lautstaerkehuellkurven (wie cvref.py xm_env) ----------
; je Sample 16 Bytes Kopf bei CVEP, danach je Sample CV_ENVC Bytes Kurve (Wert je Takt)
xm_envs:
        lda #0
        STAL CVI
@il:    LDAL CVI
        cmp #CV_MAXSMP
        bcc *+3
        rts
        asl
        tax
        LDALX ZXEO
        STAL CVO
        LDALX ZXEO+64
        STAL CVO+2
        ORAL CVO
        beq @nx
        jsr xm_env1
@nx:    INCL CVI
        bra @il
xm_env1:
        ldy #233                ; Art: 1 an, 2 halten, 4 Schleife
        jsr cv_b
        STAL ZEVT
        and #1
        bne *+3
        rts
        ldy #225                ; Punkte (hoechstens 12)
        jsr cv_b
        cmp #13
        bcc *+5
        lda #12
        STAL ZENV
        lda #0
        STAL ZEN
@pl:    LDAL ZEN
        CMPL ZENV
        bcs @pd
        asl
        asl
        clc
        adc #129
        tay
        jsr cv_w
        STAL ZET
        iny
        iny
        jsr cv_w
        cmp #65
        bcc *+5
        lda #64
        STAL ZET2
        LDAL ZET                ; nur aufsteigend und bis CV_ENVT
        cmp #CV_ENVT+1
        bcs @pd
        LDAL ZEN
        beq @ok
        dec a
        asl
        tax
        LDALX ZEX
        CMPL ZET
        bcs @pd
@ok:    LDAL ZEN
        asl
        tax
        LDAL ZET
        STALX ZEX
        LDAL ZET2
        STALX ZEY
        INCL ZEN
        bra @pl
@pd:    LDAL ZEN
        bne *+3
        rts
        lda #1
        STAL ZEFL
        lda #0
        STAL ZESX
        STAL ZELS
        STAL ZELE
        LDAL ZEVT
        and #2
        beq @ns
        ldy #227
        jsr cv_b
        STAL ZESU
        CMPL ZEN
        bcs @ns
        asl
        tax
        LDALX ZEX
        STAL ZESX
        LDAL ZEFL
        ora #2
        STAL ZEFL
@ns:    LDAL ZEVT
        and #4
        beq @nl
        ldy #229
        jsr cv_b
        STAL ZET                ; Schleife bis
        CMPL ZEN
        bcs @nl
        ldy #228
        jsr cv_b
        STAL ZET2               ; von
        LDAL ZET
        CMPL ZET2
        bcc @nl
        LDAL ZET2
        asl
        tax
        LDALX ZEX
        STAL ZELS
        LDAL ZET
        asl
        tax
        LDALX ZEX
        STAL ZELE
        LDAL ZEFL
        ora #4
        STAL ZEFL
        and #2
        beq @nl
        LDAL ZESU
        CMPL ZET
        bne @nl
        LDAL ZEFL
        ora #8
        STAL ZEFL
@nl:    LDAL CVI                ; Kopf: CVEP + Index * 16
        asl
        asl
        asl
        asl
        clc
        ADCL CVEP
        STAL CVD
        LDAL CVEP+2
        adc #0
        STAL CVD+2
        jsr cv_dseek
        LDAL ZEFL
        sta [PDST]
        ldy #2
        LDAL ZESX
        sta [PDST],y
        ldy #4
        LDAL ZELS
        sta [PDST],y
        ldy #6
        LDAL ZELE
        sta [PDST],y
        LDAL ZEN
        dec a
        asl
        tax
        LDALX ZEX
        STAL ZEEND
        ldy #8
        sta [PDST],y
        ldy #239                ; Ausblenden
        jsr cv_w
        ldy #10
        sta [PDST],y
        LDAL CVI                ; Kurve: CVEP + 496 + Index * CV_ENVC
        ldx #CV_ENVC
        jsr cv_mul
        LDAL CVM32
        clc
        adc #CV_MAXSMP*16
        clc
        ADCL CVEP
        STAL CVD
        LDAL CVEP+2
        adc #0
        STAL CVD+2
        jsr cv_dseek
        ldy #0                  ; bis zum ersten Punkt dessen Wert
        sep #$20
@f0:    LDAL ZEY
        sta [PDST],y
        rep #$20
        tya
        CMPL ZEX
        bcs @f1
        iny
        sep #$20
        bra @f0
        .a16
@f1:    lda #0                  ; Abschnitte: Wert = Y[i] +/- (|dy| * (t - X[i])) / dx, ohne Division
        STAL ZEI
@sg:    LDAL ZEI
        inc a
        CMPL ZEN
        bcc *+3
        rts
        asl
        tax                     ; X = (i + 1) * 2
        LDALX ZEX
        sec
        SBCLX ZEX-2
        STAL ZEDX
        LDALX ZEX
        STAL ZEEND
        LDALX ZEY
        sec
        SBCLX ZEY-2
        bcs @up
        eor #$FFFF
        inc a
        STAL ZEDY
        lda #0
        bra @ud
@up:    STAL ZEDY
        lda #1
@ud:    STAL ZEUP
        lda #0
        STAL ZEQ
        STAL ZERM
        LDALX ZEX-2
        tay                     ; Y = t
@tl:    tya
        CMPL ZEEND
        bcs @se
        iny
        LDAL ZERM
        clc
        ADCL ZEDY
@dv:    CMPL ZEDX
        bcc @dd
        sec
        SBCL ZEDX
        pha
        INCL ZEQ
        pla
        bra @dv
@dd:    STAL ZERM
        LDAL ZEI
        asl
        tax
        LDAL ZEUP
        beq @dn
        LDALX ZEY
        clc
        ADCL ZEQ
        bra @wr
@dn:    LDALX ZEY
        sec
        SBCL ZEQ
@wr:    sep #$20
        sta [PDST],y
        rep #$20
        bra @tl
@se:    INCL ZEI
        jmp @sg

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
ZXPRE:   .res 2                 ; 2.2.8: 1 = Vorlauf (nur kleinste Perioden sammeln)
ZXIX:    .res 2
ZXFL:    .res 2
ZXCP:    .res CV_MAXCH*2
ZXCK:    .res CV_MAXCH*2
ZXMM:    .res CV_MAXCH*6
ZXEO:    .res 128               ; 2.2.9: Instrumentkopf in der Datei (tief, +64 hoch)
ZXSI:    .res 64                ;         klingendes Instrument je Kanal ($FFFF = keins)
ZXKO:    .res 2                 ;         Zelle ist "Note aus"
ZEVT:    .res 2
ZENV:    .res 2
ZEN:     .res 2
ZET:     .res 2
ZET2:    .res 2
ZEFL:    .res 2
ZESU:    .res 2
ZESX:    .res 2
ZELS:    .res 2
ZELE:    .res 2
ZEX:     .res 24
ZEY:     .res 24
ZEI:     .res 2
ZEDX:    .res 2
ZEDY:    .res 2
ZEUP:    .res 2
ZEQ:     .res 2
ZERM:    .res 2
ZEEND:   .res 2
