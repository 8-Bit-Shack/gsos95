; ================================================================
; GS/OS95: zehnte Codebank (XCODE9, Segment 10 "CODE9"), seit 2.1.85
; Enthaelt: Hilfeseite about:keys, Kartenspiele (fc, hc, sp), Flipper (pb)
; und die Neuerungen ab 2.1.85. Hilfsroutinen u9_/y9_ (x9h.inc).
; Wie X5..X8: Datenbank = Hauptbank, eigene Variablen mit LDAL/STAL ...
; ================================================================
        .segment "XCODE9"
FARMODE .set 9

x9_bank:
        phk
        phk
        pla
        and #$00FF
        rts

; ---------- Hilfeseite Tastenkuerzel (about:keys) ----------
xf_keys_ptr:    lda #w_keys
        ldx LANG
        beq :+
        lda #w_keys_en
:       sta PDST
        jsr x9_bank
        sta PDST+2
        rtl
        .include "keyhtml.inc"

        .include "x9h.inc"
        .include "x9str.inc"

; ---------- Spiele aus X5 (Fensterarten X5K0+0, +5, +6, +7) ----------
x9g_dt: .addr fc_draw, x9_rts, x9_rts, x9_rts, x9_rts, hc_draw, x9_rts, sp_draw
x9g_ct: .addr fc_click, x9_rts, x9_rts, x9_rts, x9_rts, hc_click, x9_rts, sp_click
x9g_kt: .addr fc_key, x9_rts, x9_rts, x9_rts, x9_rts, hh_key, x9_rts, sp_key
x9g_tt: .addr fc_title, x9_rts, x9_rts, x9_rts, x9_rts, hh_title, x9_rts, sp_title
x9g_ix: lda WIN
        sec
        sbc #X5K0
        asl
        tax
        rts
xf_x9g_draw:
        jsr x9g_ix
        jsr (x9g_dt,x)
        rtl
xf_x9g_click:
        jsr x9g_ix
        jsr (x9g_ct,x)
        rtl
xf_x9g_key:
        pha
        jsr x9g_ix
        pla
        jsr (x9g_kt,x)
        rtl
xf_x9g_title:
        jsr u9_clr
        jsr x9g_ix
        jsr (x9g_tt,x)
        jsr u9_draw
        rtl
x9_rts: rts
        .include "fc.inc"
        .include "hc.inc"
        .include "sp.inc"
        .include "rb.inc"
        .include "mu.inc"
        .include "mm.inc"               ; 2.1.89: Mini-Player

FARMODE .set 0
        .segment "CODE"
