; ================================================================
; GS/OS95: Editor (Notepad), Fensterart 28, XCODE4
; Text bis 32000 Zeichen in einem eigenen Griff, Zeilenende CR (ProDOS).
; Feste Zeichenzellen, Umbruch am Fensterrand (an Leerzeichen).
; Tasten: Pfeile, Apfel-Pfeile (Zeilenanfang/-ende, Seite), Wahl-Pfeile
; (Wort), Return, Delete, Strg-D (Zeichen rechts loeschen), Apfel-S
; speichern, Apfel-N neu, Esc schliessen (fragt bei Aenderungen).
; ================================================================
EDKIND  = 28
ED_MAX  = 32000
ED_CW   = 6                     ; Zeichenzelle
ED_LH   = 10
ED_X0   = WX+6                  ; gerade Lage: schneller Weg (bei gerader Fensterlage)
ED_Y0   = WY+18

        .pushseg
        .segment "BSS"
EDH:    .res 4                  ; Griff des Textes
EDP:    .res 4
EDLEN:  .res 2
EDCUR:  .res 2
EDTOP:  .res 2                  ; erste sichtbare Bildschirmzeile (Anfang)
EDMOD:  .res 2                  ; 1 = geaendert
EDRO:   .res 2                  ; 1 = zu gross geladen, nur lesen
EDNEW:  .res 2                  ; 1 = noch ohne Namen
EDGOAL: .res 2                  ; gewuenschte Spalte (hoch/runter)
EDPR:   .res 2                  ; 1 = Dateiname wird eingegeben
EDESC:  .res 2                  ; 1 = Esc einmal gedrueckt (Rueckfrage)
EDMSG:  .res 2                  ; Meldung (Adresse deutsch) oder 0
EDMSGE: .res 2                  ; ... englisch
EDCOLS: .res 2
EDROWS: .res 2
EDS:    .res 2
EDE:    .res 2
EDN:    .res 2
EDSP:   .res 2
EDK:    .res 2
EDQ:    .res 2
EDVS:   .res 2
EDR:    .res 2
EDR0:   .res 2                  ; ab dieser Zeile neu zeichnen
EDI:    .res 2
EDT:    .res 2
EDOLD:  .res 2
EDR1:   .res 2                  ; nur Zeilen vor dieser zeichnen ($FFFF alle)
EDNL:   .res 2
EDDL:   .res 2
EDRNB:  .res 2
EDSD:   .res 2
EDSX:   .res 2
EDSY:   .res 2
EDSH:   .res 2
EDBL:   .res 2
EDSA:   .res 2
EDSB:   .res 2
EDSC:   .res 2
WCELL:  .res 2                  ; Zellbreite fuer xf_cells
WFAST:  .res 2                  ; 1 = xf_cells: schwarz auf weiss direkt
EDPATH: .res 68                 ; GS/OS-Zeichenkette (Wortlaenge + Pfad)
EDSEL:  .res 2                  ; Anker der Auswahl ($FFFF keine)
EDGRP:  .res 2                  ; Aenderungsgruppe (1 tippen, 2 loeschen)
EDALL:  .res 2
EDQ2:   .res 2
EDX:    .res 2
EDY:    .res 2
EDA:    .res 2
EDB:    .res 2
EDUH:   .res 4                  ; Rueckgaengig
EDULEN: .res 2
EDUCUR: .res 2
EDUOK:  .res 2
EDCH:   .res 4                  ; Ablage
EDCLEN: .res 2
EDFIND: .res 42                 ; Suchbegriff (Wortlaenge + Text)
EDREPL: .res 42
EDIN:   .res 68                 ; Eingabe in der Statuszeile
EDT2:   .res 2
EDPRW:  .res 2
EDRCNT: .res 2
EDLCP:  .res 2                  ; Zeilenzaehler: Stelle
EDLCN:  .res 2                  ; ... und ihre Zeile
EDK2:   .res 2
EDMC:   .res 2
EDMS:   .res 2
EDMD:   .res 2
EDMB:   .res 2
EDQ3:   .res 2
EDPB:   .res 16                 ; GS/OS-Parameter
EDREF:  .res 2
EDCNT:  .res 2
        .popseg

; ---------- Oeffnen ----------
; Startmenue: leeres Dokument
xf_ed_new:
        jsr ed_find
        bcs @front
        jsr ed_mem
        bcs @r
        jsr ed_clear
        jsr ed_win
@r:     rtl
@front: jsr ed_tofront
        rtl

; Text [PDST] (A Zeichen, Schreibmarke X) in einen neuen Editortext (E-Mail-Antwort).
; C=1: Editor offen mit ungesicherten Aenderungen (Meldung)
xf_ed_text:
        sta EDT2
        stx EDQ3
        jsr ed_find
        bcc @n
        pha
        lda EDMOD
        beq @re
        pla
        jsr ed_tofront
        lda #ed_tbusy
        ldx #ed_tbusy_en
        jsr ed_smsg
        sec
        rtl
@re:    pla
        sta EDK2
        bra @ok
@n:     lda #$FFFF
        sta EDK2
        lda PDST                ; 2.4.12: ed_mem verbiegt PDST
        pha
        lda PDST+2
        pha
        jsr ed_mem
        pla
        sta PDST+2
        pla
        sta PDST
        bcc @ok
        rtl
@ok:    jsr ed_clear
        jsr ed_ptr
        lda EDT2
        cmp #ED_MAX
        bcc @l0
        lda #ED_MAX
@l0:    sta EDLEN
        ldy #0
@c:     cpy EDLEN
        bcs @d
        lda [PDST],y
        sep #$20
        sta [PSRC],y
        rep #$20
        iny
        bra @c
@d:     lda EDQ3
        sta EDCUR
        lda #1
        sta EDMOD
        lda EDK2
        cmp #$FFFF
        beq @w
        jsr ed_tofront
        clc
        rtl
@w:     jsr ed_win
        clc
        rtl

; Explorer: Datei srcpath (GS/OS-Zeichenkette, entry_path) oeffnen
xf_ed_file:
        jsr ed_find
        bcc @n
        lda EDMOD               ; schon offen und geaendert: erst speichern
        beq @ld
        jsr ed_tofront
        lda #ed_tbusy
        ldx #ed_tbusy_en
        jsr ed_smsg
        rtl
@n:     jsr ed_mem
        bcs @r
@ld:    jsr ed_clear
        ldx #0                  ; Pfad uebernehmen
@p:     lda srcpath,x
        sta EDPATH,x
        inx
        inx
        cpx #66
        bcc @p
        lda EDPATH
        cmp #64
        bcs @r
        stz EDNEW
        jsr ed_load
        jsr ed_find
        bcs @fr
        jsr ed_win
@r:     rtl
@fr:    jsr ed_tofront
        rtl

ed_tofront:
        pha
        CALL win_unmin
        pla
        CALL win_front
        CALL redraw_all
        rts

ed_find:
        stz EDK
@l:     lda EDK
        cmp NWIN
        bcs @no
        CALL recaddr
        sta PB
        lda (PB)
        cmp #EDKIND
        beq @y
        inc EDK
        bra @l
@y:     lda EDK
        sec
        rts
@no:    clc
        rts

ed_win: lda #EDKIND
        CALL win_open
        bcc @o
        lda #8
        CALL show_msg_nr
        CALL redraw_all
        rts
@o:     lda NWIN
        dec a
        CALL recaddr
        sta PB
        ldy #R_X
        lda #8
        sta (PB),y
        ldy #R_Y
        lda #12
        sta (PB),y
        ldy #R_W
        lda #304
        sta (PB),y
        ldy #R_H
        lda #172
        sta (PB),y
        lda NWIN
        dec a
        CALL win_load
        CALL redraw_all
        rts

; Speicher holen (32 KB, fest). C=1 kein Speicher
ed_mem: lda EDH
        ora EDH+2
        bne @ok
        pha
        pha
        pea $0000
        pea $8000
        lda USERID
        pha
        pea $C018
        pea $0000
        pea $0000
        TOOL $0902              ; NewHandle
        pla
        sta EDH
        pla
        sta EDH+2
        bcc @g
        stz EDH
        stz EDH+2
        lda #8
        CALL show_msg_nr
        CALL redraw_all
        sec
        rts
@g:     lda EDH
        sta PDST
        lda EDH+2
        sta PDST+2
        ldy #2
        lda [PDST],y
        sta EDP+2
        lda [PDST]
        sta EDP
@ok:    clc
        rts

ed_free:
        lda EDUH                ; Rueckgaengig-Speicher
        ora EDUH+2
        beq @f
        lda EDUH+2
        pha
        lda EDUH
        pha
        TOOL $1002
        stz EDUH
        stz EDUH+2
@f:     stz EDUOK
        lda EDH
        ora EDH+2
        beq @r
        lda EDH+2
        pha
        lda EDH
        pha
        TOOL $1002              ; DisposeHandle
        stz EDH
        stz EDH+2
@r:     rts

ed_clear:
        stz EDLCP
        lda #1
        sta EDLCN
        lda #$FFFF
        sta EDR1
        sta EDSEL
        stz EDGRP
        stz EDUOK
        stz EDLEN
        stz EDCUR
        stz EDTOP
        stz EDMOD
        stz EDRO
        stz EDGOAL
        stz EDPR
        stz EDESC
        stz EDMSG
        stz EDPATH
        lda #1
        sta EDNEW
        rts

; Zeiger auf den Text nach PSRC
ed_ptr: lda EDP
        sta PSRC
        lda EDP+2
        sta PSRC+2
        rts

; GS/OS-Aufruf A mit EDPB
ed_gs:  sta EDT
        lda MYBANK
        pha
        lda #EDPB
        pha
        lda EDT
        pha
        CALL bz_io              ; 2.2.7: Zugriff zaehlen (Sanduhr)
        jsl $E100B0
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        rts

; ---------- Laden: EDPATH -> Text ----------
ed_load:
        lda #3                  ; Open (lesen)
        sta EDPB
        lda #EDPATH
        sta EDPB+4
        lda MYBANK
        sta EDPB+6
        lda #1
        sta EDPB+8
        lda #$2010
        jsr ed_gs
        bcc @o
        lda #ed_tnold
        ldx #ed_tnold_en
        jmp ed_smsgq
@o:     lda EDPB+2
        sta EDREF
        lda #4                  ; Read
        sta EDPB
        lda EDREF
        sta EDPB+2
        lda EDP
        sta EDPB+4
        lda EDP+2
        sta EDPB+6
        lda #ED_MAX+1
        sta EDPB+8
        stz EDPB+10
        lda #$2012
        jsr ed_gs
        lda EDPB+12
        bcc @n
        cmp #0                  ; Fehler, aber gelesen? sonst leer
        bne @n
        lda #0
@n:     sta EDCNT
        jsr ed_close
        lda EDCNT
        cmp #ED_MAX+1
        bcc @fit
        lda #1
        sta EDRO
        lda #ED_MAX
        sta EDCNT
        lda #ed_tbig
        ldx #ed_tbig_en
        jsr ed_smsgq
@fit:   jsr ed_ptr              ; LF und CR LF -> CR
        ldy #0
        ldx #0
        stz EDT                 ; vorheriges Zeichen
@c:     cpy EDCNT
        bcs @e
        lda [PSRC],y
        and #$00FF
        cmp #10
        bne @nl
        lda EDT
        cmp #13
        beq @sk
        lda #13
@nl:    sta EDT
        phy
        txy
        sep #$20
        sta [PSRC],y
        rep #$20
        ply
        inx
        iny
        bra @c
@sk:    stz EDT
        iny
        bra @c
@e:     stx EDLEN
        rts

ed_close:
        lda #1
        sta EDPB
        lda EDREF
        sta EDPB+2
        lda #$2014
        jmp ed_gs

; ---------- Speichern ----------
ed_save:
        lda EDRO
        beq @w
        lda #ed_tro
        ldx #ed_tro_en
        jmp ed_smsg
@w:     lda EDNEW               ; ohne Namen: erst fragen
        beq @go
        jmp ed_prompt
@go:    lda #3                  ; Create (gibt es sie schon: egal)
        sta EDPB
        lda #EDPATH
        sta EDPB+2
        lda MYBANK
        sta EDPB+4
        lda #$00C3
        sta EDPB+6
        lda #$0004              ; TXT
        sta EDPB+8
        lda #$2001
        jsr ed_gs
        lda #3                  ; Open (lesen und schreiben)
        sta EDPB
        lda #EDPATH
        sta EDPB+4
        lda MYBANK
        sta EDPB+6
        lda #3
        sta EDPB+8
        lda #$2010
        jsr ed_gs
        bcs @err
        lda EDPB+2
        sta EDREF
        lda #4                  ; Write
        sta EDPB
        lda EDREF
        sta EDPB+2
        lda EDP
        sta EDPB+4
        lda EDP+2
        sta EDPB+6
        lda EDLEN
        sta EDPB+8
        stz EDPB+10
        lda #$2013
        jsr ed_gs
        php
        lda #3                  ; SetEOF auf die Laenge
        sta EDPB
        lda EDREF
        sta EDPB+2
        stz EDPB+4
        lda EDLEN
        sta EDPB+6
        stz EDPB+8
        lda #$2018
        jsr ed_gs
        jsr ed_close
        plp
        bcs @err
        stz EDMOD
        stz EDESC
        lda #ed_tsaved
        ldx #ed_tsaved_en
        jsr ed_smsg
        CALL redraw_all         ; Titel (auch Taskleiste)
        rts
@err:   lda #ed_terr
        ldx #ed_terr_en
        jmp ed_smsg

; Dateiname eingeben (Statuszeile)
ed_prompt:
        lda EDPATH              ; Vorschlag *:TEXT
        bne @s
        lda #6
        sta EDPATH
        ldx #0
@c:     TBL ed_tdef
        sep #$20
        sta EDPATH+2,x
        rep #$20
        inx
        cpx #6
        bcc @c
@s:     lda #1
        sta EDPR
        ldx #0
@p:     lda EDPATH,x
        sta EDIN,x
        inx
        inx
        cpx #66
        bcc @p
        jsr ed_kwin
        jmp ed_stat

; ---------- Meldungen ----------
ed_smsgq:                       ; nur merken (Fenster noch nicht da)
        sta EDMSG
        stx EDMSGE
        rts
ed_smsg:
        sta EDMSG
        stx EDMSGE
        jsr ed_kwin
        jmp ed_stat

; ---------- Zeilen berechnen ----------
; Bildschirmzeile ab A: EDE = Ende (ohne CR), EDN = naechste ($FFFF am Textende)
ed_vl:  sta EDS
        stz EDK
        lda #$FFFF
        sta EDSP
        ldy EDS
@l:     cpy EDLEN
        bcs @eof
        lda [PSRC],y
        and #$00FF
        cmp #13
        beq @cr
        ldx EDK
        cpx EDCOLS
        bcs @wrap
        cmp #' '
        bne @n
        sty EDSP
@n:     iny
        inc EDK
        bra @l
@cr:    sty EDE
        iny
        sty EDN
        rts
@eof:   sty EDE
        lda #$FFFF
        sta EDN
        rts
@wrap:  cmp #' '                ; genau am Rand ein Leerzeichen: dort umbrechen
        bne @w2
        sty EDE
        iny
        sty EDN
        rts
@w2:    lda EDSP
        cmp #$FFFF
        beq @hard
        inc a
        sta EDE
        sta EDN
        rts
@hard:  sty EDE
        sty EDN
        rts

; letzte erlaubte Cursorstelle der Zeile ab EDS (nach ed_vl) -> A
ed_maxp:
        lda EDN
        cmp #$FFFF
        beq @e
        ldy EDE
        cpy EDLEN
        bcs @w
        lda [PSRC],y
        and #$00FF
        cmp #13
        beq @e
@w:     lda EDN
        dec a
        rts
@e:     lda EDE
        rts

; Anfang der Textzeile, in der A liegt
ed_ls:  tay
@l:     cpy #0
        beq @r
        dey
        lda [PSRC],y
        and #$00FF
        cmp #13
        bne @l
        iny
@r:     tya
        rts

; Bildschirmzeile mit Stelle A -> EDVS (Anfang), EDE/EDN
ed_vof: sta EDQ
        jsr ed_ls
@l:     sta EDVS
        jsr ed_vl
        lda EDN
        cmp #$FFFF
        beq @r
        lda EDQ
        cmp EDN
        bcc @r
        lda EDN
        bra @l
@r:     rts

; Cursor in Zeile ab A auf Spalte EDGOAL (hoechstens Zeilenende)
ed_col: sta EDVS
        jsr ed_vl
        jsr ed_maxp
        sta EDK
        lda EDVS
        clc
        adc EDGOAL
        bcs @m
        cmp EDK
        bcc @ok
@m:     lda EDK
@ok:    sta EDCUR
        rts

; Spalte merken
ed_goal:
        lda EDCUR
        jsr ed_vof
        lda EDCUR
        sec
        sbc EDVS
        sta EDGOAL
        rts

; Groesse aus CW/CH
ed_geom:
        lda CW
        sec
        sbc #12
        ldx #ED_CW
        CALL gdiv
        cmp #8
        bcs @c
        lda #8
@c:     cmp #90
        bcc @c2
        lda #90
@c2:    sta EDCOLS
        lda CH
        sec
        sbc #35
        ldx #ED_LH
        CALL gdiv
        cmp #1
        bcs @r
        lda #1
@r:     sta EDROWS
        rts

; erste Zeile gueltig machen und Cursor sichtbar halten
ed_show:
        jsr ed_ptr
        lda EDTOP               ; nach Aenderungen: Anfang einer Bildschirmzeile
        cmp EDLEN
        bcc @t
        lda EDLEN
@t:     jsr ed_vof
        lda EDVS
        sta EDTOP
        lda EDCUR
        cmp EDTOP
        bcs @a
        jsr ed_vof
        lda EDVS
        sta EDTOP
        rts
@a:     lda EDTOP
        stz EDR
@l:     sta EDS
        jsr ed_vl
        lda EDN
        cmp #$FFFF
        beq @vis
        lda EDCUR
        cmp EDN
        bcc @vis
        inc EDR
        lda EDR
        cmp EDROWS
        bcs @nv
        lda EDN
        bra @l
@vis:   rts
@nv:    lda EDCUR               ; Cursor in die unterste Zeile
        jsr ed_vof
        lda EDVS
        sta EDTOP
        lda EDROWS
        dec a
        sta EDR
@up:    lda EDR
        beq @r
        lda EDTOP
        beq @r
        dec a
        jsr ed_vof
        lda EDVS
        sta EDTOP
        dec EDR
        bra @up
@r:     rts

; ---------- Zeichnen ----------
xf_ed_draw:
        jsr ed_geom
        jsr ed_show
        lda #WX+2               ; Textfeld
        sta RX
        lda #WY+15
        sta RY
        lda CW
        sec
        sbc #4
        sta RW
        lda CH
        sec
        sbc #29
        sta RH
        lda #WHITE
        CALL setcolor
        CALL fillrect
        lda #DKGRAY
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        stz EDR0
        lda #$FFFF
        sta EDR1
        jsr ed_rows
        jmp ed_stat

; Clip fuer Zeichnen ausserhalb des Neuzeichnens (oberstes Fenster)
ed_kwin:
        lda NWIN
        dec a
        CALL recaddr
        sta PB
        ldy #R_X
        lda (PB),y
        sta KL
        ldy #R_W
        clc
        adc (PB),y
        sta KR
        ldy #R_Y
        lda (PB),y
        sta KT
        ldy #R_H
        clc
        adc (PB),y
        sta KB
        lda KB
        cmp #188
        bcc @r
        lda #188
        sta KB
@r:     rts

; Zeilen ab EDR0 zeichnen
ed_rows:
        jsr ed_ptr
        lda EDTOP
        sta EDS
        stz EDR
@row:   lda EDR
        cmp EDROWS
        bcs @end
        cmp EDR1
        bcc @go
@end:   rts
@go:    lda EDR
        cmp EDR0
        bcs @dr
        lda EDS                 ; nur weiterzaehlen
        cmp #$FFFF
        bne *+5
        jmp @nx
        jsr ed_vl
        lda EDN
        sta EDS
        brl @nx
@dr:    lda #ED_X0-1            ; Zeile weiss
        sta RX
        lda EDR
        ldx #ED_LH
        CALL gmul
        clc
        adc #ED_Y0
        sta RY
        sta SY
        lda EDCOLS
        ldx #ED_CW
        CALL gmul
        clc
        adc #2
        sta RW
        lda #ED_LH
        sta RH
        lda #WHITE
        CALL setcolor
        CALL fillrect
        lda EDS
        cmp #$FFFF
        beq @nx
        jsr ed_vl
        jsr ed_line             ; Zeichen
        lda EDCUR               ; Cursor in dieser Zeile?
        cmp EDS
        bcc @nc
        lda EDN
        cmp #$FFFF
        beq @cu
        lda EDCUR
        cmp EDN
        bcs @nc
@cu:    lda EDPR
        bne @nc
        lda EDCUR
        sec
        sbc EDS
        ldx #ED_CW
        CALL gmul
        clc
        adc #ED_X0-1
        sta RX
        lda EDR
        ldx #ED_LH
        CALL gmul
        clc
        adc #ED_Y0
        sta RY
        lda #1
        sta RW
        lda #ED_LH-1
        sta RH
        lda #BLACK
        CALL setcolor
        CALL fillrect
@nc:    lda EDN
        sta EDS
@nx:    inc EDR
        jmp @row

; Zeichen EDS..EDE der Zeile EDR ausgeben
ed_line:
        ldy EDS
        ldx #0
@c:     cpy EDE
        bcs @d
        cpx #96
        bcs @d
        lda [PSRC],y
        and #$00FF
        jsr ed_map
        sep #$20
        STALX EDRB+1
        rep #$20
        inx
        iny
        bra @c
@d:     stx EDK
        lda EDK
        beq @r
        lda #BLACK
        CALL setcolor
        lda #ED_X0
        sta SX
        lda #ED_CW
        sta WCELL
        lda #EDRB+1
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        lda #1                  ; schneller Weg (schwarz auf weiss)
        sta WFAST
        lda EDK
        JSLF xf_cells
        stz WFAST
@r:     jmp ed_selov

; Auswahl in dieser Zeile weiss auf blau
ed_selov:
        lda EDSEL
        cmp #$FFFF
        bne *+5
        jmp @r
        jsr ed_selr
        lda EDA
        cmp EDS
        bcs @a
        lda EDS
@a:     sta EDQ                 ; von
        lda EDB
        cmp EDE
        bcc @b
        lda EDE
@b:     sta EDQ2                ; bis
        cmp EDQ
        beq @r
        bcc @r
        lda SY
        sta RY
        lda EDQ
        sec
        sbc EDS
        ldx #ED_CW
        CALL gmul
        clc
        adc #ED_X0
        sta RX
        sta SX
        lda EDQ2
        sec
        sbc EDQ
        ldx #ED_CW
        CALL gmul
        sta RW
        lda #ED_LH
        sta RH
        lda #NAVY
        CALL setcolor
        CALL fillrect
        ldy EDQ
        ldx #0
@c:     cpy EDQ2
        bcs @d
        lda [PSRC],y
        and #$00FF
        jsr ed_map
        sep #$20
        STALX EDRB+1
        rep #$20
        inx
        iny
        bra @c
@d:     stx EDK
        lda #WHITE
        CALL setcolor
        lda #EDRB+1
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        lda EDK
        JSLF xf_cells
@r:     rts

; Zeichen -> Code der Schrift (Umlaute Mac Roman und Latin-1)
ed_map: cmp #$80
        bcs @x
        cmp #' '
        bcs @r
        lda #' '
@r:     rts
@x:     phx
        sta EDQ
        ldx #0
@l:     TBL ed_um
        and #$00FF
        beq @q
        cmp EDQ
        beq @f
        inx
        inx
        bra @l
@f:     inx
        TBL ed_um
        and #$00FF
        plx
        rts
@q:     plx
        lda #'?'
        rts
; Paare: Zeichen, Code der Schrift (ae oe ue Ae Oe Ue ss)
ed_um:  .byte $8A,$80,$9A,$81,$9F,$82,$80,$83,$85,$84,$86,$85,$A7,$86
        .byte $E4,$80,$F6,$81,$FC,$82,$C4,$83,$D6,$84,$DC,$85,$DF,$86,0,0

; Statuszeile
ed_stat:
        lda CH
        sec
        sbc #13
        clc
        adc #WY
        sta RY
        lda #WX+2
        sta RX
        lda CW
        sec
        sbc #4
        sta RW
        lda #11
        sta RH
        lda #GRAY
        CALL setcolor
        CALL fillrect
        lda RY
        inc a
        sta SY
        lda #WX+5
        sta SX
        lda #BLACK
        CALL setcolor
        jsr cb_clr
        lda EDPR
        beq @m
        dec a
        asl
        tax
        TBL ed_tpr
        pha
        lda EDPR
        dec a
        asl
        tax
        TBL ed_tpr_en
        tax
        pla
        jsr cb_sl
        ldx #0                  ; Eingabe (zu lang: Ende zeigen)
        lda EDIN
        cmp #36
        bcc @p
        sec
        sbc #35
        tax
@p:     cpx EDIN
        bcs @pe
        lda EDIN+2,x
        and #$00FF
        jsr cb_ch
        inx
        bra @p
@pe:    lda #'_'
        jsr cb_ch
        jmp cb_draw
@m:     lda EDMSG
        beq @z
        cmp #ed_trep            ; "n ersetzt": Zahl davor
        bne @m2
        lda EDRCNT
        ldx #0
        jsr cb_num
        lda EDMSG
@m2:    ldx EDMSGE
        jsr cb_sl
        jmp cb_draw
@z:     lda #ed_tln             ; Zeile, Spalte
        ldx #ed_tln_en
        jsr cb_sl
        jsr ed_ptr
        lda EDLCP               ; ab dem Merkpunkt zaehlen
        cmp EDCUR
        beq @lq
        bcc @lq
        stz EDLCP
        lda #1
        sta EDLCN
@lq:    ldy EDLCP
@lc:    cpy EDCUR
        bcs @le
        lda [PSRC],y
        and #$00FF
        cmp #13
        bne @ln
        inc EDLCN
@ln:    iny
        bra @lc
@le:    sty EDLCP
        lda EDLCN
        ldx #0
        jsr cb_num
        lda #ed_tcol
        ldx #ed_tcol_en
        jsr cb_sl
        lda EDCUR
        jsr ed_ls
        eor #$FFFF
        sec
        adc EDCUR
        inc a
        ldx #0
        jsr cb_num
        lda EDMOD
        beq @h
        lda #ed_tmod
        ldx #ed_tmod_en
        jsr cb_sl
@h:     lda EDSEL              ; Auswahl: Laenge zeigen
        cmp #$FFFF
        beq @h2
        jsr ed_selr
        lda #ed_tsel
        ldx #ed_tsel_en
        jsr cb_sl
        lda EDB
        sec
        sbc EDA
        ldx #0
        jsr cb_num
@h2:    lda #ed_thelp
        ldx #ed_thelp_en
        jsr cb_sl
        jmp cb_draw

; Fenstertitel (app.s draw_title): "Name - Editor"
xf_ed_title:
        lda WIN                 ; ab 29: Bank X5
        cmp #29
        bcc @ed
        JSLF xf_x5_title
        rtl
@ed:    jsr cb_clr
        lda EDNEW
        bne @u
        ldx EDPATH              ; letzter Teil des Pfades
        beq @u
@b:     dex
        bmi @f
        lda EDPATH+2,x
        and #$00FF
        cmp #':'
        bne @b
@f:     inx
@c:     cpx EDPATH
        bcs @e
        lda EDPATH+2,x
        and #$00FF
        jsr cb_ch
        inx
        bra @c
@u:     lda #ed_tun
        ldx #ed_tun_en
        jsr cb_sl
@e:     lda #ed_ttl
        ldx #ed_ttl_en
        jsr cb_sl
        jsr cb_draw
        rtl

; Puffer in dieser Bank (lange Adressen)
EDRB:   .res 100
EDPBUF: .res 132

; ---------- Klick: Cursor setzen, Ziehen markiert, Shift-Klick erweitert ----------
xf_ed_click:
        lda EDPR
        beq @g
        rtl
@g:     jsr ed_geom
        jsr ed_ptr
        stz EDGRP
        lda EDCUR
        sta EDOLD
        CALL lmx
        sta EDX
        CALL lmy
        sta EDY
        sec
        sbc #ED_Y0
        bcs @in
        rtl
@in:    lda EVREC+14
        and #$0200              ; Shift: Auswahl erweitern
        beq @ns
        lda EDSEL
        cmp #$FFFF
        bne @p
        lda EDOLD
        sta EDSEL
        bra @p
@ns:    jsr ed_pos
        lda EDCUR
        sta EDSEL               ; Anker
@p:     jsr ed_pos
        stz EDMSG
        stz EDESC
        jsr ed_kwin
        jsr ed_redraw
        CALL cur_hide
@drag:  pha                     ; Maus gedrueckt halten: Auswahl ziehen
        pea $FFFF
        pea $0000
        lda EVPTR
        pha
        TOOL $0A06              ; GetNextEvent
        CALL bz_ok              ; 2.2.6: wartet auf Eingabe, keine Sanduhr
        pla
        lda EVREC
        cmp #2
        beq @up
        lda EVREC+12
        sec
        sbc DXO
        sta EDX
        lda EVREC+10
        sec
        sbc DYO
        sta EDY
        lda EDCUR
        sta EDT
        jsr ed_pos
        lda EDCUR
        cmp EDT
        beq @drag
        jsr ed_kwin
        jsr ed_redraw
        bra @drag
@up:    CALL cur_show
        lda EDSEL
        cmp EDCUR
        bne @k
        lda #$FFFF
        sta EDSEL
@k:     jsr ed_kwin
        jsr ed_redraw
        jsr ed_stat
        rtl

; Stelle unter EDX/EDY (Fensterkoordinaten) -> EDCUR, EDGOAL
ed_pos: lda EDY
        sec
        sbc #ED_Y0
        bcs @y
        lda #0
@y:     ldx #ED_LH
        CALL gdiv
        cmp EDROWS
        bcc @r0
        lda EDROWS
        dec a
@r0:    sta EDI
        lda EDX
        sec
        sbc #ED_X0-ED_CW/2
        bpl @x
        lda #0
@x:     ldx #ED_CW
        CALL gdiv
        sta EDGOAL
        lda EDTOP
@l:     sta EDS
        ldx EDI
        beq @at
        jsr ed_vl
        lda EDN
        cmp #$FFFF
        beq @end
        dec EDI
        lda EDN
        bra @l
@at:    lda EDS
        jmp ed_col
@end:   lda EDLEN
        sta EDCUR
        rts

; alle Zeilen neu (ohne Statuszeile)
ed_redraw:
        stz EDR0
        lda #$FFFF
        sta EDR1
        jmp ed_rows

; ---------- Tasten ----------
xf_ed_key:
        jsr ed_geom
        jsr ed_ptr
        lda EVREC+2
        and #$00FF
        sta EDK
        lda EDPR
        beq @np
        jmp ed_pkey
@np:    lda EDCUR
        sta EDOLD
        lda EDTOP
        sta EDT
        stz EDALL
        lda KEYC
        cmp #$1B
        bne @ne
        jmp ed_esc
@ne:    stz EDESC
        stz EDMSG
        lda EVREC+14
        and #$0100              ; Apfel
        beq @na
        jmp ed_akey
@na:    lda EDK                 ; Umlaut (Mac Roman, oberes Bit)
        cmp #$80
        bcc @na2
        jsr ed_isum
        bcs @umi
        rtl
@umi:   lda EDK
        jmp ed_typ
@na2:   lda KEYC
        cmp #$08
        beq @mv
        cmp #$15
        beq @mv
        cmp #$0B
        beq @mv
        cmp #$0A
        beq @mv
        cmp #$7F
        beq @dl
        cmp #$04                ; Strg-D: rechts loeschen
        beq @dl
        cmp #$0D
        beq @ty
        lda EVREC+14
        and #$1000              ; Strg
        bne @nop
        lda EDK
        cmp #' '
        bcc @nop
        cmp #$7F
        bcs @nop
@ty:    jmp ed_typ
@dl:    jmp ed_kdel
@mv:    jmp ed_kmov
@nop:   rtl

; Zeichen A tippen (ersetzt eine Auswahl)
ed_typ: sta EDQ2
        jsr ed_rochk
        bcc @w
        rtl
@w:     lda EDSEL
        cmp #$FFFF
        beq @t1
        jsr ed_snap
        lda #1                  ; Weitertippen gehoert zur selben Gruppe
        sta EDGRP
        jsr ed_delsel
        lda EDQ2
        jsr ed_ins
        jmp ed_fulled
@t1:    lda EDGRP               ; neue Tipp-Gruppe: Rueckgaengig-Stand merken
        cmp #1
        beq @t2
        jsr ed_snap
        lda #1
        sta EDGRP
@t2:    lda #1
        jsr ed_pre
        lda EDQ2
        cmp #13
        bne @t3
        lda #$FFFF              ; neue Zeile: alles darunter
        sta EDNL
        lda #13
@t3:    jsr ed_ins
        bcc ed_edit
        rtl

; Delete / Strg-D
ed_kdel:
        jsr ed_rochk
        bcc @w
        rtl
@w:     lda EDSEL
        cmp #$FFFF
        beq @d1
        jsr ed_snap
        stz EDGRP
        jsr ed_delsel
        jmp ed_fulled
@d1:    lda EDGRP
        cmp #2
        beq @d2
        jsr ed_snap
        lda #2
        sta EDGRP
@d2:    lda KEYC
        cmp #$7F
        bne @d3
        lda EDCUR
        beq @no
        dec EDCUR
        bra @d4
@d3:    lda EDCUR
        cmp EDLEN
        bcs @no
@d4:    lda #$FFFF
        jsr ed_pre
        jsr ed_del
        bra ed_edit
@no:    rtl

; nach Einfuegen/Loeschen eines Zeichens: nur betroffene Zeilen
ed_edit:
        lda #1
        sta EDMOD
        jsr ed_goal
        jsr ed_show
        jsr ed_kwin
        lda EDTOP
        cmp EDT
        bne @all
        lda EDOLD               ; ab der Zeile vor der Aenderung neu
        cmp EDCUR
        bcc @o1
        lda EDCUR
@o1:    jsr ed_rowa
        ldx EDDL                ; Loeschen: Wort kann in die Zeile davor rutschen
        bpl @o2
        dec a
        bpl @o2
        lda #0
@o2:    sta EDR0
        lda EDNL                ; Zeilen der naechsten Textzeile unveraendert?
        cmp #$FFFF
        beq @o3
        clc
        adc EDDL
        jsr ed_rowa
        cmp EDRNB
        bne @o3
        sta EDR1                ; dann nur bis dahin
@o3:    jsr ed_rows
        lda #$FFFF
        sta EDR1
        jsr ed_stat
        rtl
@all:   jsr ed_redraw
        jsr ed_stat
        rtl

; groessere Aenderung: alles neu
ed_fulled:
        lda #1
        sta EDMOD
        jsr ed_goal
        jsr ed_show
        jsr ed_kwin
        jsr ed_redraw
        jsr ed_stat
        rtl

; Pfeile (mit Apfel, Wahl, Shift)
ed_kmov:
        stz EDGRP
        lda EVREC+14
        and #$0200              ; Shift: Auswahl
        beq @m0
        lda EDSEL
        cmp #$FFFF
        bne @m1
        lda EDCUR
        sta EDSEL
        bra @m1
@m0:    lda EDSEL
        cmp #$FFFF
        beq @m1
        lda #$FFFF
        sta EDSEL
        inc EDALL
@m1:    jsr ed_move
        bcc @v
        jsr ed_goal
@v:     jsr ed_show
        jsr ed_kwin
        lda EDSEL
        cmp #$FFFF
        bne @all
        lda EDALL
        bne @all
        lda EDTOP
        cmp EDT
        beq @mv1
        jsr ed_scroll           ; um eine Zeile: Bild verschieben
        bcs @all
        jsr ed_rowof
        jsr ed_one
        jsr ed_old
        jsr ed_stat
        rtl
@mv1:   jsr ed_rowof            ; nur alte und neue Cursorzeile
        jsr ed_one
        jsr ed_old
        jsr ed_stat
        rtl
@all:   jsr ed_redraw
        jsr ed_stat
        rtl

; Cursor bewegen (KEYC, EVREC+14). C=1 waagrecht (Spalte merken)
ed_move:
        lda EVREC+14
        and #$0100
        bne @ap
        lda KEYC
        cmp #$08
        bne @r
        lda EVREC+14
        and #$0800              ; Wahl: Wort
        beq @l1
        jsr ed_wleft
        brl @h
@l1:    lda EDCUR
        beq @h
        dec EDCUR
        bra @h
@r:     cmp #$15
        bne @u
        lda EVREC+14
        and #$0800
        beq @r1
        jsr ed_wright
        bra @h
@r1:    lda EDCUR
        cmp EDLEN
        bcs @h
        inc EDCUR
        bra @h
@u:     cmp #$0B
        bne @d
        jsr ed_up
        clc
        rts
@d:     jsr ed_down
        clc
        rts
@ap:    lda KEYC
        cmp #$08
        bne @a1
        lda EDCUR               ; Zeilenanfang
        jsr ed_vof
        lda EDVS
        sta EDCUR
        bra @h
@a1:    cmp #$15
        bne @a2
        lda EDCUR               ; Zeilenende
        jsr ed_vof
        jsr ed_maxp
        sta EDCUR
        bra @h
@a2:    cmp #$0B
        bne @a3
        lda EDROWS              ; Seite hoch
        sta EDI
@pu:    jsr ed_up
        dec EDI
        bne @pu
        clc
        rts
@a3:    lda EDROWS              ; Seite runter
        sta EDI
@pd:    jsr ed_down
        dec EDI
        bne @pd
        clc
        rts
@h:     sec
        rts

; nur lesen? C=1 (Meldung)
ed_rochk:
        lda EDRO
        bne @y
        clc
        rts
@y:     lda #ed_tro
        ldx #ed_tro_en
        jsr ed_smsg
        sec
        rts

; Apfel-Tasten
ed_akey:
        lda KEYC
        cmp #$08
        beq @mv
        cmp #$15
        beq @mv
        cmp #$0B
        beq @mv
        cmp #$0A
        bne @l
@mv:    jmp ed_kmov
@l:     and #$005F
        sta EDQ
        ldx #0
@f:     TBL ed_acmd
        and #$00FF
        beq @no
        cmp EDQ
        beq @hit
        inx
        inx
        inx
        bra @f
@hit:   inx
        TBL ed_acmd
        pha                     ; rts-Sprung (Adresse - 1)
        rts
@no:    rtl
ed_acmd:
        .byte 'S'
        .addr ed_cs-1
        .byte 'N'
        .addr ed_cn-1
        .byte 'A'
        .addr ed_ca-1
        .byte 'C'
        .addr ed_cc-1
        .byte 'X'
        .addr ed_cx-1
        .byte 'V'
        .addr ed_cv-1
        .byte 'Z'
        .addr ed_cz-1
        .byte 'F'
        .addr ed_cf-1
        .byte 'G'
        .addr ed_cg-1
        .byte 'R'
        .addr ed_cr-1
        .byte 'P'
        .addr ed_cp-1
        .byte 'E'
        .addr ed_ce-1
        .byte 'M'
        .addr ed_cm-1
        .byte 'L'
        .addr ed_cl-1
        .byte 0

; Apfel-E: Vorlage fuer eine E-Mail einfuegen (Schreibmarke hinter "An: ")
ed_ce:  jsr ed_rochk
        bcs @r
        jsr ed_snap
        stz EDGRP
        lda EDSEL
        cmp #$FFFF
        beq @i
        jsr ed_delsel
@i:     lda EDCUR
        pha
        ldx #0
@l:     phx
        lda LANG
        beq @d
        TBL ed_tmple
        bra @c
@d:     TBL ed_tmpl
@c:     and #$00FF
        beq @e
        pha
        jsr ed_ptr
        pla
        jsr ed_ins
        plx
        inx
        bra @l
@e:     plx
        pla
        clc
        adc #4
        sta EDCUR
        jmp ed_fulled
@r:     rtl
; Apfel-M: Text als E-Mail senden (Konto aus about:email)
ed_cm:  lda #ed_tsend
        ldx #ed_tsend_en
        jsr ed_smsg
        JSLF xf_mail_send
        asl
        tax
        TBL ed_mres
        pha
        TBL ed_mrese
        tax
        pla
        jsr ed_smsg
        rtl

ed_cs:  jsr ed_save
        rtl
ed_cn:  lda EDMOD               ; neu
        beq @nw
        lda #ed_tbusy
        ldx #ed_tbusy_en
        jsr ed_smsg
        rtl
@nw:    jsr ed_clear
        CALL redraw_win
        rtl
ed_ca:  stz EDSEL               ; alles markieren
        lda EDLEN
        sta EDCUR
        stz EDGRP
        jsr ed_show
        jsr ed_kwin
        jsr ed_redraw
        jsr ed_stat
        rtl
ed_cc:  jsr ed_copy             ; kopieren
        rtl
ed_cx:  jsr ed_rochk            ; ausschneiden
        bcs @r
        lda EDSEL
        cmp #$FFFF
        beq @r
        jsr ed_copy
        jsr ed_snap
        stz EDGRP
        jsr ed_delsel
        jmp ed_fulled
@r:     rtl
ed_cv:  jsr ed_rochk            ; einfuegen
        bcs @r
        lda EDCLEN
        beq @r
        jsr ed_snap
        stz EDGRP
        lda EDSEL
        cmp #$FFFF
        beq @i
        jsr ed_delsel
@i:     jsr ed_paste
        jmp ed_fulled
@r:     rtl
ed_cz:  lda EDUOK               ; rueckgaengig (nochmal = wiederholen)
        beq @r
        jsr ed_swap
        lda #$FFFF
        sta EDSEL
        stz EDGRP
        jmp ed_fulled
@r:     lda #ed_tnoun
        ldx #ed_tnoun_en
        jsr ed_smsg
        rtl
ed_cf:  lda #2                  ; suchen
        jmp ed_prstart
ed_cl:  lda #5                  ; 2.1.85: Gehe zu Zeile
        jmp ed_prstart
; Zahl in EDIN -> Zeile; Schreibmarke an ihren Anfang
ed_goline:
        stz EDQ
        ldx #0
@d:     cpx EDIN
        bcs @g
        lda EDIN+2,x
        and #$00FF
        sec
        sbc #'0'
        cmp #10
        bcs @nd
        pha
        lda EDQ                 ; EDQ = EDQ*10 + Ziffer
        asl
        sta EDI
        asl
        asl
        clc
        adc EDI
        sta EDQ
        pla
        clc
        adc EDQ
        sta EDQ
@nd:    inx
        bra @d
@g:     jsr ed_ptr
        ldy #0
        lda #1
        sta EDI                 ; aktuelle Zeile
@l:     lda EDI
        cmp EDQ
        bcs @hit
        cpy EDLEN
        bcs @hit
        lda [PSRC],y
        and #$00FF
        iny
        cmp #13
        bne @l
        inc EDI
        bra @l
@hit:   sty EDCUR
        lda #$FFFF
        sta EDSEL
        stz EDLCP               ; Zeilenzaehler neu
        lda #1
        sta EDLCN
        jsr ed_goal
        jsr ed_show
        jsr ed_kwin
        jsr ed_redraw
        jsr ed_stat
        rtl
ed_cg:  lda EDFIND              ; weitersuchen
        bne *+5
        jmp ed_cf
        jsr ed_findn
        rtl
ed_cr:  jsr ed_rochk            ; ersetzen
        bcs @r
        lda #3
        jmp ed_prstart
@r:     rtl
ed_cp:  jsr ed_print            ; drucken
        rtl

; Auswahl -> EDA (Anfang) / EDB (Ende)
ed_selr:
        lda EDSEL
        cmp EDCUR
        bcc @a
        lda EDCUR
        sta EDA
        lda EDSEL
        sta EDB
        rts
@a:     sta EDA
        lda EDCUR
        sta EDB
        rts

; Auswahl loeschen
ed_delsel:
        jsr ed_selr
        jsr ed_ptr
        lda EDB
        sec
        sbc EDA
        sta EDQ3
        ldx EDB
        ldy EDA
        lda EDLEN
        sec
        sbc EDB
        jsr ed_mmove
        lda EDLEN
        sec
        sbc EDQ3
        sta EDLEN
        lda EDA
        sta EDCUR
        lda #$FFFF
        sta EDSEL
        stz EDLCP               ; Zeilenzaehler neu
        lda #1
        sta EDLCN
        rts

; Auswahl in die Ablage (eigener Griff)
ed_copy:
        lda EDSEL
        cmp #$FFFF
        bne @g
        rts
@g:     jsr ed_selr
        lda EDCH
        ora EDCH+2
        beq @n
        lda EDCH+2
        pha
        lda EDCH
        pha
        TOOL $1002              ; DisposeHandle
        stz EDCH
        stz EDCH+2
@n:     stz EDCLEN
        lda EDB
        sec
        sbc EDA
        bne *+5
        jmp @r
        sta EDQ
        pha
        pha
        pea $0000
        lda EDQ
        pha
        lda USERID
        pha
        pea $C018
        pea $0000
        pea $0000
        TOOL $0902              ; NewHandle
        pla
        sta EDCH
        pla
        sta EDCH+2
        bcc @ok
        stz EDCH
        stz EDCH+2
        rts
@ok:    lda EDCH
        sta PDST
        lda EDCH+2
        sta PDST+2
        ldy #2
        lda [PDST],y
        tax
        lda [PDST]
        sta PDST
        stx PDST+2
        jsr ed_ptr
        ldx #0
        ldy EDA
@c:     cpy EDB
        bcs @d
        lda [PSRC],y
        phy
        txy
        sep #$20
        sta [PDST],y
        rep #$20
        ply
        inx
        iny
        bra @c
@d:     lda EDQ
        sta EDCLEN
        lda #ed_tcopy
        ldx #ed_tcopy_en
        jsr ed_smsg
@r:     rts

; Ablage von aussen setzen (gemeinsame Zwischenablage, netz.inc):
; A = Laenge, [PSRC] = Text (CR als Zeilenende)
xf_ed_setclip:                  ; (setzt selbst DB = Hauptbank)
        phb
        pha
        sep #$20
        lda MYBANK              ; Direktseite
        pha
        plb
        rep #$20
        pla
        sta EDQ
        lda EDCH
        ora EDCH+2
        beq @n
        lda EDCH+2
        pha
        lda EDCH
        pha
        TOOL $1002              ; DisposeHandle
@n:     stz EDCH
        stz EDCH+2
        stz EDCLEN
        lda EDQ
        beq @r
        pha
        pha
        pea $0000
        lda EDQ
        pha
        lda USERID
        pha
        pea $C018
        pea $0000
        pea $0000
        TOOL $0902              ; NewHandle
        pla
        sta EDCH
        pla
        sta EDCH+2
        bcc @ok
        stz EDCH
        stz EDCH+2
        bra @r
@ok:    lda EDCH
        sta PDST
        lda EDCH+2
        sta PDST+2
        ldy #2
        lda [PDST],y
        tax
        lda [PDST]
        sta PDST
        stx PDST+2
        ldy #0
@c:     cpy EDQ
        bcs @d
        lda [PSRC],y
        sep #$20
        sta [PDST],y
        rep #$20
        iny
        bra @c
@d:     lda EDQ
        sta EDCLEN
@r:     plb
        rtl
; Ablage lesen: A = Laenge (0 = leer), [PDST] = Text (nur bis zum naechsten Aufruf gueltig)
xf_ed_getclip:                  ; (DB = Hauptbank)
        lda EDCH
        ora EDCH+2
        beq @e
        lda EDCH
        sta PDST
        lda EDCH+2
        sta PDST+2
        ldy #2
        lda [PDST],y
        tax
        lda [PDST]
        sta PDST
        stx PDST+2
        lda EDCLEN
        rtl
@e:     lda #0
        rtl

; Ablage an der Cursorstelle einfuegen
ed_paste:
        jsr ed_ptr
        lda EDLEN
        clc
        adc EDCLEN
        bcs @full
        cmp #ED_MAX+1
        bcc @ok
@full:  lda #ed_tfull
        ldx #ed_tfull_en
        jmp ed_smsg
@ok:    lda EDCH
        sta PDST
        lda EDCH+2
        sta PDST+2
        ldy #2
        lda [PDST],y
        tax
        lda [PDST]
        sta PDST
        stx PDST+2
        lda EDCLEN
        jsr ed_gap
        ldy #0
@c:     cpy EDCLEN
        bcs @d
        lda [PDST],y
        tax
        phy
        tya
        clc
        adc EDCUR
        tay
        txa
        sep #$20
        sta [PSRC],y
        rep #$20
        ply
        iny
        bra @c
@d:     lda EDCUR
        clc
        adc EDCLEN
        sta EDCUR
        stz EDLCP
        lda #1
        sta EDLCN
        rts

; Luecke von A Zeichen an EDCUR (EDLEN waechst)
ed_gap: sta EDQ3
        lda EDCUR
        tax
        clc
        adc EDQ3
        tay
        lda EDLEN
        sec
        sbc EDCUR
        jsr ed_mmove
        lda EDQ3
        sta EDQ
        lda EDLEN
        clc
        adc EDQ
        sta EDLEN
        rts

; ---------- Rueckgaengig: Stand vor der Aenderungsgruppe ----------
ed_umem:
        lda EDUH
        ora EDUH+2
        bne @p
        pha
        pha
        pea $0000
        pea $8000
        lda USERID
        pha
        pea $C018
        pea $0000
        pea $0000
        TOOL $0902
        pla
        sta EDUH
        pla
        sta EDUH+2
        bcc @p
        stz EDUH
        stz EDUH+2
        sec
        rts
@p:     lda EDUH
        sta PDST
        lda EDUH+2
        sta PDST+2
        ldy #2
        lda [PDST],y
        tax
        lda [PDST]
        sta PDST
        stx PDST+2
        clc
        rts
ed_snap:
        jsr ed_umem
        bcs @r
        jsr ed_ptr
        ldy #0
@c:     cpy EDLEN
        bcs @d
        lda [PSRC],y
        sta [PDST],y
        iny
        iny
        bra @c
@d:     lda EDLEN
        sta EDULEN
        lda EDCUR
        sta EDUCUR
        lda #1
        sta EDUOK
@r:     rts
ed_swap:
        jsr ed_umem
        bcs @r
        jsr ed_ptr
        lda EDLEN
        cmp EDULEN
        bcs @m
        lda EDULEN
@m:     sta EDQ
        ldy #0
@c:     cpy EDQ
        bcs @d
        lda [PSRC],y
        tax
        lda [PDST],y
        sta [PSRC],y
        txa
        sta [PDST],y
        iny
        iny
        bra @c
@d:     stz EDLCP
        lda #1
        sta EDLCN
        lda EDLEN
        ldx EDULEN
        stx EDLEN
        sta EDULEN
        lda EDCUR
        ldx EDUCUR
        stx EDCUR
        sta EDUCUR
        lda EDCUR
        cmp EDLEN
        bcc @r
        lda EDLEN
        sta EDCUR
@r:     rts

; ---------- Suchen ----------
; naechste Fundstelle von EDFIND ab dem Cursor (Gross/klein egal), sonst von vorn
ed_findn:
        jsr ed_ptr
        lda EDCUR
        jsr ed_fpos
        bcc @hit
        lda #0
        jsr ed_fpos
        bcc @hit
        lda #ed_tnf
        ldx #ed_tnf_en
        jmp ed_smsg
@hit:   sta EDSEL
        clc
        adc EDFIND
        sta EDCUR
        jsr ed_goal
        jsr ed_show
        jsr ed_kwin
        jsr ed_redraw
        jmp ed_stat
; ab A suchen: C=0 gefunden (A = Stelle)
ed_fpos:
        sta EDI
@l:     lda EDI
        clc
        adc EDFIND
        bcs @no
        cmp EDLEN
        beq @t
        bcs @no
@t:     ldx #0
        ldy EDI
@c:     cpx EDFIND
        bcs @y
        lda [PSRC],y
        jsr ed_low
        sta EDQ
        lda EDFIND+2,x
        jsr ed_low
        cmp EDQ
        bne @n
        inx
        iny
        bra @c
@n:     inc EDI
        bra @l
@y:     lda EDI
        clc
        rts
@no:    sec
        rts
ed_low: and #$00FF
        cmp #'A'
        bcc @r
        cmp #'Z'+1
        bcs @r
        ora #$20
@r:     rts

; alle Fundstellen ersetzen
ed_repall:
        lda EDFIND
        bne @g
        rts
@g:     jsr ed_snap
        stz EDGRP
        stz EDK
        stz EDT2
@l:     jsr ed_ptr
        lda EDT2
        jsr ed_fpos
        bcs @e
        sta EDCUR               ; Fundstelle weg, Ersatz hinein
        sta EDSEL
        clc
        adc EDFIND
        sta EDCUR
        jsr ed_delsel
        lda EDLEN
        clc
        adc EDREPL
        cmp #ED_MAX+1
        bcs @e
        lda EDREPL
        jsr ed_gap
        ldx #0
        ldy EDCUR
@c:     cpx EDREPL
        bcs @d
        lda EDREPL+2,x
        sep #$20
        sta [PSRC],y
        rep #$20
        inx
        iny
        bra @c
@d:     tya
        sta EDCUR
        sta EDT2
        inc EDK
        bra @l
@e:     lda #$FFFF
        sta EDSEL
        lda #1
        sta EDMOD
        jsr ed_show
        jsr ed_kwin
        jsr ed_redraw
        lda EDK
        sta EDRCNT
        lda #ed_trep
        ldx #ed_trep_en
        jmp ed_smsg

; ---------- Drucken (.PRINTER, CR LF, Seitenvorschub am Ende) ----------
ed_print:
        lda #3                  ; Open .PRINTER (schreiben)
        sta EDPB
        lda #ed_tprn
        sta EDPB+4
        phk
        phk
        pla
        and #$00FF
        sta EDPB+6
        lda #2
        sta EDPB+8
        lda #$2010
        jsr ed_gs
        bcc @o
        lda #ed_tnoprn
        ldx #ed_tnoprn_en
        jmp ed_smsg
@o:     lda EDPB+2
        sta EDREF
        jsr ed_ptr
        ldy #0
        ldx #0
@c:     cpy EDLEN
        bcs @e
        lda [PSRC],y
        and #$00FF
        cmp #13
        bne @p
        jsr ed_pb
        lda #10
@p:     jsr ed_pb
        iny
        bra @c
@e:     lda #13
        jsr ed_pb
        lda #10
        jsr ed_pb
        lda #12                 ; Seitenvorschub
        jsr ed_pb
        jsr ed_pflush
        jsr ed_close
        lda #ed_tprinted
        ldx #ed_tprinted_en
        jmp ed_smsg
; Byte A in den Druckpuffer (X = Fuellstand)
ed_pb:  sep #$20
        STALX EDPBUF
        rep #$20
        inx
        cpx #128
        bcc @r
        jsr ed_pflush
@r:     rts
ed_pflush:
        phy
        stx EDQ
        lda #4
        sta EDPB
        lda EDREF
        sta EDPB+2
        lda #EDPBUF
        sta EDPB+4
        phk
        phk
        pla
        and #$00FF
        sta EDPB+6
        lda EDQ
        sta EDPB+8
        stz EDPB+10
        lda #$2013
        jsr ed_gs
        ldx #0
        ply
        rts

; ---------- Eingabe in der Statuszeile ----------
; A = Art: 1 Dateiname, 2 Suchen, 3 Ersetzen (was), 4 Ersetzen (durch)
ed_prstart:
        sta EDPR
        ldx #0                  ; Vorgabe in EDIN
        cmp #5                  ; 2.1.85: Gehe zu Zeile - leer
        bne @n0
        stz EDIN
        bra @s
@n0:    cmp #1
        bne @n1
@p1:    lda EDPATH,x
        sta EDIN,x
        inx
        inx
        cpx #66
        bcc @p1
        bra @s
@n1:    cmp #4
        beq @n4
@p2:    lda EDFIND,x
        sta EDIN,x
        inx
        inx
        cpx #42
        bcc @p2
        bra @s
@n4:    lda EDREPL,x
        sta EDIN,x
        inx
        inx
        cpx #42
        bcc @n4
@s:     jsr ed_kwin
        jsr ed_stat
        rtl

; vor einer Aenderung an EDCUR (A = +1 einfuegen, -1 loeschen): Anfang der
; naechsten Textzeile (EDNL, $FFFF = keine/Zeilenende betroffen) und ihre Zeile
ed_pre: sta EDDL
        lda #$FFFF
        sta EDNL
        ldy EDCUR
@l:     cpy EDLEN
        bcs @r
        lda [PSRC],y
        and #$00FF
        cmp #13
        beq @cr
        iny
        bra @l
@cr:    cpy EDCUR               ; CR selbst wird geloescht: alles
        beq @r
        iny
        tya
        sta EDNL
        jsr ed_rowa
        sta EDRNB
@r:     rts

; erste Zeile hat sich um genau eine Bildschirmzeile verschoben (EDT -> EDTOP)?
; Dann den Textbereich auf dem Schirm verschieben und die neue Zeile zeichnen.
; C=1: geht nicht (anders verschoben, Fenster nicht ganz sichtbar)
ed_scroll:
        lda OFFON
        beq *+5
        jmp @no
        lda EDT
        jsr ed_vl
        lda EDN
        cmp EDTOP
        bne @up
        stz EDSD                ; runter: Inhalt nach oben
        bra @go
@up:    lda EDTOP
        jsr ed_vl
        lda EDN
        cmp EDT
        bne @no
        lda #1
        sta EDSD
@go:    lda NWIN
        dec a
        CALL recaddr
        sta PB
        ldy #R_X
        lda (PB),y
        clc
        adc #ED_X0-1-WX
        bmi @no
        sta EDSX
        lda EDCOLS
        ldx #ED_CW
        CALL gmul
        clc
        adc #2
        clc
        adc EDSX
        cmp #320
        bcs @no
        inc a
        lsr
        sta EDBL
        lda EDSX
        lsr
        sta EDSX
        lda EDBL
        sec
        sbc EDSX
        sta EDBL
        ldy #R_Y
        lda (PB),y
        clc
        adc #ED_Y0-WY
        bmi @no
        sta EDSY
        lda EDROWS
        ldx #ED_LH
        CALL gmul
        sta EDSH
        clc
        adc EDSY
        cmp #188
        bcc @ok
@no:    sec
        rts
@ok:    lda EDSD
        bne @cu
        lda EDSY                ; runter: Zeile y+LH -> y, von oben
        ldx #160
        CALL gmul
        clc
        adc #$2000
        adc EDSX
        sta EDSA                ; Ziel
        clc
        adc #ED_LH*160
        sta EDSB                ; Quelle
        lda EDSH
        sec
        sbc #ED_LH
        sta EDSC
        phb
@d:     lda EDBL
        dec a
        ldx EDSB
        ldy EDSA
        .byte $54,$E1,$E1       ; mvn $E1,$E1
        jsr ed_dbm
        lda EDSA
        clc
        adc #160
        sta EDSA
        lda EDSB
        clc
        adc #160
        sta EDSB
        dec EDSC
        bne @d
        plb
        lda EDROWS
        dec a
        jsr ed_one
        clc
        rts
@cu:    lda EDSY                ; hoch: Zeile y-LH -> y, von unten
        clc
        adc EDSH
        dec a
        ldx #160
        CALL gmul
        clc
        adc #$2000
        adc EDSX
        sta EDSA
        sec
        sbc #ED_LH*160
        sta EDSB
        lda EDSH
        sec
        sbc #ED_LH
        sta EDSC
        phb
@u:     lda EDBL
        dec a
        ldx EDSB
        ldy EDSA
        .byte $54,$E1,$E1       ; mvn $E1,$E1
        jsr ed_dbm
        lda EDSA
        sec
        sbc #160
        sta EDSA
        lda EDSB
        sec
        sbc #160
        sta EDSB
        dec EDSC
        bne @u
        plb
        lda #0
        jsr ed_one
        clc
        rts
; Datenbank wieder Hauptbank (nach MVN)
ed_dbm: sep #$20
        lda MYBANK
        pha
        plb
        rep #$20
        rts

; Bildschirmzeile des Cursors (EDCUR) -> A (oder EDROWS)
ed_rowof:
        lda EDCUR
ed_rowa:
        sta EDQ
        lda EDTOP
        stz EDI
@l:     sta EDS
        jsr ed_vl
        lda EDN
        cmp #$FFFF
        beq @y
        lda EDQ
        cmp EDN
        bcc @y
        inc EDI
        lda EDI
        cmp EDROWS
        bcs @y
        lda EDN
        bra @l
@y:     lda EDI
        rts

; nur Zeile A neu zeichnen (sofern sichtbar)
ed_one: cmp EDROWS
        bcs @r
        sta EDR0
        inc a
        sta EDR1
        jsr ed_rows
        lda #$FFFF
        sta EDR1
@r:     rts
; alte Cursorzeile (Cursor steht wieder auf dem neuen Platz)
ed_old: pha
        lda EDCUR
        pha
        lda EDOLD
        sta EDCUR
        jsr ed_rowof
        sta EDI
        pla
        sta EDCUR
        pla
        lda EDI
        jmp ed_one

; Zeichen A an der Cursorstelle einfuegen. C=1 kein Platz
ed_ins: sta EDQ
        lda EDRO
        bne @full
        lda EDLEN
        cmp #ED_MAX
        bcs @full
        lda EDQ
        pha
        lda #1                  ; Platz schaffen (Blockverschiebung)
        jsr ed_gap
        ldy EDCUR
        pla
        sta EDQ
        sep #$20
        sta [PSRC],y
        rep #$20
        and #$00FF
        cmp #13                 ; Zeilenzaehler der Statuszeile
        bne @n
        lda EDLCP
        cmp EDCUR
        bcc @n
        beq @n
        inc EDLCN
@n:     lda EDLCP
        cmp EDCUR
        bcc @n2
        beq @n2
        inc EDLCP
@n2:    inc EDCUR
        clc
        rts
@full:  lda #ed_tfull
        ldx #ed_tfull_en
        jsr ed_smsg
        sec
        rts

; Zeichen an der Cursorstelle entfernen
ed_del: lda EDRO
        bne @r
        ldy EDCUR               ; Zeilenzaehler: geloeschtes CR vor dem Merkpunkt?
        lda [PSRC],y
        and #$00FF
        cmp #13
        bne @n
        lda EDCUR
        cmp EDLCP
        bcs @n
        dec EDLCN
@n:     lda EDCUR
        cmp EDLCP
        bcs @n2
        dec EDLCP
@n2:    lda EDCUR               ; Rest eins nach vorn
        inc a
        tax
        lda EDLEN
        sec
        sbc EDCUR
        dec a
        ldy EDCUR
        jsr ed_mmove
        dec EDLEN
@r:     rts

; Text verschieben: X = Quelle, Y = Ziel (Stellen im Text), A = Anzahl
ed_mmove:
        sta EDMC
        cmp #0
        beq @r
        stx EDMS
        sty EDMD
        lda EDP+2
        xba
        ora EDP+2
        jsr ed_mpatch
        lda EDMD
        cmp EDMS
        bcc @dn
        lda EDMS                ; nach hinten: von oben (MVP)
        clc
        adc EDMC
        dec a
        clc
        adc EDP
        tax
        lda EDMD
        clc
        adc EDMC
        dec a
        clc
        adc EDP
        tay
        lda EDMC
        dec a
        phb
        jsr ed_mvp
        plb
        rts
@dn:    lda EDMS                ; nach vorn: von unten (MVN)
        clc
        adc EDP
        tax
        lda EDMD
        clc
        adc EDP
        tay
        lda EDMC
        dec a
        phb
        jsr ed_mvn
        plb
@r:     rts
; Bankbytes A (hoch: Ziel, tief: Quelle) in MVN/MVP eintragen
ed_mpatch:
        sta EDMB
        phk
        phk
        pla
        and #$00FF
        sta LP2+2
        lda #ed_mvn+1
        sta LP2
        lda EDMB
        xba                     ; Befehl: Ziel, Quelle
        sta [LP2]
        lda #ed_mvp+1
        sta LP2
        lda EDMB
        xba
        sta [LP2]
        rts
ed_mvn: .byte $54,0,0
        rts
ed_mvp: .byte $44,0,0
        rts

; Umlaut der Tastatur (Mac Roman)? C=1 ja
ed_isum:
        ldx #0
@l:     cpx #14
        bcs @n
        TBL ed_um
        and #$00FF
        cmp EDK
        beq @y
        inx
        inx
        bra @l
@y:     sec
        rts
@n:     clc
        rts

ed_up:  lda EDCUR
        jsr ed_vof
        lda EDVS
        beq @r
        dec a
        jsr ed_vof
        lda EDVS
        jsr ed_col
@r:     rts
ed_down:
        lda EDCUR
        jsr ed_vof
        lda EDN
        cmp #$FFFF
        beq @r
        jsr ed_col
@r:     rts
; Wort links/rechts
ed_wleft:
        ldy EDCUR
@s:     cpy #0                  ; Leerzeichen davor ueberspringen
        beq @e
        dey
        lda [PSRC],y
        and #$00FF
        cmp #'!'
        bcc @s
@w:     cpy #0
        beq @e
        dey
        lda [PSRC],y
        and #$00FF
        cmp #'!'
        bcs @w
        iny
@e:     sty EDCUR
        rts
ed_wright:
        ldy EDCUR
@w:     cpy EDLEN
        bcs @e
        lda [PSRC],y
        and #$00FF
        cmp #'!'
        bcc @s
        iny
        bra @w
@s:     cpy EDLEN
        bcs @e
        lda [PSRC],y
        and #$00FF
        cmp #'!'
        bcs @e
        iny
        bra @s
@e:     sty EDCUR
        rts

; Esc: bei Aenderungen erst nachfragen
ed_esc: lda EDMOD
        beq @cl
        lda EDESC
        bne @cl
        inc EDESC
        lda #ed_tesc
        ldx #ed_tesc_en
        jsr ed_smsg
        rtl
@cl:    jsr ed_free
        jsr ed_clear
        CALL close_win
        rtl

; Tasten waehrend der Eingabe des Dateinamens
ed_pkey:
        lda KEYC
        cmp #$1B
        bne @k1
        stz EDPR
        bra @st
@k1:    cmp #$0D
        bne @k2
        jmp ed_pdone
@k2:    cmp #$7F
        bne @k3
        lda EDIN
        beq @st
        dec EDIN
        bra @st
@k3:    lda EDK                 ; Umlaute erlaubt (Suchen)
        cmp #$80
        bcc @k4
        jsr ed_isum
        bcc @st
        lda EDK
        bra @k5
@k4:    cmp #' '
        bcc @st
        cmp #$7F
        bcs @st
@k5:    ldx EDIN
        ldy #63
        pha
        lda EDPR
        cmp #1
        beq @mx
        ldy #40
@mx:    pla
        sty EDQ
        cpx EDQ
        bcs @st
        sep #$20
        sta EDIN+2,x
        rep #$20
        inc EDIN
@st:    jsr ed_kwin
        jsr ed_stat
        rtl
; Return in der Eingabe
ed_pdone:
        lda EDPR
        sta EDPRW
        stz EDPR
        cmp #1
        bne @n1
        ldx #0                  ; Dateiname
@c1:    lda EDIN,x
        sta EDPATH,x
        inx
        inx
        cpx #66
        bcc @c1
        lda EDPATH
        beq @st
        stz EDNEW
        jsr ed_save
        CALL redraw_all
        rtl
@n1:    cmp #5
        bne @n1b
        jmp ed_goline
@n1b:   cmp #4
        beq @n4
        ldx #0                  ; Suchbegriff
@c2:    lda EDIN,x
        sta EDFIND,x
        inx
        inx
        cpx #42
        bcc @c2
        lda EDFIND
        beq @st
        lda EDPRW
        cmp #3
        beq @rw
        jsr ed_findn
        rtl
@rw:    lda #4                  ; Ersetzen: jetzt "durch"
        jmp ed_prstart
@n4:    ldx #0
@c4:    lda EDIN,x
        sta EDREPL,x
        inx
        inx
        cpx #42
        bcc @c4
        jsr ed_repall
        rtl
@st:    jsr ed_kwin
        jsr ed_stat
        rtl

; ---------- Texte ----------
ed_tdef:     .byte "*:TEXT"
ed_tprn:     .word 8
             .byte ".PRINTER"
ed_tpr:      .addr ed_tsas, ed_tfnd, ed_trw1, ed_trw2, ed_tgo
ed_tpr_en:   .addr ed_tsas_en, ed_tfnd_en, ed_trw1_en, ed_trw2_en, ed_tgo_en
ed_tgo:      .byte 15,"Gehe zu Zeile: "
ed_tgo_en:   .byte 12,"Go to line: "
ed_tfnd:     .byte 8,"Suchen: "
ed_tfnd_en:  .byte 6,"Find: "
ed_trw1:     .byte 10,"Ersetzen: "
ed_trw1_en:  .byte 9,"Replace: "
ed_trw2:     .byte 7,"durch: "
ed_trw2_en:  .byte 6,"with: "
ed_trep:     .byte 11," x ersetzt."
ed_trep_en:  .byte 10," replaced."
ed_tnf:      .byte 15,"Nicht gefunden."
ed_tnf_en:   .byte 10,"Not found."
ed_tnoun:    .byte 28,"Nichts zum R",$82,"ckg",$80,"ngigmachen."
ed_tnoun_en: .byte 16,"Nothing to undo."
ed_tcopy:    .byte 22,"In die Ablage kopiert."
ed_tcopy_en: .byte 20,"Copied to clipboard."
ed_tnoprn:   .byte 33,"Kein Drucker (.PRINTER) gefunden."
ed_tnoprn_en: .byte 28,"No printer (.PRINTER) found."
ed_tprinted: .byte 25,"An den Drucker geschickt."
ed_tprinted_en: .byte 20,"Sent to the printer."
ed_tsel:     .byte 12,"  markiert: "
ed_tsel_en:  .byte 12,"  selected: "
ed_ttl:      .byte 9," - Editor"
ed_ttl_en:   .byte 10," - Notepad"
ed_tun:      .byte 9,"Unbenannt"
ed_tun_en:   .byte 8,"Untitled"
ed_tln:      .byte 6,"Zeile "
ed_tln_en:   .byte 5,"Line "
ed_tcol:     .byte 9,", Spalte "
ed_tcol_en:  .byte 6,", Col "
ed_tmod:     .byte 12,"  (ge",$80,"ndert)"
ed_tmod_en:  .byte 11,"  (changed)"
ed_thelp:    .byte 30,"  Apfel-S speichern, F suchen"
ed_thelp_en: .byte 22,"  Apple-S save, F find"
ed_tsas:     .byte 15,"Speichern als: "
ed_tsas_en:  .byte 9,"Save as: "
ed_tsaved:   .byte 12,"Gespeichert."
ed_tsaved_en: .byte 6,"Saved."
ed_terr:     .byte 38,"Speichern ging nicht (Pfad, gesperrt?)"
ed_terr_en:  .byte 30,"Could not save (path, locked?)"
ed_tnold:    .byte 29,"Datei lie",$86,"t sich nicht lesen."
ed_tnold_en: .byte 24,"Could not read the file."
ed_tbig:     .byte 37,"Datei zu gro",$86,": nur Anfang, nur lesen."
ed_tbig_en:  .byte 38,"File too large: start only, read only."
ed_tro:      .byte 30,"Nur lesen (Datei war zu gro",$86,")."
ed_tro_en:   .byte 31,"Read only (file was too large)."
ed_tsend: .byte 16,83,101,110,100,101,32,69,45,77,97,105,108,32,46,46,46
ed_tsend_en: .byte 18,83,101,110,100,105,110,103,32,101,45,109,97,105,108,32,46,46,46
ed_tm0: .byte 16,69,45,77,97,105,108,32,103,101,115,101,110,100,101,116,46
ed_tm0_en: .byte 12,69,45,109,97,105,108,32,115,101,110,116,46
ed_tm1: .byte 49,75,101,105,110,32,83,77,84,80,45,83,101,114,118,101,114,32,45,32,105,109,32,66,114,111,119,115,101,114,32,97,98,111,117,116,58,101,109,97,105,108,32,129,102,102,110,101,110,46
ed_tm1_en: .byte 49,78,111,32,83,77,84,80,32,115,101,114,118,101,114,32,45,32,111,112,101,110,32,97,98,111,117,116,58,101,109,97,105,108,32,105,110,32,116,104,101,32,98,114,111,119,115,101,114,46
ed_tm2: .byte 38,75,101,105,110,32,69,109,112,102,128,110,103,101,114,32,40,90,101,105,108,101,32,34,65,110,58,32,46,46,46,34,32,111,98,101,110,41,46
ed_tm2_en: .byte 41,78,111,32,114,101,99,105,112,105,101,110,116,32,40,108,105,110,101,32,34,84,111,58,32,46,46,46,34,32,97,116,32,116,104,101,32,116,111,112,41,46
ed_tm3: .byte 27,78,101,116,122,119,101,114,107,102,101,104,108,101,114,32,98,101,105,109,32,83,101,110,100,101,110,46
ed_tm3_en: .byte 28,78,101,116,119,111,114,107,32,101,114,114,111,114,32,119,104,105,108,101,32,115,101,110,100,105,110,103,46
ed_tm4: .byte 39,68,101,114,32,83,101,114,118,101,114,32,104,97,116,32,100,105,101,32,78,97,99,104,114,105,99,104,116,32,97,98,103,101,108,101,104,110,116,46
ed_tm4_en: .byte 31,84,104,101,32,115,101,114,118,101,114,32,114,101,102,117,115,101,100,32,116,104,101,32,109,101,115,115,97,103,101,46
ed_tm5: .byte 36,65,110,109,101,108,100,117,110,103,32,97,98,103,101,108,101,104,110,116,32,40,78,97,109,101,47,80,97,115,115,119,111,114,116,41,46
ed_tm5_en: .byte 30,76,111,103,105,110,32,114,101,102,117,115,101,100,32,40,110,97,109,101,47,112,97,115,115,119,111,114,100,41,46
ed_tm6: .byte 39,80,111,114,116,32,52,54,53,32,98,114,97,117,99,104,116,32,101,105,110,101,32,84,76,83,45,75,97,114,116,101,32,40,67,111,71,83,41,46
ed_tm6_en: .byte 33,80,111,114,116,32,52,54,53,32,110,101,101,100,115,32,97,32,84,76,83,32,99,97,114,100,32,40,67,111,71,83,41,46
ed_tm7: .byte 17,66,101,105,116,114,97,103,32,103,101,115,101,110,100,101,116,46
ed_tm7_en: .byte 15,65,114,116,105,99,108,101,32,112,111,115,116,101,100,46
ed_tm8: .byte 34,68,101,114,32,83,101,114,118,101,114,32,101,114,108,97,117,98,116,32,107,101,105,110,32,83,99,104,114,101,105,98,101,110,46
ed_tm8_en: .byte 34,84,104,101,32,115,101,114,118,101,114,32,100,111,101,115,32,110,111,116,32,97,108,108,111,119,32,112,111,115,116,105,110,103,46
ed_tm9: .byte 49,75,101,105,110,32,78,101,119,115,45,83,101,114,118,101,114,32,45,32,105,109,32,66,114,111,119,115,101,114,32,97,98,111,117,116,58,101,109,97,105,108,32,129,102,102,110,101,110,46
ed_tm9_en: .byte 49,78,111,32,110,101,119,115,32,115,101,114,118,101,114,32,45,32,111,112,101,110,32,97,98,111,117,116,58,101,109,97,105,108,32,105,110,32,116,104,101,32,98,114,111,119,115,101,114,46
ed_tm10: .byte 45,65,110,104,97,110,103,32,110,105,99,104,116,32,103,101,102,117,110,100,101,110,32,40,90,101,105,108,101,32,34,65,110,104,97,110,103,58,32,80,102,97,100,34,41,46
ed_tm10_en: .byte 43,65,116,116,97,99,104,109,101,110,116,32,110,111,116,32,102,111,117,110,100,32,40,108,105,110,101,32,34,65,116,116,97,99,104,58,32,112,97,116,104,34,41,46
ed_mres:  .addr ed_tm0, ed_tm1, ed_tm2, ed_tm3, ed_tm4, ed_tm5, ed_tm6, ed_tm7, ed_tm8, ed_tm9, ed_tm10
ed_mrese: .addr ed_tm0_en, ed_tm1_en, ed_tm2_en, ed_tm3_en, ed_tm4_en, ed_tm5_en, ed_tm6_en, ed_tm7_en, ed_tm8_en, ed_tm9_en, ed_tm10_en
ed_tmpl:  .byte "An: ",13,"Betreff: ",13,13,0
ed_tmple: .byte "To: ",13,"Subject: ",13,13,0
ed_tfull:    .byte 30,"Text ist voll (32000 Zeichen)."
ed_tfull_en: .byte 27,"Text is full (32000 chars)."
ed_tbusy:    .byte 40,"Erst speichern (Apfel-S) oder schlie",$86,"en."
ed_tbusy_en: .byte 30,"Save (Apple-S) or close first."
ed_tesc:     .byte 44,"Nicht gespeichert! Esc verwirft, Apfel-S sp."
ed_tesc_en:  .byte 39,"Not saved! Esc discards, Apple-S saves."
