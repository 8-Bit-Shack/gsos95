; ================================================================
; GS/OS95: Beschleunigerkarten erkennen (Bank X5)
; AppleSqueezer: Kennung $E2:000A = $01 (Leerlauf), Kernversion $E2:000C
;   (1-9 AppleSqueezer, 10-24 AppleSqueezer GS, ab 25 GS Turbo), Flags
;   $E2:000E (ab Kern 25, Bit 2 = Steckbruecke J2: Grundeinstellung).
;   Die Einstellungen stehen im Flash ab $0F0000 und werden ueber SPI
;   gelesen (Befehl $03, nur lesen): Byte 0 Bit 0 Beschleunigung,
;   Bit 1 RAM, Bit 2 XRAM; Byte 1 Tempo (255 = volle Geschwindigkeit).
;   Mit Beschleunigung oder XRAM geht kein DMA.
; ZipGS: Register nach dem Entsperren ($5A viermal nach $C05A):
;   $C05A oben Tempo (0 = 100 %, F = 6,25 %), unten immer $F;
;   $C059 Bit 0 = IIgs, Bit 1 = DMA; $C05B Bit 7 = 1-ms-Takt,
;   Bit 4 = Karte aus, Bit 0-1 Cachegroesse. Danach sperren ($A5).
; 2.2.2: TransWarp GS ueber ihre Firmware: Kennung "TWGS" "SMJS" bei $BC:FF00,
;   Einspruenge je 4 Bytes ab $BC:FF08 (JSL, 16 Bit, Tempo in kHz/Index).
; 2.2.2: ZipGS-Schalter $C059 (Bit 3 Takt folgen, 4 Zaehler-, 5 externe,
;   6 Paddle-Verzoegerung, 7 Sprachkarten-Cache aus) und $C05C (Bit 1-7
;   Steckplatz 1-7, Bit 0 Lautsprecher), Karte aus ($C05A) / an ($C05B).
; Alle Zugriffe auf die Karten mit 8 Bit.
; ================================================================

; Erkennen; A = ACCT
xf_acc_det:
        jsr acc_det
        LDAL ACCT
        rtl

; CD-Wiedergabe: A = 1, wenn ein Beschleuniger ohne DMA erkannt ist und
; eine SCSI-Karte steckt (sonst 0)
xf_acc_cdw:
        jsr acc_det
        LDAL ACCT
        beq @n
        LDAL ACCDMA
        bne @n
        jsr acc_scsi
        rtl
@n:     lda #0
        rtl

; SCSI-Karte (SmartPort-Kennung, $CnFB Bit 1) in einem Steckplatz?
acc_scsi:
        ldx #$0100
@l:     lda $E0C001,x
        and #$00FF
        cmp #$20
        bne @nx
        lda $E0C003,x
        and #$00FF
        bne @nx
        lda $E0C005,x
        and #$00FF
        cmp #$03
        bne @nx
        lda $E0C0FB,x
        and #$0002
        beq @nx
        lda #1
        rts
@nx:    txa
        clc
        adc #$0100
        tax
        cmp #$0800
        bcc @l
        lda #0
        rts

acc_det:
        php
        sei
        lda #0
        STAL ACCT
        STAL ACCV
        STAL ACCF
        STAL ACCS
        STAL ACCZ
        STAL ACCFL
        lda #1
        STAL ACCDMA
        sep #$20
        lda $E2000A             ; AppleSqueezer?
        cmp #$01
        bne @zip
        lda $E2000C
        beq @zip
        cmp #$FF
        beq @zip
        STAL ACCV
        ldx #1
        cmp #10
        bcc @ty
        inx
        cmp #25
        bcc @ty
        inx
@ty:    txa
        STAL ACCT
        cmp #3
        bcc @fl
        lda $E2000E
        STAL ACCFL
        and #$04                ; J2: Grundeinstellung (alles an, volles Tempo)
        beq @fl
        lda #$07
        STAL ACCF
        lda #$FF
        STAL ACCS
        bra @dm
@fl:    jsr as_flash
        bcc @dm
        lda #$01                ; nicht lesbar: Beschleunigung annehmen
        STAL ACCF
        lda #0
        STAL ACCS
@dm:    LDAL ACCSET
        bne @dm2
        LDAL ACCS
        STAL ACCCUR
@dm2:   LDAL ACCF
        and #$05
        bne *+5
        jmp @x
        lda #0
        STAL ACCDMA
        jmp @x
        ; ---- TransWarp GS (2.2.2) ----
@zip:   rep #$20
        lda $BCFF00
        cmp #$5754              ; "TW"
        bne @nz
        lda $BCFF02
        cmp #$5347              ; "GS"
        bne @nz
        lda $BCFF04
        cmp #$4D53              ; "SM"
        bne @nz
        jsr tw_det
        jmp @x
@nz:    sep #$20
        ; ---- ZipGS ----
        lda #$5A
        sta $E0C05A
        sta $E0C05A
        sta $E0C05A
        sta $E0C05A
        lda $E0C05A
        and #$0F
        cmp #$0F
        bne @lk
        lda $E0C059
        and #$01
        beq @lk
        lda $E0C05B             ; 1-ms-Takt muss wechseln
        and #$80
        STAL ACCT0
        ldx #20000
@t:     lda $E0C05B
        and #$80
        CMPL ACCT0
        bne @z
        dex
        bne @t
        bra @lk
@z:     lda #4
        STAL ACCT
        lda $E0C05A
        lsr
        lsr
        lsr
        lsr
        STAL ACCZ
        lda $E0C05B
        and #$03
        STAL ACCV               ; Cachegroesse 0..3 (8..64 KB)
        lda $E0C059             ; 2.2.2: Schalter merken
        STAL ACCZ9
        lda $E0C05C
        STAL ACCZC
        lda $E0C05B
        and #$10
        beq @on
        lda #$FF                ; Karte ausgeschaltet
        STAL ACCZ
        bra @lk
@on:    LDAL ACCZSET
        bne @on2
        LDAL ACCZ
        STAL ACCZ0
@on2:   lda $E0C059
        and #$02
        bne @lk
        lda #0
        STAL ACCDMA
@lk:    lda #$A5                ; sperren
        sta $E0C05A
        lda $E0C058             ; Anzeigeschalter AN0/AN1 wieder aus
        lda $E0C05A
@x:     rep #$20
        plp
        rts

; ---- Flash der AppleSqueezer lesen (SPI), Carry = Zeitueberschreitung ----
        .a8
as_flash:
        lda #0
        sta $E20006             ; Chip waehlen
        lda #$03                ; Lesen ab $0F0000
        jsr as_tx
        bcs @e
        lda #$0F
        jsr as_tx
        bcs @e
        lda #0
        jsr as_tx
        bcs @e
        lda #0
        jsr as_tx
        bcs @e
        jsr as_rx
        bcs @e
        STAL ACCF
        jsr as_rx
        bcs @e
        STAL ACCS
        clc
@e:     php
        lda #1
        sta $E20006             ; Chip abwaehlen
        plp
        rts
as_tx:  sta $E20000
as_idle:
        ldx #5000
@l:     lda $E2000A
        cmp #1
        beq @ok
        dex
        bne @l
        sec
        rts
@ok:    clc
        rts
as_rx:  sta $E20002
        jsr as_idle
        bcs @r
        ldx #5000
@l:     lda $E20008
        cmp #1
        beq @ok
        dex
        bne @l
        sec
@r:     rts
@ok:    lda $E20004
        clc
        rts
        .a16

; ---------- Zeile im Systemmonitor (SX/SY gesetzt) ----------
; Zeile 1: "Beschleuniger: AppleSqueezer GS (Kern 12)"
; Zeile 2: "14 MHz, RAM an, XRAM an, kein DMA"
mo_acc: jsr t5_clr
        lda #ac_ttl
        ldx #ac_ttl_en
        jsr t5_sl
        LDAL ACCT
        bne @k
        lda #ac_n0
        ldx #ac_n0_en
        jsr t5_sl
        jsr mo_line
        jsr t5_clr
        lda #ac_tw
        ldx #ac_tw_en
        jsr t5_sl
        jmp mo_line
@k:     asl
        tax
        LDALX ac_ntab
        jsr t5_s
        LDAL ACCT
        cmp #5
        bne @a4
        jmp @tw
@a4:    cmp #4
        bne @as
        jmp @zip
@as:    lda #ac_core
        ldx #ac_core_en
        jsr t5_sl
        LDAL ACCV
        ldx #0
        jsr t5_num
        lda #')'
        jsr t5_ch
        jsr mo_line
        jsr t5_clr
        LDAL ACCF
        and #$0001
        bne @sp
        lda #ac_noacc
        ldx #ac_noacc_en
        jsr t5_sl
        bra @ram
@sp:    jsr ac_mhz
        LDAL ACCSET
        beq @ram
        lda #ac_live            ; vom Flash abweichend, bis zum Neustart
        ldx #ac_live_en
        jsr t5_sl
@ram:   lda #ac_ram
        jsr t5_s
        LDAL ACCF
        and #$0002
        jsr ac_onoff
        lda #ac_xram
        jsr t5_s
        LDAL ACCF
        and #$0004
        jsr ac_onoff
        jmp @dma
@zip:   lda #ac_cache
        ldx #ac_cache_en
        jsr t5_sl
        LDAL ACCV
        tax
        lda #8
@c:     cpx #0
        beq @cn
        asl
        dex
        bra @c
@cn:    ldx #0
        jsr t5_num
        lda #ac_kb
        jsr t5_s
        jsr mo_line
        jsr t5_clr
        LDAL ACCZ
        cmp #$FF
        bne @zs
        lda #ac_zoff
        ldx #ac_zoff_en
        jsr t5_sl
        bra @dma
@zs:    lda #ac_tempo
        ldx #ac_tempo_en
        jsr t5_sl
        LDAL ACCZ
        tax
        LDALX ac_pct
        and #$00FF
        ldx #0
        jsr t5_num
        lda #ac_pc
        jsr t5_s
        bra @dma
@tw:    lda #' '                ; 2.2.2: "TransWarp GS (1.8)", "7,0 MHz, Cache 8 KB"
        jsr t5_ch
        lda #'('
        jsr t5_ch
        jsr ac_twver
        lda #')'
        jsr t5_ch
        jsr mo_line
        jsr t5_clr
        jsr xf_ac_spd10x
        jsr ac_t10
        lda #ac_sep
        jsr t5_s
        lda #ac_cache
        ldx #ac_cache_en
        jsr t5_sl
        LDAL ACCTC
        ldx #0
        jsr t5_num
        lda #ac_kb
        jsr t5_s
        jmp mo_line
@dma:   lda #ac_sep
        jsr t5_s
        LDAL ACCDMA
        beq @nd
        lda #ac_dma
        ldx #ac_dma_en
        bra @dd
@nd:    lda #ac_nodma
        ldx #ac_nodma_en
@dd:    jsr t5_sl
        jmp mo_line

; " an" / " aus" je nach A
ac_onoff:
        beq @off
        lda #ac_an
        ldx #ac_an_en
        jmp t5_sl
@off:   lda #ac_aus
        ldx #ac_aus_en
        jmp t5_sl

; Tempo der AppleSqueezer als "14 MHz" (Stufen wie im Kontrollfeld)
ac_mhz: ldx #0                  ; Tabelle GS
        LDAL ACCT
        cmp #3
        bne @t
        ldx #10                 ; Tabelle Turbo
@t:     ldy #5
@l:     LDALX ac_sth
        and #$00FF
        CMPL ACCCUR
        beq @f
        bcc @f
        inx
        inx
        dey
        bne @l
        lda #'<'                ; langsamer als die kleinste Stufe
        jsr t5_ch
        dex
        dex
@f:     LDALX ac_sv
ac_t10: ldx #10                 ; 2.2.2: A = 1/10 MHz -> "14 MHz" / "2,8 MHz"
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #0
        jsr t5_num
        pla
        beq @g
        pha
        lda #','
        ldx LANG
        beq @p
        lda #'.'
@p:     jsr t5_ch
        pla
        clc
        adc #'0'
        jsr t5_ch
@g:     lda #ac_mhzs
        jmp t5_s

; Schwellen (Wort, nur unteres Byte) und Tempo in 1/10 MHz
ac_sth: .word 255, 251, 247, 239, 223,  255, 254, 253, 249, 239
ac_sv:  .word 140, 100,  80,  50,  30,  480, 240, 160,  70,  28
; Name je ACCT
ac_ntab: .addr 0, ac_n1, ac_n2, ac_n3, ac_n4, ac_n5
; ZipGS-Tempo in Prozent je Stufe 0..15
ac_pct: .byte 100, 93, 87, 81, 75, 68, 62, 56, 50, 43, 37, 31, 25, 18, 12, 6

ACCT:   .res 2                  ; 0 keiner, 1 AS, 2 AS GS, 3 AS GS Turbo, 4 ZipGS
ACCV:   .res 2                  ; AS: Kernversion, Zip: Cachegroesse 0..3
ACCF:   .res 2                  ; AS: Einstellungen (Bit 0 Tempo, 1 RAM, 2 XRAM)
ACCS:   .res 2                  ; AS: Tempowert
ACCZ:   .res 2                  ; Zip: Tempostufe 0..15, $FF = aus
ACCFL:  .res 2                  ; AS Turbo: Flags $E2:000E
ACCDMA: .res 2                  ; 1 DMA moeglich, 0 nicht
ACCT0:  .res 2
ACCSET: .res 2                  ; 1 = Tempo der AppleSqueezer hier geaendert
ACCCUR: .res 2                  ; aktueller Tempowert (nur geschrieben, nicht lesbar)
ACCZSET: .res 2                 ; 1 = ZipGS-Tempo hier geaendert
ACCZ0:  .res 2                  ; ZipGS-Tempo beim ersten Erkennen

; ================================================================
; Tempo im laufenden Betrieb (Systemmonitor: Knoepfe - / +, Tasten - / +)
; AppleSqueezer: Tempo-Register $E5:0000 (nur schreiben, wirkt sofort,
;   nach jedem Reset wieder der gespeicherte Wert). GS nie unter 223.
;   Beschleunigung, RAM und XRAM haben kein Laufzeit-Register: nur im
;   Kontrollfeld der Karte und mit Ctrl-Apfel-Reset; der Flash wird nie
;   beschrieben.
; ZipGS: Tempo nach dem Entsperren nach $C05D (Bits 7-4).
; Beim Verlassen von GS/OS95 wird das urspruengliche Tempo zurueckgesetzt.
; ================================================================
; A = 1 schneller, 0 langsamer; Carry = nichts zu stellen
acc_step:
        pha
        jsr acc_can
        bcc @go
        pla
        sec
        rts
@go:    LDAL ACCT
        cmp #5
        bne @g4
        pla                     ; TransWarp GS: Index 0 (1 MHz) .. ACCTN-1
        beq @tl
        LDAL ACCTI
        inc a
        CMPL ACCTN
        bcs @n
        bra @ts
@tl:    LDAL ACCTI
        beq @n
        dec a
@ts:    STAL ACCTI
        lda #1
        STAL ACCTWSET
        jsr tw_seti
        jsr acc_keep
        clc
        rts
@g4:    cmp #4
        bne @as
        pla                     ; ZipGS: Stufe 0 = 100 %
        bne @zf
        LDAL ACCZ
        cmp #15
        bcs @n
        inc a
        bra @zs
@zf:    LDAL ACCZ
        beq @n
        dec a
@zs:    STAL ACCZ
        lda #1
        STAL ACCZSET
        jsr zip_wr
        jsr acc_keep
        clc
        rts
@n:     sec
        rts
@as:    ldx #0                  ; Stufen GS bzw. Turbo
        cmp #3
        bne @t
        ldx #10
@t:     txa
        STAL ACCT0              ; Anfang der Tabelle (Bytes)
        ldy #0                  ; Y = Zahl der Stufen <= ACCCUR
@f:     LDALX ac_stup
        and #$00FF
        CMPL ACCCUR
        beq @fi
        bcs @fe
@fi:    iny
        inx
        inx
        cpy #5
        bcc @f
@fe:    pla
        beq @sl
        cpy #5                  ; schneller: Stufe Y
        bcs @n2
        tya
        bra @set
@sl:    tya                     ; langsamer
        beq @n2
        dec a                   ; aktuelle Stufe c = Y-1
        pha
        asl
        clc
        ADCL ACCT0
        tax
        LDALX ac_stup
        and #$00FF
        CMPL ACCCUR
        bne @btw                ; zwischen zwei Stufen: auf Stufe c
        pla
        dec a
        bmi @n2
        bra @set
@btw:   pla
@set:   asl
        clc
        ADCL ACCT0
        tax
        LDALX ac_stup
        and #$00FF
        STAL ACCCUR
        lda #1
        STAL ACCSET
        jsr as_wr
        jsr acc_keep
        clc
        rts
@n2:    sec
        rts

; Carry clear, wenn sich das Tempo stellen laesst
acc_can:
        LDAL ACCT
        beq @no
        cmp #5                  ; TransWarp GS: mehr als eine Stufe?
        bne @c4
        LDAL ACCTN
        cmp #2
        bcc @no
        clc
        rts
@c4:    cmp #4
        beq @z
        LDAL ACCF
        and #$0001
        beq @no
        clc
        rts
@z:     LDAL ACCZ
        cmp #$FF
        beq @no
        clc
        rts
@no:    sec
        rts

as_wr:  LDAL ACCCUR
        sep #$20
        sta $E50000
        rep #$20
        rts

zip_wr: php
        sei
        LDAL ACCZ
        asl
        asl
        asl
        asl
        sep #$20
        pha
        lda #$5A
        sta $E0C05A
        sta $E0C05A
        sta $E0C05A
        sta $E0C05A
        pla
        sta $E0C05D
        lda #$A5
        sta $E0C05A
        lda $E0C058
        lda $E0C05A
        rep #$20
        plp
        rts

; GS/OS95 wird verlassen: urspruengliches Tempo wiederherstellen
xf_acc_rest:
        LDAL ACCSET
        beq @z
        LDAL ACCS
        STAL ACCCUR
        jsr as_wr
        lda #0
        STAL ACCSET
@z:     LDAL ACCZSET
        beq @t
        LDAL ACCZ0
        STAL ACCZ
        jsr zip_wr
        lda #0
        STAL ACCZSET
@t:     LDAL ACCTWSET           ; 2.2.2: TransWarp GS
        beq @r
        LDAL ACCTI0
        STAL ACCTI
        jsr tw_seti
        lda #0
        STAL ACCTWSET
@r:     rtl

; IIgs-Takt umschalten ($C036 Bit 7: schnell / 1 MHz)
acc_sys:
        sep #$20
        lda $E0C036
        eor #$80
        sta $E0C036
        rep #$20
        rts

; Knoepfe - und + in Zeile 1 (nur wenn sich das Tempo stellen laesst)
ACBX = WX+274
ACBY = WY+138
mo_accb:
        jsr mo_acck
        jsr acc_can
        bcs @r
        lda #0
@l:     pha
        jsr ac_brect
        jsr t5_clr
        lda 1,s
        beq @m
        lda #'+'
        bra @c
@m:     lda #'-'
@c:     jsr t5_ch
        jsr x5_btn
        pla
        inc a
        cmp #2
        bcc @l
@r:     rts
; Rechteck von Knopf A (0 langsamer, 1 schneller)
ac_brect:
        ldx #ACBX
        cmp #0
        beq *+5
        ldx #ACBX+20
        stx RX
        lda #ACBY
        sta RY
        lda #18
        sta RW
        lda #11
        sta RH
        rts
; Klick: Carry = getroffen
mo_accc:
        jsr mo_acckc
        bcc @b0
        rts
@b0:    jsr acc_can
        bcs @n
        lda #0
@l:     pha
        jsr ac_brect
        CALL inrect
        bcs @hit
        pla
        inc a
        cmp #2
        bcc @l
@n:     clc
        rts
@hit:   pla
        jsr acc_step
        CALL redraw_win
        sec
        rts

; Stufen aufsteigend (GS, dann Turbo)
ac_stup: .word 223, 239, 247, 251, 255,  239, 249, 253, 254, 255

; ================================================================
; Tempo beim Start anwenden (Kaestchen "merken" im Systemmonitor)
; NPREF+2041 1 = an, +2042 Wert AppleSqueezer, +2043 ZipGS-Stufe,
; +2044 Kartenart (ACCT) beim Merken
; ================================================================
ACPON  = NPREF+2041
ACPAS  = NPREF+2042
ACPZ   = NPREF+2043
ACPT   = NPREF+2044
ACKX   = WX+214                 ; Kaestchen "merken" in Zeile 1
; beim Start von GS/OS95 (app.s)
xf_acc_boot:
        jsr acc_bopt            ; 2.2.2: Schalter von ZipGS/TransWarp GS
        lda ASZPREF             ; 2.1.81: Tempo von einem Programm gesetzt?
        and #$0080
        beq @nt
        lda ASZPREF
        and #$007F
        sep #$20
        sta ASZPREF
        rep #$20
        CALL save_prefs
        lda ACPON
        and #$00FF
        bne @nt                 ; "merken": wird gleich eingestellt
        JSLF xf_acc_dflt        ; sonst Tempo aus den Einstellungen der Karte
        rtl
@nt:    lda ACPON
        and #$00FF
        beq @r
        jsr acc_det
        jsr acc_can
        bcs @r
        lda ACPT
        and #$00FF
        CMPL ACCT
        bne @r                  ; andere Karte als beim Merken
        cmp #5
        bne @b4
        lda ACPZ                ; TransWarp GS: Index
        and #$00FF
        CMPL ACCTN
        bcs @r
        STAL ACCTI
        lda #1
        STAL ACCTWSET
        jsr tw_seti
        rtl
@b4:    cmp #4
        beq @z
        lda ACPAS
        and #$00FF
        jsr ac_safe
        STAL ACCCUR
        lda #1
        STAL ACCSET
        jsr as_wr
        rtl
@z:     lda ACPZ
        and #$000F
        STAL ACCZ
        lda #1
        STAL ACCZSET
        jsr zip_wr
@r:     rtl

; AppleSqueezer v1/GS: nie unter 223 (Turbo: jeder Wert erlaubt)
ac_safe:
        pha
        LDAL ACCT
        cmp #3
        pla
        bcs @r
        cmp #223
        bcs @r
        lda #223
@r:     rts

; aktuelles Tempo in die Einstellungen (wenn "merken" an)
acc_keep:
        lda ACPON
        and #$00FF
        beq @r
        LDAL ACCCUR
        sep #$20
        sta ACPAS
        rep #$20
        LDAL ACCZ
        tax
        LDAL ACCT
        cmp #5
        bne @kz
        LDAL ACCTI
        tax
@kz:    txa
        sep #$20
        sta ACPZ
        rep #$20
        LDAL ACCT
        sep #$20
        sta ACPT
        rep #$20
        CALL save_prefs
@r:     rts

; Kaestchen zeichnen (nur wenn sich das Tempo stellen laesst)
mo_acck:
        jsr acc_can
        bcs @r
        lda #ACKX
        sta RX
        lda #ACBY+1
        sta RY
        lda ACPON
        and #$00FF
        jsr x5_chk
        lda #ACKX+12
        sta SX
        lda #ACBY+1
        sta SY
        lda #ac_keep
        ldx #ac_keep_en
        jmp t5_at
@r:     rts
; Klick auf "merken"? Carry = getroffen
mo_acckc:
        jsr acc_can
        bcs @n
        lda #ACKX
        sta RX
        lda #ACBY
        sta RY
        lda #ACBX-ACKX-4
        sta RW
        lda #11
        sta RH
        CALL inrect
        bcc @n
        lda ACPON
        eor #1
        and #$0001
        sep #$20
        sta ACPON
        rep #$20
        beq @off
        jsr acc_keep
        bra @d
@off:   CALL save_prefs
@d:     CALL redraw_win
        sec
        rts
@n:     clc
        rts

; ================================================================
; 2.1.80: Treiber der AppleSqueezer ein-/ausschalten: jetzt in Bank X8
; (asrv.inc). Hier nur die Abfrage der Karte (Variablen dieser Bank).
; ================================================================
; C=1: AppleSqueezer mit Kern >= 7 (RAM-Laufwerk moeglich)
xf_asr_isas:
        jsr acc_det
        LDAL ACCT
        beq @n
        cmp #4
        bcs @n
        LDAL ACCV
        cmp #7
        rtl
@n:     clc
        rtl
; C=1: SD-Karte moeglich (GS Turbo, oder GS ab Kern 14)
xf_asr_issd:
        LDAL ACCT
        cmp #3
        beq @y
        cmp #2
        bne @n
        LDAL ACCV
        cmp #14
        rtl
@y:     sec
        rtl
@n:     clc
        rtl

; 2.1.81: Tempo setzen, A = MHz * 10 (Tempo pro Programm, tp.inc): naechste
; Stufe der AppleSqueezer, die nicht schneller ist. C=1 keine Karte
xf_acc_setspd:
        STAL ACCT0
        jsr acc_det
        jsr acc_can
        bcs @r
        LDAL ACCT
        cmp #5                  ; 2.2.2: TransWarp GS: kHz = MHz*10 * 100
        bne @s4
        LDAL ACCT0
        ldx #100
        CALL gmul
        ldy #$24                ; SetCurSpeed
        jsr tw_x
        ldy #$28                ; GetCurISpeed
        jsr tw_x
        txa
        STAL ACCTI
        lda #1
        STAL ACCTWSET
        clc
        rtl
@s4:    cmp #4
        bcs @no                 ; ZipGS: nicht
        ldx #0
        cmp #3
        bne @t
        ldx #10
@t:     ldy #5
@l:     LDALX ac_sv             ; Stufen absteigend: erste, die passt
        CMPL ACCT0
        beq @f
        bcc @f
        inx
        inx
        dey
        bne @l
        dex                     ; langsamer als alle: kleinste Stufe
        dex
@f:     LDALX ac_sth
        and #$00FF
        jsr ac_safe
        STAL ACCCUR
        lda #1
        STAL ACCSET
        jsr as_wr
        clc
        rtl
@no:    sec
@r:     rtl
; beim Start ohne "merken": Tempo aus den Einstellungen der Karte
xf_acc_dflt:
        jsr acc_det
        jsr acc_can
        bcs @r
        LDAL ACCT
        cmp #4
        bcs @r
        LDAL ACCS
        beq @r
        jsr ac_safe
        STAL ACCCUR
        jsr as_wr
@r:     rtl

; 2.2.2: AppleSqueezer-Zusatzangaben (Programmer's Guide Rev. 1.2):
; ACCSD 1 SD-Karte steckt ($E4:0012), 0 keine, $FF ohne SD-Teil;
; ACCSDN Zahl der eingebundenen Abbilder (Tabelle "ASFM" bei $F0:2000), $FF unbekannt
xf_ac_asx:
        lda #$FF
        STAL ACCSD
        STAL ACCSDN
        LDAL ACCT
        cmp #3
        beq @sd
        cmp #2
        bne @r
        LDAL ACCV
        cmp #14
        bcc @r
@sd:    sep #$20
        lda $E40012
        and #$01
        rep #$20
        and #$00FF
        STAL ACCSD
        lda $F02000             ; "ASFM", Version 1
        cmp #$5341
        bne @r
        lda $F02002
        cmp #$4D46
        bne @r
        lda $F02004
        and #$00FF
        cmp #1
        bne @r
        lda $F02007
        and #$00FF
        STAL ACCSDN
@r:     rtl
; gespeichertes Tempo (Flash) wieder einstellen
xf_ac_asrst:
        LDAL ACCS
        beq @r
        jsr ac_safe
        STAL ACCCUR
        jsr as_wr
        lda #0
        STAL ACCSET
@r:     rtl

; ================================================================
; 2.2.2: TransWarp GS, ZipGS-Schalter, Schnittstelle fuer das
; Kontrollfeld "Beschleuniger" (acw.inc, Bank X6)
; ================================================================
; Firmware-Einsprung Y ($08..$4C), Eingabe A und X, Ausgabe A und X
tw_x:   pha
        tya
        sep #$20
        STAL tw_jj+1
        rep #$20
        pla
        phb
        phd
tw_jj:  jsl $BCFF00
        pld
        plb
        cld
        rts
; Index ACCTI einstellen
tw_seti:
        LDAL ACCTI
        tax
        ldy #$2C                ; SetCurISpeed
        jmp tw_x
; Angaben der Karte lesen (16 Bit)
tw_det: lda #5
        STAL ACCT
        lda #1
        STAL ACCDMA
        ldy #$08                ; GetTWInfo: A Merkmale, X Version
        jsr tw_x
        STAL ACCTW
        txa
        STAL ACCV
        ldy #$14                ; GetNumISpeed
        jsr tw_x
        txa
        STAL ACCTN
        ldy #$28                ; GetCurISpeed
        jsr tw_x
        txa
        STAL ACCTI
        LDAL ACCTWSET
        bne @s
        LDAL ACCTI
        STAL ACCTI0
@s:     ldy #$44                ; GetCacheSize (KB)
        jsr tw_x
        STAL ACCTC
        ldy #$3C                ; GetTWConfig
        jsr tw_x
        STAL ACCTF
        ldy #$10                ; GetMaxSpeed (kHz)
        jsr tw_x
        STAL ACCTM
        rts
; "1.8" (Version.Revision)
ac_twver:
        LDAL ACCV
        xba
        and #$00FF
        ldx #0
        jsr t5_num
        lda #'.'
        jsr t5_ch
        LDAL ACCV
        and #$00FF
        ldx #0
        jmp t5_num
; aktuelles Tempo in 1/10 MHz -> A (AppleSqueezer, TransWarp GS),
; ZipGS: Prozent; 0 = unbekannt
xf_ac_spd10:
        jsr xf_ac_spd10x
        rtl
xf_ac_spd10x:
        LDAL ACCT
        cmp #5
        beq @tw
        cmp #4
        beq @z
        cmp #0
        beq @r
        ldx #0                  ; AppleSqueezer: wie ac_mhz
        cmp #3
        bne @t
        ldx #10
@t:     ldy #5
@l:     LDALX ac_sth
        and #$00FF
        CMPL ACCCUR
        beq @f
        bcc @f
        inx
        inx
        dey
        bne @l
        dex
        dex
@f:     LDALX ac_sv
@r:     rts
@z:     LDAL ACCZ
        cmp #$FF
        bne *+6
        lda #0
        rts
        tax
        LDALX ac_pct
        and #$00FF
        rts
@tw:    LDAL ACCTI              ; Index2Freq: kHz -> /100
        tax
        ldy #$1C
        jsr tw_x
        ldx #100
        CALL gdiv
        rts
xf_acc_can:
        jsr acc_can
        rtl
; Tempo-Stufe: A = 1 schneller, 0 langsamer. C=1 ging nicht
xf_ac_step:
        jsr acc_step
        rtl
; "Beim Start einstellen" umschalten
xf_ac_keep:
        lda ACPON
        eor #1
        and #$0001
        sep #$20
        sta ACPON
        rep #$20
        beq @off
        jsr acc_keep
        rtl
@off:   CALL save_prefs
        rtl
; IIgs-Takt umschalten
xf_ac_sys:
        jsr acc_sys
        rtl
; ZipGS: Schalter ACCZ9/ACCZC schreiben, A = 1 Karte an, 0 aus
xf_ac_zwr:
        jsr ac_zwr
        rtl
ac_zwr: STAL ACCT0
        php
        sei
        sep #$20
        lda #$5A
        sta $E0C05A
        sta $E0C05A
        sta $E0C05A
        sta $E0C05A
        LDAL ACCZ9
        sta $E0C059
        LDAL ACCZC
        sta $E0C05C
        LDAL ACCT0
        beq @off
        sta $E0C05B             ; Karte an (aktuelles Tempo)
        bra @lk
@off:   lda #$00                ; Karte aus: folgt dem IIgs-Takt
        sta $E0C05A
@lk:    lda #$A5
        sta $E0C05A
        lda $E0C058
        lda $E0C05A
        rep #$20
        plp
        jsr acc_osave
        jmp acc_det
; TransWarp GS: A Bit 1 Daten-Cache, Bit 3 IRQ-Logik (wie GetTWConfig)
xf_ac_twopt:
        pha
        and #$0002
        beq @dc
        ldy #$48                ; EnableDataCache
        bra @c
@dc:    ldy #$4C                ; DisableDataCache
@c:     jsr tw_x
        pla
        and #$0008
        beq @di
        ldy #$38                ; EnableIRQLogic
        bra @i
@di:    ldy #$34                ; DisableIRQLogic
@i:     jsr tw_x
        ldy #$3C
        jsr tw_x
        STAL ACCTF
        jsr acc_osave
        rtl
; TransWarp GS: Werte des Kontrollfelds der Karte
xf_ac_twrst:
        ldy #$0C                ; ResetTW
        jsr tw_x
        lda #0
        sep #$20
        sta ACOPT+2             ; nichts mehr beim Start setzen
        rep #$20
        CALL save_prefs
        jsr acc_det
        rtl
; Schalter in die Einstellungen (NPREF+2010..2012)
ACOPT  = NPREF+2010
acc_osave:
        LDAL ACCT
        cmp #4
        bne @t
        LDAL ACCZ9
        ora #$0001              ; Bit 0 (nur lesbar) = gueltig
        sep #$20
        sta ACOPT
        rep #$20
        LDAL ACCZC
        sep #$20
        sta ACOPT+1
        rep #$20
        bra @s
@t:     LDAL ACCTF
        ora #$0080
        sep #$20
        sta ACOPT+2
        rep #$20
@s:     CALL save_prefs
        rts
; beim Start: gemerkte Schalter setzen
acc_bopt:
        jsr acc_det
        LDAL ACCT
        cmp #4
        bne @t
        lda ACOPT
        and #$0001
        beq @r
        lda ACOPT
        and #$00F8
        STAL ACCZ9
        lda ACOPT+1
        and #$00FF
        STAL ACCZC
        LDAL ACCZ
        cmp #$FF
        beq @r                  ; Karte aus: so lassen
        lda #1
        jmp ac_zwr
@t:     cmp #5
        bne @r
        lda ACOPT+2
        and #$0080
        beq @r
        lda ACOPT+2
        and #$000A
        pha
        and #$0002
        beq @dc
        ldy #$48
        bra @c
@dc:    ldy #$4C
@c:     jsr tw_x
        pla
        and #$0008
        beq @di
        ldy #$38
        bra @i
@di:    ldy #$34
@i:     jsr tw_x
@r:     rts

ACCTN:  .res 2                  ; TransWarp GS: Zahl der Stufen
ACCTI:  .res 2                  ; aktueller Index
ACCTI0: .res 2                  ; Index beim ersten Erkennen
ACCTWSET: .res 2                ; 1 = Index hier geaendert
ACCTW:  .res 2                  ; Merkmale (GetTWInfo)
ACCTC:  .res 2                  ; Cache in KB
ACCTF:  .res 2                  ; Konfiguration (Bit 1 Daten-Cache, 3 IRQ-Logik)
ACCTM:  .res 2                  ; hoechstes Tempo in kHz
ACCZ9:  .res 2                  ; ZipGS $C059
ACCZC:  .res 2                  ; ZipGS $C05C
ACCSD:  .res 2                  ; AppleSqueezer: SD-Karte
ACCSDN: .res 2                  ; AppleSqueezer: Abbilder auf der SD-Karte
