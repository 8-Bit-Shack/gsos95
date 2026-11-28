; ================================================================
; GS/OS95: Notizzettel (Fensterart 38), Bank X6
; Ein gelber Zettel rechts oben. Tippen schreibt, Return neue Zeile,
; Loeschtaste nimmt das letzte Zeichen weg, Esc speichert und schliesst.
; Der Text bleibt in *:SYSTEM:GSOS95.NOTIZ (gespeichert bei Return, Esc
; und jede Minute nach Aenderungen).
; ================================================================
NZKIND = 38
NZ_W   = 180
NZ_H   = 124
NZ_MAX = 400                    ; Zeichen
NZ_CPL = 30                     ; Zeichen je Zeile
NZ_VL  = 10                     ; sichtbare Zeilen

xf_nz_open:
        LDAL NZLD
        bne @o
        jsr nz_load
@o:     lda #136
        STAL X6PX
        lda #12
        STAL X6PY
        lda #NZKIND
        ldx #NZ_W
        ldy #NZ_H
        jsr x6_open
        lda #$FFFF
        STAL X6PX
        STAL X6PY
        rtl

nz_title:
        lda #nz_ttl
        ldx #nz_ttl_en
        jmp t6_sl

nz_path:
        lda #NZPATH
        STAL X6FP
        lda #NZB
        STAL X6FB
        rts
nz_load:
        lda #1
        STAL NZLD
        jsr nz_path
        lda #NZ_MAX
        STAL X6FL
        jsr x6_fload
        lda #0
        bcs @e
        LDAL X6FL
@e:     STAL NZN
        rts
nz_save:
        LDAL NZDY
        beq @r
        lda #0
        STAL NZDY
        jsr nz_path
        LDAL NZN
        STAL X6FL
        jsr x6_fsave
@r:     rts
nz_tick:
        jmp nz_save

; ---------- Zeichnen ----------
nz_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #NZ_W-4
        sta RW
        lda #NZ_H-16
        sta RH
        lda #YELLOW
        jsr x6_fill
        lda #0                  ; Zeilen zaehlen
        STAL NZDRW
        jsr nz_lines
        LDAL NZLN               ; erste sichtbare Zeile
        sec
        sbc #NZ_VL
        bpl @f
        lda #0
@f:     STAL NZFST
        lda #1
        STAL NZDRW
        jmp nz_lines
; Text durchgehen: Zeilen in NZLN zaehlen, bei NZDRW zeichnen
nz_lines:
        lda #0
        STAL NZLN
        STAL NZI
        jsr t6_clr
@l:     LDAL NZI
        CMPL NZN
        bcs @end
        tax
        INCL NZI                ; (veraendert A)
        LDALX NZB
        and #$00FF
        cmp #13
        beq @nl
        jsr t6_ch
        LDAL T6
        and #$00FF
        cmp #NZ_CPL
        bcc @l
@nl:    jsr nz_line
        INCL NZLN
        jsr t6_clr
        bra @l
@end:   lda #'_'                ; Schreibmarke
        jsr t6_ch
        jsr nz_line
        INCL NZLN
        rts
; Zeile T6 an Platz NZLN - NZFST zeichnen (wenn sichtbar und NZDRW)
nz_line:
        LDAL NZDRW
        beq @r
        LDAL NZLN
        sec
        SBCL NZFST
        bmi @r
        cmp #NZ_VL+1
        bcs @r
        ldx #10
        CALL gmul
        clc
        adc #WY+16
        sta SY
        lda #WX+5
        sta SX
        lda #BLACK
        CALL setcolor
        jsr t6_draw
@r:     rts

nz_click:
        rts

; ---------- Tasten ----------
nz_key: lda KEYC
        cmp #$1B
        bne @k1
        lda #1
        STAL NZDY
        jsr nz_save
        CALL close_win
        rts
@k1:    cmp #$7F                ; loeschen
        beq @bs
        cmp #$08
        bne @k2
@bs:    LDAL NZN
        beq @r
        dec a
        STAL NZN
        bra @ch
@k2:    cmp #$0D
        beq @ins
        cmp #' '
        bcc @r
        cmp #$87
        bcs @r
        cmp #$7F
        bcc @ins
        cmp #$80
        bcc @r
@ins:   pha
        LDAL NZN
        cmp #NZ_MAX
        bcc @ok
        pla
        rts
@ok:    tax
        pla
        pha
        sep #$20
        STALX NZB
        rep #$20
        INCL NZN
        pla
        cmp #$0D
        bne @ch
        lda #1
        STAL NZDY
        jsr nz_save
        bra @rd
@ch:    lda #1
        STAL NZDY
@rd:    CALL redraw_win
@r:     rts

NZPATH: .word 21
        .byte "*:SYSTEM:GSOS95.NOTIZ"
NZLD:   .res 2
NZDY:   .res 2
NZN:    .res 2
NZI:    .res 2
NZLN:   .res 2
NZFST:  .res 2
NZDRW:  .res 2
NZB:    .res NZ_MAX+2
