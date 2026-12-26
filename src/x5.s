; ================================================================
; GS/OS95: sechste Codebank (XCODE5, Segment 6 "CODE5")
; Enthaelt: FreeCell (29), Systemmonitor (30), Laufwerkseigenschaften (31),
; ScanDisk und Defragmentieren (32), "Programm reagiert nicht" (33),
; dazu E-Mail (POP3/SMTP) und Newsgroups (NNTP) fuer den Browser.
; Laeuft mit Datenbank = Hauptbank. Eigene Variablen liegen in dieser Bank
; und werden mit langen Adressen gelesen (Makros LDAL, STAL, ... in app.s).
; ================================================================
        .segment "XCODE5"
FARMODE .set 5

X5K0 = 29                       ; erste Fensterart dieser Bank

x5_kb:  sta LP2                 ; LP2 = A in dieser Bank
        phk
        phk
        pla
        and #$00FF
        sta LP2+2
        rts

; ---------- Einspruenge der Fensterarten ab 29 ----------
xf_x5_draw:
        lda WIN
        cmp #52                 ; ab 52: Bank X7 (fs.inc)
        bcc @x6
        JSLF xf_x7w_draw
        rtl
@x6:    cmp #38                 ; ab 38: Bank X6
        bcc @a
        JSLF xf_x6_draw
        rtl
@a:     sec
        sbc #X5K0
        asl
        tax
        jsr (x5_dtab,x)
        rtl
xf_x5_click:
        lda WIN
        cmp #52                 ; ab 52: Bank X7 (fs.inc)
        bcc @x6
        JSLF xf_x7w_click
        rtl
@x6:    cmp #38
        bcc @a
        JSLF xf_x6_click
        rtl
@a:     sec
        sbc #X5K0
        asl
        tax
        jsr (x5_ctab,x)
        rtl
xf_x5_key:
        lda WIN
        cmp #52                 ; ab 52: Bank X7 (fs.inc)
        bcc @x6
        JSLF xf_x7w_key
        rtl
@x6:    cmp #38
        bcc @a
        JSLF xf_x6_key
        rtl
@a:     sec
        sbc #X5K0
        asl
        tax
        jsr (x5_ktab,x)
        rtl
xf_x5_title:
        lda WIN
        cmp #52
        bcc @x6
        JSLF xf_x7w_title
        rtl
@x6:    cmp #38
        bcc @a
        JSLF xf_x6_title
        rtl
@a:     jsr t5_clr
        lda WIN
        sec
        sbc #X5K0
        asl
        tax
        jsr (x5_ttab,x)
        jsr t5_draw
        rtl
; jeder Durchlauf der Hauptschleife
xf_x5_frame:
        JSLF xf_ws_poll         ; Webserver (X6)
        JSLF xf_ch_poll         ; Chat (X6)
        JSLF xf_js_tick         ; Browser: Zeitgeber, Maus, Lauftext (X6)
        JSLF xf_mine_tick
        LDAL HMON               ; 2.1.83: HDMI-Anzeige (X8), nur wenn an
        beq @nh
        JSLF xf_hm_tick
@nh:    jsr g9_frame            ; 2.1.84: Lupe, Musik
        LDAL MRGO               ; E-Mail-Antwort: Editor oeffnen
        beq @r
        pha
        lda #0
        STAL MRGO
        pla
        cmp #2
        beq @np
        cmp #3
        bne *+6
        jsr mr_eadr
        rtl
        jsr mr_eopen
        rtl
@np:    jsr mr_npost
@r:     rtl
; jede Minute (ueber xf_cal_tick)
xf_x5_tick:
        jsr cr_tick
        JSLF xf_x6_tick
        rtl

x5_dtab: .addr x5g_draw, mo_draw, lw5_draw, sk5_draw, cr_draw, x5g_draw, pb_draw, x5g_draw, sf_draw
x5_ctab: .addr x5g_click, mo_click, lw5_click, sk5_click, cr_click, x5g_click, pb_click, x5g_click, sf_click
x5_ktab: .addr x5g_key, mo_key, lw5_key, sk5_key, cr_key, x5g_key, pb_key, x5g_key, sf_key
x5_ttab: .addr x5g_title, mo_title, lw5_title, sk5_title, cr_title, x5g_title, pb_title, x5g_title, sf_title
; 2.1.85: FreeCell, Herz, Spider liegen in Bank X9 (Flipper seit 2.1.86 wieder hier)
x5g_draw:  JSLF xf_x9g_draw
        rts
x5g_click: JSLF xf_x9g_click
        rts
x5g_key:   JSLF xf_x9g_key
        rts
x5g_title: JSLF xf_x9g_title
        rts

; ---------- GS/OS-Aufruf: A = Nummer, X = Parameterblock in dieser Bank ----------
x5_gsos:
        STAL X5N
        phk
        phk
        pla
        and #$00FF
        pha
        phx
        LDAL X5N
        pha
        CALL bz_io              ; 2.2.7: Zugriff zaehlen (Sanduhr)
        jsl $E100B0
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        rts

; ---------- Textpuffer T5 (Laengenbyte + Zeichen) ----------
t5_clr: lda #0
        sep #$20
        STAL T5
        rep #$20
        rts
t5_ch:  phx
        and #$00FF
        pha
        LDAL T5
        and #$00FF
        cmp #96
        bcs @x
        inc a
        sep #$20
        STAL T5
        rep #$20
        tax
        pla
        sep #$20
        STALX T5
        rep #$20
        plx
        rts
@x:     pla
        plx
        rts
; Text A (Laengenbyte + Zeichen, diese Bank) anhaengen
t5_s:   phx
        phy
        jsr x5_kb
        lda [LP2]
        and #$00FF
        STAL X5SN
        ldy #1
@l:     tya
        dec a
        CMPL X5SN
        bcs @e
        lda [LP2],y
        jsr t5_ch
        iny
        bra @l
@e:     ply
        plx
        rts
; Deutsch A / Englisch X
t5_sl:  ldy LANG
        beq @d
        txa
@d:     jmp t5_s
; Zahl A (16 Bit) mit mindestens X Stellen
t5_num: pha
        txa
        STAL X5ND
        pla
        ldx #0
@d:     phx
        ldx #10
        CALL gdiv
        plx
        lda GMR
        pha
        inx
        lda GMC
        bne @d
@z:     txa
        CMPL X5ND
        bcs @o
        lda #0
        pha
        inx
        bra @z
@o:     pla
        clc
        adc #'0'
        jsr t5_ch
        dex
        bne @o
        rts
; Zahl A mit Tausenderpunkt (Deutsch) bzw. Komma (Englisch)
t5_numt:
        cmp #1000
        bcs @g
        ldx #0
        jmp t5_num
@g:     ldx #1000
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #0
        jsr t5_num
        lda #'.'
        ldx LANG
        beq @p
        lda #','
@p:     jsr t5_ch
        pla
        ldx #3
        jmp t5_num
t5_draw:
        lda #T5
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_s2
        rts
t5_wid: lda #T5
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        JSLF xf_ui_w2
        rts
; Puffer zentriert um X-Mitte A
t5_ctr: pha
        jsr t5_wid
        lsr
        eor #$FFFF
        sec
        adc 1,s
        sta SX
        pla
        jmp t5_draw
; Text A/X (Deutsch/Englisch) an SX = X5TX, SY = Y in Farbe BLACK
t5_at:  pha
        phx
        jsr t5_clr
        plx
        pla
        jsr t5_sl
        lda #BLACK
        CALL setcolor
        jmp t5_draw

; ---------- Zeichnen ----------
; Rechteck RX.. in Farbe A
x5_fill:
        CALL setcolor
        CALL fillrect
        rts
; Knopf an RX.. : A = 0 oben, 1 gedrueckt
x5_bev: pha
        lda #GRAY
        CALL setcolor
        CALL fillrect
        pla
        bne @dn
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        bra @b
@dn:    lda #BLACK
        sta C1
        lda #WHITE
        sta C2
@b:     CALL bevel
        rts
; Knopf mit Aufschrift T5 an RX..
x5_btn: lda #0
        jsr x5_bev
        lda RY
        clc
        adc #3
        sta SY
        lda RW
        lsr
        clc
        adc RX
        pha
        lda #BLACK
        CALL setcolor
        pla
        jmp t5_ctr
; eingelassener Rahmen um RX..
x5_sunk:
        lda #DKGRAY
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        rts
; Kaestchen an RX/RY (9x9), A = 1 angekreuzt
x5_chk: pha
        lda #9
        sta RW
        sta RH
        lda #WHITE
        jsr x5_fill
        jsr x5_sunk
        pla
        beq @r
        lda #BLACK
        CALL setcolor
        lda RX                  ; Haken aus kurzen Strichen
        clc
        adc #2
        sta RX
        lda RY
        clc
        adc #4
        sta RY
        lda #2
        sta RW
        lda #2
        sta RH
        CALL fillrect
        inc RX
        inc RX
        inc RY
        CALL fillrect
        inc RX
        inc RX
        dec RY
        dec RY
        CALL fillrect
        inc RX
        dec RY
        CALL fillrect
@r:     rts
; Fensterhintergrund grau: A = Breite, X = Hoehe des Fensters
x5_bg:  sec
        sbc #4
        sta RW
        txa
        sec
        sbc #17
        sta RH
        lda #WX+2
        sta RX
        lda #WY+15
        sta RY
        lda #GRAY
        jmp x5_fill

; ---------- Fenster ----------
; Fenster der Art A vorhanden? C=1, A = Nummer
x5_find:
        STAL X5FK
        lda #0
        STAL X5FI
@l:     LDAL X5FI
        cmp NWIN
        bcs @no
        CALL recaddr
        sta PB
        lda (PB)
        CMPL X5FK
        beq @y
        INCL X5FI
        bra @l
@y:     LDAL X5FI
        sec
        rts
@no:    clc
        rts
; Fenster Art A, Breite X, Hoehe Y oeffnen (oder nach vorn holen), mittig
x5_open:
        STAL X5FK
        txa
        STAL X5W
        tya
        STAL X5H
        LDAL X5FK
        jsr x5_find
        bcc @new
        pha
        CALL win_unmin
        pla
        CALL win_front
        CALL redraw_all
        clc
        rts
@new:   LDAL X5FK
        CALL win_open
        bcc @o
        lda #8
        CALL show_msg_nr
        CALL redraw_all
        sec
        rts
@o:     lda NWIN
        dec a
        CALL recaddr
        sta PB
        lda #320
        sec
        SBCL X5W
        lsr
        ldy #R_X
        sta (PB),y
        lda #186                ; ueber der Taskleiste mittig
        sec
        SBCL X5H
        bpl @y0
        lda #0
@y0:    lsr
@y:     ldy #R_Y
        sta (PB),y
        LDAL X5W
        ldy #R_W
        sta (PB),y
        LDAL X5H
        ldy #R_H
        sta (PB),y
        lda NWIN
        dec a
        CALL win_load
        CALL redraw_all
        clc
        rts
x5_close:
        CALL close_win
        rts

; ---------- Zufall (Xorshift, 16 Bit) ----------
x5_rnd: LDAL X5RS
        bne @g
        lda $E0C02E             ; Startwert: Bildzeile
        eor #$5A3C
        ora #1
@g:     pha
        asl
        asl
        asl
        asl
        asl
        asl
        asl
        eor 1,s
        sta 1,s
        xba
        and #$00FF
        lsr
        eor 1,s
        sta 1,s
        xba
        and #$FF00
        eor 1,s
        STAL X5RS
        ply
        rts
; Zufallszahl 0..A-1
x5_rndn:
        pha
        jsr x5_rnd
        plx
        CALL gdiv
        lda GMR
        rts

        .include "x5str.inc"
        .include "mon.inc"
        .include "acc.inc"
        .include "dskst.inc"
        .include "g9.inc"
        .include "st.inc"
        .include "lg.inc"
        .include "cmp.inc"              ; 2.1.90: Dateien vergleichen
        .include "zt.inc"
        .include "lu.inc"
        .include "ds.inc"
        .include "crash.inc"
        .include "x5net.inc"
        .include "x5mail.inc"
        .include "x5ftp.inc"
        .include "x5reply.inc"
        .include "sf.inc"
        .include "pb.inc"

; ---------- Variablen dieser Bank ----------
X5N:    .res 2
X5SN:   .res 2
X5ND:   .res 2
X5FK:   .res 2
X5FI:   .res 2
X5W:    .res 2
X5H:    .res 2
X5RS:   .res 2
T5:     .res 100

FARMODE .set 0
        .segment "CODE"
