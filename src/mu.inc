; ================================================================
; GS/OS95 2.1.84: Musik - MOD-Dateien (4 Kanaele, "M.K.") ueber den
; Ensoniq-Klangchip (DOC) des IIgs. Fensterart 57, Bank X6.
; Datei ganz in einen Griff laden; Samples (vorzeichenbehaftet) werden
; vorzeichenlos (0 -> 1) ins Klang-RAM geschrieben, je Sample eine Tabelle
; "Anschlag" (bis Schleifenende, dahinter 0 = Halt, Einmal-Modus) und bei
; Schleifen eine "Schleifen"-Tabelle, ganz mit der Schleife gefuellt
; (Freilauf). Tabellen liegen auf ihre Groesse ausgerichtet (256 B..32 KB),
; die ersten 8 KB bleiben fuer die Systemklaenge frei.
; Takt: GetTick (60 Hz) -> Ticks mit Tempo*2/5 Hz (125 BPM = 50 Hz).
; Effekte: A Lautstaerke gleiten, B Sprung, C Lautstaerke, D Musterende,
; F Tempo/Geschwindigkeit. Oszillatoren 28-31, links/rechts wie Amiga.
; Fenster: MODs aus *:MUSIK, Return spielt, Leertaste haelt an.
; Doppelklick auf eine .MOD-Datei spielt sie ebenso.
; ================================================================
MUKIND = 57
MU_W   = 300
MU_H   = 168
MU_MAX = 96                     ; Eintraege der Dateiliste
MU_NS  = 31

; ---------- Klang-GLU ----------
; DOC-Register X (8 Bit) = A. 2.1.88: gegen Interrupts gesperrt (das Sound
; Tool Set und der Takt greifen sonst zwischen Registernummer und Wert zu)
mu_wr:  php
        sei
        pha                     ; 16 Bit: Wert
        sep #$20
@b:     lda $E0C03C             ; Bit 7 = GLU beschaeftigt (nur 8 Bit lesen)
        bmi @b
        LDAL MUGV               ; 2.2.9: Lautstaerke nicht aus dem Register zuruecklesen
        sta $E0C03C
        txa
        sta $E0C03E
        rep #$20
        pla
        sep #$20
        sta $E0C03D
        rep #$20
        plp
        rts
; DOC-Register X lesen -> A
mu_rd:  php
        sei
        sep #$20
@b:     lda $E0C03C
        bmi @b
        LDAL MUGV               ; 2.2.9: Lautstaerke nicht aus dem Register zuruecklesen
        sta $E0C03C
        txa
        sta $E0C03E
        lda $E0C03D             ; erster Lesezugriff liefert Altes
        lda $E0C03D
        rep #$20
        and #$00FF
        plp
        rts
; Klang-RAM ab Adresse A beschreiben vorbereiten (Adresse merken)
mu_ram: STAL MURA
        rts
; ein Byte A ins Klang-RAM: Adresse jedes Mal neu setzen (gesperrt), damit
; ein Interrupt dazwischen die Adresse nicht verstellt
mu_put: php
        sei
        pha
        sep #$20
@b:     lda $E0C03C
        bmi @b
        LDAL MUGV               ; 2.2.9: Lautstaerke nicht aus dem Register zuruecklesen
        ora #$40                ; Klang-RAM, kein Auto-Inkrement
        sta $E0C03C
        LDAL MURA
        sta $E0C03E
        LDAL MURA+1
        sta $E0C03F
        rep #$20
        pla
        sep #$20
        sta $E0C03D
        rep #$20
        LDAL MURA
        inc a
        STAL MURA
        plp
        rts

; 2.1.88: Einstiege sperren den Interrupt-Takt (MULOCK), danach Takte nachholen
xf_mu_open:
        pha
        INCL MULOCK
        pla
        phk                     ; wie JSL in dieselbe Bank
        pea .loword(*+5)         ; RTL kehrt nach jmp xm_.. zurueck
        jmp xm_open
        jmp mu_unl
xf_mu_av:                       ; 2.4.8: Lautstaerke sofort setzen (Regler wird gezogen)
        jsr mu_av
        rtl
xf_mu_selpath:                  ; 2.4.5: MUPATH = Pfad des gewaehlten Stuecks
        jsr mu_mkpath
        rtl
xf_mu_try:
        pha
        INCL MULOCK
        pla
        phk                     ; wie JSL in dieselbe Bank
        pea .loword(*+5)         ; RTL kehrt nach jmp xm_.. zurueck
        jmp xm_try
        jmp mu_unl
xf_mu_draw:
        pha
        INCL MULOCK
        pla
        phk                     ; wie JSL in dieselbe Bank
        pea .loword(*+5)         ; RTL kehrt nach jmp xm_.. zurueck
        jmp xm_draw
        jmp mu_unl
xf_mu_click:
        pha
        INCL MULOCK
        pla
        phk                     ; wie JSL in dieselbe Bank
        pea .loword(*+5)         ; RTL kehrt nach jmp xm_.. zurueck
        jmp xm_click
        jmp mu_unl
xf_mu_key:
        pha
        INCL MULOCK
        pla
        phk                     ; wie JSL in dieselbe Bank
        pea .loword(*+5)         ; RTL kehrt nach jmp xm_.. zurueck
        jmp xm_key
        jmp mu_unl

; ---------- oeffnen ----------
; 2.1.86: fuer das Notensymbol in der Taskleiste
; Explorer-Menue: Text fuer "Zwei Fenster" an SX,SY (Farbe gesetzt)
xf_two_txt:
        jsr u9_clr
        lda ACT                 ; 2.1.90: Aktion 32 = Vergleichen
        cmp #32
        bne @t
        lda #mu_tcmp
        ldx #mu_tcmp_en
        bra @s
@t:     lda #mu_ttwo
        ldx #mu_ttwo_en
@s:     jsr u9_sl
        jsr u9_draw
        rtl
xf_mu_ison:
        LDAL MUON
        rtl
; 2.4.12: Schon beim Oeffnen pruefen, ob die Unterbrechung des Klangchips ankommt (MUDTOK).
; Bisher geschah das erst beim Laden des ersten Stuecks - kam sie dort nicht rechtzeitig,
; wurde es verkleinert statt gestreamt gespielt. xf_mu_prend (aus xf_ui_tick) schaltet
; den Zeitgeber wieder ab, sobald die Antwort da ist.
MUPRB:  .word 0
mu_probe:
        LDAL MUDTOK
        ORAL MUON
        ORAL MUPRB
        bne @r
        jsr mu_s0sv
        lda #125
        STAL MUTMP
        jsr mu_dton
        lda #1
        STAL MUPRB
@r:     rts
xf_mu_prend:
        LDAL MUPRB
        beq @r
        LDAL MUON
        bne @c
        LDAL MUDTOK
        beq @r
        jsr mu_dtoff
        jsr mu_s0rs
@c:     lda #0
        STAL MUPRB
@r:     rtl
xm_open:
        jsr mu_probe
        LDAL MUDIR              ; erstes Oeffnen: *:MUSIK
        bne @s
        ldx #0
@d:     LDALX mu_dir
        STALX MUDIR
        inx
        inx
        cpx #10
        bcc @d
        lda #8
        STAL MUVOL
        jsr mu_pld              ; 2.1.94: Ansicht und Lautstaerke von zuletzt
        jsr mu_expand           ; 2.1.87: "*" -> echter Datentraegername
@s:     jsr mu_scan
        lda #MUKIND
        ldx #MU_W
        ldy #MU_H
        jsr y9_open
        rtl

; Doppelklick (docs.s): Name endet auf .MOD? Dann spielen. C=1 behandelt
xm_try:
        ldx srcpath
        cpx #5
        bcc @n5
        lda srcpath+2-4,x
        STAL MUX4
        lda srcpath+2-2,x
        STAL MUX4+2
        jsr mu_ext4             ; .MOD / .S3M / .XM
        bcs @y
@no:
@n5:    jsr mu_mpre             ; 2.1.87: oder Name beginnt mit MOD.
        bcs @y
        clc
        rtl
@y:     ldx #0                  ; Pfad uebernehmen, Ordner = bis zum letzten ':'
@c:     lda srcpath,x
        STALX MUPATH
        STALX MUDIR
        inx
        inx
        cpx #130
        bcc @c
        jsr mu_up               ; Dateiname weg
        LDAL MUVOL
        bne @v
        lda #8
        STAL MUVOL
        jsr mu_pld              ; 2.1.94
@v:     jsr mu_scan
        lda #$FFFF
        STAL MUCUR
        jsr mu_play
        lda #MUKIND
        ldx #MU_W
        ldy #MU_H
        jsr y9_open
        sec
        rtl

; C=1, wenn der Dateiname in srcpath mit MOD. beginnt
; 2.1.96: letzte vier Zeichen in MUX4: .MOD, .S3M oder .XM? C=1 ja
mu_ext4:
        LDAL MUX4+2
        and #$DFDF
        cmp #$444F              ; "OD"
        bne @s
        LDAL MUX4
        and #$DFFF
        cmp #$4D2E              ; ".M"
        beq @j
@s:     LDAL MUX4+2
        and #$DFFF
        cmp #$4D33              ; "3M"
        bne @x
        LDAL MUX4
        and #$DFFF
        cmp #$532E              ; ".S"
        beq @j
@x:     LDAL MUX4+2
        and #$DFDF
        cmp #$4D58              ; "XM"
        bne @n
        LDAL MUX4
        and #$FF00
        cmp #$2E00              ; "."
        beq @j
@n:     clc
        rts
@j:     sec
        rts

mu_mpre:
        ldx srcpath
@l:     dex
        bmi @t
        lda srcpath+2,x
        and #$00FF
        cmp #':'
        bne @l
@t:     inx                     ; X = Namensanfang
        txa
        clc
        adc #4
        cmp srcpath
        bcs @n
        lda srcpath+2,x
        and #$DFDF
        cmp #$4F4D
        bne @n
        lda srcpath+4,x
        and #$FFDF
        cmp #$2E44
        bne @n
        sec
        rts
@n:     clc
        rts
mu_dir: .word 7
        .byte "*:MUSIK"
mu_dotdot: .byte 2,".."

; eine Stufe hoeher und neu einlesen (an der Wurzel: nichts)
mu_goup:
        LDAL MUDIR
        and #$00FF
        beq @r
        jsr mu_up
        jmp mu_scan
@r:     rts
; MUDIR mit ExpandPath vollstaendig machen ("*:MUSIK" -> ":SYSTEM.DISK:MUSIK")
mu_expand:
        lda #2
        STAL MUXP
        lda #MUDIR
        STAL MUXP+2
        jsr x9_bank
        STAL MUXP+4
        STAL MUXP+8
        lda #MUXB
        STAL MUXP+6
        lda #134
        STAL MUXB
        lda #$200E
        ldx #MUXP
        jsr y9_gsos
        bcs @r
        LDAL MUXB+2             ; Laenge pruefen
        beq @r
        cmp #128
        bcs @r
        ldx #0
@c:     LDALX MUXB+2
        STALX MUDIR
        inx
        inx
        cpx #130
        bcc @c
@r:     rts

; MUDIR um eine Stufe kuerzen (bis vor das letzte ':'; keins -> Wurzel)
mu_up:  LDAL MUDIR               ; "*" allein: Datentraegerliste
        and #$00FF
        cmp #1
        bne @n1
        lda #0
        STAL MUDIR
        rts
@n1:    tax
@l:     dex
        bmi @root
        phx
        LDALX MUDIR+2
        plx
        and #$00FF
        cmp #':'
        bne @l
        txa
        bne @s
@root:  lda #0                  ; ":NAME" -> Datentraegerliste
@s:     STAL MUDIR
        rts

; Eintrag anlegen: Name A (Laengenbyte + Zeichen in dieser Bank) oder
; aus MUEN (A = 0), Art X. C=1 wenn voll
mu_add: STAL MUT
        txa
        STAL MUT3
        LDAL MUN
        cmp #MU_MAX
        bcc @ok
        sec
        rts
@ok:    asl                     ; Art
        tax
        LDAL MUT3
        STALX MUTY
        LDAL MUN
        asl
        asl
        asl
        asl
        asl
        tax
        LDAL MUT
        bne @own
        LDAL MUEN+2             ; GS/OS-Name aus GetDirEntry/Volume
        cmp #32
        bcc *+5
        lda #31
        STAL MUT2
        ldy #0
        sep #$20
        STALX MUNM
        rep #$20
@c:     tya
        CMPL MUT2
        bcs @e
        phx
        tyx
        LDALX MUEN+4
        plx
        inx
        sep #$20
        STALX MUNM
        rep #$20
        iny
        bra @c
@own:   lda #2                  ; ".."
        sep #$20
        STALX MUNM
        lda #'.'
        STALX MUNM+1
        STALX MUNM+2
        rep #$20
@e:     INCL MUN
        clc
        rts

; Inhalt von MUDIR (oder Datentraeger) in die Liste
mu_scan:
        JSLF xf_mu_shr          ; 2.1.95: neuer Ordner -> neu mischen
        lda #0
        STAL MUN
        STAL MUSEL
        STAL MUTOP
        LDAL MUDIR
        and #$00FF
        bne @dir
        jmp mu_vols
@dir:   lda #mu_dotdot          ; ".." zuerst
        ldx #4
        jsr mu_add
        lda #2                  ; Open
        STAL MUOP
        lda #MUDIR
        STAL MUOP+4
        jsr x9_bank
        STAL MUOP+6
        lda #$2010
        ldx #MUOP
        jsr y9_gsos
        bcc *+3
        rts
        LDAL MUOP+2
        STAL MUGE+2
@e:     lda #7                  ; GetDirEntry mit Dateityp
        STAL MUGE
        lda #0
        STAL MUGE+4
        lda #1
        STAL MUGE+6
        STAL MUGE+8
        lda #MUEN
        STAL MUGE+10
        jsr x9_bank
        STAL MUGE+12
        lda #36
        STAL MUEN
        lda #$201C
        ldx #MUGE
        jsr y9_gsos
        bcs @x
        LDAL MUEN+2
        beq @e
        LDAL MUGE+16            ; Ordner?
        cmp #$0F
        bne @f
        lda #0
        ldx #1
        jsr mu_add
        bcs @x
        bra @e
@f:     LDAL MUEN+2             ; Datei: endet auf .MOD oder beginnt mit MOD.
        cmp #5
        bcc @e
        tax
        LDALX MUEN+4-4
        STAL MUX4
        LDALX MUEN+4-2
        STAL MUX4+2
        jsr mu_ext4
        bcs @md
@pf:    LDAL MUEN+4             ; Amiga-Art: MOD.NAME
        and #$DFDF
        cmp #$4F4D              ; "MO"
        beq *+5
        jmp @e
        LDAL MUEN+6
        and #$FFDF
        cmp #$2E44              ; "D."
        beq *+5
        jmp @e
@md:    lda #0
        ldx #2
        jsr mu_add
        bcs @x
        jmp @e
@x:     lda #1                  ; Close
        STAL MUGE
        lda #$2014
        ldx #MUGE
        jsr y9_gsos
        JSLF xf_mu_sort         ; 2.4.12: Liste nach dem Alphabet (ui13.inc)
        rts

; alle Datentraeger (DInfo 1..32, Volume)
mu_vols:
        lda #1
        STAL MUI
@l:     LDAL MUI
        cmp #33
        bcc *+3
        rts
        STAL MUDI+2
        lda #2                  ; DInfo: Geraetename
        STAL MUDI
        lda #MUDN
        STAL MUDI+4
        jsr x9_bank
        STAL MUDI+6
        lda #34
        STAL MUDN
        lda #$202C
        ldx #MUDI
        jsr y9_gsos
        bcc *+3
        rts
        lda #2                  ; Volume
        STAL MUVP
        lda #MUDN+2
        STAL MUVP+2
        jsr x9_bank
        STAL MUVP+4
        STAL MUVP+8
        lda #MUEN
        STAL MUVP+6
        lda #36
        STAL MUEN
        lda #$2008
        ldx #MUVP
        jsr y9_gsos
        bcs @n                  ; kein Datentraeger
        LDAL MUEN+2
        beq @n
        lda #0
        ldx #3
        jsr mu_add
        bcc @n
        rts
@n:     INCL MUI
        jmp @l

; Eintrag MUSEL ausfuehren: Datentraeger/Ordner/.. oeffnen, MOD spielen
mu_enter:
        LDAL MUN
        bne *+3
        rts
        LDAL MUSEL
        asl
        tax
        LDALX MUTY
        cmp #2
        beq @mod
        cmp #4
        bne @in
        jsr mu_up               ; ..
        jmp mu_scan
@in:    cmp #3                  ; Datentraeger: Name ":VOL" ersetzt
        bne @fo
        lda #0
        STAL MUDIR
        bra @cat
@fo:    jsr mu_colon            ; Ordner: ":NAME" anhaengen
@cat:   jsr mu_catsel
        jmp mu_scan
@mod:   LDAL MUSEL
        STAL MUCUR
        jsr mu_mkpath
        jmp mu_play

; ':' an MUDIR haengen
mu_colon:
        LDAL MUDIR
        and #$00FF
        cmp #126
        bcs @r
        tax
        lda #':'
        sep #$20
        STALX MUDIR+2
        rep #$20
        INCL MUDIR
@r:     rts
; Name des Eintrags MUSEL an MUDIR haengen (ohne fuehrendes ':' doppelt)
mu_catsel:
        LDAL MUSEL
        asl
        asl
        asl
        asl
        asl
        STAL MUI2
        tax
        LDALX MUNM
        and #$00FF
        STAL MUT
        ldy #0
@c:     tya
        CMPL MUT
        bcs @r
        LDAL MUI2
        inc a
        STAL MUI2
        tax
        LDALX MUNM
        and #$00FF
        STAL MUT2
        LDAL MUDIR
        and #$00FF
        cmp #127
        bcs @r
        tax
        LDAL MUT2
        sep #$20
        STALX MUDIR+2
        rep #$20
        INCL MUDIR
        iny
        bra @c
@r:     rts
; MUPATH = MUDIR + ":" + Name des Eintrags MUSEL
mu_mkpath:
        LDAL MUDIR
        STAL MUJ                ; Ordner merken
        jsr mu_colon
        jsr mu_catsel
        ldx #0
@c:     LDALX MUDIR
        STALX MUPATH
        inx
        inx
        cpx #130
        bcc @c
        LDAL MUJ
        STAL MUDIR
        rts

; naechstes Stueck (Modus Alle/Zufall) aus der angezeigten Liste
mu_next:
        JSLF xf_ui_plnext       ; 2.4.5: Wiedergabeliste ueber mehrere Ordner (ui12.inc)
        bcc @std
        jsr mu_play
        JSLF xf_ui_balmu
        rts
@std:   LDAL MUN
        beq @r
        LDAL MUMODE
        cmp #2
        beq @rnd
        LDAL MUCUR              ; der Reihe nach, ab MUCUR+1, ringsum
        STAL MUI
        LDAL MUN
        STAL MUI2
@l:     LDAL MUI
        inc a
        CMPL MUN
        bcc *+5
        lda #0
        STAL MUI
        asl
        tax
        LDALX MUTY
        cmp #2
        beq @go
        LDAL MUI2
        dec a
        STAL MUI2
        bne @l
@r:     rts
@rnd:   JSLF xf_mu_shuf         ; 2.1.95: gemischt, jedes Stueck einmal
        cmp #$FFFF
        beq @r
        STAL MUI
@go:    LDAL MUI
        STAL MUSEL
        STAL MUCUR
        jsr mu_vis
        jsr mu_mkpath
        jsr mu_play
        JSLF xf_ui_balmu        ; 2.4.4: Sprechblase mit dem Namen (ui12.inc)
        rts

; MUSEL sichtbar machen (MUTOP anpassen)
mu_vis: LDAL MUSEL
        CMPL MUTOP
        bcs @a
        STAL MUTOP
        rts
@a:     sec
        SBCL MUTOP
        cmp #MU_ROWS
        bcc @r
        LDAL MUSEL
        sec
        sbc #MU_ROWS-1
        STAL MUTOP
@r:     rts

; ---------- laden und spielen (MUPATH) ----------
mu_play:
        jsr mu_stop
        JSLF xf_ui_mstart       ; 2.4.4: Spielzeit beginnt (ui12.inc)
        lda #0
        STAL MUERR
        lda #2                  ; Open
        STAL MUOP
        lda #MUPATH
        STAL MUOP+4
        jsr x9_bank
        STAL MUOP+6
        lda #$2010
        ldx #MUOP
        jsr y9_gsos
        bcc *+5
        jmp @e1
        LDAL MUOP+2
        STAL MURD+2
        lda #2                  ; GetEOF
        STAL MURD
        lda #$2019
        ldx #MURD
        jsr y9_gsos
        LDAL MURD+4
        STAL MUSZ
        LDAL MURD+6
        STAL MUSZ+2
        cmp #$14                ; hoechstens 1,25 MB (2.1.87)
        bcc *+5
        jmp @e2
        pha                     ; Griff
        pha
        LDAL MUSZ+2
        pha
        LDAL MUSZ
        pha
        lda USERID
        pha
        pea $C000
        pea $0000
        pea $0000
        TOOL $0902
        pla
        STAL MUH
        pla
        STAL MUH+2
        bcc *+5
        jmp @e2
        jsr mu_ptr              ; ganz lesen
        lda #4
        STAL MURD
        LDAL MUOP+2
        STAL MURD+2
        lda PSRC
        STAL MURD+4
        lda PSRC+2
        STAL MURD+6
        LDAL MUSZ
        STAL MURD+8
        LDAL MUSZ+2
        STAL MURD+10
        lda #$2012
        ldx #MURD
        jsr y9_gsos
        php
        lda #1
        STAL MURD
        lda #$2014
        ldx #MURD
        jsr y9_gsos
        plp
        bcc *+5
        jmp @e3
        lda #0                  ; 2.1.97: keine Lautstaerkeebene (nur S3M/XM)
        STAL MUVLP
        STAL MUVLP+2
        JSLF xf_cv_conv         ; 2.1.96: S3M/XM -> MOD im Speicher
        bcc *+5
        jmp @e3
        jsr mu_parse
        bcc @pok
        jsr mu_ptr              ; 2.1.87: "xxCH" (mehr als 8 Kanaele)?
        ldy #1082
        lda [PSRC],y
        cmp #$4843              ; "CH"
        beq *+5
        jmp @e3
        jsr mu_free
        lda #3
        bra @es
@pok:   jsr mu_upload           ; (verkleinert selbst, was nicht passt)
        jsr mu_start
        pha
        pha
        TOOL $2503              ; GetTick
        pla
        STAL MULT
        pla
        lda #1
        STAL MUON
        jsr mu_hbon             ; 2.1.88: Takt aus dem Interrupt
        jsr mu_dton             ; 2.3.0: genauer aus dem Klangchip
        rts
@e3:    jsr mu_free
@e2:    lda #2
        bra @es
@e1:    lda #1
@es:    STAL MUERR
        rts

; PSRC = Anfang der Datei
mu_ptr: phx                     ; X und Y bleiben erhalten
        phy
        LDAL MUH
        sta PSRC
        LDAL MUH+2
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
; PDST = Datei + 32-Bit-Lage (MUQ). Lesen dann mit [PDST]
mu_at:  jsr mu_ptr
        lda PSRC
        clc
        ADCL MUQ
        sta PDST
        lda PSRC+2
        ADCL MUQ+2
        sta PDST+2
        rts
; Byte an Lage A (unter 64 KB) -> A
mu_b:   tay
        jsr mu_ptr
        lda [PSRC],y
        and #$00FF
        rts
; Wort (gross-endian) an Lage A -> A
mu_w:   tay
        jsr mu_ptr
        lda [PSRC],y
        xba
        rts

        .include "mue.inc"             ; 2.1.86: Abspielkern



; ---------- 2.1.92: Spektrum (MUOSC = 2) ----------
; 16 Baender ueber drei Oktaven (Periode 907..113), aus Tonhoehe (MCHPER)
; und Pegel (MCHD) der Kanaele; Nachbarbaender halb, Abklingen je Bild.
mu_sbt: .word 796, 699, 614, 539, 474, 416, 365, 321
        .word 282, 247, 217, 191, 167, 147, 129
mu_spec:
        ldx #30                 ; abklingen
@d:     LDALX MUSB
        sec
        sbc #5
        bpl *+5
        lda #0
        STALX MUSB
        dex
        dex
        bpl @d
        LDAL MUON
        bne *+5
        jmp @dr
        lda #0
        STAL MUSC2
@c:     LDAL MUSC2
        CMPL MUNCH
        bcc *+5
        jmp @dr
        asl
        tax
        LDALX MCHD
        cmp #65
        bcc *+5
        lda #64
        STAL MUSV
        bne *+5
        jmp @cn
        LDALX MCHPER
        STAL MUSPP
        ldx #0                  ; erstes Band, dessen Schwelle <= Periode
@b:     LDALX mu_sbt
        CMPL MUSPP
        beq @bf
        bcc @bf
        inx
        inx
        cpx #30
        bcc @b
@bf:    LDAL MUSV
        CMPLX MUSB
        bcc @n1
        STALX MUSB
@n1:    LDAL MUSV
        lsr
        STAL MUSV
        cpx #0
        beq @n2
        dex
        dex
        LDAL MUSV
        CMPLX MUSB
        bcc @n2b
        STALX MUSB
@n2b:   inx
        inx
@n2:    cpx #30
        bcs @cn
        inx
        inx
        LDAL MUSV
        CMPLX MUSB
        bcc @cn
        STALX MUSB
@cn:    INCL MUSC2
        jmp @c
@dr:    LDAL MULV               ; 2.4.2: laufend nicht die ganze Flaeche loeschen (Flackern),
        bne @d0                 ; nur je Band das Stueck ueber der Saeule
        lda #MU_RX              ; Flaeche schwarz
        sta RX
        LDAL MUSY               ; 2.1.92: ganz oder untere Haelfte
        sta RY
        lda #98
        sta RW
        LDAL MUVH
        sta RH
        lda #BLACK
        jsr y9_fill
@d0:    lda #0
        STAL MUSC2
@db:    LDAL MUSC2
        cmp #16
        bcc *+3
        rts
        asl
        tax
        LDALX MUSB
        STAL MUSV
        jsr mu_vsc              ; ueber der Saeule schwarz
        STAL MUST
        lda #WY+95
        sec
        SBCL MUST
        sec
        SBCL MUSY
        beq @nb
        bmi @nb
        sta RH
        LDAL MUSY
        sta RY
        jsr mu_sbx
        lda #BLACK
        jsr y9_fill
@nb:    LDAL MUSV
        bne *+5
        jmp @dn
        lda #0
        STAL MUSK2
@sg:    LDAL MUSK2              ; Abschnitte gruen/gelb/rot wie die Saeulen
        cmp #MU_NSEG
        bcc *+5
        jmp @dn
        asl
        tax
        LDALX mu_segl
        CMPL MUSV
        bcc @h1
        LDAL MUSV
@h1:    STAL MUSPP
        LDALX mu_seglo
        jsr mu_vsc
        STAL MUST
        LDAL MUSPP
        jsr mu_vsc
        STAL MUSPP
        CMPL MUST
        beq @nx
        bcc @nx
        sec
        SBCL MUST
        sta RH
        lda #WY+95
        sec
        SBCL MUSPP
        sta RY
        jsr mu_sbx
        LDAL MUSK2
        asl
        tax
        LDALX mu_segc
        jsr mu_fill2
@nx:    LDAL MUSK2
        inc a
        STAL MUSK2
        jmp @sg
@dn:    LDAL MUSC2
        inc a
        STAL MUSC2
        jmp @db
; X = MU_RX + 1 + Band * 6, Breite 5
mu_sbx: LDAL MUSC2
        asl
        STAL MUST
        asl
        clc
        ADCL MUST
        clc
        adc #MU_RX+1
        sta RX
        lda #5
        sta RW
        rts
; A >> MUVS (halbe Hoehe, wenn Pegel und Spektrum zusammen)
mu_vsc: pha
        LDAL MUVS
        beq @r
        pla
        lsr
        rts
@r:     pla
        rts
MUSPB:  .res 2                  ; 2.1.92: 1 = Spektrum unter den Pegeln
MUVS:   .res 2
MUVH:   .res 2
MUVB:   .res 2
MUSY:   .res 2
MUSB:   .res 32
MUSC2:  .res 2
MUSV:   .res 2
MUSPP:  .res 2
MUSK2:  .res 2
MUST:   .res 2

; ---------- 2.1.89: Oszilloskop je Kanal ----------
; Der Klangchip liefert in Register $60+n den gerade gelesenen Abtastwert des
; Oszillators n. 64 Lesungen nacheinander = Wellenform, senkrecht gezeichnet
; (Zeit nach unten), Ausschlag waagrecht um die Mitte der Saeule.
mu_scope:
        LDAL MUCH               ; Saeule: X = MU_RX + Kanal * Abstand
        jsr mu_bsx
        CALL gmul
        clc
        adc #MU_RX
        STAL MUSX
        LDAL MUBW
        lsr
        clc
        ADCL MUSX
        STAL MUSX               ; Mitte
        STAL MUSP               ; voriger Punkt
        LDAL MUBW
        sec
        sbc #4
        lsr
        STAL MUSH               ; halbe Breite
        jsr mu_osc              ; Anschlag angehalten? Dann der Schleifen-Partner
        ora #$A0
        tax
        jsr mu_rd
        and #$0001
        beq @a
        jsr mu_oscb
        bra @o
@a:     jsr mu_osc
@o:     ora #$60
        STAL MUSR
        lda #10                 ; gruen
        CALL setcolor
        lda #0
        STAL MUSK
@l:     LDAL MUSK
        cmp #64
        bcc *+5
        jmp @r
        LDAL MUSR
        tax
        jsr mu_rd               ; 0..255, 128 = Ruhe
        sec
        sbc #128
        php                     ; Vorzeichen
        bpl @p
        eor #$FFFF
        inc a
@p:     pha                     ; |v| * halbe Breite / 128
        LDAL MUSH
        tax
        pla
        jsr mu_gmul
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        plp
        bpl @pp
        eor #$FFFF
        inc a
@pp:    clc
        ADCL MUSX
        STAL MUSN               ; neuer Punkt
        CMPL MUSP               ; Strich vom vorigen zum neuen Punkt
        bcc @lt
        LDAL MUSP
        sta RX
        LDAL MUSN
        sec
        SBCL MUSP
        bra @w
@lt:    sta RX
        LDAL MUSP
        sec
        SBCL MUSN
@w:     inc a
        sta RW
        lda #1
        sta RH
        LDAL MUSK
        clc
        adc #WY+30
        sta RY
        CALL fillrect
        LDAL MUSN
        STAL MUSP
        INCL MUSK
        jmp @l
@r:     rts

; ---------- Musteransicht (P): Zeilen um die aktuelle, 4 Kanaele ----------
; je Kanal "C-2" + Effektziffer; 5. Zeile = gerade gespielt
mu_pview:
        LDAL MUPOS              ; gerade gespielte Zeile: MUROW - 1 im Muster
        STAL MUPC               ; an MUPOS (bei MUROW = 0: Zeile 63 davor)
        LDAL MUROW
        bne @b
        LDAL MUPOS
        beq @b0
        dec a
        STAL MUPC
@b0:    lda #64
@b:     sec
        sbc #5
        STAL MURB
        lda #0
        STAL MUI
@r:     LDAL MUI
        cmp #MU_ROWS
        bcc *+3
        rts
        clc
        ADCL MURB
        STAL MUPR
        bmi @nx0
        cmp #64
        bcc @in
@nx0:   jmp @nx
@in:
        LDAL MUI                ; Lage
        ldx #10
        CALL gmul
        clc
        adc #MU_LY+2
        sta RY
        inc a
        sta SY
        LDAL MUI
        cmp #4
        bne @t
        lda #MU_LX+2            ; aktuelle Zeile hinterlegt
        sta RX
        lda #MU_LW-4
        sta RW
        lda #10
        sta RH
        lda #NAVY
        jsr y9_fill
@t:     LDAL MUPC               ; Lage der Zeile in der Datei
        clc
        ADCL MUOO
        jsr mu_b
        jsr mu_patofs
        LDAL MUPR
        tax
        LDAL MUPB
        CALL gmul
        clc
        ADCL MUQ
        STAL MUQ
        lda #0
        ADCL MUQ+2
        STAL MUQ+2
        jsr mu_at
        lda #MU_LX+3
        sta SX
        jsr u9_clr
        lda #0
        STAL MUJ
@c:     LDAL MUJ                ; Kanaele (hoechstens 4)
        cmp #4
        bcc *+5
        jmp @d
        CMPL MUNCH
        bcc *+5
        jmp @d
        asl
        asl
        tay
        lda [PDST],y
        STAL MUB0
        iny
        iny
        lda [PDST],y
        STAL MUB2
        LDAL MUB0               ; Note
        and #$000F
        xba
        STAL MUT
        LDAL MUB0
        xba
        and #$00FF
        ORAL MUT
        jsr mu_pnote
        LDAL MUB2               ; Effekt (nur die Ziffer)
        and #$000F
        STAL MUT
        LDAL MUB2
        xba
        and #$00FF
        ORAL MUT
        beq @e0
        LDAL MUB2
        jsr mu_hex1
        bra @sp
@e0:    lda #'.'
        jsr u9_ch
@sp:    lda #' '
        jsr u9_ch
        INCL MUJ
        jmp @c
@d:     LDAL MUI
        cmp #4
        bne @bk
        lda #WHITE
        bra @cs
@bk:    lda #BLACK
@cs:    CALL setcolor
        jsr u9_draw
@nx:    INCL MUI
        jmp @r
; Hex-Ziffer (unteres Halbbyte von A)
mu_hex1:
        and #$000F
        cmp #10
        bcc *+5
        adc #'A'-'0'-11
        adc #'0'
        jmp u9_ch
; Periode A -> "C-2" (naechste Note, Oktave 1-3) oder "..."
mu_pnote:
        bne @n
        lda #'.'
        jsr u9_ch
        lda #'.'
        jsr u9_ch
        lda #'.'
        jmp u9_ch
@n:     STAL MUT
        ldx #0                  ; erste Periode <= MUT (Tabelle fallend)
@l:     LDALX mu_ptab
        beq @e
        CMPL MUT
        bcc @f
        beq @f
        inx
        inx
        bra @l
@e:     dex
        dex
@f:     txa
        lsr
        ldx #12
        CALL gdiv               ; GMC Oktave-1, GMR Ton
        lda GMR
        asl
        tax
        LDALX mu_pnm
        pha
        jsr u9_ch
        pla
        xba
        jsr u9_ch
        lda GMC
        clc
        adc #'1'
        jmp u9_ch
mu_ptab: .word 856, 808, 762, 720, 678, 640, 604, 570, 538, 508, 480, 453
         .word 428, 404, 381, 360, 339, 320, 302, 285, 269, 254, 240, 226
         .word 214, 202, 190, 180, 170, 160, 151, 143, 135, 127, 120, 113, 0
mu_pnm: .byte "C-C#D-D#E-F-F#G-G#A-A#H-"

; ---------- Fenster (2.1.85: Dateiliste, Kanalanzeige, Knoepfe) ----------
MU_LX  = WX+6                   ; Liste
MU_LY  = WY+28
MU_LW  = 150
MU_ROWS = 10
MU_RX  = WX+184                 ; Kanalanzeige
MU_BY  = WY+MU_H-20             ; Knopfzeile

; Rahmen RX..RH vertieft, Farbe A innen
mu_box: pha
        lda #DKGRAY
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        inc RX
        inc RY
        dec RW
        dec RW
        dec RH
        dec RH
        pla
        jmp y9_fill
; Knopf RX/RY/RW/RH mit Text A/X (Deutsch/Englisch)
mu_btn: pha
        phx
        lda #GRAY
        jsr y9_fill
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        CALL bevel
        lda RX
        clc
        adc #4
        sta SX
        lda RY
        clc
        adc #3
        sta SY
        jsr u9_clr
        plx
        pla
        jsr u9_sl
        lda #BLACK
        CALL setcolor
        jmp u9_draw
; 2.1.94: Ansicht und Lautstaerke in GSOS95.NET (NPREF+2004: Bit 7 gueltig,
; Bit 0-1 Ansicht MUOSC, Bit 2 +Spektrum; NPREF+2005: Lautstaerke 1..8)
MUPREF = NPREF+2004
mu_pld: LDAL MUPREF
        bit #$0080
        beq @r
        pha
        and #$0003
        STAL MUOSC
        pla
        lsr
        lsr
        and #$0001
        STAL MUSPB
        LDAL MUPREF+1
        and #$00FF
        beq @r
        cmp #9
        bcs @r
        STAL MUVOL
@r:     rts
mu_psave:
        LDAL MUSPB
        asl
        asl
        ORAL MUOSC
        ora #$0080
        STAL MUPT
        LDAL MUVOL
        xba
        ORAL MUPT               ; Low: Ansicht, High: Lautstaerke
        CMPL MUPREF
        beq @r
        STAL MUPREF
        CALL save_prefs
@r:     rts
; 2.1.92: Knoepfe Ansicht (wie O) und +Spektrum (wie S) rechts unten
MU_VY  = WY+129
mu_vr0: lda #WX+184
        sta RX
        lda #50
        bra mu_vr
mu_vr1: lda #WX+238
        sta RX
        lda #58
mu_vr:  sta RW
        lda #MU_VY
        sta RY
        lda #14
        sta RH
        rts
mu_vbtns:
        jsr mu_vr0
        LDAL MUOSC
        asl
        tax
        LDALX mu_vwt
        pha
        LDALX mu_vwte
        tax
        pla
        jsr mu_btn
        jsr mu_vr1
        LDAL MUSPB              ; an: eingedrueckt
        beq @up
        LDAL MUOSC
        bne @up
        lda #GRAY
        jsr y9_fill
        lda #BLACK
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        lda RX
        clc
        adc #5
        sta SX
        lda RY
        clc
        adc #4
        sta SY
        jsr u9_clr
        lda #mu_tvsp
        ldx #mu_tvsp_en
        jsr u9_sl
        lda #BLACK
        CALL setcolor
        jmp u9_draw
@up:    lda #mu_tvsp
        ldx #mu_tvsp_en
        jmp mu_btn
mu_vwt: .addr mu_tvw0, mu_tvw1, mu_tvw2, mu_tvw3
mu_vwte: .addr mu_tvw0_en, mu_tvw1_en, mu_tvw2_en, mu_tvw3_en
; Klick auf die Ansicht-Knoepfe: C=1 getroffen
mu_vclk:
        jsr mu_vr0
        CALL inrect
        bcc @b
        LDAL MUOSC              ; naechste Ansicht
        inc a
        cmp #4
        bcc *+5
        lda #0
        STAL MUOSC
        sec
        rts
@b:     jsr mu_vr1
        CALL inrect
        bcc @r
        LDAL MUOSC              ; Spektrum zusaetzlich: dazu Balken-Ansicht
        beq @t
        lda #0
        STAL MUOSC
        lda #1
        STAL MUSPB
        sec
        rts
@t:     LDAL MUSPB
        eor #1
        STAL MUSPB
        sec
@r:     rts
; Knopf Nummer A: RX/RY/RW/RH setzen
mu_bpos: asl
        tax
        LDALX mu_bx
        sta RX
        LDALX mu_bw
        sta RW
        lda #MU_BY
        sta RY
        lda #14
        sta RH
        rts
mu_bx:  .word WX+6, WX+58, WX+104, WX+152, WX+204, WX+222
mu_bw:  .word 50, 44, 46, 50, 16, 16
MU_NB = 6

xm_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #MU_W-4
        sta RW
        lda #MU_H-16
        sta RH
        lda #GRAY
        jsr y9_fill
        lda #WX+6               ; Ordnerzeile
        sta SX
        lda #WY+17
        sta SY
        jsr u9_clr
        LDAL MUDIR
        and #$00FF
        bne @p
        lda #mu_tdev
        ldx #mu_tdev_en
        jsr u9_sl
        bra @pd
@p:     STAL MUT                ; hoechstens die letzten 26 Zeichen
        ldy #0
        cmp #27
        bcc @p1
        sec
        sbc #26
        tay
@p1:    tya
        CMPL MUT
        bcs @pd
        tyx
        LDALX MUDIR+2
        jsr u9_ch
        iny
        bra @p1
@pd:    lda #BLACK
        CALL setcolor
        jsr u9_draw
        lda #WX+188             ; 2.1.87: Knoepfe Hoch und Laufwerke
        sta RX
        lda #WY+14
        sta RY
        lda #40
        sta RW
        lda #12
        sta RH
        lda #mu_thoch
        ldx #mu_thoch_en
        jsr mu_btn
        lda #WX+230
        sta RX
        lda #WY+14
        sta RY
        lda #64
        sta RW
        lda #12
        sta RH
        lda #mu_tlw
        ldx #mu_tlw_en
        jsr mu_btn
        lda #MU_LX              ; Liste
        sta RX
        lda #MU_LY
        sta RY
        lda #MU_LW
        sta RW
        lda #MU_ROWS*10+4
        sta RH
        lda #WHITE
        jsr mu_box
        LDAL MUPV               ; 2.1.86: Musteransicht statt Liste
        beq @lst
        LDAL MUON
        beq @lst
        jsr mu_pview
        jmp @arr
@lst:   lda #0
        STAL MUI
@l:     LDAL MUI
        cmp #MU_ROWS
        bcc *+5
        jmp @sb
        clc
        ADCL MUTOP
        STAL MUI2
        CMPL MUN
        bcc *+5
        jmp @sb
        LDAL MUI
        ldx #10
        CALL gmul
        clc
        adc #MU_LY+2
        sta RY
        clc
        adc #1
        sta SY
        LDAL MUI2
        CMPL MUSEL
        bne @nsel
        lda #MU_LX+2
        sta RX
        lda #MU_LW-4
        sta RW
        lda #10
        sta RH
        lda #NAVY
        jsr y9_fill
@nsel:  lda #MU_LX+4
        sta SX
        jsr u9_clr
        LDAL MUI2               ; Art: Ordner "[..]", Datentraeger, MOD
        asl
        tax
        LDALX MUTY
        STAL MUT3
        cmp #2
        beq @nm
        lda #'['
        jsr u9_ch
@nm:    LDAL MUI2
        asl
        asl
        asl
        asl
        asl
        tax
        LDALX MUNM
        and #$00FF
        cmp #21
        bcc *+5
        lda #20
        STAL MUT
        ldy #0
@c:     tya
        CMPL MUT
        bcs @ce
        inx
        phx
        LDALX MUNM
        jsr u9_ch
        plx
        iny
        bra @c
@ce:    LDAL MUT3
        cmp #2
        beq @col
        lda #']'
        jsr u9_ch
@col:   LDAL MUI2
        CMPL MUSEL
        bne @blk
        lda #WHITE
        bra @cs
@blk:   LDAL MUI2               ; das spielende Stueck blau
        CMPL MUCUR
        bne @bk
        LDAL MUON
        beq @bk
        lda #4
        bra @cs
@bk:    lda #BLACK
@cs:    CALL setcolor
        jsr u9_draw
        INCL MUI
        jmp @l
@sb:    LDAL MUN                ; leer?
        bne @arr
        lda #MU_LX+4
        sta SX
        lda #MU_LY+3
        sta SY
        jsr u9_clr
        lda #mu_tnone
        ldx #mu_tnone_en
        jsr u9_sl
        lda #DKGRAY
        CALL setcolor
        jsr u9_draw
@arr:   jsr mu_sbp              ; 2.4.0: Rollbalken (look.inc)
        JSLF xf_sb_draw
        jsr mu_drawch
        jsr mu_vbtns            ; 2.1.92: Ansicht / +Spektrum
        lda #0                  ; Knoepfe
        STAL MUI
@b:     LDAL MUI
        cmp #MU_NB
        bcs @bd
        jsr mu_bpos
        LDAL MUI
        asl
        tax
        LDALX mu_bt
        pha
        LDALX mu_bte
        tax
        pla
        jsr mu_btn
        INCL MUI
        bra @b
@bd:    JSLF xf_ui_stbox        ; 2.4.12: Kaestchen Streamen
        rtl
mu_bt:  .addr mu_tb0, mu_tb1, mu_tb2, mu_tm0, mu_tvm, mu_tvp
mu_bte: .addr mu_tb0_en, mu_tb1_en, mu_tb2_en, mu_tm0_en, mu_tvm, mu_tvp

; Kanalanzeige, Lage und Zustand (auch einzeln neu gezeichnet)
mu_drawch:
        LDAL MUMODE             ; Modus-Knopf: Text je Modus
        asl
        tax
        LDALX mu_mtx
        STAL mu_bt+6
        LDALX mu_mtxe
        STAL mu_bte+6
        LDAL MULV               ; 2.1.91: Live: kein grosser Hintergrund
        bne @nf
        lda #MU_RX-4            ; Hintergrund
        sta RX
        lda #WY+26
        sta RY
        lda #MU_W-(MU_RX-WX)
        sta RW
        lda #MU_BY-WY-27
        sta RH
        lda #GRAY
        jsr y9_fill
@nf:    lda #0                  ; 2.1.92: S = Spektrum unter den Pegeln
        LDAL MUOSC
        bne @v0
        LDAL MUSPB
        beq @v0
        lda #1                  ; beides: Pegel oben (33), Spektrum unten
        STAL MUVS
        lda #33
        STAL MUVH
        lda #WY+60
        STAL MUVB
        lda #WY+63
        STAL MUSY
        bra @v1
@v0:    lda #0
        STAL MUVS
        lda #68
        STAL MUVH
        lda #WY+95
        STAL MUVB
        lda #WY+28
        STAL MUSY
@v1:    lda #4                  ; 2.1.86: 4, 6 oder 8 Kanaele
        STAL MUBN
        LDAL MUON
        beq @n4
        LDAL MUNCH
        STAL MUBN
@n4:    LDAL MUBN
        sec
        sbc #4
        and #$000E
        tax
        LDALX mu_bsp
        STAL MUBS
        LDALX mu_bwd
        STAL MUBW
        LDAL MUOSC              ; 2.1.92: Spektrum statt Saeulen
        cmp #2
        bcc @nsp
        bne @px
        jsr mu_spec
        jmp @inf
@px:    JSLF xf_px_spec         ; 2.4.1: Spektrum in Punkten (look.inc)
        jmp @inf
@nsp:   lda #0
        STAL MUCH
@bl:    LDAL MUCH
        CMPL MUBN
        bcc *+5
        jmp @inf
        LDAL MUCH               ; 2.1.91: Live und Pegel wie zuletzt: Saeule lassen
        asl
        tax
        LDALX MCHD
        cmp #65
        bcc *+5
        lda #64
        STAL MUT2
        LDAL MUON
        bne @on1
        lda #0
        STAL MUT2
@on1:   LDAL MULV
        beq @lv1
        LDAL MUOSC
        bne @lv1
        LDAL MUT2
        CMPLX MCHL
        bne @lv1
        jmp @skip
@lv1:   LDAL MUT2
        STALX MCHL
        LDAL MUCH
        jsr mu_bsx
        CALL gmul
        clc
        adc #MU_RX
        sta RX
        lda #WY+28
        sta RY
        LDAL MUBW
        sta RW
        LDAL MUVH               ; 2.1.92: 68 oder 33
        sta RH
        lda #BLACK
        jsr mu_box
        LDAL MUON
        bne *+5
        jmp @lab
        LDAL MUOSC              ; 2.1.89: Oszilloskop
        beq @vu
        jsr mu_scope
        jmp @lab
@vu:    LDAL MUCH
        asl
        tax
        LDALX MCHD              ; Pegel 0..64 -> Saeule von unten
        cmp #65
        bcc *+5
        lda #64
        STAL MUT
        bne *+5
        jmp @lab
        lda #0                  ; Abschnitte gruen/gelb/rot
        STAL MUK
@seg:   LDAL MUK
        cmp #MU_NSEG
        bcs @lab
        asl
        tax
        LDALX mu_segl           ; oben = min(Pegel, Grenze)
        CMPL MUT
        bcc @h1
        LDAL MUT
@h1:    STAL MUJ
        LDAL MUK
        asl
        tax
        LDALX mu_seglo
        jsr mu_vsc              ; 2.1.92: halbe Hoehe, wenn beides
        STAL MUT3
        LDAL MUJ
        jsr mu_vsc
        STAL MUJ
        CMPL MUT3
        beq @nx
        bcc @nx
        sec
        SBCL MUT3
        sta RH
        LDAL MUVB
        sec
        SBCL MUJ
        sta RY
        LDAL MUCH
        jsr mu_bsx
        CALL gmul
        clc
        adc #MU_RX+2
        sta RX
        LDAL MUBW
        sec
        sbc #4
        sta RW
        LDAL MUK
        asl
        tax
        LDALX mu_segc
        jsr mu_fill2
@nx:    INCL MUK
        jmp @seg
@lab:   LDAL MULV               ; Live: Nummer steht schon
        beq @lb
@skip:  INCL MUCH
        jmp @bl
@lb:    LDAL MUCH               ; Kanalnummer (mittig unter der Saeule)
        jsr mu_bsx
        CALL gmul
        clc
        adc #MU_RX-3
        sta SX
        LDAL MUBW
        lsr
        clc
        adc SX
        sta SX
        lda #WY+98
        sta SY
        jsr u9_clr
        LDAL MUCH               ; 1..9, dann A, B, C (2.2.8)
        clc
        adc #'1'
        cmp #'9'+1
        bcc *+5
        adc #'A'-'9'-2          ; (C=1)
        jsr u9_ch
        lda #BLACK
        CALL setcolor
        jsr u9_draw
        INCL MUCH
        jmp @bl
@inf:   LDAL MUVS               ; 2.1.92: beides -> Spektrum darunter
        beq @inf2
        LDAL MUON
        beq @inf2
        jsr mu_spec
@inf2:  LDAL MULV               ; Live: nur die Zeile der Lage leeren
        beq @if
        lda #MU_RX-2
        sta RX
        lda #WY+107
        sta RY
        lda #MU_W-(MU_RX-WX)-2
        sta RW
        lda #10
        sta RH
        lda #GRAY
        jsr y9_fill
@if:    JSLF xf_mu_prog         ; 2.4.2: Fortschrittslinie (look.inc)
        lda #MU_RX-2            ; Lage
        sta SX
        lda #WY+108
        sta SY
        jsr u9_clr
        lda #mu_tpos
        ldx #mu_tpos_en
        jsr u9_sl
        LDAL MUON
        beq @i1
        LDAL MUPOS
        inc a
        ldx #0
        jsr u9_num
        lda #'/'
        jsr u9_ch
        LDAL MULEN
        ldx #0
        jsr u9_num
        lda #' '
        jsr u9_ch
        LDAL MUROW
        ldx #2
        jsr u9_num
@i1:    lda #BLACK
        CALL setcolor
        jsr u9_draw
        LDAL MULV               ; Live: Lautstaerke und Zustand unveraendert
        beq *+3
        rts
        lda #MU_RX-2            ; Lautstaerke
        sta SX
        lda #WY+119
        sta SY
        jsr u9_clr
        lda #mu_tvol
        ldx #mu_tvol_en
        jsr u9_sl
        LDAL MUVOL
        ldx #0
        jsr u9_num
        lda #'/'
        jsr u9_ch
        lda #'8'
        jsr u9_ch
                                ; (2.4.12: " V5 S3" steht jetzt hinter dem Dateinamen - hier war kein Platz) ; gestreamt (must.inc)
@nst:   lda #BLACK
        CALL setcolor
        jsr u9_draw
        lda #WX+6               ; Zustand ueber den Knoepfen
        sta SX
        lda #MU_BY-11
        sta SY
        jsr u9_clr
        LDAL MUON
        beq @off
        lda #mu_tpl
        ldx #mu_tpl_en
        jsr u9_sl
        LDAL MUPATH             ; Dateiname (nach dem letzten ':')
        and #$00FF
        STAL MUT
        tax
@f:     dex
        bmi @f1
        phx
        LDALX MUPATH+2
        plx
        and #$00FF
        cmp #':'
        bne @f
@f1:    inx
        txy
@f2:    tya
        CMPL MUT
        bcs @st
        tyx
        LDALX MUPATH+2
        jsr u9_ch
        iny
        bra @f2
@off:   LDAL MUERR
        beq @rdy
        cmp #1
        bne @e2
        lda #mu_te1
        ldx #mu_te1_en
        bra @s1
@e2:    cmp #3
        bne @e2b
        lda #mu_te3
        ldx #mu_te3_en
        bra @s1
@e2b:   lda #mu_te2
        ldx #mu_te2_en
        bra @s1
@rdy:   lda #mu_trdy
        ldx #mu_trdy_en
@s1:    jsr u9_sl
        bra @sh
@st:    lda #' '
        jsr u9_ch
        JSLF xf_mu_stat         ; 2.4.12: " V5 S3" = 5 Samples verkleinert, 3 gestreamt
@sh:    lda #BLACK
        CALL setcolor
        jmp u9_draw
; 2.3.0: Verlauf dunkelgruen, gruen, gelb, orange, rot aus der Standardpalette; 2.3.1:
; dazwischen je eine gerasterte Stufe (linkes/rechtes Pixel jedes Bytes in den beiden
; Nachbarfarben). Farbe als Byte: oberes Halbbyte = linkes Pixel, unteres = rechtes.
MU_NSEG = 9
mu_seglo: .word 0, 8, 15, 22, 29, 36, 43, 50, 57
mu_segl: .word 8, 15, 22, 29, 36, 43, 50, 57, 64
mu_bsp: .word 26, 17, 13, 10, 8, 8, 8, 8   ; Abstand / Breite der Saeulen bei 4, 6, 8, 10, 12 Kanaelen
mu_bwd: .word 18, 12, 10, 8, 7, 7, 7, 7
mu_bsx: pha
        LDAL MUBS
        tax
        pla
        rts
mu_segc: .word $55, $5A, $AA, $A9, $99, $96, $66, $67, $77
; Flaeche RX.. fuellen, A = Farbbyte. Zwei gleiche Halbbytes = eine Farbe; sonst
; Schachbrett aus beiden (Zeile fuer Zeile, in ungeraden Zeilen vertauscht)
mu_fill2:
        STAL MUF2C
        and #$000F
        STAL MUF2H
        LDAL MUF2C
        lsr
        lsr
        lsr
        lsr
        CMPL MUF2H
        bne @di
        jmp y9_fill
@di:    lda RH
        STAL MUF2H
@r:     LDAL MUF2H
        beq @d
        dec a
        STAL MUF2H
        lda #1
        sta RH
        lda RY
        lsr
        LDAL MUF2C
        bcc @s
        asl                     ; ungerade Zeile: Halbbytes tauschen
        asl
        asl
        asl
        STAL MUF2C+2
        LDAL MUF2C
        lsr
        lsr
        lsr
        lsr
        ORAL MUF2C+2
@s:     pha
        CALL setcolor
        pla
        and #$00FF
        sta COLBYTE
        CALL fillrect
        inc RY
        bra @r
@d:     rts
MUF2C:  .res 4
MUF2H:  .res 2
mu_mtx:  .addr mu_tm0, mu_tm1, mu_tm2
mu_mtxe: .addr mu_tm0_en, mu_tm1_en, mu_tm2_en

; Anzeige waehrend des Spielens auffrischen (aus xf_mu_tick, ~8 mal/s)
mu_live:
        lda #MUKIND             ; 2.1.92: nur wenn der Player wirklich oben
        jsr mu_istop            ; liegt (sonst malt die Anzeige in fremde
        bcs *+5                 ; Fenster und den Hintergrund)
        jmp @r
        lda MENU                ; offenes Menue nicht uebermalen
        beq *+5
        jmp @r
        LDAL MUNOW              ; Takt seit dem letzten Mal
        sec
        SBCL MULR
        cmp #8
        bcs *+5
        jmp @r
        LDAL MUNOW
        STAL MULR
        jsr mu_direct           ; 2.1.91: direkt zeichnen statt redraw_rect
        lda #1
        STAL MULV
        jsr mu_drawch           ; geaenderte Saeulen, Lage
        lda #0
        STAL MULV
        LDAL MUPV               ; Musteransicht bei neuer Zeile
        beq @e
        LDAL MUROW
        CMPL MULRW
        beq @e
        STAL MULRW
        lda #MU_LX              ; Listenfeld leeren, dann die Zeilen
        sta RX
        lda #MU_LY
        sta RY
        lda #MU_LW
        sta RW
        lda #MU_ROWS*10+4
        sta RH
        lda #WHITE
        jsr mu_box
        jsr mu_pview
@e:     jmp mu_dend
@r:     rts

; 2.1.92: C=1, wenn das oberste Fenster von Art A und nicht minimiert ist
; (PB bleibt erhalten)
mu_istop:
        pha
        lda PB
        pha
        lda NWIN
        beq @no
        dec a
        CALL recaddr
        sta PB
        lda (PB)
        cmp 3,s
        bne @no
        ldy #R_X
        lda (PB),y
        bmi @y
        cmp #600
        bcs @no
@y:     pla
        sta PB
        pla
        sec
        rts
@no:    pla
        sta PB
        pla
        clc
        rts

; 2.1.91: Live-Anzeige direkt in das oberste (unverdeckte) Fenster zeichnen:
; Ursprung des Fensters laden, Clip = Fenster, Mauszeiger aus. Vorher lief
; jede Aktualisierung ueber redraw_rect (Schreibtisch + alle Fenster
; offscreen, ~180000 Befehle, 7,5-mal je Sekunde).
mu_direct:
        lda PB                  ; (top_rect setzt PB)
        STAL MUDPB
        CALL top_rect           ; KL..KB = Fenster, UL/UT = Ecke
        lda DXO                 ; Ursprung merken, auf das Fenster setzen
        STAL MUDXO              ; (wie win_load: Ecke - WX/WY), sonst nichts
        lda DYO                 ; am geladenen Fenster aendern
        STAL MUDYO
        lda UL
        sec
        sbc #WX
        sta DXO
        lda UT
        sec
        sbc #WY
        sta DYO
        lda #0                  ; 2.1.98: Zeiger nicht mehr hier verstecken - fillrect
        STAL MUDCH              ; und Text tun es nur noch fuer Flaechen, die ihn treffen
@nc:    rts
mu_dend:
        LDAL MUDCH
        beq *+6
        CALL cur_show
        LDAL MUDXO
        sta DXO
        LDAL MUDYO
        sta DYO
        LDAL MUDPB
        sta PB
        CALL clip_full
        rts
MUDPB:  .res 2
MUDXO:  .res 2
MUDYO:  .res 2

xm_click:
        lda #MU_LX              ; Liste
        sta RX
        lda #MU_LY+2
        sta RY
        lda #MU_LW
        sta RW
        lda #MU_ROWS*10
        sta RH
        CALL inrect
        bcc @a
        CALL lmy
        sec
        sbc #MU_LY+2
        ldx #10
        CALL gdiv
        clc
        ADCL MUTOP
        CMPL MUN
        bcc *+5
        jmp @r
        CMPL MUSEL              ; zweiter Klick auf dieselbe Zeile: spielen
        beq @go
        STAL MUSEL
        asl                     ; 2.1.87: Ordner, .., Datentraeger: ein Klick
        tax
        LDALX MUTY
        cmp #2
        bne *+5
        jmp @rd
@go:    jsr mu_enter
        jmp @rd
@a:     lda #WX+188             ; 2.1.87: Hoch
        sta RX
        lda #WY+14
        sta RY
        lda #40
        sta RW
        lda #12
        sta RH
        CALL inrect
        bcc @a0
        jsr mu_goup
        bra @rd
@a0:    lda #WX+230             ; Laufwerke
        sta RX
        lda #64
        sta RW
        CALL inrect
        bcc @a1
        lda #0
        STAL MUDIR
        jsr mu_scan
        bra @rd
@a1:    jsr mu_sbp              ; 2.4.0: Rollbalken
        JSLF xf_sb_click
        bcc @k
        LDAL QSBPT
        CMPL MUTOP
        beq @rd                 ; am Anschlag: fertig
        STAL MUTOP
        CALL redraw_win         ; 2.4.1: gedrueckt halten rollt weiter
        JSLF xf_sb_hold
        bcs @a1
        bra @rd
@k:     JSLF xf_mu_seek         ; 2.4.2: Klick auf die Fortschrittslinie
        bcs @k1
        jsr mu_vclk             ; 2.1.92: Ansicht / +Spektrum
        bcc @k0
@k1:    jmp @rd
@k0:    lda #0                  ; Knoepfe
        STAL MUI
@kl:    LDAL MUI
        cmp #MU_NB
        bcs @sb
        jsr mu_bpos
        CALL inrect
        bcs @hit
        INCL MUI
        bra @kl
@hit:   LDAL MUI
        jsr mu_cmd
@rd:    jsr mu_psave            ; 2.1.94: Ansicht/Lautstaerke merken
        CALL redraw_win
@r:     rtl
@sb:    JSLF xf_ui_stclk        ; 2.4.12: Kaestchen Streamen
        rtl

; Befehl A: 0 spielen, 1 anhalten, 2 weiter, 3 Modus, 4 leiser, 5 lauter
mu_cmd: asl
        tax
        jmp (mu_ct,x)
mu_ct:  .addr mu_c0, mu_stop, mu_c2, mu_c3, mu_c4, mu_c5
mu_c0:  LDAL MUN                ; markierter Eintrag (MOD spielen / oeffnen)
        bne *+3
        rts
        LDAL MUSEL              ; 2.4.1 Jukebox: Ordner im Modus Jukebox/Zufall -> hinein
        asl                     ; und gleich das erste Stueck spielen
        tax
        LDALX MUTY
        pha
        jsr mu_enter
        pla
        cmp #2
        beq @r
        LDAL MUMODE
        beq @r
        lda #$FFFF
        STAL MUCUR
        jmp mu_next
@r:     rts
mu_c2:  LDAL MUMODE             ; Weiter: auch im Einzel-Modus der Reihe nach
        pha
        bne @g
        lda #1
        STAL MUMODE
@g:     jsr mu_next
        pla
        STAL MUMODE
        rts
mu_c3:  LDAL MUMODE
        inc a
        cmp #3
        bcc *+5
        lda #0
        STAL MUMODE
        rts
mu_c4:  LDAL MUVOL
        beq mu_av
        dec a
        STAL MUVOL
        bra mu_av
mu_c5:  LDAL MUVOL
        cmp #8
        bcs mu_av
        inc a
        STAL MUVOL
; Lautstaerke auf alle Kanaele anwenden
mu_av:  LDAL MUON
        beq @r
        lda #0
        STAL MUCH
@l:     LDAL MUCH
        CMPL MUNCH
        bcs @r
        asl
        STAL MUC2
        jsr mu_setvol
        INCL MUCH
        bra @l
@r:     rts
mu_sbp: lda #MU_LX+MU_LW+2
        STAL QSBPX
        lda #MU_LY
        STAL QSBPY
        lda #MU_ROWS*10+4
        STAL QSBPH
        LDAL MUN
        STAL QSBPN
        lda #MU_ROWS
        STAL QSBPR
        LDAL MUTOP
        STAL QSBPT
        rts
xm_key:
        lda KEYC
        cmp #$1B
        bne @1
        jsr mu_stop
        CALL close_win
        CALL redraw_all
        rtl
@1:     cmp #$0A                ; runter
        bne @2
        LDAL MUSEL
        inc a
        CMPL MUN
        bcc *+5
        jmp @rd
        STAL MUSEL
        jsr mu_vis
        jmp @rd
@2:     cmp #$0B                ; hoch
        bne @3
        LDAL MUSEL
        bne *+5
        jmp @rd
        dec a
        STAL MUSEL
        jsr mu_vis
        jmp @rd
@3:     cmp #$0D                ; Return: oeffnen / spielen
        bne @4
        jsr mu_enter
        jmp @rd
@4:     cmp #$08                ; links / Entf: Ordner hoeher
        beq @up
        cmp #$7F
        bne @5
@up:    jsr mu_goup
        bra @rd
@5:     ora #$20                ; Buchstaben klein
        cmp #' '
        bne @6
        jsr mu_stop
        bra @rd
@6:     cmp #'p'                ; 2.1.86: Musteransicht ein/aus
        bne @6n
        LDAL MUPV
        eor #1
        STAL MUPV
        bra @rd
@6n:    cmp #'o'                ; Pegel -> Oszilloskop -> Spektrum (2.1.92)
        bne @6o
        LDAL MUOSC
        inc a
        cmp #4
        bcc *+5
        lda #0
        STAL MUOSC
        bra @rd
@6o:    cmp #'s'                ; 2.1.92: Spektrum zusaetzlich zu den Pegeln
        bne @6s
        LDAL MUSPB
        eor #1
        STAL MUSPB
        bra @rd
@6s:    cmp #'n'
        bne @7
        jsr mu_c2
        bra @rd
@7:     cmp #'m'
        bne @8
        jsr mu_c3
        bra @rd
@8:     cmp #'-'
        bne @9
        jsr mu_c4
        bra @rd
@9:     cmp #'+'
        beq @9p
        cmp #'='
        bne @rd
@9p:    jsr mu_c5
@rd:    jsr mu_psave            ; 2.1.94: Ansicht/Lautstaerke merken
        CALL redraw_win
        rtl

MUON:   .res 2
MURA:   .res 2
MUERR:  .res 2
MUH:    .res 4
MUSZ:   .res 4
MUQ:    .res 4
MUVLP:   .res 4                  ; 2.1.97: Lautstaerkeebene (Lage im Modul, 0 = keine)
MUVD:   .res 4
MUDCH:  .res 2                  ; 2.1.97: Zeiger versteckt                  ;         Abstand Zeile -> Ebene
MULEN:  .res 2
MUNP:   .res 2
MUPOS:  .res 2
MUROW:  .res 2
MUSPD:  .res 2
MUTMP:  .res 2
MUTK:   .res 2
MUACC:  .res 2
MULT:   .res 2
MUJP:   .res 2
MUCH:   .res 2
MUC2:   .res 2
MUB0:   .res 2
MUB2:   .res 2
MUEF:   .res 2
MUEP:   .res 2
MUI:    .res 2
MUI2:   .res 2
MUJ:    .res 2
MUK:    .res 2
MUT:    .res 2
MUPT:   .res 2
MUT2:   .res 2
MUT3:   .res 2
MUSC:   .res 2
MUPN:   .res 2
MUAS:   .res 2
MUDV:   .res 4
MURS:   .res 2
MUQT:   .res 2
MUN:    .res 2
MUSEL:  .res 2
MUOP:   .res 10
MURD:   .res 16
MUGE:   .res 64
MUEN:   .res 40
MUNM:   .res MU_MAX*32
MUTY:   .res MU_MAX*2
MUDIR:  .res 132
MUXP:   .res 12
MUXB:   .res 136
MUTOP:  .res 2
MUCUR:  .res 2
MUMODE: .res 2
MUVOL:  .res 2
MUPV:   .res 2
MULV:   .res 2
MCHL:   .res MU_MC*2
MUOSC:  .res 2
MUSX:   .res 2
MUSP:   .res 2
MUSH:   .res 2
MUSR:   .res 2
MUSK:   .res 2
MUSN:   .res 2
MULRW:  .res 2
MUPC:   .res 2
MURB:   .res 2
MUPR:   .res 2
MUBN:   .res 2
MUBS:   .res 2
MUBW:   .res 2
MUEND:  .res 2
MUNOW:  .res 2
MULR:   .res 2
MUDI:   .res 8
MUDN:   .res 36
MUVP:   .res 12
MUPATH: .res 132
MUPG:   .res 256
MCHV:    .res MU_MC*2
MCHLV:   .res MU_MC*2           ; 2.1.98: zuletzt geschriebene Lautstaerke
MCHS:    .res MU_MC*2
MCHP:    .res MU_MC*2
MCHLP:   .res MU_MC*2
MCHVS:   .res MU_MC*2
MCHD:    .res MU_MC*2
SAOF:   .res MU_NS*4
SALEN:  .res MU_NS*2
SAVOL:  .res MU_NS*2
SALS:   .res MU_NS*2
SALL:   .res MU_NS*2
SAA:    .res MU_NS*2
SAAS:   .res MU_NS*2
SALT:   .res MU_NS*2
SALTS:  .res MU_NS*2
