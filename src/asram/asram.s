; ASRAMDISK - GS/OS-Treiber fuer die RAM-Disk der AppleSqueezer GS
; Neu aufgebaut nach der Disassemblierung von DRIVER.A (Diskette as_disk-4,
; Datei RAM.DRIVER/DRIVER.A/ASRAMDISK, Typ $BB, Aux $0101) mit Korrekturen
; fuer GS/OS95. Gleiches Verhalten und gleiche Belegung des Speichers wie
; das Original (32 MB in den XRAM-Hauptbaenken $00 und $01).
;
; Korrekturen (siehe asram/LIESMICH.txt):
;  1. Lesen/Schreiben setzt die XRAM-Adresse fuer jeden Block neu, so dass
;     eine Uebertragung nie ueber das Ende einer 16-MB-Hauptbank laeuft
;     (Original: Bloecke ab 32768 landen sonst am Anfang von Bank $00).
;  2. Formatieren (Loeschen) setzt die Adresse je 16-MB-Bank neu.
;  3. Start ohne AppleSqueezer meldet Fehler $28, das Geraet wird nicht
;     angelegt (Original: Geraet ohne Namen, Zugriffe ins Leere).
;  4. Pruefung Startblock + Anzahl <= 65536 (Original: nur Startblock).
;  5. Anzahl 0 ist kein Fehler, uebergrosse Anzahl wird abgewiesen.
;  6. Die Start-Aufgabe formatiert nur bei Fehler $52 (unbekanntes
;     Dateisystem), nicht bei jedem Fehler des Volume-Aufrufs ($57 doppelter
;     Name, $27 E/A usw. loeschten im Original den Inhalt).
;  7. Datenbank-Register wird erhalten.
        .p816
.ifndef HB
HB = 0
.endif
.ifndef BIG
BIG = 0                         ; 1: 224 MB (14 Hauptbaenke, HFS), sonst 32 MB
.endif
.if BIG
NBANKS = 14
.else
NBANKS = 2
.endif
NBLK = NBANKS * 32768           ; Bloecke des Laufwerks
.macro FADDR adr
        .word .loword(adr)
        .byte ^adr + HB
.endmacro
        .smart on
        .a16
        .i16

DEVNUM  = $00
BUFP    = $04
REQCNT  = $08
XFER    = $0C
BLKNUM  = $10
BLKSIZ  = $14
CODE    = $16

XMAIN   = $E30000
XA0     = $E30002
XA8     = $E30004
XA16    = $E30006
XDATA   = $E30008

        .segment "CODE"
hdr:    .word dib - hdr         ; Versatz zum DIB (keine Adresse)
        .word 1                 ; ein Geraet
        .word 0                 ; keine Konfigurationsliste

entry:  phb
        phk
        plb
        cmp #9
        bcc :+
        lda #$20                ; ungueltiger Aufruf
        bra ex
:       asl
        tax
        stz err
        jsr (tbl,x)
        lda err
ex:     plb
        cmp #1                  ; C = 1 bei Fehler
        rtl

tbl:    .word startup, noop, read, write, noop, status, control, noop, shutdn

noop:    rts

; ---- Start -------------------------------------------------------------
startup:
        lda f:$E2000A
        and #$00FF
        cmp #1
        bne noas
        lda f:$E2000C
        and #$00FF
        cmp #7
        bcc noas
        lda #1
        sta ready
        sep #$30
        ldx #0
:       lda devnm+3,x           ; "ASRAMDISK" ohne Punkt
        sta dib+$0F,x
        inx
        cpx #9
        bcc :-
        stx dib+$0E
        rep #$30
        pea 0                   ; Ergebnis
        pea ^task + HB
        pea task
        ldx #$0907              ; SchAddTask
        jsl $E10000
        pla
        rts
noas:   stz ready
        lda #$28                ; kein Geraet angeschlossen
        sta err
        rts

shutdn: stz ready
        rts

; ---- Lesen / Schreiben ------------------------------------------------
read:   jsr check
        bcs rwx
        pei (BUFP+1)
        ldx nblk
rdb:    jsr setadr
        sep #$20
        ldy #0
:       lda f:XDATA
        sta [BUFP],y
        iny
        cpy #$200
        bcc :-
        rep #$20
        lda BUFP+1
        clc
        adc #2
        sta BUFP+1
        dex
        bne rdb
        pla
        sta BUFP+1
rwx:    rts

write:  jsr check
        bcs rwx
        pei (BUFP+1)
        ldx nblk
wrb:    jsr setadr
        sep #$20
        ldy #0
:       lda [BUFP],y
        sta f:XDATA
        iny
        cpy #$200
        bcc :-
        rep #$20
        lda BUFP+1
        clc
        adc #2
        sta BUFP+1
        dex
        bne wrb
        pla
        sta BUFP+1
        rts

; Adresse fuer Block CURBLK setzen (Byteadresse = Block * 512), CURBLK+1
setadr: lda curblk+2            ; Hauptbank = Block >> 15
        asl
        sta tmp2
        lda curblk
        asl                     ; C = Bit 15
        sta tmp                 ; lo = Bits 8-15, hi = Bits 16-23
        lda #0
        rol
        ora tmp2
        sep #$20
        sta f:XMAIN
        lda #0
        sta f:XA0
        lda tmp
        sta f:XA8
        lda tmp+1
        sta f:XA16
        rep #$20
        inc curblk
        bne :+
        inc curblk+2
:       rts

; Pruefen: C = 1 -> nichts tun (Fehler in ERR oder Anzahl 0)
check:  stz XFER
        stz XFER+2
        jsr rdychk
        bcs chx
        lda BLKSIZ
        cmp #$200
        bne badcnt
        lda REQCNT
        and #$01FF
        bne badcnt
        lda REQCNT+1            ; Bytes 9/10
        sta tmp
        lda REQCNT+3            ; Byte 11
        and #$00FF
        cmp #2
        bcs badcnt
        lsr                     ; C = Bit 0 von Byte 11
        lda tmp
        ror                     ; Anzahl Bloecke (0..$FFFF)
        beq zero
        sta nblk
        lda BLKNUM
        sta curblk
        lda BLKNUM+2
        sta curblk+2
        lda curblk              ; Ende = Start + Anzahl <= NBLK (32 Bit)
        clc
        adc nblk
        sta tmp
        lda curblk+2
        adc #0
        cmp #^NBLK
        bcc :+
        bne badblk
        lda tmp
        cmp #.loword(NBLK)+1
        bcs badblk
:       lda REQCNT
        sta XFER
        lda REQCNT+2
        sta XFER+2
        clc
        rts
zero:   sec                     ; nichts zu tun, kein Fehler
chx:    rts
badblk: lda #$2D
        bra cerr
badcnt: lda #$2C
cerr:   sta err
        sec
        rts

rdychk: lda ready
        bne :+
        jsl $01FC90             ; SET_DISKSW
        lda #1
        sta ready
        lda #$2E
        sta err
        sec
        rts
:       clc
        rts

; ---- Status -----------------------------------------------------------
status: lda CODE
        cmp #5
        bcc :+
        lda #$21
        sta err
        rts
:       asl
        tax
        stz XFER
        stz XFER+2
        jsr (stbl,x)
        rts
stbl:   .word devst, getcfg, getcfg, noop, noop

devst:  lda #2
        sta XFER
        lda REQCNT
        cmp #6
        bcc :+
        lda #6
        sta XFER
        ldy #2
        lda #.loword(NBLK)
        sta [BUFP],y            ; Bloecke
        iny
        iny
        lda #^NBLK
        sta [BUFP],y
:       ldx #$10                ; Medium vorhanden
        lda ready
        bne :+
        inx                     ; Medium gewechselt
:       txa
        sta [BUFP]
        rts

getcfg: lda #0
        sta [BUFP]
        lda #2
        sta XFER
        rts

; ---- Control ----------------------------------------------------------
control:
        lda CODE                ; $8000 (GS/OS95): Datentraeger als gewechselt
        cmp #$8000              ; melden, z. B. nach dem Zurueckschreiben einer
        bne :+                  ; Sicherung am Dateisystem vorbei
        stz ready
        stz XFER
        stz XFER+2
        rts
:       jsr rdychk
        bcc :+
        rts
:       lda CODE
        cmp #10
        bcc :+
        lda #$21
        sta err
        rts
:       asl
        tax
        stz XFER
        stz XFER+2
        jsr (ctbl,x)
        rts
ctbl:   .word noop, format, noop, setcfg, setcfg, noop, noop, noop, noop, noop

; Vollstaendiges Loeschen nur mit gedrueckter Apfeltaste (wie Original:
; 16-Bit-Lesen von $C060/$C061, Bit 15 = Apfeltaste).
format: lda f:$E0C060
        bpl fx
        lda #0
        sta bnk
fbank:  sep #$20
        lda bnk
        sta f:XMAIN
        lda #0
        sta f:XA0
        sta f:XA8
        sta f:XA16
        ldx #$100               ; 256 * 65536 = 16 MB
        ldy #0
:       sta f:XDATA
        iny
        bne :-
        dex
        bne :-
        rep #$20
        inc bnk
        lda bnk
        cmp #NBANKS
        bcc fbank
fx:     rts

setcfg: lda [BUFP]
        bne :+
        rts
:       lda #$22
        sta err
        rts

; ---- Aufgabe nach dem Start: unformatierte RAM-Disk formatieren ----
task:   pea ^vparm + HB
        pea vparm
        pea $2008               ; Volume
        jsl $E100B0
        bcc tx
        cmp #$52                ; unbekanntes Dateisystem
        bne tx
        pea ^fparm + HB
        pea fparm
        pea $2024               ; Format
        jsl $E100B0
tx:     rtl

vparm:  .word 2
        FADDR devnm
        .byte 0
        FADDR volbuf
        .byte 0
fparm:  .word 5
        FADDR devnm
        .byte 0
        FADDR volnm
        .byte 0
        .word 0                 ; fileSysID (Ergebnis)
.if BIG
        .word 6                 ; HFS (ProDOS kann nur 32 MB)
.else
        .word 1                 ; ProDOS
.endif
        .word $2000
devnm:  .word 10
        .byte ".ASRAMDISK"
volnm:  .word 14
        .byte ":AppleSqueezer"
volbuf: .word 36
        .res 36

ready:  .word 0
err:    .word 0
curblk: .word 0, 0
tmp2:   .word 0
nblk:   .word 0
tmp:    .word 0
bnk:    .word 0

dib:    .dword 0                ; Verkettung
        FADDR entry             ; Einsprung
        .byte 0
        .word $8BE8             ; Eigenschaften
        .dword NBLK             ; 65536 Bloecke = 32 MB bzw. 458752 = 224 MB
        .res 32                 ; Name (beim Start gefuellt)
        .word $8000             ; Steckplatz
        .word 1                 ; Einheit
        .word $1002             ; Version (Original $1000)
        .word $000E             ; Geraetetyp RAM-Disk
        .word 0, 0
        .dword 0
        .word 0
