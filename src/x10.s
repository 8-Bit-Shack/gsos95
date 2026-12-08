; ================================================================
; GS/OS95: elfte Codebank (XCODE10, Segment 11 "CODE10"), seit 2.1.95
; Platz fuer Erweiterungen (Player, Schach). Hilfsroutinen uA_/yA_ (x10h.inc).
; Wie X5..X9: Datenbank = Hauptbank, eigene Variablen mit LDAL/STAL.
; ================================================================
        .segment "XCODE10"
FARMODE .set 10

x10_bank:
        phk
        phk
        pla
        and #$00FF
        rts

; Probe fuer Tests: A + 1 (zeigt, dass Bank X10 geladen und erreichbar ist)
xf_x10_ping:
        inc a
        rtl

; ---------- 2.1.95: Schach - Remisregeln und Eroeffnungsbuch ----------
; Daten der Engine liegen in Bank X8 (SCB.., SCMN, SCML): LDAL/LDALX ueber
; die Bankgrenze (beim Laden eingetragen).
SC_RN  = 256                    ; Halbzuege mit Schluessel/Zaehler
; nach einem Zug (und bei neuer/geladener Partie): A = 1 unumkehrbar
; (Bauernzug, Schlag). Schluessel der Stellung und 50-Zuege-Zaehler fuer
; Halbzug SCMN ablegen. -> A = 0 weiter, 1 Remis 50 Zuege, 2 Remis Wiederholung
xf_sc_after:
        STAL QSRIRR
        LDAL SCMN
        cmp #SC_RN
        bcc *+5
        lda #SC_RN-1
        STAL QSRI
        lda #0                  ; Schluessel: SCB..SCEP (134 Bytes) rollen/xor
        STAL QSRH
        ldx #0
@h:     LDAL QSRH
        asl
        adc #0
        EORLX SCB
        STAL QSRH
        inx
        inx
        cpx #134
        bcc @h
        LDAL QSRI
        asl
        tax
        LDAL QSRH
        STALX QSRHT
        LDAL QSRIRR              ; Zaehler
        bne @z
        LDAL QSRI
        beq @z
        dec a
        asl
        tax
        LDALX QSRCT
        inc a
        bra @c
@z:     lda #0
@c:     pha
        LDAL QSRI
        asl
        tax
        pla
        STALX QSRCT
        STAL QSRC
        cmp #100
        bcc @w
        lda #1
        rtl
@w:     lda #0                  ; gleiche Stellungen seit dem letzten
        STAL QSRN                ; unumkehrbaren Zug (gleiche Seite am Zug)
        LDAL QSRI
        sec
        SBCL QSRC
        STAL QSRLO
        LDAL QSRI
@k:     sec
        sbc #2
        bmi @e
        CMPL QSRLO
        bcc @e
        STAL QSRK
        asl
        tax
        LDALX QSRHT
        CMPL QSRH
        bne @n
        INCL QSRN
@n:     LDAL QSRK
        bra @k
@e:     LDAL QSRN
        cmp #2
        bcc @no
        lda #2
        rtl
@no:    lda #0
        rtl
; Buchzug fuer die Stellung nach den Zuegen SCML[0..SCMN-1]:
; A = von | nach << 8, $FFFF = keiner
xf_sc_book:
        LDAL SCMN
        cmp #16
        bcc *+6
        lda #$FFFF
        rtl
        lda #0
        STAL QSRN                ; Kandidaten
        ldx #0                  ; X = Lage im Buch
@ln:    LDALX sc_book
        and #$00FF
        cmp #$FF
        bne *+5
        jmp @pick
        lda #0
        STAL QSRK                ; Halbzug k
@cmp:   LDAL QSRK
        CMPL SCMN
        bcs @hit
        LDALX sc_book           ; Zeile schon zu Ende?
        and #$00FF
        cmp #$FF
        beq @skip
        phx                     ; gespielter Halbzug k
        LDAL QSRK
        asl
        tax
        LDALX SCML
        STAL QSRH
        plx
        LDALX sc_book           ; Buchzug k = von | nach << 8
        CMPL QSRH
        bne @skip
        inx
        inx
        INCL QSRK
        bra @cmp
@hit:   LDALX sc_book           ; naechster Buchzug vorhanden?
        and #$00FF
        cmp #$FF
        beq @skip
        LDAL QSRN
        cmp #16
        bcs @skip
        txa                     ; Lage merken
        pha
        LDAL QSRN
        asl
        tax
        pla
        STALX QSRCD
        tax
        INCL QSRN
@skip:  LDALX sc_book           ; bis zum Zeilenende
        and #$00FF
        inx
        cmp #$FF
        bne @skip
        jmp @ln
@pick:  LDAL QSRN
        bne *+6
        lda #$FFFF
        rtl
        LDAL QSRN                ; zufaellig unter den Kandidaten
        jsr yA_rndn
        asl
        tax
        LDALX QSRCD
        tax
        LDALX sc_book
        rtl
QSRIRR:  .res 2
QSRI:    .res 2
QSRH:    .res 2
QSRC:    .res 2
QSRN:    .res 2
QSRLO:   .res 2
QSRK:    .res 2
QSRCD:   .res 32
QSRHT:   .res 2*SC_RN
QSRCT:   .res 2*SC_RN
        .include "scbook.inc"

; ---------- 2.1.95: Zufallswiedergabe ohne Wiederholung ----------
; Liste des Players (Bank X9): MUN Eintraege, MUTY je 2 = MOD, MUCUR aktuell
xf_mu_shr:
        jsr qm_clr
        rtl
qm_clr: ldx #MU_MAX-1
        lda #0
        sep #$20
@l:     STALX QMPL
        dex
        bpl @l
        rep #$20
        rts
; -> A = Nummer eines noch nicht gespielten Moduls ($FFFF: keins)
xf_mu_shuf:
        LDAL MUCUR              ; das laufende Stueck gilt als gespielt
        cmp #MU_MAX
        bcs @c
        tax
        lda #1
        sep #$20
        STALX QMPL
        rep #$20
@c:     jsr qm_cnt
        bne @p
        jsr qm_clr              ; alle durch: neu mischen
        jsr qm_cnt
        bne @p
        LDAL MUCUR              ; nur das aktuelle Stueck
        rtl
@p:     jsr yA_rndn             ; 0 .. Anzahl-1
        STAL QMK
        ldx #0
@f:     jsr qm_ok
        bcc @n
        LDAL QMK
        beq @hit
        dec a
        STAL QMK
@n:     inx
        cpx #MU_MAX
        bcc @f
        lda #$FFFF
        rtl
@hit:   lda #1
        sep #$20
        STALX QMPL
        rep #$20
        txa
        rtl
; Anzahl der Kandidaten -> A (Z=1: keine)
qm_cnt: lda #0
        STAL QMK
        ldx #0
@l:     jsr qm_ok
        bcc @n
        INCL QMK
@n:     inx
        cpx #MU_MAX
        bcc @l
        LDAL QMK
        rts
; Eintrag X: MOD, noch nicht gespielt, nicht das aktuelle? C=1
qm_ok:  txa
        CMPL MUN
        bcs @no
        CMPL MUCUR
        beq @no
        LDALX QMPL
        and #$00FF
        bne @no
        phx
        txa
        asl
        tax
        LDALX MUTY
        plx
        cmp #2
        bne @no
        sec
        rts
@no:    clc
        rts
QMK:    .res 2
MUX4:   .res 4
QMPL:   .res MU_MAX+1

        .include "cv.inc"
        .include "qm.inc"
        .include "qk.inc"
        .include "mufd.inc"             ; 2.1.98: Wiedergabe-Teile
        .include "msn.inc"
        .include "mft.inc"              ; 2.2.2: Dateien im Messenger              ; 2.1.98: GS Messenger               ; 2.1.97: Startmenue-Symbole               ; 2.1.97: Task-Manager aus X8
        .include "asrv.inc"             ; 2.2.2: aus X8 (Platz fuer den Defragmentierer)
        .include "x10h.inc"
        .include "x10str.inc"

FARMODE .set 0
        .segment "CODE"
