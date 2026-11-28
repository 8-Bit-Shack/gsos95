; ================================================================
; GS/OS95: wissenschaftliche Funktionen des Rechners (Teil von calc.inc)
; sin, cos, tan (Grad), ln, log, e hoch x, x hoch y - alles in der
; BCD-Zahl des Rechners (16 Stellen) mit Reihen:
;   e^x: x halbieren bis |x| < 0,5, Taylor, dann n-mal quadrieren
;   ln x: x = 0,m * 10^e, m verdoppeln bis >= 0,5, artanh-Reihe mit
;         y = (m-1)/(m+1), dazu e*ln10 - j*ln2
;   sin: auf 0..90 Grad zurueckfuehren, ins Bogenmass, Taylor
; Datenbank = diese Bank (wie die uebrige Logik). Ergebnis in CLR.
; ================================================================
CSX:    .res NSZ
CSS:    .res NSZ
CST:    .res NSZ
CSY:    .res NSZ
CSZ:    .res NSZ
CSN:    .res NSZ
CSK:    .res 2
CSJ:    .res 2
CSG:    .res 2                  ; Vorzeichen
CSE:    .res 2
CSIG:   .res 2                  ; Vorzeichen fuer f_int
CSQ:    .res 2
cs_two:  .word 0,1,0,0,0,$2000
cs_90:   .word 0,2,0,0,0,$9000
cs_180:  .word 0,3,0,0,0,$1800
cs_360:  .word 0,3,0,0,0,$3600
cs_rad:  .word 0,$FFFF,$4329,$5199,$3292,$1745     ; pi/180
cs_ln2:  .word 0,0,$9453,$0559,$4718,$6931
cs_ln10: .word 0,1,$4046,$9299,$5850,$2302

; X, Y -> CLA, CLB
f_ld2:  phy
        ldy #CLA
        jsr n_cp
        ply
        tyx
        ldy #CLB
        jmp n_cp
f_mul:  jsr f_ld2
        jmp n_mul
f_add:  jsr f_ld2
        jmp n_add
f_sub:  jsr f_ld2
        jmp n_sub
f_div:  jsr f_ld2
        jmp n_div
f_res:  ldx #CLR                ; CLR -> Y
        jmp n_cp
; ganze Zahl A (0..9999, Vorzeichen in CSE) -> Zahl bei Y
f_int:  phy
        ldx #0                  ; vier BCD-Ziffern
        stz CSN+10
@th:    cmp #1000
        bcc @h
        sbc #1000
        inx
        bra @th
@h:     pha
        txa
        xba
        asl
        asl
        asl
        asl
        sta CSN+10
        pla
        ldx #0
@hl:    cmp #100
        bcc @t
        sbc #100
        inx
        bra @hl
@t:     pha
        txa
        xba
        ora CSN+10
        sta CSN+10
        pla
        ldx #0
@tl:    cmp #10
        bcc @o
        sbc #10
        inx
        bra @tl
@o:     sta CSQ
        txa
        asl
        asl
        asl
        asl
        ora CSQ
        ora CSN+10
        sta CSN+10
        stz CSN+4
        stz CSN+6
        stz CSN+8
        lda #4
        sta CSN+NM_E
        lda CSIG
        sta CSN+NM_S
        ldx #CSN
        jsr n_norm
        ply
        ldx #CSN
        jmp n_cp
; Reihe zu Ende? Glied X winzig gegen Summe Y. C=1 ja
f_small:
        jsr n_isz
        beq @y
        phx
        tyx
        jsr n_isz
        plx
        beq @n
        lda a:NM_E,y
        sec
        sbc a:NM_E,x
        bmi @n
        cmp #17
        bcs @y
@n:     clc
        rts
@y:     sec
        rts
; X auf ganze Zahl kuerzen (Nachkommastellen weg)
f_trunc:
        jsr n_isz
        beq @r
        lda a:NM_E,x
        bmi @z
        beq @z
        cmp #16
        bcs @r
        sta CSK
        lda #16
        sec
        sbc CSK
        sta CSJ
@s:     jsr m_sr
        dec CSJ
        bne @s
        lda #16
        sec
        sbc CSK
        sta CSJ
@b:     jsr m_sl
        dec CSJ
        bne @b
@r:     rts
@z:     jmp n_zero
; Zahl X negativ? (Z=0 ja)
f_neg:  lda a:NM_S,x
        rts

; ---------- e hoch x: CLA -> CLR ----------
n_exp:  ldx #CLA
        ldy #CSX
        jsr n_cp
        stz CSJ                 ; Halbierungen
@h:     ldx #CSX
        jsr n_isz
        beq @t
        lda CSX+NM_E
        bmi @t
        bne @hv
        lda CSX+10
        cmp #$5000
        bcc @t
@hv:    ldx #CSX
        ldy #cl_half
        jsr f_mul
        ldy #CSX
        jsr f_res
        inc CSJ
        lda CSJ
        cmp #48
        bcc @h
        jmp cs_fail
@t:     ldx #cl_one             ; Summe und Glied = 1
        ldy #CSS
        jsr n_cp
        ldx #cl_one
        ldy #CST
        jsr n_cp
        lda #1
        sta CSK
@l:     ldx #CST                ; Glied = Glied * x / k
        ldy #CSX
        jsr f_mul
        ldy #CST
        jsr f_res
        lda CSK
        stz CSIG
        ldy #CSN
        jsr f_int
        ldx #CST
        ldy #CSN
        jsr f_div
        ldy #CST
        jsr f_res
        ldx #CSS
        ldy #CST
        jsr f_add
        ldy #CSS
        jsr f_res
        ldx #CST
        ldy #CSS
        jsr f_small
        bcs @q
        inc CSK
        lda CSK
        cmp #40
        bcc @l
@q:     lda CSJ                 ; zurueck quadrieren
        beq @e
@ql:    ldx #CSS
        ldy #CSS
        jsr f_mul
        ldy #CSS
        jsr f_res
        lda CSS+NM_E
        bmi @qn
        cmp #10000
        bcc @qn
        jmp cs_fail
@qn:    dec CSJ
        bne @ql
@e:     ldx #CSS
        ldy #CLR
        jmp n_cp

; ---------- ln x: CLA -> CLR ----------
n_ln:   ldx #CLA
        jsr n_isz
        bne *+5
        jmp cs_fail
        lda CLA+NM_S
        beq *+5
        jmp cs_fail
        lda CLA+NM_E            ; Exponent merken, m = 0,m
        sta CSE
        ldx #CLA
        ldy #CSX
        jsr n_cp
        stz CSX+NM_E
        stz CSJ
@d:     lda CSX+10              ; m < 0,5: verdoppeln
        cmp #$5000
        bcs @y
        ldx #CSX
        ldy #cs_two
        jsr f_mul
        ldy #CSX
        jsr f_res
        inc CSJ
        bra @d
@y:     ldx #CSX                ; y = (m-1)/(m+1)
        ldy #cl_one
        jsr f_sub
        ldy #CSY
        jsr f_res
        ldx #CSX
        ldy #cl_one
        jsr f_add
        ldy #CSZ
        jsr f_res
        ldx #CSY
        ldy #CSZ
        jsr f_div
        ldy #CSY
        jsr f_res
        ldx #CSY                ; Summe = Glied = y, z = y*y
        ldy #CSS
        jsr n_cp
        ldx #CSY
        ldy #CST
        jsr n_cp
        ldx #CSY
        ldy #CSY
        jsr f_mul
        ldy #CSZ
        jsr f_res
        lda #3
        sta CSK
@l:     ldx #CST                ; t = t*z, s += t/k
        ldy #CSZ
        jsr f_mul
        ldy #CST
        jsr f_res
        lda CSK
        stz CSIG
        ldy #CSN
        jsr f_int
        ldx #CST
        ldy #CSN
        jsr f_div
        ldy #CSY
        jsr f_res
        ldx #CSS
        ldy #CSY
        jsr f_add
        ldy #CSS
        jsr f_res
        ldx #CSY
        ldy #CSS
        jsr f_small
        bcs @fin
        inc CSK
        inc CSK
        lda CSK
        cmp #81
        bcc @l
@fin:   ldx #CSS                ; 2*s
        ldy #cs_two
        jsr f_mul
        ldy #CSS
        jsr f_res
        lda CSJ                 ; - j*ln2
        beq @e10
        stz CSIG
        ldy #CSN
        jsr f_int
        ldx #CSN
        ldy #cs_ln2
        jsr f_mul
        ldx #CSS
        ldy #CLR
        jsr f_ldr
        jsr n_sub
        ldy #CSS
        jsr f_res
@e10:   lda CSE                 ; + e*ln10
        beq @e
        stz CSG
        bpl @ep
        eor #$FFFF
        inc a
        ldx #$8000
        stx CSG
@ep:    ldx CSG
        stx CSIG
        ldy #CSN
        jsr f_int
        ldx #CSN
        ldy #cs_ln10
        jsr f_mul
        ldx #CSS
        ldy #CLR
        jsr f_ldr
        jsr n_add
        ldy #CSS
        jsr f_res
@e:     ldx #CSS
        ldy #CLR
        jmp n_cp
; X -> CLA, Y(=CLR) -> CLB (CLR wird dabei gelesen)
f_ldr:  phy
        ldy #CLA
        jsr n_cp
        ply
        tyx
        ldy #CLB
        jmp n_cp

; ---------- sin / cos / tan (Grad): CLA -> CLR ----------
n_cos:  ldx #CLA                ; cos x = sin (x + 90)
        ldy #cs_90
        jsr f_add
        ldx #CLR
        ldy #CLA
        jsr n_cp
n_sin:  ldx #CLA
        ldy #CSX
        jsr n_cp
        lda CSX+NM_S            ; Vorzeichen abtrennen
        sta CSG
        stz CSX+NM_S
        ldx #CSX                ; x mod 360
        ldy #cs_360
        jsr f_div
        ldx #CLR
        jsr f_trunc
        ldx #CLR
        ldy #CSY
        jsr n_cp
        ldx #CSY
        ldy #cs_360
        jsr f_mul
        ldx #CSX
        ldy #CLR
        jsr f_ldr
        jsr n_sub
        ldy #CSX
        jsr f_res
        ldx #CSX                ; >= 180: -180, Vorzeichen um
        ldy #cs_180
        jsr f_sub
        lda CLR+NM_S
        bne @a
        ldy #CSX
        jsr f_res
        lda CSG
        eor #$8000
        sta CSG
@a:     ldx #cs_90              ; > 90: 180 - x
        ldy #CSX
        jsr f_sub
        lda CLR+NM_S
        beq @b
        ldx #cs_180
        ldy #CSX
        jsr f_sub
        ldy #CSX
        jsr f_res
@b:     ldx #CSX                ; Bogenmass
        ldy #cs_rad
        jsr f_mul
        ldy #CSX
        jsr f_res
        ldx #CSX                ; Summe = Glied = x, z = x*x
        ldy #CSS
        jsr n_cp
        ldx #CSX
        ldy #CST
        jsr n_cp
        ldx #CSX
        ldy #CSX
        jsr f_mul
        ldy #CSZ
        jsr f_res
        lda #2
        sta CSK
@l:     ldx #CST                ; t = -t*z / (k*(k+1))
        ldy #CSZ
        jsr f_mul
        ldy #CST
        jsr f_res
        lda CSK
        stz CSIG
        ldy #CSN
        jsr f_int
        ldx #CST
        ldy #CSN
        jsr f_div
        ldy #CST
        jsr f_res
        lda CSK
        inc a
        ldy #CSN
        jsr f_int
        ldx #CST
        ldy #CSN
        jsr f_div
        ldy #CST
        jsr f_res
        lda CST+NM_S
        eor #$8000
        sta CST+NM_S
        ldx #CSS
        ldy #CST
        jsr f_add
        ldy #CSS
        jsr f_res
        ldx #CST
        ldy #CSS
        jsr f_small
        bcs @e
        inc CSK
        inc CSK
        lda CSK
        cmp #40
        bcc @l
@e:     ldx #CSS                ; Rundungsrest unter 1e-15 weg
        jsr cs_tiny
        lda CSS+NM_S
        eor CSG
        sta CSS+NM_S
        ldx #CSS
        jsr n_isz
        bne @r
        stz CSS+NM_S
@r:     ldx #CSS
        ldy #CLR
        jmp n_cp
; |X| < 1e-15 -> 0
cs_tiny:
        jsr n_isz
        beq @r
        lda a:NM_E,x
        bpl @r
        cmp #$FFF2              ; Exponent < -14
        bcs @r
        jmp n_zero
@r:     rts
n_tan:  ldx #CLA
        ldy #CSW
        jsr n_cp
        jsr n_sin
        ldx #CLR
        ldy #CSZ                ; (n_cos benutzt CSZ nicht nach dem Ende)
        jsr n_cp
        ldx #CSZ
        ldy #CSTN
        jsr n_cp
        ldx #CSW
        ldy #CLA
        jsr n_cp
        jsr n_cos
        ldx #CLR
        jsr n_isz
        bne @g
        jmp cs_fail
@g:     ldx #CLR
        ldy #CSZ
        jsr n_cp
        ldx #CSTN
        ldy #CSZ
        jmp f_div
; log x = ln x / ln 10
n_log:  jsr n_ln
        lda CLERR
        bne @r
        ldx #CLR
        ldy #cs_ln10
        jsr f_ldr2
        jmp n_div
@r:     rts
f_ldr2: phy                     ; X -> CLA (auch wenn X = CLR), Y -> CLB
        ldy #CSZ
        jsr n_cp
        ldx #CSZ
        ldy #CLA
        jsr n_cp
        ply
        tyx
        ldy #CLB
        jmp n_cp
; x hoch y: CLA = x, CLB = y -> CLR
n_pow:  ldx #CLB
        ldy #CSTN
        jsr n_cp
        ldx #CLA
        jsr n_isz
        bne @g
        ldx #CLR                ; 0 hoch y = 0
        jmp n_zero
@g:     jsr n_ln
        lda CLERR
        bne @r
        ldx #CLR
        ldy #CSTN
        jsr f_ldr2
        jsr n_mul
        ldx #CLR
        ldy #CLA
        jsr n_cp
        jmp n_exp
@r:     rts
cs_fail: lda #1
        sta CLERR
        rts
CSTN:   .res NSZ
CSW:    .res NSZ
