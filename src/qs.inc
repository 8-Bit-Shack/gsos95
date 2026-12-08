; ================================================================
; GS/OS95 2.1.80: Schnellstart aus dem RAM-Laufwerk (Bank X7)
; Ist die Einstellung an (Geraete-Manager, Taste Q) und gibt es ein
; RAM-Laufwerk, liegt dort eine Kopie :VOL:GSOS95.SCHNELL des Programms
; (Laenge und Datum wie *:System:GSOS95, siehe copy_file). Ihren Pfad
; schreibt GS/OS95 nach *:System:GSOS95.RAMPFAD. Das Startprogramm
; START95 (SYSTEM:START) startet dann die Kopie; beendete Programme kehren
; zu ihr zurueck. Ohne RAM-Laufwerk oder ausgeschaltet: RAMPFAD loeschen.
; ================================================================
QSPREF = NPREF+2046
xf_qs_toggle:
        lda QSPREF
        eor #1
        and #$0001
        sep #$20
        sta QSPREF
        rep #$20
        CALL save_prefs
        JSLF xf_qs_boot
        rtl
xf_qs_on:
        lda QSPREF
        and #$0001
        rtl
; QSST: 0 aus, 1 an + Kopie aktuell, 2 an, aber kein RAM-Laufwerk, 3 Fehler
xf_qs_st:
        LDAL QSST
        rtl

xf_qs_boot:
        lda #0
        STAL QSST
        lda QSPREF
        and #$0001
        bne *+5
        jmp @off
        lda #2
        STAL QSST
        jsr rd_find             ; srcpath = ":VOL"
        bcs *+5
        jmp @off
        ldx #0                  ; dstpath = ":VOL:GSOS95.SCHNELL"
@c:     lda srcpath,x
        sta dstpath,x
        inx
        inx
        cpx #64
        bcc @c
        lda dstpath
        cmp #40
        bcc *+5
        jmp @off
        pha
        lda #qs_name
        jsr x7_kb
        plx
        ldy #0
@a:     lda [LP2],y
        sep #$20
        sta dstpath+2,x
        rep #$20
        inx
        iny
        cpy #15
        bcc @a
        stx dstpath
        lda #qs_orig            ; srcpath = *:System:GSOS95
        ldy #srcpath
        jsr rd_cp
        lda #srcpath
        ldx #RDG1
        jsr rd_gfi
        bcs @err
        lda #dstpath
        ldx #RDG2
        jsr rd_gfi
        bcs @copy
        ldx #24                 ; Datum und Laenge gleich: Kopie aktuell
@k:     LDALX RDG1
        CMPLX RDG2
        bne @del
        inx
        inx
        cpx #32
        bne @k2
        ldx #36
@k2:    cpx #40
        bcc @k
        bra @path
@del:   lda #1
        STAL RDG2
        lda #$2002
        ldx #RDG2
        jsr rd_gsos
@copy:  lda #1
        ldx #0
        JSLF xf_prog_begin
        CALL copy_file
        php
        JSLF xf_prog_end
        plp
        bcs @err
@path:  jsr qs_wpath
        bcs @err
        lda #1
        STAL QSST
        rtl
@err:   lda #3
        STAL QSST
@off:   lda #1                  ; RAMPFAD loeschen: START95 nimmt das Original
        STAL QSDPB
        lda #qs_rp
        STAL QSDPB+2
        jsr lg_bank
        STAL QSDPB+4
        lda #$2002
        ldx #QSDPB
        jsr rd_gsos
        rtl

; dstpath (GS/OS-String) nach *:System:GSOS95.RAMPFAD schreiben, C=1 Fehler
qs_wpath:
        ldx #0                  ; Pfad in diese Bank (Schreibpuffer)
@c:     lda dstpath,x
        STALX QSBUF
        inx
        inx
        cpx #66
        bcc @c
        lda #3                  ; Create (gibt es sie schon: egal)
        STAL QSDPB
        lda #qs_rp
        STAL QSDPB+2
        jsr lg_bank
        STAL QSDPB+4
        lda #$C3
        STAL QSDPB+6
        lda #$06
        STAL QSDPB+8
        lda #$2001
        ldx #QSDPB
        jsr rd_gsos
        lda #qs_rp
        STAL LGOPB+4
        jsr lg_open
        bcs @r
        lda #4                  ; Write ab Anfang, dann EOF = Laenge
        STAL QSWPB
        LDAL LGREF
        STAL QSWPB+2
        STAL QSEPB+2
        lda #QSBUF
        STAL QSWPB+4
        jsr lg_bank
        STAL QSWPB+6
        LDAL QSBUF
        inc a
        inc a
        STAL QSWPB+8
        STAL QSEPB+6
        lda #0
        STAL QSWPB+10
        STAL QSEPB+8
        STAL QSEPB+4
        lda #$2013
        ldx #QSWPB
        jsr rd_gsos
        php
        lda #3                  ; SetEOF
        STAL QSEPB
        lda #$2018
        ldx #QSEPB
        jsr rd_gsos
        jsr lg_close
        plp
@r:     rts

qs_name: .byte ":GSOS95.SCHNELL"
qs_orig: .word 15
         .byte "*:System:GSOS95"
qs_rp:   .word 23
         .byte "*:System:GSOS95.RAMPFAD"
QSBUF:  .res 68
QSDPB:  .res 12
QSWPB:  .res 16
QSEPB:  .res 10
QSST:   .res 2
