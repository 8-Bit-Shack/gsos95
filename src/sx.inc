; ================================================================
; GS/OS95: ShrinkIt-Archive entpacken (NuFX: .shk, .sdk, .bxy), Bank X6
; Doppelklick im Explorer (docs.s open_doc -> xf_sx_try). Erkennt das Archiv
; am Inhalt ("NuFile" am Anfang oder hinter einem Binary-II-Kopf), legt
; neben dem Archiv einen Ordner mit seinem Namen an und entpackt dorthin:
; Datenzweig, Ressourcenzweig (erweiterte Datei), Unterordner, Dateityp und
; Hilfstyp, Diskimages als NAME.PO. Formate: unkomprimiert, LZW/1, LZW/2
; (nach NufxLib Lzw.c). Squeeze und Unix-compress werden uebersprungen.
; Fenster "Entpacken" (Art 42) zeigt den Fortschritt; danach oeffnet eine
; Taste oder ein Klick den neuen Ordner. Esc bricht ab.
; Speicher: ein Griff von 40 KB (Tabelle, Stapel, Puffer), Zugriff ueber
; [PSRC],y (nach jedem Neuzeichnen neu setzen: sx_ptr).
; ================================================================
SXKIND = 42
SX_W   = 232
SX_H   = 74
HPF    = $0000                  ; Vorgaenger je Code (Wort, Code*2)
HCH    = $2000                  ; Zeichen je Code
HSK    = $3000                  ; Stapel (4 KB)
HLO    = $4000                  ; LZW-Ausgabe (4 KB + Reserve)
HRO    = $5100                  ; RLE-Ausgabe
HIN    = $6200                  ; Eingabepuffer
HINSZ  = $4000
HSIZE  = HIN+HINSZ+$40

; ---------- Einsprung: C=1 behandelt (Archiv), C=0 kein Archiv ----------
xf_sx_try:
        CALL entry_path         ; srcpath = Datei
        JSLF xf_di_try          ; Diskettenabbild? (Bank X7)
        bcc *+3
        rtl
        JSLF xf_mp_try          ; Klang (WAV, $D8)? (Bank X7)
        bcc *+3
        rtl
        lda #0
        STAL QXOR
        STAL QXHND
        STAL QXHND+2
        lda #srcpath            ; Archiv oeffnen (Pfad in der Hauptbank)
        STAL QXOA+4
        lda MYBANK
        STAL QXOA+6
        lda #$2010
        ldx #QXOA
        jsr x6_gsos
        bcc *+4
        clc
        rtl
        LDAL QXOA+2
        STAL QXRF0
        jsr sx_x6buf            ; die ersten 180 Bytes
        lda #QXHB
        STAL QXRD+4
        lda #180
        jsr sx_rdin
        STAL QXHN
        lda #0
        STAL QXOFF
        jsr sx_sig
        bcs @arc
        LDAL QXHB               ; Binary II: $0A $47 $4C, NuFX dahinter
        cmp #$470A
        bne @no
        LDAL QXHB+2
        and #$00FF
        cmp #$4C
        bne @no
        lda #128
        STAL QXOFF
        jsr sx_sig
        bcs @arc
@no:    jsr sx_cla
        clc
        rtl
@arc:   jsr sx_run
        sec
        rtl

; "NuFile" ab QXHB+QXOFF? C=1 ja
sx_sig: LDAL QXOFF
        clc
        adc #48
        CMPL QXHN
        beq @g
        bcs @n
@g:     LDAL QXOFF
        tax
        LDALX QXHB
        cmp #$F54E
        bne @n
        LDALX QXHB+2
        cmp #$E946
        bne @n
        LDALX QXHB+4
        cmp #$E56C
        bne @n
        LDALX QXHB+8
        STAL QXNREC
        sec
        rts
@n:     clc
        rts

; Puffer QXRD+4 in dieser Bank
sx_x6buf:
        phk
        phk
        pla
        and #$00FF
        STAL QXRD+6
        rts

; Archiv: A Bytes nach QXRD+4.. lesen -> A = gelesen (0 bei Fehler)
sx_rdin:
        STAL QXRD+8
        lda #0
        STAL QXRD+10
        STAL QXRD+12
        LDAL QXRF0
        STAL QXRD+2
        lda #4
        STAL QXRD
        lda #$2012
        ldx #QXRD
        jsr x6_gsos
        LDAL QXRD+12
        rts
; Archiv: Lesemarke auf QXM (32 Bit)
sx_mark:
        LDAL QXRF0
        STAL QXSM+2
        lda #3
        STAL QXSM
        lda #0
        STAL QXSM+4
        LDAL QXM
        STAL QXSM+6
        LDAL QXM+2
        STAL QXSM+8
        lda #$2016
        ldx #QXSM
        jmp x6_gsos
sx_cla: LDAL QXRF0              ; Archiv schliessen
        STAL QXCL+2
        lda #1
        STAL QXCL
        lda #$2014
        ldx #QXCL
        jmp x6_gsos
sx_clo: LDAL QXOR               ; Ausgabedatei schliessen
        beq @r
        STAL QXCL+2
        lda #1
        STAL QXCL
        lda #$2014
        ldx #QXCL
        jsr x6_gsos
        lda #0
        STAL QXOR
@r:     rts

; Griff -> PSRC
sx_ptr: LDAL QXB
        sta PSRC
        LDAL QXB+2
        sta PSRC+2
        rts

; ---------- Ablauf ----------
sx_run: lda #0
        STAL QXFP
        STAL QXLS
        STAL QXPOS
        STAL QXPOS+2
        STAL QXGE+4
        STAL QXGE+6
        STAL QXCNT
        STAL QXSKP
        STAL QXST
        STAL QXERR
        STAL QXNL
        jsr sx_dir              ; Zielordner (QXDIR) und Name des Archivs (QXAN)
        bcc @d
        lda #3
        STAL QXERR
        jmp @show
@d:     pha                     ; 40 KB Arbeitsspeicher
        pha
        pea 0
        pea HSIZE
        lda USERID
        pha
        pea $C010
        pea 0
        pea 0
        TOOL $0902
        pla
        STAL QXHND
        pla
        STAL QXHND+2
        bcc @h
        lda #0
        STAL QXHND
        STAL QXHND+2
        lda #2
        STAL QXERR
        bra @show
@h:     LDAL QXHND              ; Zeiger aus dem Griff
        sta PSRC
        LDAL QXHND+2
        sta PSRC+2
        lda [PSRC]
        STAL QXB
        ldy #2
        lda [PSRC],y
        and #$00FF
        STAL QXB+2
        lda #2                  ; Laenge des Archivs (Fortschritt)
        STAL QXGE
        LDAL QXRF0
        STAL QXGE+2
        lda #$2019
        ldx #QXGE
        jsr x6_gsos
@show:  lda #SXKIND
        ldx #SX_W
        ldy #SX_H
        jsr x6_open
        LDAL QXERR
        bne @fin
        jsr sx_all
@fin:   jsr sx_clo
        jsr sx_cla
        LDAL QXHND
        ORAL QXHND+2
        beq @nh
        LDAL QXHND+2            ; DisposeHandle
        pha
        LDAL QXHND
        pha
        TOOL $1002
@nh:    lda #1
        STAL QXST               ; fertig
        CALL redraw_win
        rts

; alle Eintraege
sx_all: LDAL QXOFF
        clc
        adc #48
        STAL QXPOS
        lda #0
        STAL QXPOS+2
        STAL QXRI
@r:     LDAL QXRI
        CMPL QXNREC
        bcs @e
        jsr sx_esc
        bcc @g
        lda #4
        STAL QXERR
        rts
@g:     jsr sx_rec
        bcc @n
        lda #5                  ; Archiv beschaedigt
        STAL QXERR
        rts
@n:     INCL QXRI
        bra @r
@e:     rts

; Esc gedrueckt? C=1 ja
sx_esc: sep #$20
        lda f:$E0C000
        bpl @n
        cmp #$9B
        bne @n
        sta f:$E0C010
        rep #$20
        sec
        rts
@n:     rep #$20
        clc
        rts

; ---------- Ein Eintrag ab QXPOS. C=1: Archiv kaputt ----------
sx_rec: LDAL QXPOS
        STAL QXM
        LDAL QXPOS+2
        STAL QXM+2
        jsr sx_mark
        bcc *+3
        rts
        jsr sx_hrd              ; Kopf nach HIN (4 KB)
        lda #$1000
        jsr sx_rdbuf
        cmp #56
        bcs *+4
        sec
        rts
        jsr sx_ptr
        ldy #HIN                ; "NuFX" = 4E F5 46 D8
        lda [PSRC],y
        cmp #$F54E
        beq *+5
        jmp @bad
        ldy #HIN+2
        lda [PSRC],y
        cmp #$D846
        beq *+5
        jmp @bad
        ldy #HIN+6
        lda [PSRC],y
        STAL QXATT
        ldy #HIN+10
        lda [PSRC],y
        STAL QXNTH
        cmp #17
        bcs @bad
        ldy #HIN+16
        lda [PSRC],y
        and #$00FF
        bne @sp
        lda #':'
@sp:    STAL QXSEP
        ldy #HIN+18
        lda [PSRC],y
        and #$00FF
        STAL QXACC
        ldy #HIN+22
        lda [PSRC],y
        and #$00FF
        STAL QXTYP
        ldy #HIN+26
        lda [PSRC],y
        STAL QXAUX
        STAL QXBLK
        ldy #HIN+30
        lda [PSRC],y
        STAL QXSTO
        LDAL QXATT              ; Namenslaenge bei Attribute-2
        dec a
        dec a
        cmp #$0E00
        bcs @bad
        clc
        adc #HIN
        tay
        lda [PSRC],y
        cmp #$0200
        bcs @bad
        STAL QXT                ; alter Name (Version 0)
        iny
        iny
        tya
        STAL QXTH               ; Zeiger auf den Namen
        clc
        ADCL QXT
        STAL QXTO               ; dahinter die Threads
        LDAL QXNTH
        asl
        asl
        asl
        asl
        clc
        ADCL QXTO
        cmp #HIN+$1000
        bcc @ok
@bad:   sec
        rts
@ok:    sec                     ; Daten ab QXPOS + (Threads-Ende - HIN)
        sbc #HIN
        clc
        ADCL QXPOS
        STAL QXD
        LDAL QXPOS+2
        adc #0
        STAL QXD+2
        LDAL QXT                ; alter Name -> QXNM
        cmp #200
        bcc @o1
        lda #200
@o1:    STAL QXNL
        ldx #0
@o2:    txa
        CMPL QXNL
        bcs @o3
        LDAL QXTH
        STAL QXT2
        phx
        txa
        clc
        ADCL QXT2
        tay
        lda [PSRC],y
        plx
        sep #$20
        STALX QXNM
        rep #$20
        inx
        bra @o2
@o3:    ldx #0                  ; Threads in diese Bank kopieren
        LDAL QXTO
        tay
@tc:    lda [PSRC],y
        STALX QXTB
        iny
        iny
        inx
        inx
        cpx #16*16
        bcc @tc
        jsr sx_scan             ; Lagen, Name, Arten
        jsr sx_name             ; Name aus dem Thread (wenn da)
        jsr sx_file             ; anlegen und entpacken
        LDAL QXD                ; naechster Eintrag hinter allen Daten
        STAL QXPOS
        LDAL QXD+2
        STAL QXPOS+2
        clc
        rts

; Threads durchgehen: Lage je Thread (QXTP, 32 Bit), QXD danach = Ende
; QXFN = Namens-Thread (+1, 0 keiner), QXHR = Ressourcenzweig da, QXHD = Diskimage
sx_scan:
        lda #0
        STAL QXFN
        STAL QXHR
        STAL QXHD
        STAL QXHF
        ldx #0
@l:     txa
        lsr
        lsr
        lsr
        lsr
        CMPL QXNTH
        bcs @e
        txa                     ; Lage merken (je Thread 4 Bytes)
        lsr
        lsr
        tay
        phx
        tyx
        LDAL QXD
        STALX QXTP
        LDAL QXD+2
        STALX QXTP+2
        plx
        LDALX QXTB              ; Klasse
        cmp #3
        bne @c2
        txa                     ; Namens-Thread
        lsr
        lsr
        lsr
        lsr
        inc a
        STAL QXFN
        bra @nx
@c2:    cmp #2
        bne @nx
        LDALX QXTB+4            ; Art
        cmp #2
        bne @c3
        lda #1
        STAL QXHR
        bra @nx
@c3:    cmp #1
        bne @c4
        lda #1
        STAL QXHD
        bra @nx
@c4:    cmp #0
        bne @nx
        lda #1
        STAL QXHF
@nx:    LDALX QXTB+12           ; komprimierte Laenge addieren
        clc
        ADCL QXD
        STAL QXD
        LDALX QXTB+14
        ADCL QXD+2
        STAL QXD+2
        txa
        clc
        adc #16
        tax
        jmp @l
@e:     rts

; Name aus dem Namens-Thread nach QXNM
sx_name:
        LDAL QXFN
        bne @g
        rts
@g:     dec a
        asl
        asl
        asl
        asl
        tax
        LDALX QXTB+8            ; Laenge des Namens
        cmp #200
        bcc @k
        lda #200
@k:     STAL QXNL
        LDAL QXFN
        dec a
        asl
        asl
        tax
        LDALX QXTP
        STAL QXM
        LDALX QXTP+2
        STAL QXM+2
        jsr sx_mark
        jsr sx_x6buf
        lda #QXNM
        STAL QXRD+4
        LDAL QXNL
        beq @r
        jsr sx_rdin
        STAL QXNL
@r:     rts

; Puffer QXRD+4 = HIN im Griff
sx_hrd: LDAL QXB
        clc
        adc #HIN
        STAL QXRD+4
        LDAL QXB+2
        adc #0
        STAL QXRD+6
        rts
; A Bytes ins HIN lesen -> A = gelesen
sx_rdbuf:
        jmp sx_rdin

; ---------- Pfad bauen, Datei anlegen, Zweige entpacken ----------
sx_file:
        jsr sx_path             ; QXFP (legt Unterordner an), QXLN = letzter Teil
        bcc *+3
        rts
        LDAL QXHF               ; Ordner-Eintrag ohne Daten?
        ORAL QXHR
        ORAL QXHD
        bne @dat
        LDAL QXTYP
        cmp #$0F
        bne @dat
        lda #$0F
        STAL QXCR+8
        lda #$0D
        jsr sx_mk
        rts
@dat:   LDAL QXHD               ; Diskimage: NAME.PO, Typ BIN
        beq @f
        jsr sx_po
        lda #$06
        STAL QXCR+8
        lda #0
        STAL QXAUX
        lda #1
        jsr sx_mk
        bcs @r
        lda #1
        bra @x
@f:     LDAL QXTYP
        STAL QXCR+8
        LDAL QXHR
        beq @s1
        lda #5                  ; mit Ressourcenzweig: erweiterte Datei
        bra @s
@s1:    lda #1
@s:     jsr sx_mk
        bcs @r
        lda #0                  ; Datenzweig
@x:     jsr sx_fork
        LDAL QXHR
        beq @c
        lda #2                  ; Ressourcenzweig
        jsr sx_fork
@c:     INCL QXCNT
        CALL redraw_win
@r:     rts

; Datei/Ordner QXFP anlegen: A = Speicherart, Typ in QXCR+8. C=1 Fehler
sx_mk:  STAL QXCR+14
        lda #7
        STAL QXCR
        jsr sx_fpp
        STAL QXCR+2
        txa
        STAL QXCR+4
        LDAL QXACC
        bne @a
        lda #$C3
@a:     STAL QXCR+6
        LDAL QXAUX
        STAL QXCR+10
        lda #0
        STAL QXCR+12
        STAL QXCR+16
        STAL QXCR+18
        STAL QXCR+20
        STAL QXCR+22
        lda #$2001
        ldx #QXCR
        jsr x6_gsos
        bcc @r
        cmp #$47                ; schon da
        bne @e
        LDAL QXCR+14
        cmp #$0D
        beq @ok                 ; Ordner gibt es schon: gut
        lda #1                  ; Datei: loeschen und neu
        STAL QXDS
        jsr sx_fpp
        STAL QXDS+2
        txa
        STAL QXDS+4
        lda #$2002
        ldx #QXDS
        jsr x6_gsos
        bcs @e
        lda #$2001
        ldx #QXCR
        jsr x6_gsos
        bcc @r
@e:     INCL QXSKP
        sec
        rts
@ok:    clc
@r:     rts
; Zeiger auf QXFP: A = Adresse, X = Bank
sx_fpp: phk
        phk
        pla
        and #$00FF
        tax
        lda #QXFP
        rts

; Thread-Art A (0 Daten, 1 Diskimage, 2 Ressourcen) entpacken
sx_fork:
        STAL QXK
        ldx #0                  ; Thread suchen
@l:     txa
        lsr
        lsr
        lsr
        lsr
        CMPL QXNTH
        bcc *+3
        rts
        LDALX QXTB
        cmp #2
        bne @n
        LDALX QXTB+4
        CMPL QXK
        beq @f
@n:     txa
        clc
        adc #16
        tax
        bra @l
@f:     txa
        STAL QXTI
        lsr
        lsr
        tax
        LDALX QXTP
        STAL QXM
        LDALX QXTP+2
        STAL QXM+2
        LDAL QXTI
        tax
        LDALX QXTB+2            ; Format
        STAL QXFMT
        LDALX QXTB+8            ; Laenge entpackt
        STAL QXU
        LDALX QXTB+10
        STAL QXU+2
        LDALX QXTB+12           ; Laenge gepackt
        STAL QXC
        LDALX QXTB+14
        STAL QXC+2
        LDAL QXK
        cmp #1
        bne @o
        LDAL QXBLK              ; Diskimage: Bloecke * 512
        xba
        and #$FF00
        asl
        STAL QXU
        LDAL QXBLK
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        STAL QXU+2
@o:     lda #4                  ; Ausgabe oeffnen (Zweig)
        STAL QXOO
        jsr sx_fpp
        STAL QXOO+4
        txa
        STAL QXOO+6
        lda #2
        STAL QXOO+8
        lda #0
        LDAL QXK
        cmp #2
        bne @d
        lda #1
        bra @d1
@d:     lda #0
@d1:    STAL QXOO+10
        lda #$2010
        ldx #QXOO
        jsr x6_gsos
        bcc @op
        INCL QXSKP
        rts
@op:    LDAL QXOO+2
        STAL QXOR
        LDAL QXFMT
        beq @raw
        cmp #2
        beq @lz
        cmp #3
        beq @lz
        INCL QXSKP              ; Squeeze, compress: nicht unterstuetzt
        jmp sx_clo
@raw:   jsr sx_raw
        bra @cl
@lz:    jsr sx_lzw
@cl:    bcc @k
        INCL QXSKP
@k:     jmp sx_clo

; ---------- Unkomprimiert: QXU Bytes ab QXM kopieren ----------
sx_raw: jsr sx_mark
@l:     LDAL QXU
        ORAL QXU+2
        bne @g
        clc
        rts
@g:     jsr sx_hrd
        lda #HINSZ
        LDAL QXU+2
        bne @big
        LDAL QXU
        cmp #HINSZ
        bcc @n
@big:   lda #HINSZ
@n:     jsr sx_rdin
        cmp #0
        bne @w
        sec
        rts
@w:     STAL QXWN
        lda #HIN
        jsr sx_wr
        bcc *+3
        rts
        LDAL QXU
        sec
        SBCL QXWN
        STAL QXU
        LDAL QXU+2
        sbc #0
        STAL QXU+2
        bra @l

; QXWN Bytes ab Griff+A in die Ausgabe schreiben. C=1 Fehler
sx_wr:  clc
        ADCL QXB
        STAL QXRD+4
        LDAL QXB+2
        adc #0
        STAL QXRD+6
        LDAL QXWN
        STAL QXRD+8
        lda #0
        STAL QXRD+10
        LDAL QXOR
        STAL QXRD+2
        lda #4
        STAL QXRD
        lda #$2013
        ldx #QXRD
        jmp x6_gsos

; ---------- LZW/1 (Format 2) und LZW/2 (Format 3) ----------
sx_lzw: LDAL QXFMT
        cmp #3
        beq @2
        lda #0
        bra @k
@2:     lda #1
@k:     STAL QXK2
        jsr sx_mark
        LDAL QXC
        STAL QXCR0
        LDAL QXC+2
        STAL QXCR0+2
        lda #HIN
        STAL QXIN
        STAL QXINE
        jsr sx_fill
        LDAL QXK2               ; LZW/1: zuerst 2 Bytes CRC
        bne @h
        INCL QXIN
        INCL QXIN
@h:     INCL QXIN               ; Datentraegernummer
        jsr sx_ptr
        LDAL QXIN
        tay
        lda [PSRC],y
        and #$00FF
        STAL QXESC
        INCL QXIN
        lda #$101
        STAL QXEN
        lda #0
        STAL QXRF
; Block um Block
@blk:   LDAL QXU
        ORAL QXU+2
        bne @go
        clc
        rts
@go:    jsr sx_esc
        bcc @ne
        lda #4
        STAL QXERR
        sec
        rts
@ne:    LDAL QXINE              ; weniger als ein Block da: nachladen
        sec
        SBCL QXIN
        cmp #$1080
        bcs @hd
        LDAL QXCR0
        ORAL QXCR0+2
        beq @hd
        jsr sx_fill
@hd:    jsr sx_ptr
        LDAL QXIN
        tay
        lda [PSRC],y
        STAL QXRL
        iny
        iny
        LDAL QXK2
        beq @h1
        LDAL QXRL               ; LZW/2: Bit 15 = LZW, dann gepackte Laenge
        and #$8000
        STAL QXLU
        LDAL QXRL
        and #$1FFF
        STAL QXRL
        LDAL QXLU
        beq @h2
        lda [PSRC],y
        sec
        sbc #4
        STAL QXLL
        iny
        iny
        bra @h2
@h1:    lda [PSRC],y            ; LZW/1: Byte 0/1
        and #$00FF
        STAL QXLU
        cmp #2
        bcc *+4
        sec
        rts
        iny
@h2:    tya
        STAL QXIN
        LDAL QXRL               ; 1..4096
        bne *+5
        jmp @bad
        cmp #$1001
        bcc *+5
        jmp @bad
        lda #$1000              ; Laenge dieses Blocks
        STAL QXWN
        LDAL QXU+2
        bne @wl
        LDAL QXU
        cmp #$1000
        bcs @wl
        STAL QXWN
@wl:    LDAL QXLU
        beq @nolz
        LDAL QXK2
        beq @l1
        LDAL QXLL               ; LZW/2: gepackte Laenge muss da sein
        clc
        ADCL QXIN
        bcs @bad
        CMPL QXINE
        beq @l2
        bcs @bad
@l2:    jsr sx_chunk
        bcs @bad
        LDAL QXLL
        clc
        ADCL QXIN
        STAL QXIN
        bra @lr
@l1:    lda #$101               ; LZW/1: Tabelle je Block neu
        STAL QXEN
        lda #0
        STAL QXRF
        jsr sx_chunk
        bcs @bad
        LDAL QXBP               ; verbrauchte Bytes
        clc
        adc #7
        lsr
        lsr
        lsr
        clc
        ADCL QXIN
        STAL QXIN
@lr:    LDAL QXRL
        cmp #$1000
        beq @ol
        lda #HLO
        jsr sx_rle
        bcs @bad
        lda #HRO
        bra @out
@ol:    lda #HLO
        bra @out
@bad:   sec
        rts
@nolz:  lda #$101               ; ohne LZW: Tabelle leer
        STAL QXEN
        lda #0
        STAL QXRF
        LDAL QXRL
        cmp #$1000
        beq @plain
        LDAL QXIN
        jsr sx_rle
        bcs @bad
        LDAL QXRU
        clc
        ADCL QXIN
        STAL QXIN
        lda #HRO
        bra @out
@plain: LDAL QXIN
        pha
        clc
        ADCL QXWN
        STAL QXIN
        pla
@out:   jsr sx_wr               ; QXWN Bytes schreiben
        bcc *+3
        rts
        LDAL QXIN               ; ueber das Gelesene hinaus? kaputt
        CMPL QXINE
        beq @ok
        bcs @bad
@ok:    LDAL QXU
        sec
        SBCL QXWN
        STAL QXU
        LDAL QXU+2
        sbc #0
        STAL QXU+2
        jmp @blk

; Eingabe nachladen: Rest an den Pufferanfang, dann bis HINSZ lesen
sx_fill:
        jsr sx_ptr
        LDAL QXINE
        sec
        SBCL QXIN
        STAL QXT
        LDAL QXIN
        tax
        ldy #HIN
@m:     LDAL QXT
        beq @md
        txa                     ; Wort fuer Wort nach vorn (Quelle > Ziel)
        sty QXTX2
        tay
        lda [PSRC],y
        ldy QXTX2
        sta [PSRC],y
        inx
        inx
        iny
        iny
        LDAL QXT
        dec a
        beq @m1
        dec a
@m1:    STAL QXT
        bra @m
@md:    LDAL QXINE
        sec
        SBCL QXIN
        clc
        adc #HIN
        STAL QXINE
        lda #HIN
        STAL QXIN
        lda #HIN+HINSZ          ; Platz
        sec
        SBCL QXINE
        STAL QXT
        LDAL QXCR0+2
        bne @g
        LDAL QXCR0
        CMPL QXT
        bcs @g
        STAL QXT
@g:     LDAL QXT
        bne @rd
        rts
@rd:    LDAL QXB
        clc
        ADCL QXINE
        STAL QXRD+4
        LDAL QXB+2
        adc #0
        STAL QXRD+6
        LDAL QXT
        jsr sx_rdin
        STAL QXT
        clc
        ADCL QXINE
        STAL QXINE
        LDAL QXCR0
        sec
        SBCL QXT
        STAL QXCR0
        LDAL QXCR0+2
        sbc #0
        STAL QXCR0+2
        jmp sx_ptr
QXTX2 = TMP

; ---------- Ein LZW-Block: Eingabe ab QXIN, QXRL Bytes nach HLO ----------
; QXBP = gelesene Bits. C=1 kaputt
sx_chunk:
        jsr sx_ptr
        lda #0
        STAL QXBP
        lda #HLO
        STAL QXOP
        clc
        ADCL QXRL
        STAL QXOE
        lda #HSK
        STAL QXSP
        LDAL QXEN
        cmp #$101
        bne @main
        LDAL QXRF
        beq @clr
        lda #0
        STAL QXRF
        bra @main
@clr:   lda #$101               ; Tabelle leer / geloescht
        STAL QXEN
        LDAL QXOP
        CMPL QXOE
        bne @c1
        lda #0
        STAL QXOLD
        STAL QXINC
        STAL QXFIN
        bra @main
@c1:    jsr sx_code
        cmp #$100
        bcc *+3
        rts                     ; (C=1)
        STAL QXFIN
        STAL QXOLD
        STAL QXINC
        jsr sx_put
        LDAL QXOP
        CMPL QXOE
        bne @main
        lda #1
        STAL QXRF
@main:  LDAL QXOP
        CMPL QXOE
        bcc @g
        clc
        rts
@g:     jsr sx_code
        STAL QXINC
        STAL QXPT
        cmp #$100
        bne @nc
        LDAL QXK2
        bne @clr
@nc:    LDAL QXPT
        CMPL QXEN
        bcc @ch
        beq @kw
@bd:    sec
        rts
@kw:    LDAL QXFIN              ; KwKwK
        jsr sx_push
        bcs @bd
        LDAL QXOLD
        STAL QXPT
@ch:    LDAL QXPT               ; Kette hoch
        cmp #$100
        bcc @dn
        clc
        adc #HCH
        tay
        lda [PSRC],y
        and #$00FF
        jsr sx_push
        bcs @bd
        LDAL QXPT
        asl
        tay
        lda [PSRC],y            ; (HPF = 0)
        STAL QXPT
        bra @ch
@dn:    STAL QXFIN
        jsr sx_put
        bcs @bd
@pop:   LDAL QXSP
        cmp #HSK
        beq @ad
        dec a
        STAL QXSP
        tay
        lda [PSRC],y
        and #$00FF
        jsr sx_put
        bcs @bd
        bra @pop
@ad:    LDAL QXEN               ; neuer Eintrag: alte Kette + Zeichen
        cmp #$1000
        bcs @bd
        clc
        adc #HCH
        tay
        LDAL QXFIN
        sep #$20
        sta [PSRC],y
        rep #$20
        LDAL QXEN
        asl
        tay
        LDAL QXOLD
        sta [PSRC],y
        INCL QXEN
        LDAL QXINC
        STAL QXOLD
        jmp @main

; Zeichen A in die Ausgabe. C=1 voll
sx_put: pha
        LDAL QXOP
        cmp #HLO+$1000+$40
        bcc @g
        pla
        sec
        rts
@g:     tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
        INCL QXOP
        clc
        rts
; Zeichen A auf den Stapel. C=1 voll
sx_push:
        pha
        LDAL QXSP
        cmp #HSK+$1000
        bcc @g
        pla
        sec
        rts
@g:     tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
        INCL QXSP
        clc
        rts

; naechster Code: Breite aus QXEN (9..12 Bit), Bits ab QXIN + QXBP
sx_code:
        LDAL QXEN
        inc a
        xba
        and #$00FF
        tax
        LDALX sx_bw             ; Breite und Maske
        and #$00FF
        STAL QXW
        txa
        asl
        tax
        LDALX sx_mk12
        STAL QXMK
        LDAL QXBP               ; Byte und Bitlage
        lsr
        lsr
        lsr
        clc
        ADCL QXIN
        tay
        lda [PSRC],y            ; 3 Bytes holen
        STAL QXV
        iny
        iny
        lda [PSRC],y
        and #$00FF
        STAL QXV+2
        LDAL QXBP
        and #7
        beq @m
        tax
@s:     LDAL QXV+2
        lsr
        STAL QXV+2
        LDAL QXV
        ror
        STAL QXV
        dex
        bne @s
@m:     LDAL QXBP
        clc
        ADCL QXW
        STAL QXBP
        LDAL QXV
        ANDL QXMK
        rts
sx_bw:   .byte 9,9,10,10,11,11,11,11,12,12,12,12,12,12,12,12,12
sx_mk12: .word $1FF,$1FF,$3FF,$3FF,$7FF,$7FF,$7FF,$7FF
         .word $FFF,$FFF,$FFF,$FFF,$FFF,$FFF,$FFF,$FFF,$FFF

; ---------- RLE: ab Griff+A nach HRO (4096 Bytes); QXRU = verbraucht ----------
sx_rle: STAL QXRS
        STAL QXRP
        lda #HRO
        STAL QXOP
@l:     LDAL QXOP
        cmp #HRO+$1000
        bcc @g
        LDAL QXRP
        sec
        SBCL QXRS
        STAL QXRU
        clc
        rts
@g:     LDAL QXRP
        tay
        lda [PSRC],y
        and #$00FF
        CMPL QXESC
        beq @esc
        LDAL QXOP
        tax
        lda [PSRC],y
        txy
        sep #$20
        sta [PSRC],y
        rep #$20
        INCL QXOP
        INCL QXRP
        bra @l
@esc:   iny                     ; Zeichen, Anzahl-1
        lda [PSRC],y
        and #$00FF
        STAL QXRC
        iny
        lda [PSRC],y
        and #$00FF
        STAL QXRN
        LDAL QXRP
        clc
        adc #3
        STAL QXRP
        LDAL QXRN               ; passt es noch?
        clc
        ADCL QXOP
        cmp #HRO+$1000
        bcc @f
        sec
        rts
@f:     INCL QXRN             ; Anzahl+1 Zeichen
        LDAL QXOP
        tay
@r:     LDAL QXRC
        sep #$20
        sta [PSRC],y
        rep #$20
        iny
        DECL QXRN
        bne @r
        tya
        STAL QXOP
        jmp @l

; ---------- Zielordner ----------
; QXDIR = Ordner des Explorers + ":" + Archivname ohne Endung (anlegen),
; QXAN = Archivname (Anzeige). C=1 Fehler
sx_dir: lda srcpath             ; letzter Teil von srcpath
        and #$00FF
        tax
@b:     dex
        bmi @b0
        lda srcpath+2,x
        and #$00FF
        cmp #':'
        bne @b
@b0:    inx
        txa
        STAL QXT                ; Anfang des Namens (Index)
        lda srcpath
        sec
        SBCL QXT
        STAL QXT2               ; Laenge
        cmp #16
        bcc @a1
        lda #15
        STAL QXT2
@a1:    ldx #0                  ; Name fuer die Anzeige
@a2:    txa
        CMPL QXT2
        bcs @a3
        phx
        txa
        clc
        ADCL QXT
        tax
        lda srcpath+2,x
        plx
        sep #$20
        STALX QXAN+1
        rep #$20
        inx
        bra @a2
@a3:    txa
        sep #$20
        STAL QXAN
        rep #$20
        ldx #0                  ; QXDIR = pathbuf
@p:     cpx pathbuf
        bcs @p1
        lda pathbuf+2,x
        sep #$20
        STALX QXDIR+2
        rep #$20
        inx
        bra @p
@p1:    lda #':'
        sep #$20
        STALX QXDIR+2
        rep #$20
        inx
        txa
        STAL QXT3               ; Anfang des Ordnernamens
        LDAL QXT2               ; Ende ohne Endung: letzter Punkt
        STAL QXT4
@e:     dec a
        bmi @e1
        STAL QXT5
        clc
        ADCL QXT
        tay
        lda srcpath+2,y
        and #$00FF
        cmp #'.'
        beq @e2
        LDAL QXT5
        bra @e
@e1:    LDAL QXT2               ; keine Endung: ".D" anhaengen
        cmp #14
        bcc @e3
        lda #13
@e3:    STAL QXT4
        lda #1
        STAL QXT5
        bra @cp
@e2:    LDAL QXT5
        STAL QXT4
        lda #0
        STAL QXT5
        LDAL QXT4
        bne @cp
        lda #1                  ; ".SHK": Name "ARCHIV"... einfach "X"
        STAL QXT5
@cp:    ldy #0
@c:     tya
        CMPL QXT4
        bcs @c2
        phy
        tya
        clc
        ADCL QXT
        tay
        lda srcpath+2,y
        ply
        sep #$20
        STALX QXDIR+2
        rep #$20
        inx
        iny
        bra @c
@c2:    LDAL QXT5
        beq @c3
        lda #'.'
        sep #$20
        STALX QXDIR+2
        rep #$20
        inx
        lda #'D'
        sep #$20
        STALX QXDIR+2
        rep #$20
        inx
@c3:    txa
        STAL QXDIR
        jsr sx_d2f              ; anlegen
        lda #$0F
        STAL QXCR+8
        lda #$C3
        STAL QXACC
        lda #0
        STAL QXAUX
        lda #$0D
        jsr sx_mk
        rts

; QXFP = QXDIR
sx_d2f: LDAL QXDIR
        STAL QXFP
        tax
@l:     dex
        bmi @r
        LDALX QXDIR+2
        sep #$20
        STALX QXFP+2
        rep #$20
        bra @l
@r:     rts

; QXFP = QXDIR + Teile von QXNM (getrennt durch QXSEP), Unterordner anlegen.
; Jeder Teil ProDOS-tauglich: Buchstabe vorn, A-Z a-z 0-9 '.', 15 Zeichen.
; C=1: kein Name
sx_path:
        jsr sx_d2f
        LDAL QXTYP              ; Ordner und Typ fuer Zwischenordner merken
        STAL QXT6
        lda #0
        STAL QXI
        STAL QXLN
@part:  LDAL QXI                ; Teil QXI..Trenner
        CMPL QXNL
        bcc @g
        LDAL QXLN
        beq @none
        LDAL QXT6
        STAL QXTYP
        clc
        rts
@none:  INCL QXSKP
        sec
        rts
@g:
        LDAL QXI
        STAL QXJ
@f:     LDAL QXJ                ; Ende des Teils suchen
        CMPL QXNL
        bcs @fe
        tax
        LDALX QXNM
        and #$007F
        CMPL QXSEP
        beq @fe
        INCL QXJ
        bra @f
@fe:    LDAL QXJ
        sec
        SBCL QXI
        bne @ne
        LDAL QXJ                ; leerer Teil
        inc a
        STAL QXI
        bra @part
@ne:    LDAL QXLN               ; Zwischenordner fuer den vorigen Teil anlegen
        beq @ap
        LDAL QXACC
        STAL QXSA
        LDAL QXAUX
        STAL QXSX
        lda #$0F
        STAL QXCR+8
        lda #$C3
        STAL QXACC
        lda #0
        STAL QXAUX
        lda #$0D
        jsr sx_mk
        LDAL QXSA
        STAL QXACC
        LDAL QXSX
        STAL QXAUX
        LDAL QXT6
        STAL QXTYP
@ap:    LDAL QXFP               ; ":" + Teil
        cmp #240
        bcc @ok
        INCL QXSKP
        sec
        rts
@ok:    tax
        lda #':'
        sep #$20
        STALX QXFP+2
        rep #$20
        inx
        txa
        STAL QXFP               ; (":" mitzaehlen)
        STAL QXLS               ; Anfang des letzten Teils
        lda #0
        STAL QXLN
@c:     LDAL QXI
        CMPL QXJ
        bcs @ce
        LDAL QXLN
        cmp #15
        bcs @ce
        LDAL QXI
        tax
        LDALX QXNM
        and #$007F
        jsr sx_ok               ; erlaubt? sonst '.'
        STAL QXT
        LDAL QXLN               ; erstes Zeichen ein Buchstabe?
        bne @put
        LDAL QXT
        and #$00DF
        cmp #'A'
        bcc @pre
        cmp #'Z'+1
        bcc @put
@pre:   lda #'A'
        jsr sx_fpc
@put:   LDAL QXT
        jsr sx_fpc
        INCL QXI
        bra @c
@ce:    LDAL QXJ                ; hinter den Trenner
        inc a
        STAL QXI
        LDAL QXFP               ; neue Laenge eintragen
        jmp @part
; Zeichen A an QXFP anhaengen (zaehlt QXLN)
sx_fpc: pha
        LDAL QXFP
        tax
        pla
        sep #$20
        STALX QXFP+2
        rep #$20
        INCL QXFP
        INCL QXLN
        rts
; erlaubtes Zeichen? sonst '.'
sx_ok:  cmp #'.'
        beq @y
        cmp #'0'
        bcc @n
        cmp #'9'+1
        bcc @y
        cmp #'A'
        bcc @n
        cmp #'Z'+1
        bcc @y
        cmp #'a'
        bcc @n
        cmp #'z'+1
        bcc @y
@n:     lda #'.'
@y:     rts

; Diskimage: letzten Teil auf 12 kuerzen, ".PO" anhaengen
sx_po:  LDAL QXLN
        cmp #13
        bcc @a
        sec
        sbc #12
        STAL QXT
        LDAL QXFP
        sec
        SBCL QXT
        STAL QXFP
        lda #12
        STAL QXLN
@a:     lda #'.'
        jsr sx_fpc
        lda #'P'
        jsr sx_fpc
        lda #'O'
        jmp sx_fpc

; ---------- Fenster ----------
sxw_title:
        lda #sx_ttl
        ldx #sx_ttl_en
        jmp t6_sl
sxw_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #SX_W-4
        sta RW
        lda #SX_H-16
        sta RH
        lda #GRAY
        jsr x6_fill
        jsr t6_clr              ; Zeile 1: Archiv
        lda #sx_tarc
        ldx #sx_tarc_en
        jsr t6_sl
        lda #QXAN
        jsr t6_s
        lda #WY+18
        jsr sx_line
        LDAL QXST               ; Zeile 2: Datei oder Ergebnis
        bne @done
        jsr t6_clr
        LDAL QXLS
        STAL QXT
@n:     LDAL QXT                ; letzter Teil von QXFP
        CMPL QXFP
        bcs @n1
        tax
        LDALX QXFP+2
        jsr t6_ch
        INCL QXT
        bra @n
@n1:    lda #WY+30
        jsr sx_line
        jsr sx_bar
        rts
@done:  jsr t6_clr
        LDAL QXERR
        beq @ok
        asl
        tax
        LDALX sx_etab-2
        pha
        LDALX sx_etab_en-2
        tax
        pla
        jsr t6_sl
        lda #WY+30
        jmp sx_line
@ok:    lda #sx_tok
        ldx #sx_tok_en
        jsr t6_sl
        LDAL QXCNT
        ldx #1
        jsr t6_num
        lda #sx_tfil
        ldx #sx_tfil_en
        jsr t6_sl
        lda #WY+30
        jsr sx_line
        jsr t6_clr
        LDAL QXSKP
        beq @k
        ldx #1
        jsr t6_num
        lda #sx_tskp
        ldx #sx_tskp_en
        jsr t6_sl
        lda #WY+42
        jsr sx_line
@k:     jsr t6_clr
        lda #sx_tkey
        ldx #sx_tkey_en
        jsr t6_sl
        lda #WY+56
        jmp sx_line
; T6 in Zeile A zeichnen
sx_line:
        sta SY
        lda #WX+6
        sta SX
        lda #BLACK
        CALL setcolor
        jmp t6_draw
; Balken: Lage im Archiv / Laenge
sx_bar: lda #WX+6
        sta RX
        lda #WY+46
        sta RY
        lda #SX_W-12
        sta RW
        lda #10
        sta RH
        lda #WHITE
        jsr x6_fill
        LDAL QXGE+6             ; Laenge in 256-Byte-Schritten
        xba
        and #$FF00
        STAL QXT
        LDAL QXGE+5
        and #$00FF
        ORAL QXT
        bne *+3
        rts
        ldx #SX_W-12            ; Schritt = Laenge / Breite + 1
        CALL gdiv
        lda GMC
        inc a
        STAL QXT
        LDAL QXPOS+2            ; Lage in 256-Byte-Schritten / Schritt
        xba
        and #$FF00
        STAL QXT2
        LDAL QXPOS+1
        and #$00FF
        ORAL QXT2
        pha
        LDAL QXT
        tax
        pla
        CALL gdiv
        lda GMC
        cmp #SX_W-12
        bcc @w
        lda #SX_W-12
@w:     sta RW
        cmp #0
        beq @r
        lda #NAVY
        jsr x6_fill
@r:     rts

; Ende: Taste oder Klick -> Fenster zu, neuen Ordner im Explorer zeigen
sxw_key:
sxw_click:
        LDAL QXST
        bne @c
        rts
@c:     CALL close_win
        LDAL QXERR
        bne @r
        LDAL QXDIR              ; pathbuf = QXDIR
        sta pathbuf
        tax
@l:     dex
        bmi @ld
        LDALX QXDIR+2
        sep #$20
        sta pathbuf+2,x
        rep #$20
        bra @l
@ld:    lda #1
        sta MODE
        CALL load_dir
        CALL redraw_all
@r:     rts

sx_etab:    .addr sx_te1, sx_te2, sx_te3, sx_te4, sx_te5
sx_etab_en: .addr sx_te1_en, sx_te2_en, sx_te3_en, sx_te4_en, sx_te5_en

; ---------- Variablen ----------
QXOA:   .word 2, 0, 0, 0        ; Open Archiv
QXRD:   .res 16                 ; Read/Write
QXSM:   .res 10                 ; SetMark
QXGE:   .word 2, 0, 0, 0        ; GetEOF
QXCL:   .res 4
QXCR:   .res 24                 ; Create
QXDS:   .res 6                  ; Destroy
QXOO:   .res 12                 ; Open Ausgabe
QXRF0:  .res 2
QXOR:   .res 2
QXHND:  .res 4
QXB:    .res 4
QXOFF:  .res 2
QXNREC: .res 2
QXRI:   .res 2
QXPOS:  .res 4
QXM:    .res 4
QXD:    .res 4
QXATT:  .res 2
QXNTH:  .res 2
QXSEP:  .res 2
QXACC:  .res 2
QXTYP:  .res 2
QXAUX:  .res 2
QXBLK:  .res 2
QXSA:   .res 2
QXSX:   .res 2
QXHN:   .res 2
QXSTO:  .res 2
QXT:    .res 2
QXT2:   .res 2
QXT3:   .res 2
QXT4:   .res 2
QXT5:   .res 2
QXT6:   .res 2
QXTH:   .res 2
QXTO:   .res 2
QXTI:   .res 2
QXFN:   .res 2
QXHR:   .res 2
QXHD:   .res 2
QXHF:   .res 2
QXK:    .res 2
QXK2:   .res 2
QXFMT:  .res 2
QXU:    .res 4
QXC:    .res 4
QXCR0:  .res 4
QXIN:   .res 2
QXINE:  .res 2
QXESC:  .res 2
QXEN:   .res 2
QXRF:   .res 2
QXOLD:  .res 2
QXINC:  .res 2
QXFIN:  .res 2
QXPT:   .res 2
QXOP:   .res 2
QXOE:   .res 2
QXSP:   .res 2
QXBP:   .res 2
QXW:    .res 2
QXMK:   .res 2
QXV:    .res 4
QXRL:   .res 2
QXLU:   .res 2
QXLL:   .res 2
QXWN:   .res 2
QXRS:   .res 2
QXRP:   .res 2
QXRU:   .res 2
QXRC:   .res 2
QXRN:   .res 2
QXCNT:  .res 2
QXSKP:  .res 2
QXST:   .res 2
QXERR:  .res 2
QXI:    .res 2
QXJ:    .res 2
QXLN:   .res 2
QXLS:   .res 2
QXNL:   .res 2
QXAN:   .res 18
QXHB:   .res 184
QXTB:   .res 16*16+2
QXTP:   .res 16*4
QXNM:   .res 204
QXDIR:  .res 262
QXFP:   .res 262
