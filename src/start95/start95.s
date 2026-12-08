; START95 - Startprogramm von GS/OS95 (SYSTEM:START, Typ $B3)
; Ersetzt das gepatchte SetStart. Startet *:System:GSOS95, oder - wenn
; Schnellstart an ist - die gleiche Kopie auf dem RAM-Laufwerk. Den Pfad
; der Kopie schreibt GS/OS95 nach *:System:GSOS95.RAMPFAD. Gestartet wird
; die Kopie nur, wenn Laenge und Aenderungsdatum mit dem Original
; uebereinstimmen; sonst (oder wenn der Start scheitert) das Original.
; Danach kehren beendete Programme zur gestarteten Kopie zurueck.
        .p816
        .smart on
        .a16
        .i16
.ifndef HB
HB = 0
.endif
.macro FADDR adr
        .word .loword(adr)
        .byte ^adr + HB
.endmacro
        .segment "CODE"
start:  phb
        phk
        plb
        rep #$30
        pea ^opb + HB           ; Open *:System:GSOS95.RAMPFAD
        pea opb
        pea $2010
        jsl $E100B0
        bcs disk
        lda opb+2
        sta rpb+2
        sta cpb+2
        pea ^rpb + HB           ; Read (GS/OS-String, hoechstens 64 Zeichen)
        pea rpb
        pea $2012
        jsl $E100B0
        php
        pea ^cpb + HB           ; Close
        pea cpb
        pea $2014
        jsl $E100B0
        plp
        bcs disk
        lda rbuf                ; Laenge pruefen
        beq disk
        cmp #65
        bcs disk
        pea ^g1 + HB            ; GetFileInfo Kopie
        pea g1
        pea $2006
        jsl $E100B0
        bcs disk
        pea ^g2 + HB            ; GetFileInfo Original
        pea g2
        pea $2006
        jsl $E100B0
        bcs disk
        ldx #24                 ; Aenderungsdatum (8) ... Laenge (4)
@c:     lda g1,x
        cmp g2,x
        bne disk
        inx
        inx
        cpx #32
        bne @n
        ldx #36
@n:     cpx #40
        bcc @c
        lda #rbuf               ; Kopie starten
        sta qpb+2
        pea ^qpb + HB
        pea qpb
        pea $2029
        jsl $E100B0
disk:   lda #orig               ; Original starten
        sta qpb+2
        pea ^qpb + HB
        pea qpb
        pea $2029
        jsl $E100B0
        pea ^q0 + HB            ; geht nichts: zurueck
        pea q0
        pea $2029
        jsl $E100B0
        plb
        rtl

opb:    .word 2, 0
        FADDR rpath
        .byte 0
rpb:    .word 4, 0
        FADDR rbuf
        .byte 0
        .dword 66, 0
cpb:    .word 1, 0
g1:     .word 9
        FADDR rbuf
        .byte 0
        .res 34
g2:     .word 9
        FADDR orig
        .byte 0
        .res 34
qpb:    .word 2
        FADDR orig
        .byte 0
        .word 0                 ; ohne Rueckkehr: GS/OS95 ist das Hauptprogramm
q0:     .word 0
rpath:  .word 23
        .byte "*:System:GSOS95.RAMPFAD"
orig:   .word 15
        .byte "*:System:GSOS95"
rbuf:   .res 70
