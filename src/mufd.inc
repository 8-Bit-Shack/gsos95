; ================================================================
; GS/OS95 2.1.98: Teile der Wiedergabe in Bank X10 (X9 ist voll)
; ================================================================
; 2.1.97: Lautstaerkeebene. Zeile: MUVD = MUVLP + (MUQ - MUOP0) / 4 - MUQ,
; dann liegt der Wert von Kanal c bei PDST (Zeile) + MUVD + c
xf_mu_vrow:
        LDAL MUQ
        sec
        SBCL MUOP0
        STAL MUVD
        LDAL MUQ+2
        sbc #0
        lsr
        STAL MUVD+2
        LDAL MUVD
        ror
        STAL MUVD
        LDAL MUVD+2
        lsr
        STAL MUVD+2
        LDAL MUVD
        ror
        clc
        ADCL MUVLP
        STAL MUVD
        LDAL MUVD+2
        ADCL MUVLP+2
        STAL MUVD+2
        LDAL MUVD
        sec
        SBCL MUQ
        STAL MUVD
        LDAL MUVD+2
        SBCL MUQ+2
        STAL MUVD+2
        rtl
; Wert fuer Kanal MUCH: 0 = nichts, 1..65 = Lautstaerke + 1 -> MCHV.
; 2.2.9 (XM): $70+x/$80+x gleiten je Takt ab/auf, $90+x/$A0+x einmal ab/auf,
; $FE = Note aus. Mit Huellkurven (MUENP): Instrument in der Zelle setzt die
; Huellkurve des Kanals zurueck (ausser bei Note aus).
xf_mu_vcol:
        lda PSRC
        pha
        lda PSRC+2
        pha
        lda PDST
        clc
        ADCL MUVD
        sta PSRC
        lda PDST+2
        ADCL MUVD+2
        sta PSRC+2
        LDAL MUCH
        tay
        lda [PSRC],y
        and #$00FF
        STAL MLV
        LDAL MUC2
        tax
        lda #0
        STALX MCHVC
        LDAL MUENP
        ORAL MUENP+2
        beq @ne
        lda PDST                ; Huellkurven liegen bei Datei + MUENP (Datei = Zeile - MUQ)
        sec
        SBCL MUQ
        STAL MUEA
        lda PDST+2
        SBCL MUQ+2
        STAL MUEA+2
        LDAL MUEA
        clc
        ADCL MUENP
        STAL MUEA
        LDAL MUEA+2
        ADCL MUENP+2
        STAL MUEA+2
        LDAL MLV
        cmp #$00FE
        beq @ne
        LDAL MUB0               ; Instrument in der Zelle?
        and #$00F0
        STAL MLT
        LDAL MUB2
        and #$00F0
        ORAL MLT
        beq @ne
        lda #0
        STALX MCHET
        STALX MCHKO
        lda #$8000
        STALX MCHFD
@ne:    LDAL MLV
        bne *+5
        jmp @r
        cmp #$00FE
        bne @nk
        lda #1                  ; Note aus: ohne Huellkurve stumm
        STALX MCHKO
        LDAL MUENP
        ORAL MUENP+2
        beq @cut
        LDAL MUEA
        sta PSRC
        LDAL MUEA+2
        sta PSRC+2
        LDALX MCHS
        asl
        asl
        asl
        tay
        lda [PSRC],y
        and #$0001
        bne @r
@cut:   lda #0
        STALX MCHV
        bra @r
@nk:    cmp #$00A0
        bcc @n9
        and #$000F
        clc
        ADCLX MCHV
        cmp #65
        bcc @st
        lda #64
        bra @st
@n9:    cmp #$0090
        bcc @n7
        and #$000F
        STAL MLT
        LDALX MCHV
        sec
        SBCL MLT
        bcs @st
        lda #0
        bra @st
@n7:    cmp #$0070
        bcc @vv
        STALX MCHVC
        bra @r
@vv:    dec a
@st:    STALX MCHV
@r:     pla
        sta PSRC+2
        pla
        sta PSRC
        rtl

; 2.2.9: Kanaele auf Anfang (aus mu_start)
xf_mu_einit:
        ldx #MU_MC*2-2
@l:     lda #0
        STALX MCHET
        STALX MCHKO
        STALX MCHVC
        STALX MCHST             ; 2.3.0
        STALX MCHSX
        lda #$8000
        STALX MCHFD
        dex
        dex
        bpl @l
        lda #0
        STAL MUEA
        STAL MUEA+2
        STAL MUVX
        LDAL MUENP
        ORAL MUENP+2
        beq @r
        lda #1                  ; XM: Vibrato beginnt nach oben (FT2), MOD nach unten
        STAL MUVX
@r:     rtl

; 2.2.9: Lautstaerke A (0..64) des Kanals MUC2, C=1: Tremolo-Wert -> A = Viertelstufen
; 0..255 mit Huellkurve und Ausblenden; danach die Huellkurve einen Takt weiter.
; Kopf je Sample (16 Bytes bei MUEA + Index * 16): Flags (1 an, 2 halten, 4 Schleife,
; 8 Schleife endet mit Note aus), frei, Haltetakt, Schleife von, bis, letzter Takt,
; Ausblenden. Kurve (ein Byte je Takt) bei MUEA + 496 + Index * 326.
MU_ENVC = 326
xf_mu_env:
        tay
        lda #0
        rol
        STAL MLTV
        tya
        STAL MLV
        lda PSRC
        pha
        lda PSRC+2
        pha
        LDAL MUEA
        sta PSRC
        LDAL MUEA+2
        sta PSRC+2
        LDAL MUC2
        tax
        LDALX MCHS
        asl
        asl
        asl
        STAL MLR
        tay
        lda [PSRC],y
        and #$00FF
        STAL MLFL
        LDAL MUTK               ; Lautstaerkespalte gleitet (Takte 1..)
        beq @ns
        LDALX MCHVC
        beq @ns
        and #$000F
        STAL MLT
        LDALX MCHVC
        cmp #$0080
        bcc @dn
        LDALX MCHV
        clc
        ADCL MLT
        cmp #65
        bcc @sv
        lda #64
        bra @sv
@dn:    LDALX MCHV
        sec
        SBCL MLT
        bcs @sv
        lda #0
@sv:    STALX MCHV
        LDAL MLTV
        bne @ns
        LDALX MCHV
        STAL MLV
@ns:    lda #64
        STAL MLE
        LDAL MLFL
        and #$0001
        beq @ne
        LDALX MCHET
        STAL MLT
        LDALX MCHS
        phx
        tax
        LDALX mu_eot
        plx
        clc
        ADCL MLT
        tay
        lda [PSRC],y
        and #$00FF
        STAL MLE
@ne:    LDAL MLV                ; w = v * e / 16
        tax
        LDAL MLE
        jsr ml_gmul
        lsr
        lsr
        lsr
        lsr
        STAL MLW
        LDAL MUC2
        tax
        LDALX MCHKO
        beq @f1
        LDALX MCHFD
        xba
        and #$00FF
        bra @f2
@f1:    lda #128
@f2:    tax
        LDAL MLW
        jsr ml_gmul
        cmp #32640              ; / 128, hoechstens 255
        bcc @sh
        lda #255
        bra @s4
@sh:    asl
        xba
        and #$00FF
@s4:    STAL MLV4
        LDAL MUC2
        tax
        LDALX MCHKO             ; Note aus: ausblenden
        beq @nf
        LDAL MLR
        clc
        adc #10
        tay
        lda [PSRC],y
        STAL MLT
        LDALX MCHFD
        CMPL MLT
        beq @f0
        bcc @f0
        sec
        SBCL MLT
        bra @fs
@f0:    lda #0
@fs:    STALX MCHFD
@nf:    LDAL MLFL               ; Huellkurve einen Takt weiter
        and #$0001
        bne *+5
        jmp @x
        LDALX MCHET
        STAL MLT
        LDAL MLFL
        and #$0002
        beq @adv
        LDALX MCHKO
        bne @adv
        LDAL MLR
        clc
        adc #2
        tay
        lda [PSRC],y
        CMPL MLT
        beq @x                  ; halten
@adv:   LDAL MLR
        clc
        adc #8
        tay
        lda [PSRC],y
        CMPL MLT
        beq @nl
        bcc @nl
        LDAL MLT
        inc a
        STAL MLT
@nl:    LDAL MLFL
        and #$0004
        beq @st
        LDAL MLFL
        and #$0008
        beq @lp
        LDALX MCHKO
        bne @st
@lp:    LDAL MLR
        clc
        adc #6
        tay
        LDAL MLT
        cmp [PSRC],y
        bcc @st
        dey
        dey
        lda [PSRC],y
        STAL MLT
@st:    LDAL MLT
        STALX MCHET
@x:     pla
        sta PSRC+2
        pla
        sta PSRC
        LDAL MLV4
        rtl
mu_eot:
        .repeat 31, I
        .word 496 + I * MU_ENVC
        .endrepeat

; 2.2.9: Gleiten bei linearen Frequenzen (XM). A = Wert (1/16 Halbton je Takt),
; C=1: Ton hoeher -> A = Schritt in Perioden = P * x * 237 / 65536, gerechnet mit
; der Periode in der Mitte des Schritts (sonst laeuft es bei schnellem Gleiten weg)
xf_mu_lin:
        php
        and #$00FF
        bne @go
        plp
        lda #0
        rtl
@go:    ldx #237
        jsr ml_gmul
        STAL MLK
        LDAL MUC2
        tax
        LDALX MCHP
        STAL MLP
        tax
        LDAL MLK
        jsr ml_mulh
        lsr
        STAL MLD
        plp
        bcc @dn
        LDAL MLP
        sec
        SBCL MLD
        bra @m
@dn:    LDAL MLP
        clc
        ADCL MLD
@m:     tax
        LDAL MLK
        jsr ml_mulh
        bne *+5
        lda #1
        rtl
; A * X -> A (16 Bit), nur Stapel und Register (wie mu_gmul)
ml_gmul:
        phy
        pha
        ldy #0
        txa
@l:     beq @r
        lsr
        tax
        bcc @n
        tya
        clc
        adc 1,s
        tay
@n:     lda 1,s
        asl
        sta 1,s
        txa
        bra @l
@r:     pla
        tya
        ply
        ldx #0
        rts
; (A * X + $8000) >> 16 -> A, nur Stapel und Register
ml_mulh:
        pea 0                   ; 7,s Summe hoch
        pea 0                   ; 5,s Summe tief
        pea 0                   ; 3,s Faktor hoch
        pha                     ; 1,s Faktor tief
        txa
@l:     beq @d
        lsr
        tax
        bcc @n
        clc
        lda 5,s
        adc 1,s
        sta 5,s
        lda 7,s
        adc 3,s
        sta 7,s
@n:     lda 1,s
        asl
        sta 1,s
        lda 3,s
        rol
        sta 3,s
        txa
        bra @l
@d:     lda 5,s
        clc
        adc #$8000
        lda 7,s
        adc #0
        tax
        pla
        pla
        pla
        pla
        txa
        rts
; 2.2.9: Schleife strecken mit Zwischenwerten. MLA/MLB = dieser und der naechste Punkt
; (Bytes mit Vorzeichen), MUJ2 >> MLSH = Bruchteil in Achteln -> A = Wert (unteres Byte)
xf_mu_lerp:
        LDAL MLSH
        tax
        LDAL MUJ2
@s:     lsr
        dex
        bne @s
        and #$0007
        bne @go
        LDAL MLA
        rtl
@go:    tax
        LDAL MLB
        and #$00FF
        cmp #$0080
        bcc *+5
        ora #$FF00
        STAL MLB
        LDAL MLA
        and #$00FF
        cmp #$0080
        bcc *+5
        ora #$FF00
        STAL MLA
        LDAL MLB
        sec
        SBCL MLA
        STAL MLD
        lda #0
@m:     clc
        ADCL MLD
        dex
        bne @m
        cmp #$8000              ; / 8 mit Vorzeichen
        ror
        cmp #$8000
        ror
        cmp #$8000
        ror
        clc
        ADCL MLA
        rtl
; 2.2.9: Wert bei [PDST],y des Samples MUI2 - halbiert/geviertelt: Mittel aus 2/4 Werten
xf_mu_avg:
        LDAL MUI2
        tax
        LDALX SAHF
        bne @h
        lda [PDST],y
        rtl
@h:     STAL MLT
        tax                     ; Anzahl = 2^Halbierungen
        lda #1
@n2:    asl
        dex
        bne @n2
        tax
        lda #0
        STAL MLD
@l:     lda [PDST],y
        and #$00FF
        cmp #$0080
        bcc *+5
        ora #$FF00
        clc
        ADCL MLD
        STAL MLD
        iny
        dex
        bne @l
        LDAL MLT
        tax
        LDAL MLD
@s:     cmp #$8000
        ror
        dex
        bne @s
        rtl
; PSRC = Anfang der Datei -> MLBASE
ml_base:
        LDAL MUH
        sta PSRC
        LDAL MUH+2
        sta PSRC+2
        ldy #2
        lda [PSRC],y
        STAL MLBASE+2
        lda [PSRC]
        STAL MLBASE
        rts
; 2.2.9 vor dem Planen: SALEN = 0 fuer Samples, die kein Muster spielt, und fuer Doppelte
; (gleiche Laenge, Schleife und Daten wie ein frueheres; SADUP = dessen Nummer). SADL merkt die Laenge.
xf_mu_dup1:
        lda PSRC
        pha
        lda PSRC+2
        pha
        lda PDST
        pha
        lda PDST+2
        pha
        ldx #MU_NS*2-2
        lda #0
@c:     STALX MDUSE
        STALX SADUP
        dex
        dex
        bpl @c
        jsr ml_base
        LDAL MLBASE             ; Muster: MUNP * Kanaele Stuecke zu 256 Bytes ab MUOP0
        clc
        ADCL MUOP0
        sta PDST
        LDAL MLBASE+2
        adc #0
        sta PDST+2
        LDAL MUNCH
        tax
        LDAL MUNP
        jsr ml_gmul
        STAL MLW
@bl:    LDAL MLW
        beq @bd
        dec a
        STAL MLW
        ldy #0
@cl:    lda [PDST],y
        and #$00F0
        STAL MLT
        iny
        iny
        lda [PDST],y
        and #$00F0
        lsr
        lsr
        lsr
        lsr
        ORAL MLT
        beq @cn
        dec a
        cmp #MU_NS
        bcs @cn
        asl
        tax
        lda #1
        STALX MDUSE
@cn:    iny
        iny
        cpy #256
        bcc @cl
        lda PDST
        clc
        adc #256
        sta PDST
        bcc @bl
        inc PDST+2
        bra @bl
@bd:    lda #0
        STAL MLR                ; i * 2
@il:    LDAL MLR
        cmp #MU_NS*2
        bcc *+5
        jmp @x
        tax
        LDALX SALEN
        STALX SADL
        bne *+5
        jmp @in
        LDALX MDUSE
        bne @us
        lda #0                  ; nie gespielt
        STALX SALEN
        jmp @in
@us:    lda #0
        STAL MLE                ; j * 2
@jl:    LDAL MLE
        CMPL MLR
        bcc *+5
        jmp @in
        tay
        LDAL MLR
        tax
        tyx                     ; X = j * 2
        LDALX SADL
        STAL MLT
        LDALX SADUP
        beq *+5
        jmp @jn
        LDALX SALEN
        bne *+5
        jmp @jn
        LDALX SALS
        STAL MLK
        LDALX SALL
        STAL MLP
        LDAL MLR
        tax                     ; X = i * 2
        LDALX SADL
        CMPL MLT
        bne @jn
        LDALX SALS
        CMPL MLK
        bne @jn
        LDALX SALL
        CMPL MLP
        bne @jn
        txa                     ; Daten vergleichen
        asl
        tax
        LDAL MLBASE
        clc
        ADCLX SAOF
        sta PSRC
        LDAL MLBASE+2
        ADCLX SAOF+2
        sta PSRC+2
        LDAL MLE
        asl
        tax
        LDAL MLBASE
        clc
        ADCLX SAOF
        sta PDST
        LDAL MLBASE+2
        ADCLX SAOF+2
        sta PDST+2
        ldy #0
@cm:    lda [PSRC],y
        cmp [PDST],y
        bne @jn
        iny
        iny
        tya
        CMPL MLT
        bcc @cm
        LDAL MLR                ; gleich: i ist das Doppel von j
        tax
        LDAL MLE
        lsr
        inc a
        STALX SADUP
        lda #0
        STALX SALEN
        bra @in
@jn:    LDAL MLE
        inc a
        inc a
        STAL MLE
        jmp @jl
@in:    LDAL MLR
        inc a
        inc a
        STAL MLR
        jmp @il
@x:     pla
        sta PDST+2
        pla
        sta PDST
        pla
        sta PSRC+2
        pla
        sta PSRC
        rtl
; 2.2.9 nach dem Schreiben: Laengen zurueck, Doppelte uebernehmen die Tabellen des Ersten
xf_mu_dup2:
        ldx #MU_NS*2-2
@l:     LDALX SADL
        STALX SALEN
        LDALX SADUP
        beq @n
        dec a
        asl
        tay
        phx
        tyx
        LDALX SAA
        STAL MLT
        LDALX SAAS
        STAL MLK
        LDALX SAAU
        STAL MLP
        LDALX SAHF
        STAL MLD
        LDALX SALT
        STAL MLE
        LDALX SALTS
        STAL MLW
        LDALX SALQ
        STAL MLV4
        plx
        LDAL MLT
        STALX SAA
        LDAL MLK
        STALX SAAS
        LDAL MLP
        STALX SAAU
        LDAL MLD
        STALX SAHF
        LDAL MLE
        STALX SALT
        LDAL MLW
        STALX SALTS
        LDAL MLV4
        STALX SALQ
@n:     dex
        dex
        bmi *+5
        jmp @l
        rtl
MLBASE: .res 4
MDUSE:  .res MU_NS*2            ; 2.2.9: Sample kommt in einem Muster vor
SADUP:  .res MU_NS*2            ;         Doppel von Sample n (1..), 0 = eigenes
SADL:   .res MU_NS*2            ;         Laenge (SALEN ist beim Planen 0 fuer Unbenutzte/Doppelte)
MLA:    .res 2
MLB:    .res 2
MLSH:   .res 2
MUENP:  .res 4                  ; 2.2.9: Lage der Huellkurven im Modul (0 = keine)
MUEA:   .res 4                  ;         Zeiger darauf (aus der Zeile)
MULIN:  .res 2                  ;         <> 0: lineare Frequenzen (Gleiten je Takt aus der Periode)
MUVX:   .res 2                  ;         1 = Vibrato andersherum (XM)
MCHET:  .res MU_MC*2            ;         je Kanal: Takt in der Huellkurve
MCHKO:  .res MU_MC*2            ;         Note aus
MCHFD:  .res MU_MC*2            ;         Ausblenden ($8000 = voll)
MCHVC:  .res MU_MC*2            ;         Lautstaerkespalte gleitet ($7x ab, $8x auf)
MLV:    .res 2
MLTV:   .res 2
MLT:    .res 2
MLR:    .res 2
MLFL:   .res 2
MLE:    .res 2
MLW:    .res 2
MLV4:   .res 2
MLK:    .res 2
MLP:    .res 2
MLD:    .res 2

; Frequenz-Tabelle: Periode MUPER und Verschiebung X -> MUQT (64 Eintraege,
; je Periode, Verschiebung, Ergebnis, frei). C=1 gefunden (MUQT gesetzt)
xf_mu_fdc:
        txa
        STAL MUFK
        jsr mu_fdi
        LDALX MUFT
        CMPL MUPER
        bne @n
        LDALX MUFT+2
        CMPL MUFK
        bne @n
        LDALX MUFT+4
        STAL MUQT
        LDAL MUFK
        tax
        sec
        rtl
@n:     LDAL MUFK
        tax
        clc
        rtl
; nach dem Rechnen eintragen
xf_mu_fds:
        jsr mu_fdi
        LDAL MUPER
        STALX MUFT
        LDAL MUFK
        STALX MUFT+2
        LDAL MUQT
        STALX MUFT+4
        rtl
; X = Platz in der Tabelle (8 Bytes je Eintrag)
mu_fdi: LDAL MUFK
        asl
        asl
        asl
        EORL MUPER
        and #$003F
        asl
        asl
        asl
        tax
        rts
MUFK:   .res 2
MUFT:   .res 64*8
