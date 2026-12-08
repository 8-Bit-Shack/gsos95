; ================================================================
; GS/OS95: Systemmonitor (Fensterart 30), Bank X5
; Prozessor und Takt, Speicher (gesamt, frei, groesster Block), Version
; des Kerns und der Werkzeuge, Uhr, Speicherbelegung je Bank (Stichproben
; mit FindHandle), Karten in den Steckplaetzen (Kennbytes der Slot-ROMs).
; Schalter fuer simulierte Abstuerze (NPREF+2040), Knopf "Laufwerk...".
; ================================================================
MOKIND = 30
MO_W   = 316
MO_H   = 178
MO_GX  = WX+6                   ; Bankraster
MO_GY  = WY+73
MO_SX  = WX+168                 ; Steckplaetze
CRPREF = NPREF+2040             ; 1 = Abstuerze simulieren

xf_mon_open:
        jsr mo_scan
        lda #MOKIND
        ldx #MO_W
        ldy #MO_H
        jsr x5_open
        rtl

mo_title:
        lda #mo_ttl
        ldx #mo_ttl_en
        jmp t5_sl

; ---------- Werte sammeln ----------
mo_scan:
        jsr acc_det             ; Beschleunigerkarte (acc.inc)
        pha                     ; TotalMem
        pha
        TOOL $1D02
        pla
        plx
        STAL MOTL
        txa
        STAL MOTH
        LDAL MOTL
        jsr mo_kb
        STAL MOTOT
        pha                     ; FreeMem
        pha
        TOOL $1B02
        pla
        plx
        jsr mo_kb
        STAL MOFREE
        pha                     ; MaxBlock
        pha
        TOOL $1C02
        pla
        plx
        jsr mo_kb
        STAL MOMAX
        pha                     ; Tool Locator: Version
        TOOL $0401
        pla
        STAL MOTLV
        lda #1                  ; GetVersion
        STAL MOGV
        lda #$202A
        ldx #MOGV
        jsr x5_gsos
        bcc @v
        lda #0
        STAL MOGV+2
@v:     ; Baenke: TotalMem / 64 KB (hoechstens 128)
        LDAL MOTH
        cmp #129
        bcc @b
        lda #128
@b:     STAL MOBN
        lda #0
        STAL MOI
@bl:    LDAL MOI
        CMPL MOBN
        bcs @br
        lda #0
        STAL MOJ                ; belegte Stichproben
        STAL MOK
@sl:    pha                     ; FindHandle(Bank:MOK*$4000+$100)
        pha
        LDAL MOI
        pha
        LDAL MOK
        xba
        asl
        asl
        and #$C000
        ora #$0100
        pha
        TOOL $1A02
        pla
        ora 1,s
        tay
        pla
        bcs @fr
        tya
        beq @fr
        INCL MOJ
@fr:    INCL MOK
        cmp #4
        bcc @sl
        LDAL MOI
        tax
        LDAL MOJ
        sep #$20
        STALX MOB
        rep #$20
        INCL MOI
        bra @bl
@br:    rts
; Bytes X:A -> KB
mo_kb:  xba
        and #$00FF
        lsr
        lsr
        pha
        txa
        asl
        asl
        asl
        asl
        asl
        asl
        ora 1,s
        plx
        rts

; ---------- Zeichnen ----------
mo_draw:
        lda #MO_W
        ldx #MO_H
        jsr x5_bg
        jsr mo_lines
        jmp mo_draw2
; 2.1.84: Textzeilen (Prozessor bis Uhr), auch fuer den Selbsttest (STCAP)
mo_lines:
        lda #WX+6
        sta SX
        lda #WY+19              ; Prozessor
        sta SY
        jsr t5_clr
        lda #mo_cpu
        ldx #mo_cpu_en
        jsr t5_sl
        lda $E0C036
        and #$0080
        beq @sl
        LDAL ACCT               ; 2.1.80: AppleSqueezer -> deren Tempo
        beq @fa
        cmp #4
        bcs @fa
        jsr ac_mhz
        bra @sq
@fa:    lda #mo_fast
        ldx #mo_fast_en
        bra @sp
@sl:    lda #mo_slow
        ldx #mo_slow_en
@sp:    jsr t5_sl
@sq:    jsr mo_bshow            ; gemessenes Tempo (Taste B)
        jsr mo_line
        jsr t5_clr              ; Speicher
        lda #mo_mem
        ldx #mo_mem_en
        jsr t5_sl
        LDAL MOTOT
        jsr t5_numt
        lda #mo_kb_t
        jsr t5_s
        lda #mo_free
        ldx #mo_free_en
        jsr t5_sl
        LDAL MOFREE
        jsr t5_numt
        lda #mo_kb_t
        jsr t5_s
        lda #mo_blk
        ldx #mo_blk_en
        jsr t5_sl
        LDAL MOMAX
        jsr t5_numt
        lda #mo_kb_t
        jsr t5_s
        jsr mo_line
        jsr t5_clr              ; Kern und Werkzeuge
        lda #mo_os
        ldx #mo_os_en
        jsr t5_sl
        LDAL MOGV+2
        xba
        and #$007F
        ldx #0
        jsr t5_num
        lda #'.'
        jsr t5_ch
        LDAL MOGV+2
        and #$00FF
        ldx #10
        CALL gdiv
        ldy GMR
        phy
        ldx #0
        jsr t5_num
        lda #'.'
        jsr t5_ch
        pla
        ldx #0
        jsr t5_num
        lda #mo_tl
        ldx #mo_tl_en
        jsr t5_sl
        LDAL MOTLV
        xba
        and #$007F
        ldx #0
        jsr t5_num
        lda #'.'
        jsr t5_ch
        LDAL MOTLV
        and #$00FF
        ldx #0
        jsr t5_num
        jsr mo_line
        jsr t5_clr              ; Uhr
        lda #mo_clk
        ldx #mo_clk_en
        jsr t5_sl
        jsr x5_time
        jsr x5_tdate
        lda #mo_win
        ldx #mo_win_en
        jsr t5_sl
        lda NWIN
        ldx #0
        jsr t5_num
        jmp mo_line
mo_draw2:
        ; Bankraster
        lda #WX+6
        sta SX
        lda #WY+62
        sta SY
        lda #mo_bank
        ldx #mo_bank_en
        jsr t5_at
        lda #MO_GX-2
        sta RX
        lda #MO_GY-2
        sta RY
        lda #16*9+3
        sta RW
        lda #8*7+3
        sta RH
        lda #WHITE
        jsr x5_fill
        jsr x5_sunk
        lda #0
        STAL MOI
@gl:    LDAL MOI
        CMPL MOBN
        bcs @ge
        and #$000F
        ldx #9
        CALL gmul
        clc
        adc #MO_GX
        sta RX
        LDAL MOI
        lsr
        lsr
        lsr
        lsr
        ldx #7
        CALL gmul
        clc
        adc #MO_GY
        sta RY
        lda #8
        sta RW
        lda #6
        sta RH
        LDAL MOI
        tax
        LDALX MOB
        and #$00FF
        tax
        LDALX mo_bcol
        and #$00FF
        jsr x5_fill
        INCL MOI
        bra @gl
@ge:    ; Legende
        lda #MO_GX
        ldx #mo_leg1
        ldy #mo_leg1_en
        lda #NAVY
        STAL MOJ
        lda #MO_GX
        jsr mo_leg
        lda #TEAL
        STAL MOJ
        lda #MO_GX+50
        ldx #mo_leg2
        ldy #mo_leg2_en
        jsr mo_leg
        lda #DKGRAY
        STAL MOJ
        lda #MO_GX+96
        ldx #mo_leg3
        ldy #mo_leg3_en
        jsr mo_leg
        ; Steckplaetze
        lda #MO_SX
        sta SX
        lda #WY+62
        sta SY
        lda #mo_slots
        ldx #mo_slots_en
        jsr t5_at
        lda #1
        STAL MOI
@ml:    LDAL MOI
        cmp #8
        bcs @me
        dec a
        ldx #9
        CALL gmul
        clc
        adc #WY+72
        sta SY
        lda #MO_SX
        sta SX
        jsr t5_clr
        lda #mo_slot
        jsr t5_s
        LDAL MOI
        ldx #0
        jsr t5_num
        lda #':'
        jsr t5_ch
        lda #' '
        jsr t5_ch
        LDAL MOI
        jsr mo_stype
        asl
        tax
        lda LANG
        beq @de
        LDALX mo_stab_en
        bra @st
@de:    LDALX mo_stab
@st:    jsr t5_s
        lda #BLACK
        CALL setcolor
        jsr t5_draw
        INCL MOI
        bra @ml
@me:    lda #WX+6               ; Beschleuniger (acc.inc)
        sta SX
        lda #WY+139
        sta SY
        jsr mo_acc
        jsr mo_accb
        ; Schalter
        lda #WX+6
        sta RX
        lda #WY+162
        sta RY
        lda CRPREF
        and #$00FF
        jsr x5_chk
        lda #WX+19
        sta SX
        lda #WY+162
        sta SY
        lda #mo_scr
        ldx #mo_scr_en
        jsr t5_at
        jsr mo_bmrect           ; Knopf "Tempo messen"
        jsr t5_clr
        lda #mo_bmb
        ldx #mo_bmb_en
        jsr t5_sl
        jsr x5_btn
        lda #0                  ; Knoepfe
        jsr mo_brect
        jsr t5_clr
        lda #mo_drv
        ldx #mo_drv_en
        jsr t5_sl
        jsr x5_btn
        lda #1
        jsr mo_brect
        jsr t5_clr
        lda #x5_tok
        jsr t5_s
        jmp x5_btn

mo_bcol: .byte DKGRAY, TEAL, TEAL, TEAL, NAVY
mo_kb_t = mo_kb_s
mo_kb_s: .byte 3," KB"
mo_stab: .addr mo_s0, mo_s1, mo_s2, mo_s3, mo_s4, mo_s5, mo_s6, mo_s7, mo_s8, mo_s9, mo_sa, mo_ssp, mo_sd2, mo_snet
mo_stab_en: .addr mo_s0_en, mo_s1_en, mo_s2_en, mo_s3_en, mo_s4_en, mo_s5_en, mo_s6_en, mo_s7_en, mo_s8_en, mo_s9_en, mo_sa_en, mo_ssp_en, mo_sd2_en, mo_snet_en

; Zeile T5 an SX/SY schreiben, SY weiter
mo_line:
        LDAL STCAP              ; 2.1.84: Selbsttest sammelt die Zeilen
        beq @d
        jmp st_cap
@d:     lda #BLACK
        CALL setcolor
        lda #WX+6
        sta SX
        jsr t5_draw
        lda SY
        clc
        adc #10
        sta SY
        rts
; Legende: Kaestchen Farbe MOJ an X-Lage A, Text X/Y
mo_leg: sta RX
        phy
        phx
        lda #MO_GY+58
        sta RY
        lda #7
        sta RW
        lda #6
        sta RH
        LDAL MOJ
        jsr x5_fill
        lda RX
        clc
        adc #10
        sta SX
        lda #MO_GY+57
        sta SY
        pla
        plx
        jmp t5_at
; Knopf A: 0 Laufwerk..., 1 OK
mo_brect:
        asl
        tax
        LDALX mo_bx
        sta RX
        LDALX mo_bw
        sta RW
        lda #WY+159
        sta RY
        lda #14
        sta RH
        rts
mo_bx:  .word WX+176, WX+250
mo_bw:  .word 68, 58
; Knopf "Tempo messen" rechts in der Zeile Kern/Werkzeuge
mo_bmrect:
        lda #WX+MO_W-70
        sta RX
        lda #WY+37
        sta RY
        lda #64
        sta RW
        lda #13
        sta RH
        rts

; Art der Karte in Slot A -> A (Index in mo_stab)
mo_stype:
        pha
        lda NCARD               ; Uthernet II in diesem Slot?
        cmp #1
        bne @rom
        lda NSLOTX
        lsr
        lsr
        lsr
        lsr
        cmp 1,s
        bne @rom
        pla
        lda #13
        rts
@rom:   pla
        xba
        and #$FF00
        tax
        lda $E0C001,x           ; Blockgeraet: $20 $00 $03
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
        bne @d2
        lda #11                 ; SmartPort
        rts
@d2:    lda #12
        rts
@pas:   lda $E0C005,x           ; Pascal 1.1: $38 $18, Klasse in $Cn0C
        and #$00FF
        cmp #$38
        bne @no
        lda $E0C007,x
        and #$00FF
        cmp #$18
        bne @no
        lda $E0C00C,x
        and #$00F0
        lsr
        lsr
        lsr
        lsr
        beq @ot
        cmp #10
        bcc @r
@ot:    lda #10
@r:     rts
@no:    lda #0
        rts

; ---------- Klicks ----------
mo_click:
        lda #WX+6               ; Schalter (Kaestchen und Text)
        sta RX
        lda #WY+161
        sta RY
        lda #164
        sta RW
        lda #11
        sta RH
        CALL inrect
        bcc @a
        lda CRPREF
        eor #1
        and #$00FF
        sep #$20
        sta CRPREF
        rep #$20
        CALL save_prefs
        CALL redraw_win
        rts
@a:     jsr mo_accc             ; Tempo - / + (acc.inc)
        bcc @a2
        rts
@a2:    jsr mo_bmrect           ; Tempo messen
        CALL inrect
        bcc @b
        jsr mo_bench
        CALL redraw_win
        rts
@b:     lda #0
@bl:    pha
        jsr mo_brect
        CALL inrect
        bcs @hit
        pla
        inc a
        cmp #2
        bcc @bl
        rts
@hit:   lda #1
        jsr x5_bev
        pla
        bne @ok
        CALL close_win
        JSLF xf_lw_open
        rts
@ok:    CALL close_win
        rts
mo_key: lda KEYC
        cmp #$1B
        beq @c
        cmp #$0D
        beq @c
        cmp #'c'                ; C: Absturz-Dialog vorfuehren
        beq @cr
        cmp #'C'
        beq @cr
        cmp #'+'                ; + / -: Tempo des Beschleunigers
        beq @f
        cmp #'='
        beq @f
        cmp #'-'
        beq @s
        cmp #'b'                ; B: Tempo messen
        beq @bm
        cmp #'B'
        beq @bm
        cmp #'t'                ; T: IIgs-Takt schnell / 1 MHz
        beq @tk
        cmp #'T'
        beq @tk
        cmp #'r'                ; R: neu messen
        beq @r
        cmp #'R'
        bne @x
@r:     jsr mo_scan
        CALL redraw_win
@x:     rts
@c:     CALL close_win
        rts
@cr:    jmp cr_now
@f:     lda #1
        bra @st
@s:     lda #0
@st:    jsr acc_step
        CALL redraw_win
        rts
@tk:    jsr acc_sys
        CALL redraw_win
        rts
@bm:    jsr mo_bench
        CALL redraw_win
        rts

; ---------- Uhrzeit (ReadTimeHex) -> X5Y, X5MO, X5D, X5HH, X5MI ----------
x5_time:
        pha
        pha
        pha
        pha
        TOOL $0D03
        pla                     ; Sekunde, Minute
        xba
        and #$00FF
        STAL X5MI
        pla                     ; Stunde, Jahr
        pha
        and #$00FF
        STAL X5HH
        pla
        xba
        and #$00FF
        clc
        adc #1900
        STAL X5Y
        pla                     ; Tag, Monat (ab 0)
        pha
        and #$00FF
        inc a
        STAL X5D
        pla
        xba
        and #$00FF
        inc a
        STAL X5MO
        pla
        rts
; Datum und Uhrzeit an T5 anhaengen
x5_tdate:
        LDAL X5D
        ldx #2
        jsr t5_num
        lda #'.'
        jsr t5_ch
        LDAL X5MO
        ldx #2
        jsr t5_num
        lda #'.'
        jsr t5_ch
        LDAL X5Y
        ldx #4
        jsr t5_num
        lda #' '
        jsr t5_ch
        LDAL X5HH
        ldx #2
        jsr t5_num
        lda #':'
        jsr t5_ch
        LDAL X5MI
        ldx #2
        jmp t5_num

MOTL:   .res 2
MOTH:   .res 2
MOTOT:  .res 2
MOFREE: .res 2
MOMAX:  .res 2
MOTLV:  .res 2
MOGV:   .res 4                  ; GetVersion: pCount, Version
MOBN:   .res 2
MOI:    .res 2
MOJ:    .res 2
MOK:    .res 2
MOB:    .res 128
X5Y:    .res 2
X5MO:   .res 2
X5D:    .res 2
X5HH:   .res 2
X5MI:   .res 2

; ================================================================
; Tempo messen (Taste B): Zaehlschleife bekannter Laenge eine Sekunde
; lang. Die Sekunde misst der Tick-Zaehler (GetTick); ob er 50- oder
; 60-mal pro Sekunde zaehlt, wird vorher an der Uhr (ReadTimeHex)
; bestimmt. Eine Runde = 16384 x (dex, bne) = 81920 Takte, also
; MHz*10 = Runden * 0,8192 (hier Runden*41/50).
; ================================================================
mo_bench:
        jsr bm_sec              ; Tickrate: Ticks waehrend einer Uhrsekunde
        STAL MOBSZ
        jsr bm_tick
        STAL MOBTZ
@w1:    jsr bm_sec
        CMPL MOBSZ
        bne @s1
        jsr bm_tick
        sec
        SBCL MOBTZ
        cmp #150
        bcc @w1
        bra @r60                ; Uhr steht (Emulator): 60 annehmen
@s1:    STAL MOBSZ
        jsr bm_tick
        STAL MOBTZ
@w2:    jsr bm_sec
        CMPL MOBSZ
        bne @s2
        jsr bm_tick
        sec
        SBCL MOBTZ
        cmp #150
        bcc @w2
@r60:   lda #60
        bra @rt
@s2:    jsr bm_tick
        sec
        SBCL MOBTZ
        cmp #55
        lda #50
        bcc @rt
        lda #60
@rt:    STAL MOBRZ
        jsr bm_tick             ; auf den naechsten Tick warten
        STAL MOBTZ
@w3:    jsr bm_tick
        CMPL MOBTZ
        beq @w3
        STAL MOBTZ
        lda #0
        STAL MOBNZ
@m:     ldx #16384
@i:     dex
        bne @i
        LDAL MOBNZ
        inc a
        STAL MOBNZ
        jsr bm_tick
        sec
        SBCL MOBTZ
        CMPL MOBRZ
        bcc @m
        LDAL MOBNZ               ; *41
        asl
        asl
        asl
        sta GMC
        asl
        asl
        clc
        adc GMC
        sta GMC
        LDAL MOBNZ
        clc
        adc GMC
        ldx #50
        CALL gdiv
        lda GMC
        bne *+3
        inc a
        STAL MOBMZ
        rts
bm_tick:
        pha
        pha
        TOOL $2503              ; GetTick
        pla
        plx
        rts
bm_sec: pha
        pha
        pha
        pha
        TOOL $0D03              ; ReadTimeHex
        pla
        plx
        plx
        plx
        and #$00FF              ; Sekunde
        rts
; hinter der Prozessorzeile: ", gemessen 7,9 MHz" bzw. Hinweis auf Taste B
mo_bshow:
        LDAL MOBMZ
        bne @v
        lda #mo_bmh
        ldx #mo_bmh_en
        jmp t5_sl
@v:     lda #mo_bm
        ldx #mo_bm_en
        jsr t5_sl
        LDAL MOBMZ
        ldx #10
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #0
        jsr t5_num
        lda #','
        ldx LANG
        beq *+5
        lda #'.'
        jsr t5_ch
        pla
        clc
        adc #'0'
        jsr t5_ch
        lda #ac_mhzs
        jmp t5_s
MOBMZ:   .word 0                 ; gemessenes Tempo in 1/10 MHz (0 = noch nicht)
MOBRZ:   .word 0
MOBSZ:   .word 0
MOBTZ:  .word 0
MOBNZ:   .word 0
