; ================================================================
; GS/OS95 2.1.86: MOD-Abspielkern (Bank X9, eingebunden aus mu.inc)
; - Formate: M.K. M!K! FLT4 4CHN (4 Kanaele), 6CHN, 8CHN OCTA CD81,
;   alte Soundtracker-Module mit 15 Instrumenten (ohne Kennung)
; - alle ProTracker-Effekte 0-F und E0-EF (E0 Filter, E3 Glissando,
;   EF Invert Loop ohne Wirkung; 9xx auf Seitengrenzen angenaehert)
; - Feinstimmung, Stereo L R R L (8xx / E8x setzen links/rechts)
; - zu grosse Module: Samples beim Hochladen halbieren / vierteln
; Oszillatoren 32-Kanaele .. 31, Klang-RAM-Seiten 0-31 und $80-$8F
; bleiben frei (Systemklaenge).
; ================================================================
MU_HFMAX = 7                    ; 2.2.9: Samples hoechstens 7-mal halbieren
MU_MC  = 12                     ; hoechstens Kanaele (2.2.8: 12; Oszillatoren 6..29)

; ---------- Kopf ----------
; C=1: kein MOD
mu_parse:
        lda #0
        STAL MUHALF
        STAL MUWIDE
        STAL MULIN
        LDAL MUSZ+2
        bne @s
        LDAL MUSZ
        cmp #600+256
        bcs @s
        sec
        rts
@s:     lda #4                  ; Kennung bei 1080
        STAL MUNCH
        lda #31
        STAL MUNSX
        LDAL MUSZ+2
        bne @k
        LDAL MUSZ
        cmp #1084+1024
        bcc @old
@k:     lda #1080               ; (klein-endian wie mu_sigs)
        jsr mu_wl
        STAL MUT
        lda #1082
        jsr mu_wl
        STAL MUT2
        ldx #0
@sig:   LDALX mu_sigs
        beq @old
        CMPL MUT
        bne @sn
        LDALX mu_sigs+2
        CMPL MUT2
        bne @sn
        LDALX mu_sigs+4
        STAL MUNCH
        bra @new
@sn:    txa
        clc
        adc #6
        tax
        bra @sig
@old:   lda #15                 ; Soundtracker: 15 Instrumente, kein Kennzeichen
        STAL MUNSX
        lda #470
        STAL MUOL
        lda #472
        STAL MUOO
        lda #600
        STAL MUOP0
        bra @hd
@new:   lda #950
        STAL MUOL
        lda #952
        STAL MUOO
        lda #1084
        STAL MUOP0
@hd:    LDAL MUNCH              ; Bytes je Zeile, Oszillator 0
        asl
        asl
        STAL MUPB
        lda #15                 ; 2.1.92: Paare bis 28/29, 30/31 frei
        sec
        SBCL MUNCH
        asl
        STAL MUO0
        LDAL MUOL               ; Laenge
        jsr mu_b
        bne *+5
        jmp @bad
        cmp #129
        bcc *+5
        jmp @bad
        STAL MULEN
        lda #0                  ; groesstes Muster
        STAL MUNP
        ldx #0
@o:     phx
        txa
        clc
        ADCL MUOO
        jsr mu_b
        plx
        cmp #128
        bcc *+5
        jmp @bad
        CMPL MUNP
        bcc @on
        STAL MUNP
@on:    inx
        cpx #128
        bcc @o
        INCL MUNP
        LDAL MUNP               ; Samples ab Musteranfang + MUNP * Kanaele * 256
        jsr mu_patofs           ; -> MUQ = Lage von Muster A
        lda #0
        STAL MUI
@l:     LDAL MUI
        CMPL MUNSX
        bcc *+5
        jmp @rest
        ldx #30
        jsr mu_gmul
        clc
        adc #20
        STAL MUT                ; Kopf des Samples
        LDAL MUI
        asl
        STAL MUI2
        asl
        tax
        LDAL MUQ
        STALX SAOF
        LDAL MUQ+2
        STALX SAOF+2
        LDAL MUT                ; Laenge (Worte)
        clc
        adc #22
        jsr mu_w
        STAL MUT2
        LDAL MUQ                ; Lage weiter (Laenge * 2, 17 Bit)
        clc
        ADCL MUT2
        STAL MUQ
        lda #0
        ADCL MUQ+2
        STAL MUQ+2
        LDAL MUQ
        clc
        ADCL MUT2
        STAL MUQ
        lda #0
        ADCL MUQ+2
        STAL MUQ+2
        LDAL MUI2
        tax
        LDAL MUT2               ; in Bytes, hoechstens 65534
        asl
        bcc *+5
        lda #$FFFE
        STALX SALEN
        LDAL MUT                ; Feinstimmung
        clc
        adc #24
        jsr mu_b
        pha                     ; 2.2.8: obere Bits (vom XM-Umsetzer): Bit 7 = Perioden bis
        and #$0080              ; 4095, Bits 4-5 = Sample klingt 0..3 Oktaven hoeher
        ORAL MUWIDE
        STAL MUWIDE
        lda 1,s                 ; 2.2.9: Bit 6 = lineare Frequenzen
        and #$0040
        ORAL MULIN
        STAL MULIN
        LDAL MUI2
        tax
        lda 1,s
        lsr
        lsr
        lsr
        lsr
        and #$0003
        STALX SAOC
        pla
        and #$000F
        STALX SAFT
        LDAL MUT                ; Lautstaerke
        clc
        adc #25
        jsr mu_b
        cmp #65
        bcc *+5
        lda #64
        pha
        LDAL MUI2
        tax
        pla
        STALX SAVOL
        LDAL MUT                ; Schleife (Soundtracker: Anfang in Bytes)
        clc
        adc #26
        jsr mu_w
        STAL MUT3
        LDAL MUNSX
        cmp #15
        beq @ls
        LDAL MUT3
        asl
        STAL MUT3
@ls:    LDAL MUI2
        tax
        LDAL MUT3
        STALX SALS
        LDAL MUT
        clc
        adc #28
        jsr mu_w
        asl
        pha
        LDAL MUI2
        tax
        pla
        STALX SALL
        cmp #3                  ; Schleife innerhalb der Laenge?
        bcc @nx
        clc
        ADCLX SALS
        CMPLX SALEN
        bcc @nx
        beq @nx
        LDALX SALEN             ; kuerzen
        sec
        SBCLX SALS
        bcs *+5
        lda #0
        STALX SALL
@nx:    INCL MUI
        jmp @l
@rest:  LDAL MUNSX              ; fehlende Samples leer
        STAL MUI
@z:     LDAL MUI
        cmp #MU_NS
        bcs @ok
        asl
        tax
        lda #0
        STALX SALEN
        STALX SALL
        STALX SAVOL
        INCL MUI
        bra @z
@ok:    clc
        rts
@bad:   sec
        rts
mu_sigs: .byte "M.K."
        .word 4
        .byte "M!K!"
        .word 4
        .byte "FLT4"
        .word 4
        .byte "4CHN"
        .word 4
        .byte "6CHN"
        .word 6
        .byte "8CHN"
        .word 8
        .byte "OCTA"
        .word 8
        .byte "CD81"
        .word 8
        .byte "10CH"            ; 2.2.8
        .word 10
        .byte "12CH"
        .word 12
        .word 0

; Wort klein-endian an Lage A
mu_wl:  tay
        jsr mu_ptr
        lda [PSRC],y
        rts
; MUQ = Lage von Muster A (Musteranfang + A * Kanaele * 256)
mu_patofs:
        pha
        LDAL MUNCH
        tax
        pla
        jsr mu_gmul               ; A * Kanaele (hoechstens 128*8)
        pha
        xba
        and #$00FF
        STAL MUQ+2
        pla
        xba
        and #$FF00
        clc
        ADCL MUOP0
        STAL MUQ
        lda #0
        ADCL MUQ+2
        STAL MUQ+2
        rts

; ---------- Samples ins Klang-RAM (2.1.87) ----------
; Erst planen (nur Seiten belegen): passt nicht alles, wird das groesste
; noch nicht geviertelte Sample halbiert (SAHF 0..2) und neu geplant.
; Dann schreiben. Anschlag-Tabelle: Sample bis Schleifenende, danach 0
; (= Halt, der Partner-Oszillator mit der Schleife startet im Swap-Modus).
; Schleifen-Tabelle: Schleife auf 2^k Bytes umgerechnet (SALQ = Laenge/2^k
; in Q14, die Periode des Schleifen-Oszillators wird damit verkleinert).
mu_upload:
        pea 0                   ; 2.2.9: Systemlautstaerke (Battery-RAM $1E) fuer das GLU-Register;
        pea $001E               ; aus $C03C zurueckgelesen stimmt sie auf echter Hardware nicht immer
        TOOL $0C03              ; ReadBParam
        pla
        and #$000F
        STAL MUGV
        jsr mu_s0sv             ; 2.1.94: Seiten 0-7 sichern und mitbenutzen
        JSLF xf_mu_dup1         ; 2.2.9: nie gespielte und doppelte Samples brauchen kein Klang-RAM
        LDAL MUDTOK             ; 2.3.0: kommt die Unterbrechung des Klangchips an? (einmal pruefen:
        bne @pk                 ; Zeitgeber an und kurz warten) - nur dann wird gestreamt
        lda #125
        STAL MUTMP
        jsr mu_dton
        phy                     ; 2.4.12: laenger warten (bis etwa eine halbe Sekunde bei 2,8 MHz) - kam die
        ldy #6                  ; erste Unterbrechung zu spaet, wurde das erste Stueck verkleinert gespielt
@pq0:   ldx #20000
@pq:    LDAL MUDTOK
        bne @pk0
        dex
        bne @pq
        dey
        bne @pq0
@pk0:   ply
@pk:    JSLF xf_st_pre          ; was ueber 32759 Bytes hat, wird gestreamt
        ldx #MU_NS*2-2
@h0:    lda #0
        STALX SAHF
        dex
        dex
        bpl @h0
        lda #0
        STAL MUHALF
        STAL MUI                ; 2.1.92: Anschlag ueber 32 KB -> halbieren
@pv:    LDAL MUI                ; statt abschneiden
        cmp #MU_NS
        bcs @pl
        asl
        STAL MUI2
@pw:    LDAL MUI2
        tax
        LDALX SAHF
        cmp #MU_HFMAX           ; 2.2.9: bis 1/128 (vorher 1/4 - was dann nicht passte, fehlte ganz)
        bcs @px
        LDALX SALEN
        jsr mu_hlen
        STAL MUT0
        LDALX SALL
        cmp #3
        bcc @pa
        jsr mu_hlen
        STAL MUT2
        LDALX SALS
        jsr mu_hlen
        clc
        ADCL MUT2
        CMPL MUT0
        bcs @pa
        STAL MUT0
@pa:    LDAL MUT0
        cmp #32760
        bcc @px
        LDAL MUI2
        tax
        LDALX SAHF
        inc a
        STALX SAHF
        STAL MUHALF
        bra @pw
@px:    INCL MUI
        bra @pv
@pl:    jsr mu_plan             ; C=0: passt
        bcc @wr
        JSLF xf_mu_split        ; 2.4.10: erst ein Sample auf zwei Tabellen teilen (must.inc)
        bcc @pl
        JSLF xf_st_pick         ; 2.3.0: das groesste Sample streamen statt verkleinern (C=0: neu planen)
        bcc @pl
        jsr mu_shrink           ; C=1: nichts mehr zu verkleinern
        bcc @pl
@wr:    lda #0
        STAL MUI
@l:     LDAL MUI
        cmp #MU_NS
        bcc *+5
        jmp @ok
        asl
        STAL MUI2
        tax
        LDALX SAA
        bne *+5
        jmp @nx
        pha
        jsr mu_alen             ; MUT0 = Anschlag-Laenge
        pla
        xba                     ; Anschlag schreiben
        jsr mu_ram
        lda #0
        STAL MUJ
        jsr mu_src
@w:     LDAL MUJ
        CMPL MUT0               ; (MUT0 je Sample aus SAAL)
        bcs @wz
        jsr mu_hidx
        JSLF xf_mu_avg          ; 2.2.9: halbierte Samples gemittelt statt jeden zweiten Wert
        jsr mu_cv
        jsr mu_put
        INCL MUJ
        bra @w
@wz:    LDAL MUI2               ; Rest bis Tabellenende: Nullen
        tax
        LDALX SAAU              ; 2.1.92: nur die belegten Seiten
        STAL MUT2
@wq:    LDAL MUJ
        CMPL MUT2
        bcs @lp
        lda #0
        jsr mu_put
        INCL MUJ
        bra @wq
@lp:    JSLF xf_mu_wtail        ; 2.4.10: geteiltes Sample: der Rest steht in der zweiten Tabelle
        bcc *+5
        jmp @nx
        LDAL MUI2               ; Schleife umgerechnet schreiben
        tax
        LDALX SALT
        bne *+5
        jmp @nx
        xba
        jsr mu_ram
        jsr mu_src
        LDAL MUI2
        tax
        LDALX SALS
        jsr mu_hlen
        STAL MUT                ; Schleifenanfang (umgerechnet)
        LDALX SALL
        jsr mu_hlen
        STAL MUT3               ; Schleifenlaenge (umgerechnet)
        LDAL MUT3               ; 2.2.8: Schritt = Laenge, bei kurzen Schleifen in der
        STAL MULM               ; 256er-Tabelle das groesste Vielfache <= 256
        LDALX SALTS
        bne @n1
        LDAL MUT3
        jsr mu_lmul
        STAL MULM
        LDAL MUI2
        tax
@n1:    LDALX SALTS
        clc                     ; 2.2.9: Bruchteil in Achteln = MUJ2 >> (5 + Groessencode)
        adc #5
        STAL MLSH
        LDALX SALTS
        jsr mu_tbl
        STAL MUT2               ; Tabellenlaenge 2^k
        lda #0
        STAL MUK                ; Quelle (0..Laenge-1)
        STAL MUJ                ; Ziel
        STAL MUJ2               ; Bruchteil
@wl:    LDAL MUJ
        CMPL MUT2
        bcc *+5
        jmp @nx
        LDAL MUK
        clc
        ADCL MUT
        jsr mu_hix
        JSLF xf_mu_avg
        STAL MLA                ; 2.2.9: zwischen diesem und dem naechsten Punkt der Schleife
        LDAL MUK                ; (am Ende wieder der erste) in Achteln - einzelne Punkte zu
        inc a                   ; verdoppeln rauscht
        CMPL MUT3
        bcc *+5
        lda #0
        clc
        ADCL MUT
        jsr mu_hix
        JSLF xf_mu_avg
        STAL MLB
        JSLF xf_mu_lerp
        jsr mu_cv
        jsr mu_put
        INCL MUJ
        LDAL MUJ2               ; Quelle += Laenge (bzw. Vielfaches) / 2^k
        clc
        ADCL MULM
        STAL MUJ2
@st:    LDAL MUJ2
        CMPL MUT2
        bcc @wl
        sec
        SBCL MUT2
        STAL MUJ2
        INCL MUK
        LDAL MUK
        CMPL MUT3
        bcc @st
        lda #0
        STAL MUK
        bra @st
@nx:    INCL MUI
        jmp @l
@ok:    JSLF xf_mu_dup2
        LDAL MUFAIL
        cmp #1
        rts

; A = Schleifenlaenge -> bis 128: verdoppeln, bis sie ueber 128 ist. Die kurze Schleife
; steht dann 2, 4, 8 ... mal in der 256er-Tabelle (2.2.8 nahm das groesste Vielfache -
; bei 9 x 28 sind die Durchgaenge aber ungleich, das brummt; 2.2.9: Zweierpotenz und
; Zwischenwerte, dann sind alle Durchgaenge gleich)
mu_lmul:
        cmp #2
        bcc @r
@a:     cmp #129
        bcs @r
        asl
        bra @a
@r:     rts
; Laengen des Samples MUI2 (Bytes, umgerechnet): Anschlag -> MUT0
mu_alen:
        LDAL MUI2
        tax
        LDALX SALEN
        jsr mu_hlen
        STAL MUT0
        LDALX SALL
        cmp #3
        bcc @c
        jsr mu_hlen
        STAL MUT2
        LDALX SALS
        jsr mu_hlen
        clc
        ADCL MUT2
        CMPL MUT0
        bcs @c
        STAL MUT0
@c:     LDAL MUT0
        cmp #32759              ; + 9 passt noch in 32 KB
        bcc *+5
        lda #32759
        STAL MUT0
        JSLF xf_mu_alen2        ; 2.4.10: geteilt -> nur der Anfang (2^k - 9)
        rts
xf_mu_getf:
        jsr mu_hix
        JSLF xf_mu_avg
        jsr mu_cv
        rtl
xf_mu_putf:
        jsr mu_put
        rtl
xf_mu_srcf:
        jsr mu_src
        rtl

; nur Seiten belegen (SAA/SAAS/SAAU/SALT/SALTS/SALQ). C=1: nicht alles passte
; 2.1.92: Tabellen nach Groesse absteigend (7..0) verteilen; ein Anschlag
; belegt nur die Seiten bis zu seinem Halt (+ 8 Nullbytes Reserve), der Rest
; der ausgerichteten Tabelle bleibt fuer kleinere Samples frei.
mu_plan:
        ldx #0                  ; Seiten 0-7 und $80-$8F belegt (Systemklaenge)
@z:     lda #0
        cpx #1                  ; Seite 0 immer belegt (Seite 0 = "kein Platz")
        bcc @y
        cpx #8
        bcs @z2
        LDAL MUP0               ; 2.1.94: gesichert -> frei
        eor #1
        bra @f
@z2:
        cpx #$80
        bcc @f
        cpx #$90
        bcs @f
@y:     lda #1
@f:     sep #$20
        STALX MUPG
        rep #$20
        inx
        cpx #256
        bcc @z
        JSLF xf_st_pages        ; 2.3.0: Pufferseiten der gestreamten Kanaele
        lda #0
        STAL MUFAIL
        ldx #MU_NS*2-2
@c0:    lda #0
        STALX SAA
        STALX SALT
        STALX SAAU
        dex
        dex
        bpl @c0
        lda #7
        STAL MUPSC
@sc:    lda #0
        STAL MUI
@l:     LDAL MUI
        cmp #MU_NS
        bcc *+5
        jmp @nsc
        asl
        STAL MUI2
        tax
        LDALX SALEN             ; Anschlag
        jsr mu_hlen
        cmp #4
        bcs *+5
        jmp @nx
        jsr mu_alen
        LDAL MUT0
        clc
        adc #9                  ; Halt-Byte + Reserve
        jsr mu_size
        LDAL MUSC
        CMPL MUPSC
        bne @lp
        LDAL MUT0               ; benutzte Seiten
        clc
        adc #9+255
        xba
        and #$00FF
        STAL MUPU
        jsr mu_alloc
        bne @ga
        INCL MUFAIL
        bra @lp
@ga:    STAL MUT3
        LDAL MUI2
        tax
        LDAL MUT3
        STALX SAA
        LDAL MUSC
        STALX SAAS
        LDAL MUPU
        xba
        STALX SAAU
@lp:    JSLF xf_mu_ptail        ; 2.4.10: Rest eines geteilten Samples
        LDAL MUI2               ; Schleife?
        tax
        LDALX SALL
        cmp #3
        bcs *+5
        jmp @nx
        jsr mu_hlen
        cmp #2
        bcs *+5
        jmp @nx
        STAL MUT2
        cmp #32769
        bcc *+5
        lda #32768
        JSLF xf_mu_sqz          ; 2.4.10: gestauchte Schleife -> halbe Tabelle
        jsr mu_size             ; 2^k >= Laenge
        LDAL MUSC
        CMPL MUPSC
        beq *+5
        jmp @nx
        LDAL MUPN
        STAL MUPU
        jsr mu_alloc
        bne @gl
        INCL MUFAIL
        jmp @nx
@gl:    STAL MUT3
        LDAL MUI2
        tax
        LDAL MUT3
        STALX SALT
        LDAL MUSC
        STALX SALTS
        LDAL MUT2               ; SALQ = Laenge * 16384 / 2^k (k = 8 + MUSC)
        cmp #32768
        bcc *+5
        lda #32767
        STAL MUT2
        LDAL MUSC               ; 2.2.8: kurze Schleife mehrfach in die 256er-Tabelle
        bne @nm                 ; (sonst wird ihre Periode zu klein und hohe Toene zu tief)
        LDAL MUT2
        jsr mu_lmul
        STAL MUT2
@nm:
        LDAL MUSC               ; Laenge << (6 - MUSC) bzw. >> (MUSC - 6)
        sec
        sbc #6
        bmi @sl
        tax
        LDAL MUT2
@sr:    dex
        bmi @sq
        lsr
        bra @sr
@sl:    eor #$FFFF
        inc a
        tax
        LDAL MUT2
@sl2:   dex
        bmi @sq
        asl
        bra @sl2
@sq:    JSLF xf_mu_qcap         ; hoechstens 16384 (gestaucht: 32767)
        pha
        LDAL MUI2
        tax
        pla
        STALX SALQ
@nx:    INCL MUI
        jmp @l
@nsc:   LDAL MUPSC
        dec a
        STAL MUPSC
        bmi @end
        jmp @sc
@end:   LDAL MUFAIL
        cmp #1
        rts
; groesstes noch verkleinerbares Sample halbieren. C=1: keins mehr
mu_shrink:
        lda #0
        STAL MUT
        lda #$FFFF
        STAL MUT2
        ldx #0
@l:     LDALX SAHF
        cmp #MU_HFMAX
        bcs @n
        LDALX SALEN
        phx
        pha
        LDALX SAHF
        tay
        pla
@s:     dey
        bmi @c
        lsr
        bra @s
@c:     plx
        CMPL MUT
        bcc @n
        STAL MUT
        txa
        STAL MUT2
@n:     inx
        inx
        cpx #MU_NS*2
        bcc @l
        LDAL MUT2
        bmi @no
        tax
        LDALX SAHF
        inc a
        STALX SAHF
        LDAL MUHALF             ; (Anzeige: groesste Verkleinerung)
        CMPLX SAHF
        bcs @r
        LDALX SAHF
        STAL MUHALF
@r:     clc
        rts
@no:    sec
        rts
; Tabellengroesse A (Code 0..7) -> Bytes (256 << A); 7 -> 32768
mu_tbl: tax
        lda #256
@s:     dex
        bmi @r
        asl
        bra @s
@r:     rts
; Laenge A in Bytes -> umgerechnet (>> SAHF des Samples MUI2)
mu_hlen:
        phx
        pha
        LDAL MUI2
        tax
        LDALX SAHF
        tay
        pla
        plx
@s:     dey
        bmi @r
        lsr
        bra @s
@r:     rts
; Y = MUJ << SAHF (Index in die Sampledaten)
mu_hidx:
        LDAL MUJ
mu_hix: pha
        phx
        LDAL MUI2
        tax
        LDALX SAHF
        tay
        plx
        pla
@s:     dey
        bmi @r
        asl
        bra @s
@r:     tay
        rts
; Sample MUI2 -> PDST
mu_src: LDAL MUI2
        asl
        tax
        LDALX SAOF
        STAL MUQ
        LDALX SAOF+2
        STAL MUQ+2
        jmp mu_at
; Byte A (vorzeichenbehaftet) -> vorzeichenlos, nie 0
mu_cv:  clc
        adc #$80
        and #$00FF
        bne *+5
        lda #1
        rts
; Laenge A -> Groessencode MUSC (0 = 256 ... 7 = 32 KB), Seiten MUPN
mu_size:
        dec a
        xba
        and #$00FF
        ldx #0
        ldy #1
@l:     cpx #7
        bcs @d
        STAL MUT3
        tya
        dec a
        CMPL MUT3
        bcs @d
        tya
        asl
        tay
        inx
        LDAL MUT3
        bra @l
@d:     txa
        STAL MUSC
        tya
        STAL MUPN
        rts
; MUPU Seiten an einer durch MUPN teilbaren Seite belegen -> A = erste Seite
; (Z=1: kein Platz)
mu_alloc:
        lda #0
@s:     STAL MUAS
        clc
        ADCL MUPU
        cmp #257
        bcs @no
        LDAL MUAS
        tax
        LDAL MUPU
        tay
@c:     LDALX MUPG
        and #$00FF
        bne @nf
        inx
        dey
        bne @c
        LDAL MUAS
        tax
        LDAL MUPU
        tay
@b:     lda #1
        sep #$20
        STALX MUPG
        rep #$20
        inx
        dey
        bne @b
        LDAL MUAS
        rts
@nf:    LDAL MUAS
        clc
        ADCL MUPN
        bra @s
@no:    lda #0
        rts


; ---------- 2.1.88: eigene Rechenroutinen (interruptfest) ----------
; A * X -> A (16 Bit)
mu_gmul:                        ; 2.1.98: ohne Langzugriffe (Stapel und Register)
        phy
        pha                     ; 1,s = Faktor (wird verdoppelt)
        ldy #0                  ; Y = Ergebnis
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
; A / X -> A und X, Rest in MUGR
mu_gdiv:
        STAL MUGC
        txa
        STAL MUGA
        lda #0
        STAL MUGR
        ldx #16
@l:     LDAL MUGC
        asl
        STAL MUGC
        LDAL MUGR
        rol
        STAL MUGR
        CMPL MUGA
        bcc @n
        sec
        SBCL MUGA
        STAL MUGR
        LDAL MUGC
        inc a
        STAL MUGC
@n:     dex
        bne @l
        LDAL MUGC
        tax
        rts

; ---------- 2.1.88: Takt aus dem Interrupt (Heartbeat, 60 Hz) ----------
; Aufgabenkopf fuer SetHeartBeat: Verkettung, Zaehler, Kennung, Code.
MUHB:   .dword 0
        .word 1
        .word $A55A
        .byte $5C               ; JML xf_mu_hb
        .faraddr xf_mu_hb
; vom System im 8-Bit-Modus per JSL gerufen
xf_mu_hb:
        php
        rep #$30
        pha
        phx
        phy
        phb
        phd
        lda #1                  ; naechster Aufruf in 1/60 s
        STAL MUHB+4
        INCL MUHBC              ; Lebenszeichen fuer die Rueckfallebene
        LDAL MUHBD              ; Direktseite und Datenbank des Programms
        tcd
        sep #$20
        LDAL MUHBB
        pha
        plb
        rep #$20
        lda PDST                ; vom Vordergrund benutzt
        pha
        lda PDST+2
        pha
        lda PSRC                ; 2.1.92: PSRC auch (mu_ptr setzt ihn; ScanDisk,
        pha                     ; Defragmentieren u. a. arbeiten damit - ein Takt
        lda PSRC+2              ; mitten darin verstellte ihre Puffer)
        pha
        LDAL MULOCK             ; Player arbeitet gerade: spaeter nachholen
        beq @go
        LDAL MUDTC              ; 2.3.0: der Zeitgeber des Klangchips fuehrt den Takt
        bne @x
        LDAL MUPEND
        cmp #30
        bcs @x
        inc a
        STAL MUPEND
        bra @x
@go:    LDAL MUON
        beq @x
        INCL MULOCK
        LDAL MUPEND             ; diesen und liegen gebliebene Takte
        inc a
        STAL MUHBN
        lda #0
        STAL MUPEND
        jsr mu_glsv             ; 2.3.0: Zugriff des Vordergrunds auf den Klangchip nicht verstellen
@g1:    jsr mu_hbu
        LDAL MUHBN
        dec a
        STAL MUHBN
        bne @g1
        jsr mu_glrs
        DECL MULOCK
@x:     pla
        sta PSRC+2
        pla
        sta PSRC
        pla
        sta PDST+2
        pla
        sta PDST
        pld
        plb
        ply
        plx
        pla
        plp
        rtl
; ---------- 2.3.0: Takt aus dem Klangchip ----------
; Oszillator 30 laeuft frei ueber 256 Bytes (Seite 0, mit $80 gefuellt, stumm) und meldet
; jedes Ende per Unterbrechung: bei 32 Oszillatoren 26320 Hz / (256 * 512 / Frequenz),
; Frequenz 249 = 50 Hz (Tempo 125) - wie NinjaTrackerPlus. Damit haengt der Takt nicht
; mehr am Bildwechsel (bei 60 Hz war jeder sechste Takt doppelt so lang).
; Der Heartbeat bleibt als Rueckfall: kommt 12 Bilder lang keine Unterbrechung
; (MUDTC = 0, z. B. ein Emulator ohne diese Unterbrechung), zaehlt er wieder selbst.
; Der Sound-Tool-Einsprung $E1002C wird dabei umgebogen; vor eigenen Klaengen
; (FFStartSound) schaltet xf_mu_dtoff zurueck, xm_tick schaltet danach wieder ein.
MU_TOSC = 30
xf_mu_dt:
        php
        rep #$30
        pha
        phx
        phy
        phb
        phd
        jsr mu_glsv
        sep #$20
@b:     lda $E0C03C
        bmi @b
        LDAL MUGV
        sta $E0C03C
        lda #$E0                ; welcher Oszillator? (zweimal lesen: erst der alte Wert)
        sta $E0C03E
        lda $E0C03D
        lda $E0C03D
        rep #$20
        and #$003E
        cmp #MU_TOSC*2
        beq @mine
        JSLF xf_st_irq          ; 2.3.0: Puffer eines gestreamten Kanals nachfuellen (C=1: nicht unserer)
        bcs @old
        jsr mu_glrs
        pld
        plb
        ply
        plx
        pla
        plp
        clc
        rtl
@old:   jsr mu_glrs
        pld                     ; weiter an den alten Einsprung
        plb
        ply
        plx
        pla
        plp
        jmp MUDTV
@mine:  lda #12
        STAL MUDTC
        STAL MUDTOK             ; die Unterbrechung kommt an (Voraussetzung fuers Streamen)
        LDAL MUHBD
        tcd
        sep #$20
        LDAL MUHBB
        pha
        plb
        rep #$20
        lda PDST
        pha
        lda PDST+2
        pha
        lda PSRC
        pha
        lda PSRC+2
        pha
        LDAL MULOCK
        beq @go
        LDAL MUPENT             ; Player arbeitet gerade: Takt nachholen (mu_unl)
        cmp #30
        bcs @x
        inc a
        STAL MUPENT
        bra @x
@go:    LDAL MUON
        beq @x
        INCL MULOCK
        jsr mu_dtk
        LDAL MUSTN              ; 2.3.0: gestreamte Kanaele nachsehen
        beq @ns
        JSLF xf_st_all
@ns:    DECL MULOCK
@x:     jsr mu_glrs
        pla
        sta PSRC+2
        pla
        sta PSRC
        pla
        sta PDST+2
        pla
        sta PDST
        pld
        plb
        ply
        plx
        pla
        plp
        clc                     ; bedient
        rtl
; Steuerregister und Adresse des Klangchip-Zugangs merken / zurueckschreiben: der Takt
; kommt mitten in fremde Zugriffe (Sound Tool schreibt Klangdaten mit Auto-Inkrement)
mu_glsv:
        sep #$20
@b:     lda $E0C03C
        bmi @b
        and #$60
        STAL MUGS
        lda $E0C03E
        STAL MUGS+1
        lda $E0C03F
        STAL MUGS+2
        rep #$20
        rts
mu_glrs:
        sep #$20
@b:     lda $E0C03C
        bmi @b
        LDAL MUGS
        ORAL MUGV
        sta $E0C03C
        LDAL MUGS+1
        sta $E0C03E
        LDAL MUGS+2
        sta $E0C03F
        rep #$20
        rts
MUGS:   .res 4
; ein Takt vom Zeitgeber
mu_dtk: LDAL MUON
        beq @r
        LDAL MUPAU
        bne @r
        jmp mu_dotick
@r:     rts
; Einheit des Heartbeat: lebt der Zeitgeber, nur herunterzaehlen
mu_hbu: LDAL MUDTC
        bne *+5
        jmp mu_hb60
        dec a
        STAL MUDTC
        rts
; Frequenz des Zeitgebers: Tempo * 510 / 256 = 2 * Tempo - (Tempo + 64) / 128
mu_dtf: LDAL MUDTI
        beq @r
        LDAL MUTMP
        clc
        adc #64
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        STAL MUDTV+4
        LDAL MUTMP
        asl
        sec
        SBCL MUDTV+4
        STAL MUDTV+4
        ldx #MU_TOSC
        jsr mu_wr
        LDAL MUDTV+4
        xba
        and #$00FF
        ldx #$20+MU_TOSC
        jsr mu_wr
@r:     rts
; einschalten (Seiten 0-7 muessen gesichert sein: Seite 0 wird die Tabelle)
mu_dton:
        LDAL MUDTI
        beq *+5
        jmp mu_dtf              ; laeuft schon: nur das Tempo
        LDAL MUP0
        bne *+5
        jmp @r
        tdc                     ; Direktseite/Datenbank fuer den Einsprung (wie mu_hbon)
        STAL MUHBD
        phb
        phb
        pla
        and #$00FF
        STAL MUHBB
        lda #0
        STAL MURA
@f:     lda #$80
        jsr mu_put
        LDAL MURA
        cmp #256
        bcc @f
        php
        sei
        lda $E1002C
        STAL MUDTV
        lda $E1002E
        STAL MUDTV+2
        sep #$20                ; JML xf_mu_dt
        lda #$5C
        sta $E1002C
        phk
        pla
        sta $E1002F
        rep #$20
        lda #.loword(xf_mu_dt)
        sta $E1002D
        plp
        lda #1
        STAL MUDTI
        lda #0
        STAL MUPENT
        jsr mu_dtf
        ldx #$40+MU_TOSC        ; stumm
        lda #0
        jsr mu_wr
        ldx #$80+MU_TOSC        ; Seite 0
        lda #0
        jsr mu_wr
        ldx #$C0+MU_TOSC        ; 256 Bytes, Aufloesung 0
        lda #0
        jsr mu_wr
        ldx #$A0+MU_TOSC        ; frei laufend, mit Unterbrechung
        lda #$08
        jsr mu_wr
@r:     rts
; ausschalten
mu_dtoff:
        LDAL MUDTI
        beq @r
        ldx #$A0+MU_TOSC
        lda #$01
        jsr mu_wr
        php
        sei
        LDAL MUDTV
        sta $E1002C
        LDAL MUDTV+2
        sta $E1002E
        plp
        lda #0
        STAL MUDTI
        STAL MUDTC
@r:     rts
; vor einem eigenen Klang (FFStartSound): das Sound Tool braucht seinen Einsprung
; C=1: jetzt keinen Klang spielen (ein gestreamtes Stueck braucht die Unterbrechung selbst)
xf_mu_dtoff:
        LDAL MUDTI
        beq @r
        LDAL MUON
        beq @f
        LDAL MUSTN
        beq @f
        sec
        rtl
@f:     jsr mu_dtoff
        lda #1
        STAL MUDTW
@r:     clc
        rtl
MUDTV:  .res 6                  ; alter Einsprung (4 Bytes, ein JML), +4 Zwischenwert
MUDTI:  .res 2                  ; 1 = Zeitgeber eingeschaltet
MUDTC:  .res 2                  ; > 0: Zeitgeber lebt (zaehlt je Bild herunter)
MUDTOK: .res 2                  ; 1 = die Unterbrechung des Klangchips ist schon einmal angekommen
MUDTW:  .res 2                  ; 1 = nach dem Klang wieder einschalten
MUPENT: .res 2                  ; liegen gebliebene Takte des Zeitgebers
; 1/60 s: Tempo * 2 aufaddieren, je 300 ein Takt (125 BPM = 50 Hz)
mu_hb60:
        LDAL MUON
        beq @r
        LDAL MUPAU              ; 2.1.89: Pause
        bne @r
        LDAL MUTMP
        asl
        clc
        ADCL MUACC
        STAL MUACC
@t:     LDAL MUACC
        CMPL MUTHR              ; 2.2.9: 300 bei 60 Hz, 250 bei 50 Hz Bildwechsel
        bcc @r
        sec
        SBCL MUTHR
        STAL MUACC
        jsr mu_dotick
        LDAL MUON
        bne @t
@r:     rts
; einschalten (einmal; Vordergrund, nach dem ersten Start)
mu_hbon:
        LDAL MUHBON
        bne @r
        tdc
        STAL MUHBD
        phb                     ; zweimal: pla holt 16 Bit
        phb
        pla
        and #$00FF
        STAL MUHBB
        phk                     ; Bank des Sprungziels (JML) eintragen:
        phk                     ; die Bank X9 steht erst zur Laufzeit fest
        pla
        sep #$20
        STAL MUHB+11
        rep #$20
        lda #1
        STAL MUHB+4
        lda #0
        STAL MUPEND
        STAL MUHB
        STAL MUHB+2
        phk                     ; Bank (zur Laufzeit)
        phk
        pla
        and #$00FF
        pha
        pea .loword(MUHB)
        TOOL $1203              ; SetHeartBeat
        bcs @r
        lda #1
        STAL MUHBON
@r:     rts
; ausschalten (vor dem Beenden / Programmstart)
xf_mu_down:
        INCL MULOCK             ; 2.1.95: Takt waehrend des Stopps sperren
        jsr mu_stop
        DECL MULOCK
        LDAL MUHBON
        beq @r
        phk                     ; Bank (zur Laufzeit)
        phk
        pla
        and #$00FF
        pha
        pea .loword(MUHB)
        TOOL $1303              ; DelHeartBeat
        lda #0
        STAL MUHBON
@r:     rtl
; Sperre fuer Einstiege des Players: danach verpasste Takte nachholen
mu_unl: php
        pha
        phx
        phy
        php                     ; liegen gebliebene Takte auf einmal uebernehmen
        sei                     ; (spaetere holt der naechste Interrupt nach)
        LDAL MUPEND
        STAL MUUN
        lda #0
        STAL MUPEND
        plp
@l:     LDAL MUUN
        beq @d
        dec a
        STAL MUUN
        jsr mu_hb60
        bra @l
@d:     php                     ; 2.3.0: Takte des Zeitgebers
        sei
        LDAL MUPENT
        STAL MUUN
        lda #0
        STAL MUPENT
        plp
@l2:    LDAL MUUN
        beq @d2
        dec a
        STAL MUUN
        jsr mu_dtk
        bra @l2
@d2:    DECL MULOCK
        ply
        plx
        pla
        plp
        rtl

; ---------- Start der Wiedergabe (nach dem Laden) ----------
mu_start:
        ldx #$E1                ; 2.1.92: alle 32 Oszillatoren laufen lassen
        jsr mu_rd               ; (wie NinjaTrackerPlus: $E1 = $3E)
        and #$003E
        cmp #$3E
        bcs @e1
        STAL MUE1               ; alten Wert merken (> 0)
        ldx #$E1
        lda #$3E
        jsr mu_wr
@e1:    lda #300                ; 2.2.9: Takt je Bildwechsel: Tempo * 2, ein Takt je 300 (60 Hz);
        STAL MUTHR              ; bei 50 Hz Bildwechsel ($C02B Bit 4) je 250 - dann ist Tempo 125
        sep #$20                ; genau ein Takt je Bild (vorher lief es dort 17 % zu langsam)
        lda $E0C02B
        rep #$20
        and #$0010
        beq @h60
        lda #250
        STAL MUTHR
@h60:   lda #0
        STAL MUPOS
        STAL MUROW
        STAL MUTK
        STAL MUACC
        STAL MUJP
        STAL MUPDL
        lda #6
        STAL MUSPD
        lda #125
        STAL MUTMP
        ldx #MU_MC*2-2
@cz:    lda #0
        STALX MCHV
        STALX MCHS
        STALX MCHSN
        STALX MCHLP
        STALX MCHVS
        STALX MCHEF
        STALX MCHEP
        STALX MCHP
        STALX MCHPT
        STALX MCHPS
        STALX MCHVB
        STALX MCHVP
        STALX MCHVW
        STALX MCHTB
        STALX MCHTP
        STALX MCHTW
        STALX MCHFT
        STALX MCHO
        STALX MCHLR
        STALX MCHLC
        STALX MCHDN
        STALX MCHD
        STALX MCHTV
        STALX MCHSC             ; 2.1.96: auch der Seitenabstand (sonst Rest vom letzten Stueck)
        lda #$FFFF
        STALX MCHLV             ; 2.1.98: Lautstaerke neu schreiben
        STALX MCHPER
        txa                     ; Seite: L R R L
        lsr
        and #$0003
        beq @L
        cmp #3
        beq @L
        lda #$10
        bra @sd
@L:     lda #0
@sd:    STALX MCHSD
        dex
        dex
        bmi *+5
        jmp @cz
        JSLF xf_mu_einit        ; 2.2.9: Huellkurven
        rts

; ---------- Takt ----------
xf_mu_tick:
        pha
        INCL MULOCK
        pla
        phk                     ; wie JSL in dieselbe Bank
        pea .loword(*+5)         ; RTL kehrt nach jmp xm_.. zurueck
        jmp xm_tick
        jmp mu_unl
xm_tick:
        LDAL MUDTW              ; 2.3.0: Zeitgeber nach einem Klang wieder einschalten
        beq @nw
        LDAL MUON
        beq @nw
        pha
        TOOL $1008              ; FFSoundStatus: spielt noch einer?
        pla
        bne @nw
        lda #0
        STAL MUDTW
        jsr mu_dton
@nw:    LDAL MUHBON             ; 2.1.88: Takt kommt aus dem Interrupt
        beq @poll
        pha
        pha
        TOOL $2503              ; GetTick
        pla
        STAL MUT
        STAL MUNOW              ; 2.1.89: auch hier (Live-Anzeige)
        pla
        LDAL MUHBC              ; kam seit dem letzten Mal ein Interrupt?
        CMPL MUHBS
        beq @hq
        STAL MUHBS
        LDAL MUT
        STAL MUHBT
        STAL MULT
        jmp @r
@hq:    LDAL MUT                ; seit 0,5 s keiner: selbst abfragen
        sec
        SBCL MUHBT
        cmp #30
        bcs @poll
        jmp @r
@poll:  LDAL MUPAU              ; 2.1.89: Pause - Uhr nachziehen, kein Takt
        beq @pl
        pha
        pha
        TOOL $2503
        pla
        STAL MULT
        STAL MUNOW
        pla
        jmp @r
@pl:    pha
        pha
        TOOL $2503
        pla
        STAL MUT
        STAL MUNOW
        pla
        LDAL MUT
        sec
        SBCL MULT
        cmp #10
        bcc *+5
        lda #10
        STAL MUT2
        LDAL MUT
        STAL MULT
@a:     LDAL MUT2
        beq @r
        dec a
        STAL MUT2
        LDAL MUTMP              ; + Tempo * 2 je 1/60 s
        asl
        clc
        ADCL MUACC
        STAL MUACC
@t:     LDAL MUACC
        CMPL MUTHR              ; 2.2.9: 300 bei 60 Hz, 250 bei 50 Hz Bildwechsel
        bcc @a
        sec
        SBCL MUTHR
        STAL MUACC
        jsr mu_dotick
        LDAL MUON
        beq @r
        bra @t
@r:     LDAL MUEND              ; 2.1.85: Stueck zu Ende -> naechstes
        beq @lv
        lda #0
        STAL MUEND
        LDAL MUMODE
        ORAL CPLN               ; 2.4.5: mit Wiedergabeliste auch im Modus Einzeln weiter
        beq @lv
        jsr mu_next
        lda WIN
        cmp #MUKIND
        bne @lv
        CALL redraw_win
        rtl
@lv:    LDAL MUON
        beq @x
        jsr mu_live
        jsr mm_live             ; 2.1.89: Mini-Player
@x:     rtl

; Testeinstieg: ein Takt
xf_mu_step:
        jsr mu_dotick
        rtl
mu_dotick:
        ldx #MU_MC*2-2          ; Pegelanzeige faellt ab
@dc:    LDALX MCHD
        beq @dn
        dec a
        STALX MCHD
@dn:    dex
        dex
        bpl @dc
        LDAL MUTK
        bne @fx
        jsr mu_row
        bra @lp
@fx:    jsr mu_fx
@lp:    jsr mu_out
        INCL MUTK
        LDAL MUTK
        CMPL MUSPD
        bcc @r
        LDAL MUPDL              ; Musterverzoegerung (EEx): Zeile halten
        beq @nr
        dec a
        STAL MUPDL
        lda #1
        STAL MUTK
        rts
@nr:    lda #0
        STAL MUTK
@r:     rts

; Kanal-Index: MUCH (0..), MUC2 = MUCH*2, X = MUC2
mu_cx:  LDAL MUC2
        tax
        rts

; Zeile MUROW des Musters an MUPOS lesen und Effekte (Takt 0)
mu_row: LDAL MUPOS
        clc
        ADCL MUOO
        jsr mu_b
        jsr mu_patofs
        LDAL MUROW
        tax
        LDAL MUPB
        jsr mu_gmul
        clc
        ADCL MUQ
        STAL MUQ
        lda #0
        ADCL MUQ+2
        STAL MUQ+2
        LDAL MUVLP+2             ; 2.1.97: Lautstaerkeebene (S3M/XM)
        ORAL MUVLP
        beq @nv
        JSLF xf_mu_vrow         ; 2.1.98: in Bank X10
@nv:    lda #0
        STAL MUJP
        STAL MUCH
@ch:    LDAL MUCH
        CMPL MUNCH
        bcc *+5
        jmp @adv
        asl
        STAL MUC2
        jsr mu_at               ; PDST = Zeile
        LDAL MUCH
        asl
        asl
        tay
        lda [PDST],y
        STAL MUB0
        iny
        iny
        lda [PDST],y
        STAL MUB2
        LDAL MUB2               ; Effekt, Wert
        and #$000F
        STAL MUEF
        LDAL MUB2
        xba
        and #$00FF
        STAL MUEP
        jsr mu_cx
        LDAL MUEF
        STALX MCHEF
        LDAL MUEP
        STALX MCHEP
        LDAL MUB0               ; Sample
        and #$00F0
        STAL MUT
        LDAL MUB2
        and #$00F0
        lsr
        lsr
        lsr
        lsr
        ORAL MUT
        beq @ns
        dec a
        CMPL MUNSX
        bcs @ns
        asl
        tay
        jsr mu_cx
        tya
        STALX MCHS
        tyx
        LDALX SAVOL
        pha
        LDALX SAFT
        pha
        jsr mu_cx
        pla
        STALX MCHFT
        pla
        STALX MCHV
@ns:    LDAL MUVLP+2             ; 2.1.97: Lautstaerkespalte
        ORAL MUVLP
        beq @ns2
        JSLF xf_mu_vcol
@ns2:   LDAL MUEF               ; 9xx merken (vor der Note)
        cmp #9
        bne @nn
        LDAL MUEP
        beq @nn
        pha
        jsr mu_cx
        pla
        STALX MCHO
@nn:    LDAL MUEF               ; E5x: Feinstimmung vor der Note
        cmp #$0E
        bne @per
        LDAL MUEP
        and #$00F0
        cmp #$50
        bne @per
        LDAL MUEP
        and #$000F
        pha
        jsr mu_cx
        pla
        STALX MCHFT
@per:   LDAL MUB0               ; Periode
        and #$000F
        xba
        STAL MUT
        LDAL MUB0
        xba
        and #$00FF
        ORAL MUT
        bne *+5
        jmp @ef
        jsr mu_ftp              ; A = Periode mit Feinstimmung
        STAL MUT
        LDAL MUEF
        cmp #3                  ; Tonhoehe gleiten: nur Ziel
        beq @tg
        cmp #5
        beq @tg
        cmp #$0E                ; EDx (x>0): spaeter anschlagen
        bne @tr
        LDAL MUEP
        and #$00F0
        cmp #$D0
        bne @tr
        LDAL MUEP
        and #$000F
        beq @tr
        jsr mu_cx
        LDAL MUT
        STALX MCHDN
        jmp @ef
@tg:    jsr mu_cx
        LDAL MUT
        STALX MCHPT
        jmp @ef
@tr:    jsr mu_cx
        LDAL MUT
        STALX MCHP
        LDALX MCHVW             ; Vibrato/Tremolo neu beginnen
        and #$0004
        bne @tw
        lda #0
        STALX MCHVB
@tw:    LDALX MCHTW
        and #$0004
        bne @t9
        lda #0
        STALX MCHTB
@t9:    LDAL MUEF               ; 9xx: Lage in Seiten
        cmp #9
        beq @o9
        lda #0
        bra @tn
@o9:    LDALX MCHO
@tn:    jsr mu_note
@ef:    jsr mu_fx0
        INCL MUCH
        jmp @ch
@adv:   LDAL MUJP               ; Sprung / Musterende / Schleife
        beq @n
        bit #$2000              ; E6x Schleife: Zeile im selben Muster
        beq @j
        and #$003F
        STAL MUROW
        rts
@j:     bit #$8000              ; Bxx (und vielleicht Dxx)
        beq @br
        pha
        and #$007F
        CMPL MUPOS              ; Sprung zurueck = Stueck zu Ende
        beq @bk
        bcs @fw
@bk:    pha
        lda #1
        STAL MUEND
        pla
@fw:    STAL MUPOS
        pla
        bit #$4000
        beq @r0
        LDAL MUJR
        bra @rw
@r0:    lda #0
@rw:    STAL MUROW
        bra @chk
@br:    LDAL MUJR               ; Dxx
        STAL MUROW
        INCL MUPOS
        bra @chk
@n:     INCL MUROW
        LDAL MUROW
        cmp #64
        bcc @r
        lda #0
        STAL MUROW
        INCL MUPOS
@chk:   LDAL MUROW
        cmp #64
        bcc @ck2
        lda #0
        STAL MUROW
@ck2:   LDAL MUPOS
        CMPL MULEN
        bcc @r
        lda #1
        STAL MUEND
        lda #0
        STAL MUPOS
@r:     rts

; Periode A mit der Feinstimmung des Kanals (MCHFT) -> A
mu_ftp: pha
        jsr mu_cx
        LDALX MCHFT
        and #$000F
        bne @m
        pla
        rts
@m:     asl
        tax
        LDALX mu_ftm
        tax
        pla
        jmp mu_mulq             ; A * X / 16384
; A * X >> 14 (A <= 4095, X <= 32767) -> A
mu_mulq:
        STAL MUMA
        txa
        STAL MUMB
        lda #0
        STAL MUMR
        STAL MUMR+2
        ldx #16
@l:     LDAL MUMR               ; MUMR = MUMR*2 (32 Bit)
        asl
        STAL MUMR
        LDAL MUMR+2
        rol
        STAL MUMR+2
        LDAL MUMB
        asl
        STAL MUMB
        bcc @n
        LDAL MUMR
        clc
        ADCL MUMA
        STAL MUMR
        lda #0
        ADCL MUMR+2
        STAL MUMR+2
@n:     dex
        bne @l
        LDAL MUMR+2             ; >> 14 = (hoch << 2) | (niedrig >> 14)
        asl
        asl
        STAL MUMA
        LDAL MUMR
        xba
        and #$00FF
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        ORAL MUMA
        rts
; Feinstimmung 0..7 hoeher, 8..15 = -8..-1 tiefer: 2^(-f/96) * 16384
mu_ftm: .word 16384, 16266, 16149, 16033, 15917, 15803, 15689, 15576
        .word 17358, 17233, 17109, 16985, 16863, 16742, 16621, 16502
; Halbtoene 0..15 hoeher: 2^(-n/12) * 16384 (Arpeggio)
mu_arm: .word 16384, 15464, 14596, 13777, 13004, 12274, 11585, 10935
        .word 10321, 9742, 9195, 8679, 8192, 7732, 7298, 6889
; Vibrato/Tremolo-Sinus (ProTracker)
mu_sin: .byte 0, 24, 49, 74, 97, 120, 141, 161, 180, 197, 212, 224, 235, 244, 250, 253
        .byte 255, 253, 250, 244, 235, 224, 212, 197, 180, 161, 141, 120, 97, 74, 49, 24

; Effekte in Takt 0 (Kanal MUCH, MUEF/MUEP)
mu_fx0: LDAL MUEF
        asl
        tax
        jmp (mu_f0t,x)
mu_f0t: .addr mu_rts, mu_rts, mu_rts, mu_f03, mu_f04, mu_f0a, mu_f0a, mu_f07
        .addr mu_f08, mu_rts, mu_f0a, mu_f0b, mu_f0c, mu_f0d, mu_f0e, mu_f0f
mu_rts: rts
mu_f03: LDAL MUEP
        beq @r
        pha
        jsr mu_cx
        pla
        STALX MCHPS
@r:     rts
mu_f04: jsr mu_cx               ; Tempo/Tiefe einzeln uebernehmen
        LDAL MUEP
        and #$00F0
        beq @d
        STAL MUT
        LDALX MCHVP
        and #$000F
        ORAL MUT
        STALX MCHVP
@d:     LDAL MUEP
        and #$000F
        beq @r
        STAL MUT
        LDALX MCHVP
        and #$00F0
        ORAL MUT
        STALX MCHVP
@r:     rts
mu_f07: jsr mu_cx
        LDAL MUEP
        and #$00F0
        beq @d
        STAL MUT
        LDALX MCHTP
        and #$000F
        ORAL MUT
        STALX MCHTP
@d:     LDAL MUEP
        and #$000F
        beq @r
        STAL MUT
        LDALX MCHTP
        and #$00F0
        ORAL MUT
        STALX MCHTP
@r:     rts
mu_f08: LDAL MUEP               ; links / rechts
        cmp #$80
mu_pan: jsr mu_cx
        lda #0
        bcc *+5
        lda #$10
        STALX MCHSD
        lda #$FFFF              ; Frequenz neu schreiben (Seite im Steuerregister)
        STALX MCHPER
        rts
mu_f0a: jsr mu_cx
        LDAL MUEP
        STALX MCHVS
        rts
mu_f0b: LDAL MUEP
        and #$007F
        ora #$8000
        STAL MUJP
        rts
mu_f0c: LDAL MUEP
        cmp #65
        bcc *+5
        lda #64
        pha
        jsr mu_cx
        pla
        STALX MCHV
        rts
mu_f0d: LDAL MUEP               ; BCD-Zeile
        lsr
        lsr
        lsr
        lsr
        ldx #10
        jsr mu_gmul
        STAL MUT
        LDAL MUEP
        and #$000F
        clc
        ADCL MUT
        STAL MUJR
        LDAL MUJP
        bit #$8000
        beq @b
        ora #$4000              ; mit Bxx: Sprung und Zeile
        STAL MUJP
        rts
@b:     lda #$4000
        STAL MUJP
        rts
mu_f0f: LDAL MUEP
        beq @r
        cmp #32
        bcs @t
        STAL MUSPD
        rts
@t:     STAL MUTMP
        jmp mu_dtf              ; 2.3.0
@r:     rts
mu_f0e: LDAL MUEP
        lsr
        lsr
        lsr
        and #$001E
        tax
        jmp (mu_eet,x)
mu_eet: .addr mu_rts, mu_e1, mu_e2, mu_rts, mu_e4, mu_rts, mu_e6, mu_e7
        .addr mu_e8, mu_rts, mu_ea, mu_eb, mu_ec, mu_rts, mu_ee, mu_rts
mu_e1:  jsr mu_cx               ; fein hoeher
        LDAL MUEP
        and #$000F
        STAL MUT
        LDALX MCHP
        sec
        SBCL MUT
        jmp mu_pclmp
mu_e2:  jsr mu_cx
        LDAL MUEP
        and #$000F
        clc
        ADCLX MCHP
        jmp mu_pclmp
mu_e4:  jsr mu_cx
        LDAL MUEP
        and #$000F
        STALX MCHVW
        rts
mu_e7:  jsr mu_cx
        LDAL MUEP
        and #$000F
        STALX MCHTW
        rts
mu_e8:  LDAL MUEP
        and #$000F
        cmp #8
        jmp mu_pan
mu_e6:  LDAL MUEP
        and #$000F
        bne @lp
        jsr mu_cx               ; Anfang merken
        LDAL MUROW
        STALX MCHLR
        rts
@lp:    STAL MUT
        jsr mu_cx
        LDALX MCHLC
        bne @dec
        LDAL MUT                ; erstes Mal
        STALX MCHLC
        bra @go
@dec:   dec a
        STALX MCHLC
        beq @r
@go:    LDALX MCHLR
        ora #$2000
        STAL MUJP
@r:     rts
mu_ea:  jsr mu_cx
        LDAL MUEP
        and #$000F
        clc
        ADCLX MCHV
        cmp #65
        bcc *+5
        lda #64
        STALX MCHV
        rts
mu_eb:  jsr mu_cx
        LDAL MUEP
        and #$000F
        STAL MUT
        LDALX MCHV
        sec
        SBCL MUT
        bpl *+5
        lda #0
        STALX MCHV
        rts
mu_ec:  LDAL MUEP               ; EC0: sofort stumm
        and #$000F
        bne @r
        jsr mu_cx
        lda #0
        STALX MCHV
@r:     rts
mu_ee:  LDAL MUPDL
        bne @r
        LDAL MUEP
        and #$000F
        STAL MUPDL
@r:     rts
; Periode A begrenzen (113..856 wie ProTracker, Feinstimmung etwas weiter)
mu_pclmp:
        cmp #108
        bcs *+5
        lda #108
        pha                     ; 2.2.8: Obergrenze 907, bei umgesetzten XM 4095
        LDAL MUWIDE
        beq @n
        pla
        cmp #4096
        bcc @s
        lda #4095
        bra @s
@n:     pla
        cmp #908
        bcc @s
        lda #907
@s:     STALX MCHP
        rts

; Effekte in den Takten 1.. (alle Kanaele)
mu_fx:  lda #0
        STAL MUCH
@l:     LDAL MUCH
        CMPL MUNCH
        bcs @r
        asl
        STAL MUC2
        tax
        LDALX MCHEP
        STAL MUEP
        LDALX MCHEF
        asl
        tax
        jsr (mu_fxt,x)
        INCL MUCH
        bra @l
@r:     rts
mu_fxt: .addr mu_x0, mu_x1, mu_x2, mu_x3, mu_x4, mu_x5, mu_x6, mu_x7
        .addr mu_rts, mu_rts, mu_xa, mu_rts, mu_rts, mu_rts, mu_xe, mu_rts
mu_x0:  LDAL MUEP               ; Arpeggio: Grundton, +x, +y
        beq @r
        LDAL MUTK
        ldx #3
        jsr mu_gdiv
        LDAL MUGR
        beq @r
        cmp #1
        bne @y
        LDAL MUEP
        lsr
        lsr
        lsr
        lsr
        bra @m
@y:     LDAL MUEP
        and #$000F
@m:     asl
        tax
        LDALX mu_arm
        STAL MUT
        jsr mu_cx
        LDALX MCHP
        pha
        LDAL MUT
        tax
        pla
        jsr mu_mulq
        jmp mu_seff
@r:     rts
mu_x1:  LDAL MUEP
        sec
        jsr mu_lind
        STAL MUT2
        jsr mu_cx
        LDALX MCHP
        sec
        SBCL MUT2
        bcs *+5
        lda #0
        jmp mu_pclmp
mu_x2:  LDAL MUEP
        clc
        jsr mu_lind
        STAL MUT2
        jsr mu_cx
        LDAL MUT2
        clc
        ADCLX MCHP
        jmp mu_pclmp
; 2.2.9: Schritt A beim Gleiten (C=1: Ton hoeher); XM mit linearen Frequenzen
; rechnet ihn je Takt aus der laufenden Periode
mu_lind:
        pha
        LDAL MULIN
        bne @l
        pla
        rts
@l:     pla
        JSLF xf_mu_lin
        rts
mu_x5:  jsr mu_x3
        jmp mu_xa
mu_x3:  jsr mu_cx               ; zum Ziel gleiten
        LDALX MCHPT
        beq @r
        STAL MUT
        LDALX MCHP
        CMPL MUT
        beq @r
        php
        LDALX MCHPS
        plp
        php
        jsr mu_lind
        STAL MUT2
        jsr mu_cx
        LDALX MCHP
        plp
        bcc @up
        sec                     ; Periode groesser: verkleinern
        SBCL MUT2
        bcc @hit
        CMPL MUT
        bcc @hit
        bra @s
@up:    clc
        ADCL MUT2
        CMPL MUT
        bcs @hit
        bra @s
@hit:   LDAL MUT
@s:     STALX MCHP
@r:     rts
mu_x6:  jsr mu_x4
        jmp mu_xa
mu_x4:  jsr mu_cx               ; Vibrato
        LDALX MCHVB
        STAL MUT
        LDALX MCHVW
        jsr mu_wave             ; A = Wert 0..255, MUT3 = Vorzeichen
        STAL MUT2
        jsr mu_cx
        LDALX MCHVP
        and #$000F
        tax
        LDAL MUT2
        jsr mu_gmul
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr                     ; * Tiefe / 128
        STAL MUT2
        jsr mu_cx
        LDAL MUT3
        beq *+5
        lda #1
        EORL MUVX               ; 2.2.9: XM andersherum
        beq @p
        LDALX MCHP
        sec
        SBCL MUT2
        bra @s
@p:     LDALX MCHP
        clc
        ADCL MUT2
@s:     jsr mu_seff
        jsr mu_cx
        LDALX MCHVP             ; weiter
        lsr
        lsr
        lsr
        lsr
        and #$000F
        clc
        ADCLX MCHVB
        and #$003F
        STALX MCHVB
        rts
mu_x7:  jsr mu_cx               ; Tremolo
        LDALX MCHTB
        STAL MUT
        LDALX MCHTW
        jsr mu_wave
        STAL MUT2
        jsr mu_cx
        LDALX MCHTP
        and #$000F
        tax
        LDAL MUT2
        jsr mu_gmul
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr                     ; * Tiefe / 64
        STAL MUT2
        jsr mu_cx
        LDAL MUT3
        beq @p
        LDALX MCHV
        sec
        SBCL MUT2
        bpl @s
        lda #0
        bra @s
@p:     LDALX MCHV
        clc
        ADCL MUT2
        cmp #65
        bcc @s
        lda #64
@s:     ora #$8000              ; Tremolo-Lautstaerke nur fuer diesen Takt
        STALX MCHTV
        LDALX MCHTP
        lsr
        lsr
        lsr
        lsr
        and #$000F
        clc
        ADCLX MCHTB
        and #$003F
        STALX MCHTB
        rts
; Welle A (0 Sinus, 1 Saege, 2 Rechteck) an Lage MUT -> A, MUT3 = 1 negativ
mu_wave:
        and #$0003
        STAL MUT2
        lda #0
        STAL MUT3
        LDAL MUT
        cmp #32
        bcc @p
        lda #1
        STAL MUT3
@p:     LDAL MUT2
        cmp #1
        beq @saw
        cmp #2
        beq @sq
        cmp #3
        beq @sq
        LDAL MUT
        and #$001F
        tax
        LDALX mu_sin
        and #$00FF
        rts
@saw:   LDAL MUT
        and #$001F
        asl
        asl
        asl
        STAL MUT2
        LDAL MUT3               ; ProTracker: fallend
        beq @s1
        lda #255
        sec
        SBCL MUT2
        rts
@s1:    LDAL MUT2
        rts
@sq:    lda #255
        rts
mu_xa:  jsr mu_cx               ; Lautstaerke gleiten
        LDALX MCHVS
        cmp #$10
        bcc @dn
        lsr
        lsr
        lsr
        lsr
        clc
        ADCLX MCHV
        cmp #65
        bcc @s
        lda #64
        bra @s
@dn:    and #$000F
        STAL MUT
        LDALX MCHV
        sec
        SBCL MUT
        bpl @s
        lda #0
@s:     STALX MCHV
        rts
mu_xe:  LDAL MUEP
        and #$00F0
        cmp #$90                ; E9x nochmal anschlagen
        beq @e9
        cmp #$C0                ; ECx abschneiden
        beq @ec
        cmp #$D0                ; EDx verzoegert anschlagen
        beq @ed
        rts
@e9:    LDAL MUEP
        and #$000F
        beq @r
        tax
        LDAL MUTK
        jsr mu_gdiv
        LDAL MUGR
        bne @r
        lda #0
        jmp mu_note
@ec:    LDAL MUEP
        and #$000F
        CMPL MUTK
        bne @r
        jsr mu_cx
        lda #0
        STALX MCHV
        rts
@ed:    LDAL MUEP
        and #$000F
        CMPL MUTK
        bne @r
        jsr mu_cx
        LDALX MCHDN
        beq @r
        STALX MCHP
        lda #0
        STALX MCHDN
        jmp mu_note
@r:     rts
; Periode A nur fuer diesen Takt (Vibrato/Arpeggio)
mu_seff:
        pha
        jsr mu_cx
        pla
        ora #$8000
        STALX MCHPE
        rts

; Periode und Lautstaerke aller Kanaele an den Klangchip
mu_out: lda #0
        STAL MUCH
@l:     LDAL MUCH
        CMPL MUNCH
        bcc *+3
        rts
        asl
        STAL MUC2
        tax
        LDALX MCHPE             ; Takt-Periode (Vibrato/Arpeggio) oder Grundperiode
        bmi @e
        LDALX MCHP
        bra @p
@e:     and #$7FFF
        pha
        lda #0
        STALX MCHPE
        pla
@p:     cmp #57
        bcs *+5
        lda #57
        CMPLX MCHPER            ; nur bei Aenderung (Teilung ist teuer)
        beq @v
        STALX MCHPER
        jsr mu_freq
@v:     jsr mu_cx
        LDALX MCHTV
        bpl @nv
        and #$007F
        pha
        lda #0
        STALX MCHTV
        pla
        sec
        bra @sv
@nv:    LDALX MCHV
        clc
@sv:    tay                     ; 2.2.9: XM-Huellkurve (C=1: Tremolo-Wert)
        LDAL MUENP
        ORAL MUENP+2
        beq @se
        tya
        JSLF xf_mu_env
        tay
@se:    tya
        jsr mu_setv
        INCL MUCH
        bra @l

; Oszillatoren des Kanals MUCH: A = Anschlag (O0 + 2*Kanal), B = A+1 (Schleife)
mu_osc: LDAL MUCH
        asl
        clc
        ADCL MUO0
        rts
mu_oscb:
        jsr mu_osc
        inc a
        rts
; Sample-Index*2 des Kanals -> X
mu_csx: jsr mu_cx
        LDALX MCHS
        tax
        rts
; 2.1.92: gerade klingendes Sample des Kanals -> X (Instrument ohne Note
; wechselt erst beim naechsten Anschlag, Tonhoehe bleibt beim alten)
mu_csn: jsr mu_cx
        LDALX MCHSN
        tax
        rts
; Note auf Kanal MUCH (MCHS, MCHP) ab Seite A (9xx) anschlagen
mu_note:
        STAL MUOFF
        jsr mu_cx               ; 2.2.9: noch keine Tonhoehe auf dem Kanal (E9x vor der ersten Note)
        LDALX MCHP
        bne *+3
        rts
        jsr mu_oscb             ; beide anhalten
        ora #$A0
        tax
        lda #$01
        jsr mu_wr
        jsr mu_osc
        ora #$A0
        tax
        lda #$01
        jsr mu_wr
        JSLF xf_st_note         ; 2.3.0: gestreamtes Sample (Puffer gefuellt) -> gleich zur Frequenz
        bcs *+5
        jmp @nl
        jsr mu_csx
        LDALX SAA
        bne @ok
        rts                     ; Sample nicht da: stumm
@ok:    STAL MUT
        LDALX SAHF              ; 2.2.9: fuer mu_szr
        STAL MUSZH
        LDALX SAAS
        STAL MUSC
        lda #0
        STAL MUJ                ; 1 = mit Schleife (Swap-Modus)
        LDAL MUOFF              ; 9xx: Seiten (umgerechnet) weiter, Tabelle
        beq @no                 ; so klein, dass sie dort ausgerichtet ist
        phx
        pha
        txa
        STAL MUI2               ; (mu_hlen braucht das Sample)
        pla
        plx
        jsr mu_hlen
        beq @no
        STAL MUT2
        LDALX SAAU              ; 2.1.92: belegte Seiten des Anschlags
        xba
        and #$00FF
        bne *+5
        lda #$80
        CMPL MUT2               ; hinter dem Ende: stumm
        beq @off
        bcc @off
        LDAL MUT2
        clc
        ADCL MUT
        STAL MUT
@al:    LDAL MUSC               ; Ausrichtung: Seite durch 1 << MUSC teilbar?
        beq @no
        tax
        lda #1
@s2:    dex
        bmi @s3
        asl
        bra @s2
@s3:    dec a
        ANDL MUT
        beq @no
        LDAL MUSC
        dec a
        STAL MUSC
        bra @al
@off:   rts
@no:    jsr mu_csx
        txa
        pha
        jsr mu_cx
        pla
        STALX MCHSN
        LDALX MCHV              ; Pegelanzeige
        STALX MCHD
        LDAL MUSC
        STALX MCHSC
        jsr mu_osc              ; A: Tabelle, Groesse/Aufloesung
        ora #$80
        tax
        LDAL MUT
        jsr mu_wr
        jsr mu_osc
        ora #$C0
        tax
        LDAL MUSC
        jsr mu_szr
        jsr mu_wr
        jsr mu_csx              ; B: Schleife (angehalten, Freilauf) oder Rest (einmal)
        LDALX SALT
        JSLF xf_mu_tl0
        beq @nl
        STAL MUT
        LDALX SALTS
        jsr mu_szr
        pha
        jsr mu_oscb
        ora #$C0
        tax
        pla
        jsr mu_wr
        jsr mu_oscb
        ora #$80
        tax
        LDAL MUT
        jsr mu_wr
        jsr mu_oscb
        ora #$A0
        tax
        jsr mu_side
        ORAL TLM                ; angehalten, Freilauf (1) / einmal (3)
        jsr mu_wr
        lda #1
        STAL MUJ
@nl:    jsr mu_cx
        LDALX MCHP
        STALX MCHPER
        jsr mu_freq
        jsr mu_cx               ; 2.3.0: gestreamt -> beide mit Unterbrechung starten
        LDALX MCHST
        beq @nst
        JSLF xf_st_go
        rts
@nst:   jsr mu_osc              ; A starten: Swap (Partner danach) oder einmal
        ora #$A0
        tax
        jsr mu_side
        pha
        LDAL MUJ
        beq @1s
        pla
        ora #$06
        jmp mu_wr
@1s:    pla
        ora #$02
        jmp mu_wr
; Kanalbits fuer links/rechts
mu_side:
        phx                     ; X (Register) bleibt
        jsr mu_cx
        LDALX MCHSD
        plx
        rts
; Groessencode A -> Register $C0: Groesse << 3 | Aufloesung,
; Aufloesung = min(4 + Groesse, 7) (Schrittweite = Frequenz / 2^(9+Aufl.-Gr.))
mu_szr: pha
        clc
        adc #4
        clc                     ; 2.2.9: halbierte Samples: Aufloesung entsprechend feiner (bis 7),
        ADCL MUSZH              ; dann bleibt die Frequenz so genau wie beim ganzen Sample
        cmp #8
        bcc *+5
        lda #7
        STAL MUT3
        pla
        asl
        asl
        asl
        ORAL MUT3
        rts
; Frequenz aus Periode A fuer Oszillator A (und B, falls Schleife)
mu_freq:
        STAL MUPER
        jsr mu_csn
        LDALX SAHF
        STAL MUFH
        LDALX SAOC              ; 2.2.8
        STAL MUFO
        jsr mu_cx
        LDALX MCHSC
        jsr mu_fdiv             ; MUQT = Frequenz
        jsr mu_osc
        jsr mu_fwr
        jsr mu_csn              ; Schleifen-Oszillator: Periode * SALQ / 16384
        LDALX SALT
        beq @st
        LDALX SALTS
        pha
        LDALX SALQ
        tax
        LDAL MUPER
        jsr mu_mulq             ; Produkt in MUMR: Periode * 16 (4 Nachkommabits)
        LDAL MUMR               ; runden (+512)
        clc
        adc #512
        STAL MUMR
        lda #0
        ADCL MUMR+2
        STAL MUMR+2
        LDAL MUMR+2             ; = Produkt >> 10
        asl
        asl
        asl
        asl
        asl
        asl
        STAL MUMA
        LDAL MUMR
        xba
        lsr
        lsr
        and #$003F
        ORAL MUMA
        cmp #320
        bcs *+5
        lda #320
        STAL MUPER
        lda #4
        STAL MUF4
        LDAL MUPER              ; 2.2.8: ab $8000 (weite Perioden) ein Nachkommabit
        bpl @p15                ; weniger - der Teiler der Division fasst nur 15 Bits
        lsr
        STAL MUPER
        lda #3
        STAL MUF4
@p15:   pla
        jsr mu_fdiv
        lda #0
        STAL MUF4
        jsr mu_oscb
        jmp mu_fwr
@st:    jsr mu_cx               ; 2.3.0: gestreamt - B laeuft mit derselben Frequenz
        LDALX MCHST
        beq @r
        jsr mu_oscb
        jmp mu_fwr
@r:     rts
; MUQT nach Oszillator A schreiben
mu_fwr: pha
        tax
        LDAL MUQT
        and #$00FF
        jsr mu_wr
        pla
        ora #$20
        tax
        LDAL MUQT
        xba
        and #$00FF
        jmp mu_wr
; MUQT = (1103960 >> (max(0, Groesse A - 3) + MUFH)) / MUPER
; (1103960 = 68997,5 * 16: Amiga-Takt / Abtastrate des Klangchips * 2^13)
; (MUF4 = 4: MUPER hat 4 Nachkommabits, dann Dividend * 16)
mu_fdiv:
        pha                     ; 2.2.9: was mu_szr an Aufloesung zugibt, nicht nochmal schieben:
        clc                     ; MUFPS = MUFH - (min(Gr + 4 + MUFH, 7) - min(Gr + 4, 7))
        adc #4
        cmp #8
        bcc *+5
        lda #7
        STAL MUFPS
        lda 1,s
        clc
        adc #4
        clc
        ADCL MUFH
        cmp #8
        bcc *+5
        lda #7
        sec
        SBCL MUFPS
        STAL MUFPS
        LDAL MUFH
        sec
        SBCL MUFPS
        STAL MUFPS
        pla
        sec
        sbc #3
        bpl *+5
        lda #0
        clc
        ADCL MUFPS
        clc
        adc #4
        sec
        SBCL MUF4
        sec                     ; 2.2.8: MUFO Oktaven hoeher = weniger schieben; was
        SBCL MUFO               ; nicht mehr geht, danach am Ergebnis (mal 2, hoechstens $FFFF)
        bpl @ps0
        eor #$FFFF
        inc a
        STAL MUFPS
        lda #0
        bra @ps1
@ps0:   pha
        lda #0
        STAL MUFPS
        pla
@ps1:   jsr mu_fdv0
        LDAL MUFPS
        beq @psr
        tax
@psl:   LDAL MUQT
        asl
        bcc *+5
        lda #$FFFF
        STAL MUQT
        dex
        bne @psl
@psr:   rts
mu_fdv0:
        tax
        JSLF xf_mu_fdc          ; 2.1.98: schon gerechnet? (Tabelle in X10)
        bcc *+3
        rts
        lda #$8580              ; 1103960 * 16 = $10D8580
        STAL MUDV
        lda #$010D
        STAL MUDV+2
@s:     dex
        bmi @dv
        LDAL MUDV+2
        lsr
        STAL MUDV+2
        LDAL MUDV
        ror
        STAL MUDV
        bra @s
@dv:    LDAL MUPER              ; runden: + Periode/2
        lsr
        clc
        ADCL MUDV
        STAL MUDV
        lda #0
        ADCL MUDV+2
        STAL MUDV+2
        lda PSRC                ; 2.1.98: 32/16 schriftlich in der Direktseite
        pha                     ; (PSRC/PDST geliehen und zurueckgelegt)
        lda PSRC+2
        pha
        lda PDST
        pha
        lda PDST+2
        pha
        LDAL MUDV
        sta PSRC
        LDAL MUDV+2
        sta PSRC+2
        LDAL MUPER
        sta PDST+2
        stz PDST                ; Rest
        ldy #0                  ; Quotient
        ldx #32
@l:     asl PSRC
        rol PSRC+2
        rol PDST
        tya
        asl
        tay
        lda PDST
        cmp PDST+2
        bcc @n
        sbc PDST+2
        sta PDST
        iny
@n:     dex
        bne @l
        tya
        STAL MUQT
        lda PDST
        STAL MURS
        JSLF xf_mu_fds          ; 2.1.98: in die Tabelle
        pla
        sta PDST+2
        pla
        sta PDST
        pla
        sta PSRC+2
        pla
        sta PSRC
        rts
; Lautstaerke A (0..64) des Kanals MUCH: * MUVOL / 2, an beide Oszillatoren
mu_setv:
        and #$00FF              ; 2.1.98: nur bei Aenderung (Wert + Gesamtlautstaerke)
        STAL MUT3
        LDAL MUVOL
        xba
        ORAL MUT3
        pha
        LDAL MUCH
        asl
        tax
        pla
        CMPLX MCHLV
        bne *+3
        rts
        STALX MCHLV
        LDAL MUVOL
        tax
        LDAL MUT3
        jsr mu_gmul             ; 2.1.88: * 3 / 8 statt / 2 (hoechstens 192, Reserve)
        STAL MUT3
        asl
        clc
        ADCL MUT3
        lsr
        lsr
        lsr
        pha                     ; 2.2.9: mit Huellkurven kommen Viertelstufen
        LDAL MUENP
        ORAL MUENP+2
        beq @q
        pla
        lsr
        lsr
        pha
@q:     pla
        cmp #256
        bcc *+5
        lda #255
        STAL MUT3
        jsr mu_osc
        ora #$40
        tax
        LDAL MUT3
        jsr mu_wr
        jsr mu_oscb
        ora #$40
        tax
        LDAL MUT3
        jmp mu_wr
; (aelterer Name) Lautstaerke aus MCHV
mu_setvol:
        jsr mu_cx
        LDALX MCHV
        jmp mu_setv

; anhalten (beide Oszillatoren je Kanal) und freigeben
mu_stop:
        jsr mu_dtoff            ; 2.3.0: Zeitgeber aus, Einsprung zurueck
        lda #0
        STAL MUDTW
        lda #0                  ; 2.1.89: Pause aufheben
        STAL MUPAU
        LDAL MUON
        beq mu_free
        lda #0
        STAL MUON
        STAL MUCH
@l:     LDAL MUCH
        CMPL MUNCH
        bcs mu_free
        jsr mu_osc
        ora #$A0
        tax
        lda #$01
        jsr mu_wr
        jsr mu_oscb
        ora #$A0
        tax
        lda #$01
        jsr mu_wr
        INCL MUCH
        bra @l
mu_free:
        jsr mu_dtoff            ; 2.3.0 (der Zeitgeber laeuft schon ab dem Laden)
        LDAL MUE1               ; 2.1.92: Oszillatorzahl zurueck
        beq @fe
        ldx #$E1
        jsr mu_wr
        lda #0
        STAL MUE1
@fe:    jsr mu_s0rs             ; 2.1.94: Seiten 0-7 zurueck
        LDAL MUH
        ORAL MUH+2
        beq @r
        LDAL MUH+2
        pha
        LDAL MUH
        pha
        TOOL $1002
        lda #0
        STAL MUH
        STAL MUH+2
@r:     rts

; ---------- 2.1.94: DOC-Seiten 0-7 (2 KB) sichern / zurueckschreiben ----------
mu_s0sv:
        LDAL MUP0
        bne @r                  ; schon gesichert
        pha
        pha
        pea 0
        pea 2048
        lda USERID
        pha
        pea $C018               ; fest, gesperrt, keine Bankgrenze
        pea 0
        pea 0
        TOOL $0902
        pla
        STAL MUS0H
        pla
        STAL MUS0H+2
        bcs @r
        lda PDST
        pha
        lda PDST+2
        pha
        jsr mu_svp
        ldy #0
@l:     tya
        STAL MURA
        jsr mu_get
        sep #$20
        sta [PDST],y
        rep #$20
        iny
        cpy #2048
        bcc @l
        pla
        sta PDST+2
        pla
        sta PDST
        lda #1
        STAL MUP0
@r:     rts
mu_s0rs:
        LDAL MUP0
        beq @r
        lda PDST
        pha
        lda PDST+2
        pha
        jsr mu_svp
        ldy #0
@l:     tya
        STAL MURA
        lda [PDST],y
        and #$00FF
        jsr mu_put
        iny
        cpy #2048
        bcc @l
        pla
        sta PDST+2
        pla
        sta PDST
        LDAL MUS0H+2
        pha
        LDAL MUS0H
        pha
        TOOL $1002
        lda #0
        STAL MUP0
@r:     rts
mu_svp: LDAL MUS0H               ; Griff -> Zeiger PDST
        sta PDST
        LDAL MUS0H+2
        sta PDST+2
        ldy #2
        lda [PDST],y
        tax
        lda [PDST]
        sta PDST
        stx PDST+2
        rts
; ein Byte aus dem Klang-RAM (MURA) -> A (gesperrt)
mu_get: php
        sei
        sep #$20
@b:     lda $E0C03C
        bmi @b
        LDAL MUGV               ; 2.2.9: Lautstaerke nicht aus dem Register zuruecklesen
        ora #$40
        sta $E0C03C
        LDAL MURA
        sta $E0C03E
        LDAL MURA+1
        sta $E0C03F
        lda $E0C03D             ; erster Lesezugriff liefert alten Wert
        lda $E0C03D
        rep #$20
        and #$00FF
        plp
        rts
MUP0:   .res 2                  ; 1 = Seiten 0-7 gesichert (frei fuer Samples)
MUS0H:   .res 4

; Variablen des Kerns
MUNCH:  .res 2
MUNSX:  .res 2
MUOL:   .res 2
MUOO:   .res 2
MUOP0:  .res 2
MUPB:   .res 2
MUO0:   .res 2
MUHALF: .res 2
MUFAIL: .res 2
MUPDL:  .res 2
MUJR:   .res 2
MUJ2:   .res 2
MUOFF:  .res 2
MUPER:  .res 2
MUMA:   .res 2
MUMB:   .res 2
MUMR:   .res 4
SAFT:   .res MU_NS*2
SAOC:   .res MU_NS*2            ; 2.2.8: Oktaven hoeher (0..3)
MUTHR:  .word 300                ; 2.2.9: Schwelle des Taktzaehlers (300 / 250)
MUGV:   .res 2                  ; 2.2.9: Systemlautstaerke 0..15 fuer $C03C
MUSZH:  .res 2                  ; 2.2.9: Halbierungen des Samples (fuer mu_szr)
MUWIDE: .res 2                  ; 2.2.8: <> 0: Perioden bis 4095
MUFO:   .res 2
MUFPS:  .res 2
MULM:   .res 4
SAHF:   .res MU_NS*2
MUGA:   .res 2
MUGC:   .res 2
MUGR:   .res 2
MUHBON: .res 2
MUHBD:  .res 2
MUHBB:  .res 2
MULOCK: .res 2
MUPEND: .res 2
MUHBN:  .res 2
MUUN:   .res 2
MUHBC:  .res 2
MUHBS:  .res 2
MUHBT:  .res 2
MUPAU:  .res 2
SALQ:   .res MU_NS*2
MUT0:   .res 2
MUPSC:  .res 2
MUE1:   .res 2
MUPU:   .res 2
SAAU:   .res MU_NS*2
MUFH:   .res 2
MUF4:   .res 2
MCHEF:  .res MU_MC*2
MCHEP:  .res MU_MC*2
MCHPT:  .res MU_MC*2
MCHPS:  .res MU_MC*2
MCHPE:  .res MU_MC*2
MCHPER: .res MU_MC*2
MCHVB:  .res MU_MC*2
MCHVP:  .res MU_MC*2
MCHVW:  .res MU_MC*2
MCHTB:  .res MU_MC*2
MCHTP:  .res MU_MC*2
MCHTW:  .res MU_MC*2
MCHTV:  .res MU_MC*2
MCHFT:  .res MU_MC*2
MCHO:   .res MU_MC*2
MCHSD:  .res MU_MC*2
MCHSN:  .res MU_MC*2
MCHSC:  .res MU_MC*2
MCHLR:  .res MU_MC*2
MCHLC:  .res MU_MC*2
MCHDN:  .res MU_MC*2
