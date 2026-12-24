; ================================================================
; GS/OS95: ShrinkIt-Archive packen (NuFX, LZW/2), Bank X7, Fensterart 48
; Explorer: Datei > Komprimieren (ShrinkIt) bzw. Kontextmenue. Packt die
; gewaehlte Datei oder den Ordner (mit Unterordnern) nach NAME.SHK im
; selben Ordner (Typ $E0/$8002). Je Datei ein Satz (Version 0, Name im
; Kopf, Trenner ':'), Datenzweig und Ressourcenzweig als LZW/2-Threads
; (4-KB-Bloecke: RLE mit $DB, dann LZW, Tabelle laeuft weiter wie bei
; ShrinkIt GS; ein Block, der nicht kleiner wird, steht ungepackt da).
; Speicher: ein Griff von 55 KB ueber [PSRC],y:
SB_IN  = $0000                  ; Block (4096)
SB_RLE = $1000                  ; RLE-Ausgabe
SB_LZ  = $2100                  ; LZW-Ausgabe
SB_HP  = $3C00                  ; Hash: Vorgaenger (8192 Worte)
SB_HC  = $7C00                  ; Hash: Zeichen
SB_HV  = $9C00                  ; Hash: Code (0 = frei)
SB_SZ  = $DC00
SHKIND = 48
SH_W   = 232
SH_H   = 80
; ================================================================

; ---------- Einsprung aus dem Explorer (DB = Hauptbank) ----------
xf_sh_pack:
        lda MODE                ; nur in einem Ordner mit Auswahl
        beq @r
        lda SEL2
        bmi @r
        JSLF xf_sel_list        ; 2.1.83: alle gewaehlten Eintraege in ein Archiv
        lda SLN
        beq @r
        lda sellist
        sta IDX
        CALL entry_path         ; srcpath = (erster) gewaehlter Eintrag
        jsr sh_paths
        bcs @r
        jsr sh_names            ; 2.1.83: Namen aller gewaehlten Eintraege
        lda #SHKIND
        ldx #SH_W
        ldy #SH_H
        JSLF xf_x6open
        lda #1
        STAL SHST
        CALL redraw_win
        jsr sh_run
        CALL redraw_win
@r:     rtl

; srcpath -> SHSRC; Ausgabe SHOUT = Ordner:NAME.SHK, Anzeige SHANM. C=1 Fehler
sh_paths:
        ldx #0
@c:     lda srcpath,x
        STALX SHSRC
        inx
        inx
        cpx #200
        bcc @c
        LDAL SHSRC
        cmp #190
        bcc *+5
        jmp @no
        tax                     ; letzter ':' -> Anfang des Namens
@f:     dex
        bpl *+5
        jmp @no
        LDALX SHSRC+2
        and #$00FF
        cmp #':'
        bne @f
        inx
        txa
        STAL SHBO
        lda #0
        STAL SHI                ; Lage in SHOUT
        STAL SHT                ; Zeichen im Namen
@o:     LDAL SHI                ; Ordner mit ':'
        CMPL SHBO
        bcs @n
        tax
        LDALX SHSRC+2
        jsr sh_oc
        bra @o
@n:     LDAL SHBO               ; Name bis '.', hoechstens 11
        clc
        ADCL SHT
        CMPL SHSRC
        bcs @nd
        tax
        LDALX SHSRC+2
        and #$00FF
        cmp #'.'
        beq @nd
        pha
        LDAL SHT
        cmp #11
        pla
        bcs @nd
        pha
        jsr sh_oc
        pla
        jsr sh_ac
        bra @n
@nd:    ldx #0                  ; ".SHK"
@e:     phx
        LDALX sh_ext
        pha
        jsr sh_oc
        pla
        jsr sh_ac
        plx
        inx
        cpx #4
        bcc @e
        LDAL SHI
        STAL SHOUT
        LDAL SHT
        sep #$20
        STAL SHANM
        rep #$20
        clc
        rts
@no:    sec
        rts
; Zeichen A an SHOUT (Lage SHI) bzw. an den Anzeigenamen (Lage SHT)
sh_oc:  pha
        LDAL SHI
        tax
        pla
        sep #$20
        STALX SHOUT+2
        rep #$20
        INCL SHI
        rts
sh_ac:  pha
        LDAL SHT
        tax
        pla
        sep #$20
        STALX SHANM+1
        rep #$20
        INCL SHT
        rts
sh_ext: .byte ".SHK"
; 2.1.83: Namen der gewaehlten Eintraege (bis 16, je 32 Bytes) merken,
; solange das Explorer-Fenster vorn ist
sh_names:
        lda #0
        STAL SHSI
@l:     LDAL SHSI
        cmp SLN
        bcs @r
        cmp #16
        bcs @r
        asl
        tax
        lda sellist,x
        sta IDX
        CALL entry_path
        LDAL SHSI               ; Ziel SHNM + 32 * i
        asl
        asl
        asl
        asl
        asl
        STAL SHT
        lda srcpath             ; Laenge des Namens = Pfad - SHBO
        sec
        SBCL SHBO
        cmp #32
        bcc *+5
        lda #31
        STAL SHNQ
        LDAL SHT
        tax
        LDAL SHNQ
        sep #$20
        STALX SHNM
        rep #$20
        ldy #0
@c:     tya
        CMPL SHNQ
        bcs @n
        phy
        tya
        clc
        ADCL SHBO
        tay
        lda srcpath+2,y
        ply
        inx
        sep #$20
        STALX SHNM
        rep #$20
        iny
        bra @c
@n:     INCL SHSI
        bra @l
@r:     rts
; SHSRC = Ordner (bis SHBO) + Name SHSI aus SHNM
sh_src: LDAL SHSI
        asl
        asl
        asl
        asl
        asl
        tax
        LDALX SHNM
        and #$00FF
        STAL SHNQ
        clc
        ADCL SHBO
        STAL SHSRC
        LDAL SHBO
        tay
@c:     LDAL SHNQ
        beq @r
        dec a
        STAL SHNQ
        inx
        LDALX SHNM
        phx
        tyx
        sep #$20
        STALX SHSRC+2
        rep #$20
        plx
        iny
        bra @c
@r:     rts

; ---------- Packen ----------
sh_run: jsr sh_ctab
        lda #0
        STAL SHNREC
        STAL SHPOS
        STAL SHPOS+2
        STAL SHIN
        STAL SHIN+2
        STAL SHOUTB
        STAL SHOUTB+2
        STAL SHERR
        STAL SHREF
        STAL SHEND
        STAL SHEND+2
        jsr sh_hnew
        bcc *+5
        jmp @em
        jsr sh_create           ; Ausgabe anlegen und oeffnen
        bcc *+5
        jmp @ef
        jsr sh_mhdr             ; Platzhalter fuer den Hauptkopf
        jsr sh_wbuf
        bcc *+5
        jmp @ew
        lda #0
        STAL SHSI
@root:  lda #0                  ; Ordner oder Datei?
        STAL SHCUR
        ldx #0
@cp:    LDALX SHSRC
        STALX SHCUR
        inx
        inx
        cpx #200
        bcc @cp
        jsr sh_info
        bcc *+5
        jmp @ew
        LDAL SHFI+8
        cmp #$0F
        beq @dir
        LDAL SHBO               ; Datei: Name ab SHBO
        STAL SHRL
        jsr sh_file
        bra @nx
@dir:   LDAL SHCUR              ; ein Ordner: Namen relativ dazu
        inc a
        ldx SLN
        cpx #2
        bcc @d1
        LDAL SHBO               ; mehrere: mit dem Ordnernamen davor
@d1:    STAL SHRL
        jsr sh_walk
@nx:    LDAL SHERR
        bne @ew
        INCL SHSI               ; naechster gewaehlter Eintrag
        LDAL SHSI
        cmp SLN
        bcs @fin
        jsr sh_src
        bra @root
@fin:   LDAL SHERR
        bne @ew
        LDAL SHPOS              ; Laenge des Archivs
        STAL SHEND
        LDAL SHPOS+2
        STAL SHEND+2
        lda #0                  ; Hauptkopf mit Anzahl und Laenge
        STAL SHMK
        STAL SHMK+2
        jsr sh_setmark
        jsr sh_mhdr
        jsr sh_wbuf
        bcs @ew
        jsr sh_close
        jsr sh_hfree
        lda #2                  ; fertig
        STAL SHST
        lda #3                  ; Tada
        JSLF xf_snd_fx
        rts
@ew:    jsr sh_close
        jsr sh_hfree
        LDAL SHERR
        cmp #9
        beq @ab
        lda #3                  ; Schreibfehler
        STAL SHST
        rts
@ab:    lda #5                  ; abgebrochen
        STAL SHST
        rts
@ef:    jsr sh_hfree
@em:    lda #4                  ; Datei/Speicher nicht da
        STAL SHST
        rts

; ---------- Ordner durchgehen (SHCUR = Ordner) ----------
sh_walk:
        lda #0
        STAL SHSP
        jsr sh_dopen
        bcc @l
        rts
@l:     LDAL SHSP
        bne *+3
        rts
        jsr sh_esc
        bcc @ne
        lda #9
        STAL SHERR
@ce:    jsr sh_dclose           ; alles schliessen
        LDAL SHSP
        bne @ce
        rts
@ne:    jsr sh_dnext            ; naechster Eintrag -> SHNM, SHTY
        bcc @g
        jsr sh_dclose           ; Ordner fertig
        bra @l
@g:     LDAL SHCUR              ; SHCUR + ":" + Name
        STAL SHSAV
        tax
        lda #':'
        sep #$20
        STALX SHCUR+2
        rep #$20
        inx
        ldy #0
@a:     tya
        CMPL SHNML
        bcs @ad
        phx
        tyx
        LDALX SHNMB
        plx
        sep #$20
        STALX SHCUR+2
        rep #$20
        inx
        iny
        bra @a
@ad:    txa
        STAL SHCUR
        LDAL SHTY
        cmp #$0F
        bne @fi
        LDAL SHSP               ; Unterordner (bis 8 tief)
        cmp #8
        bcs @rs
        jsr sh_dopen
        bcc @l
        bra @rs
@fi:    jsr sh_info
        bcs @rs
        jsr sh_file
        LDAL SHERR
        bne @ce
@rs:    LDAL SHSAV
        STAL SHCUR
        jmp @l
; Ordner SHCUR oeffnen und auf den Stapel (Referenz, Laenge)
sh_dopen:
        lda #2
        STAL SHPB
        lda #SHCUR
        STAL SHPB+4
        jsr sh_bank
        STAL SHPB+6
        lda #$2010
        jsr sh_gsos
        bcs @r
        LDAL SHSP
        asl
        asl
        tax
        LDAL SHPB+2
        STALX SHSTK
        LDAL SHCUR
        STALX SHSTK+2
        INCL SHSP
        clc
@r:     rts
sh_dclose:
        DECL SHSP
        LDAL SHSP
        asl
        asl
        tax
        LDALX SHSTK
        STAL SHPB+2
        lda #1
        STAL SHPB
        lda #$2014
        jsr sh_gsos
        LDAL SHSP               ; Pfad wieder der des Elternordners
        beq @r
        dec a
        asl
        asl
        tax
        LDALX SHSTK+2
        STAL SHCUR
@r:     rts
; naechster Eintrag des obersten Ordners. C=1 keiner mehr
sh_dnext:
        LDAL SHSP
        dec a
        asl
        asl
        tax
        LDALX SHSTK
        STAL SHPB+2
        lda #8
        STAL SHPB
        lda #0
        STAL SHPB+4
        lda #1
        STAL SHPB+6
        STAL SHPB+8
        lda #SHNMR
        STAL SHPB+10
        jsr sh_bank
        STAL SHPB+12
        lda #40
        STAL SHNMR
        lda #$201C
        jsr sh_gsos
        bcs @r
        LDAL SHPB+16
        STAL SHTY
        LDAL SHNMR+2
        cmp #33
        bcc @k
        lda #32
@k:     STAL SHNML
        clc
@r:     rts

; ---------- Dateiinfo SHCUR -> SHFI ----------
sh_info:
        lda #11
        STAL SHFI
        lda #SHCUR
        STAL SHFI+2
        jsr sh_bank
        STAL SHFI+4
        lda #0
        STAL SHFI+44
        STAL SHFI+46
        lda #$2006
        ldx #SHFI
        jmp sh_gsosx

; ---------- eine Datei als Satz (SHCUR, Name ab SHRL) ----------
sh_file:
        jsr sh_draw             ; Anzeige: Name
        LDAL SHPOS              ; Lage des Satzes merken
        STAL SHRP
        LDAL SHPOS+2
        STAL SHRP+2
        jsr sh_rhdr             ; Kopf aufbauen (Threads noch leer)
        LDAL SHHL
        STAL SHBL
        jsr sh_wbuf             ; Platzhalter schreiben
        bcc *+3
        rts
        lda #SHNMT              ; Name (mit Platz bis 32)
        STAL SHPB+4
        jsr sh_bank
        STAL SHPB+6
        LDAL SHNC2
        jsr sh_wr
        bcc *+3
        rts
        lda #0                  ; Datenzweig
        STAL SHFORK
        LDAL SHFI+36
        STAL SHLEN
        LDAL SHFI+38
        STAL SHLEN+2
        jsr sh_thread
        bcc *+5
        jmp @x
        ldx #60+16              ; Thread-Kopf 1
        jsr sh_tput
        LDAL SHFI+14
        cmp #5
        bne @hd
        lda #1                  ; Ressourcenzweig
        STAL SHFORK
        LDAL SHFI+44
        STAL SHLEN
        LDAL SHFI+46
        STAL SHLEN+2
        jsr sh_thread
        bcs @x
        ldx #60+32              ; Thread-Kopf 2
        jsr sh_tput
@hd:    jsr sh_hcrc             ; Kopf-CRC
        LDAL SHPOS              ; Ende merken, Kopf neu schreiben
        STAL SHMK2
        LDAL SHPOS+2
        STAL SHMK2+2
        LDAL SHRP
        STAL SHMK
        LDAL SHRP+2
        STAL SHMK+2
        jsr sh_setmark
        LDAL SHHL
        STAL SHBL
        jsr sh_wbuf
        LDAL SHMK2
        STAL SHMK
        LDAL SHMK2+2
        STAL SHMK+2
        jsr sh_setmark
        INCL SHNREC
        rts
@x:     LDAL SHERR
        bne @r
        lda #3
        STAL SHERR
@r:     rts
; Thread-Kopf an SHHB+X: Format SHTF, Art SHFORK, Laenge SHLEN, gepackt SHCL
sh_tput:
        lda #2                  ; Klasse Daten
        STALX SHHB
        LDAL SHTF
        STALX SHHB+2
        LDAL SHFORK
        asl
        STALX SHHB+4            ; Art 0 Daten, 2 Ressourcen
        LDAL SHTCRC
        STALX SHHB+6
        LDAL SHLEN
        STALX SHHB+8
        LDAL SHLEN+2
        STALX SHHB+10
        LDAL SHCL
        STALX SHHB+12
        LDAL SHCL+2
        STALX SHHB+14
        rts

; Satzkopf nach SHHB (Version 3, 60 Bytes, Name als Thread): Laenge SHHL,
; Thread-Koepfe ab SHHT (0 = Name, 1 = Daten, 2 = Ressourcen); Name nach SHNMT
sh_rhdr:
        ldx #0
        lda #0
@z:     STALX SHHB
        STALX SHNMT
        inx
        inx
        cpx #160
        bcc @z
        lda #$F54E              ; "NuFX"
        STAL SHHB
        lda #$D846
        STAL SHHB+2
        lda #60
        STAL SHHB+6
        lda #3
        STAL SHHB+8
        LDAL SHFI+14            ; Threads: Name, Daten (, Ressourcen)
        cmp #5
        bne @t1
        lda #3
        bra @t
@t1:    lda #2
@t:     STAL SHHB+10
        lda #1                  ; ProDOS
        STAL SHHB+14
        lda #':'
        STAL SHHB+16
        LDAL SHFI+6
        STAL SHHB+18
        LDAL SHFI+8
        STAL SHHB+22
        LDAL SHFI+10
        STAL SHHB+26
        LDAL SHFI+12
        STAL SHHB+28
        LDAL SHFI+14
        STAL SHHB+30
        ldx #0                  ; Zeiten
@d:     LDALX SHFI+16
        STALX SHHB+32
        LDALX SHFI+24
        STALX SHHB+40
        inx
        inx
        cpx #8
        bcc @d
        LDAL SHCUR              ; Name: SHCUR ab SHRL -> SHNMT
        sec
        SBCL SHRL
        cmp #64
        bcc *+5
        lda #64
        STAL SHNL
        ldy #0
@n:     tya
        CMPL SHNL
        bcs @ne
        clc
        ADCL SHRL
        tax
        LDALX SHCUR+2
        pha
        tya
        tax
        pla
        sep #$20
        STALX SHNMT
        rep #$20
        iny
        bra @n
@ne:    lda #60
        STAL SHHT
        lda #3                  ; Namens-Thread: Klasse 3, Platz 32
        STAL SHHB+60
        LDAL SHNL
        STAL SHHB+60+8
        cmp #32
        bcs @nl
        lda #32
@nl:    STAL SHNC2
        STAL SHHB+60+12
        LDAL SHHB+10
        asl
        asl
        asl
        asl
        clc
        adc #60
        STAL SHHL
        rts
; CRC des Satzkopfs (ab +6) nach +4
sh_hcrc:
        lda #0
        STAL SHCRC
        ldx #6
@l:     txa
        CMPL SHHL
        bcs @e
        LDALX SHHB
        jsr sh_crc1
        inx
        bra @l
@e:     LDAL SHCRC
        STAL SHHB+4
        rts
; Hauptkopf nach SHHB (48 Bytes), SHBL = 48
sh_mhdr:
        ldx #0
        lda #0
@z:     STALX SHHB
        inx
        inx
        cpx #48
        bcc @z
        lda #$F54E              ; "NuFile" = 4E F5 46 E9 6C E5
        STAL SHHB
        lda #$E946
        STAL SHHB+2
        lda #$E56C
        STAL SHHB+4
        LDAL SHNREC
        STAL SHHB+8
        lda #2
        STAL SHHB+28
        LDAL SHEND              ; Laenge des Archivs (0 beim Platzhalter)
        STAL SHHB+38
        LDAL SHEND+2
        STAL SHHB+40
        lda #0
        STAL SHCRC
        ldx #8
@c:     LDALX SHHB
        jsr sh_crc1
        inx
        cpx #48
        bcc @c
        LDAL SHCRC
        STAL SHHB+6
        lda #48
        STAL SHBL
        rts
; Thread-CRC (SHTCRC) mit Byte A, ueber Tabelle
sh_tcrc:
        phy
        and #$00FF
        STAL SHT
        LDAL SHTCRC
        xba
        and #$00FF
        EORL SHT
        asl
        tax
        LDAL SHTCRC
        xba
        and #$FF00
        EORLX SHCTAB
        STAL SHTCRC
        ply
        rts
; Tabelle fuer CRC-16 (XMODEM) anlegen
sh_ctab:
        LDAL SHCTAB+2
        bne @r
        ldx #0
@e:     txa
        lsr
        xba
        and #$FF00
        ldy #8
@b:     asl
        bcc @n
        eor #$1021
@n:     dey
        bne @b
        STALX SHCTAB
        inx
        inx
        cpx #512
        bcc @e
@r:     rts
; CRC-16 (XMODEM) mit Byte A (unten)
sh_crc1:
        phx
        xba
        and #$FF00
        EORL SHCRC
        ldx #8
@b:     asl
        bcc @n
        eor #$1021
@n:     dex
        bne @b
        STAL SHCRC
        plx
        rts

; ---------- ein Thread: Zweig SHFORK von SHCUR, Laenge SHLEN ----------
; -> Format SHTF, gepackte Laenge SHCL. C=1 Fehler (SHERR)
sh_thread:
        lda #0
        STAL SHCL
        STAL SHCL+2
        STAL SHTF
        STAL SHTCRC
        LDAL SHLEN
        ORAL SHLEN+2
        bne *+4
        clc
        rts
        lda #4                  ; Zweig oeffnen
        STAL SHPB
        lda #SHCUR
        STAL SHPB+4
        jsr sh_bank
        STAL SHPB+6
        lda #1                  ; Lese-Zugriff
        STAL SHPB+8
        LDAL SHFORK
        STAL SHPB+10
        lda #$2010
        jsr sh_gsos
        bcc *+5
        jmp @e3
        LDAL SHPB+2
        STAL SHIR
        lda #3                  ; LZW/2
        STAL SHTF
        lda #$DBFE              ; Datentraeger $FE, Fluchtzeichen $DB (wie NufxLib)
        STAL SHW2
        lda #SHW2
        jsr sh_w2c
        bcc *+5
        jmp @e
        lda #$101               ; Tabelle leer
        jsr sh_reset
        LDAL SHLEN
        STAL SHREM
        LDAL SHLEN+2
        STAL SHREM+2
@blk:   LDAL SHREM
        ORAL SHREM+2
        bne *+5
        jmp @done
        jsr sh_esc
        bcc @ne
        lda #9
        STAL SHERR
        jmp @e
@ne:    lda #$1000              ; Blocklaenge
        STAL SHN
        LDAL SHREM+2
        bne @n1
        LDAL SHREM
        cmp #$1000
        bcs @n1
        STAL SHN
@n1:    jsr sh_read             ; nach SB_IN, Rest mit 0
        bcc *+5
        jmp @e
        LDAL SHREM
        sec
        SBCL SHN
        STAL SHREM
        LDAL SHREM+2
        sbc #0
        STAL SHREM+2
        clc                     ; Fortschritt
        LDAL SHIN
        ADCL SHN
        STAL SHIN
        bcc @c0
        INCL SHIN+2
@c0:
        jsr sh_rle              ; -> SHRLN (oder $1000 = ohne)
        LDAL SHRLN
        cmp #$1000
        bcc @ur
        lda #SB_IN
        STAL SHSRCO
        lda #$1000
        STAL SHRLN
        bra @lz
@ur:    lda #SB_RLE
        STAL SHSRCO
@lz:    jsr sh_lzw              ; -> SHLZN, C=1 lohnt nicht
        bcs @raw
        LDAL SHRLN              ; Kopf: Laenge | $8000, LZW-Laenge + 4
        ora #$8000
        STAL SHW2
        lda #SHW2
        jsr sh_w2c
        bcs @e
        LDAL SHLZN
        clc
        adc #4
        STAL SHW2
        lda #SHW2
        jsr sh_w2c
        bcs @e
        lda #SB_LZ
        STAL SHHO
        LDAL SHLZN
        jsr sh_whc
        bcs @e
        jmp @blk
@raw:   LDAL SHRLN              ; ungepackt: Kopf = Laenge, Daten
        STAL SHW2
        lda #SHW2
        jsr sh_w2c
        bcs @e
        LDAL SHSRCO
        STAL SHHO
        LDAL SHRLN
        jsr sh_whc
        bcs @e
        lda #$101               ; Gegenseite beginnt die Tabelle neu
        jsr sh_reset
        jmp @blk
@done:  jsr sh_fclose
        clc
        rts
@e:     jsr sh_fclose
@e3:    LDAL SHERR
        bne @e2
        lda #3
        STAL SHERR
@e2:    sec
        rts
sh_fclose:
        LDAL SHIR
        STAL SHPB+2
        lda #1
        STAL SHPB
        lda #$2014
        jmp sh_gsos

; SHN Bytes nach SB_IN lesen, bis 4096 mit Nullen fuellen. C=1 Fehler
sh_read:
        lda #4
        STAL SHPB
        LDAL SHIR
        STAL SHPB+2
        LDAL SHHND              ; Zeiger auf den Griff
        STAL SHPB+4
        LDAL SHHND+2
        STAL SHPB+6
        LDAL SHN
        STAL SHPB+8
        lda #0
        STAL SHPB+10
        lda #$2012
        jsr sh_gsos
        bcs @r
        jsr sh_ptr
        ldy #0                  ; CRC der echten Daten
@cr:    tya
        CMPL SHN
        bcs @cz
        lda [PSRC],y
        jsr sh_tcrc
        iny
        bra @cr
@cz:    LDAL SHN
        tay
@z:     cpy #$1000
        bcs @ok
        lda #0
        sep #$20
        sta [PSRC],y
        rep #$20
        iny
        bra @z
@ok:    clc
@r:     rts

; ---------- RLE: SB_IN (4096) -> SB_RLE, Laenge SHRLN (>= $1000: lohnt nicht) ----------
sh_rle: jsr sh_ptr
        ldx #0                  ; X = Eingabe, Y = Ausgabe (ab SB_RLE)
        ldy #SB_RLE
@l:     cpx #$1000
        bcc @g
        tya
        sec
        sbc #SB_RLE
        STAL SHRLN
        rts
@g:     cpy #SB_RLE+$1000-3
        bcc @g2
        lda #$1000
        STAL SHRLN
        rts
@g2:    phy                     ; Lauf zaehlen
        txy
        lda [PSRC],y
        and #$00FF
        STAL SHRC
        lda #1
        STAL SHRN
@c:     iny
        cpy #$1000
        bcs @ce
        LDAL SHRN
        cmp #256
        bcs @ce
        lda [PSRC],y
        and #$00FF
        CMPL SHRC
        bne @ce
        INCL SHRN
        bra @c
@ce:    ply
        LDAL SHRN
        cmp #4
        bcs @esc
        LDAL SHRC
        cmp #$DB
        beq @esc
        sep #$20                ; einzelnes Zeichen
        sta [PSRC],y
        rep #$20
        iny
        inx
        bra @l
@esc:   lda #$DB
        sep #$20
        sta [PSRC],y
        rep #$20
        iny
        LDAL SHRC
        sep #$20
        sta [PSRC],y
        rep #$20
        iny
        LDAL SHRN
        dec a
        sep #$20
        sta [PSRC],y
        rep #$20
        iny
        txa
        clc
        ADCL SHRN
        tax
        jmp @l

; ---------- LZW/2: SHSRCO (SHRLN Bytes) -> SB_LZ, Laenge SHLZN ----------
; wie NufxLib: Tabelle bis $FFD, am Blockende ein Code reserviert, voll ->
; der naechste Block beginnt mit Loeschen. C=1: lohnt nicht
SHSTOP = $FFD
sh_lzw: jsr sh_ptr
        lda #SB_LZ
        STAL SHOP
        lda #0
        STAL SHBB
        STAL SHBB+2
        STAL SHBN
        LDAL SHICLR             ; Block beginnt mit Loeschen?
        beq @f
        lda #$100
        jsr sh_emit
        lda #$101
        jsr sh_reset
@f:     LDAL SHSRCO
        tay
        lda [PSRC],y
        and #$00FF
        STAL SHW
        lda #1
        STAL SHI
@l:     LDAL SHI
        CMPL SHRLN
        bcc *+5
        jmp @end
        clc
        ADCL SHSRCO
        tay
        lda [PSRC],y
        and #$00FF
        STAL SHC
        jsr sh_find             ; (SHW, SHC) in der Tabelle?
        bcc @nf
        STAL SHW
        jmp @nx
@nf:    LDAL SHW
        jsr sh_emit
        jsr sh_ins              ; neuer Code SHENT
        LDAL SHENT
        STAL SHT
        INCL SHENT
        LDAL SHC
        STAL SHW
        LDAL SHT
        cmp #SHSTOP
        bne @ck
        LDAL SHW                ; Tabelle voll: Zeichen, dann loeschen
        jsr sh_emit
        INCL SHI
        LDAL SHI
        CMPL SHRLN
        bcc @cl
        lda #1                  ; am Blockende: naechster Block loescht
        STAL SHICLR
        jmp @fl
@cl:    lda #$100
        jsr sh_emit
        lda #$101
        jsr sh_reset
        LDAL SHI
        clc
        ADCL SHSRCO
        tay
        lda [PSRC],y
        and #$00FF
        STAL SHW
@ck:    LDAL SHOP               ; lohnt es noch?
        sec
        sbc #SB_LZ
        CMPL SHRLN
        bcs @bad
@nx:    INCL SHI
        jmp @l
@end:   LDAL SHW
        jsr sh_emit
        INCL SHENT              ; Code fuer die Gegenseite reservieren
        LDAL SHENT
        cmp #SHSTOP+1
        bcc @fl
        lda #1
        STAL SHICLR
@fl:    LDAL SHBN               ; letzte Bits
        beq @fz
        LDAL SHBB
        jsr sh_ob
@fz:    LDAL SHOP
        sec
        sbc #SB_LZ
        STAL SHLZN
        clc
        adc #2
        CMPL SHRLN
        bcs @bad
        clc
        rts
@bad:   sec
        rts
; Code A schreiben, Breite nach SHENT
sh_emit:
        STAL SHE
        LDAL SHENT
        xba
        and #$00FF
        tax
        LDALX sh_bw
        and #$00FF
        STAL SHEW
        lda #0
        STAL SHE+2
        LDAL SHBN               ; Code an die Bitlage schieben
        tax
        beq @o
@s:     LDAL SHE
        asl
        STAL SHE
        LDAL SHE+2
        rol
        STAL SHE+2
        dex
        bne @s
@o:     LDAL SHBB
        ORAL SHE
        STAL SHBB
        LDAL SHBB+2
        ORAL SHE+2
        STAL SHBB+2
        LDAL SHBN
        clc
        ADCL SHEW
        STAL SHBN
@w:     LDAL SHBN               ; volle Bytes ausgeben
        cmp #8
        bcc @r
        LDAL SHBB
        jsr sh_ob
        LDAL SHBB               ; 8 Bit weiter
        xba
        and #$00FF
        STAL SHBB
        LDAL SHBB+2
        xba
        and #$FF00
        ORAL SHBB
        STAL SHBB
        LDAL SHBB+2
        xba
        and #$00FF
        STAL SHBB+2
        LDAL SHBN
        sec
        sbc #8
        STAL SHBN
        bra @w
@r:     rts
sh_bw:  .byte 9,9,10,10,11,11,11,11,12,12,12,12,12,12,12,12,12
; Byte A an die LZW-Ausgabe
sh_ob:  pha
        LDAL SHOP
        tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
        INCL SHOP
        rts
; (SHW, SHC) suchen: C=1 gefunden (A = Code), sonst SHH = freie Stelle
sh_find:
        LDAL SHC                ; h = (c << 5) ^ w, 13 Bit
        asl
        asl
        asl
        asl
        asl
        EORL SHW
        and #$1FFF
        STAL SHH
@p:     LDAL SHH
        asl
        clc
        adc #SB_HV
        tay
        lda [PSRC],y
        beq @no
        LDAL SHH
        asl
        clc
        adc #SB_HP
        tay
        lda [PSRC],y
        CMPL SHW
        bne @nx
        LDAL SHH
        clc
        adc #SB_HC
        tay
        lda [PSRC],y
        and #$00FF
        CMPL SHC
        bne @nx
        LDAL SHH
        asl
        clc
        adc #SB_HV
        tay
        lda [PSRC],y
        sec
        rts
@nx:    LDAL SHH
        inc a
        and #$1FFF
        STAL SHH
        bra @p
@no:    clc
        rts
; an SHH eintragen: (SHW, SHC) = SHENT
sh_ins: LDAL SHH
        asl
        clc
        adc #SB_HP
        tay
        LDAL SHW
        sta [PSRC],y
        LDAL SHH
        clc
        adc #SB_HC
        tay
        LDAL SHC
        sep #$20
        sta [PSRC],y
        rep #$20
        LDAL SHH
        asl
        clc
        adc #SB_HV
        tay
        LDAL SHENT
        sta [PSRC],y
        rts
; Tabelle leeren, SHENT = A
sh_reset:
        STAL SHENT
        lda #0
        STAL SHICLR
        jsr sh_ptr
        ldy #SB_HV
        lda #0
@z:     sta [PSRC],y
        iny
        iny
        cpy #SB_HV+$4000
        bcc @z
        rts

; ---------- Ausgabe ----------
; 2 Bytes an A (diese Bank) schreiben
sh_w2c: STAL SHPB+4
        jsr sh_bank
        STAL SHPB+6
        lda #2
        bra sh_wr
; SHBL Bytes aus SHHB
sh_wbuf:
        lda #SHHB
        STAL SHPB+4
        jsr sh_bank
        STAL SHPB+6
        LDAL SHBL
        bra sh_wr
; A Bytes aus dem Griff ab SHHO
sh_whc: pha
        LDAL SHHND
        clc
        ADCL SHHO
        STAL SHPB+4
        LDAL SHHND+2
        adc #0
        STAL SHPB+6
        pla
; A Bytes schreiben (Puffer in SHPB+4), Lage und gepackte Laenge zaehlen
sh_wr:  STAL SHPB+8
        lda #0
        STAL SHPB+10
        LDAL SHREF
        STAL SHPB+2
        lda #4
        STAL SHPB
        lda #$2013
        jsr sh_gsos
        bcs @r
        LDAL SHPB+8
        pha
        clc
        ADCL SHPOS
        STAL SHPOS
        bcc @c1
        INCL SHPOS+2
@c1:
        pla
        clc
        ADCL SHCL
        STAL SHCL
        bcc @c2
        INCL SHCL+2
@c2:
        clc
@r:     rts
sh_setmark:
        lda #3
        STAL SHPB
        LDAL SHREF
        STAL SHPB+2
        lda #0
        STAL SHPB+4
        LDAL SHMK
        STAL SHPB+6
        STAL SHPOS
        LDAL SHMK+2
        STAL SHPB+8
        STAL SHPOS+2
        lda #$2016
        jmp sh_gsos
; Ausgabe anlegen ($E0/$8002), alte vorher weg, oeffnen
sh_create:
        lda #1
        STAL SHPB
        lda #SHOUT
        STAL SHPB+2
        jsr sh_bank
        STAL SHPB+4
        lda #$2002              ; Destroy (Fehler egal)
        jsr sh_gsos
        lda #4
        STAL SHPB
        lda #$C3
        STAL SHPB+6
        lda #$E0
        STAL SHPB+8
        lda #$8002
        STAL SHPB+10
        lda #0
        STAL SHPB+12
        STAL SHPB+14
        lda #$2001
        jsr sh_gsos
        bcs @r
        lda #2
        STAL SHPB
        lda #SHOUT
        STAL SHPB+4
        jsr sh_bank
        STAL SHPB+6
        lda #$2010
        jsr sh_gsos
        bcs @r
        LDAL SHPB+2
        STAL SHREF
        clc
@r:     rts
sh_close:
        LDAL SHREF
        beq @r
        STAL SHPB+2
        lda #1
        STAL SHPB
        lda #$2014
        jsr sh_gsos
        lda #0
        STAL SHREF
@r:     rts

; ---------- Hilfen ----------
sh_bank:
        phk
        phk
        pla
        and #$00FF
        rts
; GS/OS-Aufruf A mit SHPB
sh_gsos:
        ldx #SHPB
; GS/OS-Aufruf A mit Parameterblock X (diese Bank)
sh_gsosx:
        STAL SHGN
        txa
        STAL SHGP
        jsr sh_bank
        pha
        LDAL SHGP
        pha
        LDAL SHGN
        pha
        CALL bz_io              ; 2.2.7: Zugriff zaehlen (Sanduhr)
        jsl $E100B0
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        rts
; Esc gedrueckt? C=1
sh_esc:  pea $0000              ; Ergebnis
        pea $0028
        pea $0000
        lda EVPTR
        pha
        TOOL $0A06              ; GetNextEvent (Tasten)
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
; Griff anlegen (SB_SZ Bytes, fest)
sh_hnew:
        pha
        pha
        pea $0000
        pea SB_SZ
        lda USERID
        pha
        pea $C010
        pea $0000
        pea $0000
        TOOL $0902              ; NewHandle
        pla
        STAL SHHD
        pla
        STAL SHHD+2
        bcs @e
        jsr sh_ptr
        lda PSRC
        STAL SHHND
        lda PSRC+2
        STAL SHHND+2
        clc
        rts
@e:     lda #0
        STAL SHHD
        STAL SHHD+2
        sec
        rts
sh_hfree:
        LDAL SHHD
        ORAL SHHD+2
        beq @r
        LDAL SHHD+2
        pha
        LDAL SHHD
        pha
        TOOL $1002              ; DisposeHandle
        lda #0
        STAL SHHD
        STAL SHHD+2
@r:     rts
; PSRC = Anfang des Griffs
sh_ptr: LDAL SHHD
        sta PSRC
        LDAL SHHD+2
        sta PSRC+2
        ldy #2
        lda [PSRC],y
        tax
        lda [PSRC]
        sta PSRC
        stx PSRC+2
        rts

; ================= Fenster =================
xf_shw_draw:
        jsr sh_draw0
        rtl
sh_draw:
        CALL redraw_win
        rts
sh_draw0:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #SH_W-4
        sta RW
        lda #SH_H-16
        sta RH
        lda #GRAY
        jsr x7_fill
        jsr t7_clr              ; Archiv
        lda #sh_tarc
        ldx #sh_tarc_en
        jsr t7_sl
        lda #SHANM
        jsr t7_s
        lda #WX+6
        sta SX
        lda #WY+18
        sta SY
        jsr sh_blk
        jsr t7_clr              ; Zeile 2: Datei oder Ergebnis
        LDAL SHST
        cmp #2
        beq @res
        cmp #1
        beq @run
        asl
        tax
        lda LANG
        beq @de
        LDALX sh_mte-6
        bra @mt
@de:    LDALX sh_mt-6
@mt:    jsr t7_s
        bra @l2
@run:   LDAL SHCUR              ; laufender Name (letzte 30 Zeichen)
        sec
        sbc #30
        bcs @rs
        lda #0
@rs:    tax
@rn:    txa
        CMPL SHCUR
        bcs @l2
        LDALX SHCUR+2
        jsr t7_ch
        inx
        bra @rn
@res:   LDAL SHNREC             ; "n Dateien"
        jsr t7_num
        lda #sh_tfiles
        ldx #sh_tfiles_en
        jsr t7_sl
@l2:    lda #WX+6
        sta SX
        lda #WY+32
        sta SY
        jsr sh_blk
        jsr t7_clr              ; Zeile 3: KB vorher -> nachher
        LDAL SHIN+1             ; / 256
        lsr
        lsr
        jsr t7_num
        lda #sh_tkb
        ldx #sh_tkb_en
        jsr t7_sl
        LDAL SHST               ; fertig: Laenge des Archivs
        cmp #2
        bne @kp
        LDAL SHEND+1
        bra @kq
@kp:    LDAL SHPOS+1
@kq:    lsr
        lsr
        jsr t7_num
        lda #sh_tkb2
        ldx #sh_tkb2_en
        jsr t7_sl
        lda #WX+6
        sta SX
        lda #WY+46
        sta SY
        jsr sh_blk
        LDAL SHST
        cmp #2
        bcc @r
        jsr t7_clr              ; Hinweis zum Schliessen
        lda #sh_tok
        ldx #sh_tok_en
        jsr t7_sl
        lda #WX+6
        sta SX
        lda #WY+60
        sta SY
        lda #DKGRAY
        CALL setcolor
        jsr t7_draw
@r:     rts
sh_blk: lda #BLACK
        CALL setcolor
        jmp t7_draw
; Zahl A (16 Bit) dezimal an T7
t7_num: STAL SHNV
        lda #0
        STAL SHNF
        ldx #0
@d:     LDALX sh_p10
        beq @last
        STAL SHND
        lda #0
        STAL SHNC
@l:     LDAL SHNV
        CMPL SHND
        bcc @o
        SBCL SHND
        STAL SHNV
        INCL SHNC
        bra @l
@o:     LDAL SHNC
        ORAL SHNF
        beq @nx
        lda #1
        STAL SHNF
        LDAL SHNC
        clc
        adc #'0'
        jsr t7_ch
@nx:    inx
        inx
        bra @d
@last:  LDAL SHNV
        clc
        adc #'0'
        jmp t7_ch
sh_p10: .word 10000, 1000, 100, 10, 0
sh_mt:  .addr sh_tm3, sh_tm4, sh_tm5
sh_mte: .addr sh_tm3_en, sh_tm4_en, sh_tm5_en
xf_shw_key:
xf_shw_click:
        LDAL SHST               ; fertig: schliessen
        cmp #2
        bcc @r
        CALL close_win
        lda WIN                 ; Explorer: das neue Archiv zeigen
        cmp #1
        bne @a
        CALL reload_view
@a:     CALL redraw_all
@r:     rtl


; ---------- Variablen ----------
SHSRC:  .res 262
SHOUT:  .res 262
SHCUR:  .res 262
SHANM:  .res 20
SHNMR:  .res 4
SHNMB:  .res 40
SHHB:   .res 160
SHNMT:  .res 160
SHCTAB: .res 512
SHFI:   .res 48
SHPB:   .res 48
SHSTK:  .res 32
SHHD:   .res 4
SHHND:  .res 4
SHPOS:  .res 4
SHRP:   .res 4
SHMK:   .res 4
SHMK2:  .res 4
SHEND:  .res 4
SHIN:   .res 4
SHOUTB: .res 4
SHLEN:  .res 4
SHREM:  .res 4
SHCL:   .res 4
SHBB:   .res 4
SHE:    .res 4
SHST:   .res 2                  ; 1 laeuft, 2 fertig, 3 Schreibfehler, 4 kein Speicher/Datei, 5 abgebrochen
SHERR:  .res 2
SHREF:  .res 2
SHIR:   .res 2
SHSI:   .res 2
SHNQ:   .res 2
SHNM:   .res 16*32
SHNREC: .res 2
SHBO:   .res 2
SHRL:   .res 2
SHSP:   .res 2
SHSAV:  .res 2
SHTY:   .res 2
SHNML:  .res 2
SHFORK: .res 2
SHTF:   .res 2
SHHL:   .res 2
SHHT:   .res 2
SHBL:   .res 2
SHCRC:  .res 2
SHW2:   .res 2
SHN:    .res 2
SHRLN:  .res 2
SHSRCO: .res 2
SHLZN:  .res 2
SHHO:   .res 2
SHICLR: .res 2
SHTCRC: .res 2
SHNL:   .res 2
SHNC2:  .res 2
SHW:    .res 2
SHC:    .res 2
SHH:    .res 2
SHI:    .res 2
SHENT:  .res 2
SHOP:   .res 2
SHBN:   .res 2
SHEW:   .res 2
SHRC:   .res 2
SHRN:   .res 2
SHT:    .res 2
SHGN:   .res 2
SHGP:   .res 2
SHNV:   .res 2
SHNF:   .res 2
SHND:   .res 2
SHNC:   .res 2
