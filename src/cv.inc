; ================================================================
; GS/OS95 2.1.96: S3M und XM -> MOD (Abbild im Speicher), Bank X10
; Spezifikation: tools/cvref.py (Byte fuer Byte gleich, Test tcv.py).
; Eingang: Datei im Griff MUH (Laenge MUSZ). Ausgang: neuer Griff mit MOD,
; MUH/MUSZ umgestellt, alter Griff freigegeben. C=1: Fehler (zu gross,
; kein Speicher) - MUH unveraendert.
; Kein S3M/XM: C=0, nichts geaendert.
; PSRC = Lesezeiger, PDST = Schreibzeiger (Takt ist gesperrt: MULOCK).
; ================================================================
CV_MAXCH  = 12
CV_MAXSMP = 31
CV_MAXPAT = 100
CV_MAXLEN = 65534
CV_ENVT   = 324                 ; 2.2.9: Huellkurve hoechstens bis Takt 324
CV_ENVC   = CV_ENVT+2           ;         Platz je Kurve (gerade)
CV_ENVSZ  = CV_MAXSMP*16+CV_MAXSMP*CV_ENVC

xf_cv_conv:
        lda #0                  ; 2.2.9: keine Huellkurven (nur XM)
        STAL MUENP
        STAL MUENP+2
        jsr cv_ptrs
        jsr cv_kind
        STAL CVK
        bne @g
        clc
        rtl
@g:     cmp #1
        bne @x
        lda #857
        STAL CVFMX
        jsr s3_scan
        bra @a
@x:     lda #4096               ; 2.2.8: XM: Perioden bis 4095, Vorlauf bestimmt je
        STAL CVFMX              ; Instrument die Oktavverschiebung
        jsr xm_scan
        bcs @e
        lda #1
        STAL ZXPRE
        jsr xm_pats
        lda #0
        STAL ZXPRE
        jsr xm_kcalc
        clc
@a:     bcs @e
        jsr cv_alloc
        bcs @e
        jsr cv_pg0              ; 2.1.97: Fortschritt
        jsr cv_head
        LDAL CVK
        cmp #1
        bne @x2
        jsr s3_pats
        bra @s
@x2:    jsr xm_envs             ; 2.2.9
        jsr xm_pats
@s:     jsr cv_smps
        jsr cv_tempo
        jsr cv_swap
        jsr cv_pgx
        LDAL CVVP               ; 2.1.97: Wiedergabe kennt die Lautstaerkeebene
        STAL MUVLP
        LDAL CVVP+2
        STAL MUVLP+2
        LDAL CVK                ; 2.2.9: XM: Huellkurven hinter der Ebene
        cmp #1
        beq @ne
        LDAL CVEP
        STAL MUENP
        LDAL CVEP+2
        STAL MUENP+2
@ne:    clc
        rtl
@e:     sec
        rtl

; ---------- Zeiger ----------
; CVSRC = Zeiger auf die Datei (Griff MUH)
cv_ptrs:
        LDAL MUH
        sta PSRC
        LDAL MUH+2
        sta PSRC+2
        ldy #2
        lda [PSRC],y
        STAL CVSRC+2
        lda [PSRC]
        STAL CVSRC
        rts
; PSRC = CVSRC + CVO
cv_seek:
        LDAL CVSRC
        clc
        ADCL CVO
        sta PSRC
        LDAL CVSRC+2
        ADCL CVO+2
        sta PSRC+2
        rts
; PDST = CVDST + CVD
cv_dseek:
        LDAL CVDST
        clc
        ADCL CVD
        sta PDST
        LDAL CVDST+2
        ADCL CVD+2
        sta PDST+2
        rts
; Byte/Wort bei CVO + Y -> A
cv_b:   jsr cv_seek
        lda [PSRC],y
        and #$00FF
        rts
cv_w:   jsr cv_seek
        lda [PSRC],y
        rts
; naechstes Byte am Lesezeiger PSRC (laeuft weiter)
cv_nb:  lda [PSRC]
        and #$00FF
        pha
        inc PSRC
        bne @r
        inc PSRC+2
@r:     pla
        rts
; Byte A am Schreibzeiger PDST (laeuft weiter)
cv_pb:  sep #$20
        sta [PDST]
        rep #$20
        inc PDST
        bne @r
        inc PDST+2
@r:     rts
; CVO = A (16 Bit) * 16 (Parazeiger -> Lage)
cv_para:
        STAL CVO
        lda #0
        STAL CVO+2
        ldx #4
@l:     LDAL CVO
        asl
        STAL CVO
        LDAL CVO+2
        rol
        STAL CVO+2
        dex
        bne @l
        rts

; ---------- Rechnen ----------
; CVM32 = A * X (16 x 16 -> 32)
cv_mul: STAL CVMA
        txa
        STAL CVMB
        lda #0
        STAL CVM32
        STAL CVM32+2
        ldx #16
@l:     LDAL CVM32
        asl
        STAL CVM32
        LDAL CVM32+2
        rol
        STAL CVM32+2
        LDAL CVMA
        asl
        STAL CVMA
        bcc @n
        LDAL CVM32
        clc
        ADCL CVMB
        STAL CVM32
        LDAL CVM32+2
        adc #0
        STAL CVM32+2
@n:     dex
        bne @l
        rts
; CVM32 = CVM32 / A (32 / 16 -> 32), Rest verworfen
cv_div: STAL CVMB
        lda #0
        STAL CVMR
        ldx #32
@l:     LDAL CVM32
        asl
        STAL CVM32
        LDAL CVM32+2
        rol
        STAL CVM32+2
        LDAL CVMR
        rol
        STAL CVMR
        bcs @s
        CMPL CVMB
        bcc @n
@s:     sec
        SBCL CVMB
        STAL CVMR
        INCL CVM32
@n:     dex
        bne @l
        rts
; Periode CVM32 (32 Bit) in 113..856 falten -> A (0 bleibt 0)
cv_fold:
        LDAL CVM32
        ORAL CVM32+2
        beq @z
@d:     LDAL CVM32+2            ; > 856 (XM: > 4095): halbieren
        bne @h
        LDAL CVM32
        CMPL CVFMX
        bcc @u
@h:     LDAL CVM32+2
        lsr
        STAL CVM32+2
        LDAL CVM32
        ror
        STAL CVM32
        bra @d
@u:     LDAL CVM32              ; < 113: verdoppeln
        cmp #113
        bcs @r
        asl
        STAL CVM32
        bra @u
@r:     rts
@z:     lda #0
        rts
; S3M: Note A (Oktave << 4 | Ton), C2SPD X -> Periode A
cv_ps3: pha
        txa
        bne *+5
        lda #8363
        STAL CVC2T
        pla
        pha
        and #$000F
        cmp #12
        bcc @t
        pla
        lda #0
        rts
@t:     asl
        tax
        LDALX cv_base
        STAL CVM32
        pla
        lsr
        lsr
        lsr
        lsr
        and #$000F
        tax
        LDAL CVM32
@o:     dex
        bmi @od
        lsr
        bra @o
@od:    ldx #8363
        jsr cv_mul
        LDAL CVC2T
        jsr cv_div
        jmp cv_fold
; XM: Note A (1..96), relativ CVXR (Ton, mit Vorzeichen), Fein CVXF -> Periode A
cv_pxm: dec a
        clc
        ADCL CVXR
        asl
        asl
        asl
        asl
        STAL CVT0
        LDAL CVXF               ; Fein >> 3 (mit Vorzeichen, abrunden)
        cmp #$8000
        ror
        cmp #$8000
        ror
        cmp #$8000
        ror
        clc
        ADCL CVT0
        bpl *+5
        lda #0
        pha
        and #$000F
        asl
        tax
        LDALX cv_frac
        STAL CVT1
        pla
        lsr
        lsr
        lsr
        lsr
        ldx #0                  ; Halbton -> Oktave X, Ton A
@d:     cmp #12
        bcc @t
        sec
        sbc #12
        inx
        bra @d
@t:     STAL CVT0
        txa
        STAL CVT2
        LDAL CVT0
        asl
        tax
        LDALX cv_base
        pha                     ; 2.2.8: erst * Bruch, dann >> (14 + Oktave - CVXK):
        LDAL CVT1               ; genauer bei hohen Toenen; CVXK = Oktavverschiebung
        tax                     ; des Instruments (seine Perioden stehen 2^CVXK-fach im MOD)
        pla
        jsr cv_mul
        lda #14
        clc
        ADCL CVT2
        sec
        SBCL CVXK
        tax
@s:     LDAL CVM32+2
        lsr
        STAL CVM32+2
        LDAL CVM32
        ror
        STAL CVM32
        dex
        bne @s
        LDAL CVM32+2            ; ungefaltet merken (fuer den Vorlauf)
        beq @lo
        lda #$FFFF
        bra @st
@lo:    LDAL CVM32
@st:    STAL CVRAW
        jmp cv_fold
cv_base: .word 6848, 6464, 6096, 5760, 5424, 5120, 4832, 4560, 4304, 4064, 3840, 3624
cv_frac: .word 16384, 16325, 16266, 16208, 16149, 16091, 16033, 15975
        .word 15918, 15860, 15803, 15746, 15689, 15633, 15576, 15520

; ---------- Zellen ----------
; CVD = 1084 + ((CVP * 64 + CVR) * CVNCH + CVC) * 4
cv_coff:
        LDAL CVP
        ldx #64
        jsr cv_mul
        LDAL CVM32
        clc
        ADCL CVR
        pha
        LDAL CVNCH
        tax
        pla
        jsr cv_mul
        LDAL CVM32
        clc
        ADCL CVC
        STAL CVM32
        LDAL CVM32+2
        adc #0
        STAL CVM32+2
        ldx #2
@m:     LDAL CVM32
        asl
        STAL CVM32
        LDAL CVM32+2
        rol
        STAL CVM32+2
        dex
        bne @m
        LDAL CVM32
        clc
        adc #1084
        STAL CVD
        LDAL CVM32+2
        adc #0
        STAL CVD+2
        jmp cv_dseek
; 2.1.97: Lautstaerke A (0..64) der Zelle CVP/CVR/CVC in die Ebene (Wert + 1)
cv_vset:
        cmp #65
        bcc *+3
        rts
        inc a
cv_vraw:                        ; 2.2.9: Byte A unveraendert in die Ebene
        pha
        jsr cv_coff             ; Lage der Zelle (Kopf + 4 * Index)
        LDAL CVD                ; Index = (CVD - 1084) / 4
        sec
        sbc #1084
        STAL CVD
        LDAL CVD+2
        sbc #0
        lsr
        STAL CVD+2
        LDAL CVD
        ror
        STAL CVD
        LDAL CVD+2
        lsr
        STAL CVD+2
        LDAL CVD
        ror
        clc
        ADCL CVVP
        STAL CVD
        LDAL CVD+2
        ADCL CVVP+2
        STAL CVD+2
        jsr cv_dseek
        pla
        sep #$20
        sta [PDST]
        rep #$20
        rts
; Zelle CVP/CVR/CVC schreiben: Sample CVSM, Periode CVPE, Effekt CVE/CVPR
cv_cell:
        jsr cv_coff
        LDAL CVSM
        and #$00F0
        STAL CVT0
        LDAL CVPE
        xba
        and #$000F
        ORAL CVT0
        jsr cv_cb0
        ldy #1
        LDAL CVPE
        jsr cv_cby
        LDAL CVSM
        and #$000F
        asl
        asl
        asl
        asl
        ORAL CVE
        ldy #2
        jsr cv_cby
        ldy #3
        LDAL CVPR
cv_cby: sep #$20
        sta [PDST],y
        rep #$20
        rts
cv_cb0: sep #$20
        sta [PDST]
        rep #$20
        rts
; freie Effektspalte in Zeile CVR von Muster CVP -> CVC, C=1 keine
cv_free:
        lda #0
        STAL CVC
@l:     LDAL CVC
        CMPL CVNCH
        bcs @no
        jsr cv_coff
        ldy #2
        lda [PDST],y
        and #$FF0F
        beq @ok
        INCL CVC
        bra @l
@ok:    clc
        rts
@no:    sec
        rts
; Effekt CVE/CVPR in die Zelle CVP/CVR/CVC (Sample bleibt)
cv_seff:
        jsr cv_coff
        ldy #2
        lda [PDST],y
        and #$00F0
        ORAL CVE
        jsr cv_cby
        ldy #3
        LDAL CVPR
        bra cv_cby

; ---------- Speicher ----------
; CVSZ = 1084 + CVNPAT * CVNCH * 256 + Summe der Samplelaengen (gerade)
cv_alloc:
        LDAL CVNCH
        xba
        tax
        LDAL CVNPAT
        jsr cv_mul
        LDAL CVM32
        clc
        adc #1084
        STAL CVSZ
        LDAL CVM32+2
        adc #0
        STAL CVSZ+2
        ldx #0
@s:     LDALX CVSL
        and #$FFFE
        clc
        ADCL CVSZ
        STAL CVSZ
        LDAL CVSZ+2
        adc #0
        STAL CVSZ+2
        inx
        inx
        cpx #CV_MAXSMP*2
        bcc @s
        LDAL CVSZ               ; 2.1.97: Lautstaerkeebene hinter den Samples
        STAL CVVP
        LDAL CVSZ+2
        STAL CVVP+2
        LDAL CVM32+2            ; Groesse = Musterbytes / 4
        lsr
        STAL CVPS+2
        LDAL CVM32
        ror
        STAL CVPS
        LDAL CVPS+2
        lsr
        STAL CVPS+2
        LDAL CVPS
        ror
        STAL CVPS
        clc
        ADCL CVSZ
        STAL CVSZ
        LDAL CVPS+2
        ADCL CVSZ+2
        STAL CVSZ+2
        LDAL CVSZ               ; 2.2.9: dahinter die Huellkurven (nur XM)
        STAL CVEP
        LDAL CVSZ+2
        STAL CVEP+2
        LDAL CVK
        cmp #1
        beq @nev
        LDAL CVSZ
        clc
        adc #CV_ENVSZ
        STAL CVSZ
        LDAL CVSZ+2
        adc #0
        STAL CVSZ+2
@nev:   LDAL CVSZ+2             ; hoechstens 1,25 MB
        cmp #$14
        bcc *+3
        rts
        pha
        pha
        LDAL CVSZ+2
        pha
        LDAL CVSZ
        pha
        lda USERID
        pha
        pea $C000
        pea $0000
        pea $0000
        TOOL $0902
        pla
        STAL CVH
        pla
        STAL CVH+2
        bcc *+3
        rts
        LDAL CVH                ; Zeiger
        sta PDST
        LDAL CVH+2
        sta PDST+2
        ldy #2
        lda [PDST],y
        STAL CVDST+2
        lda [PDST]
        STAL CVDST
        jsr cv_ptrs             ; Datei kann sich nicht bewegen (gesperrt), sicher ist sicher
        LDAL CVNCH              ; Kopf + Muster nullen (Samples werden
        xba                     ; ganz ueberschrieben), wortweise in 32-KB-Stuecken
        tax
        LDAL CVNPAT
        jsr cv_mul
        LDAL CVM32
        clc
        adc #1084
        STAL CVT0
        LDAL CVM32+2
        adc #0
        STAL CVT1
        lda #0
        STAL CVD
        STAL CVD+2
        jsr cv_zero
        LDAL CVVP               ; 2.1.97: Lautstaerkeebene nullen
        STAL CVD
        LDAL CVVP+2
        STAL CVD+2
        LDAL CVPS
        STAL CVT0
        LDAL CVPS+2
        STAL CVT1
        jsr cv_zero
        LDAL CVK                ; 2.2.9: Huellkurven nullen
        cmp #1
        beq @nz
        LDAL CVEP
        STAL CVD
        LDAL CVEP+2
        STAL CVD+2
        lda #CV_ENVSZ
        STAL CVT0
        lda #0
        STAL CVT1
        jsr cv_zero
@nz:    clc
        rts
; CVT1:CVT0 Bytes (gerade) ab Lage CVD nullen
cv_zero:
@z:     jsr cv_dseek
        LDAL CVT1               ; Stueck: hoechstens $8000
        bne @zb
        LDAL CVT0
        cmp #$8000
        bcc @zs
@zb:    lda #$8000
@zs:    STAL CVT2
        tay                     ; (Z nach cmp oben stimmt nicht)
        beq @zd
        ldy #0
        lda #0
@zl:    sta [PDST],y
        iny
        iny
        tya
        CMPL CVT2
        lda #0
        bcc @zl
        LDAL CVD
        clc
        ADCL CVT2
        STAL CVD
        LDAL CVD+2
        adc #0
        STAL CVD+2
        LDAL CVT0
        sec
        SBCL CVT2
        STAL CVT0
        LDAL CVT1
        sbc #0
        STAL CVT1
        bra @z
@zd:    rts
; neuen Griff einsetzen, alten freigeben
cv_swap:
        LDAL MUH+2
        pha
        LDAL MUH
        pha
        TOOL $1002
        LDAL CVH
        STAL MUH
        LDAL CVH+2
        STAL MUH+2
        LDAL CVSZ
        STAL MUSZ
        LDAL CVSZ+2
        STAL MUSZ+2
        rts

; ---------- MOD-Kopf ----------
cv_head:
        lda #0                  ; Titel (bis Null, hoechstens 20)
        STAL CVD
        STAL CVD+2
        jsr cv_dseek
        LDAL CVTO
        STAL CVO
        lda #0
        STAL CVO+2
        jsr cv_seek
        ldy #0
@t:     lda [PSRC],y
        and #$00FF
        beq @td
        jsr cv_cby
        iny
        cpy #20
        bcc @t
@td:    lda #0                  ; Samples
        STAL CVI
@sl:    LDAL CVI
        ldx #30
        jsr cv_mul
        LDAL CVM32
        clc
        adc #20
        STAL CVD
        lda #0
        STAL CVD+2
        jsr cv_dseek
        LDAL CVI
        asl
        tax
        LDALX CVSF
        and #1
        bne @sp
        ldy #29                 ; leer: Schleifenlaenge 1
        lda #1
        jsr cv_cby
        jmp @sn
@sp:    LDALX CVSN              ; Name (bis Null, hoechstens 22 von CVSNL)
        STAL CVO
        LDALX CVSN+64
        STAL CVO+2
        jsr cv_seek
        ldy #0
@nl:    lda [PSRC],y
        and #$00FF
        beq @nd
        jsr cv_cby
        iny
        cpy #22
        bcc @nl
@nd:    LDAL CVI
        asl
        tax
        LDALX CVSL              ; Laenge in Worten (Big Endian)
        lsr
        xba
        ldy #22
        jsr cv_cbw
        LDAL CVK                ; 2.2.8: XM: Bit 7 = Perioden bis 4095, Bits 4-5 = Oktaven
        cmp #1
        beq @nk
        LDALX CVSK
        asl
        asl
        asl
        asl
        ora #$0080
        pha                     ; 2.2.9: Bit 6 = lineare Frequenzen
        LDAL ZXFL
        and #1
        beq @nlf
        pla
        ora #$0040
        pha
@nlf:   pla
        ldy #24
        jsr cv_cby
@nk:    LDALX CVSV
        and #$00FF
        cmp #65
        bcc *+5
        lda #64
        ldy #25
        jsr cv_cby
        LDALX CVSLL             ; Schleife: >= 4 und innerhalb
        cmp #4
        bcc @nlp
        LDALX CVSLS
        clc
        ADCLX CVSLL
        bcs @nlp
        CMPLX CVSL
        beq @lp
        bcs @nlp
@lp:    LDALX CVSLS
        lsr
        xba
        ldy #26
        jsr cv_cbw
        LDALX CVSLL
        lsr
        xba
        ldy #28
        jsr cv_cbw
        bra @sn
@nlp:   ldy #29
        lda #1
        jsr cv_cby
@sn:    INCL CVI
        LDAL CVI
        cmp #CV_MAXSMP
        bcs *+5
        jmp @sl
        lda #950                ; Reihenfolge
        STAL CVD
        lda #0
        STAL CVD+2
        jsr cv_dseek
        LDAL CVNORD
        jsr cv_cb0
        ldy #1
        lda #127
        jsr cv_cby
        ldx #0
@ol:    txa
        CMPL CVNORD
        bcs @od
        phx
        LDALX CVORD
        plx
        pha
        txa
        clc
        adc #2
        tay
        pla
        jsr cv_cby
        inx
        bra @ol
@od:    LDAL CVNCH              ; Kennung bei 1080
        sec                     ; 4, 6, 8, 10, 12 -> 0, 4, 8, 12, 16
        sbc #4
        asl
        tax
@kw:    ldy #130
@kl:    LDALX cv_tags
        jsr cv_cby
        inx
        iny
        cpy #134
        bcc @kl
        rts
cv_tags: .byte "M.K.6CHN8CHN10CH12CH"
; Wort A (schon getauscht) bei Y schreiben
cv_cbw: sta [PDST],y
        rts

; ---------- Samples ----------
cv_smps:
        LDAL CVNCH              ; hinter den Mustern
        xba
        tax
        LDAL CVNPAT
        jsr cv_mul
        LDAL CVM32
        clc
        adc #1084
        STAL CVD
        LDAL CVM32+2
        adc #0
        STAL CVD+2
        jsr cv_dseek
        lda #0
        STAL CVI
@l:     LDAL CVI
        asl
        tax
        LDALX CVSF
        and #1
        bne *+5
        jmp @n
        LDALX CVSO
        STAL CVO
        LDALX CVSO+64
        STAL CVO+2
        jsr cv_seek
        LDALX CVSL
        and #$FFFE
        STAL CVT0               ; Anzahl
        LDALX CVSF
        STAL CVT1               ; Art
        lda #0
        STAL CVT2               ; Summe (Delta)
        LDAL CVT1               ; Maske: vorzeichenlos -> xor $80
        and #4
        beq *+5
        lda #$80
        STAL CVXM
; 2.1.97: in Stuecken zu 4 KB mit eigenen schnellen Schleifen, danach Fortschritt
@b:     LDAL CVT0
        bne *+5
        jmp @n
        cmp #4096
        bcc *+5
        lda #4096
        STAL CVCH
        tax
        LDAL CVT1
        bit #8
        bne @dl
        bit #2
        bne @w16
        jsr cv_s8               ; 8 Bit
        bra @c
@w16:   jsr cv_s16              ; 16 Bit: Hochbyte
        bra @c
@dl:    bit #2
        bne @d16
        jsr cv_sd8              ; Delta 8 Bit (XM)
        bra @c
@d16:   jsr cv_sd16             ; Delta 16 Bit (XM)
@c:     LDAL CVT0
        sec
        SBCL CVCH
        STAL CVT0
        LDAL CVCH
        clc
        ADCL CVDN
        STAL CVDN
        LDAL CVDN+2
        adc #0
        STAL CVDN+2
        jsr cv_pgu
        jmp @b
@n:     INCL CVI
        LDAL CVI
        cmp #CV_MAXSMP
        bcs *+5
        jmp @l
        rts
; Schleifen: X = Anzahl (> 0). Danach PSRC/PDST weitergezaehlt.
cv_s8:  LDAL CVXM
        sep #$20
        pha
        ldy #0
@l:     lda [PSRC],y
        eor 1,s
        sta [PDST],y
        iny
        dex
        bne @l
        pla
        rep #$20
        tya
        jsr cv_adds
        tya
        jmp cv_addd
cv_sd8: LDAL CVT2
        sep #$20
        pha
        ldy #0
@l:     lda [PSRC],y
        clc
        adc 1,s
        sta 1,s
        sta [PDST],y
        iny
        dex
        bne @l
        pla
        rep #$20
        and #$00FF
        STAL CVT2
        tya
        jsr cv_adds
        tya
        jmp cv_addd
cv_s16: LDAL CVXM
        pha
        ldy #0
@l:     lda [PSRC],y
        xba
        eor 1,s
        sep #$20
        sta [PDST]
        rep #$21
        inc PDST
        bne @k
        inc PDST+2
@k:     iny
        iny
        dex
        bne @l
        pla
        tya
        jmp cv_adds
cv_sd16:
        LDAL CVT2
        pha
        ldy #0
@l:     lda [PSRC],y
        clc
        adc 1,s
        sta 1,s
        xba
        sep #$20
        sta [PDST]
        rep #$21
        inc PDST
        bne @k
        inc PDST+2
@k:     iny
        iny
        dex
        bne @l
        pla
        STAL CVT2
        tya
        jmp cv_adds
; PSRC / PDST um A weiter
cv_adds:
        clc
        adc PSRC
        sta PSRC
        lda PSRC+2
        adc #0
        sta PSRC+2
        rts
cv_addd:
        clc
        adc PDST
        sta PDST
        lda PDST+2
        adc #0
        sta PDST+2
        rts

; ---------- 2.1.97: Fortschritt "Umsetzen ... nn %" ----------
; Gewicht: je Muster 2048, dazu die Samplebytes. CVDN erledigt, CVTW gesamt
CV_BX  = 84
CV_BY  = 82
CV_BW  = 152
CV_BH  = 36
CV_PW  = CV_BW-16
; Gesamtgewicht und Kasten zeichnen
cv_pg0: lda #0
        STAL CVDN
        STAL CVDN+2
        STAL CVPX
        LDAL CVNPAT             ; Muster * 2048
        ldx #2048
        jsr cv_mul
        LDAL CVM32
        STAL CVTW
        LDAL CVM32+2
        STAL CVTW+2
        ldx #0
@s:     LDALX CVSL
        and #$FFFE
        clc
        ADCL CVTW
        STAL CVTW
        LDAL CVTW+2
        adc #0
        STAL CVTW+2
        inx
        inx
        cpx #CV_MAXSMP*2
        bcc @s
        jsr cv_gin
        lda #CV_BX
        sta RX
        lda #CV_BY
        sta RY
        lda #CV_BW
        sta RW
        lda #CV_BH
        sta RH
        lda #0
        jsr yA_bev
        lda #BLACK
        CALL setcolor
        jsr uA_clr
        lda #cv_tpg
        ldx #cv_tpg_en
        jsr uA_sl
        lda #CV_BX+8
        sta SX
        lda #CV_BY+6
        sta SY
        jsr uA_draw
        jsr cv_bar
        jmp cv_gout
; nach jedem Muster
cv_pgp: LDAL CVDN
        clc
        adc #2048
        STAL CVDN
        LDAL CVDN+2
        adc #0
        STAL CVDN+2
; Balken auf CVDN / CVTW stellen (nur bei Aenderung zeichnen)
cv_pgu: LDAL CVDN               ; beide verkleinern, bis Gesamt < 64 K
        STAL CVM32
        LDAL CVDN+2
        STAL CVM32+2
        LDAL CVTW
        STAL CVT3
        LDAL CVTW+2
@sh:    beq @d
        lsr
        pha
        LDAL CVT3
        ror
        STAL CVT3
        LDAL CVM32+2
        lsr
        STAL CVM32+2
        LDAL CVM32
        ror
        STAL CVM32
        pla
        bra @sh
@d:     LDAL CVT3               ; Punkte = erledigt * CV_PW / Gesamt
        bne *+3
        rts
        LDAL CVM32
        ldx #CV_PW
        jsr cv_mul
        LDAL CVT3
        jsr cv_div
        LDAL CVM32
        cmp #CV_PW+1
        bcc *+5
        lda #CV_PW
        CMPL CVPX
        bne *+3
        rts
        STAL CVPX
        jsr cv_gin
        jsr cv_bar
        jmp cv_gout
cv_bar: lda #CV_BX+8
        sta RX
        lda #CV_BY+20
        sta RY
        lda #CV_PW
        sta RW
        lda #9
        sta RH
        lda #WHITE
        jsr yA_fill
        jsr yA_sunk
        LDAL CVPX
        bne *+3
        rts
        sta RW
        lda #NAVY
        jmp yA_fill
; Kasten weg: Bildschirm darunter neu aufbauen
cv_pgx: jsr cv_gin
        lda #CV_BX
        sta KL
        clc
        adc #CV_BW
        sta KR
        lda #CV_BY
        sta KT
        clc
        adc #CV_BH
        sta KB
        CALL redraw_rect
        jmp cv_gout
; Zeichnen vorbereiten: Zeiger und Lage retten, Ursprung 0, ganzer Schirm
cv_gin: lda PSRC
        STAL CVGS
        lda PSRC+2
        STAL CVGS+2
        lda PDST
        STAL CVGS+4
        lda PDST+2
        STAL CVGS+6
        lda PB
        STAL CVGS+8
        CALL cur_hide
        CALL org0
        CALL clip_full
        rts
cv_gout:
        CALL orgr
        CALL cur_show
        LDAL CVGS
        sta PSRC
        LDAL CVGS+2
        sta PSRC+2
        LDAL CVGS+4
        sta PDST
        LDAL CVGS+6
        sta PDST+2
        LDAL CVGS+8
        sta PB
        rts

; ---------- Starttempo in Zeile 0 des ersten Musters ----------
cv_tempo:
        LDAL CVNORD
        beq @r
        LDAL CVORD
        and #$00FF
        STAL CVP
        lda #0
        STAL CVR
        LDAL CVSPD
        beq @t
        cmp #6
        beq @t
        jsr cv_free
        bcs @t
        lda #$0F
        STAL CVE
        LDAL CVSPD
        cmp #32
        bcc *+5
        lda #31
        STAL CVPR
        jsr cv_seff
@t:     LDAL CVTMP
        cmp #32
        bcc @r
        cmp #125
        beq @r
        jsr cv_free
        bcs @r
        lda #$0F
        STAL CVE
        LDAL CVTMP
        cmp #256
        bcc *+5
        lda #255
        STAL CVPR
        jsr cv_seff
@r:     rts

; ---------- Art erkennen: 0 keins, 1 S3M, 2 XM ----------
cv_kind:
        LDAL MUSZ+2
        bne @g
        LDAL MUSZ
        cmp #$60
        bcs @g
        lda #0
        rts
@g:     lda #0
        STAL CVO
        STAL CVO+2
        jsr cv_seek
        ldy #$2C
        lda [PSRC],y
        cmp #$4353              ; "SC"
        bne @x
        ldy #$2E
        lda [PSRC],y
        cmp #$4D52              ; "RM"
        bne @x
        lda #1
        rts
@x:     ldy #0
@xl:    tyx
        lda [PSRC],y
        CMPLX cv_xmid
        bne @no
        iny
        iny
        cpy #16
        bcc @xl
        lda [PSRC],y            ; 17. Zeichen " "
        and #$00FF
        cmp #$20
        bne @no
        lda #2
        rts
@no:    lda #0
        rts
cv_xmid: .byte "Extended Module:"

        .include "cv3.inc"      ; S3M
        .include "cvx.inc"      ; XM

; ---------- Variablen ----------
CVK:    .res 2
CVEP:   .res 4                  ; 2.2.9: Lage der Huellkurven
CVSRC:  .res 4
CVDST:  .res 4
CVH:    .res 4
CVSZ:   .res 4
CVVP:   .res 4                  ; 2.1.97: Lage der Lautstaerkeebene
CVDN:   .res 4                  ;         Fortschritt: erledigt
CVTW:   .res 4                  ;         gesamt
CVPX:   .res 2                  ;         Balken (Punkte)
CVT3:   .res 2
CVXM:   .res 2                  ;         Maske (xor $80)
CVCH:   .res 2                  ;         Stueck
CVGS:   .res 10                 ;         gerettete Zeiger
CVPS:   .res 4                  ;         ihre Groesse
CVO:    .res 4
CVD:    .res 4
CVM32:  .res 4
CVMA:   .res 2
CVMB:   .res 2
CVMR:   .res 2
CVC2T:  .res 2
CVXR:   .res 2
CVXF:   .res 2
CVT0:   .res 2
CVT1:   .res 2
CVT2:   .res 2
CVP:    .res 2
CVR:    .res 2
CVC:    .res 2
CVSM:   .res 2
CVPE:   .res 2
CVE:    .res 2
CVPR:   .res 2
CVI:    .res 2
CVNCH:  .res 2
CVFMX:  .res 2                  ; Perioden >= CVFMX werden halbiert (857, XM 4096)
CVXK:   .res 2
CVRAW:  .res 2
CVSK:   .res CV_MAXSMP*2        ; XM: Oktavverschiebung je Instrument (0..3)
CVSMN:  .res CV_MAXSMP*2        ; XM: kleinste Periode je Instrument (Vorlauf)
CVNPAT: .res 2
CVNORD: .res 2
CVORD:  .res 130
CVTO:   .res 2                  ; Lage des Titels in der Datei
CVSPD:  .res 2
CVTMP:  .res 2
; je Sample (31): Laenge (Bytes), Art (1 da, 2 16 Bit, 4 vorzeichenlos, 8 Delta),
; Lage (Lo bei +0, Hi bei +64), Name (Lo/Hi), Schleife, Lautstaerke, Feinstimmung
CVSL:   .res 64
CVSF:   .res 64
CVSO:   .res 128
CVSN:   .res 128
CVSLS:  .res 64
CVSLL:  .res 64
CVSV:   .res 64
CVSC2:  .res 64
CVSXR:  .res 64
CVSXF:  .res 64
