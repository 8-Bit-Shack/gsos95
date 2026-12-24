; ================================================================
; GS/OS95 2.1.82: Defragmentieren mit Funktion (Bank X8), nur ProDOS.
; Aufruf aus scan.inc (X5) nach einer fehlerfreien ScanDisk-Pruefung.
; Jede zerstueckelte Datei (Sapling/Tree, nur Datengabel) wird an einen
; zusammenhaengenden freien Bereich kopiert:
;   1. neue Bloecke in der Belegungstabelle belegen und schreiben
;   2. Daten und neue Indexbloecke dorthin schreiben
;   3. Ordnereintrag auf den neuen Schluesselblock umstellen (ein Block,
;      der Umschaltpunkt)
;   4. alte Bloecke freigeben und die Tabelle schreiben
; Faellt vorher der Strom aus, bleiben hoechstens verlorene Bloecke, die
; ScanDisk (R) wieder freigibt; die Datei ist immer heil.
; Griff (16 KB): $0000 Belegungstabelle, $2000 Ordnerblock, $2200 alter
; Index/Hauptindex, $2400 alter Teilindex, $2600 neuer Index/Hauptindex,
; $2800 neuer Teilindex, $2A00 Datenblock.
; ================================================================
DFQM    = 128

; Ergebnis: DFMOV Dateien verschoben, DFSKP ohne Platz, DFERR Fehler,
; DFAB abgebrochen
xf_df_run:
        lda #0
        STAL DFMODE
        STAL DFPASS
        bra df_go
; 2.1.83: doppelt benutzte Bloecke beheben (aus ScanDisk R): jede Datei, die
; einen schon vergebenen Block benutzt, bekommt eine Kopie davon
xf_xl_run:
        lda #1
        STAL DFMODE
df_go:  lda #$FFFF
        STAL DFLC
        lda #0
        STAL DFEW               ; 2.3.0
        STAL DFEB
        STAL DFEC
        STAL DFVBAD
        STAL DFMOV
        STAL DFSKP
        STAL DFERR
        STAL DFAB
        LDAL SKPB+2
        STAL DFDEV
        LDAL SKTOT
        STAL DFTOT
        LDAL SKBM0
        STAL DFBM0
        pha                     ; Griff 16 KB
        pha
        pea $0000
        pea $9200               ; 2.1.95: +512 Pruefpuffer ab $5000, 2.2.2: Liste ab $5200
        lda USERID
        pha
        pea $C010
        pea $0000
        pea $0000
        TOOL $0902
        pla
        STAL DFHN
        pla
        STAL DFHN+2
        bcc @h
        INCL DFERR
        rtl
@h:     lda #1                  ; GS/OS-Zwischenspeicher schreiben
        STAL DFPB
        lda #0
        STAL DFPB+2
        lda #$2015
        ldx #DFPB
        jsr x8_gsos
        jsr df_rbm              ; Belegungstabelle lesen
        bcc @q0
        INCL DFERR
        jmp @end
@q0:    LDAL DFMODE
        beq @q
        jsr xl_init             ; Tabelle der vergebenen Bloecke
@q:     jsr df_walk
@end:   LDAL DFMODE             ; Defragmentieren: weitere Durchgaenge,
        bne @fin                ; solange noch etwas nach vorn rueckt
        LDAL DFAB
        bne @fin
        LDAL DFPMV
        beq @cp
        INCL DFPASS
        LDAL DFPASS
        cmp #4
        bcs @cp
        jmp @q
@cp:    jsr df_comp             ; 2.2.2: Luecken von vorn auffuellen
        lda #0
        STAL DFMODE
        JSLF xf_ui_dfagain      ; 2.4.8: nach dem Zusammenschieben passt oft mehr am Stueck -
        bcc @fin                ; noch eine Runde, solange sich etwas bewegt (ui12.inc)
        jmp @q
@fin:   LDAL DFHN+2
        pha
        LDAL DFHN
        pha
        TOOL $1002              ; DisposeHandle
        rtl

; 2.2.2: einmal durch alle Ordner (Modus 0 zusammenlegen, 1 doppelte, 2 Liste)
df_walk:
        lda #0
        STAL DFPMV
        lda #2                  ; Warteschlange: Hauptverzeichnis
        STAL DFQ
        lda #1
        STAL DFQT
        STAL DFQN               ; 2.1.93: Ring (wartende Ordner)
        lda #0
        STAL DFQH
        STAL DFQD               ; bearbeitete Ordner (Fortschritt)
@dir:   JSLF xf_df_pg           ; 2.1.92: Fortschritt nach Ordnern
        jsr df_p
        LDAL DFQN
        bne *+3
        rts
        LDAL DFQH
        asl
        tax
        LDALX DFQ
        STAL DFDB
        LDAL DFQH
        inc a
        cmp #DFQM
        bcc *+5
        lda #0
        STAL DFQH
        DECL DFQN
        INCL DFQD
        lda #1
        STAL DFDF
@db:    LDAL DFDB
        bne *+5
        jmp @dir
        CMPL DFTOT
        bcc *+5
        jmp @dir
        ldx #$2000
        jsr df_rd
        bcc *+5
        jmp @dir
        LDAL DFMODE
        beq @nc
        LDAL DFDB
        jsr xl_claim
        bcc @nc                 ; 2.2.5: Ordnerblock schon gesehen (Ordner zeigt
        jmp @dir                ; auf sich selbst/Kette im Kreis): nicht noch einmal
@nc:    LDAL DFDF
        beq @e0
        jsr df_p
        ldy #$2000+$23
        lda [PSRC],y
        and #$00FF
        STAL DFEN
        iny
        lda [PSRC],y
        and #$00FF
        STAL DFEPB
        LDAL DFEN               ; Plausibel?
        cmp #$27
        bcs *+5
        jmp @dir
        cmp #$41
        bcc *+5
        jmp @dir
        LDAL DFEPB
        beq @bad
        cmp #14
        bcc @e1a
@bad:   jmp @dir
@e1a:   lda #1
        bra @e1
@e0:    lda #0
@e1:    STAL DFEI
@ent:   LDAL DFEI
        CMPL DFEPB
        bcc *+5
        jmp @nxb
        LDAL DFAB               ; Schreibfehler: aufhoeren
        beq *+3
        rts
        jsr df_esc
        bcc @ne
        lda #1
        STAL DFAB
        rts
@ne:    LDAL DFEI               ; Lage des Eintrags
        ldx #0
        STAL DFT
@mul:   LDAL DFT                ; X = DFEI * DFEN
        beq @mx
        DECL DFT
        txa
        clc
        ADCL DFEN
        tax
        bra @mul
@mx:    txa
        clc
        adc #$2000+4
        STAL DFEO
        tay
        jsr df_p
        lda [PSRC],y
        and #$00F0
        lsr
        lsr
        lsr
        lsr
        STAL DFSTY
        cmp #$0D                ; Unterordner merken
        bne @fi
        LDAL DFQN               ; 2.1.93: Ring voll -> Ordner auslassen
        cmp #DFQM
        bcs @enx
        LDAL DFQT
        asl
        tax
        LDAL DFEO
        clc
        adc #$11
        tay
        lda [PSRC],y
        STALX DFQ
        LDAL DFQT
        inc a
        cmp #DFQM
        bcc *+5
        lda #0
        STAL DFQT
        INCL DFQN
        bra @enx
@fi:    cmp #1                  ; Seedling, Sapling, Tree, erweitert
        beq @fl
@fi2:   cmp #2                  ; 0 = geloescht
        bcc @enx
        cmp #4
        bcc @fl
        cmp #5
        bne @enx
@fl:    LDAL DFEO
        clc
        adc #$11
        tay
        lda [PSRC],y
        STAL DFKEY
        LDAL DFMODE
        bne @xl
        jsr df_file
        bra @enx
@xl:    cmp #2
        bne @xl1
        jsr df_coll             ; 2.2.2: nur in die Liste
        bra @enx
@xl1:   jsr xl_file
@enx:   INCL DFEI
        jmp @ent
@nxb:   jsr df_p
        ldy #$2002
        lda [PSRC],y
        STAL DFDB
        lda #0
        STAL DFDF
        jmp @db
; ================================================================
; 2.2.2: Zusammenschieben. Liste aller Dateien (Schluesselblock, Bloecke,
; Ordnerblock, Eintrag) ab $5200 im Griff; dann jede Luecke von vorn mit
; der groessten passenden Datei fuellen, die weiter hinten liegt (bei
; gleicher Groesse der hintersten). Passt keine, wandert die Datei direkt
; hinter der Luecke nach hinten, die Luecke waechst.
; ================================================================
DFTM    = 2000                  ; hoechstens so viele Dateien in der Liste
df_comp:
        lda #2
        STAL DFMODE
        lda #0
        STAL DFTN
        jsr df_walk
        lda #0
        STAL DFMODE
        LDAL DFTOT              ; letzter belegter Block (Fortschritt)
@lu:    dec a
        STAL DFLU
        cmp #3
        bcc @l0
        jsr df_isfree
        LDAL DFLU
        bcs @lu
@l0:    lda #3
        STAL DFHS
@hl:    LDAL DFAB
        bne @x
        jsr df_esc
        bcc @h0
        lda #1
        STAL DFAB
@x:     rts
@h0:    jsr df_hole
        bcs @x
        JSLF xf_df_pg2
        JSLF xf_ui_dfpre        ; 2.4.9: "ausfuehrlich" rueckt immer zuerst nach (ui12.inc)
        bcc @hl
        lda #0                  ; groesste passende Datei dahinter
        STAL DFBN
        STAL DFCI
        LDAL DFTN
        STAL DFCJ
@b:     LDAL DFCJ
        beq @bd
        DECL DFCJ
        jsr df_tent             ; Y = Eintrag, A = Schluessel
        CMPL DFHB
        bcc @b
        beq @b
        STAL DFCK
        iny
        iny
        lda [PSRC],y
        CMPL DFHL
        beq @b1
        bcs @b
@b1:    CMPL DFBN
        bcc @b
        bne @b2
        LDAL DFCK
        CMPL DFBK
        bcc @b
@b2:    lda [PSRC],y
        STAL DFBN
        LDAL DFCK
        STAL DFBK
        LDAL DFCJ
        inc a
        STAL DFCI
        bra @b
@bd:    LDAL DFCI
        beq @nx
        dec a
        STAL DFCI
        LDAL DFHB
        bra @mv
@nx:    JSLF xf_ui_dfslide      ; 2.4.8: zuerst Block fuer Block nach vorn ruecken (ui12.inc)
        bcc @hl2
        LDAL DFHB                ; ging nicht (grosser Datentraeger, Baumdatei): Datei dahinter
        clc                      ; woandershin, damit die Luecke waechst
        ADCL DFHL
        STAL DFCK
        LDAL DFTN
        STAL DFCJ
@n1:    LDAL DFCJ
        beq @sk
        DECL DFCJ
        jsr df_tent
        CMPL DFCK
        bne @n1
        iny
        iny
        lda [PSRC],y
        STAL DFN
        LDAL DFCJ
        STAL DFCI
        jsr df_find             ; freier Platz dafuer (liegt dahinter)
        bcs @sk
        LDAL DFR
@mv:    STAL DFTGB
        jsr df_tmov
        bcs @sk
        JSLF xf_ui_dfmapf       ; 2.4.9: Besitzerkarte nachfuehren (ui12.inc)
        jmp @hl
@sk:    LDAL DFHB                ; Luecke nicht fuellbar: dahinter weiter
        clc
        ADCL DFHL
        STAL DFHS
@hl2:   jmp @hl
; Eintrag DFCJ: Y = Lage im Griff, A = Schluesselblock
df_tent:
        LDAL DFCJ
        asl
        asl
        asl
        clc
        adc #$5200
        tay
        jsr df_p
        lda [PSRC],y
        rts
; Datei DFCI nach DFTGB verschieben. C=1 ging nicht
df_tmov:
        LDAL DFCI
        STAL DFCJ
        jsr df_tent
        iny
        iny
        iny
        iny
        lda [PSRC],y            ; Ordnerblock
        STAL DFDB
        iny
        iny
        lda [PSRC],y            ; Eintrag
        STAL DFEO
        LDAL DFDB
        ldx #$2000
        jsr df_rd
        bcs @no
        jsr df_p
        LDAL DFEO
        tay
        lda [PSRC],y
        and #$00F0
        lsr
        lsr
        lsr
        lsr
        STAL DFSTY
        tya
        clc
        adc #$11
        tay
        lda [PSRC],y
        STAL DFKEY
        jsr df_tent             ; zeigt der Eintrag noch auf die Datei?
        CMPL DFKEY
        bne @no
        LDAL DFMOV
        STAL DFCK
        lda #1
        STAL DFTGT
        jsr df_file
        lda #0
        STAL DFTGT
        LDAL DFMOV
        CMPL DFCK
        beq @no
        jsr df_tent             ; neue Lage eintragen
        LDAL DFNK
        sta [PSRC],y
        iny
        iny
        LDAL DFN
        sta [PSRC],y
        clc
        rts
@no:    sec
        rts
; Datei in die Liste (Modus 2)
df_coll:
        LDAL DFTN
        cmp #DFTM
        bcs @r
        STAL DFCJ
        jsr df_p
        LDAL DFEO
        clc
        adc #$13
        tay
        lda [PSRC],y            ; belegte Bloecke
        beq @r
        pha
        jsr df_tent
        LDAL DFKEY
        sta [PSRC],y
        iny
        iny
        pla
        sta [PSRC],y
        iny
        iny
        LDAL DFDB
        sta [PSRC],y
        iny
        iny
        LDAL DFEO
        sta [PSRC],y
        INCL DFTN
@r:     rts
; erste Luecke ab DFHS -> DFHB, DFHL. C=1 keine mehr (Rest frei)
df_hole:
        LDAL DFHS
@f:     STAL DFB
        CMPL DFTOT
        bcs @no
        jsr df_isfree
        bcs @fr
        LDAL DFB
        inc a
        bra @f
@fr:    LDAL DFB
        STAL DFHB
        STAL DFHS
@c:     INCL DFB
        CMPL DFTOT
        bcs @no
        jsr df_isfree
        bcs @c
        LDAL DFB
        sec
        SBCL DFHB
        STAL DFHL
        clc
        rts
@no:    sec
        rts

; PSRC = Anfang des Griffs
df_p:   phx
        phy
        LDAL DFHN
        sta PSRC
        LDAL DFHN+2
        sta PSRC+2
        ldy #2
        lda [PSRC],y
        tax
        lda [PSRC]
        sta PSRC
        stx PSRC+2
        ply
        plx
        rts

; Block A nach Griff+X lesen / schreiben. C=1 Fehler
xf_df_rd: jsr df_rd             ; 2.4.8: fuer das blockweise Ruecken in ui12.inc
        rtl
xf_df_wr: jsr df_wr
        rtl
xf_df_wbm: jsr df_wbm
        rtl
xf_df_esc: jsr df_esc
        rtl
df_rd:  pha
        lda #$202F
        jmp df_io
; 2.1.95: schreiben und zuruecklesen (Griff+$5000; $3000-$4FFF gehoert xl_),
; Abweichung -> C=1
df_wr:  STAL DFVB
        txa
        STAL DFVX
        LDAL DFVB
        jsr df_live             ; 2.1.97: Zelle in der Karte aufleuchten lassen
        LDAL DFVX
        tax
        LDAL DFVB
        jsr df_wr0
        bcs @r
        LDAL DFVB
        ldx #$5000
        jsr df_rd
        bcs @r
        jmp df_vcmp
@r:     rts
; 2.1.97: Block A wird geschrieben -> seine Zelle hell (gruen), die vorige
; wird "belegt". Nur wenn das Fenster oben liegt und die Zelle wechselt.
df_live:
        pha
        LDAL SKBPC
        bne @ok
        pla
        rts
@ok:    tax
        pla
        CALL gdiv
        CMPL DFLC
        bne *+3
        rts
        STAL DFLN
        lda #SKKIND
        jsr x8_istop
        bcs *+3
        rts
        lda PB
        pha
        LDAL SKI
        pha
        LDAL DFLC
        cmp #SK_N
        bcs @h
        STAL SKI
        JSLF xf_ui_dfst         ; 2.4.8: Zustand aus der Tabelle (frei / teilweise / belegt)
        lda #0
        jsr sk_cell
@h:     LDAL DFLN
        STAL DFLC
        cmp #SK_N
        bcs @x
        STAL SKI
        lda #1
        jsr sk_cell
@x:     pla
        STAL SKI
        pla
        sta PB
        rts
; Griff+DFVX mit Griff+$5000 vergleichen (512 Bytes). C=1 verschieden
df_vcmp:
        jsr df_p
        lda #0
        STAL DFVK
@c:     LDAL DFVK
        clc
        ADCL DFVX
        tay
        lda [PSRC],y
        STAL DFVT
        LDAL DFVK
        clc
        adc #$5000
        tay
        lda [PSRC],y
        CMPL DFVT
        bne @bad
        LDAL DFVK
        inc a
        inc a
        STAL DFVK
        cmp #512
        bcc @c
        clc
        rts
@bad:   INCL DFVBAD
        lda #'V'                ; 2.3.0: geschrieben, aber zurueckgelesen steht etwas anderes da
        STAL DFEW
        LDAL DFPB+12
        STAL DFEB
        lda #0
        STAL DFEC
        sec
        rts
df_wr0: pha
        lda #$2030
df_io:  STAL DFCALL
        pla
        STAL DFPB+12
        jsr df_p
        txa
        clc
        adc PSRC
        STAL DFPB+4
        lda PSRC+2
        STAL DFPB+6
        LDAL DFDEV
        STAL DFPB+2
        lda #0
        STAL DFPB+14
        STAL DFPB+10
        lda #6
        STAL DFPB
        lda #512
        STAL DFPB+8
        STAL DFPB+16
        LDAL DFCALL
        ldx #DFPB
        jsr x8_gsos
        bcc @ok
        pha                     ; 2.3.0: Ursache merken - die Meldung zeigt Art, Block und Fehlernummer
        STAL DFEC
        LDAL DFPB+12
        STAL DFEB
        LDAL DFCALL
        cmp #$2030
        beq @w
        lda #'L'
        bra @s
@w:     lda #'S'
@s:     STAL DFEW
        pla
        sec
@ok:    rts

; Belegungstabelle lesen (DFNB Bloecke ab DFBM0 nach $0000) bzw. schreiben
df_rbm: lda #$202F
        bra df_bm
df_wbm: lda #$2030
df_bm:  STAL DFBC
        LDAL DFTOT              ; (gesamt-1)/4096+1 Bloecke
        dec a
        xba
        lsr
        lsr
        lsr
        lsr
        and #$000F
        inc a
        STAL DFNB
        lda #0
        STAL DFI
@l:     LDAL DFI
        CMPL DFNB
        bcs @ok
        LDAL DFI
        xba                     ; * 512
        asl
        tax
        LDAL DFI
        clc
        ADCL DFBM0
        pha
        LDAL DFBC
        cmp #$2030
        beq @w
        pla
        jsr df_rd
        bra @c
@w:     pla
        jsr df_wr
@c:     bcs @r
        INCL DFI
        bra @l
@ok:    clc
@r:     rts

; Bit fuer Block A: Y = Byte, A = Maske
df_bit: pha
        lsr
        lsr
        lsr
        tay
        pla
        and #$0007
        tax
        LDALX df_bits
        and #$00FF
        rts
df_bits: .byte $80,$40,$20,$10,$08,$04,$02,$01
; C=1 wenn Block A frei
df_isfree:
        jsr df_bit
        STAL DFT
        jsr df_p
        lda [PSRC],y
        ANDL DFT
        and #$00FF
        beq @n
        sec
        rts
@n:     clc
        rts
df_setused:
        jsr df_bit
        eor #$FFFF
        STAL DFT
        jsr df_p
        sep #$20
        lda [PSRC],y
        ANDL DFT
        sta [PSRC],y
        rep #$20
        rts
df_setfree:
        JSLF xf_ui_dffr         ; 2.4.8: Karte folgt auch dem Freigeben
        jsr df_bit
        STAL DFT
        jsr df_p
        sep #$20
        lda [PSRC],y
        ORAL DFT
        sta [PSRC],y
        rep #$20
        rts

; Index-Eintrag A (0-255) aus dem Block bei Griff+X -> A (Z gesetzt)
df_ptr: STAL DFT2
        phx
        txa
        clc
        ADCL DFT2
        tay
        jsr df_p
        lda [PSRC],y
        and #$00FF
        STAL DFT2
        tya
        clc
        adc #$100
        tay
        lda [PSRC],y
        xba
        and #$FF00
        ORAL DFT2
        plx
        cmp #0
        rts
; Index-Eintrag DFJ im Block bei Griff+X auf A setzen
df_sptr:
        STAL DFT2
        txa
        clc
        ADCL DFJ
        tay
        jsr df_p
        sep #$20
        LDAL DFT2
        sta [PSRC],y
        rep #$20
        tya
        clc
        adc #$100
        tay
        sep #$20
        LDAL DFT2+1
        sta [PSRC],y
        rep #$20
        rts
; 512 Bytes bei Griff+X leeren
df_zero:
        jsr df_p
        txa
        tay
        clc
        adc #512
        STAL DFT2
@l:     lda #0
        sta [PSRC],y
        iny
        iny
        tya
        CMPL DFT2
        bcc @l
        rts

; ---------- eine Datei (Defragmentieren) ----------
; Datei-Art DFFST (2, 3, 5) und Schluessel DFFKEY. Zielordnung: Schluessel,
; dann je Gabel Index (bzw. Hauptindex, Teilindex, Daten). Erst zaehlen und
; pruefen, ob sie schon zusammenhaengt.
df_file:
        JSLF xf_ui_dffile       ; 2.4.9: Restzeit (ui12.inc)
        LDAL DFSTY
        STAL DFFST
        LDAL DFKEY
        STAL DFFKEY
        bne *+3
        rts
        CMPL DFTOT
        bcc *+3
        rts
        STAL DFEXP
        lda #0
        STAL DFN
        lda #1
        STAL DFCON
        LDAL DFFST
        cmp #5
        bne @one
        LDAL DFFKEY             ; erweitert: Schluesselblock, zwei Gabeln
        jsr df_chk
        bcs @er
        LDAL DFFKEY
        ldx #$2C00
        jsr df_rd
        bcs @er
        lda #0
        STAL DFFK
@fk:    jsr df_fork             ; DFSTY/DFKEY aus Gabel DFFK
        bcs @fn
        jsr df_cnt
        bcs @er
@fn:    LDAL DFFK
        bne @dn
        lda #$100
        STAL DFFK
        bra @fk
@one:   jsr df_cnt
        bcs @er
@dn:    LDAL DFTGT              ; 2.2.2: gezielt an DFR (Luecke fuellen)
        beq @dn0
        jmp df_tgt
@dn0:   LDAL DFCON
        bne @cmp
        jmp df_move
@cmp:   jsr df_find             ; zusammenhaengend: weiter vorn Platz?
        bcs @r
        LDAL DFR
        CMPL DFFKEY
        bcs @r
        jmp df_move2
@er:    INCL DFERR
@r:     rts
; 2.2.2: zusammenhaengende Datei nach DFTGB, wenn dort alles frei ist
df_tgt: LDAL DFCON
        beq @r
        LDAL DFTGB
        STAL DFR
        STAL DFB
        LDAL DFN
        STAL DFCNT
@tf:    LDAL DFB
        jsr df_isfree
        bcc @r
        INCL DFB
        DECL DFCNT
        bne @tf
        jmp df_move2
@r:     rts
; Gabel DFFK (0/$100) des Blocks $2C00 -> DFSTY, DFKEY. C=1 leer
df_fork:
        jsr df_p
        LDAL DFFK
        clc
        adc #$2C00
        tay
        lda [PSRC],y
        and #$00FF
        STAL DFSTY
        beq @no
        cmp #4
        bcs @no
        iny
        lda [PSRC],y
        STAL DFKEY
        beq @no
        clc
        rts
@no:    sec
        rts
; Bloecke einer Gabel (DFSTY 1-3, DFKEY) zaehlen und pruefen. C=1 ungueltig
df_cnt: LDAL DFKEY
        jsr df_chk
        bcc *+3
        rts
        LDAL DFSTY
        cmp #2
        bcs *+4
        clc
        rts
        LDAL DFKEY
        ldx #$2200
        jsr df_rd
        bcc *+3
        rts
        lda #0
        STAL DFJ
@l:     LDAL DFJ
        cmp #256
        bcs @dn
        ldx #$2200
        jsr df_ptr
        beq @nx
        jsr df_chk
        bcs @x
        LDAL DFSTY
        cmp #3
        bne @nx
        ldx #$2200
        LDAL DFJ
        jsr df_ptr
        ldx #$2400
        jsr df_rd
        bcs @x
        lda #0
        STAL DFK
@l2:    LDAL DFK
        cmp #256
        bcs @nx
        ldx #$2400
        jsr df_ptr
        beq @n2
        jsr df_chk
        bcs @x
@n2:    INCL DFK
        bra @l2
@nx:    INCL DFJ
        bra @l
@dn:    clc
@x:     rts
; Block A gehoert zur Datei: zaehlen, Reihenfolge pruefen. C=1 ungueltig
df_chk: CMPL DFTOT
        bcs @x
        cmp #3
        bcc @x
        CMPL DFEXP
        beq @ok
        pha
        lda #0
        STAL DFCON
        INCL DFFRG              ; 2.1.83: Fragmente zaehlen (pt.inc)
        pla
@ok:    inc a
        STAL DFEXP
        INCL DFN
        clc
        rts
@x:     sec
        rts

; freien Bereich mit DFN Bloecken suchen -> DFR. C=1 keiner
df_find:
        lda #0
        STAL DFCNT
        lda #3
        STAL DFB
@l:     LDAL DFB
        CMPL DFTOT
        bcs @no
        and #$0007              ; ganzes belegtes Byte ueberspringen
        bne @bit
        LDAL DFB
        lsr
        lsr
        lsr
        tay
        jsr df_p
        lda [PSRC],y
        and #$00FF
        bne @bit
        lda #0
        STAL DFCNT
        LDAL DFB
        clc
        adc #8
        STAL DFB
        bcs @no
        bra @l
@bit:   LDAL DFB
        jsr df_isfree
        bcs @fr
        lda #0
        STAL DFCNT
        bra @nb
@fr:    LDAL DFCNT
        bne @c
        LDAL DFB
        STAL DFR
@c:     INCL DFCNT
        LDAL DFCNT
        CMPL DFN
        bcs @yes
@nb:    INCL DFB
        bne @l
@no:    sec
        rts
@yes:   clc
        rts

; ---------- verschieben ----------
df_move:
        jsr df_find
        bcc df_move2
        INCL DFSKP
        rts
df_move2:
        lda #0                  ; 2.1.95: Schritt (Abbruch vor 3: Ziel freigeben)
        STAL DFSTEP
        LDAL DFR                ; 1. neue Bloecke belegen
        STAL DFB
        LDAL DFN
        STAL DFCNT
@u:     LDAL DFB
        jsr df_setused
        INCL DFB
        DECL DFCNT
        bne @u
        jsr df_wbm
        bcc *+5
        jmp @err
        LDAL DFR                ; 2. kopieren
        STAL DFNXT
        LDAL DFFST
        cmp #5
        beq @ext
        STAL DFSTY
        LDAL DFFKEY
        STAL DFKEY
        jsr df_mvfork
        bcc *+5
        jmp @err
        bra @sw
@ext:   INCL DFNXT              ; neuer Schluesselblock = DFR
        ldx #0                  ; alten Schluesselblock abschreiben
@cx:    phx
        txa
        clc
        adc #$2C00
        tay
        jsr df_p
        lda [PSRC],y
        pha
        tya
        clc
        adc #$200
        tay
        pla
        sta [PSRC],y
        plx
        inx
        inx
        cpx #512
        bcc @cx
        lda #0
        STAL DFFK
@xf:    jsr df_fork
        bcs @xn
        jsr df_mvfork
        bcc *+5
        jmp @err
        jsr df_p                ; neuen Schluessel der Gabel eintragen
        LDAL DFFK
        clc
        adc #$2E01
        tay
        LDAL DFNK
        sta [PSRC],y
@xn:    LDAL DFFK
        bne @xw
        lda #$100
        STAL DFFK
        bra @xf
@xw:    LDAL DFR
        ldx #$2E00
        jsr df_wr
        bcc *+5
        jmp @err
        LDAL DFR
        STAL DFNK
@sw:    lda #$2000              ; 2.1.95: Ordnerblock auf der Platte = gemerkter?
        STAL DFVX
        LDAL DFDB
        ldx #$5000
        jsr df_rd
        bcc *+5
        jmp @err
        jsr df_vcmp
        bcc *+5
        jmp @err
        jsr df_p                ; ... und der Eintrag zeigt noch auf die Datei
        LDAL DFEO
        clc
        adc #$11
        tay
        lda [PSRC],y
        CMPL DFFKEY
        beq *+5
        jmp @err
        lda #3
        STAL DFSTEP
        LDAL DFNK               ; 3. Ordnereintrag umstellen
        sta [PSRC],y
        LDAL DFDB
        ldx #$2000
        jsr df_wr
        bcs @err
        LDAL DFFST              ; 4. alte Bloecke freigeben
        cmp #5
        bne @f1
        LDAL DFFKEY
        jsr df_setfree
        lda #0
        STAL DFFK
@ff:    jsr df_fork
        bcs @fn
        jsr df_frfork
@fn:    LDAL DFFK
        bne @fw
        lda #$100
        STAL DFFK
        bra @ff
@f1:    STAL DFSTY
        LDAL DFFKEY
        STAL DFKEY
        jsr df_frfork
@fw:    jsr df_wbm
        bcs @err
        INCL DFMOV
        INCL DFPMV
        rts
@err:   INCL DFERR
        lda #1                  ; nach einem Schreibfehler aufhoeren
        STAL DFAB
        LDAL DFSTEP             ; 2.1.95: Ordner noch nicht umgestellt ->
        bne @e3                 ; reservierte Zielbloecke wieder frei
        LDAL DFR
        STAL DFB
        LDAL DFN
        STAL DFCNT
@ef:    LDAL DFB
        jsr df_setfree
        INCL DFB
        DECL DFCNT
        bne @ef
        jsr df_wbm
@e3:    rts

; Gabel DFSTY/DFKEY ab DFNXT kopieren -> DFNK neuer Schluessel. C=1 Fehler
df_mvfork:
        LDAL DFSTY
        cmp #1
        bne @ix
        LDAL DFKEY              ; Seedling: ein Block
        STAL DFOLD
        jsr df_copy
        bcs @r
        LDAL DFOLD
        STAL DFNK
        clc
@r:     rts
@ix:    LDAL DFNXT
        STAL DFNK
        INCL DFNXT
        ldx #$2600
        jsr df_zero
        LDAL DFKEY
        ldx #$2200
        jsr df_rd
        bcs @r
        lda #0
        STAL DFJ
@l:     LDAL DFJ
        cmp #256
        bcc *+5
        jmp @wk
        ldx #$2200
        jsr df_ptr
        bne *+5
        jmp @nx
        STAL DFOLD
        LDAL DFSTY
        cmp #3
        beq @tree
        jsr df_copy             ; Sapling: Datenblock
        bcs @r
        LDAL DFOLD
        ldx #$2600
        jsr df_sptr
        jmp @nx
@tree:  LDAL DFNXT              ; Tree: neuer Teilindex
        STAL DFNIX
        INCL DFNXT
        ldx #$2800
        jsr df_zero
        LDAL DFOLD
        ldx #$2400
        jsr df_rd
        bcc *+5
        jmp @r
        lda #0
        STAL DFK
@l2:    LDAL DFK
        cmp #256
        bcs @w2
        ldx #$2400
        jsr df_ptr
        beq @n2
        STAL DFOLD
        jsr df_copy
        bcc *+5
        jmp @r
        LDAL DFJ
        pha
        LDAL DFK
        STAL DFJ
        LDAL DFOLD
        ldx #$2800
        jsr df_sptr
        pla
        STAL DFJ
@n2:    INCL DFK
        bra @l2
@w2:    LDAL DFNIX
        ldx #$2800
        jsr df_wr
        bcc *+5
        jmp @r
        LDAL DFNIX
        ldx #$2600
        jsr df_sptr
@nx:    INCL DFJ
        jmp @l
@wk:    LDAL DFNK
        ldx #$2600
        jmp df_wr

; Block DFOLD nach DFNXT kopieren; danach DFOLD = Ziel, DFNXT + 1
df_copy:
        LDAL DFOLD
        ldx #$2A00
        jsr df_rd
        bcs @r
        LDAL DFNXT
        ldx #$2A00
        jsr df_wr
        bcs @r
        LDAL DFNXT
        STAL DFOLD
        INCL DFNXT
        clc
@r:     rts

; alte Bloecke einer Gabel (DFSTY, DFKEY) freigeben
df_frfork:
        LDAL DFKEY
        jsr df_setfree
        LDAL DFSTY
        cmp #2
        bcs *+3
        rts
        LDAL DFKEY
        ldx #$2200
        jsr df_rd
        bcs @r
        lda #0
        STAL DFJ
@l:     LDAL DFJ
        cmp #256
        bcs @r
        ldx #$2200
        jsr df_ptr
        beq @nx
        STAL DFOLD
        jsr df_setfree
        LDAL DFSTY
        cmp #3
        bne @nx
        LDAL DFOLD
        ldx #$2400
        jsr df_rd
        bcs @nx
        lda #0
        STAL DFK
@l2:    LDAL DFK
        cmp #256
        bcs @nx
        ldx #$2400
        jsr df_ptr
        beq @n2
        jsr df_setfree
@n2:    INCL DFK
        bra @l2
@nx:    INCL DFJ
        bra @l
@r:     rts

; ---------- 2.1.83: doppelt benutzte Bloecke (Modus 1) ----------
; Tabelle der vergebenen Bloecke bei $3000 (1 = vergeben). Bloecke 0/1,
; Belegungstabelle vorab vergeben.
xl_init:
        ldx #$3000
@z:     jsr df_zero
        txa
        clc
        adc #512
        tax
        cpx #$5000
        bcc @z
        lda #0
        jsr xl_claim
        lda #1
        jsr xl_claim
        lda #0
        STAL DFI
@b:     LDAL DFI
        CMPL DFNB
        bcs @r
        clc
        ADCL DFBM0
        jsr xl_claim
        INCL DFI
        bra @b
@r:     rts
; Block A vergeben. C=1 wenn er schon vergeben war
xl_claim:
        jsr df_bit
        STAL DFT
        tya
        clc
        adc #$3000
        tay
        jsr df_p
        lda [PSRC],y
        ANDL DFT
        and #$00FF
        bne @dup
        sep #$20
        lda [PSRC],y
        ORAL DFT
        sta [PSRC],y
        rep #$20
        clc
        rts
@dup:   sec
        rts
; freien Block holen, belegen, Tabelle schreiben -> A. C=1 kein Platz
xl_alloc:
        lda #1
        STAL DFN
        jsr df_find
        bcs @r
        LDAL DFR
        jsr df_setused
        LDAL DFR
        jsr xl_claim
        jsr df_wbm
        bcs @r
        LDAL DFR
@r:     rts
; doppelten Block A ersetzen: neuer Block, Inhalt kopieren -> A neu. C=1 Fehler
xl_dup: STAL DFOLD
        jsr xl_alloc
        bcs @r
        STAL DFNXT
        jsr df_copy             ; DFOLD -> DFNXT, danach DFOLD = neu
        bcs @r
        INCL DFMOV
        LDAL DFOLD
@r:     rts

; eine Datei (DFSTY 1/2/3/5, DFKEY), Eintrag DFEO im Ordnerblock $2000
xl_file:
        LDAL DFKEY
        beq @r
        CMPL DFTOT
        bcs @r
        LDAL DFSTY
        cmp #5
        beq @ext
        cmp #1
        bne @tr
        LDAL DFKEY              ; Seedling: Schluessel selbst doppelt?
        jsr xl_claim
        bcc @r
        LDAL DFKEY
        jsr xl_dup
        bcs @er
        pha
        jsr df_p
        LDAL DFEO
        clc
        adc #$11
        tay
        pla
        sta [PSRC],y
        LDAL DFDB
        ldx #$2000
        jsr df_wr
        bcs @er
@r:     rts
@tr:    jmp xl_tree
@er:    INCL DFERR
        rts
@ext:   LDAL DFKEY
        jsr xl_claim
        bcc @e0
        INCL DFSKP              ; Schluesselblock doppelt: nicht behebbar
        rts
@e0:    LDAL DFKEY
        STAL DFFKEY
        ldx #$2C00
        jsr df_rd
        bcs @er
        lda #0
        STAL DFFK
@ef:    jsr df_fork
        bcs @en
        LDAL DFSTY
        cmp #1
        bne @et
        LDAL DFKEY              ; Seedling-Gabel
        jsr xl_claim
        bcc @en
        LDAL DFKEY
        jsr xl_dup
        bcs @er
        pha
        jsr df_p
        LDAL DFFK
        clc
        adc #$2C01
        tay
        pla
        sta [PSRC],y
        LDAL DFFKEY
        ldx #$2C00
        jsr df_wr
        bcs @er
        bra @en
@et:    jsr xl_tree
@en:    LDAL DFFK
        bne @r2
        lda #$100
        STAL DFFK
        bra @ef
@r2:    rts
; Sapling/Tree DFSTY, DFKEY: doppelte Datenbloecke ersetzen
xl_tree:
        LDAL DFKEY
        jsr xl_claim
        bcc @k
        INCL DFSKP              ; Indexblock doppelt: nicht behebbar
        rts
@k:     LDAL DFKEY
        STAL DFIK
        ldx #$2200
        jsr df_rd
        bcs @er
        LDAL DFSTY
        cmp #3
        beq @t
        ldx #$2200
        jmp xl_data
@t:     lda #0
        STAL DFJ2
@l:     LDAL DFJ2
        cmp #256
        bcs @r
        ldx #$2200
        jsr df_ptr
        beq @nx
        pha
        jsr xl_claim
        pla
        bcc @ok
        INCL DFSKP
        bra @nx
@ok:    STAL DFIK
        ldx #$2400
        jsr df_rd
        bcs @nx
        ldx #$2400
        jsr xl_data
@nx:    INCL DFJ2
        bra @l
@er:    INCL DFERR
@r:     rts
; Datenzeiger im Indexblock bei Griff+X (Block DFIK) pruefen und ersetzen
xl_data:
        txa
        STAL DFIB
        lda #0
        STAL DFJ
        STAL DFDTY
@l:     LDAL DFJ
        cmp #256
        bcs @w
        LDAL DFIB
        tax
        LDAL DFJ
        jsr df_ptr
        beq @nx
        STAL DFT3
        CMPL DFTOT
        bcs @nx
        LDAL DFT3
        jsr xl_claim
        bcc @nx
        LDAL DFT3
        jsr xl_dup
        bcs @er
        pha
        LDAL DFIB
        tax
        pla
        jsr df_sptr
        lda #1
        STAL DFDTY
@nx:    INCL DFJ
        bra @l
@w:     LDAL DFDTY
        beq @r
        LDAL DFIK
        LDAL DFIB
        tax
        LDAL DFIK
        jsr df_wr
        bcs @er
@r:     rts
@er:    INCL DFERR
        rts

; Esc oder Klick? C=1 abbrechen
df_esc: pea $0000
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

DFDEV:  .res 2
DFTOT:  .res 2
DFBM0:  .res 2
DFNB:   .res 2
DFBC:   .res 2
DFCALL: .res 2
DFPB:   .res 24                 ; 2.1.86: pCount 6, transferCount bis +21 (vorher Griff ueberschrieben)
DFHN:    .res 4
DFVB:   .res 2                  ; 2.1.95: Pruefung nach dem Schreiben
DFVX:   .res 2
DFVK:   .res 2
DFVT:   .res 2
DFVBAD: .res 2
DFSTEP: .res 2
DFQ:    .res 2*DFQM
DFQH:   .res 2
DFQT:   .res 2
DFQN:   .res 2
DFQD:   .res 2
DFDB:   .res 2
DFDF:   .res 2
DFEN:   .res 2
DFEPB:  .res 2
DFEI:   .res 2
DFEO:   .res 2
DFSTY:  .res 2
DFKEY:  .res 2
DFN:    .res 2
DFCON:  .res 2
DFEXP:  .res 2
DFR:    .res 2
DFB:    .res 2
DFCNT:  .res 2
DFNXT:  .res 2
DFNIX:  .res 2
DFOLD:  .res 2
DFI:    .res 2
DFJ:    .res 2
DFK:    .res 2
DFT:    .res 2
DFT2:   .res 2
DFMOV:  .res 2
DFLC:   .res 2                  ; 2.1.97: zuletzt hell gezeichnete Zelle
DFLN:   .res 2
DFSKP:  .res 2
DFERR:  .res 2
DFAB:   .res 2
DFEW:   .res 2                  ; 2.3.0: Ursache des Abbruchs: 'S' schreiben, 'L' lesen, 'V' Vergleich, 0 = Eintrag passt nicht
DFEB:   .res 2                  ;         Block
DFEC:   .res 2                  ;         GS/OS-Fehlernummer
DFMODE: .res 2
DFFRG:  .res 2
DFPASS: .res 2
DFTGT:  .res 2                  ; 2.2.2: Zusammenschieben
DFTGB:  .res 2
DFTN:   .res 2
DFHS:   .res 2
DFHB:    .res 2
DFHL:   .res 2
DFLU:   .res 2
DFBN:   .res 2
DFBK:   .res 2
DFCI:   .res 2
DFCJ:   .res 2
DFCK:   .res 2
DFPMV:  .res 2
DFFST:  .res 2
DFFKEY: .res 2
DFFK:   .res 2
DFNK:   .res 2
DFIK:   .res 2
DFIB:   .res 2
DFJ2:   .res 2
DFT3:   .res 2
DFDTY:  .res 2
