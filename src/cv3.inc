; ---------- 2.1.96: S3M (Scream Tracker 3) -> MOD, siehe tools/cvref.py s3m() ----------
s3_scan:
        lda #0
        STAL CVTO
        STAL CVO
        STAL CVO+2
        ldx #CV_MAXSMP*2-2      ; Samples leer
@cz:    STALX CVSF
        STALX CVSL
        dex
        dex
        bpl @cz
        ldx #CV_MAXSMP*2-2      ; C2SPD vorbelegen
        lda #8363
@c2:    STALX CVSC2
        dex
        dex
        bpl @c2
        lda #0
        ldx #62                 ; Effektgedaechtnis
@mz:    STALX S3MD
        STALX S3ME
        dex
        dex
        bpl @mz
        ldy #$20
        jsr cv_w
        STAL S3ON
        ldy #$22
        jsr cv_w
        STAL S3IN
        ldy #$24
        jsr cv_w
        STAL S3PN
        ldy #$2A
        jsr cv_w
        STAL S3FF
        ldy #$31
        jsr cv_b
        STAL CVSPD
        ldy #$32
        jsr cv_b
        STAL CVTMP
        lda #0                  ; Kanaele: < 16 aktiv, die ersten 8
        STAL S3NC
        ldx #0
@ch:    txa
        clc
        adc #$40
        tay
        jsr cv_b
        cmp #16
        bcs @cn
        LDAL S3NC
        cmp #CV_MAXCH
        bcs @cn
        sep #$20
        STALX S3CM
        rep #$20
        INCL S3NC
        bra @cx
@cn:    lda #$FF
        sep #$20
        STALX S3CM
        rep #$20
@cx:    inx
        cpx #32
        bcc @ch
        LDAL S3NC
        jsr cv_nch
        lda #0                  ; Reihenfolge
        STAL CVNORD
        STAL CVNPAT
        STAL S3K
@ol:    LDAL S3K
        CMPL S3ON
        bcs @od
        clc
        adc #$60
        tay
        jsr cv_b
        cmp #255
        beq @od
        cmp #254
        beq @on
        CMPL S3PN
        bcs @on
        cmp #CV_MAXPAT
        bcs @on
        pha
        LDAL CVNORD
        cmp #128
        bcs @op
        tax
        lda 1,s
        sep #$20
        STALX CVORD
        rep #$20
        INCL CVNORD
        pla
        inc a                   ; hoechstes + 1
        CMPL CVNPAT
        bcc @on
        STAL CVNPAT
        bra @on
@op:    pla
@on:    INCL S3K
        bra @ol
@od:    LDAL S3ON               ; Parazeiger-Tabelle
        clc
        adc #$60
        STAL S3PP
        lda #0                  ; Instrumente
        STAL CVI
@il:    LDAL CVI
        CMPL S3IN
        bcc *+5
        jmp @id
        cmp #CV_MAXSMP
        bcc *+5
        jmp @id
        asl
        clc
        ADCL S3PP
        tay
        lda #0
        STAL CVO
        STAL CVO+2
        jsr cv_w
        jsr cv_para
        ldy #0
        jsr cv_b
        cmp #1
        beq *+5
        jmp @in
        LDAL CVI
        asl
        tax
        LDAL CVO                ; Name bei +$30
        clc
        adc #$30
        STALX CVSN
        LDAL CVO+2
        adc #0
        STALX CVSN+64
        ldy #$1C
        jsr cv_b
        STALX CVSV
        ldy #$20                ; C2SPD (0 -> 8363)
        jsr cv_w
        bne *+5
        lda #8363
        STALX CVSC2
        ldy #$1F
        jsr cv_b
        STAL S3FL
        lda #1                  ; Art
        STAL S3T
        LDAL S3FL
        and #4
        beq @n16
        lda #3
        STAL S3T
@n16:   LDAL S3FF
        cmp #2
        bne @ns
        LDAL S3T
        ora #4
        STAL S3T
@ns:    LDAL S3T
        STALX CVSF
        ldy #$10                ; Laenge (hoechstens 65534)
        jsr cv_w
        STAL S3LN
        ldy #$12
        jsr cv_w
        beq @lw
        lda #CV_MAXLEN
        STAL S3LN
@lw:    LDAL S3LN
        cmp #CV_MAXLEN+1
        bcc *+5
        lda #CV_MAXLEN
        STALX CVSL
        lda #0
        STALX CVSLS
        STALX CVSLL
        LDAL S3FL               ; Schleife: Bit 0, Ende > Anfang
        and #1
        beq @nl
        ldy #$16                ; Hochwoerter: muss 0 sein, sonst ausserhalb
        jsr cv_w
        bne @nl
        ldy #$1A
        jsr cv_w
        bne @nl
        ldy #$14
        jsr cv_w
        STAL S3LB
        ldy #$18
        jsr cv_w
        CMPL S3LB
        beq @nl
        bcc @nl
        sec
        SBCL S3LB
        STAL S3LE
        clc                     ; Anfang + Laenge <= Laenge
        ADCL S3LB
        bcs @nl
        CMPLX CVSL
        beq @lk
        bcs @nl
@lk:    LDAL S3LB
        STALX CVSLS
        LDAL S3LE
        STALX CVSLL
@nl:    ldy #$0E                ; Lage: (Byte $0D << 16 | Wort $0E) * 16
        jsr cv_w
        pha
        ldy #$0D
        jsr cv_b
        STAL S3T
        pla
        STAL CVO
        LDAL S3T
        STAL CVO+2
        ldy #4
@ms:    LDAL CVO
        asl
        STAL CVO
        LDAL CVO+2
        rol
        STAL CVO+2
        dey
        bne @ms
        LDAL CVI
        asl
        tax
        LDAL CVO
        STALX CVSO
        LDAL CVO+2
        STALX CVSO+64
@in:    INCL CVI
        jmp @il
@id:    clc
        rts
; Kanalzahl A -> CVNCH 4, 6 oder 8
cv_nch: cmp #5
        bcs @a
        lda #4
        bra @s
@a:     cmp #7
        bcs @b
        lda #6
        bra @s
@b:     cmp #9                  ; 2.2.8: auch 10 und 12
        bcs @c
        lda #8
        bra @s
@c:     cmp #11
        bcs @d
        lda #10
        bra @s
@d:     lda #12
@s:     STAL CVNCH
        rts

; Muster umsetzen
s3_pats:
        lda #0
        STAL CVP
@pl:    LDAL CVP
        CMPL CVNPAT
        bcc *+3
        rts
        ldx #62                 ; letzte Instrumente je Kanal
        lda #0
@lz:    STALX S3LI
        dex
        dex
        bpl @lz
        LDAL CVP                ; Parazeiger des Musters
        clc
        ADCL S3IN
        asl
        clc
        ADCL S3PP
        tay
        lda #0
        STAL CVO
        STAL CVO+2
        jsr cv_w
        bne *+5
        jmp @pn
        jsr cv_para
        LDAL CVO
        clc
        adc #2
        STAL CVO
        LDAL CVO+2
        adc #0
        STAL CVO+2
        jsr cv_seek
        lda #0
        STAL CVR
@rl:    LDAL CVR
        cmp #64
        bcc *+5
        jmp @pn
        jsr cv_nb
        bne @c
        INCL CVR
        bra @rl
@c:     STAL S3B
        and #31
        STAL S3CH
        lda #$FFFF
        STAL S3NT
        STAL S3VL
        lda #0
        STAL S3IS
        STAL S3CMD
        STAL S3INF
        LDAL S3B
        and #32
        beq @c1
        jsr cv_nb
        STAL S3NT
        jsr cv_nb
        STAL S3IS
@c1:    LDAL S3B
        and #64
        beq @c2
        jsr cv_nb
        STAL S3VL
@c2:    LDAL S3B
        and #128
        beq @c3
        jsr cv_nb
        STAL S3CMD
        jsr cv_nb
        STAL S3INF
@c3:    LDAL S3CH               ; Kanal zugeordnet?
        tax
        LDALX S3CM
        and #$00FF
        cmp #$FF
        bne *+5
        jmp @rl
        STAL CVC
        LDAL S3IS               ; Instrument merken
        beq @ni
        pha
        LDAL S3CH
        asl
        tax
        pla
        STALX S3LI
@ni:    LDAL S3IS
        cmp #CV_MAXSMP+1
        bcc *+5
        lda #0
        STAL CVSM
        lda #0
        STAL CVPE
        lda #$FFFF
        STAL CVE                ; kein Effekt
        LDAL S3NT
        cmp #254
        bcs @nn
        LDAL S3CH               ; Periode mit C2SPD des letzten Instruments
        asl
        tax
        LDALX S3LI
        beq @c0
        cmp #CV_MAXSMP+1
        bcs @c0
        dec a
        asl
        tax
        LDALX CVSC2
        bra @cc
@c0:    lda #8363
@cc:    tax
        LDAL S3NT
        jsr cv_ps3
        STAL CVPE
        bra @ef
@nn:    cmp #254                ; Note aus
        bne @ef
        lda #$0C
        STAL CVE
        lda #0
        STAL CVPR
@ef:    LDAL S3CMD
        beq @vc
        jsr s3_eff
@vc:    LDAL CVE                ; Lautstaerkespalte, wenn kein Effekt
        cmp #$FFFF
        bne @w
        LDAL S3VL
        cmp #65
        bcs @w0
        STAL CVPR
        lda #$0C
        STAL CVE
        bra @w
@w0:    lda #0
        STAL CVE
        STAL CVPR
@w:     jsr cv_cell
        LDAL S3VL               ; 2.1.97: Lautstaerkespalte immer in die Ebene
        jsr cv_vset
        jmp @rl
@pn:    jsr cv_pgp              ; 2.1.97: Fortschritt
        INCL CVP
        jmp @pl

; S3M-Befehl S3CMD/S3INF (Kanal S3CH) -> CVE/CVPR (nur wenn abgebildet)
s3_eff: LDAL S3CMD
        cmp #4                  ; D, K, L: Gedaechtnis "DEF"
        beq @md
        cmp #11
        beq @md
        cmp #12
        beq @md
        cmp #5                  ; E, F: Gedaechtnis "EF"
        beq @me
        cmp #6
        beq @me
        bra @go
@md:    LDAL S3CH
        asl
        tax
        LDAL S3INF
        bne @md1
        LDALX S3MD
        STAL S3INF
        bra @go
@md1:   STALX S3MD
        bra @go
@me:    LDAL S3CH
        asl
        tax
        LDAL S3INF
        bne @me1
        LDALX S3ME
        STAL S3INF
        bra @go
@me1:   STALX S3ME
@go:    LDAL S3INF
        lsr
        lsr
        lsr
        lsr
        STAL S3X
        LDAL S3INF
        and #15
        STAL S3Y
        LDAL S3CMD
        cmp #27
        bcc *+3
        rts
        asl
        tax
        jmp (s3_tab-2,x)        ; Tabelle in dieser Bank (JMP (a,x) liest aus K)
s3_tab: .addr s3_a, s3_b, s3_c, s3_d, s3_ef, s3_ef, s3_g, s3_h, s3_no, s3_j
        .addr s3_kl, s3_kl, s3_no, s3_no, s3_o, s3_no, s3_q, s3_r, s3_s, s3_t
        .addr s3_u, s3_no, s3_no, s3_x, s3_no, s3_no
s3_no:  rts
; Effekt A, Parameter X setzen
s3_set: STAL CVE
        txa
        STAL CVPR
        rts
s3_a:   LDAL S3INF
        beq s3_no
        cmp #32
        bcc *+5
        lda #31
        tax
        lda #$0F
        bra s3_set
s3_b:   LDAL S3INF
        tax
        lda #$0B
        bra s3_set
s3_c:   LDAL S3INF
        tax
        lda #$0D
        bra s3_set
s3_d:   jsr s3_vs
        bra s3_set
s3_kl:  jsr s3_vs
        cmp #$0A
        beq @k
        ldx #0
@k:     LDAL S3CMD
        cmp #11
        beq @6
        lda #5
        bra s3_set
@6:     lda #6
        bra s3_set
; Lautstaerke rutschen (D/K/L) -> A = Effekt, X = Parameter
s3_vs:  LDAL S3Y
        cmp #15
        bne @a
        LDAL S3X
        beq @a
        ora #$A0
        tax
        lda #$0E
        rts
@a:     LDAL S3X
        cmp #15
        bne @b
        LDAL S3Y
        beq @b
        ora #$B0
        tax
        lda #$0E
        rts
@b:     LDAL S3X
        beq @c
        LDAL S3Y
        beq @c
        LDAL S3X
        asl
        asl
        asl
        asl
        tax
        lda #$0A
        rts
@c:     LDAL S3INF
        tax
        lda #$0A
        rts
; E (runter) / F (hoch)
s3_ef:  LDAL S3CMD
        cmp #6
        beq @u
        lda #$20
        bra @g
@u:     lda #$10
@g:     STAL S3T
        LDAL S3X
        cmp #15
        bne @e
        LDAL S3Y
        bra @f
@e:     cmp #14
        bne @n
        LDAL S3Y
        lsr
        lsr
@f:     ORAL S3T
        tax
        lda #$0E
        jmp s3_set
@n:     LDAL S3INF
        tax
        LDAL S3CMD
        cmp #6
        beq @1
        lda #2
        jmp s3_set
@1:     lda #1
        jmp s3_set
s3_g:   LDAL S3INF
        tax
        lda #3
        jmp s3_set
s3_h:   LDAL S3INF
        tax
        lda #4
        jmp s3_set
s3_u:   LDAL S3INF
        and #$00F0
        STAL S3T
        LDAL S3Y
        lsr
        lsr
        ORAL S3T
        tax
        lda #4
        jmp s3_set
s3_j:   LDAL S3INF
        bne *+3
        rts
        tax
        lda #0
        jmp s3_set
s3_o:   LDAL S3INF
        tax
        lda #9
        jmp s3_set
s3_q:   LDAL S3Y
        ora #$90
        tax
        lda #$0E
        jmp s3_set
s3_r:   LDAL S3INF
        tax
        lda #7
        jmp s3_set
s3_s:   LDAL S3X
        asl
        tax
        LDALX s3_sm
        bne *+3
        rts
        ORAL S3Y
        tax
        lda #$0E
        jmp s3_set
s3_sm:  .word 0, $30, $50, $40, $70, 0, 0, 0, $80, 0, 0, $60, $C0, $D0, $E0, 0
s3_t:   LDAL S3INF
        cmp #32
        bcs *+3
        rts
        tax
        lda #$0F
        jmp s3_set
s3_x:   LDAL S3INF
        asl
        cmp #256
        bcc *+5
        lda #255
        tax
        lda #8
        jmp s3_set

S3ON:   .res 2
S3IN:   .res 2
S3PN:   .res 2
S3FF:   .res 2
S3NC:   .res 2
S3K:    .res 2
S3PP:   .res 2
S3FL:   .res 2
S3T:    .res 2
S3LN:   .res 2
S3LB:   .res 2
S3LE:   .res 2
S3B:    .res 2
S3CH:   .res 2
S3NT:   .res 2
S3VL:   .res 2
S3IS:   .res 2
S3CMD:  .res 2
S3INF:  .res 2
S3X:    .res 2
S3Y:    .res 2
S3CM:   .res 34
S3LI:   .res 64
S3MD:   .res 64
S3ME:   .res 64
