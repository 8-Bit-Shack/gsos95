; ================================================================
; GS/OS95: ScanDisk-Pruefung (Bank X7). Aufruf aus scan.inc (X5).
; Parameterblock SKPB, Zaehler SKEL..SKNF, SKH, SKBM0, SKTOT liegen in X5
; und werden ueber lange Adressen benutzt.
; ================================================================
xf_sk_chk:
        lda #0
        STAL SDRE
        STAL SKFIX
        jsr sd_chk
        rtl

; 2.1.82: Reparieren. Erst ein Durchgang, der beim Vergleich korrigiert,
; dann noch einmal pruefen. SKFIX Bit 0: benutzte, aber frei markierte
; Bloecke belegen (immer). Bit 1: verlorene Bloecke freigeben und falsche
; Blockzahlen eintragen - nur wenn der Baum vollstaendig und heil gelesen
; wurde (keine ungueltigen Zeiger, keine Doppelbelegung, nichts
; uebersprungen), sonst koennten Bloecke ungelesener Teile verloren gehen.
xf_sk_fix:
        lda #0
        STAL SDRE
        lda #1
        STAL SKFIX
        LDAL SKEP
        ORAL SKED
        ORAL SKUNK
        bne @b
        lda #3
        STAL SKFIX
@b:     lda #0
        STAL SKFN
        STAL SKWE
        lda #1                  ; erst alles schreiben, was GS/OS noch haelt
        STAL SDPB
        lda #0
        STAL SDPB+2
        lda #$2015              ; Flush
        ldx #SDPB
        jsr x7_gsos
        LDAL SKED               ; 2.1.83: doppelt benutzte Bloecke merken
        STAL SKXL
        jsr sd_chk
        lda #0
        STAL SKFIX
        LDAL SKAB
        bne @r
        LDAL SKXL               ; Querverweise: Kopien anlegen (df.inc)
        beq @ck
        LDAL SKUNK
        bne @ck
        JSLF xf_xl_run
        LDAL SKFN
        clc
        ADCL DFMOV
        STAL SKFN
        LDAL DFERR
        beq @x1
        INCL SKWE
@x1:    jsr sd_chk              ; jetzt heil? Dann auch Verlorenes freigeben
        LDAL SKAB
        bne @r
        LDAL SKEP
        ORAL SKED
        ORAL SKUNK
        bne @ck
        LDAL SKEL
        ORAL SKEB
        ORAL SKEF
        beq @ck
        lda #3
        STAL SKFIX
        jsr sd_chk
        lda #0
        STAL SKFIX
@ck:    jsr sd_chk              ; Ergebnis neu pruefen
@r:     rtl

; GS/OS-Aufruf mit SDPB (diese Bank)
x7_gsos:
        STAL X7GN
        phk
        phk
        pla
        and #$00FF
        pha
        lda #SDPB
        pha
        LDAL X7GN
        pha
        CALL bz_io              ; 2.2.7: Zugriff zaehlen (Sanduhr)
        jsl $E100B0
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        rts
; Esc oder Klick? C=1 abbrechen
x7_esc: pha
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

; ================================================================
; Echte Pruefung (nur ProDOS, nur lesen): alle Ordner und Dateien
; ablaufen, jeden benutzten Block in einer eigenen Tabelle abhaken
; (Griff 10 KB: Tabelle $0000, Ordnerblock $2000, Haupt-/Erweiterungs-
; block $2200, Indexblock $2400), dann mit der Belegungstabelle des
; Datentraegers vergleichen. Gezaehlt werden:
;   SKEL verlorene Bloecke (belegt markiert, aber von nichts benutzt)
;   SKEF benutzte Bloecke, die als frei markiert sind (gefaehrlich)
;   SKED doppelt benutzte Bloecke (zwei Dateien teilen einen Block)
;   SKEB Eintraege mit falscher Blockzahl
;   SKEP ungueltige Blockzeiger (hinter dem Ende) / unlesbare Bloecke
; ================================================================
SKQM   = 192                    ; Ordner in der Warteschlange
sd_chk: LDAL SKPB+2             ; Geraet
        STAL SDPB+2
        jsr sk_hnew
        bcc *+3
        rts
        ldy #0                  ; Tabelle leeren
        lda #0
@z:     sta [PSRC],y
        iny
        iny
        cpy #$2000
        bcc @z
        ldx #SKEND-SKEL-2       ; Zaehler leeren
@zc:    STALX SKEL
        dex
        dex
        bpl @zc
        lda #0
        STAL SKUNK
        STAL SKDTY
        STAL SKMK
        lda #0
        jsr sk_mark
        lda #1
        jsr sk_mark
        LDAL SKTOT              ; Bloecke der Belegungstabelle: (gesamt-1)/4096+1
        dec a
        xba
        lsr
        lsr
        lsr
        lsr
        and #$000F
        inc a
        STAL SKNB
        LDAL SKBM0
        STAL SKT3
@bm:    LDAL SKNB
        beq @q
        LDAL SKT3
        jsr sk_mark
        INCL SKT3
        DECL SKNB
        bra @bm
@q:     lda #2                  ; Warteschlange: Hauptverzeichnis
        STAL SKQ
        lda #1
        STAL SKQT
        STAL SKQN               ; 2.1.93: Ring, SKQN = wartende Ordner
        lda #0
        STAL SKQH
; ---------- naechster Ordner ----------
@dir:   LDAL SKQN               ; 2.1.93: Ring statt Reihe (vorher hoechstens
        bne *+5                 ; 192 Ordner insgesamt, danach "verlorene" Bloecke)
        jmp sk_cmp
        LDAL SKQH
        asl
        tax
        LDALX SKQ
        STAL SKDB
        LDAL SKQH
        inc a
        cmp #SKQM
        bcc *+5
        lda #0
        STAL SKQH
        DECL SKQN
        lda #1
        STAL SKDF               ; erster Block des Ordners
        jsr x7_esc
        bcc @db
        lda #1
        STAL SKAB
        rts
@db:    JSLF xf_sk_pg           ; 2.1.92: Fortschritt nach abgehakten Bloecken
        jsr sk_hptr             ; (Zeichnen kann PSRC aendern)
        LDAL SKDB
        bne *+5
        jmp @dir
        CMPL SKTOT
        bcc @dr
        INCL SKEP
        jmp @dir
@dr:    jsr sk_markd            ; schon gesehen: Schleife, Ordner nicht weiter lesen
        bcc *+5
        jmp @dir
        LDAL SKDB
        ldx #$2000
        jsr sk_blkh
        bcc @ok
        INCL SKEP
        jmp @dir
@ok:    LDAL SKDF
        beq @e0
        ldy #$2000+$23          ; Eintragslaenge, Eintraege je Block
        lda [PSRC],y
        and #$00FF
        cmp #$27
        bcc @bad
        cmp #$41
        bcs @bad
        STAL SKEN
        iny
        lda [PSRC],y
        and #$00FF
        beq @bad
        cmp #14
        bcs @bad
        STAL SKEPB
        lda #1
        bra @e1
@bad:   INCL SKEP
        jmp @dir
@e0:    lda #0
@e1:    STAL SKEI
@ent:   LDAL SKEI
        CMPL SKEPB
        bcc *+5
        jmp @nxb
        LDAL SKEI               ; Lage des Eintrags
        jsr sk_emul
        clc
        adc #$2000+4
        STAL SKEO
        tay
        lda [PSRC],y
        and #$00F0
        lsr
        lsr
        lsr
        lsr
        STAL SKSTY
        bne *+5
        jmp @enx
        cmp #$0D                ; Unterordner: in die Warteschlange
        bne @fi
        INCL SKND
        LDAL SKQN               ; 2.1.93: zu viele wartende Ordner
        cmp #SKQM
        bcc @qok
        INCL SKUNK              ; zu viele Ordner: nicht alles gelesen
        jmp @enx
@qok:   LDAL SKQT
        asl
        tax
        LDAL SKEO
        clc
        adc #$11
        tay
        lda [PSRC],y
        STALX SKQ
        LDAL SKQT
        inc a
        cmp #SKQM
        bcc *+5
        lda #0
        STAL SKQT
        INCL SKQN
        jmp @enx
@fi:    cmp #4                  ; Pascal-Bereich und Unbekanntes: lassen
        beq @unk
        cmp #6
        bcc @known
@unk:   INCL SKUNK
        jmp @enx
@known:
        INCL SKNF
        LDAL SKEP               ; 2.2.5: Fehlerstand vor der Datei merken
        clc
        ADCL SKUNK
        STAL SKEP0
        lda #0
        STAL SKCNT
        LDAL SKEO
        clc
        adc #$11
        tay
        lda [PSRC],y
        STAL SKKEY
        LDAL SKSTY
        cmp #5
        beq @ext
        jsr sk_fork
        bra @cnt
@ext:   LDAL SKKEY              ; erweitert: Schluesselblock mit zwei Gabeln
        jsr sk_markc
        LDAL SKKEY
        CMPL SKTOT
        bcs @cnt
        ldx #$2200
        jsr sk_blkh
        bcc @x1
        INCL SKEP
        bra @cnt
@x1:    ldy #$2200+$100         ; Ressourcengabel merken
        lda [PSRC],y
        and #$000F
        STAL SKRST
        iny
        lda [PSRC],y
        STAL SKRKY
        ldy #$2200              ; Datengabel
        lda [PSRC],y
        and #$000F
        STAL SKSTY
        iny
        lda [PSRC],y
        STAL SKKEY
        jsr sk_fork
        LDAL SKRST
        STAL SKSTY
        LDAL SKRKY
        STAL SKKEY
        jsr sk_fork
@cnt:   LDAL SKEO               ; Blockzahl im Eintrag
        clc
        adc #$13
        tay
        lda [PSRC],y
        CMPL SKCNT
        beq @enx
        INCL SKEB
        LDAL SKFIX              ; reparieren: richtige Zahl eintragen
        and #2
        beq @enx
        LDAL SKEP               ; 2.2.5: nicht, wenn ein Block der Datei
        clc                     ; unlesbar war (Zahl waere zu klein)
        ADCL SKUNK
        CMPL SKEP0
        bne @enx
        LDAL SKCNT
        sta [PSRC],y
        LDAL SKDB
        ldx #$2000
        jsr sk_blkw
        bcc @fx
        INCL SKWE
        bra @enx
@fx:    INCL SKFN
@enx:   JSLF xf_sk_pg           ; 2.1.92: nach jeder Datei
        jsr sk_hptr
        INCL SKEI
        jmp @ent
@nxb:   ldy #$2002              ; naechster Block des Ordners
        lda [PSRC],y
        STAL SKDB
        lda #0
        STAL SKDF
        jmp @db

; Gabel/Datei: Art SKSTY (1 Seedling, 2 Sapling, 3 Tree), Schluessel SKKEY
sk_fork:
        LDAL SKKEY
        beq @r
        jsr sk_markc
        LDAL SKSTY
        cmp #1
        beq @r
        cmp #2
        bne @t
        LDAL SKKEY
        jmp sk_index
@t:     cmp #3
        beq @tr
        INCL SKUNK              ; unbekannte Gabelart
        rts
@tr:    LDAL SKKEY              ; Hauptindex
        CMPL SKTOT
        bcs @r
        ldx #$2200
        jsr sk_blkh
        bcc @m
        INCL SKEP
@r:     rts
@m:     lda #0
        STAL SKJ
@ml:    LDAL SKJ
        cmp #256
        bcs @r
        clc
        adc #$2200
        tay
        lda [PSRC],y
        and #$00FF
        STAL SKT
        tya
        clc
        adc #$100
        tay
        lda [PSRC],y
        xba
        and #$FF00
        ORAL SKT
        beq @mn
        pha
        jsr sk_markc
        pla
        jsr sk_index
@mn:    INCL SKJ
        bra @ml
; Indexblock A: Datenbloecke abhaken
sk_index:
        CMPL SKTOT
        bcs @r
        ldx #$2400
        jsr sk_blkh
        bcc @g
        INCL SKEP
@r:     rts
@g:     ldy #$2400
@l:     lda [PSRC],y
        and #$00FF
        STAL SKT
        phy
        tya
        clc
        adc #$100
        tay
        lda [PSRC],y
        ply
        xba
        and #$FF00
        ORAL SKT
        beq @n
        phy
        jsr sk_markc
        ply
@n:     iny
        cpy #$2500
        bcc @l
        rts

; A * SKEN -> A (Eintrag * Laenge)
sk_emul:
        pha
        LDAL SKEN
        tax
        pla
        CALL gmul
        rts

; Block A abhaken und zaehlen (Datei); ungueltig/doppelt zaehlen
sk_markc:
        CMPL SKTOT
        bcc @g
        INCL SKEP
        rts
@g:     pha
        INCL SKCNT
        pla
sk_mark:
        jsr sk_mbit
        bcc @r
        INCL SKED               ; doppelt
@r:     rts
; Ordnerblock abhaken: C=1 schon gesehen (dann doppelt gezaehlt)
sk_markd:
        jsr sk_mbit
        bcc @r
        INCL SKED
@r:     rts
; Bit fuer Block A setzen; C=1 war schon gesetzt
sk_mbit:
        STAL SKMB
        and #$0007
        tax
        LDALX sk_bits
        and #$00FF
        STAL SKT
        LDAL SKMB
        lsr
        lsr
        lsr
        tay
        lda [PSRC],y
        and #$00FF
        STAL SKT2
        ANDL SKT
        bne @y
        LDAL SKT2
        ORAL SKT
        sep #$20
        sta [PSRC],y
        rep #$20
        INCL SKMK               ; 2.1.92: abgehakt (Fortschritt)
        clc
        rts
@y:     sec
        rts
sk_bits: .byte $80,$40,$20,$10,$08,$04,$02,$01

; Block A nach Griff+X lesen. C=1 Fehler
sk_blkh:
        STAL SDPB+12
        txa
        clc
        adc PSRC
        STAL SDPB+4
        lda PSRC+2
        STAL SDPB+6
        lda #0
        STAL SDPB+14
        STAL SDPB+10
        lda #6
        STAL SDPB
        lda #512
        STAL SDPB+8
        STAL SDPB+16
        lda #3                  ; 2.4.7: bis zu drei Versuche (Disketten melden beim ersten
        STAL SDTRY              ; Zugriff gern einen Fehler)
@t:     lda #$202F              ; DRead
        ldx #SDPB
        jsr x7_gsos
        bcc @k
        STAL SDRE               ; Fehlernummer fuer die Meldung
        LDAL SDTRY
        dec a
        STAL SDTRY
        bne @t
        sec
@k:     php
        LDAL SKH                ; PSRC wieder auf den Griff
        jsr sk_hptr
        plp
        rts

; Griff+X nach Block A schreiben. C=1 Fehler
sk_blkw:
        STAL SDPB+12
        txa
        clc
        adc PSRC
        STAL SDPB+4
        lda PSRC+2
        STAL SDPB+6
        lda #0
        STAL SDPB+14
        STAL SDPB+10
        lda #6
        STAL SDPB
        lda #512
        STAL SDPB+8
        STAL SDPB+16
        lda #$2030              ; DWrite
        ldx #SDPB
        jsr x7_gsos
        php
        LDAL SKH
        jsr sk_hptr
        plp
        rts

; Griff (10 KB, fest) holen; PSRC = Anfang. C=1 kein Speicher
sk_hnew:
        LDAL SKH
        ORAL SKH+2
        bne @h
        pha
        pha
        pea $0000
        pea $2800
        lda USERID
        pha
        pea $C010
        pea $0000
        pea $0000
        TOOL $0902              ; NewHandle
        pla
        STAL SKH
        pla
        STAL SKH+2
        bcc @h
        lda #0
        STAL SKH
        STAL SKH+2
        sec
        rts
@h:     jsr sk_hptr
        clc
        rts
sk_hptr:
        LDAL SKH
        sta PSRC
        LDAL SKH+2
        sta PSRC+2
        ldy #2
        lda [PSRC],y
        tax
        lda [PSRC]
        sta PSRC
        stx PSRC+2
        rts

; ---------- Vergleich mit der Belegungstabelle ----------
sk_cmp: LDAL SKEP               ; 2.2.5: Lesefehler, Doppeltes oder Ungelesenes
        ORAL SKED               ; in DIESEM Durchgang: nichts freigeben, sonst
        ORAL SKUNK              ; gingen Bloecke guter Dateien verloren
        beq @fr
        LDAL SKFIX
        and #$FFFD
        STAL SKFIX
@fr:    LDAL SKBM0
        STAL SKT3               ; Tabellenblock
        lda #0
        STAL SKJ                ; erster Block dieses Tabellenblocks
@b:     LDAL SKJ
        CMPL SKTOT
        bcc *+5
        jmp @done
        LDAL SKT3
        ldx #$2200
        jsr sk_blkh
        bcc @g
        INCL SKEP
        jmp @done
@g:     lda #0
        STAL SKDTY
        ldy #0                  ; 512 Bytes = 4096 Bloecke
@by:    LDAL SKJ
        CMPL SKTOT
        bcc *+5
        jmp @done
        tya
        STAL SKBY
        phy
        tya
        clc
        adc #$2200
        tay
        lda [PSRC],y            ; 1 = frei
        and #$00FF
        STAL SKFB
        LDAL SKJ                ; abgehakt (Tabelle bei Block/8)
        lsr
        lsr
        lsr
        tay
        lda [PSRC],y
        and #$00FF
        STAL SKSB
        lda #8
        STAL SKK
@bit:   LDAL SKJ
        CMPL SKTOT
        bcc *+5
        jmp @bx
        LDAL SKFB
        and #$0080
        beq @used
        LDAL SKSB               ; frei markiert, aber benutzt
        and #$0080
        beq @nx
        INCL SKEF
        LDAL SKFIX
        and #1
        beq @nx
        jsr sk_xbit             ; Bit loeschen = belegt
        sep #$20
        eor #$FF
        and [PSRC],y
        bra @wb
        .a16
@used:  LDAL SKSB               ; belegt markiert, aber nicht benutzt
        and #$0080
        bne @nx
        INCL SKEL
        LDAL SKFIX
        and #2
        beq @nx
        jsr sk_xbit             ; Bit setzen = frei
        sep #$20
        ora [PSRC],y
@wb:    sta [PSRC],y
        rep #$20
        lda #1
        STAL SKDTY
        INCL SKFN
@nx:    LDAL SKFB
        asl
        STAL SKFB
        LDAL SKSB
        asl
        STAL SKSB
        INCL SKJ
        DECL SKK
        beq *+5
        jmp @bit
@bx:    ply
        iny
        cpy #512
        bcs *+5
        jmp @by
        jsr sk_wbm
        INCL SKT3
        jmp @b
@done:  jsr sk_wbm
        lda #1
        STAL SKDONE
        rts
; Maske des aktuellen Bits (8 - SKK) -> A (8 Bit gueltig), Y = Byte in $2200
sk_xbit:
        lda #8
        sec
        SBCL SKK
        tax
        LDALX sk_bits
        and #$00FF
        pha
        LDAL SKBY
        clc
        adc #$2200
        tay
        pla
        rts
; geaenderten Tabellenblock SKT3 zurueckschreiben
sk_wbm: LDAL SKDTY
        beq @r
        LDAL SKT3
        ldx #$2200
        jsr sk_blkw
        bcc @ok
        INCL SKWE
        INCL SKEP
@ok:    lda #0
        STAL SKDTY
@r:     rts

X7GN:   .res 2
SKNB:   .res 2
SKH:    .res 4                  ; Griff der Pruefung
SKQ:    .res 2*SKQM             ; Ordner-Warteschlange
SKQH:   .res 2
SKQT:   .res 2
SKQN:   .res 2
SKDB:   .res 2
SKDF:   .res 2
SKEN:   .res 2
SKEPB:  .res 2
SKEI:   .res 2
SKEO:   .res 2
SKSTY:  .res 2
SKKEY:  .res 2
SKRST:  .res 2
SKRKY:  .res 2
SKCNT:  .res 2
SKJ:    .res 2
SKK:    .res 2
SKMB:   .res 2
SKT2:   .res 2
SKT3:   .res 2
SKFB:   .res 2
SKSB:   .res 2
SDTRY:  .res 2
SDRE:   .word 0                 ; 2.4.7: letzter Lesefehler der Pruefung (0 = keiner)
SDPB:   .res 24                 ; DRead/DWrite pCount 6 (bis +21)
SKMK:   .res 2                  ; 2.1.92: abgehakte Bloecke
SKFIX:  .res 2                  ; Bit 0/1: reparieren (xf_sk_fix)
SKFN:   .res 2                  ; Zahl der Korrekturen
SKWE:   .res 2                  ; Schreibfehler beim Reparieren
SKUNK:  .res 2                  ; Teile nicht gelesen (Pascal, unbekannt, zu viele Ordner)
SKDTY:  .res 2
SKBY:   .res 2
SKXL:   .res 2
SKEP0:  .res 2                  ; 2.2.5: SKEP+SKUNK vor der Datei
