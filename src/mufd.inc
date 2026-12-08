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
; Wert fuer Kanal MUCH: 0 = nichts, sonst Lautstaerke + 1 -> MCHV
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
        beq @r
        dec a
        pha
        LDAL MUC2
        tax
        pla
        STALX MCHV
@r:     pla
        sta PSRC+2
        pla
        sta PSRC
        rtl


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
