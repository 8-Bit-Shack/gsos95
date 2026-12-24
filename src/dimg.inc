; ================================================================
; GS/OS95: Diskettenabbild auf eine Diskette schreiben (Bank X7, Art 49)
; Doppelklick im Explorer auf ein Abbild (.PO, .2MG, .DSK, .DO) mit
; 140 KB oder 800 KB: Fenster mit den passenden Laufwerken (Wechselmedien
; mit derselben Blockzahl, nicht das Laufwerk des Abbilds). "Schreiben"
; zweimal (der zweite Klick bestaetigt das Ueberschreiben), dann Spur um
; Spur bzw. 4 KB um 4 KB mit DWrite. DOS-Reihenfolge (.DSK/.DO, 2MG Format
; 0) wird beim Schreiben in ProDOS-Bloecke umsortiert. Esc bricht ab.
; ================================================================
DIKIND = 49
DI_W   = 240
DI_H   = 124
DI_LY  = WY+42                  ; Laufwerksliste
DI_BY  = WY+DI_H-20

; ---------- Einsprung aus dem Explorer: C=1 behandelt ----------
; srcpath = Datei (Hauptbank)
xf_di_try:
        lda #0
        STAL DIST
        jsr di_kind             ; Endung -> DIORD (0 ProDOS, 1 DOS, 2 2MG), C=1 keine
        bcc *+4
        clc
        rtl
        ldx #0                  ; Pfad merken
@c:     lda srcpath,x
        STALX DIPATH
        inx
        inx
        cpx #200
        bcc @c
        jsr di_open             ; oeffnen, Groesse pruefen, 2MG-Kopf
        bcc *+4
        clc
        rtl
        jsr di_devs             ; passende Laufwerke
        lda #DIKIND
        ldx #DI_W
        ldy #DI_H
        JSLF xf_x6open
        CALL redraw_win
        sec
        rtl

; Endung von srcpath: .PO/.2MG/.DSK/.DO. C=1 keine
di_kind:
        lda srcpath
        cmp #5
        bcc @no
        tax
        lda srcpath,x           ; letzte zwei Zeichen
        ora #$2020
        cmp #$6F70              ; "po"
        bne @1
        lda srcpath-1,x
        and #$00FF
        cmp #'.'
        bne @no
        lda #0
        bra @y
@1:     cmp #$6F64              ; "do"
        bne @2
        lda srcpath-1,x
        and #$00FF
        cmp #'.'
        bne @no
        lda #1
        bra @y
@2:     cmp #$6B73              ; "sk" (.dsk)
        bne @3
        lda srcpath-1,x
        and #$00FF
        ora #$0020
        cmp #'d'
        bne @no
        lda srcpath-2,x
        and #$00FF
        cmp #'.'
        bne @no
        lda #1
        bra @y
@3:     cmp #$676D              ; "mg" (.2mg)
        bne @no
        lda srcpath-1,x
        and #$00FF
        cmp #'2'
        bne @no
        lda srcpath-2,x
        and #$00FF
        cmp #'.'
        bne @no
        lda #2
@y:     STAL DIORD
        clc
        rts
@no:    sec
        rts

; Abbild oeffnen, Laenge -> Bloecke (280 oder 1600), Datenanfang DIOFF. C=1 nicht passend
di_open:
        lda #2
        STAL DIPB
        lda #DIPATH
        STAL DIPB+4
        jsr di_bank
        STAL DIPB+6
        lda #$2010
        jsr di_gsos
        bcc *+3
        rts
        LDAL DIPB+2
        STAL DIREF
        lda #2                  ; GetEOF
        STAL DIPB
        lda #$2019
        jsr di_gsos
        LDAL DIPB+4
        STAL DIEOF
        LDAL DIPB+6
        STAL DIEOF+2
        lda #0
        STAL DIOFF
        LDAL DIORD
        cmp #2
        bne @sz
        lda #64                 ; 2MG-Kopf lesen
        STAL DIN
        lda #DIHDR
        STAL DIBUF
        jsr di_bank
        STAL DIBUF+2
        jsr di_read
        bcs @bad
        LDAL DIHDR              ; "2IMG"
        cmp #$4932
        bne @bad
        LDAL DIHDR+12           ; Format 0 DOS, 1 ProDOS
        cmp #2
        bcs @bad
        STAL DIORD
        LDAL DIHDR+24           ; Datenanfang
        STAL DIOFF
        LDAL DIHDR+28           ; Datenlaenge
        STAL DIEOF
        LDAL DIHDR+30
        STAL DIEOF+2
@sz:    LDAL DIEOF+2            ; 143360 = $0002_3000, 819200 = $000C_8000
        cmp #2
        bne @s8
        LDAL DIEOF
        cmp #$3000
        bne @bad
        lda #280
        bra @ok
@s8:    cmp #$000C
        bne @bad
        LDAL DIEOF
        cmp #$8000
        bne @bad
        LDAL DIORD              ; 800 KB nur in ProDOS-Reihenfolge
        bne @bad
        lda #1600
@ok:    STAL DIBLK
        clc
        rts
@bad:   jsr di_close
        sec
        rts
di_close:
        LDAL DIREF
        beq @r
        STAL DIPB+2
        lda #1
        STAL DIPB
        lda #$2014
        jsr di_gsos
        lda #0
        STAL DIREF
@r:     rts

; Laufwerke: Wechselmedien mit DIBLK Bloecken, nicht das des Abbilds
di_devs:
        lda #0
        STAL DIND
        STAL DISEL
        lda #1                  ; Geraet des Abbilds (GetDevNumber des Volumes)
        STAL DIPB
        jsr di_vol
        lda #DIVOL
        STAL DIPB+2
        jsr di_bank
        STAL DIPB+4
        lda #$2020
        jsr di_gsos
        LDAL DIPB+6
        bcc *+5
        lda #0
        STAL DIMYD
        lda #1
        STAL DIDV
@d:     lda #8                  ; DInfo
        STAL DIPB
        LDAL DIDV
        STAL DIPB+2
        lda #DIDN
        STAL DIPB+4
        jsr di_bank
        STAL DIPB+6
        lda #34
        STAL DIDN
        lda #$202C
        jsr di_gsos
        bcs @e
        LDAL DIPB+8             ; Wechselmedium?
        and #$0004
        beq @n
        LDAL DIPB+12
        bne @n
        LDAL DIPB+10
        CMPL DIBLK
        bne @n
        LDAL DIDV
        CMPL DIMYD
        beq @n
        LDAL DIND               ; merken: Nummer und Name
        cmp #4
        bcs @n
        asl
        tax
        LDAL DIDV
        STALX DILIST
        LDAL DIND
        asl
        asl
        asl
        asl
        asl
        tax                     ; Name (32 Bytes je Eintrag)
        ldy #0
@nc:    phx
        tyx
        LDALX DIDN+2
        plx
        STALX DINAMES
        inx
        inx
        iny
        iny
        cpy #32
        bcc @nc
        INCL DIND
@n:     INCL DIDV
        LDAL DIDV
        cmp #32
        bcs *+5
        jmp @d
@e:     rts
; Volumename von DIPATH (bis zum zweiten ':') -> DIVOL
di_vol: ldx #1
@l:     txa
        CMPL DIPATH
        bcs @e
        LDALX DIPATH+2
        and #$00FF
        cmp #':'
        beq @e
        inx
        bra @l
@e:     txa
        STAL DIVOL
        tax
@c:     dex
        bmi @r
        LDALX DIPATH+2
        sep #$20
        STALX DIVOL+2
        rep #$20
        bra @c
@r:     rts

; ---------- Schreiben ----------
di_write:
        jsr di_hnew
        bcc *+5
        jmp @em
        LDAL DIOFF              ; an den Datenanfang
        STAL DIPB+6
        lda #0
        STAL DIPB+8
        STAL DIPB+4
        lda #3
        STAL DIPB
        LDAL DIREF
        STAL DIPB+2
        lda #$2016
        jsr di_gsos
        lda #0
        STAL DIDONE
        lda #3
        STAL DIST
@b:     LDAL DIDONE
        CMPL DIBLK
        bcc *+5
        jmp @ok
        jsr di_esc
        bcc @ne
        lda #6
        STAL DIST
        jmp @x
@ne:    LDAL DIHND              ; 4 KB lesen (nach +$1000 bei DOS-Reihenfolge)
        STAL DIBUF
        LDAL DIHND+2
        STAL DIBUF+2
        LDAL DIORD
        beq @rd
        LDAL DIHND
        clc
        adc #$1000
        STAL DIBUF
@rd:    lda #$1000
        STAL DIN
        jsr di_read
        bcc *+5
        jmp @er
        LDAL DIORD
        beq @wr
        jsr di_dos              ; Spur umsortieren
@wr:    lda #6                  ; DWrite 8 Bloecke
        STAL DIPB
        LDAL DISEL
        asl
        tax
        LDALX DILIST
        STAL DIPB+2
        LDAL DIHND
        STAL DIPB+4
        LDAL DIHND+2
        STAL DIPB+6
        lda #$1000
        STAL DIPB+8
        lda #0
        STAL DIPB+10
        LDAL DIDONE
        STAL DIPB+12
        lda #0
        STAL DIPB+14
        lda #512
        STAL DIPB+16
        lda #$2030
        jsr di_gsos
        bcs @ew
        LDAL DIDONE
        clc
        adc #8
        STAL DIDONE
        CALL redraw_win
        jmp @b
@ok:    lda #4                  ; fertig
        STAL DIST
        lda #3                  ; Tada
        JSLF xf_snd_fx
        bra @x
@er:    lda #7                  ; Lesefehler
        STAL DIST
        bra @x
@ew:    lda #5                  ; Schreibfehler (schreibgeschuetzt?)
        STAL DIST
@x:     jsr di_hfree
        CALL redraw_win
        rts
@em:    lda #7
        STAL DIST
        CALL redraw_win
        rts
; DOS-Spur (+$1000) -> ProDOS-Bloecke (+0): Block k = DOS-Sektoren p2d[2k], p2d[2k+1]
di_dos: jsr di_ptr
        ldx #0                  ; ProDOS-Sektor 0..15
@s:     phx
        LDALX di_p2d            ; DOS-Sektor
        and #$00FF
        xba                     ; * 256
        clc
        adc #$1000
        STAL DIT
        txa
        xba                     ; Ziel: Sektor * 256
        STAL DIT2
        ldy #0
@c:     phy
        tya
        clc
        ADCL DIT
        tay
        lda [PSRC],y
        STAL DIT3
        pla
        pha
        clc
        ADCL DIT2
        tay
        LDAL DIT3
        sta [PSRC],y
        ply
        iny
        iny
        cpy #256
        bcc @c
        plx
        inx
        cpx #16
        bcc @s
        rts
di_p2d: .byte 0,14,13,12,11,10,9,8,7,6,5,4,3,2,1,15

; DIN Bytes nach DIBUF (lang) lesen. C=1 Fehler
di_read:
        lda #4
        STAL DIPB
        LDAL DIREF
        STAL DIPB+2
        LDAL DIBUF
        STAL DIPB+4
        LDAL DIBUF+2
        STAL DIPB+6
        LDAL DIN
        STAL DIPB+8
        lda #0
        STAL DIPB+10
        lda #$2012
        jsr di_gsos
        bcs @r
        LDAL DIPB+12
        CMPL DIN
        bne @e
        clc
        rts
@e:     sec
@r:     rts

; ---------- Hilfen ----------
di_bank:
        phk
        phk
        pla
        and #$00FF
        rts
di_gsos:
        STAL DIGN
        jsr di_bank
        pha
        pea DIPB
        LDAL DIGN
        pha
        CALL bz_io              ; 2.2.7: Zugriff zaehlen (Sanduhr)
        jsl $E100B0
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        rts
di_esc:  pea $0000              ; Ergebnis
        pea $0028
        pea $0000
        lda EVPTR
        pha
        TOOL $0A06
        pla
        beq @n
        lda EVREC+2
        and #$007F
        cmp #$1B
        bne @n
        sec
        rts
@n:     clc
        rts
di_hnew:
        pha
        pha
        pea $0000
        pea $2000
        lda USERID
        pha
        pea $C010
        pea $0000
        pea $0000
        TOOL $0902
        pla
        STAL DIHD
        pla
        STAL DIHD+2
        bcs @e
        jsr di_ptr
        lda PSRC
        STAL DIHND
        lda PSRC+2
        STAL DIHND+2
        clc
        rts
@e:     sec
        rts
di_hfree:
        LDAL DIHD
        ORAL DIHD+2
        beq @r
        LDAL DIHD+2
        pha
        LDAL DIHD
        pha
        TOOL $1002
        lda #0
        STAL DIHD
        STAL DIHD+2
@r:     rts
di_ptr: LDAL DIHD
        sta PSRC
        LDAL DIHD+2
        sta PSRC+2
        ldy #2
        lda [PSRC],y
        tax
        lda [PSRC]
        sta PSRC
        stx PSRC+2
        rts

; ================= Fenster =================
xf_diw_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #DI_W-4
        sta RW
        lda #DI_H-16
        sta RH
        lda #GRAY
        jsr x7_fill
        jsr t7_clr              ; Abbild und Groesse
        lda #di_tsrc
        ldx #di_tsrc_en
        jsr t7_sl
        LDAL DIPATH             ; letzter Teil des Pfads
        tax
@f:     dex
        bmi @f0
        LDALX DIPATH+2
        and #$00FF
        cmp #':'
        bne @f
@f0:    inx
@fn:    txa
        CMPL DIPATH
        bcs @fe
        LDALX DIPATH+2
        jsr t7_ch
        inx
        bra @fn
@fe:    LDAL DIBLK
        cmp #280
        bne @k8
        lda #di_t140
        bra @kk
@k8:    lda #di_t800
@kk:    jsr t7_s
        lda #WX+6
        sta SX
        lda #WY+18
        sta SY
        jsr di_blk
        jsr t7_clr
        lda #di_tdev
        ldx #di_tdev_en
        jsr t7_sl
        lda #WX+6
        sta SX
        lda #WY+31
        sta SY
        jsr di_blk
        lda #WX+6               ; Liste
        sta RX
        lda #DI_LY
        sta RY
        lda #DI_W-12
        sta RW
        lda #4*10+4
        sta RH
        lda #WHITE
        jsr x7_fill
        lda #DKGRAY
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        lda #0
        STAL DII
@l:     LDAL DII
        CMPL DIND
        bcc *+5
        jmp @le
        ldx #10
        CALL gmul
        clc
        adc #DI_LY+2
        sta SY
        LDAL DII                ; Auswahl
        CMPL DISEL
        bne @ns
        lda #WX+8
        sta RX
        lda SY
        sta RY
        lda #DI_W-16
        sta RW
        lda #10
        sta RH
        lda #NAVY
        jsr x7_fill
@ns:    jsr t7_clr
        LDAL DII
        asl
        asl
        asl
        asl
        asl
        tax
        LDALX DINAMES
        and #$00FF
        STAL DIT
        ldy #0
@nc:    tya
        CMPL DIT
        bcs @nd
        phx
        phy
        txa
        clc
        adc 1,s
        tax
        LDALX DINAMES+2
        jsr t7_ch
        ply
        plx
        iny
        bra @nc
@nd:    lda #WX+10
        sta SX
        inc SY
        LDAL DII
        CMPL DISEL
        bne @cb
        lda #WHITE
        bra @cc
@cb:    lda #BLACK
@cc:    CALL setcolor
        jsr t7_draw
        INCL DII
        jmp @l
@le:    jsr t7_clr              ; Zustand
        LDAL DIND
        bne @st
        lda #di_tnone
        ldx #di_tnone_en
        jsr t7_sl
        bra @sd
@st:    LDAL DIST
        asl
        tax
        lda LANG
        beq @de
        LDALX di_ste
        bra @sm
@de:    LDALX di_stt
@sm:    jsr t7_s
        LDAL DIST
        cmp #3
        bne @sd
        LDAL DIDONE             ; Fortschritt: Bloecke
        jsr t7_num
        lda #'/'
        jsr t7_ch
        LDAL DIBLK
        jsr t7_num
@sd:    lda #WX+6
        sta SX
        lda #DI_BY-12
        sta SY
        LDAL DIST
        cmp #1                  ; Warnung und Fehler rot
        beq @red
        cmp #5
        bcs @red
        cmp #4
        bne @bk
        lda #GREEN
        bra @co
@red:   lda #7
        bra @co
@bk:    lda #BLACK
@co:    CALL setcolor
        jsr t7_draw
        lda #0                  ; Knoepfe
        STAL DII
@b:     LDAL DII
        cmp #2
        bcc *+5
        jmp @r
        ldx #96
        CALL gmul
        clc
        adc #WX+6
        sta RX
        lda #DI_BY
        sta RY
        lda #90
        sta RW
        lda #14
        sta RH
        lda #GRAY
        jsr x7_fill
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        CALL bevel
        jsr t7_clr
        LDAL DII
        asl
        tax
        lda LANG
        beq @bd
        LDALX di_bte
        bra @bs
@bd:    LDALX di_btt
@bs:    jsr t7_s
        lda RX
        clc
        adc #6
        sta SX
        lda #DI_BY+3
        sta SY
        jsr di_blk
        INCL DII
        jmp @b
@r:     rtl
di_blk: lda #BLACK
        CALL setcolor
        jmp t7_draw
di_stt: .addr di_s0, di_s1, di_s0, di_s3, di_s4, di_s5, di_s6, di_s7
di_ste: .addr di_s0_en, di_s1_en, di_s0_en, di_s3_en, di_s4_en, di_s5_en, di_s6_en, di_s7_en
di_btt: .addr di_tw, di_tc
di_bte: .addr di_tw_en, di_tc_en

xf_diw_click:
        CALL lmy
        STAL DIT
        cmp #DI_BY
        bcc @l
        CALL lmx                ; Knoepfe
        sec
        sbc #WX+6
        bcc @r
        ldx #96
        CALL gdiv
        cmp #2
        bcs @r
        cmp #1
        beq @close
        jsr di_go
        rtl
@close: jsr di_close
        CALL close_win
        CALL redraw_all
@r:     rtl
@l:     LDAL DIT                ; Laufwerk waehlen
        sec
        sbc #DI_LY+2
        bcc @r
        ldx #10
        CALL gdiv
        CMPL DIND
        bcs @r
        STAL DISEL
        lda #0
        STAL DIST
        CALL redraw_win
        rtl
xf_diw_key:
        lda EVREC+2
        and #$007F
        cmp #$1B
        bne @1
        jsr di_close
        CALL close_win
        CALL redraw_all
        rtl
@1:     cmp #$0D
        bne @r
        jsr di_go
@r:     rtl
; Schreiben: erst warnen, beim zweiten Mal wirklich
di_go:  LDAL DIND
        beq @r
        LDAL DIST
        cmp #1
        beq @w
        cmp #3
        beq @r
        lda #1                  ; Warnung
        STAL DIST
        CALL redraw_win
@r:     rts
@w:     jmp di_write
; Zahl A an T7 (wie in shk.inc)

; ---------- Variablen ----------
DIPATH: .res 262
DIVOL:  .res 40
DIDN:   .res 36
DINAMES: .res 4*32
DILIST: .res 8
DIHDR:  .res 64
DIPB:   .res 48
DIHD:   .res 4
DIHND:  .res 4
DIBUF:  .res 4
DIEOF:  .res 4
DIST:   .res 2                  ; 0 waehlen, 1 Warnung, 3 schreibt, 4 fertig, 5 Schreibfehler, 6 abgebrochen, 7 Lesefehler
DIORD:  .res 2
DIREF:  .res 2
DIOFF:  .res 2
DIBLK:  .res 2
DIND:   .res 2
DISEL:  .res 2
DIMYD:  .res 2
DIDV:   .res 2
DIDONE: .res 2
DIN:    .res 2
DII:    .res 2
DIT:    .res 2
DIT2:   .res 2
DIT3:   .res 2
DIGN:   .res 2
