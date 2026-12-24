; ================================================================
; 2.2.6: Sanduhr und beweglicher Zeiger, solange GS/OS95 beschaeftigt ist
; (Bank X6). Ein Heartbeat-Task (30 mal pro Sekunde) zaehlt BZT hoch. Die
; Hauptschleife und alle Schleifen, die auf Eingaben warten, setzen BZT
; ueber bz_ok auf 0.
; - Ab BZTRK (0,1 s ohne Eingabeabfrage) bewegt der Task den Zeiger selbst
;   mit der Maus: Position aus den Maus-Bildschirmloechern der Firmware
;   ($047C/$057C, $04FC/$05FC, Steckplatz 4), sobald bz_ok gesehen hat,
;   dass sie mit der Position aus GetNextEvent uebereinstimmen (BZHOK).
; - Die Sanduhr kommt, wenn BZTH Takte lang keine Eingabe abgefragt wurde oder seit
;   BZIOW Takten auf Laufwerke zugegriffen wird, und bleibt dann mindestens BZKEEP
;   Takte (BZHOLD). Ist der Zeiger versteckt, weil ein Klick oder eine Taste
;   bearbeitet wird (BZWRAP), liegt sie ueber dem Bild (bz_over).
; Gemalt wird in das Feld des Zeigers (7 Bytes x 17 Zeilen) aus dem
; gemerkten Hintergrund savebuf. bz_ok/cur_show holen den Pfeil zurueck.
; Nicht, wenn der Zeiger versteckt ist, cur_show/cur_hide laufen (CURLK),
; ein Zubehoer den Zeiger hat, das Vollbild-Terminal laeuft oder der
; Super-Hires-Schirm aus ist.
; ================================================================
BZTRK  = 3                      ; Takte (je 1/30 s) bis der Task den Zeiger fuehrt
BZKEEP = 30                     ; so lange bleibt die Sanduhr mindestens (1 s): kein Flackern
BZIOW  = 15                     ; Takte mit Laufwerkszugriffen bis zur Sanduhr

BZHB:   .dword 0                ; Aufgabenkopf fuer SetHeartBeat
        .word 2
        .word $A55A
        .byte $5C               ; JML xf_bz_hb
        .faraddr xf_bz_hb
; vom System per JSL gerufen (8 Bit)
xf_bz_hb:
        php
        rep #$30
        pha
        phx
        phy
        phb
        phd
        lda #2                  ; naechster Aufruf in 1/30 s
        STAL BZHB+4
        LDAL BZA                ; Zaehler fuer das Drehen
        inc a
        STAL BZA
        LDAL BZT
        cmp #$7FFF
        bcs @t
        inc a
        STAL BZT
@t:     LDAL BZHOLD             ; Sanduhr bleibt mindestens BZKEEP Takte stehen
        beq @h0
        dec a
        STAL BZHOLD
@h0:    LDAL BZSL               ; BZIOT = Takte, seit denen auf Laufwerke zugegriffen wird
        beq @i0
        LDAL BZIOT
        cmp #255
        bcs @i1
        inc a
        STAL BZIOT
        bra @i1
@i0:    lda #0
        STAL BZIOT
@i1:    LDAL BZT                ; Sanduhr faellig? lange keine Eingabeabfrage ...
        CMPL BZTH
        bcs @want
        LDAL BZIOT              ; ... oder seit einer halben Sekunde Laufwerkszugriffe
        cmp #BZIOW
        bcc @nw
@want:  lda #BZKEEP
        STAL BZHOLD
@nw:    LDAL BZT
        cmp #BZTRK
        bcs @go
        LDAL BZHOLD
        bne @go
        jmp @x
@go:    LDAL BZD                ; Direktseite und Datenbank des Programms
        tcd
        sep #$20
        LDAL BZB
        pha
        plb
        lda f:$E0C029           ; Super-Hires an?
        rep #$20
        and #$0080
        beq @xx
        lda CURLK               ; Zeiger wird gerade gezeichnet/versteckt
        ora CURNDA
        ora VTON
        bne @xx
        lda SHUT
        bne @xx
        lda CURVIS
        bne @on0
        LDAL BZWRAP             ; versteckt, weil ein Klick/eine Taste bearbeitet wird:
        beq @xx                 ; Sanduhr ueber das Bild legen (bz_over)
        LDAL BZHOLD
        beq @xx
        jsr bz_over
@xx:    jmp @x
@on0:   lda OFFON
        bne @xx
@on:    LDAL BZON               ; 2.4.10: hat jemand ueber unseren Zeiger gemalt (GS/OS zeigt
        beq @on1                ; seine Meldungen direkt auf dem Schirm)? Dann gilt der gemerkte
        jsr bz_same             ; Hintergrund nicht mehr - neu holen statt ihn als Spur zu stempeln,
        bcc @on1                ; und die Hauptschleife baut das Bild danach neu auf (BZDIRT)
        jsr bz_grab
        lda #1
        STAL BZDIRT
@on1:   LDAL BZT                ; die Hauptschleife fuehrt den Zeiger gerade selbst
        cmp #BZTRK
        bcc @st
        jsr bz_pos              ; BZNX/BZNY
        LDAL BZNX
        cmp MX
        bne @mv
        LDAL BZNY
        cmp MY
        beq @st
@mv:    lda #6                  ; alten Platz: nur Hintergrund
        jsr bz_draw
        LDAL BZNX
        sta MX
        lsr
        sta SAVB
        LDAL BZNY
        sta MY
        sta SAVY
        jsr bz_grab             ; neuen Hintergrund merken
        jsr bz_frame
        bra @dr
@st:    jsr bz_frame            ; still: nur die Sanduhr drehen
        cmp #4
        bcs @x                  ; Pfeil steht schon da
        tax
        LDAL BZON
        beq @d2
        txa
        CMPL BZF
        beq @x
@d2:    txa
@dr:    STAL BZF
        jsr bz_draw
        lda #1
        STAL BZON
@x:     pld
        plb
        ply
        plx
        pla
        plp
        rtl

; welches Bild? A = 0..3 Sanduhr (dreht alle 6 Takte), 4/5 Pfeil
bz_frame:
        LDAL BZHOLD
        beq @pf
    LDAL BZA                ; alle 8 Takte das naechste Bild
        lsr
        lsr
        lsr
        and #3
        rts
@pf:    lda MX
        and #1
        clc
        adc #4
        rts

; ---------- Sanduhr ueber dem Bild, solange der Zeiger versteckt ist ----------
; (key_wrap/click verstecken ihn, waehrend sie zeichnen.) Gemerkt werden der
; Hintergrund (bzsav) und das Gemalte (bzout). Beim Wegnehmen kommt der
; Hintergrund nur dort zurueck, wo noch das Gemalte steht - was das Programm
; inzwischen dort gezeichnet hat, bleibt.
bz_over:
        jsr bz_pos
        LDAL BZA
        lsr
        lsr
        lsr
        and #3
        STAL BZOF
        LDAL BZOV               ; jeden Takt neu: das Programm malt oft darueber
        beq @new
        jsr bz_overase
@new:   LDAL BZNX
        STAL BZOX
        lsr
        sta SAVB
        LDAL BZNY
        STAL BZOY
        sta SAVY
        jsr bz_grab
        LDAL BZOF
        STAL BZF
        jsr bz_draw
        lda #1
        STAL BZOV
@r:     rts
bz_overase:
        phb
        phk
        plb
        LDAL BZOX               ; 2.4.1: Ort der Sanduhr, nicht der zuletzt benutzte des Zeigers
        lsr
        sta SAVB
        LDAL BZOY
        sta SAVY
        stz bzr
; 2.4.10: je Zeile kommt der Hintergrund dort zurueck, wo vom linken und vom rechten Rand
; her noch das Gemalte steht; ab dem ersten uebermalten Byte bleibt die Zeile, wie sie ist.
; (2.4.1 liess eine Zeile ganz stehen, sobald ein Byte uebermalt war - zeichnete das
; Programm nur ueber einen Teil der Sanduhr, etwa die Seite neben der Bildlaufleiste,
; blieb der Rest der Sanduhr als Streifen stehen. Byte fuer Byte ohne diese Grenze liess
; dagegen Flecken des alten Hintergrunds, wo das Programm zufaellig Weiss auf Weiss malt.)
@row:   jsr bz_rowx
        bcs @done
        sep #$20
@lead:  lda bzc
        cmp #160
        bcs @rend
        lda f:$E10000,x
        cmp bzout,y
        bne @trail
        lda bzsav,y
        sta f:$E10000,x
        inx
        iny
        inc bzc
        dec bzn
        bne @lead
        bra @rend
@trail: rep #$20                ; von hinten: letztes sichtbares Byte der Zeile
        lda #160
        sec
        sbc bzc
        cmp bzn
        bcc *+5
        lda bzn
        dec a
        sta bzt
        txa
        clc
        adc bzt
        tax
        tya
        clc
        adc bzt
        tay
        sep #$20
@tl:    lda bzt
        beq @rend               ; (beim ersten uebermalten Byte angekommen)
        lda f:$E10000,x
        cmp bzout,y
        bne @rend
        lda bzsav,y
        sta f:$E10000,x
        dex
        dey
        dec bzt
        bra @tl
@rend:  rep #$20
        inc bzr
        lda bzr
        cmp #17
        bcc @row
@done:  plb
        rts
; aus cur_show/cur_hide/bz_ok (CURLK gesetzt): Sanduhr ueber dem Bild weg
xf_bz_ovoff:
        LDAL BZOV
        beq @r
        jsr bz_overase
        lda #0
        STAL BZOV
@r:     rtl
; Mausposition: aus den Firmware-Loechern, wenn sie stimmen, sonst MX/MY
bz_pos:
        lda MX
        STAL BZNX
        lda MY
        STAL BZNY
        LDAL BZHOK
        cmp #2
        bcc @r
        sep #$20
        lda f:$00057C
        xba
        lda f:$00047C
        rep #$20
        cmp #320
        bcs @r
        tax
        sep #$20
        lda f:$0005FC
        xba
        lda f:$0004FC
        rep #$20
        cmp #200
        bcs @r
        STAL BZNY
        txa
        STAL BZNX
@r:     rts

; Bild Nr. A (0..6) an SAVB/SAVY malen: savebuf & Maske | Bild.
; D = Programm, DB = Hauptbank
bz_draw:
        asl
        tax
        LDALX bz_fo
        tay
        ldx #0                  ; Hintergrund holen (savebuf in der Hauptbank)
        sep #$20
@s:     lda savebuf,x
        STALX bzsav
        inx
        cpx #7*17
        bcc @s
        rep #$20
        phb                     ; ab hier eigene Bank
        phk
        plb
        ldx #0
        sep #$20
@m:     lda bzsav,x
        and bzmsk,y
        ora bzpix,y
        sta bzout,x
        inx
        iny
        cpx #7*17
        bcc @m
        rep #$20
        stz bzr
@row:   jsr bz_rowx             ; X = Schirm, Y = Index, C=1: unten raus
        bcs @done
        sep #$20
@col:   lda bzc
        cmp #160
        bcs @rend
        lda bzout,y
        sta f:$E10000,x
        inx
        iny
        inc bzc
        dec bzn
        bne @col
@rend:  rep #$20
        inc bzr
        lda bzr
        cmp #17
        bcc @row
@done:  plb
        rts

; Steht im Feld des Zeigers (SAVB/SAVY) noch, was wir zuletzt gemalt haben (bzout)? C=1 nein
bz_same:
        phb
        phk
        plb
        stz bzr
@row:   jsr bz_rowx
        bcs @eq
        sep #$20
@c:     lda bzc
        cmp #160
        bcs @re
        lda f:$E10000,x
        cmp bzout,y
        bne @ne
        inx
        iny
        inc bzc
        dec bzn
        bne @c
@re:    rep #$20
        inc bzr
        lda bzr
        cmp #17
        bcc @row
@eq:    plb
        clc
        rts
@ne:    rep #$20
        plb
        sec
        rts
; Hintergrund an SAVB/SAVY nach savebuf holen (wie cur_xfer)
bz_grab:
        phb
        phk
        plb
        stz bzr
@row:   jsr bz_rowx
        bcs @cp
        sep #$20
@col:   lda bzc
        cmp #160
        bcs @rend
        lda f:$E10000,x
        sta bzsav,y
        inx
        iny
        inc bzc
        dec bzn
        bne @col
@rend:  rep #$20
        inc bzr
        lda bzr
        cmp #17
        bcc @row
@cp:    plb                     ; zurueck in die Hauptbank
        ldx #0
        sep #$20
@c:     LDALX bzsav
        sta savebuf,x
        inx
        cpx #7*17
        bcc @c
        rep #$20
        rts

; Zeile bzr: X = Adresse in Bank $E1, Y = bzr*7, bzc = SAVB, bzn = 7.
; DB = eigene Bank. C=1: Zeile liegt unter dem Schirm
bz_rowx:
        lda SAVY
        clc
        adc bzr
        cmp #200
        bcs @r
        asl                     ; Zeilenanfang in Bank $E1 selbst rechnen: $2000 + Zeile * 160.
        asl                     ; (Nicht aus linetab - die zeigt waehrend des Zeichnens in den
        asl                     ; unsichtbaren Puffer; Schreiben dorthin traefe in Bank $E1
        asl                     ; Paletten und Systemdaten.)
        asl
        sta bzn
        asl
        asl
        clc
        adc bzn
        adc #$2000
        adc SAVB
        tax
        lda bzr
        asl
        asl
        asl
        sec
        sbc bzr
        tay
        lda SAVB
        sta bzc
        lda #7
        sta bzn
        clc
@r:     rts

bz_fo:  .word 0, 119, 238, 357, 476, 595, 714

; 2.2.7: Sanduhr sofort malen (aus cur_show/bz_main, CURLK ist gesetzt)
xf_bz_now:
        LDAL BZHBON
        beq @r
        LDAL BZHOLD
        beq @r
        lda OFFON
        ora CURNDA
        ora VTON
        ora SHUT
        bne @r
        lda CURVIS
        beq @r
        LDAL BZA
        lsr
        lsr
        lsr
        and #3
        STAL BZF
        jsr bz_draw
        lda #1
        STAL BZON
@r:     rtl
; einschalten (beim Start, einmal)
xf_bz_on:
        LDAL BZHBON
        bne @r
        tdc
        STAL BZD
        phb
        phb
        pla
        and #$00FF
        STAL BZB
        phk                     ; Bank des Sprungziels (JML) eintragen
        phk
        pla
        sep #$20
        STAL BZHB+11
        rep #$20
        lda #2
        STAL BZHB+4
        lda #0
        STAL BZT
        STAL BZON
        STAL BZHB
        STAL BZHB+2
        phk
        phk
        pla
        and #$00FF
        pha
        pea .loword(BZHB)
        TOOL $1203              ; SetHeartBeat
        bcs @r
        lda #1
        STAL BZHBON
@r:     rtl
; ausschalten (vor dem Beenden / Programmstart)
xf_bz_down:
        LDAL BZHBON
        beq @r
        phk
        phk
        pla
        and #$00FF
        pha
        pea .loword(BZHB)
        TOOL $1303              ; DelHeartBeat
        lda #0
        STAL BZHBON
        STAL BZON
@r:     rtl

; aus bz_ok (Hauptschleife): stimmen die Maus-Loecher mit MX/MY ueberein?
; Erst nach zwei verschiedenen passenden Stellen werden sie benutzt.
xf_bz_cal:
        LDAL BZHOK
        cmp #2
        bcs @r
        sep #$20
        lda f:$00057C
        xba
        lda f:$00047C
        rep #$20
        cmp MX
        bne @r
        sep #$20
        lda f:$0005FC
        xba
        lda f:$0004FC
        rep #$20
        cmp MY
        bne @r
        LDAL BZHOK
        beq @first
        lda MX                  ; zweite Stelle muss eine andere sein
        CMPL BZHX
        bne @two
        lda MY
        CMPL BZHY
        beq @r
@two:   lda #2
        STAL BZHOK
        rtl
@first: lda MX
        STAL BZHX
        lda MY
        STAL BZHY
        lda #1
        STAL BZHOK
@r:     rtl

        .include "bzspr.inc"
BZT:    .word 0                 ; Takte seit der letzten Eingabeabfrage
BZON:   .word 0                 ; der Task hat gemalt (Pfeil verschoben oder Sanduhr)
BZDIRT: .word 0                 ; 2.4.10: fremdes Bild unter dem Zeiger gesehen: Schirm neu aufbauen
BZF:    .word 0                 ; gezeigtes Bild
BZD:    .word 0
BZB:    .word 0
BZHBON: .word 0
BZTH:   .word 12                ; Takte ohne Eingabeabfrage bis zur Sanduhr (passt sich an)
BZTYP:  .word 0                 ; uebliche Dauer eines Durchlaufs der Hauptschleife
BZWRAP: .word 0                 ; 1 = Klick/Taste wird bearbeitet (Zeiger versteckt)
BZOV:   .word 0                 ; Sanduhr liegt ueber dem Bild
BZOX:   .word 0
BZOY:   .word 0
BZOF:   .word 0
BZHOLD: .word 0                 ; > 0: Sanduhr zeigen (zaehlt je Takt herunter)
BZIOT:  .word 0
BZSL:   .word 0                 ; > 0: Hauptschleife laeuft zaeh, Sanduhr bleibt
BZA:    .word 0, 0
BZIO:   .word 0                 ; GS/OS-Aufrufe seit dem letzten Durchlauf der Hauptschleife
BZHOK:  .word 0                 ; 2 = Maus-Loecher stimmen
BZHX:   .word 0
BZHY:   .word 0
BZNX:   .word 0
BZNY:   .word 0
bzr:    .word 0
bzc:    .word 0
bzn:    .word 0
bzt:    .word 0
bzsav:  .res 7*17
bzout:  .res 7*17
