; ================================================================
; GS/OS95 2.3.0: grosse Samples streamen (Bank X11), nach dem Vorbild von
; NinjaTrackerPlus. Der Klangchip hat 64 KB; was nicht hineinpasst, bleibt im
; Hauptspeicher und laeuft ueber einen Puffer von 2 Seiten je Kanal:
; Oszillator A spielt Seite 1, B Seite 2, beide im Swap-Modus mit Unterbrechung.
; Ist eine Haelfte zu Ende, startet der Chip die andere, und die Unterbrechung
; fuellt die fertige Haelfte mit den naechsten 256 Bytes. Schleifen laufen in
; der Quelle (beliebig lang, genau). Am Ende des Samples wird der Rest mit
; Nullen gefuellt (ein Nullbyte haelt den Oszillator an) und der Oszillator
; auf "einmal" gestellt, damit er nicht mehr zuruecktauscht.
; Voraussetzung: die Unterbrechung des Klangchips kommt an (MUDTOK).
; Gestreamt wird, was sonst verkleinert werden muesste: zuerst alles ab
; 32760 Bytes, dann das jeweils groesste Sample, bis der Rest passt.
; ================================================================
st_wr:  php                     ; Register X = A
        sei
        pha
        sep #$20
@b:     lda $E0C03C
        bmi @b
        LDAL MUGV
        sta $E0C03C
        txa
        sta $E0C03E
        rep #$20
        pla
        sep #$20
        sta $E0C03D
        rep #$20
        plp
        rts
st_rd:  php                     ; A = Register X
        sei
        sep #$20
@b:     lda $E0C03C
        bmi @b
        LDAL MUGV
        sta $E0C03C
        txa
        sta $E0C03E
        lda $E0C03D             ; (erst der alte Wert)
        lda $E0C03D
        rep #$20
        and #$00FF
        plp
        rts
; C=0: streamen erlaubt
st_may: LDAL MUSTOFF
        bne @n
        LDAL MUDTOK
        beq @n
        clc
        rts
@n:     sec
        rts
; Sample X (* 2) wird gestreamt
st_mark:
        lda #1
        STALX SASTR
        lda #0
        STALX SALEN
        STALX SAHF
        LDAL MUSTN
        inc a
        STAL MUSTN
        rts
; vor dem Planen: nichts gestreamt; was ueber 32759 Bytes hat, gleich streamen
xf_st_pre:
        ldx #MU_NS*2-2
        lda #0
@c:     STALX SASTR
        STALX SASP
        STALX SASQ
        dex
        dex
        bpl @c
        STAL MUSTN
        ldx #MU_MC*2-2          ; kein Kanal streamt mehr (alte Unterbrechungen ins Leere)
@cc:    STALX MCHST
        dex
        dex
        bpl @cc
        jsr st_may
        bcs @r
        ldx #0
@l:     LDALX SALEN
        cmp #32760
        bcc @n
        jsr st_mark
@n:     inx
        inx
        cpx #MU_NS*2
        bcc @l
@r:     rtl
; passt nicht: das groesste Sample streamen. C=0: eins gewaehlt, neu planen
xf_st_pick:
        jsr st_may
        bcs @no
        lda #0
        STAL QMPT
        lda #$FFFF
        STAL QMPI
        ldx #0
@l:     LDALX SALEN
        cmp #4
        bcc @n
        CMPL QMPT
        bcc @n
        beq @n
        STAL QMPT
        txa
        STAL QMPI
@n:     inx
        inx
        cpx #MU_NS*2
        bcc @l
        LDAL QMPI
        bmi @no
        tax
        jsr st_mark
        clc
        rtl
@no:    sec
        rtl
; Seitenplan: die Pufferseiten (2 je Kanal, ganz oben) sind belegt
xf_st_pages:
        LDAL MUSTN
        beq @r
        LDAL MUNCH
        asl
        eor #$FFFF
        sec
        adc #256
        STAL MUSTB
        tax
        sep #$20
@l:     lda #1
        STALX MUPG
        inx
        cpx #256
        bcc @l
        rep #$20
@r:     rtl
; PSRC = Anfang der Sampledaten des Kanals QMSC
st_src: LDAL MUH
        sta PSRC
        LDAL MUH+2
        sta PSRC+2
        ldy #2
        lda [PSRC],y
        pha
        lda [PSRC]
        pha
        LDAL QMSC
        asl
        tax
        pla
        clc
        ADCLX MCHSO
        sta PSRC
        pla
        ADCLX MCHSO+2
        sta PSRC+2
        rts
; Haelfte QMSH des Kanals QMSC mit den naechsten 256 Bytes fuellen. QMSEND = 1: Sample zu Ende
st_fill:
        lda #0
        STAL QMSEND
        jsr st_src
        LDAL QMSC
        tax
        LDALX MCHSE
        STAL QMSE
        LDALX MCHSP
        STAL QMSP
        LDAL MUSTB
        clc
        ADCL QMSC
        clc
        ADCL QMSH
        STAL QMSPG
        php
        sei
        sep #$20
@b0:    lda $E0C03C
        bmi @b0
        LDAL MUGV
        ora #$60                ; Klang-RAM mit Auto-Inkrement
        sta $E0C03C
        lda #0
        sta $E0C03E
        LDAL QMSPG
        sta $E0C03F
        rep #$20
        lda #256
        STAL QMSN
@ch:    LDAL QMSE                ; Stueck bis zum Ende bzw. Schleifenende
        sec
        SBCL QMSP
        beq @end
        bcc @end
        CMPL QMSN
        bcc *+6
        LDAL QMSN
        STAL QMST
        LDAL QMSN
        sec
        SBCL QMST
        STAL QMSN
        LDAL QMSP
        tay
        clc
        ADCL QMST
        STAL QMSP
        LDAL QMST
        tax
        sep #$20
@l:     lda [PSRC],y
        eor #$80
        bne @nz
        lda #1
@nz:    xba
@b:     lda $E0C03C
        bmi @b
        xba
        sta $E0C03D
        iny
        dex
        bne @l
        rep #$20
        LDAL QMSN
        bne @ch
        bra @x
@end:   LDAL QMSC                ; Ende: Schleife -> von vorn, sonst Nullen
        tax
        LDALX MCHSLF
        beq @z
        LDALX MCHSLS
        STAL QMSP
        CMPL QMSE
        bcc @ch
@z:     lda #1
        STAL QMSEND
        LDAL QMSN
        tax
        sep #$20
@zl:    lda $E0C03C
        bmi @zl
        lda #0
        sta $E0C03D
        dex
        bne @zl
        rep #$20
@x:     plp
        LDAL QMSC
        tax
        LDAL QMSP
        STALX MCHSP
        rts
; Note auf Kanal MUCH (aus mu_note; beide Oszillatoren halten schon).
; C=1: Sample liegt im Klang-RAM (normaler Weg). C=0: gestreamt - Puffer gefuellt,
; Zeiger und Groesse gesetzt; danach Frequenz (mu_freq) und xf_st_go.
xf_st_note:
        LDAL MUC2
        STAL QMSC
        tax
        lda #0
        STALX MCHST
        STALX MCHSX
        LDALX MCHS
        STAL QMSI
        tax
        LDALX SASTR
        bne @st
        sec
        rtl
@st:    LDALX SALEN             ; (nach dem Laden wieder die Laenge)
        STAL QMSE
        LDAL MUOFF              ; 9xx: Anfang in Seiten
        and #$00FF
        xba
        STAL QMSP
        lda #0
        STAL QMSN                ; Schleife?
        LDALX SALL
        cmp #3
        bcc @nl
        clc
        ADCLX SALS
        bcs @nl
        CMPL QMSE
        beq *+4
        bcs @nl
        STAL QMSE
        lda #1
        STAL QMSN
@nl:    LDAL QMSP
        CMPL QMSE
        bcc @in
        LDAL QMSN                ; Anfang hinter dem Ende: mit Schleife ab Schleifenanfang, sonst still
        bne *+5
        jmp @off
        LDALX SALS
        STAL QMSP
@in:    LDAL QMSI
        asl
        tax
        LDALX SAOF
        pha
        LDALX SAOF+2
        pha
        LDAL QMSC
        asl
        tax
        pla
        STALX MCHSO+2
        pla
        STALX MCHSO
        LDAL QMSI
        tax
        LDALX SALS
        pha
        LDAL QMSC
        tax
        pla
        STALX MCHSLS
        LDAL QMSN
        STALX MCHSLF
        LDAL QMSE
        STALX MCHSE
        LDAL QMSP
        STALX MCHSP
        LDAL QMSI
        STALX MCHSN
        lda #0
        STALX MCHSC
        STALX MCHSL
        LDALX MCHV              ; Pegelanzeige (wie mu_note)
        STALX MCHD
        lda #1
        STALX MCHST
        lda #0                  ; beide Haelften fuellen
        STAL QMSH
        jsr st_fill
        LDAL QMSEND
        beq @h1
        LDAL QMSC
        tax
        lda #1
        STALX MCHSX
        bra @rg
@h1:    lda #1
        STAL QMSH
        jsr st_fill
        LDAL QMSEND
        beq @rg
        LDAL QMSC
        tax
        lda #2
        STALX MCHSX
@rg:    LDAL MUO0               ; Zeiger und Groesse (256 Bytes, Aufloesung 4)
        clc
        ADCL QMSC
        STAL QMSO
        LDAL MUSTB
        clc
        ADCL QMSC
        pha
        LDAL QMSO
        ora #$0080
        tax
        lda 1,s
        jsr st_wr
        LDAL QMSO
        ora #$0081
        tax
        pla
        inc a
        jsr st_wr
        LDAL QMSO
        ora #$00C0
        tax
        lda #4
        jsr st_wr
        LDAL QMSO
        ora #$00C1
        tax
        lda #4
        jsr st_wr
        clc
        rtl
@off:   LDAL QMSC                ; still: als gestreamt, aber zu Ende
        tax
        LDAL QMSI
        STALX MCHSN
        lda #2
        STALX MCHST
        clc
        rtl
; starten (nach der Frequenz): A laeuft, B wartet; mit Unterbrechung
xf_st_go:
        LDAL MUC2
        STAL QMSC
        tax
        LDALX MCHST
        cmp #1
        bne @r
        LDAL MUO0
        clc
        ADCL QMSC
        STAL QMSO
        LDALX MCHSD
        STAL QMSD
        LDALX MCHSX
        cmp #1
        bne @sw
        LDAL QMSO                ; schon in der ersten Haelfte zu Ende: A einmal, ohne Unterbrechung
        ora #$00A0
        tax
        LDAL QMSD
        ora #$02
        jsr st_wr
        bra @r
@sw:    cmp #2
        bne @b
        lda #$03                ; zweite Haelfte ist das Ende: B einmal
        bra @bw
@b:     lda #$0F
@bw:    ORAL QMSD
        pha
        LDAL QMSO
        ora #$00A1
        tax
        pla
        jsr st_wr
        LDAL QMSO
        ora #$00A0
        tax
        LDAL QMSD
        ora #$0E
        jsr st_wr
@r:     rtl
; Kanal QMSC: hat der Chip die Haelfte gewechselt? Dann die fertige nachfuellen
st_poll:
        LDAL QMSC
        tax
        LDALX MCHST
        cmp #1
        beq *+3
        rts
        LDAL MUO0
        clc
        ADCL QMSC
        STAL QMSO
        ora #$00A0
        tax
        jsr st_rd
        and #1
        beq @r0
        LDAL QMSO
        ora #$00A1
        tax
        jsr st_rd
        and #1
        beq @r1
        LDAL QMSC                ; beide halten: zu Ende
        tax
        lda #2
        STALX MCHST
        rts
@r0:    lda #0
        bra @rr
@r1:    lda #1
@rr:    STAL QMST
        LDAL QMSC
        tax
        LDALX MCHSL
        CMPL QMST
        bne *+3
        rts
        STAL QMSH                ; diese Haelfte ist fertig gespielt
        LDAL QMST
        STALX MCHSL
        LDALX MCHSX
        beq *+3
        rts                     ; Quelle ist schon zu Ende
        LDALX MCHSD
        STAL QMSD
        jsr st_fill
        LDAL QMSEND
        bne *+3
        rts
        LDAL QMSC
        tax
        lda #3
        STALX MCHSX
        LDAL QMSO                ; letzte Haelfte: einmal, haelt am Nullbyte, tauscht nicht zurueck
        clc
        ADCL QMSH
        ora #$00A0
        tax
        LDAL QMSD
        ora #$03
        jmp st_wr
; Unterbrechung eines Oszillators (A = Nummer * 2 aus Register $E0).
; C=1: nicht unserer. Sonst nachfuellen, C=0.
xf_st_irq:
        lsr
        sec
        SBCL MUO0
        bcc @no
        and #$FFFE
        STAL QMST
        LDAL MUNCH
        asl
        dec a
        CMPL QMST
        bcc @no
        LDAL QMST
        tax
        LDALX MCHST
        beq @no
        phd
        LDAL MUHBD
        tcd
        lda PSRC
        pha
        lda PSRC+2
        pha
        LDAL QMST
        STAL QMSC
        jsr st_poll
        pla
        sta PSRC+2
        pla
        sta PSRC
        pld
        clc
        rtl
@no:    sec
        rtl
; je Takt: alle gestreamten Kanaele nachsehen (falls eine Unterbrechung verloren ging)
xf_st_all:
        lda #0
        STAL QMSC
@l:     jsr st_poll
        LDAL QMSC
        inc a
        inc a
        STAL QMSC
        lsr
        CMPL MUNCH
        bcc @l
        rtl
SASTR:  .res MU_NS*2            ; Sample wird gestreamt
MUSTN:  .res 2                  ; Anzahl gestreamter Samples
MUSTB:  .res 2                  ; erste Pufferseite (256 - 2 * Kanaele)
MUSTOFF: .res 2                 ; 1 = nicht streamen (verkleinern wie 2.2.9)
MCHST:  .res MU_MC*2            ; je Kanal: 0 nicht gestreamt, 1 laeuft, 2 zu Ende
MCHSX:  .res MU_MC*2            ; Quelle zu Ende (1/2: schon beim Anschlag in Haelfte 1/2, 3: spaeter)
MCHSL:  .res MU_MC*2            ; Haelfte, die zuletzt lief
MCHSP:  .res MU_MC*2            ; Lage im Sample
MCHSE:  .res MU_MC*2            ; Ende (Laenge bzw. Schleifenende)
MCHSLS: .res MU_MC*2            ; Schleifenanfang
MCHSLF: .res MU_MC*2            ; 1 = Schleife
MCHSO:  .res MU_MC*4            ; Lage der Daten in der Datei
QMPT:    .res 2
QMPI:    .res 2
QMSC:    .res 4
QMSI:    .res 2
QMSH:    .res 2
QMSO:    .res 2
QMSD:    .res 2
QMST:    .res 2
QMSE:    .res 2
QMSP:    .res 2
QMSN:    .res 2
QMSPG:   .res 2
QMSEND:  .res 2

; ================================================================
; 2.4.10: Samples auf zwei Tabellen teilen.
; Eine Tabelle des Klangchips muss an einer durch ihre Groesse teilbaren Seite
; anfangen. Ein Sample von 2110 Bytes braucht deshalb eine 4-KB-Tabelle und
; versperrt 16 Seiten, obwohl es nur 9 fuellt. Bei vielen Samples knapp ueber
; einer Zweierpotenz passte dadurch ein Stueck von 42 KB nicht in 64 KB, und
; es wurde halbiert (dumpf) oder gestreamt. Jetzt: Oszillator A spielt die
; ersten 2^k - 9 Bytes, haelt am Nullbyte und startet (Swap) den Partner B,
; der den Rest einmal spielt - dieselbe Technik wie bei Schleifen, nur ohne
; Umrechnen (SALQ = 16384). Geteilt wird nur, wenn der Plan sonst nicht passt.
; Kennzeichen beim Spielen: SALT <> 0 und keine Schleife.
; ================================================================
SASP:   .res MU_NS*2            ; 1 = Sample teilen
TLM:    .word 1
TLK:    .word 0
TLR:    .word 0
TLN:    .word 0
TLJ:    .word 0
TLE:    .word 0
TLI:    .word 0
TLC:    .word 0
TLBI:   .word 0
TLBS:   .word 0
TLSC:   .word 0
TLPN:   .word 0
TLPU:   .word 0
TLAS:   .word 0
; X = Sample * 2 -> C=1: wird geteilt (gewaehlt, nicht halbiert, nicht gestreamt, keine Schleife)
tl_act: LDALX SASP
        beq @n
        LDALX SAHF
        bne @n
        LDALX SASTR
        bne @n
        LDALX SALL
        cmp #3
        bcs @n
        sec
        rts
@n:     clc
        rts
; A = Laenge T -> TLK = 2^k <= T + 8 (k >= 9), TLR = T + 9 - 2^k (Rest), TLN = Rest + 9,
; TLJ = Tabelle des Rests (2^j >= TLN). C=1: Teilen spart Seiten (2^j < 2^k). X bleibt.
tl_calc:
        clc
        adc #8
        STAL TLR
        lda #$4000
        STAL TLK
@k:     LDAL TLR
        CMPL TLK
        bcs @kf
        LDAL TLK
        lsr
        STAL TLK
        cmp #512
        bcs @k
@no:    clc
        rts
@kf:    LDAL TLR
        inc a
        sec
        SBCL TLK
        STAL TLR
        clc
        adc #9
        STAL TLN
        lda #256
        STAL TLJ
@j:     LDAL TLJ
        CMPL TLN
        bcs @jf
        asl
        STAL TLJ
        bra @j
@jf:    CMPL TLK
        bcs @no
        sec
        rts
; der Plan passt nicht: das Sample teilen, bei dem es am meisten spart. C=0: eins gewaehlt
xf_mu_split:
        lda #0
        STAL TLBS
        lda #$FFFF
        STAL TLBI
        ldx #0
@l:     LDALX SASP
        bne @n
        LDALX SAHF
        bne @n
        LDALX SASTR
        bne @n
        LDALX SALL
        cmp #3
        bcs @n
        LDALX SALEN
        cmp #32760
        bcs @n
        cmp #512
        bcc @n
        jsr tl_calc
        bcc @n
        LDAL TLK
        sec
        SBCL TLJ
        CMPL TLBS
        bcc @n
        beq @n
        STAL TLBS
        txa
        STAL TLBI
@n:     inx
        inx
        cpx #MU_NS*2
        bcc @l
        LDAL TLBI
        bmi @f
        tax
        lda #1
        STALX SASP
        clc
        rtl
@f:     jmp tl_squeeze
; Nichts mehr zu teilen: eine Schleife stauchen. Sie wird sonst auf die naechste
; Zweierpotenz gestreckt (2516 -> 4096 Bytes); gestaucht kommt sie in die halbe
; Tabelle (2516 -> 2048, etwa ein Fuenftel weniger Hoehen) - viel besser als das
; ganze Sample zu halbieren. Gewaehlt: die groesste Tabelle, bei gleichen die
; kuerzeste Schleife (geringster Verlust). Nicht bei weiten Perioden (XM).
tl_squeeze:
        LDAL MUWIDE
        beq *+5
        jmp @f
        lda #0
        STAL TLBS
        lda #$FFFF
        STAL TLBI
        STAL TLE
        ldx #0
@l:     LDALX SASQ
        bne @n
        LDALX SAHF
        bne @n
        LDALX SASTR
        bne @n
        LDALX SALEN
        cmp #4
        bcc @n
        LDALX SALL
        cmp #513
        bcc @n
        cmp #32769
        bcs @n
        STAL TLN
        lda #1024
@j:     CMPL TLN
        bcs @jf
        asl
        bra @j
@jf:    STAL TLK                ; nur bis 3/4 der Tabelle (sonst waere es fast ein Halbieren)
        lsr
        lsr
        eor #$FFFF
        sec
        ADCL TLK
        CMPL TLN
        bcc @n
        LDAL TLK
        CMPL TLBS
        bcc @n
        bne @t
        LDAL TLN                ; gleiche Tabelle: kuerzere Schleife?
        CMPL TLE
        bcs @n
        LDAL TLBS
@t:     STAL TLBS
        LDAL TLN
        STAL TLE
        txa
        STAL TLBI
@n:     inx
        inx
        cpx #MU_NS*2
        bcc @l
        LDAL TLBI
        bmi @f
        tax
        lda #1
        STALX SASQ
        clc
        rtl
@f:     sec
        rtl
SASQ:   .res MU_NS*2            ; 1 = Schleife in die halbe Tabelle
; X bleibt nicht. A = Schleifenlaenge -> fuer die Tabellengroesse: gestaucht die Haelfte
xf_mu_sqz:
        pha
        jsr tl_sqa
        pla
        bcc @r
        inc a
        lsr
@r:     rtl
tl_sqa: LDAL MUI2
        tax
        LDALX SASQ
        beq @n
        LDALX SAHF
        bne @n
        LDAL MUWIDE
        bne @n
        sec
        rts
@n:     clc
        rts
xf_mu_qcap:
        pha
        jsr tl_sqa
        pla
        bcs @q
        cmp #16385
        bcc @r
        lda #16384
@r:     rtl
@q:     cmp #32768
        bcc @r
        lda #32767
        rtl
; aus mu_alen: geteilt -> MUT0 = 2^k - 9
xf_mu_alen2:
        LDAL MUI2
        tax
        jsr tl_act
        bcc @r
        LDALX SALEN
        jsr tl_calc
        bcc @r
        LDAL TLK
        sec
        sbc #9
        STAL MUT0
@r:     rtl
; aus mu_plan: Tabelle fuer den Rest (in der Runde ihrer Groesse MUPSC)
xf_mu_ptail:
        LDAL MUI2
        tax
        jsr tl_act
        bcc @r
        LDALX SALEN
        jsr tl_calc
        bcc @r
        ldy #0
        LDAL TLJ
@s:     cmp #257
        bcc @sf
        lsr
        iny
        bra @s
@sf:    tya
        CMPL MUPSC
        bne @r
        STAL TLSC
        LDAL TLJ
        xba
        and #$00FF
        STAL TLPN
        LDAL TLN
        clc
        adc #255
        xba
        and #$00FF
        STAL TLPU
        jsr tl_alloc
        bne @g
        INCL MUFAIL
        rtl
@g:     pha
        LDAL MUI2
        tax
        pla
        STALX SALT
        LDAL TLSC
        STALX SALTS
        lda #16384
        STALX SALQ
@r:     rtl
; TLPU Seiten an einer durch TLPN teilbaren Seite belegen -> A = erste Seite (Z=1: kein Platz)
tl_alloc:
        lda #0
@s:     STAL TLAS
        clc
        ADCL TLPU
        cmp #257
        bcs @no
        LDAL TLAS
        tax
        LDAL TLPU
        tay
@c:     LDALX MUPG
        and #$00FF
        bne @nf
        inx
        dey
        bne @c
        LDAL TLAS
        tax
        LDAL TLPU
        tay
@b:     lda #1
        sep #$20
        STALX MUPG
        rep #$20
        inx
        dey
        bne @b
        LDAL TLAS
        rts
@nf:    LDAL TLAS
        clc
        ADCL TLPN
        bra @s
@no:    lda #0
        rts
; aus mu_upload: den Rest schreiben. C=1: war ein geteiltes Sample (nichts weiter zu tun)
xf_mu_wtail:
        LDAL MUI2
        tax
        jsr tl_act
        bcs *+5
        jmp @no
        LDALX SALT
        beq @no
        xba
        STAL MURA
        JSLF xf_mu_srcf
        LDAL MUI2
        tax
        LDALX SALEN
        STAL TLE
        jsr tl_calc
        LDAL TLK
        sec
        sbc #9
        STAL TLI
        lda #0
        STAL TLC
@w:     LDAL TLI
        CMPL TLE
        bcs @z
        JSLF xf_mu_getf
        JSLF xf_mu_putf
        INCL TLI
        INCL TLC
        bra @w
@z:     LDAL TLN
        clc
        adc #255
        and #$FF00
        STAL TLE
@zl:    LDAL TLC
        CMPL TLE
        bcs @ok
        lda #0
        JSLF xf_mu_putf
        INCL TLC
        bra @zl
@ok:    sec
        rtl
@no:    clc
        rtl
; aus mu_note (X = Sample * 2): A = Tabelle des Partners oder 0, TLM = sein Modus
xf_mu_tl0:
        lda #1
        STAL TLM
        LDALX SALT
        beq @r
        LDALX SALL
        cmp #3
        bcs @y
        lda #3
        STAL TLM
        LDALX SAA
        CMPL MUT
        beq @y
        lda #0                  ; mit Versatz (9xx): nur der Anfang
        rtl
@y:     LDALX SALT
@r:     rtl
