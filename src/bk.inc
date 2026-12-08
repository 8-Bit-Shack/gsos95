; ================================================================
; GS/OS95 2.1.80: RAM-Laufwerk blockweise auf ein SD-Abbild sichern
; (Bank X8). Gibt es auf der SD-Karte der AppleSqueezer ein Abbild
; "RAMDISK" (8.3-Name beginnt mit RAMDISK) oder eines mit unserer Marke,
; und ist es mindestens so gross wie das RAM-Laufwerk, wird statt der
; Dateisicherung Block fuer Block kopiert (bei ProDOS nur die belegten
; Bloecke laut Belegungstabelle, sonst alle).
; Im Abbild: Block 1 = Marke "GSOS95RAMBK", Blockzahl, Art, alter Name;
; Block 2 traegt den Namen RAMSICHERUNG (sonst gaebe es zwei Datentraeger
; mit gleichem Namen). Beim Zurueckspielen wird der alte Name wieder
; eingetragen und der Treiber meldet "Datentraeger gewechselt" ($8000).
; Dazu: Messung (Taste M im Geraete-Manager).
; ================================================================
BKCH    = 64                    ; Bloecke je Aufruf (32 KB Puffer)

; ---------- Geraete suchen: BKRD/BKRB RAM, BKSD/BKSB SD-Ziel ----------
; C=1 wenn RAM-Laufwerk gefunden
bk_find:
        lda #0
        STAL BKRD
        STAL BKSD
        STAL BKSA
        lda #1
        STAL BKI
@l:     LDAL BKI
        jsr bk_dinfo
        bcc *+5
        jmp @e
        LDAL BKDI+20
        cmp #$000E
        bne @sd
        LDAL BKRD
        bne @nx
        LDAL BKI
        STAL BKRD
        LDAL BKDI+10
        STAL BKRB
        LDAL BKDI+12
        STAL BKRB+2
        bra @nx
@sd:    jsr bk_issd             ; .ASSDDEVICEx? A = Buchstabe - 'A'
        bcc @nx
        STAL BKT
        LDAL BKSA               ; erstes SD-Geraet merken (Messung)
        bne @s1
        LDAL BKI
        STAL BKSA
@s1:    LDAL BKSD
        bne @nx
        jsr bk_mark             ; Marke im Block 1?
        bcs @tk
        LDAL BKT                ; oder Name in der Abbildtabelle
        jsr bk_tname
        bcc @nx
@tk:    LDAL BKI
        STAL BKSD
        LDAL BKDI+10
        STAL BKSB
        LDAL BKDI+12
        STAL BKSB+2
@nx:    INCL BKI
        LDAL BKI
        cmp #64
        bcs @e
        jmp @l
@e:     LDAL BKRD
        cmp #1
        rts

; DInfo (pCount 8) Geraet A -> BKDI, Name BKNB. C=1 Fehler
bk_dinfo:
        STAL BKDI+2
        lda #8
        STAL BKDI
        lda #BKNB
        STAL BKDI+4
        jsr x8_bank
        STAL BKDI+6
        lda #36
        STAL BKNB
        lda #$202C
        ldx #BKDI
        jmp x8_gsos

; C=1 wenn BKNB = ".ASSDDEVICEx"; A = x - 'A'
bk_issd:
        LDAL BKNB+4
        and #$00FF
        cmp #'.'
        bne @c
        lda #1
        bra @s
@c:     lda #0
@s:     STAL BKT2
        ldy #0
@k:     tya
        clc
        ADCL BKT2
        tax
        LDALX BKNB+4
        STAL BKT3
        tyx
        LDALX bk_sdnm
        CMPL BKT3
        bne @no
        iny
        iny
        cpy #10
        bcc @k
        LDAL BKT2               ; Buchstabe dahinter
        clc
        adc #10
        tax
        LDALX BKNB+4
        and #$00FF
        sec
        sbc #'A'
        cmp #8
        bcs @no
        sec
        rts
@no:    clc
        rts
bk_sdnm: .byte "ASSDDEVICE"

; C=1 wenn der Eintrag A der Abbildtabelle ($F0:2020) "RAMDISK" heisst
bk_tname:
        ldx #800
        CALL gmul
        tax
        ldy #0
@c:     lda $F02028,x
        and #$00FF
        STAL BKT3
        phx
        tyx
        LDALX bk_rdnm
        plx
        and #$00FF
        CMPL BKT3
        bne @no
        inx
        iny
        cpy #7
        bcc @c
        sec
        rts
@no:    clc
        rts
bk_rdnm: .byte "RAMDISK"

; C=1 wenn Block 1 des Geraets BKI die Marke traegt (liest nach BKBLK)
bk_mark:
        LDAL BKI
        ldx #1
        jsr bk_rd1
        bcs @no
        ldx #0
@c:     LDALX BKBLK
        CMPLX bk_mk
        bne @no
        inx
        inx
        cpx #10
        bcc @c
        sec
        rts
@no:    clc
        rts
bk_mk:  .byte "GSOS95RAMBK"

; einen Block X von Geraet A nach BKBLK lesen (bzw. schreiben: bk_wr1)
bk_rd1: pha
        lda #$202F
        bra bk_1
bk_wr1: pha
        lda #$2030
bk_1:   STAL BKCN
        pla
        STAL BKIO+2
        txa
        STAL BKIO+12
        lda #0
        STAL BKIO+14
        STAL BKIO+10
        lda #BKBLK
        STAL BKIO+4
        jsr x8_bank
        STAL BKIO+6
        lda #512
        STAL BKIO+8
        STAL BKIO+16
        lda #6
        STAL BKIO
        LDAL BKCN
        ldx #BKIO
        jmp x8_gsos

; ---------- Puffer (32 KB) ----------
bk_hnew:
        pha
        pha
        pea $0000
        pea $8000
        lda USERID
        pha
        pea $C010
        pea $0000
        pea $0000
        TOOL $0902              ; NewHandle
        pla
        STAL BKH
        pla
        STAL BKH+2
        bcs @r
        LDAL BKH
        sta PSRC
        LDAL BKH+2
        sta PSRC+2
        ldy #2
        lda [PSRC],y
        STAL BKP+2
        lda [PSRC]
        STAL BKP
        clc
@r:     rts
bk_hfree:
        LDAL BKH+2
        pha
        LDAL BKH
        pha
        TOOL $1002              ; DisposeHandle
        rts

; Bloecke BKA (32 Bit) .. +A von Geraet BKFR lesen und nach BKTO schreiben
; (A <= BKCH). C=1 Fehler
bk_run: STAL BKN
        LDAL BKFR
        STAL BKIO+2
        lda #$202F
        jsr @io
        bcs @r
        LDAL BKTO
        STAL BKIO+2
        lda #$2030
@io:    STAL BKCN
        LDAL BKP
        STAL BKIO+4
        LDAL BKP+2
        STAL BKIO+6
        LDAL BKN                ; Anzahl * 512
        xba
        asl
        STAL BKIO+8
        lda #0
        rol
        STAL BKIO+10
        LDAL BKA
        STAL BKIO+12
        LDAL BKA+2
        STAL BKIO+14
        lda #512
        STAL BKIO+16
        lda #6
        STAL BKIO
        LDAL BKCN
        ldx #BKIO
        jmp x8_gsos
@r:     rts

; ---------- Belegung (ProDOS): Block BKA frei? C=1 frei ----------
; BKBMP = erster Block der Belegungstabelle (0: kein ProDOS = alles belegt)
bk_free:
        LDAL BKBMP
        bne *+4
        clc
        rts
        LDAL BKA+2              ; Tabellenblock = Block / 4096
        asl
        asl
        asl
        asl
        STAL BKT
        LDAL BKA
        xba
        lsr
        lsr
        lsr
        lsr
        and #$000F
        ORAL BKT
        clc
        ADCL BKBMP
        CMPL BKBMC              ; schon im Puffer?
        beq @h
        STAL BKBMC
        tax
        LDAL BKFR
        jsr bk_rdbm
        bcc @h
        lda #$FFFF              ; unlesbar: als belegt behandeln
        STAL BKBMC
        clc
        rts
@h:     LDAL BKA                ; Byte (Block % 4096) / 8, Bit 7 - Block % 8
        and #$0FFF
        lsr
        lsr
        lsr
        tax
        LDALX BKBM
        and #$00FF
        STAL BKT
        LDAL BKA
        and #$0007
        tax
        LDAL BKT
@sh:    cpx #0
        beq @b
        asl
        dex
        bra @sh
@b:     and #$0080
        cmp #$0080              ; C=1 frei
        rts
; Tabellenblock X von Geraet A nach BKBM
bk_rdbm:
        STAL BKIO+2
        txa
        STAL BKIO+12
        lda #0
        STAL BKIO+14
        STAL BKIO+10
        lda #BKBM
        STAL BKIO+4
        jsr x8_bank
        STAL BKIO+6
        lda #512
        STAL BKIO+8
        STAL BKIO+16
        lda #6
        STAL BKIO
        lda #$202F
        ldx #BKIO
        jmp x8_gsos

; Kopf (Block 2) in BKBLK: ProDOS? -> BKBMP, BKFS 1; HFS ($4244) -> BKFS 2
bk_head:
        lda #0
        STAL BKBMP
        STAL BKFS
        LDAL BKBLK+4
        and #$00F0
        cmp #$00F0
        bne @h
        LDAL BKBLK+$27
        STAL BKBMP
        lda #1
        STAL BKFS
        rts
@h:     LDAL BKBLK
        cmp #$4442              ; "BD" = HFS
        bne @r
        lda #2
        STAL BKFS
@r:     rts

; Alle (belegten) Bloecke BKFR -> BKTO kopieren, Anzahl BKRB. C=1 Fehler
bk_copy:
        lda #$FFFF
        STAL BKBMC
        lda #0
        STAL BKA
        STAL BKA+2
        STAL BKDN
        STAL BKDN+2
@l:     LDAL BKA+2              ; fertig?
        CMPL BKRB+2
        bcc @go
        bne @ok
        LDAL BKA
        CMPL BKRB
        bcc @go
@ok:    clc
        rts
@go:    lda $E0C000             ; Esc: abbrechen
        bpl @ne
        and #$007F
        cmp #$1B
        bne @ne
        sta $E0C010
        sec
        rts
@ne:    jsr bk_free             ; freie Bloecke ueberspringen
        bcc @u
        INCL BKA
        bne @l
        INCL BKA+2
        bra @l
@u:     lda #1                  ; Lauf belegter Bloecke (hoechstens BKCH)
        STAL BKM
@m:     LDAL BKM
        cmp #BKCH
        bcs @run
        LDAL BKA                ; naechster Block noch im Laufwerk und belegt?
        clc
        ADCL BKM
        STAL BKT4
        LDAL BKA+2
        adc #0
        STAL BKT4+2
        CMPL BKRB+2
        bcc @in
        bne @run
        LDAL BKT4
        CMPL BKRB
        bcs @run
@in:    LDAL BKA                ; bk_free prueft BKA: kurz umsetzen
        pha
        LDAL BKA+2
        pha
        LDAL BKT4
        STAL BKA
        LDAL BKT4+2
        STAL BKA+2
        jsr bk_free
        pla
        STAL BKA+2
        pla
        STAL BKA
        bcs @run
        INCL BKM
        bra @m
@run:   LDAL BKM
        jsr bk_run
        bcs @r
        LDAL BKA                ; weiter
        clc
        ADCL BKM
        STAL BKA
        LDAL BKA+2
        adc #0
        STAL BKA+2
        LDAL BKDN
        clc
        ADCL BKM
        STAL BKDN
        jmp @l
@r:     rts

; ---------- Sichern (aus rdsave.inc). C=1: blockweise erledigt ----------
; RDRES: 1 gesichert, 2 Fehler
xf_bk_save:
        jsr bk_find
        bcs *+5
        jmp @no
        LDAL BKSD
        bne *+5
        jmp @no
        LDAL BKSB+2             ; Abbild gross genug?
        CMPL BKRB+2
        bcc @no
        bne @ok
        LDAL BKSB
        CMPL BKRB
        bcc @no
@ok:    LDAL BKRD               ; Kopf des RAM-Laufwerks: Dateisystem, Name
        ldx #2
        jsr bk_rd1
        bcs @no
        jsr bk_head
        LDAL BKFS
        beq @no                 ; unformatiert: nichts sichern
        jsr bk_empty            ; leer: nie eine Sicherung ueberschreiben
        bcc @ne
        sec
        rtl
@ne:        jsr bk_name             ; alten Namen merken
        jsr bk_hnew
        bcs @no
        lda #1
        ldx #0
        JSLF xf_prog_begin
        LDAL BKRD
        STAL BKFR
        LDAL BKSD
        STAL BKTO
        jsr bk_copy
        php
        jsr bk_hfree
        JSLF xf_prog_end
        plp
        bcs @err
        jsr bk_wmark            ; Block 1: Marke, Block 2: Name RAMSICHERUNG
        bcs @err
        lda #1
        STAL RDRES
        lda #8                  ; Protokoll
        ldx #$FFFF
        JSLF xf_log_ev
        sec
        rtl
@err:   lda #2
        STAL RDRES
        sec
        rtl
@no:    clc
        rtl

; C=1 wenn der Datentraeger (Kopf in BKBLK) keine Dateien hat
bk_empty:
        LDAL BKFS
        cmp #1
        bne @h
        LDAL BKBLK+$25
        bra @t
@h:     LDAL BKBLK+$54
        ORAL BKBLK+$56
        ORAL BKBLK+$58
        ORAL BKBLK+$5A
@t:     cmp #1                  ; C=1 wenn Wert >= 1 (nicht leer)
        lda #0
        rol
        eor #1
        lsr                     ; C=1 leer
        rts

; alten Namen aus BKBLK (Block 2) nach BKON (Laenge + 27 Zeichen)
bk_name:
        LDAL BKFS
        cmp #1
        bne @h
        LDAL BKBLK+4            ; ProDOS: Laenge im unteren Halbbyte, ab +5
        and #$000F
        ldx #5
        bra @c
@h:     LDAL BKBLK+$24          ; HFS: Pascal-String ab +$24
        and #$00FF
        ldx #$25
@c:     cmp #28
        bcc *+5
        lda #27
        STAL BKON               ; (Wort: Laenge + erstes Zeichen, wird gleich ueberschrieben)
        STAL BKT5               ; Laenge fuer die Schleife
        ldy #0
@l:     tya
        CMPL BKT5
        bcs @e
        LDALX BKBLK
        phx
        tyx
        sep #$20
        STALX BKON+1
        rep #$20
        plx
        inx
        iny
        bra @l
@e:     rts

; Marke in Block 1 und Namen RAMSICHERUNG in Block 2 des Abbilds
bk_wmark:
        ldx #510
        lda #0
@z:     STALX BKBLK
        dex
        dex
        bpl @z
        ldx #10
@m:     LDALX bk_mk
        STALX BKBLK
        dex
        dex
        bpl @m
        LDAL BKRB
        STAL BKBLK+12
        LDAL BKRB+2
        STAL BKBLK+14
        LDAL BKFS
        STAL BKBLK+16
        ldx #26
@n:     LDALX BKON
        STALX BKBLK+18
        dex
        dex
        bpl @n
        LDAL BKSD
        ldx #1
        jsr bk_wr1
        bcs @r
        LDAL BKSD               ; Block 2 des Abbilds: Name aendern
        ldx #2
        jsr bk_rd1
        bcs @r
        lda #bk_sname
        jsr bk_setnm
        LDAL BKSD
        ldx #2
        jmp bk_wr1
@r:     rts
bk_sname: .byte 12,"RAMSICHERUNG"

; Namen A (Laenge + Zeichen, diese Bank) in Block 2 (BKBLK) eintragen
bk_setnm:
        jsr x8_kb
        lda [LP2]
        and #$00FF
        STAL BKT
        LDAL BKFS
        cmp #1
        bne @h
        LDAL BKBLK+4            ; ProDOS: Laenge ins untere Halbbyte
        and #$00F0
        ORAL BKT
        sep #$20
        STAL BKBLK+4
        rep #$20
        ldx #5
        bra @c
@h:     LDAL BKT                ; HFS: Laenge bei +$24
        sep #$20
        STAL BKBLK+$24
        rep #$20
        ldx #$25
@c:     ldy #1
@l:     tya
        dec a
        CMPL BKT
        bcs @e
        lda [LP2],y
        sep #$20
        STALX BKBLK
        rep #$20
        inx
        iny
        bra @l
@e:     rts

; ---------- Zurueckspielen beim Start (vor der Dateisicherung) ----------
; C=1 erledigt (RAM-Laufwerk wiederhergestellt)
xf_bk_load:
        jsr bk_find
        bcs *+5
        jmp @no
        LDAL BKSD
        bne *+5
        jmp @no
        LDAL BKRD               ; RAM-Laufwerk leer oder unformatiert?
        ldx #2
        jsr bk_rd1
        bcc *+5
        jmp @no
        jsr bk_head
        LDAL BKFS
        beq @go                 ; unformatiert
        jsr bk_empty
        bcs @go
        jmp @no
@go:    LDAL BKSD               ; Marke und passende Groesse?
        STAL BKI
        jsr bk_mark
        bcs *+5
        jmp @no
        LDAL BKBLK+12
        CMPL BKRB
        beq *+5
        jmp @no
        LDAL BKBLK+14
        CMPL BKRB+2
        beq *+5
        jmp @no
        ldx #26                 ; alten Namen aus der Marke
@n:     LDALX BKBLK+18
        STALX BKON
        dex
        dex
        bpl @n
        LDAL BKSD               ; Belegung aus dem Abbild
        ldx #2
        jsr bk_rd1
        bcc *+5
        jmp @no
        jsr bk_head
        jsr bk_hnew
        bcc *+5
        jmp @no
        lda #1
        ldx #0
        JSLF xf_prog_begin
        LDAL BKSD
        STAL BKFR
        LDAL BKRD
        STAL BKTO
        jsr bk_copy
        php
        jsr bk_hfree
        JSLF xf_prog_end
        plp
        bcs @no
        LDAL BKRD               ; Block 2: alter Name; Block 1 leeren
        ldx #2
        jsr bk_rd1
        bcs @no
        lda #BKON
        jsr bk_setnm
        LDAL BKRD
        ldx #2
        jsr bk_wr1
        ldx #510
        lda #0
@z:     STALX BKBLK
        dex
        dex
        bpl @z
        LDAL BKRD
        ldx #1
        jsr bk_wr1
        lda #3                  ; Treiber: Datentraeger gewechselt ($8000)
        STAL BKCT
        LDAL BKRD
        STAL BKCT+2
        lda #$8000
        STAL BKCT+4
        lda #0
        STAL BKCT+10
        STAL BKCT+12
        lda #$202E              ; DControl
        ldx #BKCT
        jsr x8_gsos
        sec
        rtl
@no:    clc
        rtl

; ---------- Messung (Taste M im Geraete-Manager) ----------
; liest 1 MB vom RAM-Laufwerk und vom SD-Abbild und schreibt die SD-Daten
; unveraendert zurueck. BKV1/2/3 = KB/s (RAM lesen, SD lesen, SD schreiben)
xf_bk_meas:
        lda #0
        STAL BKV1
        STAL BKV2
        STAL BKV3
        lda #1
        STAL BKMS
        jsr bk_find
        bcc @r
        jsr bk_hnew
        bcs @r
        LDAL BKRD               ; RAM lesen
        STAL BKFR
        jsr bk_rtime
        STAL BKV1
        LDAL BKSD               ; SD: Sicherungsabbild, sonst das erste
        bne @s
        LDAL BKSA
        beq @f
@s:     STAL BKFR
        jsr bk_rtime
        STAL BKV2
        jsr bk_wtime            ; Schreiben: dieselben Daten zurueck
        STAL BKV3
@f:     jsr bk_hfree
        lda #2
        STAL BKMS
@r:     rtl

; 16 x 64 Bloecke (512 KB) von BKFR lesen -> A = KB/s
bk_rtime:
        jsr bk_tick
        STAL BKT0
        lda #0
        STAL BKA
        STAL BKA+2
@l:     LDAL BKFR
        STAL BKIO+2
        lda #$202F
        jsr bk_io64
        bcs @x
        LDAL BKA
        clc
        adc #BKCH
        STAL BKA
        cmp #BKCH*16
        bcc @l
@x:     jmp bk_rate
; 16 x (64 Bloecke lesen und zurueckschreiben); gemessen wird nur das Schreiben
bk_wtime:
        lda #0
        STAL BKA
        STAL BKA+2
        STAL BKT5
@l:     LDAL BKFR
        STAL BKIO+2
        lda #$202F
        jsr bk_io64
        bcs @x
        jsr bk_tick
        STAL BKT0
        LDAL BKFR
        STAL BKIO+2
        lda #$2030
        jsr bk_io64
        bcs @x
        jsr bk_tick
        sec
        SBCL BKT0
        clc
        ADCL BKT5
        STAL BKT5
        LDAL BKA
        clc
        adc #BKCH
        STAL BKA
        cmp #BKCH*16
        bcc @l
@x:     LDAL BKT5
        bra bk_rate2
bk_rate:
        jsr bk_tick
        sec
        SBCL BKT0
bk_rate2:
        bne *+3                 ; 512 KB in A Ticks (60/s): KB/s = 30720 / A
        inc a
        tax
        lda #30720
        CALL gdiv
        lda GMC
        rts
; Aufruf A mit 64 Bloecken ab BKA in den Puffer
bk_io64:
        STAL BKCN
        LDAL BKP
        STAL BKIO+4
        LDAL BKP+2
        STAL BKIO+6
        lda #BKCH*512
        STAL BKIO+8
        lda #0
        STAL BKIO+10
        LDAL BKA
        STAL BKIO+12
        LDAL BKA+2
        STAL BKIO+14
        lda #512
        STAL BKIO+16
        lda #6
        STAL BKIO
        LDAL BKCN
        ldx #BKIO
        jmp x8_gsos
bk_tick:
        pha
        pha
        TOOL $2503              ; GetTick
        pla
        plx
        rts

; ---------- Zeilen fuer den Geraete-Manager ----------
; A = Zeile (0 Ziel der Sicherung, 1 Messung, 2 geschaetzte Dauer);
; Text in T8, Rueckgabe A = Adresse von T8, X = Bank. C=1 keine Zeile
xf_bk_line:
        STAL BKT
        jsr t8_clr
        LDAL BKT
        bne @l1
        jsr bk_find             ; Ziel
        lda #bk_tt
        ldx #bk_tt_en
        jsr t8_sl
        LDAL BKSD
        beq @boot
        lda #bk_tsd
        ldx #bk_tsd_en
        jsr t8_sl
        LDAL BKSB               ; Groesse in MB = Bloecke / 2048
        xba
        lsr
        lsr
        lsr
        and #$001F
        STAL BKT
        LDAL BKSB+2
        asl
        asl
        asl
        asl
        asl
        ORAL BKT
        jsr t8_num
        lda #bk_tmb
        jsr t8_s
        bra @out
@boot:  lda #bk_tbo
        ldx #bk_tbo_en
        jsr t8_sl
@out:   jmp bk_ret
@l1:    cmp #1
        bne @l2
        LDAL BKMS
        bne @m1
        lda #bk_tm0
        ldx #bk_tm0_en
        jsr t8_sl
        jmp bk_ret
@m1:    lda #bk_tm1
        ldx #bk_tm1_en
        jsr t8_sl
        LDAL BKV1
        jsr t8_num
        lda #bk_tm2
        ldx #bk_tm2_en
        jsr t8_sl
        LDAL BKV2
        jsr t8_num
        lda #bk_tm3
        ldx #bk_tm3_en
        jsr t8_sl
        LDAL BKV3
        jsr t8_num
        lda #bk_tkbs
        jsr t8_s
        jmp bk_ret
@l2:    LDAL BKMS               ; Dauer fuer 32 und 224 MB
        cmp #2
        beq *+5
        jmp bk_none
        LDAL BKV1
        beq @nn
        LDAL BKV3
        bne *+5
@nn:    jmp bk_none
        lda #bk_td
        ldx #bk_td_en
        jsr t8_sl
        lda #32
        jsr bk_dur
        lda #bk_td2
        ldx #bk_td2_en
        jsr t8_sl
        lda #224
        jsr bk_dur
        jmp bk_ret
bk_none:
        sec
        rtl
bk_ret: lda #T8
        pha
        jsr x8_bank
        tax
        pla
        clc
        rtl
; Dauer fuer A MB als m:ss: MB*64/(V1/16) + MB*64/(V3/16) Sekunden
bk_dur: asl
        asl
        asl
        asl
        asl
        asl
        STAL BKT2               ; MB * 64
        LDAL BKV1
        jsr @part
        STAL BKT3
        LDAL BKV3
        jsr @part
        clc
        ADCL BKT3
        ldx #60
        CALL gdiv
        lda GMR
        pha
        lda GMC
        jsr t8_num
        lda #':'
        jsr t8_ch
        pla
        cmp #10
        bcs @s
        pha
        lda #'0'
        jsr t8_ch
        pla
@s:     jmp t8_num
@part:  lsr
        lsr
        lsr
        lsr
        bne *+3
        inc a
        tax
        LDAL BKT2
        CALL gdiv
        lda GMC
        rts

BKRD:   .res 2
BKRB:   .res 4
BKSD:   .res 2
BKSB:   .res 4
BKSA:   .res 2
BKI:    .res 2
BKT:    .res 2
BKT2:   .res 2
BKT3:   .res 2
BKT4:   .res 4
BKT5:   .res 2
BKT0:   .res 2
BKN:    .res 2
BKM:    .res 2
BKA:    .res 4
BKDN:   .res 4
BKFR:   .res 2
BKTO:   .res 2
BKCN:   .res 2
BKH:    .res 4
BKP:    .res 4
BKBMP:  .res 2
BKBMC:  .res 2
BKFS:   .res 2
BKMS:   .res 2
BKV1:   .res 2
BKV2:   .res 2
BKV3:   .res 2
BKON:   .res 28
BKDI:   .res 24
BKNB:   .res 40
BKIO:   .res 22
BKCT:   .res 14
BKBLK:  .res 512
BKBM:   .res 512
