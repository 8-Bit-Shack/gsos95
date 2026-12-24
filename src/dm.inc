; ================================================================
; GS/OS95: Geraete-Manager (Fensterart 51, Bank X7)
; Listet Steckplaetze (mit "interner Anschluss" aus $C02D), den
; Beschleuniger (acc.inc) und alle GS/OS-Geraete (DInfo) mit Art,
; Steckplatz/Einheit; bei SCSI-Geraeten die INQUIRY-Kennung (cd.inc).
; Geraete ohne GS/OS-Treiber sind von hier aus nicht erreichbar.
; Bedienung: Pfeile/Bild blaettern, R neu einlesen, Esc schliessen.
; ================================================================
DMKIND  = 51
DM_W    = 308
DM_H    = 178
DM_RW   = 10                    ; Zeilenhoehe
DM_VIS  = 15                    ; sichtbare Zeilen
DM_MAX  = 48                    ; Zeilen hoechstens
DM_LL   = 56                    ; Bytes je Zeile (Laenge + 55 Zeichen)

xf_dm_open:
        jsr dm_scan
        lda #0
        STAL DMTOP
        lda #DMKIND
        ldx #DM_W
        ldy #DM_H
        JSLF xf_x6open
        CALL redraw_win
        rtl

; ---------- Liste aufbauen ----------
dm_scan:
        lda #0
        STAL DMN
        ; Steckplaetze
        jsr t7_clr
        lda #dm_hsl
        ldx #dm_hsl_en
        jsr t7_sl
        jsr dm_put
        JSLF xf_acc_det         ; Beschleuniger (fuer den DMA-Hinweis)
        lda #1
        STAL DMI
@sl:    jsr t7_clr
        lda #' '
        jsr t7_ch
        jsr t7_ch
        LDAL DMI
        clc
        adc #'0'
        jsr t7_ch
        lda #':'
        jsr t7_ch
        lda #' '
        jsr t7_ch
        jsr dm_slot             ; Text der Karte anhaengen, A = 1 bei SCSI-Karte
        pha
        jsr dm_put
        pla
        beq @ns
        LDAL ACCT               ; SCSI-Karte + Beschleuniger ohne DMA: Hinweis
        beq @ns
        LDAL ACCDMA
        bne @ns
        jsr t7_clr
        lda #dm_tdma
        ldx #dm_tdma_en
        jsr t7_sl
        jsr dm_put
@ns:    LDAL DMI
        inc a
        STAL DMI
        cmp #8
        bcc @sl
        ; Beschleuniger
        jsr t7_clr
        lda #dm_hac
        ldx #dm_hac_en
        jsr t7_sl
        LDAL ACCT
        bne @an
        lda #dm_tacn
        ldx #dm_tacn_en
        jsr t7_sl
        bra @na
@an:    asl
        tax
        LDALX dm_actab
        jsr t7_s
        LDAL ACCDMA
        bne @ad
        lda #dm_tnod
        ldx #dm_tnod_en
        bra @ac
@ad:    lda #dm_tdmk
        ldx #dm_tdmk_en
@ac:    jsr t7_sl
@na:    jsr dm_put
        jsr dm_asq              ; AppleSqueezer: SD-Karte, Abbilder, RAM-Laufwerk
        jsr dm_rdsec            ; RAM-Laufwerk sichern (rdsave.inc)
        ; GS/OS-Geraete
        jsr t7_clr
        jsr dm_put
        jsr t7_clr
        lda #dm_hdv
        ldx #dm_hdv_en
        jsr t7_sl
        jsr dm_put
        lda #0                  ; 2.1.80: leere Firmware-Laufwerke zusammenfassen
        STAL DMEMP
        JSLF xf_asr_isas        ; AppleSqueezer mit SD (Slot-5-Laufwerke)?
        lda #0
        bcc @nas
        JSLF xf_asr_issd
        lda #0
        rol
@nas:   STAL DMAS
        lda #1
        STAL DMI
@dv:    LDAL DMI
        STAL DMPB+2
        lda #8
        STAL DMPB
        lda #DMNB
        STAL DMPB+4
        phk
        phk
        pla
        and #$00FF
        STAL DMPB+6
        lda #36
        STAL DMNB
        lda #DMPB
        jsr dm_gsos2C
        bcc @ok
        jmp @end
@ok:    jsr t7_clr
        lda #' '
        jsr t7_ch
        LDAL DMI
        ldx #0
        jsr t7_numx
        lda #' '
        jsr t7_ch
        LDAL DMNB+2             ; Geraetename (ohne fuehrenden Punkt)
        STAL DMT
        ldx #0
@nm:    txa
        CMPL DMT
        bcs @ne
        LDALX DMNB+4
        and #$00FF
        cmp #'.'
        bne @nc
        cpx #0
        beq @nn
@nc:    jsr t7_ch
@nn:    inx
        cpx #24
        bcc @nm
@ne:    lda #dm_tsep
        jsr t7_s
        LDAL DMPB+20            ; Art
        jsr dm_type
        lda #dm_tsl             ; ", Platz 7"
        ldx #dm_tsl_en
        jsr t7_sl
        LDAL DMPB+14            ; Steckplatz (Bit 3 = ueber die Firmware, z. B. 14 = 6)
        and #$0007
        ldx #0
        jsr t7_numx
        LDAL DMPB+8             ; Blockgeraet mit Groesse: "- 32 MB"
        and #$0080
        beq @nsz
        LDAL DMPB+10
        ORAL DMPB+12
        beq @nsz
        lda #dm_tsep
        jsr t7_s
        jsr dm_mb
@nsz:   lda #0
        STAL DMVOK
        jsr dm_vol              ; Name des Datentraegers dazu
        LDAL DMPB+20            ; Firmware-Laufwerk ohne Datentraeger: nur zaehlen
        cmp #$0002
        bne @pt
        LDAL DMVOK
        bne @sd5
        INCL DMEMP
        jmp @nx
@sd5:   LDAL DMAS               ; Slot 5 mit AppleSqueezer: deren SD-Karte
        beq @pt
        LDAL DMPB+14
        and #$0007
        cmp #5
        bne @pt
        lda #dm_tass
        ldx #dm_tass_en
        jsr t7_sl
@pt:    jsr dm_put
        LDAL DMPB+20            ; SCSI: Kennung des Geraets
        cmp #$0005
        beq @iq
        cmp #$0007
        beq @iq
        cmp #$0004
        bne @nx
@iq:    LDAL DMI
        JSLF xf_cd_inq
        bcs @nx
        LDAL CDIQ
        and #$00FF
        beq @nx
        jsr t7_clr
        lda #dm_tind
        jsr t7_s
        LDAL CDIQ
        and #$00FF
        STAL DMT
        ldx #0
@ic:    txa
        CMPL DMT
        bcs @ie
        LDALX CDIQ+1
        jsr t7_ch
        inx
        bra @ic
@ie:    jsr dm_put
@nx:    LDAL DMI
        inc a
        STAL DMI
        cmp #64
        bcs @end
        jmp @dv
@end:   LDAL DMEMP
        beq @r
        jsr t7_clr
        lda #' '
        jsr t7_ch
        lda #'+'
        jsr t7_ch
        lda #' '
        jsr t7_ch
        LDAL DMEMP
        ldx #0
        jsr t7_numx
        lda #dm_temp
        ldx #dm_temp_en
        jsr t7_sl
        jsr dm_put
@r:     rts
DMEMP:  .res 2
DMAS:   .res 2
DMVOK:  .res 2

; Datentraegername des Geraets (Volume) als " /NAME" an T7
dm_vol: LDAL DMPB+20            ; 5,25-Zoll nicht abfragen (Laufwerk liefe an)
        bne *+3
        rts
        LDAL DMPB+8             ; nur Blockgeraete
        and #$0080
        bne *+3
        rts
        lda #2
        STAL RDVPB
        lda #DMNB+2
        STAL RDVPB+2
        lda #RDVB
        STAL RDVPB+6
        phk
        phk
        pla
        and #$00FF
        STAL RDVPB+4
        STAL RDVPB+8
        lda #40
        STAL RDVB
        lda #$2008
        ldx #RDVPB
        jsr rd_gsos
        bcs @r
        lda #1
        STAL DMVOK
        lda #' '
        jsr t7_ch
        lda #'/'
        jsr t7_ch
        LDAL RDVB+2
        STAL DMT
        ldx #0
@l:     txa
        CMPL DMT
        bcs @r
        LDALX RDVB+4
        and #$00FF
        cmp #':'
        beq @n
        cmp #'/'
        beq @n
        phx
        jsr t7_ch
        plx
@n:     inx
        cpx #24
        bcc @l
@r:     rts

; Groesse aus DMPB+10 (Bloecke, 32 Bit) als "16 MB" bzw. "800 KB" an T7
dm_mb:  LDAL DMPB+12            ; Bloecke / 2048 = MB
        xba
        and #$FF00
        STAL DMT
        LDAL DMPB+10
        xba
        and #$00FF
        ORAL DMT
        lsr
        lsr
        lsr                     ; (Bloecke >> 8) >> 3 = Bloecke / 2048
        beq @kb
        ldx #0
        jsr t7_num
        lda #dm_tmb
        jmp t7_s
@kb:    LDAL DMPB+10
        lsr
        ldx #0
        jsr t7_num
        lda #dm_tkb
        jmp t7_s
dm_tmb: .byte 3," MB"
dm_tkb: .byte 3," KB"

; AppleSqueezer GS/Turbo: SD-Karte ($E4:0012), Abbilder (Tabelle $F0:2000),
; Hinweis zum RAM-Laufwerk (Fenster $E3, eigener Treiber der Karte)
dm_asq: LDAL ACCT
        cmp #2
        bcs *+3
        rts
        cmp #4
        bcc *+3
        rts
        cmp #3                  ; GS erst ab Kern 14
        beq @sd
        LDAL ACCV
        cmp #14
        bcs @sd
        jmp @ram
@sd:    jsr t7_clr
        lda #dm_tsd
        ldx #dm_tsd_en
        jsr t7_sl
        sep #$20
        lda $E40012
        rep #$20
        and #$00FF
        cmp #1
        bne @nsd
        lda #dm_tsdj
        ldx #dm_tsdj_en
        bra @sp
@nsd:   lda #dm_tsdn
        ldx #dm_tsdn_en
@sp:    jsr t7_sl
        jsr dm_put
        lda $F02000             ; Tabelle "ASFM", Version 1
        cmp #$5341              ; "AS"
        beq *+5
        jmp @ram
        lda $F02002
        cmp #$4D46              ; "FM"
        beq *+5
        jmp @ram
        lda $F02004
        and #$00FF
        cmp #1
        beq *+5
        jmp @ram
        lda $F02007
        and #$00FF
        cmp #9
        bcc *+5
        jmp @ram
        STAL DMT2L              ; Anzahl
        lda #0
        STAL DMI2
@im:    LDAL DMI2
        CMPL DMT2L
        bcc *+5
        jmp @ime
        ldx #800
        CALL gmul
        STAL DMT                ; Versatz des Eintrags ab $F0:2020
        jsr t7_clr
        lda #dm_timg
        ldx #dm_timg_en
        jsr t7_sl
        ldy #0                  ; 8.3-Name: "NAME    EXT"
@n1:    tya
        clc
        ADCL DMT
        tax
        lda $F02028,x
        and #$00FF
        cmp #' '
        beq @n2
        jsr t7_ch
@n2:    iny
        cpy #8
        bcc @n1
        lda #'.'
        jsr t7_ch
@n3:    tya
        clc
        ADCL DMT
        tax
        lda $F02028,x
        and #$00FF
        cmp #' '
        beq @n4
        jsr t7_ch
@n4:    iny
        cpy #11
        bcc @n3
        lda #dm_tsep
        jsr t7_s
        LDAL DMT                ; Groesse (Bloecke) wie bei DInfo
        tax
        lda $F02024,x
        STAL DMPB+10
        lda $F02026,x
        STAL DMPB+12
        jsr dm_mb
        LDAL DMI2               ; Zustand (DMT hat dm_mb benutzt)
        ldx #800
        CALL gmul
        tax
        lda $F02020,x
        and #$00FF
        beq @ok
        pha
        lda #dm_tsep
        jsr t7_s
        pla
        cmp #4
        bcc *+5
        lda #4
        dec a
        asl
        tax
        lda LANG                ; (2.1.80: war LDAL, las die falsche Bank)
        beq @de
        LDALX dm_tstat_en
        bra @st
@de:    LDALX dm_tstat
@st:    jsr t7_s
@ok:    jsr dm_put
        INCL DMI2
        jmp @im
@ime:   LDAL DMT2L              ; Abbilder da, aber kein ASSDDriver?
        beq @ram
        jsr dm_hassd
        bcs @ram
        jsr t7_clr
        lda #dm_tsdd
        ldx #dm_tsdd_en
        jsr t7_sl
        jsr dm_put
@ram:   jsr t7_clr              ; RAM-Laufwerk der Karte
        lda #dm_tram
        ldx #dm_tram_en
        jsr t7_sl
        jsr dm_put
        rts
dm_tstat:    .addr dm_tst1, dm_tst2, dm_tst3, dm_tst3
dm_tstat_en: .addr dm_tst1_en, dm_tst2_en, dm_tst3_en, dm_tst3_en
DMI2:   .res 2
DMI3:   .res 2
DMT3:   .res 2
DMT4:   .res 2

; Abschnitt "RAM-Laufwerk sichern", wenn es ein RAM-Laufwerk gibt
dm_rdsec:
        jsr t7_clr              ; Schnellstart (qs.inc)
        lda #dm_tqs
        ldx #dm_tqs_en
        jsr t7_sl
        JSLF xf_qs_st
        asl
        tax
        LDALX dm_qst
        pha
        LDALX dm_qste
        tax
        pla
        jsr t7_sl
        jsr dm_put
        JSLF xf_asr_st          ; AppleSqueezer: Groesse des RAM-Laufwerks
        cmp #0
        beq @ng
        jsr t7_clr
        JSLF xf_asr_big
        cmp #0
        bne @g2
        lda #dm_tsz32
        ldx #dm_tsz32_en
        bra @g3
@g2:    lda #dm_tsz224
        ldx #dm_tsz224_en
@g3:    jsr t7_sl
        jsr dm_put
@ng:    LDAL LOGBAD             ; letzter Lauf ohne ENDE (log.inc)
        beq @nl
        jsr t7_clr
        lda #dm_tlog
        ldx #dm_tlog_en
        jsr t7_sl
        jsr dm_put
@nl:    jsr dm_hasram
        bcs dm_rdyes
        JSLF xf_asr_st          ; kein RAM-Laufwerk: Zustand des AS-Treibers
        asl
        tax
        LDALX dm_asrt
        pha
        LDALX dm_asrte
        tax
        jsr t7_clr
        pla
        jsr t7_sl
        jmp dm_put
dm_qst:   .word dm_tqs0, dm_tqs1, dm_tqs2, dm_tqs3
dm_qste:  .word dm_tqs0_en, dm_tqs1_en, dm_tqs2_en, dm_tqs3_en
dm_asrt:  .word dm_tas0, dm_tas1, dm_tas2, dm_tas3
dm_asrte: .word dm_tas0_en, dm_tas1_en, dm_tas2_en, dm_tas3_en
dm_rdyes:
        jsr t7_clr
        lda #dm_trs1
        ldx #dm_trs1_en
        jsr t7_sl
        JSLF xf_rd_on
        cmp #0
        beq @off
        lda #dm_tron
        ldx #dm_tron_en
        bra @s
@off:   lda #dm_troff
        ldx #dm_troff_en
@s:     jsr t7_sl
        jsr dm_put
        jsr t7_clr
        lda #dm_trs2
        ldx #dm_trs2_en
        jsr t7_sl
        jsr dm_put
        LDAL RDRES
        beq @r
        jsr t7_clr
        LDAL RDRES
        cmp #1
        bne @e
        lda #dm_trok
        ldx #dm_trok_en
        bra @t
@e:     cmp #3
        bne @e2
        lda #dm_trnsp
        ldx #dm_trnsp_en
        bra @t
@e2:    lda #dm_trerr
        ldx #dm_trerr_en
@t:     jsr t7_sl
        jsr dm_put
@r:     lda #0                  ; Ziel, Messung, Dauer (bk.inc, Bank X8)
        STAL DMI3
@b:     LDAL DMI3
        JSLF xf_bk_line
        bcs @bn
        jsr dm_t8
        jsr dm_put
@bn:    INCL DMI3
        LDAL DMI3
        cmp #3
        bcc @b
        rts
; Text A/X (Laengenbyte + Zeichen, Bank X) nach T7
dm_t8:  sta LP2
        stx LP2+2
        jsr t7_clr
        lda [LP2]
        and #$00FF
        STAL DMT3
        ldy #1
@c:     tya
        dec a
        CMPL DMT3
        bcs @e
        lda [LP2],y
        jsr t7_ch
        iny
        bra @c
@e:     rts

; Warnung im Beenden-Dialog: gibt es ein RAM-Laufwerk (Kennung $000E)?
; C=1 ja
; C=1 wenn GS/OS ein Geraet .ASSDDEVICEx kennt (ASSDDriver geladen)
dm_hassd:
        lda #1
        STAL DMI3
@l:     LDAL DMI3
        STAL DMPB+2
        lda #8
        STAL DMPB
        lda #DMNB
        STAL DMPB+4
        phk
        phk
        pla
        and #$00FF
        STAL DMPB+6
        lda #36
        STAL DMNB
        lda #DMPB
        jsr dm_gsos2C
        bcs @no
        LDAL DMNB+4
        and #$00FF
        cmp #'.'
        bne @c
        lda #1
        bra @s
@c:     lda #0
@s:     STAL DMT3               ; Anfang des Namens (ohne Punkt)
        ldy #0
@k:     tya
        clc
        ADCL DMT3
        tax
        LDALX DMNB+4
        STAL DMT4
        tyx
        LDALX dm_sdnm
        CMPL DMT4
        bne @nx
        iny
        iny
        cpy #10
        bcc @k
        sec
        rts
@nx:    INCL DMI3
        LDAL DMI3
        cmp #64
        bcc @l
@no:    clc
        rts
dm_sdnm: .byte "ASSDDEVICE"

dm_hasram:
        lda #1
        STAL DMI2
@l:     LDAL DMI2
        STAL DMPB+2
        lda #8
        STAL DMPB
        lda #DMNB
        STAL DMPB+4
        phk
        phk
        pla
        and #$00FF
        STAL DMPB+6
        lda #36
        STAL DMNB
        lda #DMPB
        jsr dm_gsos2C
        bcs @no
        LDAL DMPB+20
        cmp #$000E
        beq @y
        INCL DMI2
        LDAL DMI2
        cmp #64
        bcc @l
@no:    clc
        rts
@y:     sec
        rts
; im Beenden-Dialog zeichnen (aus mainx.inc)
dm_qwarn:
        jsr dm_hasram
        bcc @r
        jsr t7_clr
        lda #dm_tqram
        ldx #dm_tqram_en
        jsr t7_sl
        lda #WX+14
        sta SX
        lda #WY+112
        sta SY
        lda #DKGRAY
        CALL setcolor
        jsr t7_draw
@r:     rts

; DInfo mit Parameterblock A (diese Bank)
dm_gsos2C:
        pha
        phk
        phk
        pla
        and #$00FF
        tax
        pla
        phx
        pha
        pea $202C
        CALL bz_io              ; 2.2.7: Zugriff zaehlen (Sanduhr)
        jsl $E100B0
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        rts

; Zahl A an T7 (1-2 Stellen genuegen hier, sonst t7_num)
t7_numx:
        jmp t7_num

; Art der Karte in Steckplatz DMI an T7, A = 1 bei SCSI-Karte
dm_slot:
        LDAL DMI                ; interner Anschluss gewaehlt? ($C02D Bit n = Karte)
        tax
        lda #1
@b:     asl
        dex
        bne @b
        pha                     ; Bit n fuer Steckplatz n
        lda $E0C02D
        and 1,s
        plx
        ora #0
        bne @card
        LDAL DMI
        cmp #3                  ; Steckplatz 3 hat keinen internen Anschluss-Schalter
        beq @card
        lda #dm_tint
        ldx #dm_tint_en
        jsr t7_sl
        lda #0
        rts
@card:  lda NCARD               ; Uthernet II?
        cmp #1
        bne @rom
        lda NSLOTX
        lsr
        lsr
        lsr
        lsr
        CMPL DMI
        bne @rom
        lda #dm_tuth
        jsr t7_s
        lda #0
        rts
@rom:   LDAL DMI
        xba
        and #$FF00
        tax
        lda $E0C001,x
        and #$00FF
        cmp #$20
        bne @pas
        lda $E0C003,x
        and #$00FF
        bne @pas
        lda $E0C005,x
        and #$00FF
        cmp #$03
        bne @pas
        lda $E0C007,x
        and #$00FF
        bne @blk
        lda $E0C0FB,x
        and #$0002
        beq @sp
        lda #dm_tscsi
        ldx #dm_tscsi_en
        jsr t7_sl
        lda #1
        rts
@sp:    jsr dm_cogs             ; (eine CoGS-Karte hat SmartPort-Firmware)
        bcc @cg
        lda #dm_tsp
        ldx #dm_tsp_en
        jsr t7_sl
        lda #0
        rts
@cg:    lda #dm_tcogs
        ldx #dm_tcogs_en
        jsr t7_sl
        lda #0
        rts
@blk:   lda #dm_tblk
        ldx #dm_tblk_en
        jsr t7_sl
        lda #0
        rts
@pas:   lda $E0C005,x
        and #$00FF
        cmp #$38
        bne @no
        lda $E0C007,x
        and #$00FF
        cmp #$18
        bne @no
        lda #dm_tpas
        ldx #dm_tpas_en
        jsr t7_sl
        lda #0
        rts
@no:    jsr dm_cogs
        bcc @cg
        lda #dm_tnone
        ldx #dm_tnone_en
        jsr t7_sl
        lda #0
        rts
; CoGS-Karte in Steckplatz DMI? C=0 ja. Nur dort gefragt, wo sonst "SmartPort-Karte"
; oder "leer" stuende: Laufwerks-, SCSI- und serielle Karten werden nicht angefasst
dm_cogs:
        LDAL DMI
        JSLF xf_cg_at
        rts

; Geraeteart A (GS/OS-Kennung) an T7
dm_type:
        ldx #0
@l:     pha
        LDALX dm_tyid
        cmp #$FFFF
        beq @unk
        cmp 1,s
        beq @f
        pla
        inx
        inx
        inx
        inx
        inx
        inx
        bra @l
@f:     pla
        LDAL LANG
        beq @de
        LDALX dm_tyid+4
        jmp t7_s
@de:    LDALX dm_tyid+2
        jmp t7_s
@unk:   pla
        pha
        lda #dm_ttyp
        ldx #dm_ttyp_en
        jsr t7_sl
        pla
        jmp t7_hex4

; Wort A als 4 Hexziffern an T7
t7_hex4:
        ldy #4
@l:     pha
        xba
        lsr
        lsr
        lsr
        lsr
        and #$000F
        cmp #10
        bcc *+5
        adc #6
        adc #'0'
        jsr t7_ch
        pla
        asl
        asl
        asl
        asl
        dey
        bne @l
        rts

; T7 als naechste Zeile merken
dm_put: LDAL DMN
        cmp #DM_MAX
        bcs @r
        ldx #DM_LL
        CALL gmul
        tay                     ; Y = Versatz
        LDAL T7
        and #$00FF
        cmp #DM_LL-1
        bcc *+5
        lda #DM_LL-1
        STAL DMT
        tyx
        sep #$20
        STALX DMLN
        rep #$20
        ldx #0
@c:     txa
        CMPL DMT
        bcs @e
        phx
        LDALX T7+1
        pha
        tya
        clc
        adc 3,s
        tax
        pla
        sep #$20
        STALX DMLN+1
        rep #$20
        plx
        inx
        bra @c
@e:     LDAL DMN
        inc a
        STAL DMN
@r:     rts

; ---------- Fenster ----------
xf_dmw_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #DM_W-4
        sta RW
        lda #DM_H-16
        sta RH
        lda #WHITE
        jsr x7_fill
        lda #0
        STAL DMI
@l:     LDAL DMI
        cmp #DM_VIS
        bcs @sb
        clc
        ADCL DMTOP
        CMPL DMN
        bcs @sb
        ldx #DM_LL
        CALL gmul
        STAL DMT
        jsr t7_clr
        LDAL DMT
        tax
        LDALX DMLN
        and #$00FF
        STAL DMT2L
        ldy #0
@c:     tya
        CMPL DMT2L
        bcs @d
        phy
        tya
        clc
        ADCL DMT
        tax
        LDALX DMLN+1
        jsr t7_ch
        ply
        iny
        bra @c
@d:     lda #WX+6
        sta SX
        LDAL DMI
        ldx #DM_RW
        CALL gmul
        clc
        adc #WY+17
        sta SY
        lda #BLACK
        CALL setcolor
        jsr t7_draw
        LDAL DMI
        inc a
        STAL DMI
        bra @l
@sb:    jsr t7_clr              ; Fusszeile
        lda #dm_tfoot
        ldx #dm_tfoot_en
        jsr t7_sl
        lda #WX+6
        sta SX
        lda #WY+DM_H-12
        sta SY
        lda #DKGRAY
        CALL setcolor
        jsr t7_draw
        rtl

xf_dmw_click:
        rtl

xf_dmw_key:
        lda EVREC+2
        and #$007F
        cmp #$1B
        bne @1
        CALL close_win
        CALL redraw_all
        rtl
@1:     cmp #'a'                ; A: automatisch sichern an/aus
        beq @ra
        cmp #'A'
        bne @1s
@ra:    JSLF xf_rd_toggle
        bra @r
@1s:    cmp #'s'                ; S: jetzt sichern
        beq @rs
        cmp #'S'
        bne @1r
@rs:    JSLF xf_rd_savenow
        CALL redraw_all
        bra @r
@1r:    cmp #'q'                ; Q: Schnellstart an/aus
        beq @rq
        cmp #'Q'
        bne @1r2
@rq:    JSLF xf_qs_toggle
        CALL redraw_all
        bra @r
@1r2:   cmp #'m'                ; M: Tempo messen
        beq @rm
        cmp #'M'
        bne @1g
@rm:    JSLF xf_bk_meas
        bra @r
@1g:    cmp #'g'                ; G: 32 <-> 224 MB
        beq @rg
        cmp #'G'
        bne @1r3
@rg:    JSLF xf_asr_size
        bra @r
@1r3:   cmp #'r'
        beq @r
        cmp #'R'
        bne @2
@r:     jsr dm_scan
        lda #0
        STAL DMTOP
        bra @d
@2:     cmp #$0A                ; Pfeil runter
        bne @3
        lda #1
        bra @mv
@3:     cmp #$0B                ; Pfeil hoch
        bne @4
        lda #$FFFF
        bra @mv
@4:     cmp #' '                ; Leertaste: Seite weiter
        bne @x
        lda #DM_VIS-1
@mv:    clc
        ADCL DMTOP
        bpl *+5
        lda #0
        pha
        LDAL DMN
        sec
        sbc #DM_VIS
        bpl *+5
        lda #0
        cmp 1,s
        bcs @ok
        sta 1,s
@ok:    pla
        STAL DMTOP
@d:     CALL redraw_win
@x:     rtl

dm_actab: .addr 0, ac_n1x, ac_n2x, ac_n3x, ac_n4x
ac_n1x: .byte 13,"AppleSqueezer"
ac_n2x: .byte 16,"AppleSqueezer GS"
ac_n3x: .byte 22,"AppleSqueezer GS Turbo"
ac_n4x: .byte 5,"ZipGS"
dm_tsep: .byte 3," - "
dm_tind: .byte 5,"     "
; GS/OS-Geraetekennungen (GS/OS Reference): Kennung, Text de, Text en
dm_tyid:
        .word $0000, dm_y00, dm_y00e
        .word $0001, dm_y02, dm_y02e
        .word $0002, dm_y02, dm_y02e
        .word $000A, dm_y0a, dm_y0a
        .word $0003, dm_y03, dm_y03e
        .word $0004, dm_y04, dm_y04
        .word $0005, dm_y05, dm_y05e
        .word $0007, dm_y07, dm_y07
        .word $000E, dm_y0e, dm_y0e
        .word $000F, dm_y0f, dm_y0f
        .word $0010, dm_y10, dm_y10e
        .word $0013, dm_y13, dm_y13e
        .word $0014, dm_y14, dm_y14e
        .word $FFFF
dm_y00:  .byte 16,"5,25-Zoll-Laufw."
dm_y00e: .byte 15,"5.25-inch drive"
dm_y02:  .byte 19,"Laufwerk (Firmware)"
dm_y02e: .byte 16,"drive (firmware)"
dm_y0a:  .byte 7,"Konsole"
dm_y03:  .byte 15,"3,5-Zoll-Laufw."
dm_y03e: .byte 14,"3.5-inch drive"
dm_y04:  .byte 4,"SCSI"
dm_y05:  .byte 15,"SCSI-Festplatte"
dm_y05e: .byte 14,"SCSI hard disk"
dm_y07:  .byte 11,"SCSI CD-ROM"
dm_y0e:  .byte 8,"RAM-Disk"
dm_y0f:  .byte 8,"ROM-Disk"
dm_y10:  .byte 11,"Dateiserver"
dm_y10e: .byte 11,"File server"
dm_y13:  .byte 10,"Festplatte"
dm_y13e: .byte 9,"Hard disk"
dm_y14:  .byte 8,"Diskette"
dm_y14e: .byte 11,"Floppy disk"

DMN:    .res 2
DMI:    .res 2
DMT:    .res 2
DMT2L:  .res 2
DMTOP:  .res 2
DMPB:   .res 24
DMNB:   .res 40
DMLN:   .res DM_MAX*DM_LL
