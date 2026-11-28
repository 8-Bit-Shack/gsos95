; ================================================================
; GS/OS95 Browser: IRC-Teilnehmerliste (Teil von x4.s, XCODE4)
; Die Namen im Kanal stehen im Puffer der Seite ab NLB (je 16 Bytes:
; Laenge + Name mit @/+ davor), sortiert: Betreiber (~ & @), Halb-Op (%),
; Stimme (+), dann alle anderen, jeweils nach dem Alphabet.
; Gepflegt aus 353 (Namen), JOIN, PART, QUIT, KICK und NICK.
; Das Fenster "Leute im Kanal" (Art 41, Bank X6) zeigt sie an.
; ================================================================
NLB     = $A000                 ; hinter dem IRC-Text (TNMAX = $A000)
NLMX    = 64
NLT     = NLB+NLMX*16           ; Arbeitsplatz fuer einen Namen

        .pushseg
        .segment "BSS"
NLN:    .res 2                  ; Anzahl Namen
NLDY:   .res 2                  ; geaendert -> Fenster neu zeichnen
NLPF:   .res 2                  ; Vorzeichen fuer nl_mk (0 = keins)
NLRA:   .res 2
NLRB:   .res 2
NLP1:   .res 2
NLE1:   .res 2
NLR1:   .res 2
NLP2:   .res 2
NLE2:   .res 2
NLR2:   .res 2
NLKE:   .res 2
NLI:    .res 2
NLY:    .res 2
        .popseg

; Nummer A -> Adresse des Eintrags
nl_ra:  asl
        asl
        asl
        asl
        clc
        adc #NLB
        rts

; Eintrag ab A: X = Rang, A = erstes Namenszeichen, NLKE = Ende
nl_key: tay
        lda [PSRC],y
        and #$00FF
        sta NLKE
        tya
        inc a
        clc
        adc NLKE
        sta NLKE
        iny
        lda [PSRC],y
        and #$00FF
        ldx #0
        cmp #'~'
        beq @p
        cmp #'&'
        beq @p
        cmp #'@'
        beq @p
        inx
        cmp #'%'
        beq @p
        inx
        cmp #'+'
        beq @p
        inx
        tya
        rts
@p:     iny
        tya
        rts

; Namen NLRA / NLRB vergleichen (ohne Vorzeichen, gross/klein egal)
; A = 0 gleich, 1 NLRA groesser, 2 NLRA kleiner
nl_ncmp:
        lda NLRA
        jsr nl_key
        sta NLP1
        stx NLR1
        lda NLKE
        sta NLE1
        lda NLRB
        jsr nl_key
        sta NLP2
        stx NLR2
        lda NLKE
        sta NLE2
@l:     lda NLP1
        cmp NLE1
        bcc @a
        lda NLP2
        cmp NLE2
        bcc @lt
        lda #0
        rts
@a:     lda NLP2
        cmp NLE2
        bcs @gt
        ldy NLP1
        lda [PSRC],y
        and #$00FF
        jsr ir_lc
        sta NLY
        ldy NLP2
        lda [PSRC],y
        and #$00FF
        jsr ir_lc
        cmp NLY
        beq @n
        bcc @gt                 ; zweites kleiner -> erstes groesser
@lt:    lda #2
        rts
@gt:    lda #1
        rts
@n:     inc NLP1
        inc NLP2
        bra @l

; NLT im Verzeichnis? C=1 ja, X = Nummer
nl_find:
        stz NLI
@l:     lda NLI
        cmp NLN
        bcs @no
        jsr nl_ra
        sta NLRA
        lda #NLT
        sta NLRB
        jsr nl_ncmp
        cmp #0
        beq @y
        inc NLI
        bra @l
@y:     ldx NLI
        sec
        rts
@no:    clc
        rts

; Eintrag A herausnehmen
nl_del: jsr nl_ra
        tay
        lda NLN
        jsr nl_ra
        sta NLE1
@l:     cpy NLE1
        bcs @e
        tya
        clc
        adc #16
        tay
        lda [PSRC],y
        pha
        tya
        sec
        sbc #16
        tay
        pla
        sta [PSRC],y
        iny
        iny
        bra @l
@e:     dec NLN
        lda #1
        sta NLDY
        rts

; NLT sortiert einfuegen
nl_ins: lda NLN
        cmp #NLMX
        bcc @g
        rts
@g:     stz NLI
@p:     lda NLI                 ; erste Stelle, vor die NLT gehoert
        cmp NLN
        bcs @f
        lda #NLT
        sta NLRA
        lda NLI
        jsr nl_ra
        sta NLRB
        jsr nl_ncmp
        ldx NLR1
        cpx NLR2
        bcc @f                  ; Rang kleiner
        bne @nx
        cmp #2
        beq @f
@nx:    inc NLI
        bra @p
@f:     lda NLI                 ; Platz schaffen (von hinten)
        jsr nl_ra
        sta NLE1
        lda NLN
        jsr nl_ra
        tay
@m:     cpy NLE1
        beq @c
        dey
        dey
        lda [PSRC],y
        pha
        tya
        clc
        adc #16
        tay
        pla
        sta [PSRC],y
        tya
        sec
        sbc #16
        tay
        bra @m
@c:     ldx #0                  ; NLT hinein
@k:     txa
        clc
        adc #NLT
        tay
        lda [PSRC],y
        pha
        txa
        clc
        adc NLE1
        tay
        pla
        sta [PSRC],y
        inx
        inx
        cpx #16
        bcc @k
        inc NLN
        lda #1
        sta NLDY
        rts

; Zeilenstueck IRA..IRB (mit Vorzeichen NLPF) nach NLT
nl_mk:  ldx #0
        lda NLPF
        beq @n
        ldy #NLT+1
        sep #$20
        sta [PSRC],y
        rep #$20
        inx
@n:     lda IRA
        sta NLY
@l:     cpx #15
        bcs @e
        lda NLY
        cmp IRB
        bcs @e
        jsr ir_rd
        bcs @e
        pha
        txa
        clc
        adc #NLT+1
        tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
        inx
        inc NLY
        bra @l
@e:     txa
        ldy #NLT
        sep #$20
        sta [PSRC],y
        rep #$20
        rts

; Name IRA..IRB hinzu (ein alter Eintrag gleichen Namens wird ersetzt)
nl_add: stz NLPF
        jsr nl_mk
        jsr nl_find
        bcc @i
        txa
        jsr nl_del
@i:     jmp nl_ins
; Name IRA..IRB weg
nl_rm:  stz NLPF
        jsr nl_mk
        jsr nl_find
        bcc @r
        txa
        jmp nl_del
@r:     rts
; Absender = ich? C=1 ja (IRA/IRB = Absender)
nl_me:  lda IRNS
        sta IRA
        lda IRNE
        sta IRB
        ldx #TNNICK
        jmp ir_eqm

; ---------- Ereignisse aus ir_disp ----------
nl_join:
        jsr nl_me
        bcc @a
        stz NLN                 ; ich betrete einen Kanal: neue Liste
        lda #1
        sta NLDY
@a:     jsr nl_me
        jmp nl_add
nl_part:
        jsr nl_me
        bcc @a
        stz NLN
        lda #1
        sta NLDY
        rts
@a:     jmp nl_rm
nl_quit:
        jsr nl_me
        jmp nl_rm
; NICK alt -> neu, Vorzeichen bleibt
nl_nick:
        jsr nl_me
        stz NLPF
        jsr nl_mk
        jsr nl_find
        bcs @f
        rts
@f:     txa
        pha
        jsr nl_ra
        jsr nl_key
        cpx #3
        bcs @np
        dec a                   ; Vorzeichen
        tay
        lda [PSRC],y
        and #$00FF
        sta NLPF
@np:    pla
        jsr nl_del
        lda IRP1
        sta IRA
        lda IRP1E
        sta IRB
        jsr nl_mk
        jsr nl_find
        bcc @i
        txa
        jsr nl_del
@i:     jmp nl_ins
; KICK #kanal name :grund
nl_kick:
        lda IRP1E
        sta IRP
        jsr ir_ss
        lda IRP
        sta IRA
        jsr ir_w
        lda IRP
        sta IRB
        lda IRB
        cmp IRA
        beq @r
        jmp nl_rm
@r:     rts
; 353: Namen hinter ':' (durch Leerzeichen getrennt), mit Vorzeichen
nl_353: lda IRTX
        sta IRP
@l:     jsr ir_ss
        lda IRP
        cmp IRLIM
        bcs @r
        sta IRA
        jsr ir_w
        lda IRP
        sta IRB
        lda IRP
        pha
        stz NLPF
        jsr nl_mk
        jsr nl_find
        bcc @i
        txa
        jsr nl_del
@i:     jsr nl_ins
        pla
        sta IRP
        bra @l
@r:     rts
