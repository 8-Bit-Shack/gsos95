; ================================================================
; GS/OS95 2.1.85: Startpruefung (Bank X9)
; - Merker *:System:GSOS95.LAUF: beim Start angelegt, beim richtigen
;   Beenden (log_ende) geloescht. Steht er beim Start noch da, wurde
;   GS/OS95 nicht richtig beendet -> Fenster (Art 61): S ScanDisk,
;   W letzte funktionierende Einstellungen, A nicht mehr fragen, Esc weiter.
; - Beim richtigen Beenden werden GSOS95.PREFS und GSOS95.NET als
;   *.OK gesichert ("letzte funktionierende Einstellungen").
; ================================================================
RBKIND = 61
RB_W   = 268
RB_H   = 96
RBPREF = NPREF+2002             ; Bit 0: nicht mehr fragen

; beim Start (app.s nach xf_ds_boot)
xf_rb_boot:
        lda #0
        STAL RBUN
        lda #rb_lauf            ; Merker noch da?
        jsr rb_exists
        bcs @mk
        lda #1
        STAL RBUN
@mk:    lda #rb_lauf            ; Merker anlegen (Fehler egal)
        STAL RBCR+2
        jsr x9_bank
        STAL RBCR+4
        lda #3
        STAL RBCR
        lda #$C3
        STAL RBCR+6
        lda #$04
        STAL RBCR+8
        lda #$2001
        ldx #RBCR
        jsr y9_gsos
        LDAL RBUN
        beq @r
        LDAL RBPREF
        and #$0001
        bne @r
        lda #RBKIND
        ldx #RB_W
        ldy #RB_H
        jsr y9_open
@r:     rtl

; beim richtigen Beenden (log_ende)
xf_rb_quit:
        lda #rb_lauf            ; Merker weg
        STAL RBCR+2
        jsr x9_bank
        STAL RBCR+4
        lda #1
        STAL RBCR
        lda #$2002
        ldx #RBCR
        jsr y9_gsos
        lda #rb_pf              ; Einstellungen sichern
        ldx #rb_pfok
        jsr rb_copy
        lda #rb_nf
        ldx #rb_nfok
        jsr rb_copy
        rtl

; C=0 wenn die Datei A (GS/OS-Name in dieser Bank) da ist
rb_exists:
        STAL RBGI+2
        jsr x9_bank
        STAL RBGI+4
        lda #2
        STAL RBGI
        lda #$2006
        ldx #RBGI
        jmp y9_gsos

; Datei A nach X kopieren (bis 2048 Bytes; Fehler: nichts)
rb_copy:
        pha                     ; 2.2.8: die Dateiliste des Players wird ueberschrieben
        lda #0
        STAL MUN
        pla
        STAL RBSRC
        txa
        STAL RBDST
        LDAL RBSRC              ; lesen
        jsr rb_open
        bcc *+5
        jmp @r
        lda #4
        STAL RBRW
        LDAL RBOP+2
        STAL RBRW+2
        lda #RBBUF
        STAL RBRW+4
        jsr x9_bank
        STAL RBRW+6
        lda #2048
        STAL RBRW+8
        lda #0
        STAL RBRW+10
        lda #$2012
        ldx #RBRW
        jsr y9_gsos
        jsr rb_close
        LDAL RBRW+12            ; gelesen
        STAL RBLEN
        beq @r
        LDAL RBDST              ; Ziel anlegen (Typ $06), oeffnen, schreiben
        STAL RBCR+2
        jsr x9_bank
        STAL RBCR+4
        lda #3
        STAL RBCR
        lda #$C3
        STAL RBCR+6
        lda #$06
        STAL RBCR+8
        lda #$2001
        ldx #RBCR
        jsr y9_gsos
        LDAL RBDST
        jsr rb_open
        bcs @r
        lda #4
        STAL RBRW
        LDAL RBOP+2
        STAL RBRW+2
        LDAL RBLEN
        STAL RBRW+8
        lda #$2013
        ldx #RBRW
        jsr y9_gsos
        lda #3                  ; SetEOF = Laenge
        STAL RBRW
        lda #0
        STAL RBRW+4
        LDAL RBLEN
        STAL RBRW+6
        lda #0
        STAL RBRW+8
        lda #$2018
        ldx #RBRW
        jsr y9_gsos
        jsr rb_close
@r:     rts
rb_open:
        STAL RBOP+4
        jsr x9_bank
        STAL RBOP+6
        lda #3
        STAL RBOP
        lda #3                  ; lesen und schreiben
        STAL RBOP+8
        lda #$2010
        ldx #RBOP
        jmp y9_gsos
rb_close:
        lda #1
        STAL RBCL
        LDAL RBOP+2
        STAL RBCL+2
        lda #$2014
        ldx #RBCL
        jmp y9_gsos

; ---------- Fenster ----------
xf_rb_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #RB_W-4
        sta RW
        lda #RB_H-16
        sta RH
        lda #GRAY
        jsr y9_fill
        lda #0
        STAL RBI
@l:     LDAL RBI
        cmp #5
        bcs @r
        jsr u9_clr
        LDAL RBI
        asl
        tax
        LDALX rb_lt
        pha
        LDALX rb_lte
        tax
        pla
        jsr u9_sl
        lda #WX+8
        sta SX
        LDAL RBI
        ldx #12
        CALL gmul
        clc
        adc #WY+20
        sta SY
        LDAL RBI
        bne @b
        lda #BLACK
        bra @c
@b:     lda #NAVY
@c:     CALL setcolor
        jsr u9_draw
        INCL RBI
        bra @l
@r:     rtl
rb_lt:  .addr rb_t0, rb_t1, rb_t2, rb_t3, rb_t4
rb_lte: .addr rb_t0_en, rb_t1_en, rb_t2_en, rb_t3_en, rb_t4_en

xf_rb_click:
        lda #0                  ; Klick auf eine Zeile = ihre Taste
        STAL RBI
@l:     LDAL RBI
        cmp #4
        bcs @r
        inc a
        ldx #12
        CALL gmul
        clc
        adc #WY+19
        sta RY
        lda #WX+4
        sta RX
        lda #RB_W-8
        sta RW
        lda #12
        sta RH
        CALL inrect
        bcs @hit
        INCL RBI
        bra @l
@hit:   LDAL RBI
        asl
        tax
        LDALX rb_ky
        sta KEYC
        jmp xf_rb_key
@r:     rtl
rb_ky:  .word 's', 'w', 'a', $1B

xf_rb_key:
        lda KEYC
        ora #$20
        cmp #'s'
        bne @w
        jsr rb_close_w
        JSLF xf_sd_scan
        rtl
@w:     cmp #'w'
        bne @a
        lda #rb_pfok            ; letzte funktionierende Einstellungen
        ldx #rb_pf
        jsr rb_copy
        lda #rb_nfok
        ldx #rb_nf
        jsr rb_copy
        jsr rb_close_w
        CALL load_prefs
        JSLF xf_net_ld
        JSLF xf_ds_boot
        CALL redraw_all
        rtl
@a:     cmp #'a'
        bne @e
        LDAL RBPREF
        ora #$0001
        sep #$20
        STAL RBPREF
        rep #$20
        CALL save_prefs
        jsr rb_close_w
        rtl
@e:     lda KEYC
        cmp #$1B
        beq @x
        cmp #$0D
        bne @r
@x:     jsr rb_close_w
@r:     rtl
rb_close_w:
        CALL close_win
        CALL redraw_all
        rts

rb_lauf: .word 20
         .byte "*:System:GSOS95.LAUF"
rb_pf:   .word 21
         .byte "*:System:GSOS95.PREFS"
rb_pfok: .word 24
         .byte "*:System:GSOS95.PREFS.OK"
rb_nf:   .word 19
         .byte "*:System:GSOS95.NET"
rb_nfok: .word 22
         .byte "*:System:GSOS95.NET.OK"

RBUN:   .res 2
RBI:    .res 2
RBSRC:  .res 2
RBDST:  .res 2
RBLEN:  .res 2
RBCR:   .res 64
RBGI:   .res 64
RBOP:   .res 16
RBRW:   .res 16
RBCL:   .res 4
RBBUF = MUNM                    ; 2.2.8: Puffer = Dateiliste des MOD-Players (96*32 Bytes); spart 2 KB in Bank X9
