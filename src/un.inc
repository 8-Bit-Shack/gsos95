; ================================================================
; GS/OS95 2.1.84: Rueckgaengig im Explorer (Strg-Z), Bank X5
; Umbenennen, Verschieben auf demselben Laufwerk und Loeschen in den
; Papierkorb laufen ueber ChangePath (finder.s). Danach merkt xf_un_rec
; Quelle und Ziel; Aufrufe innerhalb einer Sekunde gehoeren zu einem
; Vorgang (Mehrfachauswahl, bis 8). Strg-Z benennt sie rueckwaerts zurueck.
; ================================================================
UN_MAX = 8
UN_PL  = 96                     ; Laenge + bis 94 Zeichen je Pfad

; nach erfolgreichem ChangePath: chpath_pb+2 = Quelle, +6 = Ziel (Hauptbank)
xf_un_rec:
        pha                     ; GetTick
        pha
        TOOL $2503
        pla
        STAL UNT
        pla
        LDAL UNT                ; mehr als 1 s seit dem letzten: neuer Vorgang
        sec
        SBCL UNTK
        cmp #60
        bcc @g
        lda #0
        STAL UNN
@g:     LDAL UNT
        STAL UNTK
        LDAL UNN
        cmp #UN_MAX
        bcs @r
        lda chpath_pb+2
        ldx #0
        jsr un_cp
        bcs @r
        lda chpath_pb+6
        ldx #1
        jsr un_cp
        bcs @r
        INCL UNN
@r:     rtl
; GS/OS-String A (Hauptbank) nach Eintrag UNN, Teil X (0 Quelle, 1 Ziel)
un_cp:  sta PSRC
        lda MYBANK
        and #$00FF
        sta PSRC+2
        lda [PSRC]
        cmp #UN_PL-2
        bcc @ok
        sec
        rts
@ok:    LDAL UNN                ; Lage = (UNN * 2 + X) * UN_PL
        asl
        STAL UNT
        txa
        clc
        ADCL UNT
        ldx #UN_PL
        CALL gmul
        tax
        ldy #0
@c:     lda [PSRC],y
        STALX UNB
        inx
        inx
        iny
        iny
        cpy #UN_PL
        bcc @c
        clc
        rts

; Strg-Z: letzten Vorgang rueckwaerts zuruecknehmen
xf_un_do:
        LDAL UNN
        bne @l
        rtl
@l:     LDAL UNN
        beq @e
        dec a
        STAL UNN
        asl                     ; Ziel -> Quelle
        STAL UNT
        inc a
        ldx #UN_PL
        CALL gmul
        clc
        adc #UNB
        STAL UNPB+2
        LDAL UNT
        ldx #UN_PL
        CALL gmul
        clc
        adc #UNB
        STAL UNPB+6
        jsr x6_bank4
        STAL UNPB+4
        STAL UNPB+8
        lda #2
        STAL UNPB
        lda #$2004
        ldx #UNPB
        jsr x6_gsos
        bra @l
@e:     stz VOLOK
        CALL reload_view
        CALL redraw_all
        rtl

UNN:    .res 2
UNT:    .res 2
UNTK:   .res 2
UNPB:   .res 10
UNB:    .res UN_MAX*2*UN_PL
