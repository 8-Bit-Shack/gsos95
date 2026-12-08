; ================================================================
; GS/OS95: ScanDisk und Defragmentieren (Fensterart 32), Bank X5
; Liest bei ProDOS-Datentraegern die echte Belegungstabelle (Volume
; Bitmap) und zeigt sie als Raster. ScanDisk prueft Zelle fuer Zelle und
; vergleicht die freien Bloecke der Tabelle mit GS/OS. 2.1.82: R behebt
; gefundene Fehler (sdiag.inc, xf_sk_fix).
; Defragmentieren legt seit 2.1.82 zerstueckelte Dateien wirklich
; zusammen (df.inc).
; Andere Dateisysteme: Raster aus belegt/frei geschaetzt.
; ================================================================
SKKIND = 32
SK_W   = 268
SK_H   = 172
SK_NC  = 36                     ; Spalten
SK_NR  = 11                     ; Zeilen
SK_N   = SK_NC*SK_NR
SK_GX  = WX+8
SK_GY  = WY+33

; A = 1 ScanDisk, 2 Defragmentieren
sk_open:
        STAL SKM
        LDAL LWN
        bne @h
        jsr lw_scan
        LDAL LWN
        bne @h
        JSLF xf_lw_open
        rts
@h:        lda #SKKIND             ; schon offen: schliessen und neu
        jsr x5_find
        bcc @n
        CALL win_front
        CALL close_win
@n:     jsr lw_load
        jsr sk_read
        lda #0
        STAL SKREP
        STAL SKDR
        STAL SKST
        STAL SKP
        lda #SKKIND
        ldx #SK_W
        ldy #SK_H
        jmp x5_open

xf_sd_scan:
        jsr lw_scan
        lda #1
        jsr sk_open
        rtl
xf_sd_defrag:
        jsr lw_scan
        lda #2
        jsr sk_open
        rtl

sk_title:
        LDAL SKM
        cmp #2
        beq @d
        lda #sk_tsd
        ldx #sk_tsd
        bra @t
@d:     lda #sk_tdf
        ldx #sk_tdf_en
@t:     jsr t5_sl
        jmp lw_name

; ---------- Belegung lesen ----------
sk_read:
        lda #0
        STAL SKDONE
        ldx #0                  ; Zellen leeren
        lda #0
@c:     STALX SKU
        sep #$20
        STALX SKC
        rep #$20
        inx
        cpx #SK_N
        bcc @c
        ldx #SK_N
@c2:    STALX SKU
        inx
        cpx #2*SK_N
        bcc @c2
        lda #1
        STAL SKEST
        LDAL LWSEL
        jsr lw_rec
        LDAL LWQ
        tax
        LDALX LWFS
        cmp #1                  ; ProDOS?
        beq *+5
        jmp sk_est
        LDALX LWDV
        STAL SKPB+2
        lda #2                  ; Schluesselblock des Hauptverzeichnisses
        jsr sk_blk
        bcc *+5
        jmp sk_est
        jsr sk_bp
        ldy #4
        lda [LP2],y
        and #$00F0
        cmp #$00F0
        beq *+5
        jmp sk_est
        ldy #$27
        lda [LP2],y
        STAL SKBM               ; erster Block der Tabelle
        STAL SKBM0
        ldy #$29
        lda [LP2],y
        STAL SKTOT
        bne *+5
        jmp sk_est
        ; Bloecke je Zelle = ceil(gesamt / Zellen)
        ldx #SK_N
        CALL gdiv
        ldx GMR
        beq @e
        inc a
@e:     STAL SKBPC
        sta RH
        stz RW                  ; Bloecke in der aktuellen Zelle
        LDAL SKTOT
        sta RY                  ; noch zu lesen
        lda #0
        STAL SKFR               ; frei laut Tabelle
        ldx #0                  ; Zelle * 2
@blk:   phx
        LDAL SKBM
        jsr sk_blk
        plx
        bcc *+5
        jmp sk_est
        INCL SKBM
        jsr sk_bp
        ldy #0
@by:    lda [LP2],y
        and #$00FF
        sta RX
        lda #8
        sta RM8
@bit:   lda RX
        and #$0080
        beq @used
        INCL SKFR
        bra @nx
@used:  LDALX SKU
        inc a
        STALX SKU
@nx:    inc RW
        lda RW
        cmp RH
        bcc @sc
        stz RW
        inx
        inx
@sc:    dec RY
        beq @done
        asl RX
        dec RM8
        bne @bit
        iny
        cpy #512
        bcc @by
        bra @blk
@done:  lda #0
        STAL SKEST
        ; Zahl der Zellen und Groesse der letzten
        LDAL SKTOT
        dec a
        ldx RH
        CALL gdiv
        inc a
        STAL SKNC
        LDAL SKNC
        dec a
        ldx RH
        CALL gmul
        eor #$FFFF
        sec
        ADCL SKTOT
        STAL SKLS
        ; einordnen: 0 frei, 1 teils, 2 voll
        ldx #0
@k:     txa
        CMPL SKNC
        bcs @kx
        asl
        tay
        phx
        tyx
        LDALX SKU
        plx
        cmp #0
        beq @k0
        STAL SKT
        txa
        inc a
        CMPL SKNC
        bne @kf
        LDAL SKT                ; letzte Zelle
        CMPL SKLS
        bra @kc
@kf:    LDAL SKT
        cmp RH
@kc:    lda #1
        bcc @ks
        lda #2
@ks:    sep #$20
        STALX SKC
        rep #$20
@k0:    inx
        bra @k
@kx:    rts
RM8 = SY                        ; Bitzaehler (Direct Page, nur beim Lesen)

; geschaetztes Raster aus belegt/gesamt
sk_est: lda #1
        STAL SKEST
        lda #SK_N
        STAL SKNC
        LDAL LWU                ; Anteil wie bei der Torte (LWTH, 0..64)
        STAL X5A
        LDAL LWU+2
        STAL X5A+2
        LDAL LWT
        STAL X5B
        LDAL LWT+2
        STAL X5B+2
@sh:    LDAL X5B+2
        bne @dn
        LDAL X5B
        cmp #64
        bcc @ok
@dn:    LDAL X5B+2
        lsr
        STAL X5B+2
        LDAL X5B
        ror
        STAL X5B
        LDAL X5A+2
        lsr
        STAL X5A+2
        LDAL X5A
        ror
        STAL X5A
        bra @sh
@ok:    LDAL X5B
        bne @nz
        lda #0
        bra @uc
@nz:    LDAL X5A                ; belegte Zellen = u * N / t
        ldx #SK_N
        CALL gmul
        pha
        LDAL X5B
        tax
        pla
        CALL gdiv
@uc:    STAL SKUC
        ldx #0
@f:     txa
        CMPL SKUC
        lda #2
        bcc @s
        lda #0
@s:     sep #$20
        STALX SKC
        rep #$20
        inx
        cpx #SK_N
        bcc @f
        lda #1234               ; feste Folge: jedes Mal gleich
        STAL X5RS
        LDAL SKUC               ; Luecken: ein Viertel der belegten tauschen
        lsr
        lsr
        STAL SKI
@g:     LDAL SKI
        beq @gx
        LDAL SKUC
        jsr x5_rndn
        tax
        lda #1
        sep #$20
        STALX SKC
        rep #$20
        lda #SK_N
        jsr x5_rndn
        tax
        LDALX SKC
        and #$00FF
        bne @g2
        lda #2
        sep #$20
        STALX SKC
        rep #$20
@g2:    DECL SKI
        bra @g
@gx:    rts

; Block A lesen nach SKBUF. C=1 Fehler
sk_blk: STAL SKPB+12
        lda #0
        STAL SKPB+14
        STAL SKPB+10
        lda #6
        STAL SKPB
        lda #SKBUF
        STAL SKPB+4
        phk
        phk
        pla
        and #$00FF
        STAL SKPB+6
        lda #512
        STAL SKPB+8
        STAL SKPB+16
        lda #$202F              ; DRead
        ldx #SKPB
        jmp x5_gsos
sk_bp:  lda #SKBUF
        jmp x5_kb

; ---------- Zeichnen ----------
sk_draw:
        lda #SK_W
        ldx #SK_H
        jsr x5_bg
        jsr t5_clr
        LDAL SKM
        cmp #2
        beq @d
        lda #sk_hsd
        ldx #sk_hsd_en
        bra @h
@d:     lda #sk_hdf
        ldx #sk_hdf_en
@h:     jsr t5_sl
        jsr lw_name
        lda #WX+8
        sta SX
        lda #WY+19
        sta SY
        lda #BLACK
        CALL setcolor
        jsr t5_draw
        lda #SK_GX-2            ; Raster
        sta RX
        lda #SK_GY-2
        sta RY
        lda #SK_NC*7+3
        sta RW
        lda #SK_NR*7+3
        sta RH
        lda #WHITE
        jsr x5_fill
        jsr x5_sunk
        lda #0
        STAL SKI
@l:     LDAL SKI
        cmp #SK_N
        bcs @le
        lda #0
        jsr sk_cell
        INCL SKI
        bra @l
@le:    LDAL SKDONE
        beq @lg
        jsr sk_res
        bra @ne
@lg:    ; Legende
        lda #NAVY
        ldx #SK_GX
        ldy #0
        jsr sk_leg
        lda #TEAL
        ldx #SK_GX+56
        ldy #1
        jsr sk_leg
        lda #WHITE
        ldx #SK_GX+112
        ldy #2
        jsr sk_leg
        LDAL SKEST
        beq @ne
        lda #WX+180
        sta SX
        lda #SK_GY+SK_NR*7+3
        sta SY
        lda #sk_test
        ldx #sk_test_en
        jsr t5_at
@ne:    jsr sk_stat
        jsr sk_bar
        lda #0
@bl:    pha
        jsr sk_brect
        jsr t5_clr
        lda 1,s
        bne @b1
        lda #sk_tgo
        ldx #sk_tgo_en
        bra @b2
@b1:    lda #sk_tcl
        ldx #sk_tcl_en
@b2:    jsr t5_sl
        jsr x5_btn
        pla
        inc a
        cmp #2
        bcc @bl
        rts
; Legende: Farbe A, X-Lage X, Text Y (0 belegt, 1 teils, 2 frei)
sk_leg: pha
        phy
        stx RX
        lda #SK_GY+SK_NR*7+4
        sta RY
        lda #6
        sta RW
        sta RH
        lda 3,s
        jsr x5_fill
        lda #BLACK
        sta C1
        sta C2
        CALL bevel
        lda RX
        clc
        adc #9
        sta SX
        lda #SK_GY+SK_NR*7+3
        sta SY
        pla
        asl
        tax
        LDALX sk_legt
        pha
        LDALX sk_legte
        tax
        pla
        jsr t5_at
        pla
        rts
sk_legt:  .addr mo_leg1, mo_leg2, mo_leg3
sk_legte: .addr mo_leg1_en, mo_leg2_en, mo_leg3_en

; Zelle SKI zeichnen: A = 0 normal, 1 wird gelesen (gruen), 2 wird geschrieben (rot), 3 geprueft (gelb)
sk_cell:
        pha
        LDAL SKI
        ldx #SK_NC
        CALL gdiv
        pha                     ; Zeile
        lda GMR
        ldx #7
        CALL gmul
        clc
        adc #SK_GX
        sta RX
        pla
        ldx #7
        CALL gmul
        clc
        adc #SK_GY
        sta RY
        lda #6
        sta RW
        sta RH
        pla
        beq @n
        tax
        LDALX sk_hcol-1
        and #$00FF
        bra @f
@n:     LDAL SKI
        CMPL SKNC
        bcc @v
        lda #GRAY               ; ausserhalb des Datentraegers
        bra @f
@v:     tax
        LDALX SKC
        and #$00FF
        tax
        LDALX sk_ccol
        and #$00FF
@f:     jmp x5_fill
sk_ccol: .byte WHITE, TEAL, NAVY
sk_hcol: .byte 10, 7, YELLOW

; Statuszeile
sk_stat:
        lda #WX+6
        sta RX
        lda #SK_GY+SK_NR*7+14
        sta RY
        lda #SK_W-12
        sta RW
        lda #10
        sta RH
        lda #GRAY
        jsr x5_fill
        lda #WX+8
        sta SX
        lda #SK_GY+SK_NR*7+15
        sta SY
        jsr t5_clr
        LDAL SKST
        asl
        tax
        LDAL SKM
        cmp #2
        bne @s
        txa
        clc
        adc #10
        tax
@s:     phx
        jsr kf_stat             ; 2.1.82: Defragmentieren mit Ergebnis
        plx
        bcc @s0
        jmp @y
@s0:    lda LANG
        beq @de
        LDALX sk_stte
        bra @t
@de:    LDALX sk_stt
@t:     jsr t5_s
        LDAL SKST               ; laeuft: Zahl dazu
        cmp #1
        bne @x
        LDAL SKI
        inc a
        ldx #0
        jsr t5_num
        lda #'/'
        jsr t5_ch
        LDAL SKNC
        ldx #0
        jsr t5_num
@x:     LDAL SKST               ; fertig (ScanDisk): Vergleich mit GS/OS
        cmp #2
        beq *+5
        jmp @y
        LDAL SKDONE
        beq @v
        LDAL SKREP              ; 2.1.82: nach dem Reparieren
        beq @nrp
        jsr t5_clr
        LDAL SKWE
        beq @rok
        lda #sk_s9
        ldx #sk_s9_en
        jsr t5_sl
        jmp @y
@rok:   lda #sk_s7
        ldx #sk_s7_en
        jsr t5_sl
        LDAL SKFN
        ldx #0
        jsr t5_num
        lda #sk_s8
        ldx #sk_s8_en
        jsr t5_sl
        bra @y
@nrp:   jsr sk_nerr
        beq @y
        pha
        jsr t5_clr
        lda #sk_s5
        ldx #sk_s5_en
        jsr t5_sl
        pla
        ldx #0
        jsr t5_num
        lda #sk_s6
        ldx #sk_s6_en
        jsr t5_sl
        bra @y
@v:
        LDAL SKM
        cmp #1
        bne @y
        LDAL SKEST
        bne @y
        LDAL SKFR
        CMPL LWF
        beq @y
        jsr t5_clr
        lda #sk_tdif
        ldx #sk_tdif_en
        jsr t5_sl
        LDAL SKFR
        ldx #0
        jsr t5_num
        lda #'/'
        jsr t5_ch
        LDAL LWF
        ldx #0
        jsr t5_num
@y:     lda #BLACK
        CALL setcolor
        jmp t5_draw
sk_stt:  .addr sk_s0, sk_s1, sk_s2, sk_s3, sk_s4, sk_d0, sk_d1, sk_d2, sk_s3, sk_s4
sk_stte: .addr sk_s0_en, sk_s1_en, sk_s2_en, sk_s3_en, sk_s4_en, sk_d0_en, sk_d1_en, sk_d2_en, sk_s3_en, sk_s4_en

; Fortschrittsbalken (SKP 0..SK_W-16)
sk_bar: lda #WX+8
        sta RX
        lda #SK_GY+SK_NR*7+27
        sta RY
        lda #SK_W-16
        sta RW
        lda #10
        sta RH
        lda #WHITE
        jsr x5_fill
        jsr x5_sunk
        LDAL SKP
        beq @r
        sta RW
        lda #NAVY
        jsr x5_fill
@r:     rts
; SKP = SKI * (Breite) / SKNC
sk_prog:
        LDAL SKI
        ldx #SK_W-16
        CALL gmul
        pha
        LDAL SKNC
        tax
        pla
        CALL gdiv
        STAL SKP
        jmp sk_bar

sk_brect:
        asl
        tax
        LDALX sk_bx
        sta RX
        lda #64
        sta RW
        lda #WY+SK_H-19
        sta RY
        lda #14
        sta RH
        rts
sk_bx:  .word WX+SK_W-142, WX+SK_W-72

; ---------- Klick / Tasten ----------
sk_click:
        lda #0
@bl:    pha
        jsr sk_brect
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
        bne @c
        jmp sk_run
@c:     CALL close_win
        rts
sk_key: lda KEYC
        cmp #$1B
        beq @c
        cmp #$0D
        beq sk_run
        ora #$20
        cmp #'r'
        beq sk_fix
        rts
@c:     CALL close_win
        rts

; 2.1.82: R nach der Pruefung: gefundene Fehler beheben
sk_fix: LDAL SKM
        cmp #1
        bne @r
        LDAL SKST
        cmp #2
        bne @r
        LDAL SKDONE
        beq @r
        LDAL SKREP
        bne @r
        jsr sk_nerr
        beq @r
        lda #4
        STAL SKST
        jsr sk_stat
        JSLF xf_sk_fix
        lda #1
        STAL SKREP
        lda #2
        STAL SKST
        LDAL SKAB
        beq @e
        lda #0
        STAL SKAB
        STAL SKDONE
        lda #3
        STAL SKST
@e:     CALL redraw_win
@r:     rts

; ---------- Ablauf (Start) ----------
sk_run: lda #0
        STAL SKREP
        lda #1
        STAL SKST
        LDAL SKM
        cmp #2
        bne @sd
        jmp kf_run
@sd:    lda #0
        STAL SKI
@l:     LDAL SKI
        CMPL SKNC
        bcs @done
        lda #3                  ; geprueft: kurz gelb
        jsr sk_cell
        LDAL SKI
        and #$0003
        bne @n
        jsr sk_prog
        jsr sk_stat
        CALL waitvbl
        jsr x5_esc
        bcs @ab
@n:     lda #0
        jsr sk_cell
        INCL SKI
        bra @l
@done:  LDAL SKEST              ; echte Pruefung der Ordner und Dateien
        bne @fin
        lda #4
        STAL SKST
        jsr sk_stat
        jsr sk_chk
        LDAL SKAB
        bne @ab
@fin:   lda #SK_W-16
        STAL SKP
        lda #2
        STAL SKST
        bra @e
@ab:    lda #0
        STAL SKAB
        STAL SKDONE
        jsr sk_cell
        lda #3
        STAL SKST
@e:     CALL redraw_win
        rts

; 2.1.82: Defragmentieren mit Funktion (df.inc, X8): erst pruefen, nur
; bei fehlerfreiem ProDOS-Datentraeger Dateien zusammenlegen
kf_run: LDAL SKEST              ; nicht ProDOS
        beq @p
        lda #4
        bra @st
@p:     lda #4
        STAL SKST
        lda #0
        STAL SKDR
        jsr sk_stat
        jsr sk_chk
        LDAL SKAB
        bne @ab
        jsr sk_nerr
        ORAL SKUNK
        beq @go
        lda #3                  ; erst ScanDisk
        bra @st
@go:    lda #1
        STAL SKDR
        jsr sk_stat
        JSLF xf_df_run
        jsr lw_load             ; neue Belegung zeigen
        jsr sk_read
        LDAL DFERR
        bne @fe
        lda #2
        bra @st
@fe:    lda #5
@st:    STAL SKDR
        lda #SK_W-16
        STAL SKP
        lda #2
        STAL SKST
        bra @e
@ab:    lda #0
        STAL SKAB
        lda #3
        STAL SKST
@e:     CALL redraw_win
        rts
; Statuszeile beim Defragmentieren (SKDR 1-5) -> C=1 gezeichnet
kf_stat:
        LDAL SKM
        cmp #2
        bne @n
        LDAL SKDR
        beq @n
        dec a
        asl
        tax
        lda LANG
        beq @de
        LDALX kf_tte
        bra @t
@de:    LDALX kf_tt
@t:     jsr t5_s
        LDAL SKDR
        cmp #2
        bne @y
        LDAL DFMOV
        ldx #0
        jsr t5_num
        lda #sk_d4b
        ldx #sk_d4b_en
        jsr t5_sl
        LDAL DFSKP
        ldx #0
        jsr t5_num
        lda #sk_d4c
        ldx #sk_d4c_en
        jsr t5_sl
@y:     sec
        rts
@n:     clc
        rts
kf_tt:  .addr sk_d3, sk_d4, sk_d5, sk_d6, sk_d7
kf_tte: .addr sk_d3_en, sk_d4_en, sk_d5_en, sk_d6_en, sk_d7_en

sk_chk: JSLF xf_sk_chk
        rts

; ---------- Ergebnis zeichnen (ueber dem Raster) ----------
sk_res: lda #SK_GX-2
        sta RX
        lda #SK_GY-2
        sta RY
        lda #SK_NC*7+3
        sta RW
        lda #SK_NR*7+3
        sta RH
        lda #WHITE
        jsr x5_fill
        lda #0
        STAL SKK
@l:     LDAL SKK
        cmp #6
        bcc *+5
        jmp @r
        asl
        tax
        lda LANG
        beq @de
        LDALX sk_rte
        bra @t
@de:    LDALX sk_rt
@t:     pha
        jsr t5_clr
        pla
        jsr t5_s
        LDAL SKK
        asl
        tax
        LDALX sk_rv
        tax
        LDALX SKEL
        ldx #0
        jsr t5_num
        LDAL SKK                ; Zeile 1: dazu die Dateien
        bne @d
        lda #sk_r1b
        ldx #sk_r1b_en
        jsr t5_sl
        LDAL SKNF
        ldx #0
        jsr t5_num
        lda #sk_r1c
        ldx #sk_r1c_en
        jsr t5_sl
@d:     lda #SK_GX+2
        sta SX
        LDAL SKK
        ldx #12
        CALL gmul
        clc
        adc #SK_GY+3
        sta SY
        LDAL SKK                ; Fehlerzeilen mit Wert > 0 rot
        beq @k
        asl
        tax
        LDALX sk_rv
        tax
        LDALX SKEL
        beq @k
        lda #7
        bra @cs
@k:     lda #BLACK
@cs:    CALL setcolor
        jsr t5_draw
        INCL SKK
        jmp @l
@r:     rts
; Zeilentexte und Wert (Abstand zu SKEL)
sk_rt:  .addr sk_r1, sk_r2, sk_r3, sk_r4, sk_r5, sk_r6
sk_rte: .addr sk_r1_en, sk_r2_en, sk_r3_en, sk_r4_en, sk_r5_en, sk_r6_en
sk_rv:  .word SKND-SKEL, SKEL-SKEL, SKED-SKEL, SKEF-SKEL, SKEB-SKEL, SKEP-SKEL

; Fehler gesamt -> A
sk_nerr:
        clc
        LDAL SKEL
        ADCL SKED
        ADCL SKEF
        ADCL SKEB
        ADCL SKEP
        rts

x5_esc: pha
        pea $FFFF
        pea $0000
        lda EVPTR
        pha
        TOOL $0A06              ; GetNextEvent
        pla
        beq @no
        lda EVREC
        cmp #1
        beq @y
        cmp #3
        bne @no
        lda EVREC+2
        and #$00FF
        cmp #$1B
        bne @no
@y:     sec
        rts
@no:    clc
        rts

SKM:    .res 2                  ; 1 ScanDisk, 2 Defragmentieren
SKREP:  .res 2                  ; 2.1.82: repariert
SKDR:   .res 2                  ; 2.1.82: Defragmentieren 1 laeuft, 2 fertig, 3 erst pruefen, 4 nicht ProDOS, 5 Fehler
SKST:   .res 2                  ; 0 bereit, 1 laeuft, 2 fertig, 3 abgebrochen
SKEST:  .res 2                  ; 1 = geschaetzt
SKI:    .res 2
SKA:    .res 2
SKB:    .res 2
SKP:    .res 2
SKNC:   .res 2                  ; benutzte Zellen
SKUC:   .res 2
SKLS:   .res 2
SKBPC:  .res 2
SKBM:   .res 2
SKTOT:  .res 2
SKFR:   .res 2
SKT:    .res 2
SKPB:   .res 24                 ; DRead (pCount 6: transferCount bis +21)
SKC:    .res SK_N
SKU:    .res 2*SK_N
SKBUF:  .res 512
SKBM0:  .res 2                  ; erster Block der Belegungstabelle
SKAB:   .res 2
SKDONE: .res 2
SKEL:   .res 2                  ; Zaehler (zusammenhaengend)
SKED:   .res 2
SKEF:   .res 2
SKEB:   .res 2
SKEP:   .res 2
SKND:   .res 2
SKNF:   .res 2
SKEND:
