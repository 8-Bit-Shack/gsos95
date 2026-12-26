; ================================================================
; GS/OS95 2.4.4: Oberflaeche, Bank X12
; ================================================================
; ---------- kleines Symbol je Fensterart (Titelleiste, Taskleisten-Knopf) ----------
; A = Symbol (9 x 9) der geladenen Fensterart WIN oder 0 (Dialoge: keins)
ui_kicon:
        ldx #0
@l:     LDALX ui_ktab
        beq @def
        cmp WIN
        beq @f
        inx
        inx
        inx
        inx
        bra @l
@f:     LDALX ui_ktab+2
        rts
@def:   lda WIN                 ; alle uebrigen Programmfenster ab 23: Programmsymbol
        cmp #23
        bcs *+6
        lda #0
        rts
        lda #i_mprg
        rts
ui_ktab:
        .word 1, i_tfold, 4, i_tfold, 2, i_tfold, 3, i_medit, 5, i_qset, 6, i_qset
        .word 20, i_qmine, 21, i_qweb
        .word 23, i_mcd, 24, i_mcalc, 26, i_mpaint, 28, i_medit, 30, i_mdos, 39, i_qterm
        .word 57, i_mnote, 62, i_mnote, 60, i_qset, 65, i_mchat, 66, i_mchat, 68, i_mnet
        .word 69, $FFFF          ; Tipp des Tages: Dialog
        .word 0
; Titelleiste: Symbol links, liefert die x-Lage des Titels
xf_ui_ticon:
        jsr ui_kicon
        beq @no
        cmp #$FFFF
        beq @no
        sta SPR
        lda #WX+5
        sta SX
        lda #WY+5
        sta SY
        CALL blit4
        lda #WX+17
        rtl
@no:    lda #WX+6
        rtl
; Taskleisten-Knopf: Symbol bei SX, der Titel rueckt nach rechts
xf_ui_tbicon:
        lda TBWV                ; (schmale Knoepfe: nur Text)
        cmp #34
        bcc @r
        jsr ui_kicon
        beq @r
        cmp #$FFFF
        beq @r
        sta SPR
        dec SX
        lda RY
        inc a
        sta SY
        CALL blit4
        lda SX
        clc
        adc #11
        sta SX
@r:     rtl

; ---------- Explorer: Menueleiste - Kennbuchstaben, drei Knoepfe (Ansicht, Loeschen, Eigenschaften) ----------
UI_BX = WX+WW-104               ; drei Knoepfe je 13 breit, Abstand 14, links vom Aufwaerts-Knopf
; nach den Menuenamen (draw_menubar): Unterstriche und Knoepfe
xf_ui_mbar:
        lda #BLACK
        CALL setcolor
        lda #1
        sta RH
        lda #MBY+9
        sta RY
        ldx #0
@u:     phx
        lda MBXT,x
        clc
        adc #3
        sta RX
        txa
        lsr
        ldy LANG
        beq *+6
        clc
        adc #4
        tay
        tyx
        LDALX ui_mbw
        and #$00FF
        beq @nu
        sta RW
        CALL fillrect
@nu:    plx
        inx
        inx
        cpx #8
        bcc @u
        lda CW
        cmp #228
        bcs *+3
        rtl
        CALL anc_r
        lda #0
        STAL UIK
@b:     jsr ui_brect
        lda #GRAY
        CALL setcolor
        CALL fillrect
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        CALL bevel
        lda #BLACK
        CALL setcolor
        LDAL UIK
        asl
        tax
        jsr (ui_gl,x)
        LDAL UIK
        inc a
        STAL UIK
        cmp #3
        bcc @b
        CALL anc_end
        rtl
ui_mbw: .byte 4, 4, 4, 0        ; Datei, Bearbeiten, Ansicht, ?
        .byte 4, 4, 5, 4        ; File, Edit, View, Help
ui_gl:  .addr ui_g_view, ui_g_del, ui_g_prop
; Flaeche des Knopfs UIK -> RX..RH
ui_brect:
        LDAL UIK
        asl
        STAL UIT
        asl
        asl
        asl
        sec
        SBCL UIT                ; * 14
        clc
        adc #UI_BX
        sta RX
        STAL UIX
        lda #MBY
        sta RY
        lda #13
        sta RW
        lda #10
        sta RH
        rts
; ein Strich: X = dx, Y = dy (vom Knopf aus), A = Breite * 256 + Hoehe
ui_bar: pha
        and #$00FF
        sta RH
        pla
        xba
        and #$00FF
        sta RW
        txa
        clc
        ADCL UIX
        sta RX
        tya
        clc
        adc #MBY
        sta RY
        CALL fillrect
        rts
; Ansicht: zeigt, wohin der Klick wechselt (Liste: drei Zeilen; Symbole: vier Kaestchen)
ui_g_view:
        lda VIEWM
        bne @ic
        ldx #3
        ldy #2
        lda #$0701
        jsr ui_bar
        ldx #3
        ldy #4
        lda #$0701
        jsr ui_bar
        ldx #3
        ldy #6
        lda #$0701
        jmp ui_bar
@ic:    ldx #3
        ldy #2
        lda #$0303
        jsr ui_bar
        ldx #7
        ldy #2
        lda #$0303
        jsr ui_bar
        ldx #3
        ldy #6
        lda #$0302
        jsr ui_bar
        ldx #7
        ldy #6
        lda #$0302
        jmp ui_bar
; Loeschen: Kreuz
ui_g_del:
        lda #0
        STAL UIT
@l:     LDAL UIT                ; zwei Schraegen, je zwei Punkte breit
        clc
        adc #3
        tax
        LDAL UIT
        clc
        adc #2
        tay
        lda #$0201
        jsr ui_bar
        lda #8
        sec
        SBCL UIT
        tax
        LDAL UIT
        clc
        adc #2
        tay
        lda #$0201
        jsr ui_bar
        LDAL UIT
        inc a
        STAL UIT
        cmp #6
        bcc @l
        rts
; Eigenschaften: i
ui_g_prop:
        ldx #6
        ldy #2
        lda #$0201
        jsr ui_bar
        ldx #5
        ldy #4
        lda #$0301
        jsr ui_bar
        ldx #6
        ldy #5
        lda #$0202
        jsr ui_bar
        ldx #5
        ldy #7
        lda #$0401
        jmp ui_bar
; Klick in der Menuezeile (aus menubar_click): C=1 = ein Knopf, Aktion ausgefuehrt
xf_ui_mclick:
        lda CW
        cmp #228
        bcs *+4
        clc
        rtl
        CALL anc_r
        lda #0
        STAL UIK
@b:     jsr ui_brect
        CALL inrect
        bcs @hit
        LDAL UIK
        inc a
        STAL UIK
        cmp #3
        bcc @b
        CALL anc_end
        clc
        rtl
@hit:   CALL anc_end
        LDAL UIK
        bne @n1
        lda #16                 ; Details
        ldx VIEWM
        beq @go
        lda #15                 ; grosse Symbole
        bra @go
@n1:    cmp #1
        bne @n2
        lda #3                  ; Loeschen
        bra @go
@n2:    lda #4                  ; Eigenschaften
@go:    CALL do_action
        sec
        rtl
UIK:    .res 2
UIT:    .res 2
UIX:    .res 2
; ---------- Explorer: Statuszeile - Anzahl, dahinter die Groesse der Auswahl ----------
xf_ui_stat:
        CALL anc_b
        lda #WX+6               ; Zeile leeren (ohne den Griff rechts)
        sta RX
        lda #WY+WH-15
        sta RY
        lda CW
        sec
        sbc #32
        sta RW
        lda #10
        sta RH
        lda #GRAY
        CALL setcolor
        CALL fillrect
        lda #BLACK
        CALL setcolor
        lda #WX+8
        sta SX
        lda #WY+WH-14
        sta SY
        lda COUNT
        CALL drawnum
        lda COUNT
        cmp #MAXENT
        bcc @np
        lda #'+'                ; Ordner hat mehr Eintraege als darstellbar
        CALL putch
@np:    lda #t_objsuf
        ldx LANG
        beq *+5
        lda #t_objsuf_en
        sta SPR
        CALL blit1
        lda #0                  ; Groesse der Auswahl
        STAL USZ
        STAL USZ+2
        STAL USN
        lda MSELN
        bne @ms
        lda SEL2
        bmi @pr
        cmp COUNT
        bcs @pr
        jsr us_add
        bra @pr
@ms:    lda #0
        STAL UIK
@ml:    LDAL UIK
        cmp COUNT
        bcs @pr
        CALL is_sel
        bcc @mn
        LDAL UIK
        jsr us_add
@mn:    LDAL UIK
        inc a
        STAL UIK
        bra @ml
@pr:    LDAL USN
        bne *+5
        jmp @e
        jsr uC_clr
        lda #sx_sel
        ldx #sx_sel_en
        jsr uC_sl
        LDAL USZ+2              ; unter 1024 Bytes genau, sonst in KB (aufgerundet)
        bne @kb
        LDAL USZ
        cmp #1024
        bcs @kb
        ldx #1
        jsr uC_num
        lda #sx_by
        ldx #sx_by_en
        jsr uC_sl
        bra @dr
@kb:    LDAL USZ
        clc
        adc #1023
        STAL USZ
        LDAL USZ+2
        adc #0
        STAL USZ+2
        cmp #$0400              ; ab 64 MB: Anschlag
        bcc *+5
        lda #$03FF
        asl
        asl
        asl
        asl
        asl
        asl
        STAL UIT
        LDAL USZ
        xba
        and #$00FF
        lsr
        lsr
        ORAL UIT
        ldx #1
        jsr uC_num
        lda #sx_kb
        ldx #sx_kb_en
        jsr uC_sl
@dr:    lda #WX+96
        sta SX
        lda #WY+WH-14
        sta SY
        lda CW                  ; nicht ueber den Rand
        clc
        adc #WX-28
        clc
        adc DXO
        sta CLIPR
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        lda #320
        sta CLIPR
@e:     CALL anc_end
        rtl
; Eintrag A zur Summe
us_add: CALL entep
        lda [EP]
        cmp #$000F              ; Ordner und Laufwerke zaehlen nicht
        beq @r
        cmp #$0100
        bcs @r
        ldy #E_EOF
        lda [EP],y
        clc
        ADCL USZ
        STAL USZ
        ldy #E_EOF+2
        lda [EP],y
        ADCL USZ+2
        STAL USZ+2
        lda #1
        STAL USN
@r:     rts
USZ:    .res 4
USN:    .res 2
; aus sel_change (Auswahl gewechselt): Statuszeile nachziehen, wenn sie ganz im Bild liegt
xf_ui_stat2:
        lda DYO
        clc
        adc CH
        clc
        adc #WY
        cmp #187
        bcs @r
        JSLF xf_ui_stat
@r:     rtl

; Maus ueber einem der drei Knoepfe der Menuezeile? A = 1..3, sonst 0 (fuer das Hinweisschild)
xf_ui_mhot:
        lda CW
        cmp #228
        bcc @no
        CALL anc_r
        lda #0
        STAL UIK
@b:     jsr ui_brect
        CALL inrect
        bcs @hit
        LDAL UIK
        inc a
        STAL UIK
        cmp #3
        bcc @b
        CALL anc_end
@no:    lda #0
        rtl
@hit:   CALL anc_end
        LDAL UIK
        inc a
        rtl

; ---------- Apfel-Tab: Auswahlleiste der Fenster ----------
; Solange die Apfeltaste gehalten wird, steht eine Leiste mit den Symbolen aller Fenster in der
; Bildmitte; jedes weitere Tab waehlt das naechste, Loslassen holt es nach vorn, Esc bricht ab.
SW_CW = 18                      ; Breite je Fenster
SW_Y  = 70
xf_ui_swi:
        lda NWIN
        cmp #11
        bcc *+5
        lda #10
        STAL SWN
        lda #0
        STAL SWS
        CALL win_save
        CALL org0
        CALL clip_full
        LDAL SWN                ; Kasten: Breite = n * 18 + 12, mindestens 140
        asl
        STAL UIT
        asl
        asl
        asl
        clc
        ADCL UIT
        clc
        adc #12
        cmp #140
        bcs *+5
        lda #140
        STAL SWW
        lda #320
        sec
        SBCL SWW
        lsr
        STAL SWX
@dr:    jsr sw_draw
@ev:    pea $0000
        pea $FFFF
        pea $0000
        lda EVPTR
        pha
        TOOL $0A06              ; GetNextEvent
        CALL bz_ok
        pla
        lda EVREC+14            ; Apfeltaste los: uebernehmen
        and #$0100
        beq @ok
        lda EVREC
        cmp #3
        beq @ky
        cmp #5                  ; (Tastenwiederholung)
        bne @ev
@ky:    lda EVREC+2
        and #$007F
        cmp #$1B
        beq @esc
        cmp #$09
        bne @ev
        LDAL SWS
        inc a
        CMPL SWN
        bcc *+5
        lda #0
        STAL SWS
        bra @dr
@esc:   jsr sw_end
        CALL redraw_all
        rtl
@ok:    jsr sw_end
        LDAL SWS
        pha
        CALL win_unmin
        pla
        CALL win_front
        CALL redraw_all
        rtl
sw_end: lda NWIN
        dec a
        CALL win_load
        CALL orgr
        rts
sw_draw:
        stz DXO
        stz DYO
        LDAL SWX
        sta RX
        lda #SW_Y
        sta RY
        LDAL SWW
        sta RW
        lda #40
        sta RH
        lda #GRAY
        CALL setcolor
        CALL fillrect
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        CALL bevel
        lda #0
        STAL SWI
@l:     LDAL SWI
        CMPL SWN
        bcc *+5
        jmp @tt
        CALL win_load
        stz DXO
        stz DYO
        LDAL SWI                ; Zelle: x = SWX + 6 + i * 18
        asl
        STAL UIT
        asl
        asl
        asl
        clc
        ADCL UIT
        clc
        ADCL SWX
        clc
        adc #6
        STAL SWCX
        LDAL SWI
        CMPL SWS
        bne @ni
        LDAL SWCX               ; gewaehlt: Rahmen in der Titelfarbe
        sta RX
        lda #SW_Y+5
        sta RY
        lda #SW_CW-2
        sta RW
        lda #15
        sta RH
        lda #NAVY
        sta C1
        sta C2
        CALL bevel
@ni:    jsr ui_kicon
        beq @gen
        cmp #$FFFF
        bne @ic
@gen:   lda #i_mprg
@ic:    sta SPR
        LDAL SWCX
        clc
        adc #4
        sta SX
        lda #SW_Y+8
        sta SY
        CALL blit4
        LDAL SWI
        inc a
        STAL SWI
        jmp @l
@tt:    LDAL SWX                ; Titel des gewaehlten Fensters im eingelassenen Feld
        clc
        adc #6
        sta RX
        lda #SW_Y+24
        sta RY
        LDAL SWW
        sec
        sbc #12
        sta RW
        lda #12
        sta RH
        lda #DKGRAY
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        LDAL SWS
        CALL win_load
        stz DXO
        stz DYO
        LDAL SWX
        clc
        ADCL SWW
        sec
        sbc #10
        sta CLIPR
        LDAL SWX
        clc
        adc #10
        sta SX
        lda #SW_Y+26
        sta SY
        lda #BLACK
        CALL setcolor
        CALL draw_title
        lda #320
        sta CLIPR
        rts
SWN:    .res 2
SWS:    .res 2
SWW:    .res 2
SWX:    .res 2
SWI:    .res 2
SWCX:   .res 2

; ---------- Sprechblase ueber dem Infobereich ----------
; xf_ui_balmu: nach dem Wechsel zum naechsten Stueck (Jukebox / Zufall), wenn das Musikfenster
; nicht vorn ist: Name des Stuecks, vier Sekunden lang. xf_ui_tick (jede Runde) nimmt sie weg.
BL_Y = 172                      ; ueber der Taskleiste; redraw_rect malt das Schild mit in den Puffer (xf_ui_blbuf)
BL_H = 13
xf_ui_balmu:
        LDAL MUON
        beq @r
        lda MENU
        ora DROP
        ora NDAWAS
        bne @r
        lda NWIN
        beq @go
        lda WIN
        cmp #57                 ; Musikfenster vorn: dort steht der Name schon
        beq @r
@go:    jsr uC_clr
        lda #bl_mu
        ldx #bl_mu_en
        jsr uC_sl
        LDAL MUPATH             ; letzter Namensteil des Pfads
        tax
        STAL BLT+4
@f:     txa
        beq @cp
        dex
        LDALX MUPATH+2
        and #$00FF
        cmp #':'
        bne @f
        inx
@cp:    txa
        CMPL BLT+4
        bcs @sh
        LDALX MUPATH+2
        phx
        jsr uC_ch
        plx
        inx
        bra @cp
@sh:    jsr bl_show
@r:     rtl
; Text in CUBT als Blase zeigen
bl_show:
        ldx #100                ; 2.4.12: Text merken - wird das Schild uebermalt, zeichnet bl_keep es neu
@cp:    LDALX CUBT
        STALX BLTXT
        dex
        dex
        bpl @cp
        LDAL BLON
        beq *+5
        jsr bl_hide
        jsr uC_wid
        clc
        adc #10
        cmp #200
        bcc *+5
        lda #200
        STAL BLW
        lda #316
        sec
        SBCL BLW
        STAL BLX
        jsr bl_paint
        lda #1
        STAL BLON
        pha
        pha
        TOOL $2503              ; GetTick
        pla
        STAL BLT
        pla
        rts
BLTXT:  .res 104
BLSV:   .res 104
; Liegt etwas ueber dem Schild (ein Fenster hat neu gezeichnet)? Dann noch einmal malen.
; Geprueft wird ein Punkt oben links im Schild (muss gelb sein).
bl_keep:
        LDAL BLON
        bne *+3
        rts
        LDAL BLX
        inc a
        inc a
        lsr
        clc
        adc #(BL_Y+2)*160
        tax
        lda f:$E12000,x
        and #$00FF
        cmp #YELLOW*17
        bne *+3
        rts
        ldx #100
@s:     LDALX CUBT
        STALX BLSV
        LDALX BLTXT
        STALX CUBT
        dex
        dex
        bpl @s
        jsr bl_paint
        ldx #100
@r:     LDALX BLSV
        STALX CUBT
        dex
        dex
        bpl @r
        rts
; aus redraw_rect (windows.s), nach dem Aufbau im Puffer und vor dem Kopieren auf den
; Schirm: das Schild liegt immer zuoberst - ohne Flackern, weil es mit kopiert wird
xf_ui_blbuf:
        LDAL BLON
        bne *+3
        rtl
        ldx #100
@s:     LDALX CUBT
        STALX BLSV
        LDALX BLTXT
        STALX CUBT
        dex
        dex
        bpl @s
        CALL org0
        jsr bl_pnt2             ; (ohne clip_full: der Ausschnitt des Neuaufbaus gilt weiter)
        ldx #100
@r:     LDALX BLSV
        STALX CUBT
        dex
        dex
        bpl @r
        rtl
bl_paint:
        CALL org0
        CALL clip_full
bl_pnt2:
        LDAL BLX
        sta RX
        lda #BL_Y
        sta RY
        LDAL BLW
        sta RW
        lda #BL_H
        sta RH
        lda #YELLOW
        CALL setcolor
        CALL fillrect
        lda #BLACK
        sta C1
        sta C2
        CALL bevel
        LDAL BLX
        clc
        ADCL BLW
        sec
        sbc #4
        sta CLIPR
        LDAL BLX
        clc
        adc #5
        sta SX
        lda #BL_Y+3
        sta SY
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        lda #320
        sta CLIPR
        CALL orgr
        rts
bl_hide:
        lda #0
        STAL BLON
        LDAL BLX
        and #$FFFE
        sta KL
        LDAL BLX
        clc
        ADCL BLW
        inc a
        and #$FFFE
        sta KR
        lda #BL_Y
        sta KT
        lda #BL_Y+BL_H
        sta KB
        CALL redraw_rect
        rts
; jede Runde der Hauptschleife (aus xf_tip)
CNST:   .word $FFFF             ; zuletzt gemeldeter Zustand des Netzwerks
xf_ui_tick:
        lda NSTATE              ; 2.4.5: Netzwerk verbunden/getrennt melden
        CMPL CNST
        beq @nn
        tax
        LDAL CNST
        tay
        txa
        STAL CNST
        cpy #$FFFF              ; erster Blick nach dem Start: nichts melden
        beq @nn
        lda VTON
        ora SHUT
        bne @nn
        jsr uC_clr
        lda #bl_n0
        ldx #bl_n0_en
        ldy NSTATE
        beq @n0
        lda #bl_n1
        ldx #bl_n1_en
@n0:    jsr uC_sl
        jsr bl_show
        rtl
@nn:    jsr au_run              ; 2.4.7: Autostart-Ordner (einmal nach dem Start)
        lda VTON                ; 2.4.12: bei offenem Menue zeichnet kein Fenster von selbst neu
        ora SHUT                ; (sonst liegen seine Raender ueber dem Startmenue)
        ora MENU
        bne @nmn
        jsr u12_tick            ; 2.4.9: Stoppuhr, Snake
        jsr me_tick             ; 2.4.12: Memory, Bestwerte, Weltzeit
        jsr wz_tick
@nmn:
        jsr u2_tick             ; 2.4.9: Einstellungen der Optik, Minis
        jsr cp_tick             ; 2.4.10: Auslastung messen (Task-Manager)
        jsr vd_tick             ; 2.4.10: Hinweis auf gleichnamige Datentraeger
        jsr gs_run              ; 2.4.11: Klaenge in den Spielen
        jsr bo_tick
        jsr hs_tick
        JSLF xf_u13_tick        ; 2.4.12: Uhr (ui13.inc, X13)
        jsr mu_auto             ; 2.4.12: Hinweis, wenn ein Stueck verkleinert gespielt wird
        jsr lv_tick             ; 2.4.12: Fenster, die hinten liegen, weiter auffrischen
        jsr bl_keep             ; 2.4.12: uebermaltes Schild wieder herstellen
        JSLF xf_mu_prend        ; 2.4.12: Probe des MOD-Players beenden (mu.inc)
        jsr dx_after            ; 2.4.10: nach dem Defragmentieren neu starten; Bild nach GS/OS-Meldungen
        jsr sc_blink            ; 2.4.8: Schach: Rahmen des letzten Zuges blinkt
        jsr tb_auto             ; 2.4.5: Taskleiste von selbst verbergen
        LDAL BLON
        beq @r
        pha
        pha
        TOOL $2503
        pla
        sec
        SBCL BLT
        tax
        pla
        cpx #240                ; vier Sekunden
        bcc @r
        jsr bl_hide
@r:     rtl
; Eingabe (aus xf_idle_reset ueber xf_tip_off): ein Klick oder Tastendruck nimmt die Blase weg
xf_ui_baloff:
        lda EVREC
        beq @r
        LDAL BLON
        beq @r
        jsr bl_hide
@r:     rtl
BLON:   .word 0
BLX:    .res 2
BLW:    .res 2
BLT:    .res 6


; ================================================================
; 2.4.12: Fenster, deren Inhalt sich von selbst aendert, auch dann auffrischen, wenn
; sie nicht vorn liegen: Task-Manager (Verlauf), MOD-Player, Uhr, Weltzeit. Einmal
; je Sekunde kommt reihum eines an die Reihe; sein Rechteck wird mit redraw_rect neu
; aufgebaut (wie die Stoppuhr, sj_tick). Das vordere Fenster zeichnet sich selbst.
; ================================================================
LV_N   = 4
lv_k:   .word 54, 57, 88, 83
LVWT:    .word 0
LVWI:    .word 0
lv_tick:
        lda NWIN
        cmp #2
        bcs *+3
        rts
        lda VTON
        ora SHUT
        ora MENU
        beq *+3
        rts
        pha
        pha
        TOOL $2503              ; GetTick
        pla
        plx
        tax
        sec
        SBCL LVWT
        cmp #60
        bcs *+3
        rts
        txa
        STAL LVWT
        ldy #LV_N               ; das naechste vorhandene Fenster der Liste, das nicht vorn liegt
@n:     LDAL LVWI
        inc a
        cmp #LV_N
        bcc *+5
        lda #0
        STAL LVWI
        asl
        tax
        LDALX lv_k
        cmp WIN
        beq @nx
        phy
        jsr yC_find
        ply
        bcs @hit
@nx:    dey
        bne @n
        rts
@hit:   ldy #2                  ; R_X, R_Y, R_W, R_H des Fensters
        lda (PB),y
        bpl *+5
        lda #0
        sta KL
        ldy #4
        lda (PB),y
        bpl *+5
        lda #0
        sta KT
        ldy #2
        lda (PB),y
        clc
        ldy #22
        adc (PB),y
        cmp #320
        bmi *+5
        lda #320
        sta KR
        ldy #4
        lda (PB),y
        clc
        ldy #24
        adc (PB),y
        cmp #200
        bmi *+5
        lda #200
        sta KB
        CALL redraw_rect
        rts
; ---------- Lautstaerkeregler im kleinen Musikspieler (ueber der Note) ----------
; Schieber fuer MUVOL 0..8: neun Rasten im Abstand von 10 Punkten
VL_X = WX+78
VL_Y = WY+76-17-13              ; (MM_H = 76: Zeile ueber den Knoepfen)
xf_ui_vol:
        jsr vl_draw
        rtl
vl_draw:
        lda #VL_X-2             ; 2.4.8: alte Lage des Schiebers loeschen (beim Ziehen)
        sta RX
        lda #VL_Y
        sta RY
        lda #94
        sta RW
        lda #9
        sta RH
        lda #GRAY
        jsr yC_fill
        lda #WX+6
        sta SX
        lda #VL_Y
        sta SY
        jsr uC_clr
        lda #vl_t
        ldx #vl_t_en
        jsr uC_sl
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        lda #VL_X               ; Rille
        sta RX
        lda #VL_Y+3
        sta RY
        lda #88
        sta RW
        lda #3
        sta RH
        lda #WHITE
        CALL setcolor
        CALL fillrect
        lda #DKGRAY
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        LDAL MUVOL              ; Schieber: 7 breit, 9 hoch bei VL_X + Stufe * 10
        cmp #9
        bcc *+5
        lda #8
        asl
        STAL UIT
        asl
        asl
        clc
        ADCL UIT
        clc
        adc #VL_X
        sta RX
        lda #VL_Y
        sta RY
        lda #8
        sta RW
        lda #9
        sta RH
        lda #GRAY
        CALL setcolor
        CALL fillrect
        lda #WHITE
        sta C1
        lda #BLACK
        sta C2
        CALL bevel
        rts
; C=1: Klick auf den Regler, MUVOL neu gesetzt
xf_ui_volclk:
        lda #VL_X-4
        sta RX
        lda #VL_Y-1
        sta RY
        lda #96
        sta RW
        lda #11
        sta RH
        CALL inrect
        bcs *+3
        rtl
        jsr vl_lvl
        STAL MUVOL
@lp:    JSLF xf_mu_av           ; 2.4.8: bei gedrueckter Taste folgt der Schieber der Maus
        CALL cur_hide
        jsr vl_draw
        CALL cur_show
@w:     CALL dg_event
        lda EVREC
        cmp #2
        beq @done
        lda EVREC+12
        sta MX
        jsr vl_lvl
        CMPL MUVOL
        beq @w
        STAL MUVOL
        bra @lp
@done:  sec
        rtl
; Raste unter MX -> A (0..8)
vl_lvl: CALL lmx
        sec
        sbc #VL_X-1             ; (x - x0 + 1) / 10
        bpl *+5
        lda #0
        ldx #10
        CALL gdiv
        cmp #9
        bcc *+5
        lda #8
        rts

; ---------- Musik: Spielzeit (Minuten:Sekunden) rechts neben der Lage ----------
; xf_ui_mstart: aus mu_play (neues Stueck). xf_ui_mtime: aus der Anzeige des Musikfensters -
; zaehlt die seit dem letzten Aufruf vergangene Zeit dazu (nicht in der Pause) und zeichnet.
xf_ui_mstart:
        lda #0
        STAL MTE
        STAL MTF
        jsr mt_now
        rtl
mt_now: pha
        pha
        TOOL $2503              ; GetTick
        pla
        STAL MTL
        pla
        STAL MTL+2
        rts
xf_ui_mtime:
        LDAL MTL
        STAL MTD
        LDAL MTL+2
        STAL MTD+2
        jsr mt_now
        LDAL MTL                ; vergangene Ticks (hoechstens 16 Bit)
        sec
        SBCL MTD
        STAL MTD
        LDAL MTL+2
        SBCL MTD+2
        beq *+9
        lda #$FFFF
        STAL MTD
        LDAL MUON
        beq @dr
        LDAL MUPAU
        bne @dr
        LDAL MTD
        clc
        ADCL MTF
        bcc *+5
        lda #$FFFF
@s:     cmp #60
        bcc @sd
        sbc #60
        pha
        LDAL MTE
        inc a
        STAL MTE
        pla
        bra @s
@sd:    STAL MTF
@dr:    lda #WX+272             ; Feld leeren und m:ss schreiben
        sta RX
        lda #WY+108
        sta RY
        lda #26
        sta RW
        lda #8
        sta RH
        lda #GRAY
        CALL setcolor
        CALL fillrect
        LDAL MUON
        bne *+3
        rtl
        jsr uC_clr
        LDAL MTE
        ldx #60
        CALL gdiv
        pha
        cmp #100
        bcc *+5
        lda #99
        ldx #1
        jsr uC_num
        lda #':'
        jsr uC_ch
        pla                     ; Sekunden = Rest
        asl
        asl
        STAL MTD                ; Minuten * 60 = * 64 - * 4
        asl
        asl
        asl
        asl
        sec
        SBCL MTD
        STAL MTD
        LDAL MTE
        sec
        SBCL MTD
        ldx #2
        jsr uC_num
        lda #WX+272
        sta SX
        lda #WY+108
        sta SY
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        jsr pl_show
        rtl
MTE:    .res 2                  ; Sekunden
MTF:    .res 2                  ; Ticks dazu
MTL:    .res 4
MTD:    .res 4

; ================================================================
; 2.4.4: Ziehen mit der Maus. Statt eines Rahmens wandert der Umriss eines
; Symbols (Datei, Ordner, mehrere, Laufwerk); das Ziel unter der Maus (Ordner,
; Laufwerk, Papierkorb) bekommt einen Rahmen; ein Knopf der Taskleiste holt
; sein Fenster nach vorn, wenn man darauf verweilt.
; ================================================================
CDKH:   .word 0                 ; 1 = Liesmich liegt im Papierkorb
DKX:    .res 2
DKY:    .res 2
DGSH:   .res 2                  ; Umriss: 0 Datei, 32 Ordner, 64 mehrere, 96 Laufwerk
DGMD:   .res 2                  ; 0 aus dem Explorer, 1 Symbol vom Schreibtisch
DGSPR:  .word 0                 ; 1 = waehrend des Ziehens wurde ein Fenster nach vorn geholt
DCR:    .res 2
DCC:    .res 2
DCW:    .res 2
DTX:    .res 2
DTY:    .res 2
DTW:    .word 0
DTH:    .res 2
DTK:    .res 2
DTI:    .res 2
DSPK:    .res 2
DSPT:    .res 4
SP_T = 40                       ; Verweilen auf dem Knopf (Ticks)
c_shapes:
        .word %0111111111000000
        .word %0100000001100000
        .word %0100000001010000
        .word %0100000001111000
        .word %0100000000001000
        .word %0100000000001000
        .word %0100000000001000
        .word %0100000000001000
        .word %0100000000001000
        .word %0100000000001000
        .word %0100000000001000
        .word %0100000000001000
        .word %0100000000001000
        .word %0100000000001000
        .word %0111111111111000
        .word %0000000000000000
        .word %0000000000000000
        .word %0011111000000000
        .word %0100000100000000
        .word %1111111111111110
        .word %1000000000000010
        .word %1000000000000010
        .word %1000000000000010
        .word %1000000000000010
        .word %1000000000000010
        .word %1000000000000010
        .word %1000000000000010
        .word %1000000000000010
        .word %1000000000000010
        .word %1111111111111110
        .word %0000000000000000
        .word %0000000000000000
        .word %0000111111111000
        .word %0000100000001100
        .word %0000100000001010
        .word %0111111110001111
        .word %0100000011000001
        .word %0100000010100001
        .word %0100000011110001
        .word %0100000000010001
        .word %0100000000010001
        .word %0100000000010001
        .word %0100000000010001
        .word %0100000000010001
        .word %0100000000011111
        .word %0100000000010000
        .word %0111111111110000
        .word %0000000000000000
        .word %1111111111111100
        .word %1001000000100110
        .word %1001000000100010
        .word %1001111111100010
        .word %1000000000000010
        .word %1000000000000010
        .word %1011111111110010
        .word %1010000000010010
        .word %1010000000010010
        .word %1010000000010010
        .word %1010000000010010
        .word %1111111111111110
        .word %0000000000000000
        .word %0000000000000000
        .word %0000000000000000
        .word %0000000000000000

; Punkt X,Y umkehren
c_xpix: cpx #320
        bcs @out
        cpy #186
        bcs @out
        tya
        asl
        tay
        lda linetab,y
        sta PTR
        txa
        lsr
        tay
        bcs @odd
        sep #$20
        .a8
        lda [PTR],y
        eor #$F0
        sta [PTR],y
        rep #$20
        .a16
        rts
@odd:   sep #$20
        .a8
        lda [PTR],y
        eor #$0F
        sta [PTR],y
        rep #$20
        .a16
@out:   rts
; Umriss DGSH bei DNX,DNY
c_shape:
        lda #0
        STAL DCR
@row:   LDAL DCR
        asl
        clc
        ADCL DGSH
        tax
        LDALX c_shapes
        STAL DCW
        lda #0
        STAL DCC
@col:   LDAL DCW
        beq @re
        bpl @nx
        LDAL DCC
        clc
        adc DNX
        tax
        LDAL DCR
        clc
        adc DNY
        tay
        jsr c_xpix
@nx:    LDAL DCW
        asl
        STAL DCW
        LDAL DCC
        inc a
        STAL DCC
        bra @col
@re:    LDAL DCR
        inc a
        STAL DCR
        cmp #16
        bcc @row
        rts
; Rahmen um das Ziel
c_tg:   LDAL DTW
        bne *+3
        rts
        lda #0
        STAL DCC
@h:     LDAL DCC
        clc
        ADCL DTX
        tax
        LDAL DTY
        tay
        jsr c_xpix
        LDAL DCC
        clc
        ADCL DTX
        tax
        LDAL DTY
        clc
        ADCL DTH
        dec a
        tay
        jsr c_xpix
        LDAL DCC
        inc a
        STAL DCC
        CMPL DTW
        bcc @h
        lda #1
        STAL DCC
@v:     LDAL DCC
        inc a
        CMPL DTH
        bcs @e
        LDAL DTX
        tax
        LDAL DCC
        clc
        ADCL DTY
        tay
        jsr c_xpix
        LDAL DTX
        clc
        ADCL DTW
        dec a
        tax
        LDAL DCC
        clc
        ADCL DTY
        tay
        jsr c_xpix
        LDAL DCC
        inc a
        STAL DCC
        bra @v
@e:     rts
; Lage des Umrisses aus der Mausposition
c_pos:  lda EVREC+12
        sec
        sbc #8
        bpl @x
        lda #0
@x:     cmp #304
        bcc @x2
        lda #304
@x2:    sta DNX
        lda EVREC+10
        sec
        sbc #8
        bpl @y
        lda #0
@y:     cmp #184
        bcc @y2
        lda #184
@y2:    sta DNY
        rts
; Ziel unter der Maus -> DTX,DTY,DTW,DTH (DTW = 0: keins). Laeuft unter org0.
dg_tgt: lda #0
        STAL DTW
        lda EVREC+12
        sta MX
        lda EVREC+10
        sta MY
        lda NWIN
        STAL DTK
@lw:    LDAL DTK
        dec a
        STAL DTK
        bpl *+5
        jmp @desk
        CALL win_hit
        bcc @lw
        LDAL DTK                ; nur das oberste Fenster
        inc a
        cmp NWIN
        beq *+3
        rts
        LDAL DGMD
        beq *+3
        rts
        lda WIN
        cmp #1
        beq *+3
        rts
        CALL orgr
        CALL cell_at
        STAL DTI
        cmp #$8000              ; (Flags stammen nicht aus A)
        bcc *+5
        jmp @o0
        LDAL DGSPR
        bne @ns
        LDAL DTI                ; nicht auf sich selbst
        cmp DGIDX
        bne @ns
        jmp @o0
@ns:    LDAL DTI
        CALL entep
        lda MODE
        bne @dir
        lda [EP]
        cmp #$0100
        beq @hit
        jmp @o0
@dir:   lda [EP]
        cmp #$000F
        beq @hit
        jmp @o0
@hit:   lda VIEWM
        bne @list
        CALL slot_xy
        lda CX
        sec
        sbc #CELLW/2
        clc
        adc DXO
        STAL DTX
        lda IY
        clc
        adc DYO
        STAL DTY
        lda #CELLW
        STAL DTW
        lda #CELLH
        STAL DTH
        bra @o0
@list:  lda #WX+6
        clc
        adc TW
        clc
        adc DXO
        STAL DTX
        lda SLOT
        asl
        asl
        asl
        clc
        adc #LVY0
        clc
        adc DYO
        STAL DTY
        lda CW
        sec
        sbc TW
        sec
        sbc #12+SBW+2
        STAL DTW
        lda #LVRH
        STAL DTH
@o0:    CALL org0
        rts
@desk:  jsr ic_onbin            ; Papierkorb
        bcc @r
        lda #4
        clc
        ADCL CIOX+2
        STAL DTX
        lda #42
        clc
        ADCL CIOY+2
        STAL DTY
        lda #48
        STAL DTW
        lda #30
        STAL DTH
@r:     rts
; Verweilen auf einem Knopf der Taskleiste: Fenster nach vorn
dg_spring:
        LDAL DGMD
        bne @rst
        lda EVREC+10
        cmp #188
        bcc @rst
        lda EVREC+12
        sec
        sbc #TBX0
        sec
        sbc QLX
        bcc @rst
        ldx TBWV
        beq @rst
        CALL gdiv
        cmp TNOWN
        bcs @rst
        CMPL DSPK
        beq @same
        STAL DSPK
        pha
        pha
        TOOL $2503
        pla
        STAL DSPT
        pla
        rts
@rst:   lda #$FFFF
        STAL DSPK
        rts
@same:  pha
        pha
        TOOL $2503
        pla
        sec
        SBCL DSPT
        plx
        cmp #SP_T
        bcs *+3
        rts
        LDAL DSPK
        CALL task_rec
        bcs @rst
        STAL DTI
        inc a
        cmp NWIN
        beq @rst
        jsr c_shape
        jsr c_tg
        lda #0
        STAL DTW
        CALL orgr
        LDAL DTI
        CALL win_unmin
        CALL win_front
        CALL redraw_all
        CALL cur_hide
        CALL org0
        lda #1
        STAL DGSPR
        jsr c_shape
        bra @rst
; Schleife bis zum Loslassen. Danach: MX,MY = Mausposition, Zeichnen unter org0
dg_loop:
        lda #0
        STAL DTW
        STAL DGSPR
        dec a
        STAL DSPK
        CALL cur_hide
        CALL org0
        jsr c_pos
        jsr dg_tgt
        jsr c_shape
        jsr c_tg
@loop:  CALL dg_event
        lda EVREC
        cmp #2
        beq @done
        lda DNX
        pha
        lda DNY
        pha
        jsr c_pos
        lda DNX
        cmp 3,s
        bne @mv
        lda DNY
        cmp 1,s
        bne @mv
        pla
        pla
        jsr dg_spring
        bra @loop
@mv:    lda DNX
        STAL DKX
        lda DNY
        STAL DKY
        pla
        sta DNY
        pla
        sta DNX
        jsr c_shape
        jsr c_tg
        LDAL DKX
        sta DNX
        LDAL DKY
        sta DNY
        jsr dg_tgt
        jsr c_shape
        jsr c_tg
        bra @loop
@done:  jsr c_shape
        jsr c_tg
        lda EVREC+12
        sta MX
        lda EVREC+10
        sta MY
        rts
; Maustaste unten: erst ab vier Punkten Weg wird gezogen. C=1 dann
dg_wait:
        LDAL CDGS               ; 2.4.7: der Weg wurde schon in xf_ui_dbl abgewartet
        beq @n
        lda #0
        STAL CDGS
        sec
        rts
@n:     lda EVREC+12
        STAL DKX
        lda EVREC+10
        STAL DKY
@w:     CALL dg_event
        lda EVREC
        cmp #2
        bne @w1
        clc
        rts
@w1:    lda EVREC+12
        sec
        SBCL DKX
        bpl @x
        eor #$FFFF
        inc a
@x:     cmp #4
        bcs @y2
        lda EVREC+10
        sec
        SBCL DKY
        bpl @y
        eor #$FFFF
        inc a
@y:     cmp #4
        bcc @w
@y2:    sec
        rts
; Eintrag A im obersten Explorer ziehen (frueher drag_entry in dragdrop.s).
; C=1: losgelassen, MX,MY gesetzt - das Ablegen macht drop_at
xf_ui_drag:
        sta DGIDX
        lda MODE
        beq *+5
        jmp @ok
        jsr dg_wait             ; 2.4.7: Laufwerk aus dem Arbeitsplatz: auf den Papierkorb = auswerfen
        bcs @dv
        rtl
@dv:    lda #96
        STAL DGSH
        lda #1
        STAL DGMD
        jsr dg_loop
        jsr ic_onbin
        php
        CALL orgr
        plp
        bcs @ej
        CALL redraw_all
        clc
        rtl
@ej:    lda DGIDX
        sta SEL2
        JSLF xf_act_eject
        clc
        rtl
@ok:    jsr dg_wait
        bcs @start
        rtl                     ; nur geklickt
@start: JSLF xf_sel_list        ; Quelle(n) merken: alle markierten Eintraege
        lda SLN
        bne @sl
        lda DGIDX
        sta sellist
        lda #1
        sta SLN
@sl:    ldy #dgents
        JSLF xf_sel_copy
        lda SLN
        sta DGN
        ldx #pathbuf
        ldy #dgdir
        CALL pcopy
        lda NWIN
        dec a
        CALL recaddr
        sta PB
        ldy #R_ID
        lda (PB),y
        sta DGSRC
        lda #64
        ldx DGN
        cpx #2
        bcs @sh
        lda DGIDX
        CALL entep
        lda [EP]
        cmp #$000F
        beq *+7
        lda #0
        bra @sh
        lda #32
@sh:    STAL DGSH
        lda #0
        STAL DGMD
        jsr dg_loop
        CALL orgr
        sec
        rtl
; Symbol vom Schreibtisch ziehen. Auf dem Papierkorb abgelegt: Verknuepfung
; entfernen, Laufwerk auswerfen, Liesmich wegnehmen (bis zum Neustart).
; SEL = gewaehltes Symbol, die Maustaste ist noch unten.
xf_ui_dkdrag:
        lda SEL
        bpl @ok
@r0:    rtl
@ok:    jsr dg_wait
        bcc @r0
        LDAL DKX
        STAL CSTX
        LDAL DKY
        STAL CSTY
        lda #0
        ldx SEL
        cpx #DVSEL
        bcc *+5
        lda #96
        STAL DGSH
        lda #1
        STAL DGMD
        jsr dg_loop
        CALL orgr
        lda SEL
        cmp #2
        bcc @mv                 ; Arbeitsplatz, Papierkorb: nur verschieben
        jsr ic_onbin
        bcc @mv
        jmp @bin
@mv:    lda NWIN                ; liegt ein Fenster unter der Maus? dann nichts
        STAL DTK
@lw:    LDAL DTK
        dec a
        STAL DTK
        bmi @free
        CALL win_hit
        bcc @lw
@rd:    CALL redraw_all
        rtl
@free:  lda MY
        cmp #186
        bcs @rd
        lda SEL
        asl
        tax
        lda MX
        sec
        SBCL CSTX
        clc
        ADCLX CIOX
        STALX CIOX
        lda MY
        sec
        SBCL CSTY
        clc
        ADCLX CIOY
        STALX CIOY
        lda SEL                 ; im Bild halten
        JSLF xf_ic_base
        lda SEL
        asl
        tax
        lda LX
        sec
        sbc #16
        STAL CBH
        clc
        ADCLX CIOX
        bpl @x1
        lda #0
@x1:    cmp #273
        bcc @x2
        lda #272
@x2:    sec
        SBCL CBH
        STALX CIOX
        lda LY
        clc
        ADCLX CIOY
        bmi @y0
        cmp #2
        bcs @y1
@y0:    lda #2
@y1:    cmp #155
        bcc @y2
        lda #154
@y2:    sec
        sbc LY
        STALX CIOY
        jsr ic_save
        brl @rd
@bin:   lda SEL
        cmp #2
        bne @n2
        lda #1
        STAL CDKH
        lda #$FFFF
        sta SEL
        brl @rd
@n2:    cmp #DVSEL
        bcs @dv
        sec
        sbc #3
        JSLF xf_lnk_remove      ; zeichnet selbst neu
        jsr ic_save
        rtl
@dv:    sec
        sbc #DVSEL
        JSLF xf_dv_dev
        JSLF xf_eject_dev
        bcs @ej
        lda #$FFFF
        sta SEL
        JSLF xf_dv_disk         ; neu abfragen und zeichnen
        rtl
@ej:    CALL redraw_all
        jsr uC_clr
        lda #bl_ej
        ldx #bl_ej_en
        jsr uC_sl
        jsr bl_show
        rtl
; ---------- 2.4.5: Symbole liegen frei auf dem Schreibtisch ----------
; Verschiebung je Symbol (0 Arbeitsplatz, 1 Papierkorb, 2 Liesmich, 3.. Verknuepfungen,
; DVSEL.. Laufwerke) gegen den festen Platz; gemerkt in *:System:GSOS95.ICO
CIOX:   .res 64
CIOY:   .res 64
CILD:   .word 0                 ; 1 = Datei gelesen
CSTX:   .res 2
CSTY:   .res 2
cipath: .word 19
        .byte "*:System:GSOS95.ICO"
; C=1: MX,MY liegt auf dem Papierkorb
ic_onbin:
        lda MX
        sec
        sbc #4
        sec
        SBCL CIOX+2
        cmp #48
        bcs @n
        lda MY
        sec
        sbc #42
        sec
        SBCL CIOY+2
        cmp #30
        bcs @n
        sec
        rts
@n:     clc
        rts
; Ursprung auf die Verschiebung des Symbols A (X bleibt)
xf_ui_ico:
        phx
        pha
        jsr ic_load
        pla
        asl
        tax
        LDALX CIOX
        sta DXO
        LDALX CIOY
        sta DYO
        plx
        rtl
xf_ui_ic0:
        stz DXO
        stz DYO
        jsr mn_draw             ; 2.4.9: Schreibtisch-Minis
        rtl
; LX,LY um die Verschiebung des Symbols A ergaenzen
xf_ui_icadj:
        pha
        jsr ic_load
        pla
        asl
        tax
        LDALX CIOX
        clc
        adc LX
        sta LX
        LDALX CIOY
        clc
        adc LY
        sta LY
        rtl
; RX,RY (Rechteck des Papierkorbs) verschieben
xf_ui_binr:
        LDAL CIOX+2
        clc
        adc RX
        sta RX
        LDAL CIOY+2
        clc
        adc RY
        sta RY
        rtl
; Verknuepfung A wird entfernt: die folgenden ruecken nach
xf_ui_icdel:
        clc
        adc #3
        asl
        tax
@l:     cpx #(DVSEL-1)*2
        bcs @e
        LDALX CIOX+2
        STALX CIOX
        LDALX CIOY+2
        STALX CIOY
        inx
        inx
        bra @l
@e:     lda #0
        STALX CIOX
        STALX CIOY
        rtl
; ---------- kleine Einstellungsdatei lesen/schreiben ----------
; CFP = Pfad, CFB = Puffer (beide in dieser Bank), CFL = Laenge. Leiht sich die
; Bloecke wcr_pb/wop_pb/wrw_pb der Hauptbank und stellt sie zurueck.
CFP:    .res 2
CFB:    .res 2
CFL:    .res 2
cf_ptr: cmp #0
        bne @back
        phk
        phk
        pla
        and #$00FF
        sta wcr_pb+4
        sta wop_pb+6
        sta wrw_pb+6
        LDAL CFP
        sta wcr_pb+2
        sta wop_pb+4
        LDAL CFB
        sta wrw_pb+4
        LDAL CFL
        sta wrw_pb+8
        rts
@back:  lda MYBANK
        sta wcr_pb+4
        sta wop_pb+6
        sta wrw_pb+6
        lda #wpath
        sta wcr_pb+2
        sta wop_pb+4
        lda #winbuf
        sta wrw_pb+4
        rts
cf_load:
        lda #0
        jsr cf_ptr
        GSOS $2010,wop_pb
        bcs @r
        lda wop_pb+2
        sta wrw_pb+2
        sta wcl_pb+2
        GSOS $2012,wrw_pb       ; Read
        GSOS $2014,wcl_pb
@r:     lda #1
        jmp cf_ptr
cf_save:
        lda #0
        jsr cf_ptr
        GSOS $2001,wcr_pb       ; Create (Fehler egal)
        GSOS $2010,wop_pb
        bcs @r
        lda wop_pb+2
        sta wrw_pb+2
        sta wcl_pb+2
        GSOS $2013,wrw_pb       ; Write
        GSOS $2014,wcl_pb
@r:     lda #1
        jmp cf_ptr
ic_set: lda #cipath
        STAL CFP
        lda #CIOX
        STAL CFB
        lda #128
        STAL CFL
        rts
ic_load:
        LDAL CILD
        beq *+3
        rts
        lda #1
        STAL CILD
        jsr ic_set
        jmp cf_load
ic_save:
        jsr ic_set
        jmp cf_save
; Datei aus dem Explorer auf dem freien Schreibtisch abgelegt: Verknuepfung
xf_ui_dklink:
        lda MY
        cmp #186
        bcs @rd
        LDAL DGSPR
        bne @rd
        lda DGIDX
        sta SEL2
        JSLF xf_act_link
@rd:    CALL redraw_all
        rtl

; ---------- 2.4.4: Ziehen und Ablegen, Erweiterungen ----------
DGOPT:  .word 0                 ; Wahltaste beim Loslassen
xf_ui_dgmods:
        lda #0
        STAL CBINS
        lda EVREC+14
        and #$0800
        STAL DGOPT
        rtl
; A = 1 verschieben / 0 kopieren; mit Wahltaste immer kopieren
xf_ui_dgopt:
        tax
        LDAL DGOPT
        beq @k
        ldx #0
@k:     txa
        rtl
; Datei (DGIDX im obersten Explorer) auf dem Programmfenster der Art A abgelegt:
; Editor oeffnet sie als Text, Musik spielt sie, sonst wie ein Doppelklick.
; Ordner und Programme bleiben liegen.
xf_ui_dropwin:
        STAL UIK
        lda #dgents
        sta EP
        lda MYBANK
        sta EP+2
        lda [EP]
        cmp #$000F
        beq @rd
        cmp #$00B3
        beq @rd
        cmp #$00B5
        beq @rd
        cmp #$00FF
        beq @rd
        cmp #$00FC
        beq @rd
        ldx #dgdir
        ldy #srcpath
        CALL pcopy
        ldy #srcpath
        CALL pappend
        LDAL UIK
        cmp #EDKIND
        beq @ed
        cmp #3                  ; Liesmich
        beq @ed
        cmp #RDKIND
        beq @ed
        cmp #HXKIND             ; 2.4.9: Hex-Betrachter zeigt die Datei
        bne *+5
        jmp hx_drop
        cmp #57                 ; Musik: auf die Wiedergabeliste
        bne *+5
        jmp pl_drop
        cmp #62                 ; (kleiner Spieler)
        bne *+5
        jmp pl_drop
        LDAL DGSPR              ; sonst wie ein Doppelklick
        bne @sp
        lda DGIDX
        CALL open_entry
        rtl
@sp:    lda [EP]                ; (die Quelle ist nicht mehr vorn: Text oder Musik)
        cmp #$0004
        beq @ed
        cmp #$00B0
        beq @ed
@mu:    JSLF xf_mu_try
        bra @rd
@ed:    JSLF xf_ed_file
@rd:    CALL redraw_all
        rtl

; ---------- 2.4.5: Liesmich vom Schreibtisch: *:LIESMICH bzw. *:README im Editor ----------
xf_ui_readme:                   ; 2.4.6: eigenes Fenster in der Systemschrift (Art 70)
        lda #RDKIND
        ldx #RD_W
        ldy #RD_H
        jsr yC_open
        sec
        rtl
RDKIND = 70
RD_W   = 300
RD_R   = 14                     ; sichtbare Zeilen
RD_H   = 16+RD_R*10+4+6
CRDT:   .word 0                 ; oberste Zeile
CRDI:   .res 2
        .include "rdtab.inc"
rd_sbp: lda #WX+RD_W-20
        STAL QSBPX
        lda #WY+16
        STAL QSBPY
        lda #RD_R*10+4
        STAL QSBPH
        lda #RD_N
        STAL QSBPN
        lda #RD_R
        STAL QSBPR
        LDAL CRDT
        STAL QSBPT
        rts
xf_rd_draw:
        lda #RD_W
        ldx #RD_H
        jsr yC_bg
        lda #WX+6
        sta RX
        lda #WY+16
        sta RY
        lda #RD_W-28
        sta RW
        lda #RD_R*10+4
        sta RH
        lda #WHITE
        jsr yC_fill
        jsr yC_sunk
        lda #0
        STAL CRDI
@l:     LDAL CRDI
        cmp #RD_R
        bcs @sb
        clc
        ADCL CRDT
        cmp #RD_N
        bcs @sb
        asl
        tax
        lda LANG
        beq @de
        LDALX rd_tab_en
        bra @t
@de:    LDALX rd_tab
@t:     pha
        jsr uC_clr
        pla
        jsr uC_s
        lda #WX+11
        sta SX
        LDAL CRDI
        ldx #10
        CALL gmul
        clc
        adc #WY+19
        sta SY
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        LDAL CRDI
        inc a
        STAL CRDI
        bra @l
@sb:    jsr rd_sbp
        JSLF xf_sb_draw
        rtl
xf_rd_click:
@a:     jsr rd_sbp
        JSLF xf_sb_click
        bcc @r
        LDAL QSBPT
        CMPL CRDT
        beq @r
        STAL CRDT
        CALL redraw_win
        JSLF xf_sb_hold
        bcs @a
@r:     rtl
xf_rd_key:
        lda KEYC
        and #$00FF
        cmp #$1B
        beq @cl
        cmp #$0D
        beq @cl
        cmp #$0A
        beq @dn
        cmp #' '
        beq @pg
        cmp #$0B
        bne @r
        LDAL CRDT
        beq @r
        dec a
        bra @set
@pg:    LDAL CRDT
        clc
        adc #RD_R-1
        bra @lim
@dn:    LDAL CRDT
        inc a
@lim:   cmp #RD_N-RD_R+1
        bcc @set
        lda #RD_N-RD_R
@set:   STAL CRDT
        CALL redraw_win
@r:     rtl
@cl:    jsr yC_close
        rtl

; ---------- 2.4.5: Papierkorb mit Inhalt: Papier schaut oben heraus ----------
CBINS:  .word 0                 ; 0 unbekannt, 1 leer, 2 voll
CBC:    .res 2
CBI:    .res 2
CBH:    .res 2
c_binp:                         ; 2.4.8: eigenes Bild - Deckel ab, Papier quillt heraus (Zeilen 42..47)
        .byte $FF,$FF,$FF,$FF,$FF,$FF,$00,$00,$FF,$FF,$00,$00,$00,$FF,$FF,$FF
        .byte $FF,$FF,$FF,$FF,$00,$00,$0F,$0F,$00,$00,$0F,$0E,$0F,$00,$FF,$FF
        .byte $FF,$FF,$FF,$00,$0F,$0F,$0E,$0F,$00,$0F,$0F,$0F,$0F,$0F,$00,$FF
        .byte $FF,$FF,$00,$0F,$0E,$0F,$0F,$0F,$0F,$0E,$0F,$0F,$0E,$0F,$0F,$00
        .byte $FF,$00,$0F,$0F,$0F,$0E,$0F,$0F,$0F,$0F,$0E,$0F,$0F,$0F,$0E,$00
        .byte $FF,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$00,$FF
; Punkt X,Y in Farbe CBC setzen
c_pset: tya
        asl
        tay
        lda linetab,y
        sta PTR
        txa
        lsr
        tay
        bcs @odd
        LDAL CBC
        asl
        asl
        asl
        asl
        STAL CBH
        sep #$20
        .a8
        lda [PTR],y
        and #$0F
        ORAL CBH
        sta [PTR],y
        rep #$20
        .a16
        rts
@odd:   sep #$20
        .a8
        lda [PTR],y
        and #$F0
        ORAL CBC
        sta [PTR],y
        rep #$20
        .a16
        rts
xf_ui_binic:
        LDAL CBINS
        bne @k
        JSLF xf_bin_cnt
        tax
        lda #1
        cpx #0
        beq *+5
        lda #2
        STAL CBINS
@k:     cmp #2
        beq *+3
        rtl
        lda #0
        STAL CBI
@l:     LDAL CBI
        tax
        LDALX c_binp
        and #$00FF
        cmp #$00FF
        beq @nx
        STAL CBC
        LDAL CBI                ; Zeile = i / 14, Spalte = i mod 14
        ldx #0
@d:     cmp #16
        bcc @dd
        sbc #16
        inx
        bra @d
@dd:    clc
        adc #ICX
        clc
        ADCL CIOX+2
        pha
        txa
        clc
        adc #42
        clc
        ADCL CIOY+2
        tay
        plx
        cpx #320
        bcs @nx
        cpy #186
        bcs @nx
        jsr c_pset
@nx:    LDAL CBI
        inc a
        STAL CBI
        cmp #96
        bcc @l
        rtl

; ================================================================
; 2.4.5: Wiedergabeliste ueber mehrere Ordner. Bis zu 16 Stuecke mit vollem Pfad.
; Hinein: Musikdateien auf das Musikfenster ziehen oder dort L druecken.
; Solange die Liste nicht leer ist, nimmt "Weiter"/das Stueckende das naechste
; aus der Liste (Modus Zufall: gemischt). Klick auf "Liste n/m" leert sie.
; ================================================================
PL_MAX = 16
PL_X = WX+248
PL_Y = WY+118
CPK:    .res 2
CPN0:   .res 2
CPLLD:  .word 0                 ; 1 = Datei gelesen
plpath: .word 19
        .byte "*:System:GSOS95.PLS"
CPLN:   .word 0                 ; Stuecke in der Liste        (ab hier in der Datei)
CPLI:   .word 0                 ; zuletzt gespieltes
CPL:    .res PL_MAX*130
; 2.4.7: die Liste uebersteht den Neustart (*:System:GSOS95.PLS)
pl_set: lda #plpath
        STAL CFP
        lda #CPLN
        STAL CFB
        lda #4+PL_MAX*130
        STAL CFL
        rts
cpl_load:
        LDAL CPLLD
        beq *+3
        rts
        lda #1
        STAL CPLLD
        jsr pl_set
        jsr cf_load
        LDAL CPLN               ; Unsinn in der Datei abfangen
        cmp #PL_MAX+1
        bcc @ok
        lda #0
        STAL CPLN
@ok:    LDAL CPLI
        CMPL CPLN
        bcc @r
        lda #0
        STAL CPLI
@r:     rts
cpl_save:
        jsr pl_set
        jmp cf_save
; srcpath anhaengen. C=1 aufgenommen
pl_add: jsr cpl_load
        LDAL CPLN
        cmp #PL_MAX
        bcc @ok
        clc
        rts
@ok:    ldx #130
        CALL gmul
        tax
        ldy #0
@c:     lda srcpath,y
        STALX CPL
        inx
        inx
        iny
        iny
        cpy #130
        bcc @c
        LDAL CPLN
        inc a
        STAL CPLN
        jsr cpl_save
        sec
        rts
; Eintrag A der Liste -> srcpath
pl_get: ldx #130
        CALL gmul
        tax
        ldy #0
@c:     LDALX CPL
        sta srcpath,y
        inx
        inx
        iny
        iny
        cpy #130
        bcc @c
        rts
; Sprechblase "Wiedergabeliste: n" bzw. voll
pl_note:
        jsr uC_clr
        LDAL CPLN
        cmp #PL_MAX
        bcc @n
        lda #bl_pf
        ldx #bl_pf_en
        jsr uC_sl
        jmp bl_show
@n:     lda #bl_pa
        ldx #bl_pa_en
        jsr uC_sl
        LDAL CPLN
        ldx #0
        jsr uC_num
        jmp bl_show
; gezogene Dateien (dgents, dgdir) auf dem Musikfenster abgelegt
pl_drop:
        jsr cpl_load
        lda #0
        STAL CPK
        LDAL CPLN
        STAL CPN0
@ml:    LDAL CPK
        cmp DGN
        bcs @md
        ldx #ENTSZ
        CALL gmul
        clc
        adc #dgents
        sta EP
        lda MYBANK
        sta EP+2
        JSLF xf_lk_ismod
        bcc @mn
        ldx #dgdir
        ldy #srcpath
        CALL pcopy
        ldy #srcpath
        CALL pappend
        jsr pl_add
@mn:    LDAL CPK
        inc a
        STAL CPK
        bra @ml
@md:    LDAL CPLN
        CMPL CPN0
        beq @full
        LDAL MUON
        bne @note
        LDAL CPN0               ; es spielt nichts: das erste neue gleich spielen
        STAL CPLI
        jsr pl_get
        JSLF xf_mu_try
        CALL redraw_all
        rtl
@full:  LDAL CPLN
        cmp #PL_MAX
        beq @note
        CALL redraw_all         ; keine Musikdatei dabei
        rtl
@note:  CALL redraw_all
        jsr pl_note
        rtl
; naechstes Stueck aus der Liste -> MUPATH, C=1. Leere Liste: C=0
xf_ui_plnext:
        jsr cpl_load
        LDAL CPLN
        bne @go
        clc
        rtl
@go:    LDAL MUMODE
        cmp #2
        bne @seq
        pha                     ; Zufall
        pha
        TOOL $2503
        pla
        plx
        and #$00FF
@md:    CMPL CPLN
        bcc @set
        SBCL CPLN
        bra @md
@seq:   LDAL CPLI
        inc a
        CMPL CPLN
        bcc @set
        lda #0
@set:   STAL CPLI
        ldx #130
        CALL gmul
        tax
        ldy #0
@c:     LDALX CPL
        phx
        tyx
        STALX MUPATH
        plx
        inx
        inx
        iny
        iny
        cpy #130
        bcc @c
        lda #$FFFF
        STAL MUCUR
        sec
        rtl
; Taste im Musikfenster: L nimmt das gewaehlte Stueck auf. C=1 verbraucht
xf_ui_plkey:
        lda KEYC
        and #$00DF
        cmp #'L'
        beq @l
        cmp #'T'                ; 2.4.12: T = Streamen grosser Samples ein/aus
        bne *+5
        jmp mu_tgl
        cmp #'I'                ; I = wie wird dieses Stueck gespielt?
        bne @no
        jsr mu_info
        sec
        rtl
@no:    clc
        rtl
@l:     LDAL MUSEL
        CMPL MUN
        bcs @no
        asl
        tax
        LDALX MUTY
        cmp #2
        bne @no
        JSLF xf_mu_selpath
        ldx #0
@c:     LDALX MUPATH
        sta srcpath,x
        inx
        inx
        cpx #130
        bcc @c
        jsr pl_add
        CALL redraw_win
        jsr pl_note
        sec
        rtl
; "Liste n/m" rechts neben der Lautstaerke
pl_show:
        lda #PL_X
        sta RX
        lda #PL_Y-1
        sta RY
        lda #46
        sta RW
        lda #9
        sta RH
        lda #GRAY
        jsr yC_fill
        jsr cpl_load
        LDAL CPLN
        bne *+3
        rts
        jsr uC_clr
        lda #pl_t
        ldx #pl_t_en
        jsr uC_sl
        LDAL CPLI
        inc a
        ldx #0
        jsr uC_num
        lda #'/'
        jsr uC_ch
        LDAL CPLN
        ldx #0
        jsr uC_num
        lda #PL_X
        sta SX
        lda #PL_Y
        sta SY
        lda #BLACK
        CALL setcolor
        jmp uC_draw
; Klick auf die Anzeige leert die Liste. C=1 verbraucht
xf_ui_plclick:
        LDAL CPLN
        beq @n
        lda #PL_X
        sta RX
        lda #PL_Y-1
        sta RY
        lda #46
        sta RW
        lda #9
        sta RH
        CALL inrect
        bcc @n
        lda #0
        STAL CPLN
        STAL CPLI
        jsr cpl_save
        CALL redraw_win
        sec
        rtl
@n:     clc
        rtl

; ---------- 2.4.5: Taskleiste verbirgt sich (Designs > Leiste verbergen, LKF Bit 3) ----------
; Sie kommt, wenn die Maus den unteren Rand erreicht oder ein Menue offen ist,
; und geht eine Dreiviertelsekunde, nachdem die Maus sie verlassen hat.
THID:   .word 0                 ; 1 = gerade verborgen
THT:    .res 2
xf_ui_tbchk2:
        lda VTON
        ORAL THID
        cmp #1
        rtl
xf_ui_tbchk:
        lda VTON
        beq @a
        sec
        rtl
@a:     LDAL THID
        bne @h
        clc
        rtl
@h:     CALL org0
        lda #0
        sta RX
        lda #186
        sta RY
        lda #320
        sta RW
        lda #14
        sta RH
        lda DESKC
        CALL setcolor
        CALL fillrect
        CALL orgr
        sec
        rtl
tb_auto:
        lda LKF
        and #$0008
        bne @on
        LDAL THID
        bne @show
        rts
@on:    lda VTON
        ora SHUT
        beq *+3
        rts
        lda MENU
        ora DROP
        bne @want
        lda EVREC+10
        cmp #186
        bcs @want
        LDAL THID
        beq *+3
        rts
        pha
        pha
        TOOL $2503
        pla
        plx
        sec
        SBCL THT
        cmp #45
        bcs *+3
        rts
        lda #1
        bra @set
@want:  pha
        pha
        TOOL $2503
        pla
        plx
        STAL THT
        LDAL THID
        bne @show
        rts
@show:  lda #0
@set:   STAL THID
        CALL cur_hide
        CALL draw_taskbar
        CALL cur_show
        rts

; ================================================================
; 2.4.7: Doppelklick auf etwas Ziehbares zaehlt erst beim Loslassen ohne Bewegung.
; Wird beim zweiten Klick gezogen, ist es ein Ziehen (C=0, dg_wait wartet nicht noch einmal).
; ================================================================
CDGS:   .word 0
xf_ui_dbl:
        pha
        lda #0
        STAL CDGS
        pla
        JSLF xf_dblclick
        bcs *+3
        rtl
        jsr dg_wait
        bcs @mv
        sec                     ; losgelassen: oeffnen
        rtl
@mv:    lda #1
        STAL CDGS
        clc
        rtl

; ================================================================
; 2.4.7: Menue des Schreibtischs (Wahltaste-Klick auf die freie Flaeche)
; ================================================================
KX_W = 118
KX_N = 8
CKX:    .res 2
CKY:    .res 2
CKH:    .word $FFFF             ; Zeile unter der Maus
CKXI:    .res 2
kx_t:   .addr kx_1, kx_2, kx_3, kx_4, kx_5, kx_6, kx_7, kx_8
kx_te:  .addr kx_1_en, kx_2_en, kx_3_en, kx_4_en, kx_5_en
xf_ui_dkctx:
        lda EVREC+14
        and #$0800
        bne *+3
        rtl
        lda EVREC+12
        cmp #320-KX_W-2
        bcc *+5
        lda #320-KX_W-2
        STAL CKX
        lda EVREC+10
        cmp #184-KX_N*10-4
        bcc *+5
        lda #184-KX_N*10-4
        STAL CKY
        lda #$FFFF
        STAL CKH
        CALL cur_hide
        CALL org0
        jsr kx_draw
        CALL cur_show
@w:     CALL dg_event           ; Taste loslassen
        lda EVREC
        cmp #2
        bne @w
@l:     CALL dg_event
        lda EVREC
        cmp #1
        beq @clk
        cmp #3
        beq @esc
        jsr kx_row
        CMPL CKH
        beq @l
        STAL CKH
        CALL cur_hide
        jsr kx_draw
        CALL cur_show
        bra @l
@esc:   lda #$FFFF
        STAL CKH
        bra @go
@clk:   jsr kx_row
        STAL CKH
@w2:    CALL dg_event
        lda EVREC
        cmp #2
        bne @w2
@go:    CALL orgr
        LDAL CKH
        cmp #0
        bne @n1
        ldx #62                 ; Symbole aufraeumen
        lda #0
@z:     STALX CIOX
        STALX CIOY
        dex
        dex
        bpl @z
        STAL CDKH               ; und Liesmich wieder zeigen
        jsr ic_save
        bra @rd
@n1:    cmp #1
        bne @n2
        CALL redraw_all
        JSLF xf_cal_open        ; Datum und Uhrzeit (gibt es seit langem: Klick auf die Uhr)
        rtl
@n2:    cmp #2
        bne @n3
        CALL redraw_all
        JSLF xf_ds_open         ; Designs
        rtl
@n3:    cmp #3
        bne @n4
        CALL redraw_all
        JSLF xf_ui_readme
        rtl
@n4:    cmp #4
        bne @n5
        jsr kx_casc
        bra @rd
@n5:    cmp #5                  ; 2.4.9: Fensterschatten an/aus
        bne @n6
        LDAL CSHA
        eor #1
        STAL CSHA
        bra @sv
@n6:    cmp #6                  ; Zeiger: naechstes Design
        bne @n7
        LDAL CCUR
        inc a
        cmp #3
        bcc *+5
        lda #0
        STAL CCUR
        CALL cur_hide
        jsr u2_cur
        CALL cur_show
        bra @sv
@n7:    cmp #7                  ; Schreibtisch-Minis an/aus
        bne @rd
        LDAL CMIN
        eor #1
        STAL CMIN
@sv:    jsr u2_save
@rd:    CALL redraw_all
        rtl
; 2.4.8: Fenster stapeln - jedes Fenster 14 Punkte weiter rechts und 12 tiefer als das davor
kx_casc:
        lda #0
        STAL CKXI
@l:     LDAL CKXI
        cmp NWIN
        bcc *+3
        rts
        CALL recaddr
        sta PB
        ldy #R_X
        lda (PB),y
        cmp #320
        bcc *+5
        jmp @nx                 ; (minimiert)
        lda #320                ; x = min(8 + 14 i, 320 - Breite), nicht unter 0
        sec
        ldy #R_W
        sbc (PB),y
        bpl *+5
        lda #0
        STAL CBH
        LDAL CKXI
        ldx #14
        CALL gmul
        clc
        adc #8
        CMPL CBH
        bcc *+6
        LDAL CBH
        ldy #R_X
        sta (PB),y
        lda #186                ; y = min(2 + 12 i, 186 - Hoehe), nicht unter 0
        sec
        ldy #R_H
        sbc (PB),y
        bpl *+5
        lda #0
        STAL CBH
        LDAL CKXI
        ldx #12
        CALL gmul
        clc
        adc #2
        CMPL CBH
        bcc *+6
        LDAL CBH
        ldy #R_Y
        sta (PB),y
        LDAL CKXI               ; oberstes Fenster: Ursprung mitziehen
        inc a
        cmp NWIN
        bne @nx
        ldy #R_Y
        lda (PB),y
        sec
        sbc #WY
        sta DYO
        ldy #R_X
        lda (PB),y
        sec
        sbc #WX
        sta DXO
@nx:    LDAL CKXI
        inc a
        STAL CKXI
        jmp @l
; Zeile unter der Maus -> A ($FFFF keine)
kx_row: lda EVREC+12
        sec
        SBCL CKX
        cmp #KX_W
        bcs @n
        lda EVREC+10
        sec
        SBCL CKY
        sec
        sbc #2
        bcc @n
        ldx #10
        CALL gdiv
        cmp #KX_N
        bcs @n
        rts
@n:     lda #$FFFF
        rts
kx_draw:
        LDAL CKX
        sta RX
        LDAL CKY
        sta RY
        lda #KX_W
        sta RW
        lda #KX_N*10+4
        sta RH
        lda #GRAY
        jsr yC_fill
        lda #0
        jsr yC_bev
        lda #0
        STAL CKXI
@l:     LDAL CKXI
        cmp #KX_N
        bcc *+3
        rts
        CMPL CKH
        bne @nh
        LDAL CKX
        clc
        adc #2
        sta RX
        LDAL CKXI
        ldx #10
        CALL gmul
        clc
        ADCL CKY
        clc
        adc #2
        sta RY
        lda #KX_W-4
        sta RW
        lda #10
        sta RH
        lda #NAVY
        jsr yC_fill
@nh:    jsr uC_clr
        LDAL CKXI
        asl
        tax
        lda LANG
        beq @de
        LDALX kx_te
        bra @t
@de:    LDALX kx_t
@t:     jsr uC_s
        LDAL CKX
        clc
        adc #6
        sta SX
        LDAL CKXI
        ldx #10
        CALL gmul
        clc
        ADCL CKY
        clc
        adc #3
        sta SY
        lda #BLACK
        tax
        LDAL CKXI
        CMPL CKH
        bne *+5
        ldx #WHITE
        txa
        CALL setcolor
        jsr uC_draw
        LDAL CKXI
        inc a
        STAL CKXI
        jmp @l

; ================================================================
; 2.4.7: Autostart. Liegt im Hauptverzeichnis des Startlaufwerks ein Ordner
; AUTOSTART, werden nach dem Start das erste Textdokument darin im Editor
; geoeffnet und das erste Musikstueck gespielt.
; ================================================================
CAUT:   .word 0                 ; 1 = erledigt
CAUM:   .word 0                 ; Musik gefunden
CAUE:   .word 0                 ; Text gefunden
CAUI:   .res 2
aupath: .word 11
        .byte "*:AUTOSTART",0
CAUPM:  .res 130                ; Pfad des Musikstuecks
CAUPE:  .res 130                ; Pfad des Textes
au_run: LDAL CAUT
        beq *+3
        rts
        lda VTON
        ora SHUT
        beq *+3
        rts
        lda #1
        STAL CAUT
        ldx #0
@c:     LDALX aupath
        sta workpath,x
        inx
        inx
        cpx #14
        bcc @c
        lda #workpath
        sta wopen_pb+4
        GSOS $2010,wopen_pb
        bcc *+3
        rts
        lda wopen_pb+2
        sta wdirent_pb+2
        sta wclose_pb+2
        lda #0
        STAL CAUI
@l:     lda #1
        sta wdirent_pb+6
        sta wdirent_pb+8
        GSOS $201C,wdirent_pb
        bcc *+5
        jmp @end
        ; srcpath = workpath + ":" + Name
        ldx #workpath
        ldy #srcpath
        CALL pcopy
        ldx srcpath
        lda #':'
        sep #$20
        .a8
        sta srcpath+2,x
        rep #$20
        .a16
        inx
        ldy #0
@n:     cpy wname+2
        bcs @nd
        lda wname+4,y
        sep #$20
        .a8
        sta srcpath+2,x
        rep #$20
        .a16
        inx
        iny
        cpx #120
        bcc @n
@nd:    stx srcpath
        lda wdirent_pb+16
        cmp #$0004
        beq @txt
        cmp #$00B0
        beq @txt
        cmp #$000F
        beq @nx
        LDAL CAUM               ; alles andere: als Musik versuchen (xf_mu_try prueft selbst)
        bne @nx
        ldx #0
@cm:    lda srcpath,x
        STALX CAUPM
        inx
        inx
        cpx #130
        bcc @cm
        lda #1
        STAL CAUM
        bra @nx
@txt:   LDAL CAUE
        bne @nx
        ldx #0
@ce:    lda srcpath,x
        STALX CAUPE
        inx
        inx
        cpx #130
        bcc @ce
        lda #1
        STAL CAUE
@nx:    LDAL CAUI
        inc a
        STAL CAUI
        cmp #24                 ; hoechstens 24 Eintraege ansehen
        bcs *+5
        jmp @l
@end:   GSOS $2014,wclose_pb
        LDAL CAUE
        beq @m
        ldx #0
@ge:    LDALX CAUPE
        sta srcpath,x
        inx
        inx
        cpx #130
        bcc @ge
        JSLF xf_ed_file
@m:     LDAL CAUM
        beq @rd
        ldx #0
@gm:    LDALX CAUPM
        sta srcpath,x
        inx
        inx
        cpx #130
        bcc @gm
        JSLF xf_mu_try
@rd:    LDAL CAUE
        ORAL CAUM
        beq @r
        CALL redraw_all
@r:     rts

; ================================================================
; 2.4.8: Schach. Der letzte Zug wird nicht mehr als gelbes Feld gezeigt, sondern
; als gelber Rahmen um Start- und Zielfeld, der vier Sekunden blinkt und dann
; verschwindet. xf_ui_scfr: aus xf_sc_draw nach dem Fuellen eines Feldes (RX,RY =
; Ecke, SCDP = Feld). sc_blink: aus xf_ui_tick, zeichnet bei Phasenwechsel neu.
; ================================================================
SCB_T  = 240                    ; Dauer (Ticks)
SCB_P  = 20                     ; halbe Blinkzeit
CSCF:   .word $FFFF             ; zuletzt gesehener Zug
CSCG:   .word $FFFF
CSCT:   .res 2                  ; Tick, zu dem er kam
CSCP:   .word 0                 ; zuletzt gezeichnete Phase (0 aus, 1 an)
CSCA:   .word 0                 ; 1 = es blinkt noch
; Phase jetzt -> A (1 = Rahmen zeigen); setzt CSCA
sc_phase:
        LDAL SCLF               ; neuer Zug? dann laeuft die Zeit neu
        CMPL CSCF
        bne @new
        LDAL SCLT
        CMPL CSCG
        beq @old
@new:   LDAL SCLF
        STAL CSCF
        LDAL SCLT
        STAL CSCG
        pha
        pha
        TOOL $2503
        pla
        plx
        STAL CSCT
        lda #1
        STAL CSCA
@old:   LDAL CSCA
        beq @off
        LDAL CSCF
        cmp #$FFFF
        beq @end
        pha
        pha
        TOOL $2503
        pla
        plx
        sec
        SBCL CSCT
        cmp #SCB_T
        bcs @end
        ldx #SCB_P
        CALL gdiv
        and #1
        eor #1
        rts
@end:   lda #0
        STAL CSCA
@off:   lda #0
        rts
xf_ui_scfr:
        LDAL SCST               ; 2.4.11: Koenig im Schach (oder matt): roter Rahmen um sein Feld
        cmp #2
        beq @k
        cmp #3
        bne @lm
@k:     LDAL SCSTM
        lsr
        lsr
        tax
        LDALX SCKP
        CMPL SCDP
        bne @lm
        lda #7
        jsr sc_frame
        rtl
@lm:    LDAL SCDP
        CMPL SCLF
        beq @y
        CMPL SCLT
        beq @y
        rtl
@y:     jsr sc_phase
        STAL CSCP
        bne *+3
        rtl
        lda #9
        jsr sc_frame
        rtl
; Rahmen in Farbe A um das Feld RX/RY: 2 Punkte breit, innen
sc_frame:
        STAL CSCQ
        lda RX
        pha
        lda RY
        pha
        lda #2
        sta RH
        LDAL CSCQ
        jsr yC_fill             ; oben
        lda 1,s
        clc
        adc #SC_SQ-2
        sta RY
        LDAL CSCQ
        jsr yC_fill             ; unten
        pla
        sta RY
        pha
        lda #SC_SQ
        sta RH
        lda #2
        sta RW
        LDAL CSCQ
        jsr yC_fill             ; links
        lda 3,s
        clc
        adc #SC_SQ-2
        sta RX
        LDAL CSCQ
        jsr yC_fill             ; rechts
        pla
        sta RY
        pla
        sta RX
        lda #SC_SQ
        sta RW
        sta RH
        rts
CSCQ:   .word 0
sc_blink:
        LDAL CSCA
        bne *+3
        rts
        lda WIN
        cmp #SCKIND
        beq *+3
        rts
        lda MENU
        ora DROP
        beq *+3
        rts
        jsr sc_phase
        CMPL CSCP
        bne *+3
        rts
        CALL redraw_win
        rts

; ---------- 2.4.8: ScanDisk/Defragmentierung: Legende fuer die grauen Kaestchen ----------
xf_ui_sklg:
        LDAL SKNC
        cmp #SK_N
        bcc *+3
        rtl
        lda #WX+180
        sta RX
        lda #SK_GY+SK_NR*7+3
        sta RY
        lda #7
        sta RW
        sta RH
        lda #BLACK
        jsr yC_fill
        inc RX
        inc RY
        lda #5
        sta RW
        sta RH
        lda #GRAY
        jsr yC_fill
        jsr uC_clr
        lda #sk_lgx
        ldx #sk_lgx_en
        jsr uC_sl
        lda #WX+190
        sta SX
        lda #SK_GY+SK_NR*7+3
        sta SY
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        rtl

; ================================================================
; 2.4.8: Beim Beenden blendet das Bild aus: alle 16 Paletten ($E19E00..$E19FFF)
; in acht Schritten dunkler, dann Bild schwarz und die Paletten wieder her
; (der Abschiedstext danach braucht die Farben).
; ================================================================
CFPAL:  .res 512
CFST:   .res 2
xf_ui_fade:
        CALL cur_hide
        ldx #510
@s:     lda $E19E00,x
        STALX CFPAL
        dex
        dex
        bpl @s
        lda #8
        STAL CFST
@st:    ldx #510
@p:     lda $E19E00,x
        pha
        and #$000F
        beq @b
        dec a
        beq @b
        dec a
@b:     sta TMP
        lda 1,s
        and #$00F0
        beq @g
        sec
        sbc #$0010
        beq @g
        sec
        sbc #$0010
@g:     ora TMP
        sta TMP
        pla
        and #$0F00
        beq @r
        sec
        sbc #$0100
        beq @r
        sec
        sbc #$0100
@r:     ora TMP
        sta $E19E00,x
        dex
        dex
        bpl @p
        CALL waitvbl
        CALL waitvbl
        LDAL CFST
        dec a
        STAL CFST
        bne @st
        ldx #$7CFE              ; Bild schwarz (Farbe 0)
        lda #0
@c:     sta $E12000,x
        dex
        dex
        bpl @c
        ldx #510
@q:     LDALX CFPAL
        sta $E19E00,x
        dex
        dex
        bpl @q
        rtl

; ================================================================
; 2.4.8: Defragmentieren.
; a) Die Karte zeigt waehrend des Laufs den wahren Zustand jedes Kaestchens
;    (frei / teilweise / belegt) aus der Belegungstabelle im Griff, nicht erst am Ende.
; b) Zusammenschieben auf vollen Datentraegern: Findet df_comp (df.inc) fuer die Datei
;    direkt hinter einer Luecke keinen freien Bereich am Stueck, rueckt xf_ui_dfslide
;    sie Block fuer Block nach vorn. Reihenfolge je Block: Ziel in der Tabelle belegen
;    und Tabelle schreiben - Daten schreiben - Verweis (Ordnereintrag oder Indexblock)
;    schreiben - alten Block (nur im Speicher) freigeben; die Freigabe kommt mit der
;    naechsten Tabelle auf den Datentraeger. Bricht es irgendwo ab, ist die Datei heil,
;    schlimmstenfalls bleiben verlorene Bloecke (ScanDisk R).
;    Nur Dateien mit einem Datenzweig (Seedling, Sapling) und nur auf Datentraegern
;    bis 1600 Bloecke (Disketten) - auf Festplatten wuerde es Stunden dauern.
; Griff: $0000 Tabelle, $2000 Ordnerblock, $2200 Indexblock, $2A00 Datenblock, $5200 Liste.
; ================================================================
DX_MAX = 1600
DX_BN  = 32                     ; Bloecke je Schub
DXT0:   .res 2
DXR:    .res 2
DXQ:    .res 2
DXU:    .res 2
DXW:    .res 2                  ; Tabelle wurde in diesem Aufruf geschrieben
DXBS:   .res 2*DX_BN            ; Zeiger im Index
DXBO:   .res 2*DX_BN            ; alter Block
DXT:    .res 2
DXB:    .res 2                  ; Block, der gerade rueckt
DXTG:   .res 2                  ; sein Ziel
DXLO:   .res 2                  ; ab hier freien Block suchen
DXK:    .res 2                  ; Schluesselblock der Datei
DXDB:   .res 2                  ; Ordnerblock
DXEO:   .res 2                  ; Lage des Eintrags im Griff
DXTY:   .res 2                  ; 1 Seedling, 2 Sapling
DXI:    .res 2
DXMV:   .res 2                  ; gerueckte Bloecke
DXLE:   .res 2                  ; Lage des Listeneintrags im Griff
DXPC:   .word $FFFF             ; Kaestchen, dessen Freigabe noch zu zeichnen ist
DXCN:   .res 2
DXCU:   .res 2
DXCB:   .res 2
dx_bits: .byte $80,$40,$20,$10,$08,$04,$02,$01
; PSRC = Anfang des Griffs
dx_p:   phx
        phy
        LDAL DFHN
        sta PSRC
        LDAL DFHN+2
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
; Bit fuer Block A: Y = Byte, A = Maske
dx_bit: pha
        lsr
        lsr
        lsr
        tay
        pla
        and #$0007
        tax
        LDALX dx_bits
        and #$00FF
        rts
; C=1 wenn Block A frei
dx_isfree:
        jsr dx_bit
        STAL DXT
        jsr dx_p
        lda [PSRC],y
        ANDL DXT
        and #$00FF
        beq @n
        sec
        rts
@n:     clc
        rts
dx_setused:
        jsr dx_dirty
        pha
        jsr dx_bit
        eor #$FFFF
        STAL DXT
        jsr dx_p
        lda [PSRC],y
        ANDL DXT
        sta [PSRC],y
        pla
        jmp dx_show
dx_setfree:
        jsr dx_dirty
        pha
        jsr dx_bit
        STAL DXT
        jsr dx_p
        lda [PSRC],y
        ORAL DXT
        sta [PSRC],y
        pla
; Kaestchen des Blocks A neu bestimmen und zeichnen
dx_show:
        tay
        LDAL SKBPC
        bne *+3
        rts
        tax
        tya
        CALL gdiv
        cmp #SK_N
        bcc *+3
        rts
        jsr dx_state
        jmp dx_draw
; Zustand des Kaestchens A aus der Tabelle -> SKC (A bleibt)
dx_state:
        pha
        ldx #0
        STAL DXCN               ; (Zwischenwert: Kaestchen)
        LDAL SKBPC
        tax
        LDAL DXCN
        CALL gmul
        STAL DXCB               ; erster Block
        lda #0
        STAL DXCN               ; vorhandene Bloecke
        STAL DXCU               ; davon belegt
@l:     LDAL DXCN
        CMPL SKBPC
        bcs @e
        clc
        ADCL DXCB
        CMPL DFTOT
        bcs @e
        jsr dx_isfree
        bcs @f
        LDAL DXCU
        inc a
        STAL DXCU
@f:     LDAL DXCN
        inc a
        STAL DXCN
        bra @l
@e:     ldy #0                  ; 0 frei, 1 teilweise, 2 belegt
        LDAL DXCU
        beq @s
        iny
        CMPL DXCN
        bcc @s
        iny
@s:     pla
        pha
        tax
        tya
        sep #$20
        .a8
        STALX SKC
        rep #$20
        .a16
        pla
        rts
; Kaestchen A zeichnen (nur wenn das Fenster oben liegt)
dx_draw:
        tay
        lda WIN
        cmp #SKKIND
        beq *+3
        rts
        lda PB
        pha
        LDAL SKI
        pha
        tya
        STAL SKI
        lda #0
        JSLF xf_sk_cell
        pla
        STAL SKI
        pla
        sta PB
        rts
; aus df_live (df.inc): Kaestchen SKI verlaesst das Aufleuchten - wahren Zustand setzen
xf_ui_dfst:
        LDAL SKI
        jsr dx_state
        pha
        jsr dx_time
        pla
        rtl
; aus df_setfree (df.inc), vor dem Aendern des Bits: Block A wird frei. Das Kaestchen
; wird gezeichnet, sobald das naechste Freigeben ein anderes trifft (A, X, Y bleiben)
xf_ui_dffr:
        pha
        phx
        phy
        tay
        LDAL SKBPC
        beq @r
        tax
        tya
        CALL gdiv
        CMPL DXPC
        beq @r
        pha
        LDAL DXPC
        cmp #SK_N
        bcs @n
        jsr dx_state
        jsr dx_draw
@n:     pla
        STAL DXPC
@r:     ply
        plx
        pla
        rtl
; niedrigster freier Block ab DXLO -> A, DXLO. C=1 keiner
dx_low: LDAL DXLO
@l:     CMPL DFTOT
        bcs @no
        pha
        jsr dx_isfree
        pla
        bcs @y
        inc a
        bra @l
@y:     STAL DXLO
        clc
        rts
@no:    sec
        rts
; Zeiger i (DXI) im Indexblock bei Griff+$2200 -> A
dx_ptr: jsr dx_p
        LDAL DXI
        clc
        adc #$2200+256
        tay
        lda [PSRC],y
        and #$00FF
        xba
        pha
        LDAL DXI
        clc
        adc #$2200
        tay
        lda [PSRC],y
        and #$00FF
        ora 1,s
        plx
        cmp #0
        rts
; ================================================================
; 2.4.9: Besitzerkarte. Je Block ein Wort: Nummer des Listeneintrags + 1 (0 = gehoert
; keiner Datei der Liste: Ordner, Systembloecke, frei). Einmal je df_comp aufgebaut
; (ein Lesezugriff je Datei, bei grossen Dateien je Teilindex einer mehr), danach bei
; jedem Ruecken mitgefuehrt. Ersetzt die Suche durch alle Indexbloecke je Luecke.
; Der Griff (2 Bytes je Block, bis 128 KB) darf eine Bankgrenze kreuzen: Zugriff ueber PDST.
; ================================================================
DXX:    .res 2
DXJ:    .res 2
DXMH:   .res 4                  ; Griff der Karte (0 = keiner)
DXMB:   .res 4                  ; Anfang
DXMN:   .res 2                  ; Bloecke, fuer die sie reicht
DXMOK:  .res 2                  ; 1 = Karte stimmt
DXMM:   .res 2                  ; DFMOV, als sie zuletzt stimmte
DXID:   .res 2                  ; Nummer+1 der Datei, die gerade rueckt
DXDC:   .word $FFFF             ; Ordnerblock, der bei $2000 liegt (nur beim Aufbau)
DXTHO:  .res 2                  ; 1 = ausfuehrlich (grosse Datentraeger)
DXIX:   .res 2                  ; Indexblock, dessen Zeiger gerade umgestellt werden
DXJ2:   .res 2
DXD0:   .word $FFFF             ; geaenderte Bloecke der Belegungstabelle: erster, letzter
DXD1:   .res 2
; C=0: Block-fuer-Block-Ruecken ist an (Disketten immer, sonst nur "ausfuehrlich")
dx_on:  LDAL DFTOT
        cmp #DX_MAX+1
        bcc @y
        LDAL DXTHO
        beq @n
@y:     clc
        rts
@n:     sec
        rts
; Karte freigeben
dx_mfree:
        LDAL DXMH
        ORAL DXMH+2
        beq @r
        LDAL DXMH+2
        pha
        LDAL DXMH
        pha
        TOOL $1002
        lda #0
        STAL DXMH
        STAL DXMH+2
        STAL DXMOK
@r:     rts
; PDST -> Eintrag des Blocks A
dx_mp:  pha
        LDAL DXMB+2
        sta PDST+2
        pla
        asl
        bcc @a
        inc PDST+2
@a:     clc
        ADCL DXMB
        sta PDST
        bcc @b
        inc PDST+2
@b:     rts
; Block A gehoert DXID
dx_mset:
        CMPL DXMN
        bcs @r
        jsr dx_mp
        LDAL DXID
        sta [PDST]
@r:     rts
; Block A gehoert niemandem
dx_mclr:
        CMPL DXMN
        bcs @r
        jsr dx_mp
        lda #0
        sta [PDST]
@r:     rts
; Karte anlegen (wenn noetig) und aufbauen. C=1: kein Speicher
dx_mbuild:
        lda #0
        STAL DXMOK
        LDAL DXMH
        ORAL DXMH+2
        beq @new
        LDAL DXMN
        CMPL DFTOT
        beq @have
        jsr dx_mfree
@new:   pha
        pha
        LDAL DFTOT              ; 2 Bytes je Block
        asl
        tax
        lda #0
        rol
        pha
        phx
        lda USERID
        pha
        pea $C000               ; fest, gesperrt (darf Bankgrenzen kreuzen)
        pea $0000
        pea $0000
        TOOL $0902
        pla
        STAL DXMH
        pla
        STAL DXMH+2
        bcc @got
        lda #0
        STAL DXMH
        STAL DXMH+2
        sec
        rts
@got:   LDAL DFTOT
        STAL DXMN
@have:  LDAL DXMH               ; Griff -> Anfang
        sta PDST
        LDAL DXMH+2
        sta PDST+2
        ldy #2
        lda [PDST],y
        STAL DXMB+2
        lda [PDST]
        STAL DXMB
        lda #0                  ; leeren
        STAL DXJ
@z:     LDAL DXJ
        CMPL DXMN
        bcs @zd
        jsr dx_mp
        lda #0
        sta [PDST]
        LDAL DXJ
        inc a
        STAL DXJ
        bne @z
@zd:    lda #$FFFF
        STAL DXDC
        lda #0
        STAL DXJ
@f:     LDAL DXJ
        CMPL DFTN
        bcs @fd
        jsr dx_mfile
        LDAL DXJ
        inc a
        STAL DXJ
        bra @f
@fd:    lda #$FFFF
        STAL DXDC
        jsr dx_mdirs            ; 2.4.10: Unterverzeichnis-Bloecke
        lda #1
        STAL DXMOK
        LDAL DFMOV
        STAL DXMM
        clc
        rts
; Bloecke der Datei DXJ (Listeneintrag) in die Karte. Unlesbares bleibt unbekannt
dx_mfile:
        LDAL DXJ
        inc a
        STAL DXID
        dec a
        asl
        asl
        asl
        clc
        adc #$5200
        tay
        jsr dx_p
        lda [PSRC],y
        STAL DXK
        iny
        iny
        lda [PSRC],y
        pha                     ; belegte Bloecke
        iny
        iny
        lda [PSRC],y
        STAL DXDB
        iny
        iny
        lda [PSRC],y
        STAL DXEO
        LDAL DXK
        jsr dx_mset
        pla
        cmp #2
        bcs *+3
        rts                     ; Seedling
        LDAL DXDB               ; Art aus dem Ordnereintrag
        CMPL DXDC
        beq @dc
        ldx #$2000
        JSLF xf_df_rd
        bcc *+3
        rts
        LDAL DXDB
        STAL DXDC
@dc:    jsr dx_p
        LDAL DXEO
        tay
        lda [PSRC],y
        and #$00F0
        cmp #$0020
        beq @sap
        cmp #$0030
        beq @tree
        rts                     ; erweitert u. a.: nur der Schluesselblock
@sap:   LDAL DXK
        ldx #$2200
        JSLF xf_df_rd
        bcc *+3
        rts
        jmp dx_mix
@tree:  LDAL DXK
        ldx #$2600
        JSLF xf_df_rd
        bcc *+3
        rts
        lda #0
        STAL DXJ2
@t:     jsr dx_ptrm
        beq @tn
        CMPL DFTOT
        bcs @tn
        pha
        jsr dx_mset
        pla
        ldx #$2200
        JSLF xf_df_rd
        bcs @tn
        jsr dx_mix
@tn:    LDAL DXJ2
        inc a
        STAL DXJ2
        cmp #256
        bcc @t
        rts
; alle Zeiger des Indexblocks bei $2200 -> DXID
dx_mix: lda #0
        STAL DXI
@p:     jsr dx_ptr
        beq @n
        jsr dx_mset
@n:     LDAL DXI
        inc a
        STAL DXI
        cmp #256
        bcc @p
        rts
; Zeiger DXJ2 im Hauptindex bei Griff+$2600 -> A
dx_ptrm:
        jsr dx_p
        LDAL DXJ2
        clc
        adc #$2600+256
        tay
        lda [PSRC],y
        and #$00FF
        xba
        pha
        LDAL DXJ2
        clc
        adc #$2600
        tay
        lda [PSRC],y
        and #$00FF
        ora 1,s
        plx
        cmp #0
        rts
; Karte gueltig machen. C=1: geht nicht
dx_mchk:
        LDAL DXMOK
        beq @b
        LDAL DFMOV
        CMPL DXMM
        beq @ok
@b:     jmp dx_mbuild
@ok:    clc
        rts
; Besitzer des Blocks DXX -> DXLE (Lage des Listeneintrags). C=1 keiner
dx_own2:
        lda #0
        STAL DXDIR
        jsr dx_mchk
        bcs @no
        LDAL DXX
        CMPL DXMN
        bcs @no
        jsr dx_mp
        lda [PDST]
        beq @no
        cmp #DX_DIR
        beq @dir
        dec a
        asl
        asl
        asl
        clc
        adc #$5200
        STAL DXLE
        clc
        rts
@dir:   lda #1
        STAL DXDIR
        sec
        rts
@no:    sec
        rts
; aus df_comp (df.inc) nach df_tmov: Datei DFCI liegt jetzt woanders
xf_ui_dfmapf:
        LDAL DXMOK
        beq @r
        LDAL DFCI
        inc a
        STAL DXID
        lda #0
        STAL DXJ
@c:     LDAL DXJ                ; ihre alten Bloecke austragen
        CMPL DXMN
        bcs @cd
        jsr dx_mp
        lda [PDST]
        CMPL DXID
        bne @cn
        lda #0
        sta [PDST]
@cn:    LDAL DXJ
        inc a
        STAL DXJ
        bne @c
@cd:    lda #$FFFF
        STAL DXDC
        LDAL DFCI
        STAL DXJ
        jsr dx_mfile
        lda #$FFFF
        STAL DXDC
        LDAL DFMOV
        STAL DXMM
@r:     rtl
; Belegungstabelle: nur die geaenderten Bloecke schreiben. C=1 Fehler
dx_dirty:
        pha
        xba
        lsr
        lsr
        lsr
        lsr
        and #$000F
        tax
        LDAL DXD0
        cmp #$FFFF
        bne @h
        txa
        STAL DXD0
        STAL DXD1
        pla
        rts
@h:     txa
        CMPL DXD0
        bcs *+6
        STAL DXD0
        CMPL DXD1
        bcc *+6
        STAL DXD1
        pla
        rts
dx_wbm: LDAL DXD0
        cmp #$FFFF
        beq @ok
@l:     LDAL DXD0
        xba                     ; * 512
        asl
        tax
        LDAL DXD0
        clc
        ADCL DFBM0
        JSLF xf_df_wr
        bcs @r
        LDAL DXD0
        CMPL DXD1
        bcs @e
        inc a
        STAL DXD0
        bra @l
@e:     lda #$FFFF
        STAL DXD0
@ok:    clc
@r:     rts
; aus df_comp (df.inc), vor der Suche nach einer passenden Datei: bei "ausfuehrlich" auf
; grossen Datentraegern immer zuerst nachruecken. C=0: etwas gerueckt
xf_ui_dfpre:
        LDAL DFTOT
        cmp #DX_MAX+1
        bcc @n
        LDAL DXTHO
        bne xf_ui_dfslide
@n:     sec
        rtl
; Datei direkt hinter der Luecke blockweise nach vorn. C=0: etwas gerueckt
xf_ui_dfslide:
        jsr dx_on
        bcc *+3
        rtl
        LDAL DXPH               ; Restzeit: Beginn des Zusammenschiebens merken
        bne @p
        lda #1
        STAL DXPH
        LDAL DFHB
        STAL DXH0
        lda #0                  ; so viele Bloecke liegen hinter der ersten Luecke: jeder rueckt einmal
        STAL DXCD
        STAL DXCT
        LDAL DFHB
        STAL DXJ
@cnt:   LDAL DXJ
        CMPL DFLU
        beq *+4
        bcs @cnd
        jsr dx_isfree
        bcs @cnn
        INCL DXCT
@cnn:   LDAL DXJ
        inc a
        STAL DXJ
        bne @cnt
@cnd:   jsr dx_tick
        STAL DXT1S
        txa
        STAL DXT1S+2
@p:     LDAL DFHB
        clc
        ADCL DFHL
        STAL DXX
        jsr dx_own2             ; wem gehoert der Block direkt hinter der Luecke?
        bcc @file
        LDAL DXDIR              ; 2.4.10: ein Verzeichnisblock rueckt als Ganzes
        bne *+4
        sec
        rtl
        jsr dx_dmove
        php
        jsr dx_time
        plp
        rtl
@file:  LDAL DFHB
        STAL DXLO
        lda #0
        STAL DXBK
        jsr dx_move
        php
        jsr dx_time
        plp
        rtl
; Datei des Listeneintrags DXLE Block fuer Block in die niedrigsten freien Bloecke ab DXLO.
; DXBK=0: nur nach vorn (Bloecke, die schon weiter vorn liegen, bleiben). DXBK=1: alle
; Bloecke (auch nach hinten - zum Auslagern ans Ende). DXBK=2: nur Bloecke bis DXBL nach
; hinten. Seedling, Sapling und (2.4.9) Baumdateien. C=0: etwas gerueckt
; Reihenfolge je Block/Schub: Ziel in der Tabelle belegen und Tabelle schreiben - Daten
; schreiben - Verweis schreiben - alten Block (im Speicher) freigeben.
dx_move:
        lda #0
        STAL DXMV
        STAL DXW
        LDAL DXLE
        sec
        sbc #$5200
        lsr
        lsr
        lsr
        inc a
        STAL DXID
        LDAL DXLE
        tay
        jsr dx_p
        lda [PSRC],y
        STAL DXK
        iny
        iny
        iny
        iny
        lda [PSRC],y
        STAL DXDB
        iny
        iny
        lda [PSRC],y
        STAL DXEO
        LDAL DXDB
        ldx #$2000
        JSLF xf_df_rd
        bcc *+5
        jmp dx_fail
        jsr dx_p
        LDAL DXEO
        tay
        lda [PSRC],y
        and #$00F0
        lsr
        lsr
        lsr
        lsr
        STAL DXTY
        beq @no
        cmp #4
        bcs @no
        tya
        clc
        adc #$11
        tay
        lda [PSRC],y
        CMPL DXK
        beq @go
@no:    sec
        rts
@go:    ; --- Schluesselblock (bei Baumdateien: der Hauptindex) ---
        LDAL DXK
        STAL DXIX
        ldx #$2200
        JSLF xf_df_rd
        bcc *+5
        jmp dx_fail
        jsr dx_low
        bcc @k1
        LDAL DXBK               ; (auslagern und kein Platz: gar nicht erst anfangen)
        bne *+5
        jmp @data
        sec
        rts
@k1:    STAL DXTG
        LDAL DXBK
        bne @k2
        LDAL DXTG
        CMPL DXK
        bcc *+5
        jmp @data
@k2:    LDAL DXBK               ; (2: nur Bloecke bis DXBL)
        cmp #2
        bne @k3
        LDAL DXBL
        CMPL DXK
        bcc @data
@k3:    LDAL DXTG
        jsr dx_setused
        jsr dx_wbm
        bcc *+5
        jmp dx_fail
        LDAL DXTG
        ldx #$2200
        JSLF xf_df_wr
        bcc *+5
        jmp dx_fail
        jsr dx_p                ; Ordnereintrag auf den neuen Schluesselblock
        LDAL DXEO
        clc
        adc #$11
        tay
        LDAL DXTG
        sta [PSRC],y
        LDAL DXDB
        ldx #$2000
        JSLF xf_df_wr
        bcc *+5
        jmp dx_fail
        LDAL DXK
        jsr dx_setfree
        LDAL DXK
        jsr dx_mclr
        LDAL DXTG
        STAL DXK
        STAL DXIX
        jsr dx_mset
        jsr dx_p                ; Liste
        LDAL DXLE
        tay
        LDAL DXK
        sta [PSRC],y
        LDAL DXMV
        inc a
        STAL DXMV
        INCL DXCD
@data:  LDAL DXTY
        cmp #2
        bne @d3
        jsr dx_dl               ; Sapling: die Datenbloecke
        bcc *+5
        jmp dx_fail
        jmp @done
@d3:    cmp #3
        beq *+5
        jmp @done
        ; --- Baumdatei: Hauptindex nach $2600, dann je Teilindex: erst der Teilindex
        ;     selbst (Verweis steht im Hauptindex), dann seine Datenbloecke ---
        jsr dx_p
        ldy #$2200
@cm:    lda [PSRC],y
        pha
        tya
        clc
        adc #$0400
        tay
        pla
        sta [PSRC],y
        tya
        sec
        sbc #$0400-2
        tay
        cpy #$2400
        bcc @cm
        lda #0
        STAL DXJ2
@tj:    LDAL DFAB
        beq *+5
        jmp @done
        jsr dx_ptrm
        bne *+5
        jmp @tn
        CMPL DFTOT
        bcc *+5
        jmp @tn
        STAL DXIX
        ldx #$2200
        JSLF xf_df_rd
        bcc *+5
        jmp dx_fail
        jsr dx_low
        bcc *+5
        jmp @td
        STAL DXTG
        LDAL DXBK
        beq @t0
        cmp #2
        bne @t1
        LDAL DXBL
        CMPL DXIX
        bcs *+5
        jmp @td
        bra @t1
@t0:    LDAL DXTG
        CMPL DXIX
        bcc *+5
        jmp @td
@t1:    LDAL DXTG
        jsr dx_setused
        jsr dx_wbm
        bcc *+5
        jmp dx_fail
        LDAL DXTG
        ldx #$2200
        JSLF xf_df_wr
        bcc *+5
        jmp dx_fail
        jsr dx_p                ; Hauptindex: Zeiger DXJ2 -> neuer Teilindex
        LDAL DXJ2
        clc
        adc #$2600
        tay
        sep #$20
        .a8
        LDAL DXTG
        sta [PSRC],y
        rep #$20
        .a16
        LDAL DXJ2
        clc
        adc #$2600+256
        tay
        sep #$20
        .a8
        LDAL DXTG+1
        sta [PSRC],y
        rep #$20
        .a16
        LDAL DXK
        ldx #$2600
        JSLF xf_df_wr
        bcc *+5
        jmp dx_fail
        LDAL DXIX
        jsr dx_setfree
        LDAL DXIX
        jsr dx_mclr
        LDAL DXTG
        STAL DXIX
        jsr dx_mset
        LDAL DXMV
        inc a
        STAL DXMV
        INCL DXCD
        lda #1
        STAL DXW
@td:    jsr dx_dl
        bcc *+5
        jmp dx_fail
@tn:    LDAL DXJ2
        inc a
        STAL DXJ2
        cmp #256
        bcs *+5
        jmp @tj
@done:  LDAL DXMV
        ORAL DXW
        beq @none
        jsr dx_wbm              ; Freigaben (und unbenutzte Ziele) auf den Datentraeger
        bcs dx_fail
        LDAL DXMV
        beq @none
        LDAL DFMOV
        inc a
        STAL DFMOV
        STAL DXMM
        clc
        rts
@none:  sec
        rts
dx_fail:
        lda #1                  ; Lese-/Schreibfehler: aufhoeren (der Stand auf dem Datentraeger ist heil)
        STAL DFAB
        LDAL DFERR
        inc a
        STAL DFERR
        lda #0                  ; die Karte gilt nicht mehr
        STAL DXMOK
        sec
        rts
; Datenbloecke des Indexblocks DXIX (liegt bei $2200), in Schueben: so viele, wie ab dem
; niedrigsten freien Block am Stueck frei sind (hoechstens DX_BN). Je Schub: Ziele belegen
; + Tabelle schreiben, Daten schreiben, EINMAL den Indexblock schreiben, Quellen freigeben.
; C=1: Lese-/Schreibfehler. Esc setzt DFAB (C=0)
dx_dl:  lda #0
        STAL DXI
@bt:    LDAL DXI
        cmp #256
        bcc *+5
        jmp @ok
        jsr dx_low              ; freier Lauf ab DXT0, Laenge DXR
        bcc *+5
        jmp @ok
        STAL DXT0
        lda #0
        STAL DXR
@rl:    LDAL DXR
        cmp #DX_BN
        bcs @rd
        clc
        ADCL DXT0
        CMPL DFTOT
        bcs @rd
        jsr dx_isfree
        bcc @rd
        LDAL DXR
        inc a
        STAL DXR
        bra @rl
@rd:    lda #0                  ; Ziele belegen
        STAL DXQ
@ru:    LDAL DXQ
        CMPL DXR
        bcs @rw
        clc
        ADCL DXT0
        jsr dx_setused
        LDAL DXQ
        inc a
        STAL DXQ
        bra @ru
@rw:    lda #1
        STAL DXW
        jsr dx_wbm
        bcc *+5
        jmp @err
        lda #0                  ; Daten kopieren
        STAL DXQ
@cp:    LDAL DXQ
        CMPL DXR
        bcc *+5
        jmp @ix
        LDAL DXI
        cmp #256
        bcc *+5
        jmp @ix
        jsr dx_ptr
        bne *+5
        jmp @cn
        STAL DXB
        CMPL DFTOT
        bcc *+5
        jmp @cn                 ; (unsinniger Zeiger: liegen lassen)
        LDAL DXQ                ; Ziel dieses Blocks
        clc
        ADCL DXT0
        STAL DXTG
        LDAL DXBK
        bne @c1
        LDAL DXTG
        CMPL DXB
        bcs @cn                 ; liegt schon weiter vorn
@c1:    LDAL DXBK
        cmp #2
        bne @c2
        LDAL DXBL
        CMPL DXB
        bcc @cn
@c2:    LDAL DXB
        ldx #$2A00
        JSLF xf_df_rd
        bcc *+5
        jmp @err
        LDAL DXTG
        ldx #$2A00
        JSLF xf_df_wr
        bcc *+5
        jmp @err
        LDAL DXQ                ; merken: Zeiger DXI -> Ziel, alter Block
        asl
        tax
        LDAL DXI
        STALX DXBS
        LDAL DXB
        STALX DXBO
        LDAL DXQ
        inc a
        STAL DXQ
@cn:    LDAL DXI
        inc a
        STAL DXI
        jmp @cp
@ix:    LDAL DXQ                ; DXQ Bloecke kopiert
        STAL DXU
        bne *+5
        jmp @fr0
        lda #0                  ; Zeiger umstellen
        STAL DXQ
@pz:    LDAL DXQ
        CMPL DXU
        bcs @pw
        asl
        tax
        LDALX DXBS
        pha
        LDAL DXQ
        clc
        ADCL DXT0
        STAL DXTG
        jsr dx_p
        pla
        pha
        clc
        adc #$2200
        tay
        sep #$20
        .a8
        LDAL DXTG
        sta [PSRC],y
        rep #$20
        .a16
        pla
        clc
        adc #$2200+256
        tay
        sep #$20
        .a8
        LDAL DXTG+1
        sta [PSRC],y
        rep #$20
        .a16
        LDAL DXQ
        inc a
        STAL DXQ
        bra @pz
@pw:    LDAL DXIX               ; der eine Schreibzugriff, der den Schub gueltig macht
        ldx #$2200
        JSLF xf_df_wr
        bcc *+5
        jmp @err
        lda #0                  ; Quellen freigeben (im Speicher), Karte nachfuehren
        STAL DXQ
@fq:    LDAL DXQ
        CMPL DXU
        bcs @fr0
        asl
        tax
        LDALX DXBO
        pha
        jsr dx_setfree
        pla
        jsr dx_mclr
        LDAL DXQ
        clc
        ADCL DXT0
        jsr dx_mset
        LDAL DXMV
        inc a
        STAL DXMV
        INCL DXCD
        LDAL DXQ
        inc a
        STAL DXQ
        bra @fq
@fr0:   LDAL DXU                ; nicht gebrauchte Ziele wieder frei
        STAL DXQ
@fu:    LDAL DXQ
        CMPL DXR
        bcs @fe
        clc
        ADCL DXT0
        jsr dx_setfree
        LDAL DXQ
        inc a
        STAL DXQ
        bra @fu
@fe:    LDAL DXT0               ; der Lauf ist verbraucht oder wieder frei: von vorn suchen
        STAL DXLO
        LDAL DXU
        bne *+5
        jmp @ok                 ; nichts mehr zu ruecken (Rest liegt schon vorn)
        jsr dx_time
        JSLF xf_df_esc
        bcs @ab
        jmp @bt
@ab:    lda #1
        STAL DFAB
@ok:    clc
        rts
@err:   sec
        rts

; 2.4.8: nach df_comp. C=1: noch eine Runde Zusammenlegen + Zusammenschieben (hoechstens
; DX_RN weitere, und nur wenn die letzte etwas bewegt hat)
DX_RN  = 6
DXRD:   .word 0
DXLM:   .word 0
xf_ui_dfagain:
        LDAL DFAB
        bne @end
        LDAL DFERR
        bne @end
        LDAL DXRD               ; letzte Runde: nichts mehr auslagern (danach kaeme kein
        cmp #DX_RN              ; Zusammenschieben mehr)
        bcs @end
        jsr dx_gather
        LDAL DFAB
        bne @end
        LDAL DFERR
        bne @end
        LDAL DFMOV
        CMPL DXLM
        beq @end
        STAL DXLM
        LDAL DXRD
        inc a
        STAL DXRD
        lda #0
        STAL DXMOK
        STAL DXPH
        lda #$FFFF
        STAL DXFP
        lda #1                  ; (Fortschrittsbalken der ersten Runde nicht noch einmal)
        STAL DFPASS
        jsr dx_p                ; Merktabelle "Ordnerblock schon gesehen" ($3000..$4FFF im Griff)
        ldy #$3000              ; loeschen - sonst bleibt die Dateiliste der naechsten Runde leer
        lda #0
@z:     sta [PSRC],y
        iny
        iny
        cpy #$5000
        bcc @z
        sec
        rtl
@end:   lda #0
        STAL DXRD
        STAL DXLM
        STAL DXG3
        clc
        rtl

; 2.4.8: Dateien, die nach dem Zusammenschieben noch in Stuecken liegen (kein Platz am Stueck).
; a) Passt die Datei ganz in den freien Bereich am Ende: dorthin (am Stueck) - die naechste
;    Runde schiebt sie wieder nach vorn.
; b) Sonst die fremden Dateien, die zwischen ihren Stuecken liegen, ans Ende auslagern,
;    solange sie dort Platz haben - dann rueckt die naechste Runde die Stuecke zusammen.
DXBK:   .word 0
DXGE:   .word 0                 ; Listeneintrag der Datei
DXGK:   .word 0                 ; ihr Schluesselblock
DXGN:   .word 0                 ; Bloecke
DXGA:   .word 0                 ; niedrigster
DXGZ:   .word 0                 ; hoechster
DXGB:   .word 0
DXGT:   .word 0                 ; Anfang des freien Bereichs am Ende
DXGF:   .word 0                 ; seine Laenge
DXGS:   .word 0
dx_gather:
        LDAL DFTOT
        cmp #DX_MAX+1
        bcc *+3
        rts
        jsr dx_mchk             ; (baut die Karte, bevor eine Datei geladen ist)
        bcc *+3
        rts
        lda #0
        STAL DXGE
@fl:    LDAL DFAB
        bne @x
        LDAL DXGE
        CMPL DFTN
        bcs @x
        jsr dx_gone
        LDAL DXGE
        inc a
        STAL DXGE
        bra @fl
@x:     rts
; eine Datei (DXGE)
dx_gone:
        jsr dx_gld
        bcc *+3
        rts
        LDAL DXGX               ; in Stuecken?
        sec
        SBCL DXGM
        inc a
        CMPL DXGN
        bne *+3
        rts
        jsr dx_tail
        LDAL DXGF
        CMPL DXGN
        bcc @b
        jsr dx_gle              ; a) ganz ans Ende
        STAL DXLE
        LDAL DXGT
        STAL DXLO
        lda #1
        STAL DXBK
        jsr dx_move
        lda #0
        STAL DXBK
        rts
        ; b) hinter dem Ende eines Stuecks (DXGA) so viele Bloecke freiraeumen, wie die Datei
        ;    dahinter noch hat (m): Fenster DXGA < Block < DXGZ = DXGA+m+1. Die fremden
        ;    Dateien im Fenster wandern ans Ende, dann ruecken die hinteren Stuecke heran.
        ;    Versucht wird jedes Stueckende von vorn nach hinten; das erste, das geht, gilt.
@b:     LDAL DXGM
        STAL DXGP
@cand:  LDAL DXGP
        STAL DXGB
@pe:    LDAL DXGB
        inc a
        STAL DXGB
        jsr dx_inx
        bcs @pe
        LDAL DXGB
        dec a
        STAL DXGA
        CMPL DXGX
        bcc *+5
        jmp dx_gfront           ; kein Stueckende mehr: c)
        jsr dx_gwin
        jsr dx_gpre
        bcc @b0
        jsr dx_gld              ; naechstes Stueck
        bcc *+3
        rts
        LDAL DXGA
        STAL DXGB
@nb:    LDAL DXGB
        inc a
        STAL DXGB
        jsr dx_inx
        bcc @nb
        LDAL DXGB
        STAL DXGP
        bra @cand
@b0:    jsr dx_gld
        bcc *+3
        rts
        LDAL DXGA               ; erster fremder Block im Fenster
        STAL DXGB
@s:     LDAL DXGB
        inc a
        STAL DXGB
        CMPL DXGZ
        bcc @s1
        jsr dx_gle              ; nichts Fremdes mehr im Fenster: die Stuecke heranruecken
        STAL DXLE
        LDAL DXGA
        STAL DXLO
        lda #0
        STAL DXBK
        jmp dx_move
@s1:    jsr dx_isfree
        bcs @s
        jsr dx_inx
        bcs @s
        LDAL DXGB
        STAL DXX
        jsr dx_own2             ; (liest fremde Indexbloecke nach $2200)
        bcs @r
        LDAL DXLE
        tay
        jsr dx_p
        iny
        iny
        lda [PSRC],y
        STAL DXGS
        jsr dx_tail
        LDAL DXGF
        CMPL DXGS
        bcc @r
        LDAL DXGT
        STAL DXLO
        lda #1
        STAL DXBK
        jsr dx_move
        php
        lda #0
        STAL DXBK
        plp
        bcs @r
        LDAL DFAB
        bne @r
        jmp @b0                 ; die Datei selbst wieder laden, weiter suchen
@r:     rts
; c) Geht b) nirgends: das kleine vordere Stueck ans Ende auslagern (hoechstens zweimal je
;    Lauf). Beim naechsten Zusammenschieben rueckt alles davor nach, und die Datei holt
;    ihre ausgelagerten Bloecke direkt vor ihr grosses Stueck zurueck.
DXG3:   .word 0
DXBL:   .word 0
dx_gfront:
        LDAL DXG3
        cmp #2
        bcc *+5
        jmp @r
        jsr dx_gld
        bcc *+5
        jmp @r
        LDAL DXGM
        STAL DXGB
@pe:    LDAL DXGB
        inc a
        STAL DXGB
        jsr dx_inx
        bcs @pe
        LDAL DXGB
        dec a
        STAL DXGA
        STAL DXBL
        jsr dx_gwin
        LDAL DXGZ               ; m = Bloecke dahinter, q = Bloecke im vorderen Stueck
        sec
        SBCL DXGA
        dec a
        STAL DXGS
        LDAL DXGN
        sec
        SBCL DXGS
        STAL DXGS
        asl
        CMPL DXGN
        beq *+4
        bcs @r
        jsr dx_tail
        LDAL DXGF
        CMPL DXGS
        bcc @r
        jsr dx_gle
        STAL DXLE
        LDAL DXGT
        STAL DXLO
        lda #2
        STAL DXBK
        jsr dx_move
        lda #0
        STAL DXBK
        LDAL DXG3
        inc a
        STAL DXG3
@r:     rts
; Fenster zu DXGA: DXGZ = DXGA + m + 1 (m = Bloecke der Datei hinter DXGA),
; DXGI = Bloecke der Datei im Fenster. Der Index der Datei liegt bei $2200
dx_gwin:
        lda #0
        STAL DXGI
        LDAL DXGA
        inc a
        STAL DXGZ
        LDAL DXGK
        jsr @m
        lda #0
        STAL DXI
@p:     jsr dx_ptr
        beq @n
        jsr @m
@n:     LDAL DXI
        inc a
        STAL DXI
        cmp #256
        bcc @p
        LDAL DXGK
        jsr @w
        lda #0
        STAL DXI
@q:     jsr dx_ptr
        beq @o
        jsr @w
@o:     LDAL DXI
        inc a
        STAL DXI
        cmp #256
        bcc @q
        rts
@m:     CMPL DXGA
        bcc @mr
        beq @mr
        LDAL DXGZ
        inc a
        STAL DXGZ
@mr:    rts
@w:     jsr dx_rng
        bcc @mr
        LDAL DXGI
        inc a
        STAL DXGI
        rts
; liegt A echt zwischen DXGA und DXGZ? C=1 ja
dx_rng: CMPL DXGA
        bcc @n
        beq @n
        CMPL DXGZ
        bcs @n
        sec
        rts
@n:     clc
        rts
; Vorpruefung fuer b): alle Dateien, die Bloecke im Fenster haben, muessen zusammen ans
; Ende passen, und es darf dort nichts liegen, was keiner Datei der Liste gehoert
; (Ordner, Teilindex grosser Dateien). C=0 geht
DXGR:   .word 0                 ; fremde Bloecke im Fenster, die Dateien der Liste gehoeren
DXGC:   .word 0
DXGQ:   .word 0
DXGI:   .word 0
DXGM:   .word 0                 ; niedrigster / hoechster Block der Datei
DXGX:   .word 0
DXGP:   .word 0
DXGU:   .word 0
dx_gpre:
        lda #0                  ; belegte Bloecke im Fenster zaehlen
        STAL DXGU
        LDAL DXGA
        STAL DXGB
@c:     LDAL DXGB
        inc a
        STAL DXGB
        CMPL DXGZ
        bcs @ce
        jsr dx_isfree
        bcs @c
        LDAL DXGU
        inc a
        STAL DXGU
        bra @c
@ce:    jsr dx_tail             ; schon die fremden Bloecke allein zu viel? (ohne Lesezugriff)
        LDAL DXGU
        sec
        SBCL DXGI
        bne *+5
        jmp @no                 ; (nichts Fremdes im Fenster und doch in Stuecken: nichts zu tun)
        CMPL DXGF
        beq *+4
        bcc *+5
        jmp @no
        lda #0
        STAL DXGS
        STAL DXGR
        STAL DXJ
@f:     LDAL DXJ
        CMPL DFTN
        bcc *+5
        jmp @e
        CMPL DXGE
        bne *+5
        jmp @nx
        asl
        asl
        asl
        clc
        adc #$5200
        tay
        jsr dx_p
        iny
        iny
        lda [PSRC],y
        STAL DXGQ
        dey
        dey
        lda #0
        STAL DXGC
        lda [PSRC],y
        pha
        jsr dx_rng
        bcc @k0
        lda #1
        STAL DXGC
@k0:    pla
        tax
        LDAL DXGQ
        cmp #2
        bcc @sm
        txa
        ldx #$2200
        JSLF xf_df_rd
        bcc *+3
        rts
        lda #0
        STAL DXI
@p:     jsr dx_ptr
        beq @pn
        jsr dx_rng
        bcc @pn
        LDAL DXGC
        inc a
        STAL DXGC
@pn:    LDAL DXI
        inc a
        STAL DXI
        cmp #256
        bcc @p
@sm:    LDAL DXGC
        beq @nx
        clc
        ADCL DXGR
        STAL DXGR
        LDAL DXGQ
        clc
        ADCL DXGS
        STAL DXGS
@nx:    LDAL DXJ
        inc a
        STAL DXJ
        jmp @f
@e:     LDAL DXGR
        clc
        ADCL DXGI
        CMPL DXGU
        bne @no
        LDAL DXGF
        CMPL DXGS
        bcc @no
        clc
        rts
@no:    sec
        rts
; Lage des Listeneintrags DXGE im Griff -> A
dx_gle: LDAL DXGE
        asl
        asl
        asl
        clc
        adc #$5200
        rts
; Datei DXGE laden: Index nach $2200, DXGK/DXGN/DXGA/DXGZ. C=1: kein Sapling/nicht lesbar
dx_gld: jsr dx_gle
        tay
        jsr dx_p
        lda [PSRC],y
        STAL DXGK
        STAL DXGM
        STAL DXGX
        iny
        iny
        lda [PSRC],y
        cmp #2
        bcs *+5
        jmp @no
        iny
        iny
        lda [PSRC],y
        STAL DXDB
        iny
        iny
        lda [PSRC],y
        STAL DXEO
        LDAL DXDB
        ldx #$2000
        JSLF xf_df_rd
        bcs @no
        jsr dx_p
        LDAL DXEO
        tay
        lda [PSRC],y
        and #$00F0
        cmp #$0020
        bne @no
        tya
        clc
        adc #$11
        tay
        lda [PSRC],y
        CMPL DXGK
        bne @no
        LDAL DXGK
        ldx #$2200
        JSLF xf_df_rd
        bcs @no
        lda #1
        STAL DXGN
        lda #0
        STAL DXI
@p:     jsr dx_ptr
        cmp #0
        beq @n
        CMPL DFTOT
        bcs @no
        CMPL DXGM
        bcs *+6
        STAL DXGM
        CMPL DXGX
        bcc *+6
        STAL DXGX
        LDAL DXGN
        inc a
        STAL DXGN
@n:     LDAL DXI
        inc a
        STAL DXI
        cmp #256
        bcc @p
        clc
        rts
@no:    sec
        rts
; gehoert Block DXGB zur geladenen Datei? C=1 ja
dx_inx: LDAL DXGB
        CMPL DXGK
        beq @y
        lda #0
        STAL DXI
@p:     jsr dx_ptr
        CMPL DXGB
        beq @y
        LDAL DXI
        inc a
        STAL DXI
        cmp #256
        bcc @p
        clc
        rts
@y:     sec
        rts
; freier Bereich am Ende: DXGT Anfang, DXGF Laenge
dx_tail:
        LDAL DFTOT
@l:     dec a
        cmp #3
        bcc @e
        pha
        jsr dx_isfree
        pla
        bcs @l
@e:     inc a
        STAL DXGT
        LDAL DFTOT
        sec
        SBCL DXGT
        STAL DXGF
        rts

; ================================================================
; 2.4.9: Rueckfrage "schnell / ausfuehrlich" auf grossen Datentraegern und Restzeit.
; ================================================================
DXRUN:  .word 0                 ; 1 = Defragmentieren laeuft (seit der Taste N)
DXASK2: .word 0                 ; 1 = zweite Frage (schnell/ausfuehrlich) steht da
DXPH:   .word 0                 ; 1 = Zusammenschieben laeuft
DXH0:   .word 0                 ; erste Luecke beim Beginn des Zusammenschiebens
DXCD:   .word 0                 ; dabei schon gerueckte Bloecke
DXCT:   .word 0                 ; und wie viele es werden
DXT0S:  .res 4                  ; Ticks beim Start
DXT1S:  .res 4                  ; Ticks beim Beginn des Zusammenschiebens
DXTN:   .res 4
DXTT:   .res 4
DXTL:   .word $FFFF             ; zuletzt gezeichneter Zeitpunkt
DXEL:   .res 2
DXZA:   .res 2
DXZB:   .res 2
DXZP:   .res 4
DXZD:   .res 2
DXZT:   .res 2
; Ticks -> A (unten), X (oben)
dx_tick:
        pha
        pha
        TOOL $2503
        pla
        plx
        rts
; vergangene Zeit seit DXT0S (X=0) bzw. DXT1S (X=4) in Einheiten von 64 Ticks (~1,07 s) -> A
dx_el:  LDALX DXT0S
        STAL DXTT
        inx
        inx
        LDALX DXT0S
        STAL DXTT+2
        jsr dx_tick
        sec
        SBCL DXTT
        STAL DXTN
        txa
        SBCL DXTT+2
        STAL DXTN+2
        cmp #$0040
        bcc @s
        lda #$FFFF
        rts
@s:     ldx #6
@l:     LDAL DXTN+2
        lsr
        STAL DXTN+2
        LDAL DXTN
        ror
        STAL DXTN
        dex
        bne @l
        LDAL DXTN
        rts
; DXZA * DXZB -> DXZP (32 Bit)
dx_mul: lda #0
        STAL DXZP
        STAL DXZP+2
        ldx #16
@l:     LDAL DXZP
        asl
        STAL DXZP
        LDAL DXZP+2
        rol
        STAL DXZP+2
        LDAL DXZA
        asl
        STAL DXZA
        bcc @n
        LDAL DXZP
        clc
        ADCL DXZB
        STAL DXZP
        bcc @n
        LDAL DXZP+2
        inc a
        STAL DXZP+2
@n:     dex
        bne @l
        rts
; DXZP / DXZD -> A (hoechstens $FFFF)
dx_div: LDAL DXZD
        beq @sat
        LDAL DXZP+2
        CMPL DXZD
        bcc @ok
@sat:   lda #$FFFF
        rts
@ok:    ldx #16
@l:     LDAL DXZP
        asl
        STAL DXZP
        LDAL DXZP+2
        rol
        STAL DXZP+2
        bcs @sub
        CMPL DXZD
        bcc @n
@sub:   LDAL DXZP+2
        sec
        SBCL DXZD
        STAL DXZP+2
        LDAL DXZP
        ora #1
        STAL DXZP
@n:     dex
        bne @l
        LDAL DXZP
        rts
; aus df_file (df.inc): eine Datei wird besucht (A bleibt nicht erhalten)
DXFC:   .word 0                 ; besuchte Dateien in diesem Durchgang
DXFP:   .word $FFFF             ; Durchgang, fuer den DXFC zaehlt
xf_ui_dffile:
        LDAL DFMODE
        ORAL DFTGT
        ORAL DXPH
        bne @r
        LDAL DFPASS
        CMPL DXFP
        beq @c
        STAL DXFP
        lda #0
        STAL DXFC
        jsr dx_tick
        STAL DXT1S
        txa
        STAL DXT1S+2
@c:     INCL DXFC
        jsr dx_time
@r:     rtl
; aus sk_pgs2 (scan8.inc): der Balken ist gewachsen
xf_ui_dftm:
        jsr dx_time
        rtl
; Restzeit schaetzen und rechts in die Statuszeile schreiben (hoechstens alle ~2 s).
; Beim Zusammenschieben aus dem Weg der Luecke (DFHB zwischen DXH0 und DFLU), sonst aus
; dem Balken. Eine Schaetzung: weitere Runden sind nicht eingerechnet.
dx_time:
        LDAL DXRUN
        bne *+3
        rts
        LDAL SKM
        cmp #2
        beq *+3
        rts
        lda WIN
        cmp #SKKIND
        beq *+3
        rts
        ldx #0
        jsr dx_el
        STAL DXEL
        lsr
        CMPL DXTL
        bne *+3
        rts
        STAL DXTL
        LDAL DXPH
        beq @bar
        LDAL DXCD
        STAL DXZD               ; geschafft
        LDAL DXCT
        STAL DXZT               ; gesamt
        lsr
        lsr
        lsr
        lsr
        lsr
        CMPL DXZD
        bcs @none               ; noch zu wenig fuer eine Schaetzung
        LDAL DXZT
        sec
        SBCL DXZD
        bcs *+5
        lda #0
        STAL DXZA
        ldx #4
        jsr dx_el
        cmp #4
        bcc @none
        STAL DXZB
        bra @calc
@bar:   LDAL DXFC               ; Zusammenlegen: besuchte Dateien dieses Durchgangs von allen
        STAL DXZD
        LDAL SKNF
        STAL DXZT
        lsr
        lsr
        lsr
        lsr
        lsr
        CMPL DXZD
        bcs @none
        LDAL DXZT
        sec
        SBCL DXZD
        bcs *+5
        lda #0
        STAL DXZA
        ldx #4
        jsr dx_el
        cmp #4
        bcc @none
        STAL DXZB
@calc:  jsr dx_mul
        jsr dx_div
        STAL DXZT               ; Einheiten -> Sekunden (* 16/15)
        lsr
        lsr
        lsr
        lsr
        clc
        ADCL DXZT
        bcc *+5
        lda #$FFFF
        bra dx_tdraw
@none:  lda #$FFFF
; A = Sekunden ($FFFF: keine Angabe) rechts in die Statuszeile
dx_tdraw:
        STAL DXZT
        CALL cur_hide
        lda PB
        pha
        lda #WX+SK_W-60
        sta RX
        lda #SK_GY+SK_NR*7+14
        sta RY
        lda #54
        sta RW
        lda #10
        sta RH
        lda #GRAY
        jsr yC_fill
        LDAL DXZT
        cmp #$FFFF
        bne *+5
        jmp @x
        jsr uC_clr
        lda #'~'
        jsr uC_ch
        LDAL DXZT
        cmp #3600
        bcc @ms
        ldx #3600               ; Stunden:Minuten
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #0
        jsr uC_num
        lda #':'
        jsr uC_ch
        pla
        ldx #60
        CALL gdiv
        lda GMC
        ldx #2
        jsr uC_num
        lda #' '
        jsr uC_ch
        lda #'h'
        jsr uC_ch
        bra @d
@ms:    ldx #60                 ; Minuten:Sekunden
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #0
        jsr uC_num
        lda #':'
        jsr uC_ch
        pla
        ldx #2
        jsr uC_num
@d:     lda #WX+SK_W-58
        sta SX
        lda #SK_GY+SK_NR*7+15
        sta SY
        lda #BLACK
        CALL setcolor
        jsr uC_draw
@x:     pla
        sta PB
        CALL cur_show
        rts
; aus sk_key (scan8.inc), jede Taste im Fenster. C=1: Taste verbraucht
xf_ui_skkey:
        lda #0
        STAL DXRUN
        jsr dx_mfree
        LDAL SKASK
        bne @a
        lda #0
        STAL DXASK2
        lda KEYC                ; 2.4.10: Return bei einem Datentraeger ohne ProDOS: ist es
        and #$00FF              ; DOS 3.3, zeigt die Karte schon vor der Rueckfrage die echte Belegung
        cmp #$0D
        bne @no
        LDAL SKM
        cmp #2
        bne @no
        LDAL SKEST
        beq @no
        jsr dz_peek
@no:    clc
        rtl
@a:     cmp #3                  ; Ergebnis der DOS-3.3-Defragmentierung steht da: weg damit
        bne @a2
        lda #0
        STAL SKASK
        CALL redraw_win
        sec
        rtl
@a2:    cmp #2
        bne @no
        lda KEYC
        ora #$20
        tax
        LDAL DXASK2
        beq @q1
        lda #0
        STAL DXASK2
        cpx #'s'
        beq @qk
        cpx #'q'
        beq @qk
        cpx #'a'
        beq @th
        cpx #'t'
        beq @th
        bra @no                 ; andere Taste: scan8 bricht ab
@th:    lda #1
        bra *+5
@qk:    lda #0
        STAL DXTHO
        lda #'n'
        sta KEYC
        bra @start
@q1:    cpx #'n'
        bne @no
        lda #0
        STAL DXTHO
        LDAL SKEST
        beq @pro
        LDAL SKM                ; kein ProDOS: vielleicht DOS 3.3
        cmp #2
        bne @no
        jsr dz_try
        bcc @no
        rtl
@pro:   LDAL SKTOT
        cmp #DX_MAX+1
        bcc @start
        lda #1                  ; grosser Datentraeger: schnell oder ausfuehrlich?
        STAL DXASK2
        CALL redraw_win
        sec
        rtl
@start: lda #0                  ; (dx_after liest DFMOV, auch wenn der Lauf gar nicht erst beginnt)
        STAL DFMOV
        lda #1
        STAL DXRUN
        lda #0
        STAL DXPH
        STAL DXMOK
        lda #$FFFF
        STAL DXTL
        STAL DXD0
        STAL DXFP
        jsr dx_tick
        STAL DXT0S
        txa
        STAL DXT0S+2
        clc
        rtl
; aus sk_stat (scan8.inc), wenn eine Rueckfrage steht. C=1: Text selbst gezeichnet
xf_ui_skask:
        LDAL SKASK
        cmp #3
        bne @q
        LDAL DZRES              ; nach dem Lauf ist die Karte echt: "(Belegung geschaetzt)" weg
        cmp #3
        bcs @t
        lda SX
        pha
        lda SY
        pha
        lda #WX+176
        sta RX
        lda #SK_GY+SK_NR*7+2
        sta RY
        lda #SK_W-180
        sta RW
        lda #10
        sta RH
        lda #GRAY
        jsr yC_fill
        pla
        sta SY
        pla
        sta SX
@t:     jsr dz_text
        bra @dr
@q:     LDAL DXASK2
        bne *+4
        clc
        rtl
        jsr uC_clr
        lda #dx_q2
        ldx #dx_q2_en
        jsr uC_sl
@dr:    lda #BLACK
        CALL setcolor
        jsr uC_draw
        sec
        rtl

; ================================================================
; 2.4.9: Defragmentieren fuer DOS-3.3-Disketten (35 Spuren, 16 Sektoren, 280 Bloecke).
; Die ganze Diskette wird gelesen (Bild A), im Speicher neu angeordnet (Bild B: jede Datei
; am Stueck - Spur-/Sektorliste, dann ihre Datensektoren -, ab Spur 3 aufwaerts, Sektor 15
; abwaerts), Datei fuer Datei gegen A geprueft und erst dann zurueckgeschrieben - nur die
; Bloecke, die sich geaendert haben. Was die Belegungstabelle (VTOC) als belegt fuehrt und
; keiner Datei gehoert (DOS, VTOC, Katalog), bleibt, wo es ist. Bei jedem Widerspruch
; (Verweis ausserhalb, Sektor doppelt benutzt oder frei gemeldet) wird nichts geschrieben.
; ANDERS als bei ProDOS ist die Diskette waehrend des Zurueckschreibens nicht jederzeit heil:
; ein Abbruch (Strom, Schreibfehler) mittendrin kann Dateien beschaedigen.
; Bilder in DOS-Reihenfolge: Sektor (Spur*16+Sektor) liegt bei Anfang + 256*Nummer.
; ================================================================
DZ_NS  = 560
DZOWN:  .res DZ_NS              ; alt: 0 frei, 1 fest (belegt, keine Datei), 2 Datei
DZNEW:  .res DZ_NS              ; neu: 1 = von einer Datei belegt
DZH:    .res 4                  ; Griff der beiden Bilder
DZA:    .res 4                  ; Bild A (alt)
DZB:    .res 4                  ; Bild B (neu)
DZRES:  .word 0                 ; 1 fertig, 2 nichts zu tun, 3 Verzeichnis fehlerhaft, 4 Speicher, 5 Schreibfehler, 6 Lesefehler, 7 abgebrochen
DZNF:   .word 0                 ; Dateien
DZNW:   .word 0                 ; geschriebene Bloecke
DZCUR:  .word 0
DZCT:   .word 0                 ; Katalogsektor
DZCN:   .word 0
DZE:    .word 0                 ; Eintrag darin
DZTA:   .word 0                 ; Spur-/Sektorliste in A
DZTB:   .word 0                 ; und in B
DZK:    .word 0
DZN:    .word 0
DZX:    .word 0
DZY:    .word 0
DZD:    .word 0
DZPASS: .word 0                 ; 1 pruefen, 2 anordnen, 3 vergleichen
DZBL:   .word 0
DZS1:   .word 0
DZS2:   .word 0
dz_lo:  .byte 0,13,11,9,7,5,3,1 ; Block i einer Spur = DOS-Sektoren dz_lo[i], dz_hi[i]
dz_hi:  .byte 14,12,10,8,6,4,2,15
; PSRC -> Sektor A im Bild X (0 = A, 4 = B)
dz_s:   pha
        LDALX DZA+1
        STAL DZX
        pla
        clc
        ADCL DZX
        sta PSRC+1
        sep #$20
        .a8
        LDALX DZA
        sta PSRC
        rep #$20
        .a16
        rts
; PDST -> Sektor A im Bild X
dz_d:   pha
        LDALX DZA+1
        STAL DZX
        pla
        clc
        ADCL DZX
        sta PDST+1
        sep #$20
        .a8
        LDALX DZA
        sta PDST
        rep #$20
        .a16
        rts
; Byte Y des Sektors bei PSRC -> A
dz_g:   lda [PSRC],y
        and #$00FF
        rts
; Spur A, Sektor X -> Nummer. C=1 ungueltig
dz_ts:  cmp #35
        bcs @bad
        asl
        asl
        asl
        asl
        STAL DZY
        txa
        cmp #16
        bcs @bad
        ORAL DZY
        clc
        rts
@bad:   sec
        rts
; Spur und Sektor aus den Bytes Y, Y+1 des Sektors bei PSRC -> Nummer. C=1 ungueltig
dz_gts: iny
        jsr dz_g
        tax
        dey
        jsr dz_g
        jmp dz_ts
; Nummer A als Spur, Sektor in die Bytes Y, Y+1 des Sektors bei PDST
dz_pts: pha
        lsr
        lsr
        lsr
        lsr
        sep #$20
        .a8
        sta [PDST],y
        rep #$20
        .a16
        pla
        and #$000F
        iny
        sep #$20
        .a8
        sta [PDST],y
        rep #$20
        .a16
        dey
        rts
; Sektor DZS1 (Bild A) -> Sektor DZS2 (Bild B)
dz_cp:  LDAL DZS1
        ldx #0
        jsr dz_s
        LDAL DZS2
        ldx #4
        jsr dz_d
        ldy #0
@l:     lda [PSRC],y
        sta [PDST],y
        iny
        iny
        cpy #256
        bcc @l
        rts
; Sektor DZS1 (Bild A) gleich Sektor DZS2 (Bild B)? C=1 ungleich
dz_cmp: LDAL DZS1
        ldx #0
        jsr dz_s
        LDAL DZS2
        ldx #4
        jsr dz_d
        ldy #0
@l:     lda [PSRC],y
        cmp [PDST],y
        bne @ne
        iny
        iny
        cpy #256
        bcc @l
        clc
        rts
@ne:    sec
        rts
; naechster Platz in der neuen Anordnung -> A. C=1 keiner
dz_alloc:
@l:     LDAL DZCUR
        cmp #34*16
        bcs @no
        inc a
        STAL DZCUR
        dec a
        pha                     ; Spur: 3..34, dann 1, 2
        lsr
        lsr
        lsr
        lsr
        cmp #32
        bcs @lowt
        clc
        adc #3
        bra @t
@lowt:  sec
        sbc #31
@t:     asl
        asl
        asl
        asl
        STAL DZY
        pla
        and #$000F
        eor #$000F              ; Sektor 15 abwaerts
        ORAL DZY
        tax
        sep #$20
        .a8
        LDALX DZOWN
        rep #$20
        .a16
        and #$00FF
        cmp #1
        beq @l                  ; fest
        sep #$20
        .a8
        lda #1
        STALX DZNEW
        rep #$20
        .a16
        txa
        clc
        rts
@no:    sec
        rts
; Sektor A in der alten Belegung von "fest" auf "Datei". C=1: war frei oder schon vergeben
dz_claim:
        tax
        sep #$20
        .a8
        LDALX DZOWN
        cmp #1
        bne @bad
        lda #2
        STALX DZOWN
        rep #$20
        .a16
        clc
        rts
@bad:   rep #$20
        sec
        rts
; Katalog von vorn
dz_cat0:
        lda #17*16
        ldx #0
        jsr dz_s
        ldy #1
        jsr dz_gts
        bcs @r
        STAL DZCT
        lda #0
        STAL DZCN
        lda #($0B-35) & $FFFF
        STAL DZE
        clc
@r:     rts
; naechster Eintrag (DZCT, DZE). C=1: Ende; DZD=1 dabei: Fehler
dz_cnext:
        LDAL DZE
        clc
        adc #35
        STAL DZE
        cmp #$0B+7*35
        bcc @ok
        LDAL DZCT               ; naechster Katalogsektor
        ldx #0
        jsr dz_s
        ldy #1
        jsr dz_g
        beq @end
        ldy #1
        jsr dz_gts
        bcs @err
        STAL DZCT
        LDAL DZCN
        inc a
        STAL DZCN
        cmp #48
        bcs @err
        lda #$0B
        STAL DZE
@ok:    clc
        rts
@err:   lda #1
        STAL DZD
@end:   sec
        rts
; alle Dateien im Durchgang DZPASS. C=1: Widerspruch
dz_all: lda #0
        STAL DZD
        STAL DZN
        STAL DZNF
        jsr dz_cat0
        bcs @bad
@e:     jsr dz_cnext
        bcs @done
        LDAL DZCT
        ldx #0
        jsr dz_s
        LDAL DZE
        tay
        jsr dz_g
        beq @e                  ; frei
        cmp #$FF
        beq @e                  ; geloescht
        jsr dz_file
        bcs @bad
        LDAL DZNF
        inc a
        STAL DZNF
        bra @e
@done:  LDAL DZD
        bne @bad
        clc
        rts
@bad:   sec
        rts
; eine Datei (Eintrag DZCT/DZE)
dz_file:
        LDAL DZCT
        ldx #0
        jsr dz_s
        LDAL DZE
        tay
        jsr dz_gts
        bcc *+5
        jmp @bad
        STAL DZTA
        LDAL DZPASS
        cmp #2
        bne @f3
        jsr dz_alloc            ; anordnen: Platz der ersten Liste in den Katalog von B
        bcc *+5
        jmp @bad
        STAL DZTB
        LDAL DZCT
        ldx #4
        jsr dz_d
        LDAL DZE
        tay
        LDAL DZTB
        jsr dz_pts
        bra @tsl
@f3:    cmp #3
        bne @tsl
        LDAL DZCT               ; vergleichen: erste Liste aus dem Katalog von B
        ldx #4
        jsr dz_s
        LDAL DZE
        tay
        jsr dz_gts
        bcc *+5
        jmp @bad
        STAL DZTB
@tsl:   LDAL DZN                ; --- eine Spur-/Sektorliste ---
        inc a
        STAL DZN
        cmp #DZ_NS+1
        bcc *+5
        jmp @bad
        LDAL DZPASS
        cmp #1
        bne @t2
        LDAL DZTA
        jsr dz_claim
        bcc *+5
        jmp @bad
@t2:    LDAL DZPASS
        cmp #2
        bne @t3
        LDAL DZTA
        STAL DZS1
        LDAL DZTB
        STAL DZS2
        jsr dz_cp
@t3:    lda #$0C
        STAL DZK
@pair:  LDAL DZTA
        ldx #0
        jsr dz_s
        LDAL DZK
        tay
        jsr dz_g
        bne @used
        LDAL DZPASS             ; leer (Luecke in einer Textdatei oder Ende)
        cmp #3
        beq *+5
        jmp @np
        LDAL DZTB
        ldx #4
        jsr dz_s
        LDAL DZK
        tay
        jsr dz_g
        beq *+5
        jmp @bad
        jmp @np
@used:  LDAL DZK
        tay
        jsr dz_gts
        bcc *+5
        jmp @bad
        STAL DZS1
        LDAL DZPASS
        cmp #1
        bne @u2
        LDAL DZS1
        jsr dz_claim
        bcc *+5
        jmp @bad
        bra @np
@u2:    cmp #2
        bne @u3
        jsr dz_alloc
        bcc *+5
        jmp @bad
        STAL DZS2
        jsr dz_cp
        LDAL DZTB
        ldx #4
        jsr dz_d
        LDAL DZK
        tay
        LDAL DZS2
        jsr dz_pts
        bra @np
@u3:    LDAL DZTB
        ldx #4
        jsr dz_s
        LDAL DZK
        tay
        jsr dz_gts
        bcc *+5
        jmp @bad
        STAL DZS2
        jsr dz_cmp
        bcc *+5
        jmp @bad
@np:    LDAL DZK
        inc a
        inc a
        STAL DZK
        cmp #256
        bcs *+5
        jmp @pair
        LDAL DZTA               ; naechste Liste?
        ldx #0
        jsr dz_s
        ldy #1
        jsr dz_g
        bne @more
        LDAL DZPASS
        cmp #3
        bne @ok
        LDAL DZTB               ; dann muss auch B hier enden
        ldx #4
        jsr dz_s
        ldy #1
        jsr dz_g
        bne @bad
@ok:    clc
        rts
@more:  ldy #1
        jsr dz_gts
        bcs @bad
        STAL DZTA
        LDAL DZPASS
        cmp #2
        bne @m3
        jsr dz_alloc
        bcs @bad
        pha
        LDAL DZTB
        ldx #4
        jsr dz_d
        ldy #1
        pla
        pha
        jsr dz_pts
        pla
        STAL DZTB
        jmp @tsl
@m3:    cmp #3
        beq *+5
        jmp @tsl
        LDAL DZTB
        ldx #4
        jsr dz_s
        ldy #1
        jsr dz_gts
        bcs @bad
        STAL DZTB
        jmp @tsl
@bad:   sec
        rts
; Ist Sektor A in der VTOC von Bild A frei? C=1 frei
dz_vfree:
        pha
        lda #17*16
        ldx #0
        jsr dz_s
        pla
; dasselbe, PSRC zeigt schon auf die VTOC
dz_vf0: pha
        lsr
        lsr
        lsr
        lsr
        asl
        asl
        clc
        adc #$38
        tay
        pla
        and #$000F
        cmp #8
        bcs @hi
        iny
@hi:    and #$0007
        tax
        lda #1
@sh:    cpx #0
        beq @m
        asl
        dex
        bra @sh
@m:     STAL DZY
        jsr dz_g
        ANDL DZY
        beq @u
        sec
        rts
@u:     clc
        rts
; Griffe freigeben
dz_free:
        LDAL DZH
        ORAL DZH+2
        beq @a
        LDAL DZH+2
        pha
        LDAL DZH
        pha
        TOOL $1002
        lda #0
        STAL DZH
        STAL DZH+2
@a:     LDAL DFHN
        ORAL DFHN+2
        beq @r
        LDAL DFHN+2
        pha
        LDAL DFHN
        pha
        TOOL $1002
        lda #0
        STAL DFHN
        STAL DFHN+2
@r:     rts
; PSRC -> Blockpuffer (Arbeitsgriff + $2000 + A)
dz_buf: pha
        jsr dx_p
        pla
        clc
        adc #$2000
        clc
        adc PSRC
        sta PSRC
        rts
; Ist das eine DOS-3.3-Diskette, die wir anfassen koennen? Liest alles nach Bild A.
; C=0 ja. Sonst DZRES (0 = kein DOS 3.3)
dz_load:
        lda #0
        STAL DZRES
        STAL DZH
        STAL DZH+2
        STAL DFHN
        STAL DFHN+2
        LDAL LWSEL              ; (bei Nicht-ProDOS setzt scan8 weder SKTOT noch das Geraet)
        asl
        tax
        LDALX LWDV
        STAL DFDEV
        STAL SKPB+2
        pha                     ; Arbeitsgriff ($2000 Blockpuffer, $5000 Pruefpuffer von df_wr)
        pha
        pea $0000
        pea $6000
        lda USERID
        pha
        pea $C010
        pea $0000
        pea $0000
        TOOL $0902
        pla
        STAL DFHN
        pla
        STAL DFHN+2
        bcc @h1
        lda #0
        STAL DFHN
        STAL DFHN+2
        bra @mem
@h1:    pha                     ; zwei Bilder zu 143360 Bytes
        pha
        pea $0004
        pea $6000
        lda USERID
        pha
        pea $C000
        pea $0000
        pea $0000
        TOOL $0902
        pla
        STAL DZH
        pla
        STAL DZH+2
        bcc @h2
        lda #0
        STAL DZH
        STAL DZH+2
@mem:   lda #4
        STAL DZRES
        sec
        rts
@h2:    LDAL DZH
        sta PDST
        LDAL DZH+2
        sta PDST+2
        ldy #2
        lda [PDST],y
        STAL DZA+2
        lda [PDST]
        STAL DZA
        clc
        adc #$3000
        STAL DZB
        LDAL DZA+2
        adc #$0002
        STAL DZB+2
        lda #136                ; erst die VTOC (Spur 17, Sektor 0 = Block 136, erste Haelfte)
        jsr dz_rdblk
        bcc *+5
        jmp @rerr
        lda #17*16
        ldx #0
        jsr dz_s
        ldy #3                  ; DOS-Version 1..3, 35 Spuren, 16 Sektoren, 256 Bytes
        jsr dz_g
        beq @nodos
        cmp #4
        bcs @nodos
        ldy #$34
        jsr dz_g
        cmp #35
        bne @nodos
        ldy #$35
        jsr dz_g
        cmp #16
        bne @nodos
        ldy #$36
        lda [PSRC],y
        cmp #256
        bne @nodos
        ldy #$27
        jsr dz_g
        cmp #122
        bne @nodos
        lda #0
        STAL DZBL
@rd:    LDAL DZBL
        jsr dz_rdblk
        bcs @rerr
        LDAL DZBL
        inc a
        STAL DZBL
        cmp #280
        bcc @rd
        clc
        rts
@nodos: sec
        rts
@rerr:  lda #6
        STAL DZRES
        sec
        rts
; Block A lesen und in seine beiden Sektoren von Bild A legen. C=1 Fehler
dz_rdblk:
        STAL DZD
        ldx #$2000
        JSLF xf_df_rd
        bcc *+3
        rts
        jsr dz_bs
        lda #0
        jsr dz_buf
        LDAL DZS1
        ldx #0
        jsr dz_d
        jsr @c
        lda #256
        jsr dz_buf
        LDAL DZS2
        ldx #0
        jsr dz_d
        jsr @c
        clc
        rts
@c:     ldy #0
@l:     lda [PSRC],y
        sta [PDST],y
        iny
        iny
        cpy #256
        bcc @l
        rts
; Block DZD -> seine Sektoren DZS1, DZS2
dz_bs:  LDAL DZD
        lsr
        lsr
        lsr
        asl
        asl
        asl
        asl
        STAL DZY
        LDAL DZD
        and #$0007
        tax
        LDALX dz_lo
        and #$00FF
        ORAL DZY
        STAL DZS1
        LDALX dz_hi
        and #$00FF
        ORAL DZY
        STAL DZS2
        rts
; alles: pruefen, anordnen, vergleichen, schreiben. Ergebnis in DZRES
dz_run: ldx #0                  ; alte Belegung: belegt = fest, frei = 0
@o:     phx
        txa
        jsr dz_vfree
        plx
        lda #0
        bcs *+5
        lda #1
        sep #$20
        .a8
        STALX DZOWN
        lda #0
        STALX DZNEW
        rep #$20
        .a16
        inx
        cpx #DZ_NS
        bcc @o
        lda #1
        STAL DZPASS
        jsr dz_all
        bcc *+5
        jmp @bad
        ldx #0                  ; Bild B = Bild A
@cb:    phx
        txa
        STAL DZS1
        STAL DZS2
        jsr dz_cp
        plx
        inx
        cpx #DZ_NS
        bcc @cb
        lda #0
        STAL DZCUR
        lda #2
        STAL DZPASS
        jsr dz_all
        bcc *+5
        jmp @bad
        lda #17*16              ; neue Belegungstabelle
        ldx #4
        jsr dz_d
        lda #0
        STAL DZK                ; Spur
        STAL DZN                ; hoechste belegte Spur
@vt:    lda #0
        STAL DZY
        lda #15
        STAL DZX
@vs:    LDAL DZK
        asl
        asl
        asl
        asl
        ORAL DZX
        tax
        sep #$20
        .a8
        LDALX DZOWN
        cmp #1
        beq @vu
        LDALX DZNEW
        bne @vu
        rep #$20
        .a16
        sec                     ; frei: Bit setzen
        bra @vb
@vu:    rep #$20
        LDAL DZK
        STAL DZN
        clc
@vb:    LDAL DZY
        rol
        STAL DZY
        LDAL DZX
        dec a
        STAL DZX
        bpl @vs
        LDAL DZK
        asl
        asl
        clc
        adc #$38
        tay
        LDAL DZY
        xba                     ; Byte 0 = Sektoren 15..8
        sta [PDST],y
        iny
        iny
        lda #0
        sta [PDST],y
        LDAL DZK
        inc a
        STAL DZK
        cmp #35
        bcc @vt
        ldy #$30                ; zuletzt vergebene Spur, Richtung +1
        sep #$20
        .a8
        LDAL DZN
        sta [PDST],y
        iny
        lda #1
        sta [PDST],y
        rep #$20
        .a16
        lda #3
        STAL DZPASS
        jsr dz_all
        bcc *+5
        jmp @bad
        JSLF xf_df_esc          ; letzte Gelegenheit zum Abbrechen
        bcc @wr
        lda #7
        STAL DZRES
        rts
@wr:    lda #0
        STAL DZNW
        STAL DZBL
@w:     LDAL DZBL
        STAL DZD
        jsr dz_bs
        LDAL DZS1
        pha
        LDAL DZS2
        pha
        LDAL DZS1
        STAL DZS2
        jsr dz_cmp
        pla
        STAL DZS2
        pla
        STAL DZS1
        bcs @dif
        LDAL DZS1
        pha
        LDAL DZS2
        STAL DZS1
        jsr dz_cmp
        pla
        STAL DZS1
        bcc @wn
@dif:   lda #0                  ; Block aus Bild B zusammensetzen und schreiben
        jsr dz_buf
        LDAL DZS1
        ldx #4
        jsr dz_d
        jsr @c
        lda #256
        jsr dz_buf
        LDAL DZS2
        ldx #4
        jsr dz_d
        jsr @c
        LDAL DZBL
        ldx #$2000
        JSLF xf_df_wr
        bcc @wk
        lda #5
        STAL DZRES
        rts
@wk:    LDAL DZNW
        inc a
        STAL DZNW
        LDAL DZBL               ; Karte: Kaestchen dieses Blocks nach der neuen Belegung
        jsr dz_cell
@wn:    LDAL DZBL
        inc a
        STAL DZBL
        cmp #280
        bcs *+5
        jmp @w
        lda #1
        STAL DZRES
        LDAL DZNW
        bne @r
        lda #2
        STAL DZRES
@r:     rts
@bad:   lda #3
        STAL DZRES
        rts
@c:     ldy #0
@l:     lda [PDST],y
        sta [PSRC],y
        iny
        iny
        cpy #256
        bcc @l
        rts
; Zustand des Blocks A nach der neuen Belegung -> SKC, zeichnen
dz_cell:
        STAL DZD
        jsr dz_bs
        ldy #0
        LDAL DZS1
        jsr @u
        LDAL DZS2
        jsr @u
        LDAL DZD
        tax
        tya
        sep #$20
        .a8
        STALX SKC
        rep #$20
        .a16
        LDAL DZD
        jmp dx_draw
@u:     tax
        sep #$20
        .a8
        LDALX DZOWN
        cmp #1
        beq @y
        LDALX DZNEW
        beq @n
@y:     iny
@n:     rep #$20
        .a16
        rts
; aus xf_ui_skkey: N im Defragmentieren-Fenster bei einem Datentraeger, der kein ProDOS ist.
; C=1: war DOS 3.3 (Ergebnis in DZRES, SKASK = 3), C=0: nicht unser Fall
dz_try: jsr dz_load
        bcc @go
        LDAL DZRES
        bne @res
        jsr dz_free
        clc
        rts
@go:    lda #1                  ; die Karte zeigt jetzt die echten 280 Bloecke
        STAL SKBPC
        lda #280
        STAL SKNC
        jsr dz_run
        LDAL DZRES
        cmp #3
        bcs @res
        lda #0                  ; ganze Karte nach der neuen Belegung
        STAL DZBL
@m:     LDAL DZBL
        jsr dz_cell
        LDAL DZBL
        inc a
        STAL DZBL
        cmp #280
        bcc @m
@res:   jsr dz_free
        lda #3
        STAL SKASK
        CALL redraw_win
        sec
        rts
; Ergebniszeile
dz_text:
        jsr uC_clr
        LDAL DZRES
        cmp #1
        bne @o
        lda #dz_r1
        ldx #dz_r1_en
        jsr uC_sl
        LDAL DZNF
        ldx #0
        jsr uC_num
        lda #dz_r1b
        ldx #dz_r1b_en
        jsr uC_sl
        LDAL DZNW
        ldx #0
        jsr uC_num
        lda #dz_r1c
        ldx #dz_r1c_en
        jmp uC_sl
@o:     sec
        sbc #2
        asl
        asl
        tax
        lda LANG
        beq *+4
        inx
        inx
        LDALX dz_rt
        jmp uC_s
dz_rt:  .word dz_r2, dz_r2_en, dz_r3, dz_r3_en, dz_r4, dz_r4_en, dz_r5, dz_r5_en, dz_r6, dz_r6_en, dz_r7, dz_r7_en

; ================================================================
; 2.4.9: Weitere Programme - Fensterarten 71..77, alle in dieser Bank.
; (71 war bis 2.4.9 ein Auswahlfenster), 72 Hex-Betrachter, 73 Stoppuhr, 74 Snake, 75 Diskette kopieren,
; 76 Symbol-Editor, 77 CoGS-Karte. g9.inc (X5) leitet Zeichnen, Klick und Taste hierher.
; ================================================================
MQK0   = 71
xf_u12_draw:
        lda WIN
        sec
        sbc #MQK0
        asl
        tax
        jsr (u12_dt,x)
        rtl
xf_u12_click:
        lda WIN
        sec
        sbc #MQK0
        asl
        tax
        jsr (u12_ct,x)
        rtl
xf_u12_key:
        lda WIN
        sec
        sbc #MQK0
        asl
        tax
        jsr (u12_kt,x)
        rtl
u12_dt: .addr bg_draw, hx_draw, sj_draw, sn_draw, dc_draw, tt_draw, ci_draw, n2_draw, me_draw, su_draw, bo_draw, ab_draw, uw_draw
u12_ct: .addr bg_click, hx_click, sj_click, sn_click, dc_click, tt_click, ci_click, n2_click, me_click, su_click, bo_click, ab_click, uw_click
u12_kt: .addr bg_key, hx_key, sj_key, sn_key, dc_key, tt_key, ci_key, n2_key, me_key, su_key, bo_key, ab_key, uw_key
u12_none:
        rts
u12_esc0:
        jsr u12_esc
        rts
; Esc schliesst (fuer alle)
u12_esc:
        lda KEYC
        and #$00FF
        cmp #$1B
        bne @n
        jsr yC_close
        sec
        rts
@n:     clc
        rts
; aus xf_ui_tick
u12_tick:
        lda PB
        pha
        jsr sj_tick
        jsr sn_tick
        jsr tt_tick
        pla
        sta PB
        rts

; ---------- 73: Stoppuhr und Kurzzeitwecker ----------
SJKIND = 73
SJ_W   = 170
SJ_H   = 86
CSJM:   .word 0                 ; 0 Stoppuhr, 1 Kurzzeitwecker
CSJR:   .word 0                 ; laeuft
CSJA:   .res 4                  ; gesammelte Ticks
CSJS:   .res 4                  ; Ticks beim Start
CSJC:   .word 5                 ; Minuten des Weckers
CSJL:   .word $FFFF             ; zuletzt gezeichneter Stand (Zehntel)
CSJV:   .word 0                 ; Stand in Zehntelsekunden
CSJE:   .word 0                 ; 1 = Wecker abgelaufen
sj_open:
        lda #SJKIND
        ldx #SJ_W
        ldy #SJ_H
        jmp yC_open
; Stand -> CSJV (Zehntel, hoechstens 59999). Beim Wecker: verbleibend; C=1 abgelaufen
sj_val: LDAL CSJA
        STAL DXZP
        LDAL CSJA+2
        STAL DXZP+2
        LDAL CSJR
        beq @st
        jsr dx_tick
        sec
        SBCL CSJS
        pha
        txa
        SBCL CSJS+2
        tax
        pla
        clc
        ADCL DXZP
        STAL DXZP
        txa
        ADCL DXZP+2
        STAL DXZP+2
@st:    lda #6
        STAL DXZD
        jsr dx_div
        cmp #59999
        bcc *+5
        lda #59999
        STAL CSJV
        LDAL CSJM
        beq @ok
        LDAL CSJC               ; Wecker: Minuten * 600 - Stand
        ldx #600
        CALL gmul
        sec
        SBCL CSJV
        beq @end
        bcc @end
        STAL CSJV
@ok:    clc
        rts
@end:   lda #0
        STAL CSJV
        sec
        rts
sj_btn: asl                     ; Knopf A (0..2): RX..
        tax
        LDALX @x
        sta RX
        lda #WY+SJ_H-24
        sta RY
        lda #50
        sta RW
        lda #15
        sta RH
        rts
@x:     .word WX+6, WX+60, WX+114
sj_draw:
        lda #SJ_W
        ldx #SJ_H
        jsr yC_bg
        lda #WX+30
        sta RX
        lda #WY+20
        sta RY
        lda #SJ_W-60
        sta RW
        lda #16
        sta RH
        lda #WHITE
        jsr yC_fill
        jsr yC_sunk
        jsr sj_val
        LDAL CSJV
        STAL CSJL
        jsr uC_clr
        LDAL CSJV
        ldx #10
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #60
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #2
        jsr uC_num
        lda #':'
        jsr uC_ch
        pla
        ldx #2
        jsr uC_num
        lda #'.'
        jsr uC_ch
        pla
        ldx #1
        jsr uC_num
        lda #WY+24
        sta SY
        lda #BLACK
        CALL setcolor
        lda #WX+SJ_W/2
        jsr uC_ctr
        lda #WX+6               ; Zeile: Art, beim Wecker die Minuten
        sta SX
        lda #WY+42
        sta SY
        jsr uC_clr
        LDAL CSJM
        bne @wk
        lda #sj_m0
        ldx #sj_m0_en
        jsr uC_sl
        bra @md
@wk:    lda #sj_m1
        ldx #sj_m1_en
        jsr uC_sl
        LDAL CSJC
        ldx #0
        jsr uC_num
        lda #sj_m1b
        ldx #sj_m1b_en
        jsr uC_sl
@md:    lda #BLACK
        CALL setcolor
        jsr uC_draw
        lda #0
        jsr sj_btn
        jsr uC_clr
        LDAL CSJR
        bne @sp
        lda #sj_b0
        ldx #sj_b0_en
        bra @b0
@sp:    lda #sj_b0s
        ldx #sj_b0s_en
@b0:    jsr uC_sl
        jsr yC_btn
        lda #1
        jsr sj_btn
        jsr uC_clr
        lda #sj_b1
        ldx #sj_b1_en
        jsr uC_sl
        jsr yC_btn
        lda #2
        jsr sj_btn
        jsr uC_clr
        lda #sj_b2
        ldx #sj_b2_en
        jsr uC_sl
        jmp yC_btn
sj_click:
        lda #0
        jsr sj_btn
        CALL inrect
        bcs sj_go
        lda #1
        jsr sj_btn
        CALL inrect
        bcs sj_reset
        lda #2
        jsr sj_btn
        CALL inrect
        bcs sj_mode
        rts
sj_go:  LDAL CSJR               ; Start / Stopp
        bne @stop
        LDAL CSJE               ; abgelaufener Wecker: von vorn
        beq @s
        lda #0
        STAL CSJE
        STAL CSJA
        STAL CSJA+2
@s:     jsr dx_tick
        STAL CSJS
        txa
        STAL CSJS+2
        lda #1
        STAL CSJR
        bra sj_rd
@stop:  jsr sj_hold
sj_rd:  CALL redraw_win
        rts
; anhalten: bisherige Zeit aufsummieren
sj_hold:
        jsr dx_tick
        sec
        SBCL CSJS
        pha
        txa
        SBCL CSJS+2
        tax
        pla
        clc
        ADCL CSJA
        STAL CSJA
        txa
        ADCL CSJA+2
        STAL CSJA+2
        lda #0
        STAL CSJR
        rts
sj_reset:
        lda #0
        STAL CSJR
        STAL CSJA
        STAL CSJA+2
        STAL CSJE
        bra sj_rd
sj_mode:
        LDAL CSJM
        eor #1
        STAL CSJM
        bra sj_reset
sj_key: jsr u12_esc
        bcc *+3
        rts
        lda KEYC
        and #$00FF
        cmp #' '
        bne *+5
        jmp sj_go
        cmp #$0D
        bne *+5
        jmp sj_go
        cmp #'+'
        beq @pl
        cmp #'-'
        beq @mi
        ora #$20
        cmp #'r'
        beq sj_reset
        cmp #'m'
        beq sj_mode
        rts
@pl:    LDAL CSJC
        cmp #99
        bcs @r
        inc a
        bra @set
@mi:    LDAL CSJC
        cmp #2
        bcc @r
        dec a
@set:   STAL CSJC
        jmp sj_rd
@r:     rts
; regelmaessig: Anzeige nachfuehren, Wecker pruefen
sj_tick:
        LDAL CSJR
        bne *+3
        rts
        jsr sj_val              ; 2.4.10: laeuft weiter, auch wenn das Fenster hinten liegt oder zu ist
        bcc @show
        jsr sj_hold             ; Wecker abgelaufen
        lda #1
        STAL CSJE
        TOOL $2C03
        TOOL $2C03
        TOOL $2C03
        jsr uC_clr
        lda #sj_end
        ldx #sj_end_en
        jsr uC_sl
        jsr bl_show
        lda WIN
        cmp #SJKIND
        beq @rw
        lda #0                  ; liegt hinten: gleich neu zeichnen
        STAL CSJB
        bra @bg1
@rw:    CALL redraw_win
@r:     rts
@show:  lda WIN
        cmp #SJKIND
        bne @bg
        LDAL CSJV
        CMPL CSJL
        beq @r
        CALL redraw_win
        rts
@bg:    LDAL CSJV               ; Fenster liegt hinten: einmal je Sekunde sein Feld neu aufbauen
        sec
        SBCL CSJB
        bpl @p
        eor #$FFFF
        inc a
@p:     cmp #10
        bcc @r
@bg1:   LDAL CSJV
        STAL CSJB
        lda #SJKIND
        jsr yC_find
        bcc @r
        ldy #2                  ; R_X, R_Y, R_W, R_H des Fensters
        lda (PB),y
        bpl *+5
        lda #0
        sta KL
        ldy #4
        lda (PB),y
        bpl *+5
        lda #0
        sta KT
        ldy #2
        lda (PB),y
        clc
        ldy #22
        adc (PB),y
        cmp #320
        bmi *+5
        lda #320
        sta KR
        ldy #4
        lda (PB),y
        clc
        ldy #24
        adc (PB),y
        cmp #200
        bmi *+5
        lda #200
        sta KB
        CALL redraw_rect
        rts
CSJB:   .word 0                 ; Stand beim letzten Neuzeichnen im Hintergrund

; ---------- 74: Snake ----------
SNKIND = 74
SN_C   = 26                     ; Felder
SN_R   = 15
SN_W   = SN_C*8+16
SN_H   = 16+SN_R*8+8+14
SN_MAX = SN_C*SN_R
CSNX:   .res SN_MAX             ; Ring der Glieder
CSNY:   .res SN_MAX
CSNH:   .word 0                 ; Kopf (Index im Ring)
CSNL:   .word 0                 ; Laenge
CSND:   .word 0                 ; Richtung 0 rechts, 1 runter, 2 links, 3 hoch
CSNN:   .word 0                 ; gewuenschte Richtung
CSNFX:  .word 0                 ; Futter
CSNFY:  .word 0
CSNS:   .word 0                 ; 0 bereit, 1 laeuft, 2 Pause, 3 aus
CSNP:   .word 0                 ; Punkte
CSNB:   .word 0                 ; Bestwert
CSNT:   .res 2                  ; Tick des letzten Schritts
CSNZ:   .word $ACE1             ; Zufall
CSNI:   .word 0
CSNA:   .word 0
CSNQ:   .word 0
sn_dx:  .word 1, 0, $FFFF, 0
sn_dy:  .word 0, 1, 0, $FFFF
sn_open:
        jsr sn_new
        lda #SNKIND
        ldx #SN_W
        ldy #SN_H
        jmp yC_open
sn_rnd: LDAL CSNZ
        asl
        asl
        asl
        asl
        asl
        asl
        asl
        EORL CSNZ
        STAL CSNZ
        xba
        lsr
        and #$007F
        EORL CSNZ
        STAL CSNZ
        xba
        and #$FF00
        EORL CSNZ
        STAL CSNZ
        rts
sn_new: lda #0
        STAL CSNP
        STAL CSNS
        STAL CSND
        STAL CSNN
        lda #3
        STAL CSNL
        lda #2
        STAL CSNH
        ldx #0
@b:     txa
        clc
        adc #4
        sep #$20
        .a8
        STALX CSNX
        lda #SN_R/2
        STALX CSNY
        rep #$20
        .a16
        inx
        cpx #3
        bcc @b
        jsr dx_tick
        EORL CSNZ
        ora #1
        STAL CSNZ
; Futter auf ein freies Feld
sn_food:
@t:     jsr sn_rnd
        and #$7FFF
        ldx #SN_C
        CALL gdiv
        lda GMR
        STAL CSNFX
        jsr sn_rnd
        and #$7FFF
        ldx #SN_R
        CALL gdiv
        lda GMR
        STAL CSNFY
        LDAL CSNFX
        tax
        LDAL CSNFY
        tay
        jsr sn_hit
        bcs @t
        rts
; Glied Nummer A (0 = Schwanz ... Laenge-1 = Kopf) -> X = Index im Ring
sn_idx: clc
        ADCL CSNH
        sec
        SBCL CSNL
        inc a
        bpl @p
        clc
        adc #SN_MAX
@p:     cmp #SN_MAX
        bcc @q
        sbc #SN_MAX
@q:     tax
        rts
; liegt Feld X,Y auf der Schlange? C=1 ja
sn_hit: txa
        STAL CSNA
        tya
        STAL CSNQ
        lda #0
        STAL CSNI
@l:     LDAL CSNI
        CMPL CSNL
        bcs @no
        jsr sn_idx
        LDALX CSNX
        and #$00FF
        CMPL CSNA
        bne @n
        LDALX CSNY
        and #$00FF
        CMPL CSNQ
        beq @y
@n:     LDAL CSNI
        inc a
        STAL CSNI
        bra @l
@y:     sec
        rts
@no:    clc
        rts
; ein Schritt
sn_step:
        LDAL CSNN
        STAL CSND
        LDAL CSNH
        tax
        LDALX CSNX
        and #$00FF
        pha
        LDALX CSNY
        and #$00FF
        pha
        LDAL CSND
        asl
        tax
        pla
        clc
        ADCLX sn_dy
        tay
        pla
        clc
        ADCLX sn_dx
        tax
        cpx #SN_C               ; Wand
        bcc *+5
        jmp @dead
        cpy #SN_R
        bcc *+5
        jmp @dead
        phx
        phy
        jsr sn_hit
        ply
        plx
        bcs @dead
        LDAL CSNH               ; Kopf vor
        inc a
        cmp #SN_MAX
        bcc *+5
        lda #0
        STAL CSNH
        phx
        tax
        pla
        sep #$20
        .a8
        STALX CSNX
        tya
        STALX CSNY
        rep #$20
        .a16
        LDALX CSNX              ; Futter getroffen?
        and #$00FF
        CMPL CSNFX
        bne @r
        LDALX CSNY
        and #$00FF
        CMPL CSNFY
        bne @r
        LDAL CSNL
        cmp #SN_MAX-1
        bcs @r
        inc a
        STAL CSNL
        LDAL CSNP
        clc
        adc #10
        STAL CSNP
        CMPL CSNB
        bcc *+6
        STAL CSNB
        jsr sn_food
        TOOL $2C03
@r:     rts
@dead:  lda #3
        STAL CSNS
        TOOL $2C03
        rts
; Feld X,Y in Farbe A
sn_cell:
        pha
        txa
        asl
        asl
        asl
        clc
        adc #WX+8
        sta RX
        tya
        asl
        asl
        asl
        clc
        adc #WY+18
        sta RY
        lda #7
        sta RW
        sta RH
        pla
        jmp yC_fill
sn_draw:
        lda #SN_W
        ldx #SN_H
        jsr yC_bg
        lda #WX+7
        sta RX
        lda #WY+17
        sta RY
        lda #SN_C*8+1
        sta RW
        lda #SN_R*8+1
        sta RH
        lda #NAVY
        jsr yC_fill
        LDAL CSNFX
        tax
        LDAL CSNFY
        tay
        lda #YELLOW
        jsr sn_cell
        lda #0
        STAL CSNI
@l:     LDAL CSNI
        CMPL CSNL
        bcs @t
        jsr sn_idx
        LDALX CSNY
        and #$00FF
        tay
        LDALX CSNX
        and #$00FF
        tax
        LDAL CSNI
        inc a
        CMPL CSNL
        lda #WHITE
        bcc *+5
        lda #TEAL               ; Kopf
        jsr sn_cell
        LDAL CSNI
        inc a
        STAL CSNI
        bra @l
@t:     lda #WX+8
        sta SX
        lda #WY+18+SN_R*8+4
        sta SY
        jsr uC_clr
        lda #sn_p
        ldx #sn_p_en
        jsr uC_sl
        LDAL CSNP
        ldx #0
        jsr uC_num
        lda #' '
        jsr uC_ch
        lda #' '
        jsr uC_ch
        LDAL CSNS
        asl
        asl
        tax
        LDALX sn_st+2
        pha
        LDALX sn_st
        plx
        jsr uC_sl
        lda #BLACK
        CALL setcolor
        jmp uC_draw
sn_st:  .addr sn_s0, sn_s0_en, sn_s1, sn_s1_en, sn_s2, sn_s2_en, sn_s3, sn_s3_en
sn_click:
        lda #' '
        bra sn_k2
sn_key: jsr u12_esc
        bcc *+3
        rts
        lda KEYC
        and #$00FF
sn_k2:  cmp #' '
        bne @n0
        LDAL CSNS               ; Leertaste: los / Pause / weiter / neu
        beq @run
        cmp #1
        beq @pau
        cmp #2
        beq @run
        jsr sn_new
@run:   lda #1
        bra @ss
@pau:   lda #2
@ss:    STAL CSNS
        pha
        pha
        TOOL $2503
        pla
        plx
        STAL CSNT
        jmp @rd
@n0:    ldx #0
        cmp #$15
        beq @dir
        inx
        cmp #$0A
        beq @dir
        inx
        cmp #$08
        beq @dir
        inx
        cmp #$0B
        beq @dir
        ora #$20
        cmp #'n'
        bne @r
        jsr sn_new
@rd:    CALL redraw_win
@r:     rts
@dir:   txa                     ; nicht in die Gegenrichtung
        eor #2
        CMPL CSND
        beq @r
        txa
        STAL CSNN
        rts
sn_tick:
        lda WIN
        cmp #SNKIND
        bne @r
        LDAL CSNS
        cmp #1
        bne @r
        pha
        pha
        TOOL $2503
        pla
        plx
        tax
        sec
        SBCL CSNT
        cmp #8
        bcc @r
        txa
        STAL CSNT
        jsr sn_step
        CALL redraw_win
@r:     rts


; ---------- 72: Hex-Betrachter ----------
; Zeigt eine Datei (aus dem Explorer gewaehlt oder auf das Fenster gezogen) oder die
; Bloecke eines Laufwerks seitenweise: 16 Zeilen zu 8 Bytes, hex und als Text.
; Pfeil runter/hoch oder Leertaste: Seite (128 Bytes), Pfeil rechts/links: Block (512),
; A Anfang, E Ende (Datei), D naechstes Laufwerk, F zurueck zur Datei, Esc schliesst.
HXKIND = 72
HX_R   = 16
HX_W   = 290
HX_H   = 16+12+HX_R*8+18
CHVM:   .word 0                 ; 0 Datei, 1 Laufwerk
CHVF:   .word 0                 ; 1 = eine Datei ist gewaehlt
CHVD:   .word 1                 ; Geraet
CHVO:   .res 4                  ; Lage der Seite (Vielfaches von 128)
CHVS:   .res 4                  ; Groesse der Datei
CHVK:   .res 4                  ; Lage des geladenen Blocks
CHVKV:  .word 0
CHVN:   .word 0                 ; gueltige Bytes im Puffer
CHVE:   .word 0                 ; Fehlernummer
CHVI:   .word 0
CHVJ:   .word 0
CHVT:   .word 0
CHVB:   .res 512
CHVP:   .res 262
hx_pop: .word 2, 0              ; Open: refNum, Pfad
        .res 4
hx_pef: .word 2, 0              ; GetEOF: refNum, eof
        .res 4
hx_pmk: .word 3, 0, 0           ; SetMark: refNum, Basis 0, Lage
        .res 4
hx_prd: .word 4, 0              ; Read: refNum, Puffer, Anzahl, gelesen
        .res 4
        .word 512, 0
        .res 4
hx_pcl: .word 1, 0              ; Close
hx_pdr: .word 6, 0              ; DRead: Geraet, Puffer, Anzahl, Block, Blockgroesse, gelesen
        .res 4
        .word 512, 0
        .res 4
        .word 512
        .res 4
; Zeiger der Parameterbloecke auf diese Bank
hx_init:
        phk
        phk
        pla
        and #$00FF
        STAL hx_pop+6
        STAL hx_prd+6
        STAL hx_pdr+6
        lda #CHVP
        STAL hx_pop+4
        lda #CHVB
        STAL hx_prd+4
        STAL hx_pdr+4
        rts
hx_open:
        jsr hx_init
        lda WIN                 ; vorn ein Explorer mit einem gewaehlten Eintrag? den nehmen
        cmp #1
        beq @ex
        cmp #4
        bne @o
@ex:    lda SEL
        bmi @o
        sta IDX
        CALL entry_path
        jsr hx_take
@o:     lda #HXKIND
        ldx #HX_W
        ldy #HX_H
        jmp yC_open
; srcpath (Hauptbank) wird die Datei
hx_take:
        ldx #0
@c:     lda srcpath,x
        STALX CHVP
        inx
        inx
        cpx #262
        bcc @c
        lda #1
        STAL CHVF
        lda #0
        STAL CHVM
hx_top: lda #0
        STAL CHVO
        STAL CHVO+2
        STAL CHVKV
        rts
; aus xf_ui_dropwin: Datei auf das Fenster gezogen
hx_drop:
        jsr hx_init
        jsr hx_take
        CALL redraw_all
        rtl
; Block der Seite laden. C=1: Fehler (CHVE)
hx_load:
        lda #0
        STAL CHVE
        LDAL CHVO               ; Blockanfang
        and #$FE00
        tax
        LDAL CHVKV
        beq @ld
        txa
        CMPL CHVK
        bne @ld
        LDAL CHVO+2
        CMPL CHVK+2
        bne @ld
        clc
        rts
@ld:    txa
        STAL CHVK
        LDAL CHVO+2
        STAL CHVK+2
        lda #0
        STAL CHVN
        STAL CHVKV
        LDAL CHVM
        beq *+5
        jmp @dev
        LDAL CHVF
        bne *+4
        clc
        rts
        lda #$2010
        ldx #hx_pop
        jsr yC_gsos
        bcc *+5
        jmp @err
        LDAL hx_pop+2
        STAL hx_pef+2
        STAL hx_pmk+2
        STAL hx_prd+2
        STAL hx_pcl+2
        lda #$2019
        ldx #hx_pef
        jsr yC_gsos
        LDAL hx_pef+4
        STAL CHVS
        LDAL hx_pef+6
        STAL CHVS+2
        LDAL CHVK
        STAL hx_pmk+6
        LDAL CHVK+2
        STAL hx_pmk+8
        lda #$2016
        ldx #hx_pmk
        jsr yC_gsos
        lda #0
        STAL hx_prd+12
        lda #$2012
        ldx #hx_prd
        jsr yC_gsos
        bcc @rok
        cmp #$004C              ; Dateiende: kein Fehler
        beq @rok
        pha
        lda #$2014
        ldx #hx_pcl
        jsr yC_gsos
        pla
        bra @err
@rok:   LDAL hx_prd+12
        STAL CHVN
        lda #$2014
        ldx #hx_pcl
        jsr yC_gsos
        bra @ok
@dev:   LDAL CHVD
        STAL hx_pdr+2
        LDAL CHVK+2             ; Block = Lage / 512
        lsr
        STAL CHVT
        LDAL CHVK
        ror
        xba
        and #$00FF
        STAL hx_pdr+12
        LDAL CHVT
        xba
        and #$FF00
        ORAL hx_pdr+12
        STAL hx_pdr+12
        LDAL CHVT
        xba
        and #$00FF
        STAL hx_pdr+14
        lda #$202F
        ldx #hx_pdr
        jsr yC_gsos
        bcs @err
        lda #512
        STAL CHVN
@ok:    lda #1
        STAL CHVKV
        clc
        rts
@err:   STAL CHVE
        sec
        rts
; A (untere 8 Bit) als zwei Hexziffern in den Text
hx_h2:  pha
        lsr
        lsr
        lsr
        lsr
        jsr @d
        pla
@d:     and #$000F
        cmp #10
        bcc *+5
        adc #6
        adc #'0'
        jmp uC_ch
hx_draw:
        lda #HX_W
        ldx #HX_H
        jsr yC_bg
        lda #WX+4
        sta RX
        lda #WY+28
        sta RY
        lda #HX_W-8
        sta RW
        lda #HX_R*8+4
        sta RH
        lda #WHITE
        jsr yC_fill
        jsr yC_sunk
        jsr hx_load
        ; Kopfzeile: Name oder Laufwerk, Lage
        jsr uC_clr
        LDAL CHVM
        beq @fn
        lda #hx_dv
        ldx #hx_dv_en
        jsr uC_sl
        LDAL CHVD
        ldx #0
        jsr uC_num
        lda #hx_bl
        ldx #hx_bl_en
        jsr uC_sl
        LDAL hx_pdr+12
        ldx #0
        jsr uC_num
        bra @hd
@fn:    LDAL CHVF
        bne @nm
        lda #hx_no
        ldx #hx_no_en
        jsr uC_sl
        bra @hd
@nm:    LDAL CHVP               ; die letzten 28 Zeichen des Pfads
        tax
        sec
        sbc #28
        bcs *+5
        lda #0
        tay
@nc:    tya
        CMPL CHVP
        bcs @ne
        tyx
        LDALX CHVP+2
        and #$00FF
        jsr uC_ch
        iny
        bra @nc
@ne:    lda #' '
        jsr uC_ch
        lda #'$'
        jsr uC_ch
        LDAL CHVO+2
        jsr hx_h2
        LDAL CHVO+1
        jsr hx_h2
        LDAL CHVO
        jsr hx_h2
        lda #'/'
        jsr uC_ch
        lda #'$'
        jsr uC_ch
        LDAL CHVS+2
        jsr hx_h2
        LDAL CHVS+1
        jsr hx_h2
        LDAL CHVS
        jsr hx_h2
@hd:    LDAL CHVE
        beq @he
        lda #hx_er
        ldx #hx_er_en
        jsr uC_sl
        LDAL CHVE+1
        jsr hx_h2
        LDAL CHVE
        jsr hx_h2
@he:    lda #WX+6
        sta SX
        lda #WY+17
        sta SY
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        lda #0
        STAL CHVI
@row:   LDAL CHVI
        cmp #HX_R
        bcc *+5
        jmp @foot
        asl                     ; Lage der Zeile im Puffer
        asl
        asl
        STAL CHVT
        LDAL CHVO
        and #$01FF
        clc
        ADCL CHVT
        STAL CHVT
        CMPL CHVN
        bcc *+5
        jmp @foot
        LDAL CHVI
        ldx #8
        CALL gmul
        clc
        adc #WY+30
        sta SY
        jsr uC_clr              ; Lage
        LDAL CHVO+2
        jsr hx_h2
        LDAL CHVI
        asl
        asl
        asl
        clc
        ADCL CHVO
        pha
        xba
        jsr hx_h2
        pla
        jsr hx_h2
        lda #':'
        jsr uC_ch
        lda #WX+8
        sta SX
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        lda #0
        STAL CHVJ
@by:    LDAL CHVJ               ; acht Bytes
        cmp #8
        bcs @tx
        clc
        ADCL CHVT
        CMPL CHVN
        bcs @tx
        tax
        jsr uC_clr
        LDALX CHVB
        jsr hx_h2
        LDAL CHVJ
        ldx #19
        CALL gmul
        clc
        adc #WX+56
        sta SX
        jsr uC_draw
        LDAL CHVJ
        inc a
        STAL CHVJ
        bra @by
@tx:    jsr uC_clr              ; als Text
        lda #0
        STAL CHVJ
@tc:    LDAL CHVJ
        cmp #8
        bcs @td
        clc
        ADCL CHVT
        CMPL CHVN
        bcs @td
        tax
        LDALX CHVB
        and #$007F
        cmp #$20
        bcc @dot
        cmp #$7F
        bcc *+5
@dot:   lda #'.'
        jsr uC_ch
        LDAL CHVJ
        inc a
        STAL CHVJ
        bra @tc
@td:    lda #WX+56+8*19+6
        sta SX
        jsr uC_draw
        LDAL CHVI
        inc a
        STAL CHVI
        jmp @row
@foot:  lda #WX+6
        sta SX
        lda #WY+HX_H-13
        sta SY
        lda #hx_ft
        ldx #hx_ft_en
        jmp uC_at
hx_click:
        rts
; CHVO += A (mit Vorzeichen in X: 0 plus, 1 minus), in den Grenzen bleiben
hx_mv:  cpx #0
        bne @mi
        clc
        ADCL CHVO
        tax
        LDAL CHVO+2
        adc #0
        tay
        LDAL CHVM
        bne @set
        tya                     ; Datei: nicht hinter das Ende
        CMPL CHVS+2
        bcc @set
        bne @r
        txa
        CMPL CHVS
        bcs @r
@set:   txa
        STAL CHVO
        tya
        STAL CHVO+2
        bra @rd
@mi:    STAL CHVT
        LDAL CHVO
        sec
        SBCL CHVT
        tax
        LDAL CHVO+2
        sbc #0
        bcc @r
        tay
        bra @set
@rd:    CALL redraw_win
@r:     rts
hx_key: jsr u12_esc
        bcc *+3
        rts
        lda KEYC
        and #$00FF
        ldx #0
        cmp #$0A
        beq @pg
        cmp #' '
        beq @pg
        cmp #$15
        beq @bl
        inx
        cmp #$0B
        beq @pg
        cmp #$08
        beq @bl
        ora #$20
        cmp #'a'
        beq @top
        cmp #'e'
        beq @end
        cmp #'d'
        beq @dv
        cmp #'f'
        beq @fl
        rts
@pg:    lda #128
        jmp hx_mv
@bl:    lda #512
        jmp hx_mv
@top:   jsr hx_top
        bra @rd
@end:   LDAL CHVM
        bne @r
        LDAL CHVS               ; letzte Seite
        ORAL CHVS+2
        beq @r
        LDAL CHVS
        sec
        sbc #1
        and #$FF80
        STAL CHVO
        LDAL CHVS+2
        sbc #0
        STAL CHVO+2
        bra @rd
@dv:    jsr hx_init
        LDAL CHVM
        beq @d1
        LDAL CHVD               ; naechstes Geraet (1..16)
        inc a
        cmp #17
        bcc *+5
        lda #1
        STAL CHVD
@d1:    lda #1
        STAL CHVM
        jsr hx_top
        bra @rd
@fl:    lda #0
        STAL CHVM
        jsr hx_top
@rd:    CALL redraw_win
@r:     rts

; ---------- 75: Diskette kopieren ----------
; Kopiert eine Diskette Block fuer Block auf eine zweite gleicher Groesse (bis 1600 Bloecke),
; auch mit nur einem Laufwerk: dann wird so viel gelesen, wie in den Speicher passt, und
; zum Wechseln aufgefordert. Pfeil links/rechts waehlt die Quelle, hoch/runter das Ziel,
; Return startet (nach Rueckfrage J), Esc bricht ab.
DCKIND = 75
DC_W   = 250
DC_H   = 96
DC_MAX = 10
CKPN:   .word 0                 ; gefundene Laufwerke
CKPD:   .res 2*DC_MAX           ; Geraetenummer
CKPT:   .res 2*DC_MAX           ; Bloecke
CKPS:   .word 0                 ; Quelle (Index)
CKPZ:   .word 0                 ; Ziel
CKPST:  .word 0                 ; 0 waehlen, 1 Rueckfrage, 2 liest, 3 schreibt, 4 Ziel einlegen, 5 Quelle einlegen, 6 fertig, 7 Fehler, 8 abgebrochen
CKPE:   .word 0                 ; Fehlernummer
CKPP:   .word 0                 ; naechster Block
CKPC:   .word 0                 ; Bloecke je Durchgang
CKPK:   .word 0                 ; Bloecke in diesem Durchgang
CKPI:   .word 0
CKPH:   .res 4                  ; Puffer (Griff)
CKPB:   .res 4                  ; sein Anfang
CKPTT:  .word 0                 ; Bloecke gesamt
CKPR:   .word 0
CKPQ:   .word 0
dc_pdi: .word 8, 0              ; DInfo: Geraet, Name, Merkmale, Bloecke, ...
        .res 4
        .word 0
        .res 4
        .res 12
dc_pio: .word 6, 0              ; DRead/DWrite
        .res 4
        .word 512, 0
        .res 4
        .word 512
        .res 4
CKPNM:  .res 36                 ; Geraetename (Ergebnispuffer)
dc_open:
        phk
        phk
        pla
        and #$00FF
        STAL dc_pdi+6
        lda #CKPNM
        STAL dc_pdi+4
        jsr dc_scan
        lda #0
        STAL CKPST
        STAL CKPS
        STAL CKPZ
        LDAL CKPN
        cmp #2
        bcc *+9
        lda #1
        STAL CKPZ
        lda #DCKIND
        ldx #DC_W
        ldy #DC_H
        jmp yC_open
; Laufwerke bis 1600 Bloecke sammeln
dc_scan:
        lda #0
        STAL CKPN
        lda #1
        STAL CKPI
@l:     LDAL CKPI
        cmp #32
        bcs @r
        jsr dc_info
        bcc @ok
        cmp #$0011
        beq @r
        bra @nx
@ok:    LDAL dc_pdi+12
        bne @nx
        LDAL dc_pdi+10
        beq @nx
        cmp #1601
        bcs @nx
        LDAL CKPN
        cmp #DC_MAX
        bcs @r
        asl
        tax
        LDAL CKPI
        STALX CKPD
        LDAL dc_pdi+10
        STALX CKPT
        LDAL CKPN
        inc a
        STAL CKPN
@nx:    LDAL CKPI
        inc a
        STAL CKPI
        bra @l
@r:     rts
; DInfo fuer Geraet A
dc_info:
        STAL dc_pdi+2
        lda #36
        STAL CKPNM
        lda #$202C
        ldx #dc_pdi
        jmp yC_gsos
; Zeile fuer Laufwerk Index A in den Text: Name und Bloecke
dc_name:
        asl
        tax
        phx
        LDALX CKPD
        jsr dc_info
        plx
        bcs @r
        phx
        ldx #0
@c:     txa
        CMPL CKPNM+2
        bcs @e
        LDALX CKPNM+4
        and #$00FF
        jsr uC_ch
        inx
        cpx #20
        bcc @c
@e:     lda #' '
        jsr uC_ch
        lda #'('
        jsr uC_ch
        plx
        LDALX CKPT
        ldx #0
        jsr uC_num
        lda #dc_bk
        ldx #dc_bk_en
        jsr uC_sl
@r:     rts
dc_draw:
        lda #DC_W
        ldx #DC_H
        jsr yC_bg
        LDAL CKPN
        bne @have
        lda #WX+8
        sta SX
        lda #WY+24
        sta SY
        lda #dc_none
        ldx #dc_none_en
        jmp uC_at
@have:  jsr uC_clr
        lda #dc_src
        ldx #dc_src_en
        jsr uC_sl
        LDAL CKPS
        jsr dc_name
        lda #WX+8
        sta SX
        lda #WY+20
        sta SY
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        jsr uC_clr
        lda #dc_dst
        ldx #dc_dst_en
        jsr uC_sl
        LDAL CKPZ
        jsr dc_name
        lda #WX+8               ; (uC_draw rueckt SX weiter: fuer jede Zeile neu setzen)
        sta SX
        lda #WY+32
        sta SY
        jsr uC_draw
        lda #WX+8               ; Balken
        sta RX
        lda #WY+62
        sta RY
        lda #DC_W-16
        sta RW
        lda #10
        sta RH
        lda #WHITE
        jsr yC_fill
        jsr yC_sunk
        LDAL CKPTT
        beq @st
        LDAL CKPP
        ldx #DC_W-18
        STAL DXZA
        txa
        STAL DXZB
        jsr dx_mul
        LDAL CKPTT
        STAL DXZD
        jsr dx_div
        sta RW
        lda #WX+9
        sta RX
        lda #WY+63
        sta RY
        lda #8
        sta RH
        lda #NAVY
        jsr yC_fill
@st:    jsr uC_clr              ; Statuszeile
        LDAL CKPST
        asl
        asl
        tax
        LDALX dc_stt+2
        pha
        LDALX dc_stt
        plx
        jsr uC_sl
        LDAL CKPST
        cmp #7
        bne @ne
        LDAL CKPE+1
        jsr hx_h2
        LDAL CKPE
        jsr hx_h2
@ne:    lda #WX+8
        sta SX
        lda #WY+46
        sta SY
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        lda #WX+8
        sta SX
        lda #WY+DC_H-13
        sta SY
        lda #dc_hint
        ldx #dc_hint_en
        jmp uC_at
dc_stt: .addr dc_s0, dc_s0_en, dc_s1, dc_s1_en, dc_s2, dc_s2_en, dc_s3, dc_s3_en, dc_s4, dc_s4_en
        .addr dc_s5, dc_s5_en, dc_s6, dc_s6_en, dc_s7, dc_s7_en, dc_s8, dc_s8_en
dc_click:
        rts
dc_key: lda KEYC
        and #$00FF
        tax
        LDAL CKPST
        cmp #1
        bne @sel
        lda #0                  ; Rueckfrage
        STAL CKPST
        txa
        ora #$20
        cmp #'j'
        beq @go
        cmp #'y'
        beq @go
        jmp @rd
@go:    jmp dc_run
@sel:   txa
        cmp #$1B
        bne *+5
        jmp yC_close
        LDAL CKPN
        bne *+3
        rts
        lda #0                  ; jede andere Taste: Ergebnis weg
        STAL CKPST
        STAL CKPTT
        txa
        cmp #$15
        beq @sn
        cmp #$08
        beq @sp
        cmp #$0A
        beq @zn
        cmp #$0B
        beq @zp
        cmp #$0D
        bne @rd
        LDAL CKPS               ; gleiche Groesse?
        asl
        tax
        LDALX CKPT
        pha
        LDAL CKPZ
        asl
        tax
        pla
        CMPLX CKPT
        beq @ask
        lda #$FFFF
        STAL CKPE
        lda #7
        bra @ss
@ask:   lda #1
@ss:    STAL CKPST
        bra @rd
@sn:    LDAL CKPS
        inc a
        CMPL CKPN
        bcc *+5
        lda #0
        STAL CKPS
        bra @rd
@sp:    LDAL CKPS
        bne *+6
        LDAL CKPN
        dec a
        STAL CKPS
        bra @rd
@zn:    LDAL CKPZ
        inc a
        CMPL CKPN
        bcc *+5
        lda #0
        STAL CKPZ
        bra @rd
@zp:    LDAL CKPZ
        bne *+6
        LDAL CKPN
        dec a
        STAL CKPZ
@rd:    CALL redraw_win
        rts
; auf eine Taste warten. C=1: Esc
dc_wait:
        CALL redraw_win
@l:     CALL dg_event
        beq @l
        lda EVREC
        cmp #3
        bne @l
        lda EVREC+2
        and #$00FF
        cmp #$1B
        beq @esc
        clc
        rts
@esc:   sec
        rts
; Block CKPR (im Durchgang) -> Zeiger im Parameterblock, Blocknummer
dc_ptr: LDAL CKPR               ; Lage = Block * 512 (32 Bit)
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        STAL CKPQ
        LDAL CKPR
        xba
        and #$FF00
        asl
        clc
        ADCL CKPB
        STAL dc_pio+4
        LDAL CKPQ
        ADCL CKPB+2
        STAL dc_pio+6
        LDAL CKPP
        clc
        ADCL CKPR
        STAL dc_pio+12
        lda #0
        STAL dc_pio+14
        rts
; Lesen ($202F) oder Schreiben ($2030) von CKPK Bloecken ab CKPP, Geraet in X. C=1 Fehler/Esc
dc_io:  STAL CKPI
        txa
        STAL dc_pio+2
        lda #0
        STAL CKPR
@l:     LDAL CKPR
        CMPL CKPK
        bcs @ok
        lda #3
        STAL CKPE               ; (Zaehler der Versuche)
@t:     jsr dc_ptr
        LDAL CKPI
        ldx #dc_pio
        jsr yC_gsos
        bcc @n
        tax
        LDAL CKPE
        dec a
        STAL CKPE
        bne @t
        txa
        STAL CKPE
        lda #7
        STAL CKPST
        sec
        rts
@n:     LDAL CKPR
        inc a
        STAL CKPR
        and #$000F              ; alle 16 Bloecke: Esc?
        bne @l
        JSLF xf_df_esc
        bcc @l
        lda #8
        STAL CKPST
        sec
        rts
@ok:    clc
        rts
dc_run: LDAL CKPS
        asl
        tax
        LDALX CKPT
        STAL CKPTT
        lda #0
        STAL CKPP
        STAL CKPH
        STAL CKPH+2
        LDAL CKPTT              ; Puffer: so gross wie moeglich
        STAL CKPC
@al:    pha
        pha
        LDAL CKPC               ; * 512
        xba
        and #$00FF
        lsr
        pha
        LDAL CKPC
        xba
        and #$FF00
        asl
        pha
        lda USERID
        pha
        pea $C000
        pea $0000
        pea $0000
        TOOL $0902
        pla
        STAL CKPH
        pla
        STAL CKPH+2
        bcc @got
        lda #0
        STAL CKPH
        STAL CKPH+2
        LDAL CKPC
        lsr
        STAL CKPC
        cmp #16
        bcs @al
        lda #$0201              ; kein Speicher
        STAL CKPE
        lda #7
        STAL CKPST
        jmp @end
@got:   LDAL CKPH
        sta PDST
        LDAL CKPH+2
        sta PDST+2
        ldy #2
        lda [PDST],y
        STAL CKPB+2
        lda [PDST]
        STAL CKPB
        phk
        phk
        pla
        and #$00FF
        STAL dc_pio+6
@pass:  LDAL CKPTT              ; Bloecke dieses Durchgangs
        sec
        SBCL CKPP
        CMPL CKPC
        bcc *+6
        LDAL CKPC
        STAL CKPK
        LDAL CKPS
        CMPL CKPZ
        bne @rd
        LDAL CKPP               ; ein Laufwerk: ab dem zweiten Durchgang Quelle wieder einlegen
        beq @rd
        lda #5
        STAL CKPST
        jsr dc_wait
        bcs @esc
@rd:    lda #2
        STAL CKPST
        CALL redraw_win
        LDAL CKPS
        asl
        tax
        LDALX CKPD
        tax
        lda #$202F
        jsr dc_io
        bcs @end
        LDAL CKPS
        CMPL CKPZ
        bne @wr
        lda #4
        STAL CKPST
        jsr dc_wait
        bcs @esc
@wr:    lda #3
        STAL CKPST
        CALL redraw_win
        LDAL CKPZ
        asl
        tax
        LDALX CKPD
        tax
        lda #$2030
        jsr dc_io
        bcs @end
        LDAL CKPP
        clc
        ADCL CKPK
        STAL CKPP
        CMPL CKPTT
        bcs *+5
        jmp @pass
        lda #6
        STAL CKPST
        bra @end
@esc:   lda #8
        STAL CKPST
@end:   LDAL CKPH
        ORAL CKPH+2
        beq @x
        LDAL CKPH+2
        pha
        LDAL CKPH
        pha
        TOOL $1002
@x:     CALL redraw_win
        rts

; ---------- 77: CoGS-Karte, technische Angaben ----------
; Ergaenzt das Kontrollfeld (cogspanel.inc) um das, was das CoGS-SDK 1.0 zusaetzlich
; beschreibt: Temperatur, Spannung und Laufzeit (STATUS, neuere Firmware), Takt, Grund des
; letzten Neustarts und Seriennummer (CARD_INFO), die letzte TLS-Verbindung (TLS_INFO).
; Nur Abfragen, nichts wird veraendert. Gefragt wird beim Oeffnen und mit R.
CIKIND = 77
CI_W   = 270
CI_H   = 120
CCIOK:  .word 0                 ; 0 keine Karte, 1 gefragt
CCIP:   .res 4                  ; PING
CCISN:  .word 0
CCIS:   .res 18                 ; STATUS
CCICN:  .word 0
CCIC:   .res 14                 ; CARD_INFO
CCITN:  .word 0
CCIT:   .res 96                 ; TLS_INFO
CCIY:   .word 0
CCIO:   .word 0
ci_open:
        jsr ci_ask
        lda #CIKIND
        ldx #CI_W
        ldy #CI_H
        jmp yC_open
; ein Befehl ohne Inhalt. C=1: keine Antwort
ci_cmd: sta CXOP
        stz CXPN
        stz CXHOST
        stz CXRAW
        stz CXDST
        lda #300
        sta CXTMO
        JSLF xf_cg_tool
        rts
ci_ask: lda #0
        STAL CCIOK
        STAL CCISN
        STAL CCICN
        STAL CCITN
        stz NABORT              ; Netz starten (sucht die Karte), wie die DOS-Befehle
        JSLF xf_net_start
        lda NCARD
        cmp #2
        beq *+3
        rts
        JSLF xf_cg_flush
        lda #$00
        jsr ci_cmd
        bcc *+3
        rts
        LDAL CXBUF
        STAL CCIP
        LDAL CXBUF+2
        STAL CCIP+2
        lda #1
        STAL CCIOK
        lda #$01
        jsr ci_cmd
        bcs @c
        ldx #0
@s:     LDALX CXBUF
        STALX CCIS
        inx
        inx
        cpx #18
        bcc @s
        lda CXLEN
        STAL CCISN
@c:     lda #$0A
        jsr ci_cmd
        bcs @t
        ldx #0
@k:     LDALX CXBUF
        STALX CCIC
        inx
        inx
        cpx #14
        bcc @k
        lda CXLEN
        STAL CCICN
@t:     lda #$09
        jsr ci_cmd
        bcs @r
        ldx #0
@l:     LDALX CXBUF
        STALX CCIT
        inx
        inx
        cpx #96
        bcc @l
        lda CXLEN
        cmp #97
        bcc *+5
        lda #96
        STAL CCITN
@r:     rts
; Zeile CCIY ausgeben und weiterzaehlen
ci_line:
        lda #WX+8
        sta SX
        LDAL CCIY
        sta SY
        clc
        adc #10
        STAL CCIY
        lda #BLACK
        CALL setcolor
        jmp uC_draw
; Zeichenkette mit Laengenbyte ab CCIT+X in den Text -> X dahinter
ci_str: LDALX CCIT
        and #$00FF
        tay
        inx
@c:     cpy #0
        beq @e
        txa
        CMPL CCITN
        bcs @e
        LDALX CCIT
        and #$007F
        cmp #$20
        bcc *+5
        jsr uC_ch
        inx
        dey
        bra @c
@e:     rts
ci_draw:
        lda #CI_W
        ldx #CI_H
        jsr yC_bg
        lda #WY+19
        STAL CCIY
        LDAL CCIOK
        bne @have
        jsr uC_clr
        lda #ci_no
        ldx #ci_no_en
        jsr uC_sl
        jmp ci_line
@have:  jsr uC_clr              ; Firmware, Protokoll
        lda #ci_fw
        ldx #ci_fw_en
        jsr uC_sl
        LDAL CCIP
        and #$00FF
        ldx #0
        jsr uC_num
        lda #'.'
        jsr uC_ch
        LDAL CCIP+1
        and #$00FF
        ldx #0
        jsr uC_num
        lda #ci_pr
        ldx #ci_pr_en
        jsr uC_sl
        LDAL CCIP+2
        and #$00FF
        ldx #0
        jsr uC_num
        jsr ci_line
        LDAL CCISN              ; Temperatur, Spannung
        cmp #11
        bcs *+5
        jmp @nc
        jsr uC_clr
        lda #ci_te
        ldx #ci_te_en
        jsr uC_sl
        LDAL CCIS+9
        ldx #10
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #0
        jsr uC_num
        lda #','
        jsr uC_ch
        pla
        ldx #0
        jsr uC_num
        lda #ci_gc
        ldx #ci_gc_en
        jsr uC_sl
        LDAL CCISN
        cmp #13
        bcc @tl
        LDAL CCIS+11
        beq @tl
        lda #ci_vo
        ldx #ci_vo_en
        jsr uC_sl
        LDAL CCIS+11
        ldx #1000
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #0
        jsr uC_num
        lda #','
        jsr uC_ch
        pla
        ldx #10
        CALL gdiv
        lda GMC
        ldx #2
        jsr uC_num
        lda #' '
        jsr uC_ch
        lda #'V'
        jsr uC_ch
@tl:    jsr ci_line
        LDAL CCISN              ; Laufzeit
        cmp #17
        bcc @nc
        jsr uC_clr
        lda #ci_up
        ldx #ci_up_en
        jsr uC_sl
        LDAL CCIS+13
        STAL DXZP
        LDAL CCIS+15
        STAL DXZP+2
        lda #60
        STAL DXZD
        jsr dx_div              ; Minuten (bis 45 Tage)
        ldx #60
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #24
        CALL gdiv
        lda GMR
        pha
        lda GMC
        ldx #0
        jsr uC_num
        lda #ci_dy
        ldx #ci_dy_en
        jsr uC_sl
        pla
        ldx #0
        jsr uC_num
        lda #':'
        jsr uC_ch
        pla
        ldx #2
        jsr uC_num
        lda #' '
        jsr uC_ch
        lda #'h'
        jsr uC_ch
        jsr ci_line
@nc:    LDAL CCICN              ; Takt, Neustart, Seriennummer
        cmp #13
        bcs *+5
        jmp @nt
        jsr uC_clr
        lda #ci_ck
        ldx #ci_ck_en
        jsr uC_sl
        LDAL CCIC+9
        STAL DXZP
        LDAL CCIC+11
        STAL DXZP+2
        lda #10000
        STAL DXZD
        jsr dx_div
        ldx #100
        CALL gdiv
        lda GMC
        ldx #0
        jsr uC_num
        lda #ci_mh
        ldx #ci_mh_en
        jsr uC_sl
        LDAL CCIC+8
        and #$00FF
        beq @rn
        lda #ci_r1
        ldx #ci_r1_en
        bra @rs
@rn:    lda #ci_r0
        ldx #ci_r0_en
@rs:    jsr uC_sl
        jsr ci_line
        jsr uC_clr
        lda #ci_sn
        ldx #ci_sn_en
        jsr uC_sl
        ldx #0
@sn:    phx
        LDALX CCIC
        jsr hx_h2
        plx
        inx
        cpx #8
        bcc @sn
        jsr ci_line
@nt:    LDAL CCITN              ; letzte TLS-Verbindung
        cmp #3
        bcc @ft
        LDAL CCIT
        and #$00FF
        beq @ft
        jsr uC_clr
        lda #ci_tl
        ldx #ci_tl_en
        jsr uC_sl
        ldx #2
        jsr ci_str
        phx
        LDAL CCIT+1
        and #$00FF
        beq @uv
        lda #ci_v1
        ldx #ci_v1_en
        bra @vs
@uv:    lda #ci_v0
        ldx #ci_v0_en
@vs:    jsr uC_sl
        jsr ci_line
        jsr uC_clr
        plx
        jsr ci_str
        phx
        jsr ci_line
        jsr uC_clr
        plx
        jsr ci_str
        jsr ci_line
@ft:    LDAL CCISN
        cmp #11
        bcs @hint
        LDAL CCICN
        ORAL CCITN
        bne @hint
        jsr uC_clr
        lda #ci_old
        ldx #ci_old_en
        jsr uC_sl
        jsr ci_line
@hint:  lda #WX+8
        sta SX
        lda #WY+CI_H-13
        sta SY
        lda #ci_ht
        ldx #ci_ht_en
        jmp uC_at
ci_click:
        rts
ci_key: jsr u12_esc
        bcc *+3
        rts
        lda KEYC
        and #$00DF
        cmp #'R'
        bne @r
        jsr ci_ask
        CALL redraw_win
@r:     rts

; ---------- 76: Tetris ----------
; Feld 10 x 18. Pfeil links/rechts schiebt, hoch dreht, runter laesst schneller fallen,
; Leertaste laesst fallen (oder startet), P Pause, N neues Spiel, Esc schliesst.
; Punkte je Reihen auf einmal: 40, 100, 300, 1200, mal (Stufe + 1); alle 10 Reihen eine Stufe.
TTKIND = 76
TT_C   = 10
TT_R   = 18
TT_W   = TT_C*8+16+74
TT_H   = 16+TT_R*8+10
CTTF:   .res TT_C*TT_R          ; Feld: 0 leer, sonst Farbe
CTTP:   .word 0                 ; Stein 0..6
CTTO:   .word 0                 ; Drehung 0..3
CTTX:   .word 0                 ; Lage (links oben des 4x4-Felds; X kann -1, -2 sein)
CTTY:   .word 0
CTTN:   .word 0                 ; naechster Stein
CTTS:   .word 0                 ; 0 bereit, 1 laeuft, 2 Pause, 3 aus
CTTSC:  .res 4                  ; Punkte
CTTL:   .word 0                 ; Reihen
CTTT:   .res 2                  ; Tick des letzten Fallens
CTTA:   .word 0
CTTB:   .word 0
CTTI:   .word 0
CTTJ:   .word 0
CTTQ:   .word 0
CTTU:   .word 0
CTTV:   .word 0
tt_col: .byte 12,9,5,4,7,13,2  ; Farben der sieben Steine
        .byte 0
tt_pts: .word 40, 100, 300, 1200
tt_sh:
        .byte $10,$11,$12,$13   ; I 0
        .byte $02,$12,$22,$32   ; I 1
        .byte $20,$21,$22,$23   ; I 2
        .byte $01,$11,$21,$31   ; I 3
        .byte $01,$02,$11,$12   ; O 0
        .byte $12,$13,$22,$23   ; O 1
        .byte $21,$22,$31,$32   ; O 2
        .byte $10,$11,$20,$21   ; O 3
        .byte $01,$10,$11,$12   ; T 0
        .byte $01,$11,$12,$21   ; T 1
        .byte $10,$11,$12,$21   ; T 2
        .byte $01,$10,$11,$21   ; T 3
        .byte $01,$02,$10,$11   ; S 0
        .byte $01,$11,$12,$22   ; S 1
        .byte $11,$12,$20,$21   ; S 2
        .byte $00,$10,$11,$21   ; S 3
        .byte $00,$01,$11,$12   ; Z 0
        .byte $02,$11,$12,$21   ; Z 1
        .byte $10,$11,$21,$22   ; Z 2
        .byte $01,$10,$11,$20   ; Z 3
        .byte $00,$10,$11,$12   ; J 0
        .byte $01,$02,$11,$21   ; J 1
        .byte $10,$11,$12,$22   ; J 2
        .byte $01,$11,$20,$21   ; J 3
        .byte $02,$10,$11,$12   ; L 0
        .byte $01,$11,$21,$22   ; L 1
        .byte $10,$11,$12,$20   ; L 2
        .byte $00,$01,$11,$21   ; L 3
tt_open:
        jsr tt_new
        lda #TTKIND
        ldx #TT_W
        ldy #TT_H
        jmp yC_open
tt_new: ldx #TT_C*TT_R-2
        lda #0
@z:     STALX CTTF
        dex
        dex
        bpl @z
        STAL CTTSC
        STAL CTTSC+2
        STAL CTTL
        STAL CTTS
        jsr dx_tick
        EORL CSNZ
        ora #1
        STAL CSNZ
        jsr tt_pick
        STAL CTTN
; naechsten Stein ins Feld. C=1: kein Platz (Spiel aus)
tt_spawn:
        LDAL CTTN
        STAL CTTP
        jsr tt_pick
        STAL CTTN
        lda #0
        STAL CTTO
        STAL CTTY
        lda #3
        STAL CTTX
        jmp tt_fit
tt_pick:
        jsr sn_rnd
        and #$7FFF
        ldx #7
        CALL gdiv
        lda GMR
        rts
; Zelle CTTI (0..3) des Steins CTTP in Drehung CTTO bei CTTX,CTTY -> X = Spalte, Y = Zeile
tt_cell:
        LDAL CTTP
        asl
        asl
        clc
        ADCL CTTO
        asl
        asl
        clc
        ADCL CTTI
        tax
        LDALX tt_sh
        pha
        lsr
        lsr
        lsr
        lsr
        and #$000F
        clc
        ADCL CTTY
        tay
        pla
        and #$000F
        clc
        ADCL CTTX
        tax
        rts
; passt der Stein so? C=1 nein
tt_fit: lda #0
        STAL CTTI
@l:     jsr tt_cell
        cpx #TT_C               ; (auch negative Spalten: als grosse Zahl draussen)
        bcs @no
        cpy #TT_R
        bcs @no
        jsr tt_ix
        LDALX CTTF
        and #$00FF
        bne @no
        LDAL CTTI
        inc a
        STAL CTTI
        cmp #4
        bcc @l
        clc
        rts
@no:    sec
        rts
; Spalte X, Zeile Y -> X = Index im Feld
tt_ix:  txa
        STAL CTTA
        tya
        asl
        STAL CTTB
        asl
        asl
        clc
        ADCL CTTB
        clc
        ADCL CTTA
        tax
        rts
; Stein festsetzen, volle Reihen raeumen, naechster Stein
tt_lock:
        lda #0
        STAL CTTI
@l:     jsr tt_cell
        jsr tt_ix
        phx
        LDAL CTTP
        tax
        LDALX tt_col
        plx
        sep #$20
        .a8
        STALX CTTF
        rep #$20
        .a16
        LDAL CTTI
        inc a
        STAL CTTI
        cmp #4
        bcc @l
        lda #0                  ; volle Reihen
        STAL CTTU
        lda #TT_R-1
        STAL CTTJ
@row:   LDAL CTTJ               ; Zeile voll?
        ldx #TT_C
        CALL gmul
        STAL CTTQ
        lda #0
        STAL CTTI
@c:     LDAL CTTQ
        clc
        ADCL CTTI
        tax
        LDALX CTTF
        and #$00FF
        beq @nf
        LDAL CTTI
        inc a
        STAL CTTI
        cmp #TT_C
        bcc @c
        LDAL CTTU               ; voll: alles darueber eine Zeile tiefer, dieselbe Zeile noch einmal
        inc a
        STAL CTTU
        LDAL CTTQ
        clc
        adc #TT_C-1
        tax
@mv:    cpx #TT_C
        bcc @top
        sep #$20
        .a8
        LDALX CTTF-TT_C
        STALX CTTF
        rep #$20
        .a16
        dex
        bra @mv
@top:   sep #$20
        .a8
        lda #0
        STALX CTTF
        rep #$20
        .a16
        dex
        bpl @top
        bra @row
@nf:    LDAL CTTJ
        dec a
        STAL CTTJ
        bpl @row
        LDAL CTTU
        beq @sp
        dec a                   ; Punkte
        asl
        tax
        LDALX tt_pts
        STAL DXZA
        LDAL CTTL
        ldx #10
        CALL gdiv
        lda GMC
        inc a
        STAL DXZB
        jsr dx_mul
        LDAL DXZP
        clc
        ADCL CTTSC
        STAL CTTSC
        LDAL DXZP+2
        ADCL CTTSC+2
        STAL CTTSC+2
        LDAL CTTL
        clc
        ADCL CTTU
        STAL CTTL
        TOOL $2C03
@sp:    jsr tt_spawn
        bcc @r
        lda #3
        STAL CTTS
        TOOL $2C03
@r:     rts
; eine Zeile tiefer; geht es nicht: festsetzen. C=1: festgesetzt
tt_down:
        LDAL CTTY
        inc a
        STAL CTTY
        jsr tt_fit
        bcc @r
        LDAL CTTY
        dec a
        STAL CTTY
        jsr tt_lock
        sec
@r:     rts
; Feld X,Y in Farbe A (8 x 8, mit Rand)
tt_box: pha
        txa
        asl
        asl
        asl
        clc
        adc #WX+8
        sta RX
        tya
        asl
        asl
        asl
        clc
        adc #WY+18
        sta RY
        lda #7
        sta RW
        sta RH
        pla
        jmp yC_fill
tt_draw:
        lda #TT_W
        ldx #TT_H
        jsr yC_bg
        lda #WX+7
        sta RX
        lda #WY+17
        sta RY
        lda #TT_C*8+1
        sta RW
        lda #TT_R*8+1
        sta RH
        lda #BLACK
        jsr yC_fill
        lda #0                  ; liegende Steine
        STAL CTTJ
@fr:    lda #0
        STAL CTTV
@fc:    LDAL CTTJ
        ldx #TT_C
        CALL gmul
        clc
        ADCL CTTV
        tax
        LDALX CTTF
        and #$00FF
        beq @fn
        pha
        LDAL CTTV
        tax
        LDAL CTTJ
        tay
        pla
        jsr tt_box
@fn:    LDAL CTTV
        inc a
        STAL CTTV
        cmp #TT_C
        bcc @fc
        LDAL CTTJ
        inc a
        STAL CTTJ
        cmp #TT_R
        bcc @fr
        LDAL CTTS               ; der fallende Stein (nicht im Zustand "aus")
        cmp #3
        beq @side
        lda #0
        STAL CTTI
@pc:    jsr tt_cell
        phx
        LDAL CTTP
        tax
        LDALX tt_col
        and #$00FF
        plx
        jsr tt_box
        LDAL CTTI
        inc a
        STAL CTTI
        cmp #4
        bcc @pc
@side:  LDAL CTTP               ; rechts: naechster Stein (als waere er der fallende, an anderer Stelle)
        pha
        LDAL CTTO
        pha
        LDAL CTTX
        pha
        LDAL CTTY
        pha
        LDAL CTTN
        STAL CTTP
        lda #0
        STAL CTTO
        lda #TT_C+2
        STAL CTTX
        lda #2
        STAL CTTY
        lda #0
        STAL CTTI
@nx:    jsr tt_cell
        phx
        LDAL CTTP
        tax
        LDALX tt_col
        and #$00FF
        plx
        jsr tt_box
        LDAL CTTI
        inc a
        STAL CTTI
        cmp #4
        bcc @nx
        pla
        STAL CTTY
        pla
        STAL CTTX
        pla
        STAL CTTO
        pla
        STAL CTTP
        jsr tt_sx
        lda #WY+20
        sta SY
        lda #tt_tn
        ldx #tt_tn_en
        jsr uC_at
        jsr tt_sx
        lda #WY+62
        sta SY
        lda #tt_tp
        ldx #tt_tp_en
        jsr uC_at
        jsr uC_clr
        LDAL CTTSC+2
        beq @p16
        lda #'>'                ; (ueber 65535: nur noch die Tausender zeigen)
        jsr uC_ch
        LDAL CTTSC
        STAL DXZP
        LDAL CTTSC+2
        STAL DXZP+2
        lda #1000
        STAL DXZD
        jsr dx_div
        ldx #0
        jsr uC_num
        lda #'T'
        jsr uC_ch
        bra @pd
@p16:   LDAL CTTSC
        ldx #0
        jsr uC_num
@pd:    jsr tt_sx
        lda #WY+72
        sta SY
        jsr uC_draw
        jsr tt_sx
        lda #WY+88
        sta SY
        lda #tt_tl
        ldx #tt_tl_en
        jsr uC_at
        jsr uC_clr
        LDAL CTTL
        ldx #0
        jsr uC_num
        jsr tt_sx
        lda #WY+98
        sta SY
        jsr uC_draw
        jsr tt_sx
        lda #WY+114
        sta SY
        lda #tt_tv
        ldx #tt_tv_en
        jsr uC_at
        jsr uC_clr
        LDAL CTTL
        ldx #10
        CALL gdiv
        lda GMC
        inc a
        ldx #0
        jsr uC_num
        jsr tt_sx
        lda #WY+124
        sta SY
        jsr uC_draw
        LDAL CTTS               ; Zustand
        cmp #1
        beq @r
        asl
        asl
        tax
        LDALX tt_st+2
        pha
        LDALX tt_st
        plx
        pha
        phx
        jsr uC_clr
        plx
        pla
        jsr uC_sl
        jsr tt_sx
        lda #WY+144
        sta SY
        jsr uC_draw
@r:     rts
tt_sx:  lda #WX+TT_C*8+22
        sta SX
        rts
tt_st:  .addr tt_s0, tt_s0_en, tt_s0, tt_s0_en, tt_s2, tt_s2_en, tt_s3, tt_s3_en
tt_click:
        rts
tt_key: jsr u12_esc
        bcc *+3
        rts
        lda KEYC
        and #$00FF
        tax
        ora #$20
        cmp #'n'
        bne @k1
        jsr tt_new
        jmp @rd
@k1:    cmp #'p'
        bne @k2
        LDAL CTTS
        cmp #1
        beq @pa
        cmp #2
        beq *+5
        jmp @r
        jmp @run
@pa:    lda #2
        STAL CTTS
        jmp @rd
@k2:    LDAL CTTS
        cmp #1
        beq @play
        cpx #' '                ; Leertaste oder Return: los / weiter / neues Spiel
        beq @go
        cpx #$0D
        beq *+5
        jmp @r
@go:    LDAL CTTS
        cmp #3
        bne @run
        jsr tt_new
@run:   lda #1
        STAL CTTS
        jsr dx_tick
        STAL CTTT
        jmp @rd
@play:  cpx #$08
        bne @p1
        LDAL CTTX
        dec a
        bra @tx
@p1:    cpx #$15
        bne @p2
        LDAL CTTX
        inc a
@tx:    pha
        LDAL CTTX
        STAL CTTU
        pla
        STAL CTTX
        jsr tt_fit
        bcc @rd
        LDAL CTTU
        STAL CTTX
        rts
@p2:    cpx #$0B
        bne @p3
        LDAL CTTO
        STAL CTTU
        inc a
        and #3
        STAL CTTO
        jsr tt_fit
        bcc @rd
        LDAL CTTU
        STAL CTTO
        rts
@p3:    cpx #$0A
        bne @p4
        jsr tt_down
        bra @rd
@p4:    cpx #' '
        bne @r
@hd:    jsr tt_down
        bcc @hd
@rd:    CALL redraw_win
@r:     rts
tt_tick:
        lda WIN
        cmp #TTKIND
        bne @r
        LDAL CTTS
        cmp #1
        bne @r
        LDAL CTTL               ; Pause zwischen zwei Schritten: 30 Ticks, je Stufe 3 weniger, mindestens 4
        ldx #10
        CALL gdiv
        lda GMC
        cmp #9
        bcc *+5
        lda #9
        STAL CTTU
        asl
        clc
        ADCL CTTU
        eor #$FFFF
        sec
        adc #30
        cmp #4
        bcs *+5
        lda #4
        STAL CTTU
        jsr dx_tick
        tax
        sec
        SBCL CTTT
        CMPL CTTU
        bcc @r
        txa
        STAL CTTT
        jsr tt_down
        CALL redraw_win
@r:     rts

; ================================================================
; 2.4.9: Optik - Fensterschatten, Zeiger-Designs, Andocken, Schreibtisch-Minis.
; Einstellungen in *:System:GSOS95.UI2 (Schatten, Zeiger, Minis), gewaehlt im
; Schreibtisch-Menue (Wahltaste-Klick auf den freien Schreibtisch).
; ================================================================
CSHA:   .word 0                 ; Fensterschatten
CCUR:   .word 0                 ; Zeiger 0..2
CMIN:   .word 0                 ; Schreibtisch-Minis
CSTO:   .word 0                 ; 2.4.12: 1 = grosse Samples nicht streamen
CU2L:   .word 0                 ; geladen
u2path: .word 19
        .byte "*:System:GSOS95.UI2"
u2_set: lda #u2path
        STAL CFP
        lda #CSHA
        STAL CFB
        lda #8
        STAL CFL
        rts
u2_load:
        LDAL CU2L
        beq *+3
        rts
        lda #1
        STAL CU2L
        jsr u2_set
        jsr cf_load
        LDAL CSHA
        and #1
        STAL CSHA
        LDAL CMIN
        and #1
        STAL CMIN
        LDAL CCUR
        cmp #3
        bcc *+5
        lda #0
        STAL CCUR
        LDAL CSTO               ; 2.4.12: Streamen aus?
        and #1
        STAL CSTO
        STAL MUSTOFF
; Zeigerbild setzen
u2_cur: LDAL CCUR
        asl
        tax
        LDALX @t
        sta CURSPRV
        rts
@t:     .addr i_cursor, i_cursor2, i_cursor3
u2_save:
        jsr u2_set
        jmp cf_save
; aus redraw_core (app.s), nach jedem Fenster: schmaler Schatten rechts und unten
xf_ui_shadow:
        LDAL CSHA
        beq @r
        lda #WX
        clc
        adc CW
        sta RX
        lda #WY+3
        sta RY
        lda #2
        sta RW
        lda CH
        sta RH
        lda #DKGRAY
        jsr yC_fill
        lda #WX+3
        sta RX
        lda #WY
        clc
        adc CH
        sta RY
        lda CW
        dec a
        sta RW
        lda #2
        sta RH
        lda #DKGRAY
        jsr yC_fill
@r:     rtl
; aus drag_window (windows.s): mit Schatten ist die Flaeche des Fensters zwei Punkte groesser
xf_ui_dfwh:
        LDAL CSHA
        beq @r
        lda UW                  ; (UW/UH bestimmen die Flaeche, die drag_apply neu zeichnet)
        inc a
        inc a
        sta UW
        lda UH
        inc a
        inc a
        sta UH
@r:     rtl
; aus drag_window nach dem Loslassen: Explorer am linken/rechten Rand losgelassen ->
; halber Bildschirm (die Maximieren-Schaltflaeche stellt die alte Lage wieder her)
xf_ui_dragend:
        lda NWIN
        bne *+3
        rtl
        dec a
        CALL recaddr
        sta PB
        lda (PB)
        cmp #1
        beq @ex
        cmp #4
        beq @ex
        rtl
@ex:    ldx #0
        lda MX
        cmp #3
        bcc @set
        ldx #160
        cmp #317
        bcs @set
        rtl
@set:   phx
        ldy #R_MAXI
        lda (PB),y
        bne @o
        ldy #R_X                ; alte Lage merken
        lda (PB),y
        ldy #R_OX
        sta (PB),y
        ldy #R_Y
        lda (PB),y
        ldy #R_OY
        sta (PB),y
        ldy #R_W
        lda (PB),y
        ldy #R_OW
        sta (PB),y
        ldy #R_H
        lda (PB),y
        ldy #R_OH
        sta (PB),y
@o:     pla
        ldy #R_X
        sta (PB),y
        lda #0
        ldy #R_Y
        sta (PB),y
        lda #160
        ldy #R_W
        sta (PB),y
        lda #186
        ldy #R_H
        sta (PB),y
        lda #1
        ldy #R_MAXI
        sta (PB),y
        lda NWIN
        dec a
        CALL win_load
        CALL redraw_all
        rtl
; ---------- Schreibtisch-Minis: kleine Tafel unten in der Mitte ----------
; Datum und Uhrzeit, freier Speicher, laufendes Musikstueck. Neu gezeichnet mit dem
; Schreibtisch; u2_tick laesst ihn neu zeichnen, wenn die Minute wechselt.
MN_X   = 96
MN_Y   = 152
MN_W   = 128
MN_H   = 31
CMNM:   .word $FFFF             ; Minute der letzten Anzeige
CMNT:   .res 8                  ; ReadTimeHex
mn_wd:  .addr mn_d1, mn_d1_en, mn_d2, mn_d2_en, mn_d3, mn_d3_en, mn_d4, mn_d4_en, mn_d5, mn_d5_en, mn_d6, mn_d6_en, mn_d7, mn_d7_en
mn_time:
        pha
        pha
        pha
        pha
        TOOL $0D03
        pla
        STAL CMNT
        pla
        STAL CMNT+2
        pla
        STAL CMNT+4
        pla
        STAL CMNT+6
        rts
mn_draw:
        LDAL CMIN
        bne *+3
        rts
        lda #MN_X
        sta RX
        lda #MN_Y
        sta RY
        lda #MN_W
        sta RW
        lda #MN_H
        sta RH
        lda #GRAY
        jsr yC_fill
        lda #0
        jsr yC_bev
        jsr mn_time
        LDAL CMNT+1
        and #$00FF
        STAL CMNM
        jsr uC_clr              ; Wochentag, Tag.Monat.Jahr  Stunde:Minute
        LDAL CMNT+7
        and #$00FF
        beq @nw
        cmp #8
        bcs @nw
        dec a
        asl
        asl
        tax
        LDALX mn_wd+2
        pha
        LDALX mn_wd
        plx
        jsr uC_sl
        lda #' '
        jsr uC_ch
@nw:    LDAL CMNT+4
        and #$00FF
        inc a
        ldx #0
        jsr uC_num
        lda #'.'
        jsr uC_ch
        LDAL CMNT+5
        and #$00FF
        inc a
        ldx #0
        jsr uC_num
        lda #'.'
        jsr uC_ch
        LDAL CMNT+3
        and #$00FF
        clc
        adc #1900
        ldx #0
        jsr uC_num
        lda #' '
        jsr uC_ch
        lda #' '
        jsr uC_ch
        LDAL CMNT+2
        and #$00FF
        ldx #2
        jsr uC_num
        lda #':'
        jsr uC_ch
        LDAL CMNT+1
        and #$00FF
        ldx #2
        jsr uC_num
        lda #MN_Y+3
        sta SY
        lda #BLACK
        CALL setcolor
        lda #MN_X+MN_W/2
        jsr uC_ctr
        jsr uC_clr              ; freier Speicher
        lda #mn_fr
        ldx #mn_fr_en
        jsr uC_sl
        pha
        pha
        TOOL $1B02              ; FreeMem
        pla
        STAL DXZP
        pla
        STAL DXZP+2
        lda #1024
        STAL DXZD
        jsr dx_div
        ldx #0
        jsr uC_num
        lda #' '
        jsr uC_ch
        lda #'K'
        jsr uC_ch
        lda #'B'
        jsr uC_ch
        lda #MN_Y+12
        sta SY
        lda #MN_X+MN_W/2
        jsr uC_ctr
        jsr uC_clr              ; Musik
        LDAL MUON
        beq @nm
        lda #mn_mu
        ldx #mn_mu_en
        jsr uC_sl
        bra @md
@nm:    lda #mn_nm
        ldx #mn_nm_en
        jsr uC_sl
@md:    lda #MN_Y+21
        sta SY
        lda #MN_X+MN_W/2
        jmp uC_ctr
; aus xf_ui_tick: Einstellungen laden, Minis jede Minute auffrischen
CMNQ:   .res 2
u2_tick:
        jsr u2_load
        LDAL CMIN
        beq @r
        lda VTON
        ora SHUT
        ora MENU
        bne @r
        pha                     ; nur alle zwei Sekunden nachsehen
        pha
        TOOL $2503
        pla
        plx
        and #$FF80
        CMPL CMNQ
        beq @r
        STAL CMNQ
        jsr mn_time
        LDAL CMNT+1
        and #$00FF
        CMPL CMNM
        beq @r
        lda #MN_X               ; nur die Tafel neu aufbauen
        sta KL
        lda #MN_X+MN_W
        sta KR
        lda #MN_Y
        sta KT
        lda #MN_Y+MN_H
        sta KB
        CALL redraw_rect
@r:     rts

; ================================================================
; 2.4.10: Unterverzeichnis-Bloecke ruecken beim Zusammenschieben mit.
; Die Besitzerkarte fuehrt sie als DX_DIR (dx_mdirs laeuft alle Verzeichnisse einmal ab;
; das Hauptverzeichnis bleibt, wo es ist). dx_dmove rueckt den Block hinter der Luecke:
;   Ziel belegen + Tabelle - Kopie schreiben - Verweise umstellen (Eintrag im
;   Elternverzeichnis, Vorgaenger/Nachfolger der Kette, bei einem Schluesselblock der
;   Kopfzeiger aller Eintraege, Elternzeiger der Unterverzeichnisse dieses Blocks) -
;   alten Block freigeben. Bis zum Schluss sind alter und neuer Block gueltig und gleich;
;   ein Abbruch dazwischen laesst hoechstens einen verlorenen Block und einen
;   Rueckwaertszeiger auf die alte Kopie zurueck (ScanDisk).
; Nur Verzeichnisse mit der ueblichen Eintragslaenge $27 und 13 Eintraegen je Block.
; ================================================================
DX_DIR = $FFFE
DXDIR:  .word 0                 ; dx_own2: der Block ist ein Verzeichnisblock
DYB:    .word 0                 ; alter Block
DYT:    .word 0                 ; neuer Block
DYPV:   .word 0                 ; Vorgaenger
DYNX:   .word 0                 ; Nachfolger
DYPB:   .word 0                 ; Block des Elterneintrags
DYPO:   .word 0                 ; seine Lage im Griff
DYI:    .word 0
DYC:    .word 0
DYG:    .word 0
DYQH:   .word 0
DYQT:   .word 0
DYQ:    .res 2*128              ; Warteschlange der Schluesselbloecke
DYK:    .word 0
DYF:    .word 0
; Wort bei Griff+Y -> A
dy_w:   jsr dx_p
        lda [PSRC],y
        rts
; alle Unterverzeichnis-Bloecke in die Karte
dx_mdirs:
        lda #DX_DIR
        STAL DXID
        lda #0
        STAL DYQH
        lda #1
        STAL DYQT
        lda #2
        STAL DYQ
        lda #0
        STAL DYG
@q:     LDAL DYQH
        CMPL DYQT
        bcc *+3
        rts
        asl
        tax
        LDALX DYQ
        STAL DYK
        STAL DYC
        LDAL DYQH
        inc a
        STAL DYQH
        lda #1
        STAL DYF
@b:     LDAL DYC
        bne *+5
        jmp @q
        CMPL DFTOT
        bcc *+5
        jmp @q
        LDAL DYG                ; (Kette im Kreis: aufhoeren)
        inc a
        STAL DYG
        CMPL DFTOT
        bcc *+3
        rts
        LDAL DYC
        ldx #$2000
        JSLF xf_df_rd
        bcc *+5
        jmp @q
        LDAL DYK
        cmp #2
        beq @e
        LDAL DYC
        jsr dx_mset
@e:     LDAL DYF                ; Eintraege: Unterverzeichnisse vormerken
        STAL DYI
@l:     LDAL DYI
        cmp #13
        bcs @n
        ldx #$27
        CALL gmul
        clc
        adc #$2004
        tay
        jsr dy_w
        and #$00F0
        cmp #$00D0
        bne @ln
        tya
        clc
        adc #$11
        tay
        jsr dy_w
        tax
        LDAL DYQT
        cmp #128
        bcs @ln
        asl
        phx
        tax
        pla
        STALX DYQ
        LDAL DYQT
        inc a
        STAL DYQT
@ln:    LDAL DYI
        inc a
        STAL DYI
        bra @l
@n:     lda #0
        STAL DYF
        ldy #$2002
        jsr dy_w
        STAL DYC
        jmp @b
; Verzeichnisblock DXX (hinter der Luecke) in den niedrigsten freien Block ab DFHB.
; C=0: gerueckt
dx_dmove:
        LDAL DXX
        STAL DYB
        LDAL DFHB
        STAL DXLO
        jsr dx_low
        bcc *+3
        rts
        CMPL DYB
        bcc *+4
        sec
        rts
        STAL DYT
        LDAL DYB
        ldx #$2200
        JSLF xf_df_rd
        bcc *+5
        jmp dx_fail
        ldy #$2200
        jsr dy_w
        STAL DYPV
        CMPL DFTOT
        bcc *+5
        jmp @no
        ldy #$2202
        jsr dy_w
        STAL DYNX
        CMPL DFTOT
        bcc *+5
        jmp @no
        LDAL DYPV
        beq *+5
        jmp @go
        ; Schluesselblock: Kopf pruefen, Elterneintrag suchen
        ldy #$2204
        jsr dy_w
        and #$00F0
        cmp #$00E0
        beq *+5
        jmp @no
        ldy #$2223
        jsr dy_w
        cmp #$0D27
        beq *+5
        jmp @no
        ldy #$2227
        jsr dy_w
        STAL DYPB
        cmp #2
        bcs *+5
        jmp @no
        CMPL DFTOT
        bcc *+5
        jmp @no
        ldy #$2229
        jsr dy_w
        and #$00FF
        beq @nj
        cmp #14
        bcc *+5
@nj:    jmp @no
        dec a
        ldx #$27
        CALL gmul
        clc
        adc #$2004
        STAL DYPO
        LDAL DYPB
        ldx #$2000
        JSLF xf_df_rd
        bcc *+5
        jmp dx_fail
        LDAL DYPO
        tay
        jsr dy_w
        and #$00F0
        cmp #$00D0
        beq *+5
        jmp @no
        LDAL DYPO
        clc
        adc #$11
        tay
        jsr dy_w
        CMPL DYB
        beq *+5
        jmp @no
@go:    LDAL DYT                ; --- ab hier wird geschrieben ---
        jsr dx_setused
        jsr dx_wbm
        bcc *+5
        jmp dx_fail
        LDAL DYT
        ldx #$2200
        JSLF xf_df_wr
        bcc *+5
        jmp dx_fail
        LDAL DYPV
        bne @chain
        LDAL DYPO               ; Elterneintrag (liegt noch bei $2000) auf den neuen Block
        clc
        adc #$11
        tay
        jsr dx_p
        LDAL DYT
        sta [PSRC],y
        LDAL DYPB
        ldx #$2000
        JSLF xf_df_wr
        bcc *+5
        jmp dx_fail
        bra @nx
@chain: LDAL DYPV               ; Vorgaenger: Zeiger nach vorn
        ldx #$2000
        JSLF xf_df_rd
        bcc *+5
        jmp dx_fail
        jsr dx_p
        ldy #$2002
        LDAL DYT
        sta [PSRC],y
        LDAL DYPV
        ldx #$2000
        JSLF xf_df_wr
        bcc *+5
        jmp dx_fail
@nx:    LDAL DYNX               ; Nachfolger: Zeiger zurueck
        beq @hp
        ldx #$2000
        JSLF xf_df_rd
        bcc *+5
        jmp dx_fail
        jsr dx_p
        ldy #$2000
        LDAL DYT
        sta [PSRC],y
        LDAL DYNX
        ldx #$2000
        JSLF xf_df_wr
        bcc *+5
        jmp dx_fail
@hp:    LDAL DYPV               ; Schluesselblock: Kopfzeiger aller Eintraege der Kette
        beq *+5
        jmp @ch
        LDAL DYT
        STAL DYC
        lda #1
        STAL DYF
        lda #0
        STAL DYG
@hb:    LDAL DYC
        bne *+5
        jmp @ch
        CMPL DFTOT
        bcc *+5
        jmp @ch
        LDAL DYG
        inc a
        STAL DYG
        cmp #2000
        bcc *+5
        jmp @ch
        LDAL DYC
        ldx #$2400
        JSLF xf_df_rd
        bcc *+5
        jmp dx_fail
        LDAL DYF
        STAL DYI
@he:    LDAL DYI
        cmp #13
        bcs @hw
        ldx #$27
        CALL gmul
        clc
        adc #$2404
        tay
        jsr dy_w
        and #$00F0
        beq @hn
        tya
        clc
        adc #$25
        tay
        LDAL DYT
        sta [PSRC],y
@hn:    LDAL DYI
        inc a
        STAL DYI
        bra @he
@hw:    LDAL DYC
        ldx #$2400
        JSLF xf_df_wr
        bcc *+5
        jmp dx_fail
        lda #0
        STAL DYF
        ldy #$2402
        jsr dy_w
        STAL DYC
        jmp @hb
@ch:    ldx #0                  ; Unterverzeichnisse, deren Eintrag in diesem Block steht
        LDAL DYPV
        bne *+5
        ldx #1
        txa
        STAL DYI
@ce:    LDAL DYI
        cmp #13
        bcc *+5
        jmp @fin
        ldx #$27
        CALL gmul
        clc
        adc #$2204
        tay
        jsr dy_w
        and #$00F0
        cmp #$00D0
        bne @cn
        tya
        clc
        adc #$11
        tay
        jsr dy_w
        beq @cn
        CMPL DFTOT
        bcs @cn
        STAL DYC
        ldx #$2400
        JSLF xf_df_rd
        bcc *+5
        jmp dx_fail
        ldy #$2427
        jsr dy_w
        CMPL DYB
        bne @cn                 ; (zeigt nicht auf uns: nicht anfassen)
        LDAL DYT
        sta [PSRC],y
        LDAL DYC
        ldx #$2400
        JSLF xf_df_wr
        bcc *+5
        jmp dx_fail
@cn:    LDAL DYI
        inc a
        STAL DYI
        jmp @ce
@fin:   LDAL DYB
        jsr dx_setfree
        LDAL DYB
        jsr dx_mclr
        lda #DX_DIR
        STAL DXID
        LDAL DYT
        jsr dx_mset
        lda #0                  ; Liste: Eintraege, die in diesem Block stehen
        STAL DYI
@le:    LDAL DYI
        CMPL DFTN
        bcs @ld
        asl
        asl
        asl
        clc
        adc #$5204
        tay
        jsr dy_w
        CMPL DYB
        bne @ln
        LDAL DYT
        sta [PSRC],y
@ln:    LDAL DYI
        inc a
        STAL DYI
        bra @le
@ld:    jsr dx_wbm
        bcc *+5
        jmp dx_fail
        INCL DXCD
        LDAL DFMOV
        inc a
        STAL DFMOV
        STAL DXMM
        clc
        rts
@no:    sec
        rts

; 2.4.10: nur die VTOC lesen und die Karte (280 Kaestchen = Bloecke) danach fuellen.
; Kein DOS 3.3 oder nicht lesbar: nichts aendern
dz_peek:
        lda #0
        STAL DZH
        STAL DZH+2
        LDAL LWSEL
        asl
        tax
        LDALX LWDV
        STAL DFDEV
        pha
        pha
        pea $0000
        pea $6000
        lda USERID
        pha
        pea $C010
        pea $0000
        pea $0000
        TOOL $0902
        pla
        STAL DFHN
        pla
        STAL DFHN+2
        bcc @h
        lda #0
        STAL DFHN
        STAL DFHN+2
        rts
@h:     lda #136
        ldx #$2000
        JSLF xf_df_rd
        bcc *+5
        jmp @x
        lda #0
        jsr dz_buf
        ldy #3
        jsr dz_g
        bne *+5
        jmp @x
        cmp #4
        bcc *+5
        jmp @x
        ldy #$34
        jsr dz_g
        cmp #35
        beq *+5
        jmp @x
        ldy #$35
        jsr dz_g
        cmp #16
        bne @x
        ldy #$27
        jsr dz_g
        cmp #122
        bne @x
        lda #0
        STAL DZBL
@b:     LDAL DZBL
        STAL DZD
        jsr dz_bs
        lda #0
        STAL DZN
        LDAL DZS1
        jsr dz_vf0
        bcs *+11
        INCL DZN
        LDAL DZS2
        jsr dz_vf0
        bcs *+11
        INCL DZN
        LDAL DZBL
        tax
        LDAL DZN
        sep #$20
        .a8
        STALX SKC
        rep #$20
        .a16
        LDAL DZBL
        inc a
        STAL DZBL
        cmp #280
        bcc @b
        lda #1
        STAL SKBPC
        lda #280
        STAL SKNC
@x:     jmp dz_free

; ================================================================
; 2.4.10: Startmenue-Symbole der neuen Programme (9 x 9, 16 = durchsichtig), Nr. 40..45:
; Hex-Betrachter, Diskette kopieren, Stoppuhr, Snake, Tetris, CoGS-Karte.
; Wie xf_ss_kicon10 (qk.inc): Symbol A bei SX, SY; RX/RY bleiben.
; ================================================================
MKP:    .res 2
MKI:    .res 2
MKX:    .res 2
MKY:    .res 2
xf_ss_kicon12:
        sec
        sbc #40
        ldx #81
        CALL gmul
        STAL MKP
        lda RX
        pha
        lda RY
        pha
        lda SY
        STAL MKY
        lda #0
        STAL MKI
@r:     lda #0
        STAL MKX
@c:     LDAL MKP
        clc
        ADCL MKI
        tax
        LDALX mk_all
        and #$00FF
        cmp #16
        bcs @n
        CALL setcolor
        LDAL MKX
        clc
        adc SX
        sta RX
        LDAL MKY
        sta RY
        lda #1
        sta RW
        sta RH
        CALL fillrect
@n:     INCL MKI
        INCL MKX
        LDAL MKX
        cmp #9
        bcc @c
        INCL MKY
        LDAL MKI
        cmp #81
        bcc @r
        pla
        sta RY
        pla
        sta RX
        rtl
; mk_all steht seit 2.4.12 in mkicons.inc (Bank X3)
; Einstiege aus dem Startmenue (startsub.s)
xf_ui_hex:
        jsr hx_open
        rtl
xf_ui_dcopy:
        jsr dc_open
        rtl
xf_ui_swatch:
        jsr sj_open
        rtl
xf_ui_snake:
        jsr sn_open
        rtl
xf_ui_tetris:
        jsr tt_open
        rtl
xf_ui_cogst:
        jsr ci_open
        rtl
xf_ui_rev:
        lda #0
        jsr bg_open
        rtl
xf_ui_c4:
        lda #1
        jsr bg_open
        rtl

; ================================================================
; 2.4.10: aus xf_ui_tick.
; a) Hat das Defragmentieren etwas verschoben, muss GS/OS neu starten, bevor irgendetwas
;    anderes geschieht: GS/OS merkt sich gelesene Bloecke und kennt die neue Lage nicht -
;    es wuerde Ordner an der alten Stelle suchen ("Disk may be damaged") und koennte alte
;    Bloecke zurueckschreiben. Darum sofort, ohne vorher noch eine Datei zu schreiben
;    (kein Protokoll, keine Einstellungen): Meldung, Taste oder Klick, OSShutdown mit Neustart.
; b) Der Sanduhr-Takt hat fremde Punkte unter dem Zeiger gesehen (BZDIRT, busy.inc):
;    eine Meldung von GS/OS lag auf dem Schirm - Bild neu aufbauen.
; ================================================================
dx_rpb: .word 1, $0001          ; OSShutdown, Bit 0 = Neustart
DXNORB: .word 0
dx_after:
        LDAL DXRUN
        beq @dirt
        lda #0
        STAL DXRUN
        LDAL SKM
        cmp #2
        bne @dirt
        LDAL DFMOV
        beq @dirt
        LDAL DXNORB             ; (nur die Pruefprogramme setzen das: sie arbeiten danach weiter)
        bne @dirt
        jmp dx_reboot
@dirt:  LDAL BZDIRT
        beq @r
        lda VTON
        ora SHUT
        ora MENU
        bne @r
        lda #0
        STAL BZDIRT
        CALL redraw_all
@r:     rts
dx_reboot:
        CALL cur_hide
        CALL org0
        lda #40
        sta RX
        lda #70
        sta RY
        lda #240
        sta RW
        lda #44
        sta RH
        lda #GRAY
        jsr yC_fill
        lda #0
        jsr yC_bev
        lda #48
        sta SX
        lda #78
        sta SY
        lda #dx_rb1
        ldx #dx_rb1_en
        jsr uC_at
        lda #48
        sta SX
        lda #90
        sta SY
        lda #dx_rb2
        ldx #dx_rb2_en
        jsr uC_at
        lda #48
        sta SX
        lda #102
        sta SY
        lda #dx_rb3
        ldx #dx_rb3_en
        jsr uC_at
        CALL orgr
@w:     CALL dg_event
        beq @w
        lda EVREC
        cmp #1
        beq @go
        cmp #3
        bne @w
@go:    JSLF xf_bz_down         ; Takte abmelden, dann neu starten
        JSLF xf_mu_down
        JSLF xf_snd_down
        JSLF xf_acc_rest
        lda #$2003
        ldx #dx_rpb
        jsr yC_gsos
        rts

; ================================================================
; 2.4.10: Auslastung fuer den Task-Manager. Gezaehlt werden die Durchlaeufe der
; Hauptschleife je Sekunde; der hoechste je gesehene Wert gilt als "Leerlauf".
; Auslastung = 100 - Durchlaeufe * 100 / Leerlauf. Die letzten 44 Sekunden bleiben
; als Verlauf stehen. War die Hauptschleife laenger weg (Kopieren, Laden), zaehlen
; die fehlenden Sekunden als 100 %.
; ================================================================
CP_N    = 44
CPLC:   .word 0                 ; Durchlaeufe in dieser Sekunde
CPT0:   .word 0                 ; Tick am Anfang der Sekunde
CPEL:   .word 0
CPMAX:  .word 0
CPNOW:  .word 0
CPH:    .res CP_N
cp_push:
        STAL CPNOW
        ldx #0
        sep #$20
@l:     LDALX CPH+1
        STALX CPH
        inx
        cpx #CP_N-1
        bcc @l
        LDAL CPNOW
        STALX CPH
        rep #$20
        rts
cp_tick:
        LDAL CPLC
        inc a
        beq *+6
        STAL CPLC
        jsr dx_tick
        pha
        sec
        SBCL CPT0
        tax
        pla
        cpx #60
        bcs @s
        rts
@s:     STAL CPT0
        txa
        cmp #60*CP_N
        bcc *+5
        lda #60*CP_N
        STAL CPEL
@m:     LDAL CPEL
        cmp #120
        bcc @last
        sec
        sbc #60
        STAL CPEL
        lda #100
        jsr cp_push
        bra @m
@last:  LDAL CPLC
        CMPL CPMAX
        bcc @nm
        STAL CPMAX
@nm:    STAL DXZA
        lda #100
        STAL DXZB
        jsr dx_mul
        LDAL CPMAX
        STAL DXZD
        jsr dx_div
        cmp #101
        bcc *+5
        lda #100
        STAL CPNOW
        lda #100
        sec
        SBCL CPNOW
        jsr cp_push
        lda #0
        STAL CPLC
        lda WIN                 ; Task-Manager vorn: mitlaufen lassen
        cmp #54
        bne @r
        lda VTON
        ora SHUT
        ora MENU
        bne @r
        CALL redraw_win
@r:     rts
; Verlauf zeichnen (aus qm_draw, qm.inc)
xf_ui_cpug:
        lda #WX+166
        sta RX
        lda #WY+121
        sta RY
        lda #90
        sta RW
        lda #27
        sta RH
        lda #BLACK
        jsr yC_fill
        lda #0
        STAL CPEL
@l:     LDAL CPEL
        tax
        LDALX CPH
        and #$00FF
        lsr
        lsr
        beq @n
        cmp #25
        bcc *+5
        lda #24
        sta RH
        lda #WY+147
        sec
        sbc RH
        sta RY
        LDAL CPEL
        asl
        clc
        adc #WX+167
        sta RX
        lda #2
        sta RW
        lda #10                 ; gruen
        jsr yC_fill
@n:     LDAL CPEL
        inc a
        STAL CPEL
        cmp #CP_N
        bcc @l
        jsr uC_clr
        lda #cp_t
        jsr uC_s
        LDAL CPNOW
        and #$00FF
        ldx #1
        jsr uC_num
        lda #cp_p
        jsr uC_s
        lda #WX+169
        sta SX
        lda #WY+122
        sta SY
        lda #WHITE
        CALL setcolor
        jsr uC_draw
        rtl

; ================================================================
; 2.4.10: zwei Datentraeger mit demselben Namen (zwei Abbilder derselben Platte,
; oder dieselbe Platte ueber zwei Treiber). GS/OS spricht Datentraeger ueber den
; Namen an und findet immer nur den ersten: der zweite zeigte im Explorer den
; Inhalt des ersten oder gar nichts. Er wird darum nicht aufgelistet, und einmal
; je Sitzung erscheint ein Hinweis.
; aus scan_volumes (app.s): volname_buf = neuer Name, COUNT Eintraege in volcache.
; C=1: Name schon vorhanden.
; ================================================================
VDN:    .word 0
VDO:    .word 0
VDI:    .word 0
VDE:    .word 0
VDK:    .word 0
VDT:    .word 0
VDF:    .word 0                 ; 1 = Hinweis faellig, 2 = gezeigt
xf_ui_vdup:
        lda volname_buf+2
        STAL VDN
        lda #volname_buf+4
        STAL VDO
        lda volname_buf+4
        and #$00FF
        cmp #':'
        bne @g
        LDAL VDO
        inc a
        STAL VDO
        LDAL VDN
        dec a
        STAL VDN
@g:     lda #0
        STAL VDI
@l:     LDAL VDI
        cmp COUNT
        bcc *+5
        jmp @no
        CALL entep              ; EP -> Eintrag (die Liste entsteht gerade im Eintragsspeicher)
        lda [EP]
        cmp #$0100
        bne @n
        ldy #2
        lda [EP],y
        and #$00FF
        CMPL VDN
        bne @n
        LDAL VDO
        tax
        ldy #3
        LDAL VDN
        STAL VDK
@c:     LDAL VDK
        beq @dup
        lda [EP],y
        jsr vd_up
        STAL VDT
        lda a:0,x
        jsr vd_up
        CMPL VDT
        bne @n
        inx
        iny
        LDAL VDK
        dec a
        STAL VDK
        bra @c
@n:     LDAL VDI
        inc a
        STAL VDI
        bra @l
@dup:   LDAL VDF
        bne @d9
        lda #1
        STAL VDF
        lda TCNT                ; 2.4.12: Geraet und Name merken (Angebot: umbenennen)
        STAL VDDEV
        LDAL VDN
        cmp #16
        bcc *+5
        lda #15
        STAL VDNM
        STAL VDK
        LDAL VDO
        tax
        ldy #0
@cn:    tya
        CMPL VDK
        bcs @d9
        lda a:0,x
        jsr vd_up
        phx
        tyx
        sep #$20
        STALX VDNM+1
        rep #$20
        plx
        inx
        iny
        bra @cn
@d9:    sec
        rtl
@no:    clc
        rtl
vd_up:  and #$00FF
        cmp #'a'
        bcc @r
        cmp #'z'+1
        bcs @r
        and #$00DF
@r:     rts
vd_tick:
        LDAL VDF
        cmp #1
        bne @r
        lda VTON
        ora SHUT
        ora MENU
        bne @r
        lda #2
        STAL VDF
        jsr vd_rd               ; 2.4.12: ProDOS-Datentraeger? Dann umbenennen anbieten
        bcs @bl
        jmp vd_ask
@bl:    jsr uC_clr
        lda #vd_msg
        ldx #vd_msg_en
        jsr uC_sl
        jsr bl_show
@r:     rts

; ---------- 2.4.12: gleichnamigen Datentraeger umbenennen ----------
; GS/OS findet ueber den Namen nur den ersten. Der zweite bekommt deshalb seinen neuen
; Namen direkt im Kopf des Inhaltsverzeichnisses (Block 2, ProDOS), danach Neustart -
; GS/OS hat den alten Namen im Speicher. Nur wenn Block 2 sicher ein ProDOS-Kopf mit
; genau diesem Namen ist; alles andere bleibt beim Hinweis.
VDDEV:  .word 0
VDNM:   .res 18                 ; Laenge, Name (gross)
VDNN:   .res 18                 ; neuer Name
VDPB:   .word 6, 0
        .addr VDBUF
        .word 0
        .word 512, 0, 2, 0, 512, 0, 0
VDBUF:  .res 512
; Block 2 lesen und pruefen. C=0: ProDOS-Kopf mit dem Namen VDNM
vd_rd:  LDAL VDDEV
        bne *+4
        sec
        rts
        STAL VDPB+2
        phk
        phk
        pla
        and #$00FF
        STAL VDPB+6
        lda #$202F
        ldx #VDPB
        jsr yC_gsos
        bcs @no
        LDAL VDBUF+4            ; Art $F, Laenge wie der Name
        and #$00FF
        STAL VDT
        and #$00F0
        cmp #$00F0
        bne @no
        LDAL VDT
        and #$000F
        STAL VDT
        LDAL VDNM
        and #$00FF
        CMPL VDT
        bne @no
        LDAL VDBUF+$23          ; Eintragslaenge $27, 13 je Block
        cmp #$0D27
        bne @no
        ldx #0
@c:     txa
        CMPL VDT
        bcs @ok
        LDALX VDBUF+5
        jsr vd_up
        STAL VDK
        LDALX VDNM+1
        and #$00FF
        CMPL VDK
        bne @no
        inx
        bra @c
@ok:    clc
        rts
@no:    sec
        rts
; neuer Name: alter (hoechstens 13 Zeichen) + ".2"
vd_new: LDAL VDNM
        and #$00FF
        cmp #14
        bcc *+5
        lda #13
        STAL VDT
        ldx #0
@c:     txa
        CMPL VDT
        bcs @e
        LDALX VDNM+1
        sep #$20
        STALX VDNN+1
        rep #$20
        inx
        bra @c
@e:     lda #$322E              ; ".2"
        STALX VDNN+1
        txa
        inc a
        inc a
        sep #$20
        STAL VDNN
        rep #$20
        rts
; Name (X = VDNM oder VDNN - 0/18) an den Text
vd_app: LDALX VDNM
        and #$00FF
        STAL VDK
@l:     LDAL VDK
        beq @r
        inx
        phx
        LDALX VDNM
        jsr uC_ch
        plx
        LDAL VDK
        dec a
        STAL VDK
        bra @l
@r:     rts
vd_ask: jsr vd_new
        CALL cur_hide
        CALL org0
        lda #30
        sta RX
        lda #62
        sta RY
        lda #260
        sta RW
        lda #62
        sta RH
        lda #GRAY
        jsr yC_fill
        lda #0
        jsr yC_bev
        lda #38
        sta SX
        lda #70
        sta SY
        jsr uC_clr
        lda #vd_a1
        ldx #vd_a1_en
        jsr uC_sl
        ldx #0
        jsr vd_app
        lda #'.'
        jsr uC_ch
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        lda #38
        sta SX
        lda #82
        sta SY
        jsr uC_clr
        lda #vd_a2
        ldx #vd_a2_en
        jsr uC_sl
        ldx #18
        jsr vd_app
        lda #'?'
        jsr uC_ch
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        lda #38
        sta SX
        lda #94
        sta SY
        lda #vd_a3
        ldx #vd_a3_en
        jsr uC_at
        jsr vd_b0
        jsr uC_clr
        lda #vd_by
        ldx #vd_by_en
        jsr uC_sl
        jsr yC_btn
        jsr vd_b1
        jsr uC_clr
        lda #vd_bn
        ldx #vd_bn_en
        jsr uC_sl
        jsr yC_btn
        CALL cur_show
@w:     CALL dg_event
        beq @w
        lda EVREC
        cmp #3
        bne @m
        lda EVREC+2
        and #$00FF
        cmp #13
        beq @yes
        cmp #27
        beq @no
        bra @w
@m:     cmp #1
        bne @w
        lda EVREC+12
        sta MX
        lda EVREC+10
        sta MY
        jsr vd_b0
        CALL inrect
        bcs @yes
        jsr vd_b1
        CALL inrect
        bcc @w
@no:    CALL orgr
        CALL redraw_all
        rts
@yes:   CALL orgr
        jsr vd_rd               ; noch einmal lesen und pruefen, dann erst schreiben
        bcs @no2
        LDAL VDNN
        and #$000F
        ora #$00F0
        sep #$20
        STAL VDBUF+4
        rep #$20
        ldx #0
@cp:    cpx #15
        bcs @wr
        LDAL VDNN
        and #$00FF
        STAL VDT
        txa
        CMPL VDT
        lda #0
        bcs @z
        LDALX VDNN+1
@z:     sep #$20
        STALX VDBUF+5
        rep #$20
        inx
        bra @cp
@wr:    lda #$2030
        ldx #VDPB
        jsr yC_gsos
        bcs @no2
        JSLF xf_bz_down         ; Takte abmelden, dann neu starten
        JSLF xf_mu_down
        JSLF xf_snd_down
        JSLF xf_acc_rest
        lda #$2003
        ldx #dx_rpb
        jsr yC_gsos
        rts
@no2:   CALL redraw_all
        jsr uC_clr
        lda #vd_msg
        ldx #vd_msg_en
        jsr uC_sl
        jmp bl_show
vd_b0:  lda #60
        bra vd_bb
vd_b1:  lda #170
vd_bb:  sta RX
        lda #106
        sta RY
        lda #90
        sta RW
        lda #14
        sta RH
        rts

; ================================================================
; 2.4.11: Klaenge in den Spielen. Statt in jedes Spiel einzugreifen, beobachtet
; gs_run deren Zustaende (Punkte, Zustand, Zugzahl) und spielt beim Wechsel den
; passenden Systemklang (snd7.inc): 1 Bumm, 3 Tada, 4 Auf, 5 Zu, 6 Meldung,
; 7 Tick (kurz, fuer Punkte und Zuege - hoechstens alle 10 Bildwechsel).
; Aufruf aus xf_ui_tick; Flipper und Abfahrt laufen in eigener Schleife und
; rufen xf_ui_gsnd je Bild. Beim ersten Durchlauf wird nur gemerkt.
; Ton aus (Einstellungen) gilt auch hier (xf_snd_fx).
;   Minen: Mine getroffen / geschafft     Solitaer, FreeCell, Spider: gewonnen
;   Schach: Zug, Schach, matt             Snake: Futter, aus     Tetris: Reihe, aus
;   Flipper: Punkte, Kugel verloren, aus  Abfahrt: Sturz, Yeti
;   2.4.12: Solitaer: Punkte (Karte abgelegt)   Hearts: Karte gespielt, Runde, Spielende
; ================================================================
GS_N    = 36
GSL:    .res GS_N*2
GSI:    .word 0                 ; 0 = noch nichts gemerkt
GSV:    .word 0
GSW:    .word $FFFF             ; gewuenschter Klang
GSTT:   .word 0                 ; Tick des letzten "Tick"
xf_ui_gsnd:
        jsr gs_run
        rtl
gs_run: lda #$FFFF
        STAL GSW
        LDAL SSC
        ldx #34
        jsr gs_cmp
        beq @n17
        lda #7
        STAL GSW
@n17:
        LDAL ZHTURN
        ldx #36
        jsr gs_cmp
        beq @n18
        lda #7
        STAL GSW
@n18:
        LDAL ZHST
        ldx #38
        jsr gs_cmp
        beq @n19
        LDAL GSV
        cmp #2
        bne @n19
        lda #0
        STAL GSW
@n19:
        LDAL ZHST
        ldx #40
        jsr gs_cmp
        beq @n20
        LDAL GSV
        cmp #3
        bne @n20
        lda #3
        STAL GSW
@n20:
        lda MST
        ldx #0
        jsr gs_cmp
        beq @n0
        LDAL GSV
        cmp #2
        bne @n0
        lda #1
        STAL GSW
@n0:
        lda MST
        ldx #2
        jsr gs_cmp
        beq @n1
        LDAL GSV
        cmp #3
        bne @n1
        lda #3
        STAL GSW
@n1:
        LDAL SWON
        ldx #4
        jsr gs_cmp
        bcc @n2
        beq @n2
        lda #3
        STAL GSW
@n2:
        LDAL FCWON
        ldx #6
        jsr gs_cmp
        beq @n3
        LDAL GSV
        cmp #1
        bne @n3
        lda #3
        STAL GSW
@n3:
        LDAL ZPWON
        ldx #8
        jsr gs_cmp
        beq @n4
        LDAL GSV
        cmp #1
        bne @n4
        lda #3
        STAL GSW
@n4:
        LDAL SCMN
        ldx #10
        jsr gs_cmp
        beq @n5
        lda #7
        STAL GSW
@n5:
        LDAL SCST
        ldx #12
        jsr gs_cmp
        beq @n6
        LDAL GSV
        cmp #2
        bne @n6
        lda #6
        STAL GSW
@n6:
        LDAL SCST
        ldx #14
        jsr gs_cmp
        beq @n7
        LDAL GSV
        cmp #3
        bne @n7
        lda #3
        STAL GSW
@n7:
        LDAL CSNP
        ldx #16
        jsr gs_cmp
        bcc @n8
        beq @n8
        lda #7
        STAL GSW
@n8:
        LDAL CSNS
        ldx #18
        jsr gs_cmp
        beq @n9
        LDAL GSV
        cmp #3
        bne @n9
        lda #1
        STAL GSW
@n9:
        LDAL CTTL
        ldx #20
        jsr gs_cmp
        bcc @n10
        beq @n10
        lda #4
        STAL GSW
@n10:
        LDAL CTTS
        ldx #22
        jsr gs_cmp
        beq @n11
        LDAL GSV
        cmp #3
        bne @n11
        lda #1
        STAL GSW
@n11:
        LDAL PBSC
        ldx #24
        jsr gs_cmp
        bcc @n12
        beq @n12
        lda #7
        STAL GSW
@n12:
        LDAL PBBALL
        ldx #26
        jsr gs_cmp
        bcs @n13
        lda #5
        STAL GSW
@n13:
        LDAL PBST
        ldx #28
        jsr gs_cmp
        beq @n14
        LDAL GSV
        cmp #3
        bne @n14
        lda #1
        STAL GSW
@n14:
        LDAL ZFCR
        ldx #30
        jsr gs_cmp
        bcc @n15
        beq @n15
        lda #1
        STAL GSW
@n15:
        LDAL ZFST
        ldx #32
        jsr gs_cmp
        beq @n16
        LDAL GSV
        cmp #3
        bne @n16
        lda #6
        STAL GSW
@n16:
        LDAL CBGM
        ldx #42
        jsr gs_cmp
        bcc @n21
        beq @n21
        lda #7
        STAL GSW
@n21:
        LDAL CBGS
        ldx #44
        jsr gs_cmp
        beq @n22
        LDAL GSV
        cmp #2
        bne @n22
        lda #3
        STAL GSW
@n22:
        LDAL CBGS
        ldx #46
        jsr gs_cmp
        beq @n23
        LDAL GSV
        cmp #3
        bne @n23
        lda #1
        STAL GSW
@n23:
        LDAL CBGS
        ldx #48
        jsr gs_cmp
        beq @n24
        LDAL GSV
        cmp #4
        bne @n24
        lda #6
        STAL GSW
@n24:
        LDAL C2M
        ldx #50
        jsr gs_cmp
        bcc @n25
        beq @n25
        lda #7
        STAL GSW
@n25:
        LDAL QCMM
        ldx #52
        jsr gs_cmp
        bcc @n26
        beq @n26
        lda #7
        STAL GSW
@n26:
        LDAL QCMPF
        ldx #54
        jsr gs_cmp
        bcc @n27
        beq @n27
        lda #0
        STAL GSW
@n27:
        LDAL C2S
        ldx #56
        jsr gs_cmp
        beq @n28
        LDAL GSV
        cmp #3
        bne @n28
        lda #1
        STAL GSW
@n28:
        LDAL C2W
        ldx #58
        jsr gs_cmp
        beq @n29
        LDAL GSV
        cmp #1
        bne @n29
        lda #3
        STAL GSW
@n29:
        LDAL QCMS
        ldx #60
        jsr gs_cmp
        beq @n30
        LDAL GSV
        cmp #2
        bne @n30
        lda #3
        STAL GSW
@n30:
        LDAL YSUM
        ldx #62
        jsr gs_cmp
        bcc @n31
        beq @n31
        lda #7
        STAL GSW
@n31:
        LDAL BOSC
        ldx #64
        jsr gs_cmp
        bcc @n32
        beq @n32
        lda #7
        STAL GSW
@n32:
        LDAL BOL
        ldx #66
        jsr gs_cmp
        bcs @n33
        lda #5
        STAL GSW
@n33:
        LDAL YSUD
        ldx #68
        jsr gs_cmp
        beq @n34
        LDAL GSV
        cmp #2
        bne @n34
        lda #3
        STAL GSW
@n34:
        LDAL BOST
        ldx #70
        jsr gs_cmp
        beq @n35
        LDAL GSV
        cmp #3
        bne @n35
        lda #1
        STAL GSW
@n35:
        LDAL GSI
        bne @go
        lda #1
        STAL GSI
        rts
@go:    LDAL GSW
        bpl *+3
        rts
        cmp #7
        bne @pl
        jsr dx_tick             ; Tick: nicht zu dicht
        pha
        sec
        SBCL GSTT
        tax
        pla
        cpx #10
        bcs *+3
        rts
        STAL GSTT
        lda #7
@pl:    JSLF xf_snd_fx
        rts
; A = neuer Wert, X = Platz * 2: mit dem gemerkten vergleichen und merken.
; Z=1 gleich; C=1 groesser/gleich, C=0 kleiner (wie cmp neu, alt). GSV = neuer Wert
gs_cmp: STAL GSV
        LDALX GSL
        pha
        LDAL GSV
        STALX GSL
        pla
        STAL GSTMP
        LDAL GSV
        CMPL GSTMP
        rts
GSTMP:  .word 0

; ================================================================
; 2.4.12: MOD-Player - Streamen schalten (T) und Auskunft (I).
; Die Einstellung steht mit Schatten/Zeiger/Minis in *:System:GSOS95.UI2 und
; gilt ab dem naechsten geladenen Stueck. Auskunft als Blase:
;   "Passt ganz ins Klang-RAM" / "5 verkleinert, 3 gestreamt, 2 geteilt"
; mu_auto zeigt sie einmal, wenn ein Stueck startet, das verkleinert werden
; musste, und der MOD-Player vorn liegt (sonst stoert sie in der Jukebox).
; ================================================================
MUAL:   .word 0                 ; MUON beim letzten Durchlauf
MUAV:   .word 0
MUAQ:   .word 0
MUAP:   .word 0
; ---------- 2.4.12: Kaestchen "Streamen" im MOD-Player (rechts neben - und +) ----------
SB_X = WX+243
SB_Y = WY+168-20+3
sb_rect:
        lda #SB_X
        sta RX
        lda #SB_Y
        sta RY
        lda #9
        sta RW
        sta RH
        rts
xf_ui_stbox:
        jsr sb_rect
        lda #WHITE
        jsr yC_fill
        lda #DKGRAY
        sta C1
        lda #WHITE
        sta C2
        CALL bevel
        LDAL MUSTOFF
        bne @t
        lda #BLACK
        CALL setcolor
        lda #SB_X+2             ; Haken aus kurzen Strichen
        sta RX
        lda #SB_Y+4
        sta RY
        lda #2
        sta RW
        sta RH
        CALL fillrect
        inc RX
        inc RX
        inc RY
        CALL fillrect
        inc RX
        inc RX
        dec RY
        dec RY
        CALL fillrect
        inc RX
        dec RY
        CALL fillrect
@t:     lda #SB_X+12
        sta SX
        lda #SB_Y+1
        sta SY
        jsr uC_clr
        lda #mu_stbt
        ldx #mu_stbt_en
        jsr uC_sl
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        rtl
xf_ui_stclk:
        jsr sb_rect
        lda #52
        sta RW
        CALL inrect
        bcs mu_tgl
        rtl
mu_tgl: jsr u2_load
        LDAL CSTO
        eor #1
        STAL CSTO
        STAL MUSTOFF
        jsr u2_save
        jsr uC_clr
        LDAL CSTO
        bne @off
        lda #mu_son
        ldx #mu_son_en
        bra @s
@off:   lda #mu_soff
        ldx #mu_soff_en
@s:     jsr uC_sl
        jsr bl_show
        CALL redraw_win
        sec
        rtl
mu_info:
        JSLF xf_mu_ison
        bne @on
        rts
@on:    JSLF xf_mu_cnt
        STAL MUAV
        txa
        STAL MUAQ
        tya
        STAL MUAP
        jsr uC_clr
        LDAL MUAV
        ORAL MUAQ
        ORAL MUAP
        bne @some
        lda #mu_ifit
        ldx #mu_ifit_en
        jsr uC_sl
        jmp bl_show
@some:  LDAL MUAV
        beq @s
        ldx #1
        jsr uC_num
        lda #mu_iv
        ldx #mu_iv_en
        jsr uC_sl
@s:     LDAL MUAQ
        beq @p
        ldx #1
        jsr uC_num
        lda #mu_is
        ldx #mu_is_en
        jsr uC_sl
@p:     LDAL MUAP
        beq @e
        ldx #1
        jsr uC_num
        lda #mu_ip
        ldx #mu_ip_en
        jsr uC_sl
@e:     LDAL MUAV               ; 2.4.12: verkleinert - warum wurde nicht gestreamt?
        beq @sh
        LDAL MUSTOFF
        beq @e2
        lda #mu_ix1
        ldx #mu_ix1_en
        jsr uC_sl
        bra @sh
@e2:    LDAL MUDTOK
        bne @sh
        lda #mu_ix2
        ldx #mu_ix2_en
        jsr uC_sl
@sh:    jmp bl_show
mu_auto:
        JSLF xf_mu_ison
        pha
        CMPL MUAL
        beq @same
        pla
        STAL MUAL
        beq @r
        lda WIN
        cmp #57
        bne @r
        lda VTON
        ora SHUT
        ora MENU
        bne @r
        JSLF xf_mu_cnt
        cmp #0
        beq @r
        jmp mu_info
@same:  pla
@r:     rts

; ================================================================
; 2.4.12: Reversi und Vier gewinnt gegen den Computer (Fensterart 71, CBG 0/1).
; Mensch = 1 (schwarz / rot), Computer = 2 (weiss / gelb). Der Mensch beginnt.
; Reversi: Klick auf ein Feld; der Computer nimmt den Zug mit den meisten
;   umgedrehten Steinen plus Lagewert (Ecken gut, Felder neben den Ecken schlecht).
;   Wer nicht ziehen kann, setzt aus; kann keiner, wird gezaehlt.
; Vier gewinnt: Klick in eine Spalte; der Computer gewinnt, wenn er kann, sperrt
;   eine Viererreihe des Menschen, meidet Zuege, die dem Menschen darueber den
;   Sieg schenken, und nimmt sonst die Mitte.
; Tasten: N neues Spiel, Esc schliesst. CBGS: 0 laeuft, 2 gewonnen, 3 verloren,
; 4 unentschieden. CBGM zaehlt die Zuege (Klang).
; ================================================================
BGKIND = 71
BG_W   = 176
BG_H   = 178
BG_BX  = WX+32                  ; Brett: 112 x 112 (Reversi 8 x 14), Vier gewinnt 7 x 16 = 112 x 96
BG_BY  = WY+18
CBG:    .word 0
CBGS:   .word 0
CBGM:   .word 0
CBGA:   .word 0
CBGB:   .word 0
CBGL:   .word $FFFF             ; letzter Zug des Computers
CBG2:   .word 0                 ; 1 = zwei Spieler am selben Rechner (Taste 2)
CBGT:   .word 1                 ; wer ist am Zug
CBGWN:  .word 0                 ; Sieger zu zweit
CBB:    .res 128
BGP:    .word 0
BGPL:   .word 0
BGOP:   .word 0
BGDO:   .word 0
BGT:    .word 0
BGD:    .word 0
BGN:    .word 0
BGCX:   .word 0
BGCY:   .word 0
BGI:    .word 0
BGBV:   .word 0
BGBP:   .word 0
BGK:    .word 0
BGQ:    .word 0
BGR:    .word 0
bg_dx:  .word $FFFF, 0, 1, $FFFF, 1, $FFFF, 0, 1
bg_dy:  .word $FFFF, $FFFF, $FFFF, 0, 0, 1, 1, 1
rv_wt:  .byte 30,0,8,6,6,8,0,30, 0,0,3,3,3,3,0,0, 8,3,5,5,5,5,3,8, 6,3,5,5,5,5,3,6
        .byte 6,3,5,5,5,5,3,6, 8,3,5,5,5,5,3,8, 0,0,3,3,3,3,0,0, 30,0,8,6,6,8,0,30
c4_pref: .word 3, 2, 4, 1, 5, 0, 6
bg_open:
        STAL CBG
        jsr bg_new
        lda #BGKIND
        ldx #BG_W
        ldy #BG_H
        jmp yC_open
bg_new: ldx #126
        lda #0
@z:     STALX CBB
        dex
        dex
        bpl @z
        STAL CBGS
        STAL CBGM
        STAL CBGWN
        lda #1
        STAL CBGT
        lda #$FFFF
        STAL CBGL
        LDAL CBG
        bne @r
        lda #2                  ; Reversi: Anfangsstellung
        ldx #27*2
        STALX CBB
        ldx #36*2
        STALX CBB
        lda #1
        ldx #28*2
        STALX CBB
        ldx #35*2
        STALX CBB
@r:     jmp rv_count
; Breite des Bretts in A (8 oder 7), Hoehe in X (8 oder 6)
bg_dim: LDAL CBG
        bne @c
        lda #8
        ldx #8
        rts
@c:     lda #7
        ldx #6
        rts
; Feld (BGCX, BGCY) -> X = Index * 2, A = Inhalt
bg_at:  LDAL BGCY
        asl
        asl
        asl
        pha
        LDAL CBG
        beq @r
        pla
        sec
        SBCL BGCY
        pha
@r:     pla
        clc
        ADCL BGCX
        asl
        tax
        LDALX CBB
        rts
; einen Schritt in Richtung BGD. C=1: aus dem Brett
bg_step:
        LDAL BGD
        asl
        tax
        LDALX bg_dx
        clc
        ADCL BGCX
        STAL BGCX
        LDALX bg_dy
        clc
        ADCL BGCY
        STAL BGCY
        jsr bg_dim
        CMPL BGCX
        bcc @o
        beq @o
        txa
        CMPL BGCY
        bcc @o
        beq @o
        clc
        rts
@o:     sec
        rts
bg_back:
        LDAL BGD
        asl
        tax
        LDALX bg_dx
        eor #$FFFF
        sec
        ADCL BGCX
        STAL BGCX
        LDALX bg_dy
        eor #$FFFF
        sec
        ADCL BGCY
        STAL BGCY
        rts
; ---------- Reversi ----------
; BGP = Feld, BGPL = Spieler, BGDO = 1 umdrehen -> A = umgedrehte Steine (0 = kein Zug)
rv_try: lda #0
        STAL BGT
        LDAL BGP
        asl
        tax
        LDALX CBB
        beq @e
        lda #0
        rts
@e:     lda #3
        sec
        SBCL BGPL
        STAL BGOP
        lda #0
        STAL BGD
@d:     LDAL BGP
        and #7
        STAL BGCX
        LDAL BGP
        lsr
        lsr
        lsr
        STAL BGCY
        lda #0
        STAL BGN
@s:     jsr bg_step
        bcs @nd
        jsr bg_at
        CMPL BGOP
        bne @end
        LDAL BGN
        inc a
        STAL BGN
        bra @s
@end:   CMPL BGPL
        bne @nd
        LDAL BGN
        beq @nd
        clc
        ADCL BGT
        STAL BGT
        LDAL BGDO
        beq @nd
@f:     jsr bg_back
        jsr bg_at
        LDAL BGPL
        STALX CBB
        LDAL BGN
        dec a
        STAL BGN
        bne @f
@nd:    LDAL BGD
        inc a
        STAL BGD
        cmp #8
        bcs *+5
        jmp @d
        LDAL BGDO
        beq @r
        LDAL BGT
        beq @r
        LDAL BGP
        asl
        tax
        LDAL BGPL
        STALX CBB
@r:     LDAL BGT
        rts
; Steine zaehlen -> CBGA (Mensch), CBGB (Computer)
rv_count:
        lda #0
        STAL CBGA
        STAL CBGB
        ldx #126
@l:     LDALX CBB
        cmp #1
        bne @n1
        LDAL CBGA
        inc a
        STAL CBGA
        bra @n
@n1:    cmp #2
        bne @n
        LDAL CBGB
        inc a
        STAL CBGB
@n:     dex
        dex
        bpl @l
        rts
; kann Spieler A ziehen? C=1 ja
rv_any: STAL BGPL
        lda #0
        STAL BGDO
        STAL BGI
@l:     LDAL BGI
        STAL BGP
        jsr rv_try
        cmp #0
        bne @y
        LDAL BGI
        inc a
        STAL BGI
        cmp #64
        bcc @l
        clc
        rts
@y:     sec
        rts
; der Computer zieht (C=0: kein Zug)
rv_ai:  lda #2
        STAL BGPL
        lda #0
        STAL BGDO
        STAL BGI
        STAL BGBV
        lda #$FFFF
        STAL BGBP
@l:     LDAL BGI
        STAL BGP
        jsr rv_try
        cmp #0
        beq @n
        STAL BGK
        LDAL BGI
        tax
        LDALX rv_wt
        and #$00FF
        clc
        ADCL BGK
        inc a
        CMPL BGBV
        bcc @n
        beq @n
        STAL BGBV
        LDAL BGI
        STAL BGBP
@n:     LDAL BGI
        inc a
        STAL BGI
        cmp #64
        bcc @l
        LDAL BGBP
        bpl @go
        clc
        rts
@go:    STAL BGP
        STAL CBGL
        lda #1
        STAL BGDO
        jsr rv_try
        LDAL CBGM
        inc a
        STAL CBGM
        sec
        rts
; Mensch setzt auf Feld A
rv_play:
        STAL BGP
        LDAL CBG2
        beq @one
        LDAL CBGT               ; zu zweit
        STAL BGPL
        lda #1
        STAL BGDO
        jsr rv_try
        cmp #0
        bne *+3
        rts
        LDAL CBGM
        inc a
        STAL CBGM
        lda #3
        sec
        SBCL CBGT
        pha
        jsr rv_any
        pla
        bcc @stay
        STAL CBGT
        jmp rv_count
@stay:  LDAL CBGT
        jsr rv_any
        bcc *+5
        jmp rv_count
        jsr rv_count
        LDAL CBGA
        CMPL CBGB
        beq @dr2
        bcs @w1
        lda #2
        bra @w
@w1:    lda #1
@w:     STAL CBGWN
        lda #2
        STAL CBGS
        rts
@dr2:   lda #4
        STAL CBGS
        rts
@one:   lda #1
        STAL BGPL
        STAL BGDO
        jsr rv_try
        cmp #0
        bne @ok
        rts
@ok:    LDAL CBGM
        inc a
        STAL CBGM
@c:     jsr rv_ai
        bcc @nc
        lda #1                  ; Computer hat gezogen: kann der Mensch?
        jsr rv_any
        bcs @x
        lda #2
        jsr rv_any
        bcs @c                  ; Mensch setzt aus
        bra @over
@nc:    lda #1                  ; Computer setzt aus
        jsr rv_any
        bcs @x
@over:  jsr rv_count
        LDAL CBGA
        CMPL CBGB
        beq @dr
        bcs @win
        lda #3
        bra @st
@win:   lda #2
        bra @st
@dr:    lda #4
@st:    STAL CBGS
        rts
@x:     jmp rv_count
; ---------- Vier gewinnt ----------
; Stein von Spieler BGPL in Spalte A -> C=1 gesetzt (BGP = Feld), C=0 voll
c4_drop:
        STAL BGCX
        lda #5
        STAL BGCY
@l:     jsr bg_at
        beq @f
        LDAL BGCY
        dec a
        STAL BGCY
        bpl @l
        clc
        rts
@f:     LDAL BGPL
        STALX CBB
        txa
        lsr
        STAL BGP
        sec
        rts
c4_undo:
        LDAL BGP
        asl
        tax
        lda #0
        STALX CBB
        rts
; hat Spieler A vier in einer Reihe? C=1 ja
c4_win: STAL BGOP
        lda #0
        STAL BGQ
@l:     LDAL BGQ
        asl
        tax
        LDALX CBB
        CMPL BGOP
        bne @n
        lda #4
        STAL BGD
@d:     LDAL BGQ                ; Spalte = Feld mod 7, Zeile = Feld / 7
        ldx #0
@m:     cmp #7
        bcc @m1
        sbc #7
        inx
        bra @m
@m1:    STAL BGCX
        txa
        STAL BGCY
        lda #3
        STAL BGN
@s:     jsr bg_step
        bcs @nd
        jsr bg_at
        CMPL BGOP
        bne @nd
        LDAL BGN
        dec a
        STAL BGN
        bne @s
        sec
        rts
@nd:    LDAL BGD
        inc a
        STAL BGD
        cmp #8
        bcc @d
@n:     LDAL BGQ
        inc a
        STAL BGQ
        cmp #42
        bcc @l
        clc
        rts
; Computer: Spalte waehlen und setzen
c4_ai:  lda #0                  ; 1. selbst gewinnen
        STAL BGI
@a:     lda #2
        STAL BGPL
        LDAL BGI
        jsr c4_drop
        bcc @a1
        lda #2
        jsr c4_win
        bcc @a0
        rts                     ; (Stein bleibt liegen)
@a0:    jsr c4_undo
@a1:    LDAL BGI
        inc a
        STAL BGI
        cmp #7
        bcc @a
        lda #0                  ; 2. den Menschen sperren
        STAL BGI
@b:     lda #1
        STAL BGPL
        LDAL BGI
        jsr c4_drop
        bcc @b1
        lda #1
        jsr c4_win
        php
        jsr c4_undo
        plp
        bcc @b1
        lda #2
        STAL BGPL
        LDAL BGI
        jmp c4_drop
@b1:    LDAL BGI
        inc a
        STAL BGI
        cmp #7
        bcc @b
        jmp c4_think            ; 3. zwei Zuege vorausdenken (2.4.12)
; hat der zuletzt gesetzte Stein (BGP) fuer Spieler A vier voll? C=1 ja
c4_w1:  STAL BGOP
        lda #4
        STAL BGD
@ax:    lda #1
        STAL BGN
        jsr c4_run
        lda #7
        sec
        SBCL BGD
        STAL BGD
        jsr c4_run
        lda #7
        sec
        SBCL BGD
        STAL BGD
        LDAL BGN
        cmp #4
        bcs @yes
        LDAL BGD
        inc a
        STAL BGD
        cmp #8
        bcc @ax
        clc
        rts
@yes:   sec
        rts
c4_run: LDAL BGP
        ldx #0
@m:     cmp #7
        bcc @m1
        sbc #7
        inx
        bra @m
@m1:    STAL BGCX
        txa
        STAL BGCY
@s:     jsr bg_step
        bcs @e
        jsr bg_at
        CMPL BGOP
        bne @e
        LDAL BGN
        inc a
        STAL BGN
        cmp #4
        bcc @s
@e:     rts
; Fuer jede eigene Spalte (Mitte zuerst): jede Antwort des Menschen durchspielen.
; Schlecht ist ein Zug, nach dem der Mensch sofort gewinnt oder zwei Drohungen
; zugleich bekommt, ohne dass der Computer vorher selbst gewinnt. Gewinnt der
; Computer nach jeder Antwort, wird der Zug sofort genommen.
C4K:    .word 0
C4C1:   .word 0
C4P1:   .word 0
C4H:    .word 0
C4PH:   .word 0
C4J:    .word 0
C4AR:   .word 0
C4LS:   .word 0
C4W:    .word 0
C4T:    .word 0
C4BEST: .word 0
C4BAD:  .word 0
C4TC:   .word 0
C4PB:   .word 0
c4_think:
        lda #$FFFF
        STAL C4BEST
        STAL C4BAD
        lda #0
        STAL C4K
@m:     LDAL C4K
        asl
        tax
        LDALX c4_pref
        STAL C4C1
        lda #2
        STAL BGPL
        LDAL C4C1
        jsr c4_drop
        bcs *+5
        jmp @nk
        LDAL BGP
        STAL C4P1
        LDAL C4BAD
        bpl @hb
        LDAL C4C1
        STAL C4BAD
@hb:    lda #1
        STAL C4AR
        lda #0
        STAL C4LS
        STAL C4H
@h:     lda #1
        STAL BGPL
        LDAL C4H
        jsr c4_drop
        bcs *+5
        jmp @nh
        LDAL BGP
        STAL C4PH
        lda #1
        jsr c4_w1
        bcc @h1
        lda #1
        STAL C4LS
        jmp @uh
@h1:    lda #0                  ; kann der Computer jetzt gewinnen?
        STAL C4W
        STAL C4J
@a:     lda #2
        STAL BGPL
        LDAL C4J
        jsr c4_drop
        bcc @na
        lda #2
        jsr c4_w1
        php
        jsr c4_undo
        plp
        bcc @na
        lda #1
        STAL C4W
        bra @ae
@na:    LDAL C4J
        inc a
        STAL C4J
        cmp #7
        bcc @a
@ae:    LDAL C4W
        beq *+5
        jmp @uh
        STAL C4AR               ; (0)
        STAL C4T                ; wie viele Gewinnspalten hat der Mensch danach?
        STAL C4J
@t:     lda #1
        STAL BGPL
        LDAL C4J
        jsr c4_drop
        bcc @nt
        lda #1
        jsr c4_w1
        php
        jsr c4_undo
        plp
        bcc @nt
        LDAL C4T
        inc a
        STAL C4T
        LDAL C4J
        STAL C4TC
@nt:    LDAL C4J
        inc a
        STAL C4J
        cmp #7
        bcc @t
        LDAL C4T
        beq @uh
        cmp #2
        bcs @ls
        lda #2                  ; eine Drohung: sperren - gewinnt der Mensch dann darueber?
        STAL BGPL
        LDAL C4TC
        jsr c4_drop
        bcc @uh
        LDAL BGP
        STAL C4PB
        lda #1
        STAL BGPL
        LDAL C4TC
        jsr c4_drop
        bcc @u2
        lda #1
        jsr c4_w1
        php
        jsr c4_undo
        plp
        bcc @u2
        lda #1
        STAL C4LS
@u2:    LDAL C4PB
        STAL BGP
        jsr c4_undo
        bra @uh
@ls:    lda #1
        STAL C4LS
@uh:    LDAL C4PH
        STAL BGP
        jsr c4_undo
        LDAL C4LS
        bne @he
@nh:    LDAL C4H
        inc a
        STAL C4H
        cmp #7
        bcs *+5
        jmp @h
@he:    LDAL C4P1
        STAL BGP
        jsr c4_undo
        LDAL C4LS
        bne @nk
        LDAL C4AR
        beq @sf
        LDAL C4C1               ; gewinnt in jedem Fall
        bra @go
@sf:    LDAL C4BEST
        bpl @nk
        LDAL C4C1
        STAL C4BEST
@nk:    LDAL C4K
        inc a
        STAL C4K
        cmp #7
        bcs *+5
        jmp @m
        LDAL C4BEST
        bpl @go
        LDAL C4BAD
@go:    pha
        lda #2
        STAL BGPL
        pla
        jmp c4_drop
; Mensch wirft in Spalte A
c4_play:
        pha
        LDAL CBG2
        beq @one
        LDAL CBGT               ; zu zweit
        STAL BGPL
        pla
        jsr c4_drop
        bcs *+3
        rts
        LDAL CBGM
        inc a
        STAL CBGM
        LDAL CBGT
        jsr c4_win
        bcc @t1
        LDAL CBGT
        STAL CBGWN
        lda #2
        STAL CBGS
        rts
@t1:    LDAL CBGM
        cmp #42
        bcc @t2
        lda #4
        STAL CBGS
        rts
@t2:    lda #3
        sec
        SBCL CBGT
        STAL CBGT
        rts
@one:   lda #1
        STAL BGPL
        pla
        jsr c4_drop
        bcs @ok
        rts
@ok:    LDAL CBGM
        inc a
        STAL CBGM
        lda #1
        jsr c4_win
        bcc @n1
        lda #2
        bra @st
@n1:    LDAL CBGM
        cmp #42
        bcs @dr
        jsr c4_ai
        LDAL BGP
        STAL CBGL
        LDAL CBGM
        inc a
        STAL CBGM
        lda #2
        jsr c4_win
        bcc @n2
        lda #3
        bra @st
@n2:    LDAL CBGM
        cmp #42
        bcs @dr
        rts
@dr:    lda #4
@st:    STAL CBGS
        rts
; ---------- Bedienung ----------
; Feld BGQ (Spalte BGCX, Zeile BGCY) -> RX..RH
bg_rect:
        LDAL CBG
        bne @c
        LDAL BGCX
        ldx #14
        CALL gmul
        clc
        adc #BG_BX
        sta RX
        LDAL BGCY
        ldx #14
        CALL gmul
        clc
        adc #BG_BY
        sta RY
        lda #14
        sta RW
        sta RH
        rts
@c:     LDAL BGCX
        asl
        asl
        asl
        asl
        clc
        adc #BG_BX
        sta RX
        LDAL BGCY
        asl
        asl
        asl
        asl
        clc
        adc #BG_BY+8
        sta RY
        lda #16
        sta RW
        sta RH
        rts
bg_click:
        LDAL CBGS
        beq @go
        rts
@go:    lda #0
        STAL BGCY
@y:     lda #0
        STAL BGCX
@x:     jsr bg_rect
        CALL inrect
        bcs @hit
        LDAL BGCX
        inc a
        STAL BGCX
        jsr bg_dim
        CMPL BGCX
        beq *+4
        bcs @x
        LDAL BGCY
        inc a
        STAL BGCY
        jsr bg_dim
        txa
        CMPL BGCY
        beq *+4
        bcs @y
        rts
@hit:   LDAL CBG
        bne @c4
        LDAL BGCY
        asl
        asl
        asl
        ORAL BGCX
        jsr rv_play
        bra @rd
@c4:    LDAL BGCX
        jsr c4_play
@rd:    CALL redraw_win
        rts
bg_key: jsr u12_esc
        bcc *+3
        rts
        lda KEYC
        and #$00DF
        cmp #'N'
        beq @new
        lda KEYC
        and #$00FF
        cmp #'2'
        bne @r
        LDAL CBG2
        eor #1
        STAL CBG2
@new:   jsr bg_new
        CALL redraw_win
@r:     rts
; Stein in Farbe A in das Feld RX.. (als Kreuz aus drei Rechtecken)
bg_disc:
        pha
        lda RX
        clc
        adc #4
        sta RX
        inc RY
        inc RY
        lda RW
        sec
        sbc #8
        sta RW
        lda RH
        sec
        sbc #4
        sta RH
        lda 1,s
        jsr yC_fill
        dec RX
        dec RX
        inc RY
        inc RY
        lda RW
        clc
        adc #4
        sta RW
        lda RH
        sec
        sbc #4
        sta RH
        lda 1,s
        jsr yC_fill
        dec RX
        inc RX
        dec RX
        dec RY
        lda RW
        clc
        adc #2
        sta RW
        inc RH
        inc RH
        pla
        jmp yC_fill
bg_draw:
        lda #BG_W
        ldx #BG_H
        jsr yC_bg
        lda #BG_BX-1
        sta RX
        lda #BG_BY-1
        sta RY
        lda #114
        sta RW
        sta RH
        LDAL CBG
        beq @bg
        lda #BG_BY+7
        sta RY
        lda #98
        sta RH
        lda #NAVY
        bra @bf
@bg:    lda #TEAL
@bf:    jsr yC_fill
        lda #0
        STAL BGCY
@y:     lda #0
        STAL BGCX
@x:     jsr bg_rect
        LDAL CBG
        bne @c4
        inc RX                  ; Reversi: Feld mit dunklem Rand
        inc RY
        dec RW
        dec RH
        lda #10
        jsr yC_fill
        dec RX
        dec RY
        inc RW
        inc RH
        jsr bg_at
        beq @nx
        cmp #1
        bne @w
        lda #BLACK
        bra @d
@w:     lda #WHITE
        bra @d
@c4:    jsr bg_at
        beq @hole
        cmp #1
        bne @yl
        lda #7
        bra @d
@yl:    lda #YELLOW
        bra @d
@hole:  lda #GRAY
@d:     jsr bg_disc
@nx:    LDAL BGCX
        inc a
        STAL BGCX
        jsr bg_dim
        CMPL BGCX
        beq @ny
        bcc @ny
        jmp @x
@ny:    LDAL BGCY
        inc a
        STAL BGCY
        jsr bg_dim
        txa
        CMPL BGCY
        beq @t
        bcc @t
        jmp @y
@t:     lda #WX+8
        sta SX
        lda #BG_BY+118
        sta SY
        jsr uC_clr
        LDAL CBG
        bne @t4
        lda #bg_you
        ldx #bg_you_en
        jsr uC_sl
        LDAL CBGA
        ldx #1
        jsr uC_num
        lda #bg_cmp
        ldx #bg_cmp_en
        jsr uC_sl
        LDAL CBGB
        ldx #1
        jsr uC_num
        bra @t5
@t4:    LDAL CBG2
        bne @t5
        lda #bg_c4h
        ldx #bg_c4h_en
        jsr uC_sl
@t5:    lda #BLACK
        CALL setcolor
        jsr uC_draw
        lda #WX+8
        sta SX
        lda #BG_BY+130
        sta SY
        jsr uC_clr
        LDAL CBG2
        beq @one
        LDAL CBGS
        bne @e2
        LDAL CBGT
        cmp #2
        beq @p2
        lda #bg_t1
        ldx #bg_t1_en
        bra @sl
@p2:    lda #bg_t2
        ldx #bg_t2_en
        bra @sl
@e2:    cmp #4
        beq @one
        LDAL CBGWN
        cmp #2
        beq @w2
        lda #bg_w1
        ldx #bg_w1_en
        bra @sl
@w2:    lda #bg_w2
        ldx #bg_w2_en
        bra @sl
@one:   LDAL CBGS
        asl
        tax
        LDALX bg_std
        pha
        LDALX bg_ste
        tax
        pla
@sl:    jsr uC_sl
        lda #BLACK
        CALL setcolor
        jmp uC_draw
bg_std: .addr bg_s0, bg_s0, bg_s2, bg_s3, bg_s4
bg_ste: .addr bg_s0_en, bg_s0_en, bg_s2_en, bg_s3_en, bg_s4_en

; ================================================================
; 2.4.12: 2048 (Art 78). Pfeiltasten schieben alle Steine; gleiche verschmelzen.
; C2B = 16 Felder (Exponent, 0 leer). N neues Spiel, Esc schliesst.
; ================================================================
N2KIND = 78
N2_W   = 160
N2_H   = 160
C2B:    .res 32
C2L:    .res 8
C2O:    .res 8
C2P:    .word 0                 ; Punkte
C2S:    .word 0                 ; 0 laeuft, 3 aus
C2M:    .word 0                 ; Zuege
C2W:    .word 0                 ; 2048 erreicht
C2D:    .word 0
C2I:    .word 0
C2K:    .word 0
C2J:    .word 0
C2G:    .word 0
C2C:    .word 0
C2V:    .word 0
n2_col: .byte 14,15,9,6,7,10,12,13,5,3,2,8,0,0,0,0
n2_tc:  .byte 0,0,0,0,15,0,15,15,15,15,15,15,15,15,15,15
n2_open:
        jsr n2_new
        lda #N2KIND
        ldx #N2_W
        ldy #N2_H
        jmp yC_open
n2_new: ldx #30
        lda #0
@z:     STALX C2B
        dex
        dex
        bpl @z
        STAL C2P
        STAL C2S
        STAL C2M
        STAL C2W
        jsr n2_spawn
        jmp n2_spawn
; Feld fuer Richtung C2D, Reihe C2I, Platz A -> X = Index * 2
n2_idx: STAL C2V
        LDAL C2D
        cmp #1
        beq @r
        cmp #2
        beq @u
        cmp #3
        beq @d
        LDAL C2I
        asl
        asl
        clc
        ADCL C2V
        bra @x
@r:     lda #3
        sec
        SBCL C2V
        STAL C2V
        LDAL C2I
        asl
        asl
        clc
        ADCL C2V
        bra @x
@d:     lda #3
        sec
        SBCL C2V
        STAL C2V
@u:     LDAL C2V
        asl
        asl
        clc
        ADCL C2I
@x:     asl
        tax
        rts
; schieben in Richtung A (0 links, 1 rechts, 2 hoch, 3 runter). C2C = 1: etwas hat sich bewegt
n2_move:
        STAL C2D
        lda #0
        STAL C2C
        STAL C2I
@line:  lda #0
        STAL C2K
@rd:    LDAL C2K
        jsr n2_idx
        LDALX C2B
        pha
        LDAL C2K
        asl
        tax
        pla
        STALX C2L
        lda #0
        STALX C2O
        LDAL C2K
        inc a
        STAL C2K
        cmp #4
        bcc @rd
        lda #0
        STAL C2J
        STAL C2K
        lda #$FFFF
        STAL C2G
@sl:    LDAL C2K
        asl
        tax
        LDALX C2L
        beq @nx
        STAL C2V
        LDAL C2J
        beq @put
        dec a
        CMPL C2G
        beq @put
        asl
        tax
        LDALX C2O
        CMPL C2V
        bne @put
        inc a
        STALX C2O
        cmp #11
        bne @sc
        pha
        lda #1
        STAL C2W
        pla
@sc:    tay                     ; Punkte += 2^(neuer Exponent)
        lda #1
@sh:    asl
        dey
        bne @sh
        clc
        ADCL C2P
        bcc *+5
        lda #$FFFF
        STAL C2P
        LDAL C2J
        dec a
        STAL C2G
        bra @nx
@put:   LDAL C2J
        asl
        tax
        LDAL C2V
        STALX C2O
        LDAL C2J
        inc a
        STAL C2J
@nx:    LDAL C2K
        inc a
        STAL C2K
        cmp #4
        bcs *+5
        jmp @sl
        lda #0
        STAL C2K
@wr:    LDAL C2K
        asl
        tax
        LDALX C2O
        CMPLX C2L
        beq @same
        lda #1
        STAL C2C
@same:  LDAL C2K
        asl
        tax
        LDALX C2O
        pha
        LDAL C2K
        jsr n2_idx
        pla
        STALX C2B
        LDAL C2K
        inc a
        STAL C2K
        cmp #4
        bcc @wr
        LDAL C2I
        inc a
        STAL C2I
        cmp #4
        bcs *+5
        jmp @line
        rts
; neuer Stein auf ein leeres Feld
n2_spawn:
        lda #0
        STAL C2J
        ldx #30
@c:     LDALX C2B
        bne @n
        LDAL C2J
        inc a
        STAL C2J
@n:     dex
        dex
        bpl @c
        LDAL C2J
        bne @go
        rts
@go:    jsr sn_rnd
        and #$7FFF
        pha
        LDAL C2J
        tax
        pla
        CALL gdiv
        lda GMR
        STAL C2J
        ldx #0
@f:     LDALX C2B
        bne @f2
        LDAL C2J
        beq @set
        dec a
        STAL C2J
@f2:    inx
        inx
        cpx #32
        bcc @f
        rts
@set:   phx
        jsr sn_rnd
        plx
        and #$000F
        beq @four
        lda #1
        bra @s
@four:  lda #2
@s:     STALX C2B
        rts
; kein Zug mehr? -> C2S = 3
n2_over:
        ldx #30
@e:     LDALX C2B
        beq @r
        dex
        dex
        bpl @e
        ldx #0
@h:     txa                     ; rechter Nachbar (nicht in Spalte 3)
        lsr
        and #3
        cmp #3
        beq @v
        LDALX C2B
        CMPLX C2B+2
        beq @r
@v:     cpx #24                 ; unterer Nachbar
        bcs @n
        LDALX C2B
        CMPLX C2B+8
        beq @r
@n:     inx
        inx
        cpx #32
        bcc @h
        lda #3
        STAL C2S
@r:     rts
n2_key: jsr u12_esc
        bcc *+3
        rts
        lda KEYC
        and #$00FF
        ldx #0
        cmp #$08
        beq @mv
        inx
        cmp #$15
        beq @mv
        inx
        cmp #$0B
        beq @mv
        inx
        cmp #$0A
        beq @mv
        and #$00DF
        cmp #'N'
        bne @r
        jsr n2_new
        bra @rd
@mv:    LDAL C2S
        bne @r
        txa
        jsr n2_move
        LDAL C2C
        beq @r
        LDAL C2M
        inc a
        STAL C2M
        jsr n2_spawn
        jsr n2_over
@rd:    CALL redraw_win
@r:     rts
n2_click:
        rts
n2_draw:
        lda #N2_W
        ldx #N2_H
        jsr yC_bg
        lda #WX+9
        sta RX
        lda #WY+17
        sta RY
        lda #114
        sta RW
        sta RH
        lda #DKGRAY
        jsr yC_fill
        lda #0
        STAL C2K
@c:     LDAL C2K
        and #3
        ldx #28
        CALL gmul
        clc
        adc #WX+11
        sta RX
        LDAL C2K
        lsr
        lsr
        ldx #28
        CALL gmul
        clc
        adc #WY+19
        sta RY
        lda #26
        sta RW
        sta RH
        LDAL C2K
        asl
        tax
        LDALX C2B
        STAL C2V
        tax
        LDALX n2_col
        and #$00FF
        jsr yC_fill
        LDAL C2V
        beq @n
        jsr uC_clr
        LDAL C2V
        tay
        lda #1
@sh:    asl
        dey
        bne @sh
        ldx #1
        jsr uC_num
        lda RY
        clc
        adc #9
        sta SY
        LDAL C2V
        tax
        LDALX n2_tc
        and #$00FF
        CALL setcolor
        lda RX
        clc
        adc #13
        jsr uC_ctr
@n:     LDAL C2K
        inc a
        STAL C2K
        cmp #16
        bcs *+5
        jmp @c
        lda #WX+9
        sta SX
        lda #WY+135
        sta SY
        jsr uC_clr
        lda #sn_p
        ldx #sn_p_en
        jsr uC_sl
        LDAL C2P
        ldx #1
        jsr uC_num
        lda #n2_rec
        ldx #n2_rec_en
        jsr uC_sl
        LDAL HSB+4
        ldx #1
        jsr uC_num
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        lda #WX+9
        sta SX
        lda #WY+146
        sta SY
        jsr uC_clr
        LDAL C2S
        beq @run
        lda #n2_end
        ldx #n2_end_en
        bra @st
@run:   lda #n2_hlp
        ldx #n2_hlp_en
@st:    jsr uC_sl
        lda #BLACK
        CALL setcolor
        jmp uC_draw

; ================================================================
; 2.4.12: Memory (Art 79). 24 Karten, 12 Paare; gezaehlt werden die Versuche.
; ================================================================
MEKIND = 79
ME_W   = 176
ME_H   = 156
QCMC:    .res 48                 ; Bild der Karte
QCMF:    .res 48                 ; 0 verdeckt, 1 offen, 2 gefunden
QCM1:    .word $FFFF
QCM2:    .word $FFFF
QCMM:    .word 0                 ; Versuche
QCMPF:   .word 0                 ; Paare
QCMS:    .word 0                 ; 2 = fertig
QCMT:    .word 0
QCMK:    .word 0
QCMV:    .word 0
me_col: .byte 7,9,10,6,13,12,5,3,2,8,11,4
me_open:
        jsr me_new
        lda #MEKIND
        ldx #ME_W
        ldy #ME_H
        jmp yC_open
me_new: ldx #0
@f:     txa
        lsr
        lsr
        STALX QCMC
        lda #0
        STALX QCMF
        inx
        inx
        cpx #48
        bcc @f
        STAL QCMM
        STAL QCMPF
        STAL QCMS
        lda #$FFFF
        STAL QCM1
        STAL QCM2
        lda #23                 ; mischen
        STAL QCMK
@s:     jsr sn_rnd
        and #$7FFF
        pha
        LDAL QCMK
        inc a
        tax
        pla
        CALL gdiv
        lda GMR
        asl
        tay
        LDAL QCMK
        asl
        tax
        LDALX QCMC
        pha
        tyx
        LDALX QCMC
        STAL QCMV
        pla
        STALX QCMC
        LDAL QCMK
        asl
        tax
        LDAL QCMV
        STALX QCMC
        LDAL QCMK
        dec a
        STAL QCMK
        bne @s
        rts
; Karte QCMK -> RX..RH
me_rect:
        LDAL QCMK
        ldx #6
        CALL gdiv
        pha                     ; Zeile
        lda GMR
        ldx #27
        CALL gmul
        clc
        adc #WX+8
        sta RX
        pla
        ldx #27
        CALL gmul
        clc
        adc #WY+18
        sta RY
        lda #25
        sta RW
        sta RH
        rts
me_shut:
        LDAL QCM2
        bmi @r
        asl
        tax
        lda #0
        STALX QCMF
        LDAL QCM1
        asl
        tax
        lda #0
        STALX QCMF
        lda #$FFFF
        STAL QCM1
        STAL QCM2
@r:     rts
me_click:
        lda #0
        STAL QCMK
@l:     jsr me_rect
        CALL inrect
        bcs @hit
        LDAL QCMK
        inc a
        STAL QCMK
        cmp #24
        bcc @l
        rts
@hit:   LDAL QCMK
        asl
        tax
        LDALX QCMF
        beq @ok
        rts
@ok:    jsr me_shut
        LDAL QCMK
        asl
        tax
        lda #1
        STALX QCMF
        LDAL QCM1
        bpl @two
        LDAL QCMK
        STAL QCM1
        bra @rd
@two:   LDAL QCMM
        inc a
        STAL QCMM
        LDAL QCM1
        asl
        tax
        LDALX QCMC
        STAL QCMV
        LDAL QCMK
        asl
        tax
        LDALX QCMC
        CMPL QCMV
        bne @miss
        lda #2
        STALX QCMF
        LDAL QCM1
        asl
        tax
        lda #2
        STALX QCMF
        lda #$FFFF
        STAL QCM1
        LDAL QCMPF
        inc a
        STAL QCMPF
        cmp #12
        bcc @rd
        lda #2
        STAL QCMS
        bra @rd
@miss:  LDAL QCMK
        STAL QCM2
        jsr dx_tick
        STAL QCMT
@rd:    CALL redraw_win
        rts
; aus xf_ui_tick: zwei falsche Karten nach gut einer Sekunde wieder zudecken
me_tick:
        LDAL QCM2
        bmi @r
        jsr dx_tick
        sec
        SBCL QCMT
        cmp #80
        bcc @r
        jsr me_shut
        lda WIN
        cmp #MEKIND
        bne @r
        CALL redraw_win
@r:     rts
me_key: jsr u12_esc
        bcc *+3
        rts
        lda KEYC
        and #$00DF
        cmp #'N'
        bne @r
        jsr me_new
        CALL redraw_win
@r:     rts
me_draw:
        lda #ME_W
        ldx #ME_H
        jsr yC_bg
        lda #0
        STAL QCMK
@c:     jsr me_rect
        LDAL QCMK
        asl
        tax
        LDALX QCMF
        bne @open
        lda #NAVY
        jsr yC_fill
        lda RX
        clc
        adc #4
        sta RX
        lda RY
        clc
        adc #4
        sta RY
        lda #17
        sta RW
        sta RH
        lda #TEAL
        jsr yC_fill
        bra @n
@open:  STAL QCMV
        lda #WHITE
        jsr yC_fill
        LDAL QCMK
        asl
        tax
        LDALX QCMC
        pha
        tax
        LDALX me_col
        and #$00FF
        pha
        lda RX
        clc
        adc #3
        sta RX
        lda RY
        clc
        adc #3
        sta RY
        lda #19
        sta RW
        sta RH
        pla
        jsr yC_fill
        jsr uC_clr
        pla
        clc
        adc #'A'
        jsr uC_ch
        lda RY
        clc
        adc #6
        sta SY
        lda #WHITE
        CALL setcolor
        lda RX
        clc
        adc #10
        jsr uC_ctr
@n:     LDAL QCMK
        inc a
        STAL QCMK
        cmp #24
        bcs *+5
        jmp @c
        lda #WX+8
        sta SX
        lda #WY+130
        sta SY
        jsr uC_clr
        lda #me_tr
        ldx #me_tr_en
        jsr uC_sl
        LDAL QCMM
        ldx #1
        jsr uC_num
        lda #n2_rec
        ldx #n2_rec_en
        jsr uC_sl
        LDAL HSB+6
        ldx #1
        jsr uC_num
        LDAL QCMS
        beq @d
        lda #me_done
        ldx #me_done_en
        jsr uC_sl
@d:     lda #BLACK
        CALL setcolor
        jmp uC_draw

; ================================================================
; 2.4.12: Bestwerte. Datei *:System:GSOS95.HSC (16 Bytes): Snake, Tetris, 2048,
; Memory (wenigste Versuche), Flipper, zwei frei, Weltzeit: eigene Zone + 12.
; hs_tick (aus xf_ui_tick) merkt sich bessere Werte; ist das Spiel aus, wird
; gespeichert und eine Blase "Neuer Bestwert" gezeigt.
; ================================================================
HSB:    .res 16
HSL:    .word 0                 ; geladen
HSD:    .word 0                 ; Bits: Spiel i hat einen neuen Bestwert
HSV:    .word 0
hspath: .word 19
        .byte "*:System:GSOS95.HSC"
hs_set: lda #hspath
        STAL CFP
        lda #HSB
        STAL CFB
        lda #16
        STAL CFL
        rts
hs_load:
        LDAL HSL
        beq *+3
        rts
        lda #1
        STAL HSL
        jsr hs_set
        jmp cf_load
; A = Wert, X = Spiel * 2, Y = Bit: groesser als der Bestwert -> merken
hs_max: CMPLX HSB
        bcc @r
        beq @r
        STALX HSB
        tya
        ORAL HSD
        STAL HSD
@r:     rts
hs_tick:
        jsr hs_load
        LDAL CSNP
        ldx #0
        ldy #1
        jsr hs_max
        LDAL CTTSC+2
        beq *+5
        lda #$FFFF
        bne *+6
        LDAL CTTSC
        ldx #2
        ldy #2
        jsr hs_max
        LDAL C2P
        ldx #4
        ldy #4
        jsr hs_max
        LDAL PBSC+2
        beq *+5
        lda #$FFFF
        bne *+6
        LDAL PBSC
        ldx #8
        ldy #16
        jsr hs_max
        LDAL BOSC
        ldx #10
        ldy #32
        jsr hs_max
        LDAL QCMS                ; Memory: weniger Versuche
        cmp #2
        bne @nm
        LDAL HSB+6
        beq @mset
        LDAL QCMM
        CMPL HSB+6
        bcs @nm
@mset:  LDAL QCMM
        beq @nm
        STAL HSB+6
        lda #8
        ORAL HSD
        STAL HSD
@nm:    LDAL HSD
        bne @chk
        rts
@chk:   lda #0                  ; welches Spiel ist aus?
        STAL HSV
        LDAL HSD
        and #1
        beq @c2
        LDAL CSNS
        cmp #3
        bne @c2
        lda #1
        STAL HSV
        LDAL HSB
        brl @sv
@c2:    LDAL HSD
        and #2
        beq @c3
        LDAL CTTS
        cmp #3
        bne @c3
        lda #2
        STAL HSV
        LDAL HSB+2
        bra @sv
@c3:    LDAL HSD
        and #4
        beq @c4
        LDAL C2S
        cmp #3
        bne @c4
        lda #4
        STAL HSV
        LDAL HSB+4
        bra @sv
@c4:    LDAL HSD
        and #8
        beq @c5
        lda #8
        STAL HSV
        LDAL HSB+6
        bra @sv
@c5:    LDAL HSD
        and #16
        beq @c6
        LDAL PBST
        cmp #3
        bne @c6
        lda #16
        STAL HSV
        LDAL HSB+8
        bra @sv
@c6:    LDAL HSD
        and #32
        beq @r
        LDAL BOST
        cmp #3
        bne @r
        lda #32
        STAL HSV
        LDAL HSB+10
@sv:    pha
        LDAL HSV
        eor #$FFFF
        ANDL HSD
        STAL HSD
        jsr hs_set
        jsr cf_save
        jsr uC_clr
        lda #hs_new
        ldx #hs_new_en
        jsr uC_sl
        pla
        ldx #1
        jsr uC_num
        jsr bl_show
@r:     rts

; ================================================================
; 2.4.12: Weltzeit (Art 83, CUW = 1). Uhrzeit des Rechners, umgerechnet in acht
; Staedte. Die eigene Zone (UTC-12..+14) stellt man mit + und - ein; sie steht
; mit den Bestwerten in GSOS95.HSC. Gerechnet wird mit Normalzeit (ohne Sommerzeit).
; ================================================================
UWKIND = 83
UW_W   = 176
UW_H   = 150
CUW:    .word 0                 ; 0 Umrechner, 1 Weltzeit
CWZI:   .word 0
CWZM:   .word $FFFF
wz_off: .word 4, 7, 12, 13, 15, 16, 21, 22      ; Stunden + 12
wz_nm:  .addr wz_c0, wz_c1, wz_c2, wz_c3, wz_c4, wz_c5, wz_c6, wz_c7
wz_nme: .addr wz_c0_en, wz_c1_en, wz_c2_en, wz_c3_en, wz_c4_en, wz_c5_en, wz_c6_en, wz_c7_en
wz_home:
        jsr hs_load
        LDAL HSB+14
        bne @h
        lda #13                 ; ab Werk: UTC+1
        STAL HSB+14
@h:     rts
wz_open:
        lda #1
        STAL CUW
        jsr wz_home
        lda #UWKIND
        ldx #UW_W
        ldy #UW_H
        jmp yC_open
wz_key: jsr u12_esc
        bcc *+3
        rts
        lda KEYC
        and #$00FF
        cmp #'+'
        beq @up
        cmp #'='
        beq @up
        cmp #'-'
        bne @r
        LDAL HSB+14
        cmp #1
        bcc @r
        beq @r
        dec a
        bra @st
@up:    LDAL HSB+14
        cmp #26
        bcs @r
        inc a
@st:    STAL HSB+14
        jsr hs_set
        jsr cf_save
        CALL redraw_win
@r:     rts
; jede Minute neu zeichnen (aus xf_ui_tick)
wz_tick:
        lda WIN
        cmp #UWKIND
        bne @r
        LDAL CUW
        beq @r
        jsr mn_time
        LDAL CMNT+1
        and #$00FF
        CMPL CWZM
        beq @r
        CALL redraw_win
@r:     rts
wz_draw:
        lda #UW_W
        ldx #UW_H
        jsr yC_bg
        jsr wz_home
        jsr mn_time
        LDAL CMNT+1
        and #$00FF
        STAL CWZM
        lda #0
        STAL CWZI
@l:     lda #WX+10
        sta SX
        LDAL CWZI
        ldx #12
        CALL gmul
        clc
        adc #WY+20
        sta SY
        jsr uC_clr
        LDAL CWZI
        asl
        tax
        LDALX wz_nm
        pha
        LDALX wz_nme
        tax
        pla
        jsr uC_sl
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        lda #WX+118
        sta SX
        jsr uC_clr
        LDAL CWZI               ; Stunde = (eigene - Zone + Stadt + 48) mod 24
        asl
        tax
        LDAL CMNT+2
        and #$00FF
        clc
        ADCLX wz_off
        clc
        adc #48
        sec
        SBCL HSB+14
@m:     cmp #24
        bcc @m1
        sbc #24
        bra @m
@m1:    ldx #2
        jsr uC_num
        lda #':'
        jsr uC_ch
        LDAL CMNT+1
        and #$00FF
        ldx #2
        jsr uC_num
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        LDAL CWZI
        inc a
        STAL CWZI
        cmp #8
        bcs *+5
        jmp @l
        lda #WX+10
        sta SX
        lda #WY+122
        sta SY
        jsr uC_clr
        lda #wz_my
        ldx #wz_my_en
        jsr uC_sl
        LDAL HSB+14
        cmp #12
        bcs @pos
        lda #'-'
        jsr uC_ch
        lda #12
        sec
        SBCL HSB+14
        bra @nn
@pos:   lda #'+'
        jsr uC_ch
        LDAL HSB+14
        sec
        sbc #12
@nn:    ldx #1
        jsr uC_num
        lda #wz_pm
        ldx #wz_pm_en
        jsr uC_sl
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        lda #WX+10
        sta SX
        lda #WY+134
        sta SY
        jsr uC_clr
        lda #wz_nt
        ldx #wz_nt_en
        jsr uC_sl
        lda #DKGRAY
        CALL setcolor
        jmp uC_draw
; Art 83: Umrechner oder Weltzeit
uw_draw:
        LDAL CUW
        beq *+5
        jmp wz_draw
        jmp uv_draw
uw_key: LDAL CUW
        beq *+5
        jmp wz_key
        jmp uv_key
uw_click:
        rts
xf_ui_n2:
        jsr n2_open
        rtl
xf_ui_mem:
        jsr me_open
        rtl
xf_ui_wz:
        jsr wz_open
        rtl

; ================================================================
; 2.4.12: Sudoku (Art 80). Sechs gepruefte Raetsel (eindeutig loesbar), jedes Mal
; neu verwuerfelt: Ziffern vertauscht, Zeilen und Spalten innerhalb ihrer Dreierbloecke
; getauscht - das Raetsel bleibt eindeutig. Klick oder Pfeile waehlen ein Feld,
; 1-9 setzt, 0 oder Leertaste loescht. Falsche Ziffern erscheinen rot. N neu.
; ================================================================
SUKIND = 80
SU_W   = 152
SU_H   = 164
SU_X   = WX+8
SU_Y   = WY+17
YSV:    .res 162                ; Ziffern
YSS:    .res 162                ; Loesung
YSG:    .res 162                ; 1 = vorgegeben
YSP:    .res 20                 ; Ziffern vertauschen
YSUSEL: .word 40
YSUD:   .word 0                 ; 2 = geloest
YSUM:   .word 0                 ; Eingaben (Klang)
YSI:    .word 0
YSJ:    .word 0
YSK:    .word 0
YST:    .word 0
YSN:    .word 0
YSC:    .word 0
su_p:
        .byte 0,0,3,2,9,5,0,0,0,4,2,0,0,6,7,0,0,9,0,0,0,0,0,1,8,0,0,5,7,0,1,0,4,0,0,6,0,4,0,5,0,9,0,2,0,3,0,0,6,0,2,0,7,4,0,0,8,4,0,0,0,0,0,9,0,0,7,5,0,0,3,1,0,0,0,9,1,3,6,0,0
        .byte 0,9,6,0,7,0,0,2,3,1,5,0,0,9,0,0,0,0,7,0,2,0,0,6,9,0,4,0,4,0,5,0,0,0,0,9,8,0,0,0,0,0,0,0,7,9,0,0,0,0,7,0,4,0,2,0,8,4,0,0,6,0,5,0,0,0,0,6,0,0,7,1,6,1,0,0,8,0,4,3,0
        .byte 0,0,0,0,0,8,0,7,0,0,0,9,2,0,0,0,0,0,4,0,0,6,0,5,3,2,1,8,0,4,0,0,7,0,5,0,0,3,1,0,0,0,9,6,0,0,9,0,5,0,0,4,0,2,9,8,7,3,0,2,0,0,6,0,0,0,0,0,6,2,0,0,0,5,0,1,0,0,0,0,0
        .byte 2,0,9,8,0,7,1,0,0,8,0,0,0,6,0,0,9,0,0,0,0,0,1,2,6,0,0,7,0,0,5,0,0,0,0,0,0,4,0,7,0,6,0,2,0,0,0,0,0,0,4,0,0,1,0,0,7,2,4,0,0,0,0,0,1,0,0,7,0,0,0,3,0,0,6,1,0,8,2,0,7
        .byte 3,0,5,0,8,0,0,2,9,0,0,0,3,0,6,0,0,0,0,2,0,0,0,0,6,0,3,0,7,0,6,0,0,1,0,0,0,1,0,2,0,7,0,6,0,0,0,3,0,0,4,0,5,0,8,0,6,0,0,0,0,9,0,0,0,0,9,0,5,0,0,0,1,9,0,0,7,0,5,0,6
        .byte 0,5,0,0,3,0,1,8,0,0,0,0,6,0,0,5,2,0,0,0,4,7,0,8,0,0,0,2,0,0,0,9,0,0,0,8,0,4,0,0,0,0,0,9,0,7,0,0,0,8,0,0,0,1,0,0,0,4,0,3,9,0,0,0,7,9,0,0,5,0,0,0,0,3,2,0,1,0,0,4,0
su_s:
        .byte 6,8,3,2,9,5,4,1,7,4,2,1,8,6,7,3,5,9,7,9,5,3,4,1,8,6,2,5,7,2,1,3,4,9,8,6,8,4,6,5,7,9,1,2,3,3,1,9,6,8,2,5,7,4,1,3,8,4,2,6,7,9,5,9,6,4,7,5,8,2,3,1,2,5,7,9,1,3,6,4,8
        .byte 4,9,6,8,7,1,5,2,3,1,5,3,2,9,4,7,8,6,7,8,2,3,5,6,9,1,4,3,4,7,5,2,8,1,6,9,8,2,1,6,4,9,3,5,7,9,6,5,1,3,7,2,4,8,2,7,8,4,1,3,6,9,5,5,3,4,9,6,2,8,7,1,6,1,9,7,8,5,4,3,2
        .byte 2,1,5,4,3,8,6,7,9,3,6,9,2,7,1,8,4,5,4,7,8,6,9,5,3,2,1,8,2,4,9,6,7,1,5,3,5,3,1,8,2,4,9,6,7,7,9,6,5,1,3,4,8,2,9,8,7,3,4,2,5,1,6,1,4,3,7,5,6,2,9,8,6,5,2,1,8,9,7,3,4
        .byte 2,6,9,8,5,7,1,3,4,8,7,1,4,6,3,5,9,2,5,3,4,9,1,2,6,7,8,7,2,3,5,8,1,4,6,9,1,4,8,7,9,6,3,2,5,6,9,5,3,2,4,7,8,1,3,8,7,2,4,5,9,1,6,4,1,2,6,7,9,8,5,3,9,5,6,1,3,8,2,4,7
        .byte 3,6,5,7,8,1,4,2,9,9,4,1,3,2,6,8,7,5,7,2,8,5,4,9,6,1,3,2,7,9,6,5,8,1,3,4,5,1,4,2,3,7,9,6,8,6,8,3,1,9,4,7,5,2,8,5,6,4,1,2,3,9,7,4,3,7,9,6,5,2,8,1,1,9,2,8,7,3,5,4,6
        .byte 6,5,7,9,3,2,1,8,4,9,8,3,6,4,1,5,2,7,1,2,4,7,5,8,3,6,9,2,1,5,3,9,6,4,7,8,3,4,8,1,2,7,6,9,5,7,9,6,5,8,4,2,3,1,8,6,1,4,7,3,9,5,2,4,7,9,2,6,5,8,1,3,5,3,2,8,1,9,7,4,6
su_open:
        jsr su_new
        lda #SUKIND
        ldx #SU_W
        ldy #SU_H
        jmp yC_open
; Felder YSI und YSJ in beiden Brettern tauschen
su_sw:  LDAL YSI
        asl
        tax
        LDALX YSV
        pha
        LDALX YSS
        pha
        LDAL YSJ
        asl
        tax
        LDALX YSV
        STAL YST
        LDALX YSS
        STAL YSN
        pla
        STALX YSS
        pla
        STALX YSV
        LDAL YSI
        asl
        tax
        LDAL YST
        STALX YSV
        LDAL YSN
        STALX YSS
        rts
; Zufallszahl 0..A-1
su_rn:  pha
        jsr sn_rnd
        and #$7FFF
        plx
        CALL gdiv
        lda GMR
        rts
su_new: lda #6
        jsr su_rn
        ldx #81
        CALL gmul
        STAL YSK
        ldx #0
@c:     phx
        txa
        lsr
        clc
        ADCL YSK
        tax
        LDALX su_p
        and #$00FF
        tay
        LDALX su_s
        and #$00FF
        plx
        STALX YSS
        tya
        STALX YSV
        inx
        inx
        cpx #162
        bcc @c
        ldx #0                  ; Ziffern 1..9 mischen
@p:     txa
        lsr
        STALX YSP
        inx
        inx
        cpx #20
        bcc @p
        lda #9
        STAL YSK
@ps:    LDAL YSK
        jsr su_rn
        inc a
        asl
        tay
        LDAL YSK
        asl
        tax
        LDALX YSP
        pha
        tyx
        LDALX YSP
        STAL YST
        pla
        STALX YSP
        LDAL YSK
        asl
        tax
        LDAL YST
        STALX YSP
        LDAL YSK
        dec a
        STAL YSK
        cmp #2
        bcs @ps
        ldx #0
@m:     phx
        LDALX YSV
        asl
        tax
        LDALX YSP
        plx
        STALX YSV
        phx
        LDALX YSS
        asl
        tax
        LDALX YSP
        plx
        STALX YSS
        inx
        inx
        cpx #162
        bcc @m
        lda #12                 ; Zeilen und Spalten in ihren Bloecken tauschen
        STAL YSK
@t:     lda #3
        jsr su_rn
        STAL YST
        asl
        clc
        ADCL YST                ; Block * 3
        pha
        lda #3
        jsr su_rn
        clc
        adc 1,s
        STAL YSI
        lda #3
        jsr su_rn
        clc
        adc 1,s
        STAL YSJ
        pla
        LDAL YSK
        and #1
        bne @col
        LDAL YSI                ; Zeilen YSI, YSJ
        ldx #9
        CALL gmul
        STAL YSI
        LDAL YSJ
        ldx #9
        CALL gmul
        STAL YSJ
        lda #9
        STAL YSC
@tr:    jsr su_sw
        LDAL YSI
        inc a
        STAL YSI
        LDAL YSJ
        inc a
        STAL YSJ
        LDAL YSC
        dec a
        STAL YSC
        bne @tr
        bra @tn
@col:   lda #9                  ; Spalten YSI, YSJ
        STAL YSC
@tc:    jsr su_sw
        LDAL YSI
        clc
        adc #9
        STAL YSI
        LDAL YSJ
        clc
        adc #9
        STAL YSJ
        LDAL YSC
        dec a
        STAL YSC
        bne @tc
@tn:    LDAL YSK
        dec a
        STAL YSK
        beq *+5
        jmp @t
        ldx #0
@g:     LDALX YSV
        beq *+5
        lda #1
        STALX YSG
        inx
        inx
        cpx #162
        bcc @g
        lda #0
        STAL YSUD
        STAL YSUM
        lda #40
        STAL YSUSEL
        rts
; Feld YSK -> RX..RH (12 x 12)
su_rect:
        LDAL YSK
        ldx #9
        CALL gdiv
        pha                     ; Zeile
        lda GMR
        pha
        ldx #13
        CALL gmul
        STAL YST
        pla
        ldx #3
        CALL gdiv
        lda GMC
        clc
        ADCL YST
        clc
        adc #SU_X+1
        sta RX
        lda 1,s
        ldx #13
        CALL gmul
        STAL YST
        pla
        ldx #3
        CALL gdiv
        lda GMC
        clc
        ADCL YST
        clc
        adc #SU_Y+1
        sta RY
        lda #12
        sta RW
        sta RH
        rts
su_click:
        lda #0
        STAL YSK
@l:     jsr su_rect
        CALL inrect
        bcs @hit
        LDAL YSK
        inc a
        STAL YSK
        cmp #81
        bcc @l
        rts
@hit:   LDAL YSK
        STAL YSUSEL
        CALL redraw_win
        rts
su_key: jsr u12_esc
        bcc *+3
        rts
        lda KEYC
        and #$00FF
        cmp #$08
        bne @k1
        LDAL YSUSEL
        beq @r
        dec a
        bra @sel
@k1:    cmp #$15
        bne @k2
        LDAL YSUSEL
        cmp #80
        bcs @r
        inc a
        bra @sel
@k2:    cmp #$0B
        bne @k3
        LDAL YSUSEL
        cmp #9
        bcc @r
        sbc #9
        bra @sel
@k3:    cmp #$0A
        bne @k4
        LDAL YSUSEL
        cmp #72
        bcs @r
        adc #9
@sel:   STAL YSUSEL
@rd:    CALL redraw_win
@r:     rts
@k4:    cmp #' '
        bne *+5
        lda #'0'
        cmp #'0'
        bcc @k5
        cmp #'9'+1
        bcs @k5
        sec
        sbc #'0'
        pha
        LDAL YSUSEL
        asl
        tax
        LDALX YSG
        beq @set
        pla
        rts
@set:   pla
        STALX YSV
        LDAL YSUM
        inc a
        STAL YSUM
        ldx #0                  ; fertig?
@ch:    LDALX YSV
        CMPLX YSS
        bne @rd
        inx
        inx
        cpx #162
        bcc @ch
        lda #2
        STAL YSUD
        bra @rd
@k5:    and #$00DF
        cmp #'N'
        bne @r
        jsr su_new
        bra @rd
su_draw:
        lda #SU_W
        ldx #SU_H
        jsr yC_bg
        lda #SU_X
        sta RX
        lda #SU_Y
        sta RY
        lda #120
        sta RW
        sta RH
        lda #BLACK
        jsr yC_fill
        lda #0
        STAL YSK
@c:     jsr su_rect
        LDAL YSK
        CMPL YSUSEL
        bne @n1
        lda #YELLOW
        bra @f
@n1:    asl
        tax
        LDALX YSG
        beq @n2
        lda #GRAY
        bra @f
@n2:    lda #WHITE
@f:     jsr yC_fill
        LDAL YSK
        asl
        tax
        LDALX YSV
        beq @nx
        pha
        jsr uC_clr
        pla
        clc
        adc #'0'
        jsr uC_ch
        lda RY
        clc
        adc #2
        sta SY
        LDAL YSK
        asl
        tax
        LDALX YSG
        bne @bk
        LDALX YSV
        CMPLX YSS
        beq @own
        lda #7
        bra @tc
@own:   lda #NAVY
        bra @tc
@bk:    lda #BLACK
@tc:    CALL setcolor
        lda RX
        clc
        adc #6
        jsr uC_ctr
@nx:    LDAL YSK
        inc a
        STAL YSK
        cmp #81
        bcs *+5
        jmp @c
        lda #WX+8
        sta SX
        lda #SU_Y+124
        sta SY
        jsr uC_clr
        LDAL YSUD
        beq @h
        lda #su_ok
        ldx #su_ok_en
        bra @s
@h:     lda #su_hlp
        ldx #su_hlp_en
@s:     jsr uC_sl
        lda #BLACK
        CALL setcolor
        jmp uC_draw
xf_ui_sud:
        jsr su_open
        rtl

; ================================================================
; 2.4.12: Breakout (Art 81). Schlaeger mit der Maus oder den Pfeiltasten,
; Leertaste: los / Pause. 50 Steine, drei Kugeln; ist die Wand weg, kommt eine
; neue und es wird schneller. Feld 160 x 118.
; ================================================================
BOKIND = 81
BO_W   = 176
BO_H   = 156
BO_X   = WX+8
BO_Y   = WY+17
BOB:    .res 100                ; Steine (1 = da)
BOX:    .word 0                 ; Kugel (4 x 4)
BOY:    .word 0
BOVX:   .word 0
BOVY:   .word 0
BOP:    .word 66                ; Schlaeger (28 breit)
BOL:    .word 3
BOSC:   .word 0
BOST:   .word 0                 ; 0 bereit, 1 laeuft, 2 Pause, 3 aus
BOT:    .word 0
BOIV:   .word 3
BON:    .word 0
BOK:    .word 0
BOC:    .word 0
bo_rc:  .byte 7,6,9,10,13
BOLV:   .word 0
BOR:    .word 0
BOM:    .word 0
bo_pt:  .word $3FF,$3FF,$3FF,$3FF,$3FF, $155,$2AA,$155,$2AA,$155, $030,$078,$0FC,$1FE,$3FF, $333,$333,$333,$333,$333
bo_open:
        jsr bo_new
        lda #BOKIND
        ldx #BO_W
        ldy #BO_H
        jmp yC_open
bo_new: lda #0
        STAL BOSC
        STAL BOST
        STAL BOLV
        lda #3
        STAL BOL
        STAL BOIV
; 2.4.12: vier Muster im Wechsel (BOLV), je Zeile zehn Bits
bo_wall:
        lda #0
        STAL BON
        STAL BOR
        ldx #0
@r:     phx
        LDAL BOLV
        and #3
        STAL BOM
        asl
        asl
        clc
        ADCL BOM
        clc
        ADCL BOR
        asl
        tax
        LDALX bo_pt
        STAL BOM
        plx
        ldy #10
@c:     LDAL BOM
        lsr
        STAL BOM
        lda #0
        rol
        STALX BOB
        beq @n
        LDAL BON
        inc a
        STAL BON
@n:     inx
        inx
        dey
        bne @c
        LDAL BOR
        inc a
        STAL BOR
        cmp #5
        bcc @r
; Kugel auf den Schlaeger
bo_ball:
        LDAL BOP
        clc
        adc #12
        STAL BOX
        lda #104
        STAL BOY
        lda #2
        STAL BOVX
        lda #$FFFD
        STAL BOVY
        rts
; ein Schritt
bo_step:
        LDAL BOX
        clc
        ADCL BOVX
        bmi @lx
        cmp #157
        bcc @xo
        lda #156
        bra @rx
@lx:    lda #0
@rx:    pha
        LDAL BOVX
        eor #$FFFF
        inc a
        STAL BOVX
        pla
@xo:    STAL BOX
        LDAL BOY
        clc
        ADCL BOVY
        bpl @yo
        lda #0
        pha
        LDAL BOVY
        eor #$FFFF
        inc a
        STAL BOVY
        pla
@yo:    STAL BOY
        cmp #8                  ; Stein unter der Kugelmitte?
        bcs *+5
        jmp @pad
        cmp #46
        bcc *+5
        jmp @pad
        sec
        sbc #6                  ; (Mitte: y + 2 - 8)
        lsr
        lsr
        lsr
        cmp #5
        bcs @pad
        STAL BOK
        asl
        asl
        clc
        ADCL BOK                ; Zeile * 5
        asl                     ; * 10
        STAL BOK
        LDAL BOX
        inc a
        inc a
        lsr
        lsr
        lsr
        lsr
        cmp #10
        bcs @pad
        clc
        ADCL BOK
        asl
        tax
        LDALX BOB
        beq @pad
        lda #0
        STALX BOB
        LDAL BOVY
        eor #$FFFF
        inc a
        STAL BOVY
        LDAL BOSC
        clc
        adc #10
        STAL BOSC
        LDAL BON
        dec a
        STAL BON
        bne @r
        LDAL BOIV               ; Wand weg: neue, schneller
        cmp #2
        bcc *+7
        dec a
        STAL BOIV
        LDAL BOLV
        inc a
        STAL BOLV
        jsr bo_wall
        lda #0
        STAL BOST
@r:     rts
@pad:   LDAL BOVY
        bmi @r
        LDAL BOY
        cmp #105
        bcc @r
        cmp #112
        bcs @lost
        LDAL BOX
        clc
        adc #4
        CMPL BOP
        bcc @r2
        LDAL BOP
        clc
        adc #28
        CMPL BOX
        bcc @r2
        beq @r2
        lda #$FFFD              ; getroffen: hoch, Richtung nach Trefferstelle
        STAL BOVY
        LDAL BOX
        clc
        adc #2
        sec
        SBCL BOP
        cmp #9
        bcs @m
        lda #$FFFD
        bra @sx
@m:     cmp #19
        bcc @r2
        lda #3
@sx:    STAL BOVX
@r2:    rts
@lost:  LDAL BOY
        cmp #118
        bcc @r2
        LDAL BOL
        dec a
        STAL BOL
        bne @again
        lda #3
        STAL BOST
        rts
@again: lda #0
        STAL BOST
        jmp bo_ball
bo_tick:
        lda WIN
        cmp #BOKIND
        beq @top
        LDAL BOST               ; nicht vorn: Pause
        cmp #1
        bne @r
        lda #2
        STAL BOST
@r:     rts
@top:   lda VTON
        ora SHUT
        ora MENU
        bne @r
        lda #BOKIND             ; Schlaeger folgt der Maus (wenn sie sich bewegt hat)
        jsr yC_find
        bcc @nm
        lda MX
        CMPL BOC
        beq @nm
        STAL BOC
        sec
        ldy #2
        sbc (PB),y
        sec
        sbc #8+14
        bpl *+5
        lda #0
        cmp #133
        bcc *+5
        lda #132
        STAL BOP
        LDAL BOST
        cmp #1
        beq @nm
        cmp #3
        beq @nm
        jsr bo_ball             ; (Kugel liegt auf dem Schlaeger)
        CALL redraw_win
@nm:    LDAL BOST
        cmp #1
        bne @r
        jsr dx_tick
        pha
        sec
        SBCL BOT
        tax
        pla
        txa
        CMPL BOIV
        bcc @r
        STAL BOT
        jsr bo_step
        CALL redraw_win
        rts
bo_key: jsr u12_esc
        bcc *+3
        rts
        lda KEYC
        and #$00FF
        cmp #' '
        bne @k1
        LDAL BOST
        cmp #3
        bne @sp
        jsr bo_new
        bra @rd
@sp:    cmp #1
        beq @pa
        lda #1
        bra @ss
@pa:    lda #2
@ss:    STAL BOST
        jsr dx_tick
        STAL BOT
        bra @rd
@k1:    cmp #$08
        bne @k2
        LDAL BOP
        sec
        sbc #10
        bpl @sp2
        lda #0
        bra @sp2
@k2:    cmp #$15
        bne @k3
        LDAL BOP
        clc
        adc #10
        cmp #133
        bcc @sp2
        lda #132
@sp2:   STAL BOP
        LDAL BOST
        cmp #1
        beq @rd
        cmp #3
        beq @rd
        jsr bo_ball
        bra @rd
@k3:    and #$00DF
        cmp #'N'
        bne @r
        jsr bo_new
@rd:    CALL redraw_win
@r:     rts
bo_click:
        rts
bo_draw:
        lda #BO_W
        ldx #BO_H
        jsr yC_bg
        lda #BO_X
        sta RX
        lda #BO_Y
        sta RY
        lda #160
        sta RW
        lda #118
        sta RH
        lda #BLACK
        jsr yC_fill
        lda #0
        STAL BOK
@b:     LDAL BOK
        asl
        tax
        LDALX BOB
        beq @nb
        LDAL BOK
        ldx #10
        CALL gdiv
        pha
        lda GMR
        asl
        asl
        asl
        asl
        clc
        adc #BO_X
        sta RX
        lda 1,s
        asl
        asl
        asl
        clc
        adc #BO_Y+8
        sta RY
        lda #15
        sta RW
        lda #7
        sta RH
        pla
        tax
        LDALX bo_rc
        and #$00FF
        jsr yC_fill
@nb:    LDAL BOK
        inc a
        STAL BOK
        cmp #50
        bcc @b
        LDAL BOP
        clc
        adc #BO_X
        sta RX
        lda #BO_Y+108
        sta RY
        lda #28
        sta RW
        lda #4
        sta RH
        lda #WHITE
        jsr yC_fill
        LDAL BOX
        clc
        adc #BO_X
        sta RX
        LDAL BOY
        clc
        adc #BO_Y
        sta RY
        lda #4
        sta RW
        sta RH
        lda #YELLOW
        jsr yC_fill
        lda #WX+8
        sta SX
        lda #BO_Y+122
        sta SY
        jsr uC_clr
        lda #sn_p
        ldx #sn_p_en
        jsr uC_sl
        LDAL BOSC
        ldx #1
        jsr uC_num
        lda #bo_l
        ldx #bo_l_en
        jsr uC_sl
        LDAL BOL
        ldx #1
        jsr uC_num
        lda #' '
        jsr uC_ch
        lda #' '
        jsr uC_ch
        LDAL BOST
        asl
        tax
        LDALX bo_std
        pha
        LDALX bo_ste
        tax
        pla
        jsr uC_sl
        lda #BLACK
        CALL setcolor
        jmp uC_draw
bo_std: .addr bo_s0, bo_s1, bo_s2, bo_s3
bo_ste: .addr bo_s0_en, bo_s1_en, bo_s2_en, bo_s3_en
xf_ui_bo:
        jsr bo_open
        rtl

; ================================================================
; 2.4.12: Umrechner (Art 83, CUW = 0). Eine Zahl (bis 9999,99; fuer Temperatur auch
; negativ) eintippen - zwoelf Umrechnungen stehen sofort da. Tasten: Ziffern,
; Komma oder Punkt, - Vorzeichen, Ruecktaste, C loescht.
; Gerechnet wird in Hundertsteln: Ergebnis = (Ganze * F + Hundertstel * F / 100) / 100,
; F = Faktor * 10000.
; ================================================================
VQW:    .word 1                 ; Ganze
VQF:    .word 0                 ; Hundertstel
VQDP:   .word 0                 ; 0 kein Komma, 1 Komma, 2 eine Stelle, 3 zwei
VQNG:   .word 0
VQP:    .res 4                  ; 32-Bit-Rechenwert
VQR:    .word 0
VQD:    .word 0
VQS:    .word 0                 ; Vorzeichen des Ergebnisses
VQI:    .word 0
VQC:    .word 0
uw_fac: .word 6214, 16093, 32808, 3048, 3937, 25400, 22046, 4536, 2642, 37854
uw_ln:  .addr uw_l0, uw_l1, uw_l2, uw_l3, uw_l4, uw_l5, uw_l6, uw_l7, uw_l8, uw_l9, uw_l10, uw_l11
uw_lne: .addr uw_l0_en, uw_l1_en, uw_l2_en, uw_l3_en, uw_l4_en, uw_l5_en, uw_l6_en, uw_l7_en, uw_l8_en, uw_l9_en, uw_l10_en, uw_l11_en
uv_open:
        lda #0
        STAL CUW
        lda #UWKIND
        ldx #200
        ldy #172
        jmp yC_open
; VQP (32 Bit) / A -> VQP, Rest VQR
uw_div: STAL VQD
        lda #0
        STAL VQR
        ldx #32
@l:     LDAL VQP
        asl
        STAL VQP
        LDAL VQP+2
        rol
        STAL VQP+2
        LDAL VQR
        rol
        STAL VQR
        CMPL VQD
        bcc @n
        SBCL VQD
        STAL VQR
        LDAL VQP
        ora #1
        STAL VQP
@n:     dex
        bne @l
        rts
; VQP als Zahl mit zwei Nachkommastellen in den Text (Vorzeichen VQS)
uw_fmt: LDAL VQS
        beq @p
        LDAL VQP
        ORAL VQP+2
        beq @p
        lda #'-'
        jsr uC_ch
@p:     lda #0
        STAL VQC
@d:     lda #10
        jsr uw_div
        LDAL VQR
        pha
        LDAL VQC
        inc a
        STAL VQC
        cmp #3
        bcc @d
        LDAL VQP
        ORAL VQP+2
        bne @d
@o:     pla
        clc
        adc #'0'
        jsr uC_ch
        LDAL VQC
        dec a
        STAL VQC
        beq @r
        cmp #2
        bne @o
        lda #','
        jsr uC_ch
        bra @o
@r:     rts
; Eingabe als Hundertstel -> VQP
uw_val: LDAL VQW
        STAL DXZA
        lda #100
        STAL DXZB
        jsr dx_mul
        LDAL DXZP
        clc
        ADCL VQF
        STAL VQP
        LDAL DXZP+2
        adc #0
        STAL VQP+2
        rts
; Zeile VQI ausrechnen -> VQP, VQS
uw_calc:
        lda #0
        STAL VQS
        LDAL VQI
        cmp #10
        bcs @temp
        asl
        tax
        LDALX uw_fac
        STAL VQC
        LDAL VQF                ; Hundertstel * F / 100
        STAL DXZA
        LDAL VQC
        STAL DXZB
        jsr dx_mul
        LDAL DXZP
        STAL VQP
        LDAL DXZP+2
        STAL VQP+2
        lda #100
        jsr uw_div
        LDAL VQW                ; + Ganze * F
        STAL DXZA
        LDAL VQC
        STAL DXZB
        jsr dx_mul
        LDAL VQP
        clc
        ADCL DXZP
        STAL VQP
        LDAL VQP+2
        ADCL DXZP+2
        STAL VQP+2
        LDAL VQP                ; runden, / 100
        clc
        adc #50
        STAL VQP
        LDAL VQP+2
        adc #0
        STAL VQP+2
        lda #100
        jmp uw_div
@temp:  bne @fc
        jsr uw_val              ; Grad C in Grad F: * 9 / 5 + 32
        jsr uw_x9
        lda #5
        jsr uw_div
        LDAL VQNG
        bne @cn
@add:   LDAL VQP
        clc
        adc #3200
        STAL VQP
        LDAL VQP+2
        adc #0
        STAL VQP+2
        rts
@cn:    LDAL VQP+2              ; 3200 - m
        bne @big
        LDAL VQP
        cmp #3201
        bcs @big
        lda #3200
        sec
        SBCL VQP
        STAL VQP
        rts
@big:   lda #1
        STAL VQS
@sub:   LDAL VQP
        sec
        sbc #3200
        STAL VQP
        LDAL VQP+2
        sbc #0
        STAL VQP+2
        rts
@fc:    jsr uw_val              ; Grad F in Grad C: (x - 32) * 5 / 9
        LDAL VQNG
        beq @fp
        lda #1
        STAL VQS
        jsr @add
        bra @x5
@fp:    LDAL VQP+2
        bne @fb
        LDAL VQP
        cmp #3200
        bcs @fb
        lda #1
        STAL VQS
        lda #3200
        sec
        SBCL VQP
        STAL VQP
        bra @x5
@fb:    jsr @sub
@x5:    LDAL VQP                ; * 5
        STAL DXZP
        LDAL VQP+2
        STAL DXZP+2
        LDAL VQP
        asl
        STAL VQP
        LDAL VQP+2
        rol
        STAL VQP+2
        LDAL VQP
        asl
        STAL VQP
        LDAL VQP+2
        rol
        STAL VQP+2
        LDAL VQP
        clc
        ADCL DXZP
        STAL VQP
        LDAL VQP+2
        ADCL DXZP+2
        STAL VQP+2
        LDAL VQP
        clc
        adc #4
        STAL VQP
        LDAL VQP+2
        adc #0
        STAL VQP+2
        lda #9
        jmp uw_div
; VQP * 9
uw_x9:  LDAL VQP
        STAL DXZP
        LDAL VQP+2
        STAL DXZP+2
        ldx #3
@s:     LDAL VQP
        asl
        STAL VQP
        LDAL VQP+2
        rol
        STAL VQP+2
        dex
        bne @s
        LDAL VQP
        clc
        ADCL DXZP
        STAL VQP
        LDAL VQP+2
        ADCL DXZP+2
        STAL VQP+2
        rts
uv_key: jsr u12_esc
        bcc *+3
        rts
        lda KEYC
        and #$00FF
        cmp #'0'
        bcs *+5
        jmp @n1
        cmp #'9'+1
        bcc *+5
        jmp @n1
        sec
        sbc #'0'
        STAL VQC
        LDAL VQDP
        bne @dec
        LDAL VQW
        cmp #1000
        bcc *+5
        jmp @r
        STAL DXZA
        lda #10
        STAL DXZB
        jsr dx_mul
        LDAL DXZP
        clc
        ADCL VQC
        STAL VQW
        brl @rd
@dec:   cmp #1
        bne @d2
        LDAL VQC
        STAL DXZA
        lda #10
        STAL DXZB
        jsr dx_mul
        LDAL DXZP
        STAL VQF
        lda #2
        STAL VQDP
        brl @rd
@d2:    cmp #2
        beq *+5
        jmp @r
        LDAL VQF
        clc
        ADCL VQC
        STAL VQF
        lda #3
        STAL VQDP
        brl @rd
@n1:    cmp #','
        beq @cm
        cmp #'.'
        bne @n2
@cm:    LDAL VQDP
        beq *+5
        jmp @r
        lda #1
        STAL VQDP
        brl @rd
@n2:    cmp #'-'
        bne @n3
        LDAL VQNG
        eor #1
        STAL VQNG
        brl @rd
@n3:    cmp #$7F
        beq @bs
        cmp #$08
        bne @n4
@bs:    LDAL VQDP
        beq @bw
        dec a
        STAL VQDP
        cmp #2
        bne @b1
        LDAL VQF                ; zweite Stelle weg
        STAL DXZP
        lda #0
        STAL DXZP+2
        lda #10
        STAL DXZD
        jsr dx_div
        STAL DXZA
        lda #10
        STAL DXZB
        jsr dx_mul
        LDAL DXZP
        STAL VQF
        bra @rd
@b1:    lda #0
        STAL VQF
        bra @rd
@bw:    LDAL VQW
        STAL DXZP
        lda #0
        STAL DXZP+2
        lda #10
        STAL DXZD
        jsr dx_div
        STAL VQW
        bra @rd
@n4:    and #$00DF
        cmp #'C'
        bne @r
        lda #0
        STAL VQW
        STAL VQF
        STAL VQDP
        STAL VQNG
@rd:    CALL redraw_win
@r:     rts
uv_draw:
        lda #200
        ldx #172
        jsr yC_bg
        lda #WX+8
        sta RX
        lda #WY+18
        sta RY
        lda #184
        sta RW
        lda #13
        sta RH
        lda #WHITE
        jsr yC_fill
        lda #WX+12
        sta SX
        lda #WY+21
        sta SY
        jsr uC_clr
        LDAL VQNG
        beq @pv
        lda #'-'
        jsr uC_ch
@pv:    LDAL VQW
        ldx #1
        jsr uC_num
        LDAL VQDP
        beq @dr
        lda #','
        jsr uC_ch
        LDAL VQDP
        cmp #2
        bcc @dr
        beq @one
        LDAL VQF
        ldx #2
        jsr uC_num
        bra @dr
@one:   LDAL VQF
        STAL DXZP
        lda #0
        STAL DXZP+2
        lda #10
        STAL DXZD
        jsr dx_div
        ldx #1
        jsr uC_num
@dr:    lda #'_'
        jsr uC_ch
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        lda #0
        STAL VQI
@l:     lda #WX+10
        sta SX
        LDAL VQI
        ldx #10
        CALL gmul
        clc
        adc #WY+36
        sta SY
        jsr uC_clr
        LDAL VQI
        asl
        tax
        LDALX uw_ln
        pha
        LDALX uw_lne
        tax
        pla
        jsr uC_sl
        lda #BLACK
        CALL setcolor
        jsr uC_draw
        lda #WX+134
        sta SX
        jsr uC_clr
        jsr uw_calc
        jsr uw_fmt
        lda #NAVY
        CALL setcolor
        jsr uC_draw
        LDAL VQI
        inc a
        STAL VQI
        cmp #12
        bcs *+5
        jmp @l
        lda #WX+10
        sta SX
        lda #WY+158
        sta SY
        jsr uC_clr
        lda #uw_hlp
        ldx #uw_hlp_en
        jsr uC_sl
        lda #DKGRAY
        CALL setcolor
        jmp uC_draw
xf_ui_uv:
        jsr uv_open
        rtl

; ================================================================
; 2.4.12: Adressbuch (Art 82). Bis zu 24 Eintraege mit Name, Telefon, E-Mail in
; *:System:ADRESSEN.DAT. Pfeile oder Klick waehlen; N neu, Return bearbeiten
; (Tab = naechstes Feld, Return = fertig), Entf zweimal = loeschen.
; Eintrag: 80 Bytes - Name (Laenge + 25), Telefon ab 26 (Laenge + 21), E-Mail ab 48 (Laenge + 31).
; ================================================================
ABKIND = 82
AB_W   = 240
AB_H   = 160
AB_MAX = 48                     ; 2.4.12: 48 statt 24 Eintraege
ABN:    .word 0
ABD:    .res AB_MAX*80
ABL:    .word 0                 ; geladen
ABS:    .word 0                 ; gewaehlt
ABE:    .word 0                 ; 1 = wird bearbeitet
ABF:    .word 0                 ; Feld 0..2
ABDL:   .word 0                 ; 1 = Entf einmal gedrueckt
ABI:    .word 0
ABO:    .word 0
ABT:    .word 0
ABT2:   .word 0
ABVT:   .word 0
ab_fo:  .word 0, 26, 48
ab_fm:  .word 25, 21, 31
ab_ft:  .addr ab_f0, ab_f1, ab_f2
ab_fte: .addr ab_f0_en, ab_f1_en, ab_f2_en
abpath: .word 21
        .byte "*:System:ADRESSEN.DAT"
ab_set: lda #abpath
        STAL CFP
        lda #ABN
        STAL CFB
        lda #AB_MAX*80+2
        STAL CFL
        rts
ab_load:
        LDAL ABL
        beq *+3
        rts
        lda #1
        STAL ABL
        jsr ab_set
        jsr cf_load
        LDAL ABN
        cmp #AB_MAX+1
        bcc @r
        lda #0
        STAL ABN
@r:     rts
ab_save:
        jsr ab_set
        jmp cf_save
ab_open:
        jsr ab_load
        lda #0
        STAL ABE
        STAL ABDL
        lda #ABKIND
        ldx #AB_W
        ldy #AB_H
        jmp yC_open
; X = Anfang von Feld ABF des Eintrags A
ab_ptr: ldx #80
        CALL gmul
        STAL ABO
        LDAL ABF
        asl
        tax
        LDALX ab_fo
        clc
        ADCL ABO
        tax
        rts
; Feld (X = Anfang) an den Text haengen
ab_app: LDALX ABD
        and #$00FF
        STAL ABT
@l:     LDAL ABT
        beq @r
        inx
        phx
        LDALX ABD
        jsr uC_ch
        plx
        LDAL ABT
        dec a
        STAL ABT
        bra @l
@r:     rts
ab_key: lda KEYC
        and #$00FF
        STAL ABI
        LDAL ABE
        beq *+5
        jmp @edit
        jsr u12_esc
        bcc *+3
        rts
        LDAL ABI
        cmp #$7F
        bne *+5
        jmp @del
        pha
        lda #0
        STAL ABDL
        pla
        cmp #$0B
        bne @k1
        LDAL ABS
        bne *+5
        jmp @r0
        dec a
        STAL ABS
        jmp @rd
@k1:    cmp #$0A
        bne @k2
        LDAL ABS
        inc a
        CMPL ABN
        bcc *+5
        jmp @r0
        STAL ABS
        jmp @rd
@k2:    cmp #$0D
        bne @k3
        LDAL ABN
        beq @r0
        bra @ed
@k3:    and #$00DF
        cmp #'M'                ; 2.4.12: E-Mail an den Eintrag schreiben
        bne @k4
        LDAL ABN
        beq @r0
        LDAL ABS
        ldx #80
        CALL gmul
        tax
        LDALX ABD+48
        and #$00FF
        beq @r0
        lda #3
        STAL MRGO
        rts
@k4:    cmp #'N'
        bne @r0
        LDAL ABN
        cmp #AB_MAX
        bcs @r0
        STAL ABS
        inc a
        STAL ABN
        LDAL ABS                ; leeren
        ldx #80
        CALL gmul
        tax
        ldy #40
        lda #0
@z:     STALX ABD
        inx
        inx
        dey
        bne @z
@ed:    lda #1
        STAL ABE
        lda #0
        STAL ABF
        jmp @rd
@r0:    rts
@del:   LDAL ABN
        beq @r0
        LDAL ABDL
        bne @d2
        lda #1
        STAL ABDL
        jmp @rd
@d2:    lda #0
        STAL ABDL
        LDAL ABS                ; die folgenden nachruecken
        ldx #80
        CALL gmul
        tax
@mv:    cpx #(AB_MAX-1)*80
        bcs @me
        LDALX ABD+80
        STALX ABD
        inx
        inx
        bra @mv
@me:    LDAL ABN
        dec a
        STAL ABN
        CMPL ABS
        beq *+4
        bcs @sv
        LDAL ABS
        beq @sv
        dec a
        STAL ABS
@sv:    jsr ab_save
        jmp @rd
@edit:  LDAL ABI
        cmp #$1B
        bne *+5
        jmp @done
        cmp #$0D                ; Return: naechstes Feld, nach dem letzten fertig
        bne @e0
        LDAL ABF
        cmp #2
        bcc *+5
        jmp @done
        inc a
        STAL ABF
        jmp @rd
@e0:    cmp #$0A                ; Pfeile: Feld wechseln
        bne @e0b
        LDAL ABF
        inc a
        cmp #3
        bcc *+5
        lda #0
        STAL ABF
        jmp @rd
@e0b:   cmp #$0B
        bne @e1
        LDAL ABF
        bne *+5
        lda #3
        dec a
        STAL ABF
        jmp @rd
@e1:    cmp #$7F
        beq @bs
        cmp #$08
        bne @e2
@bs:    LDAL ABS
        jsr ab_ptr
        LDALX ABD
        and #$00FF
        beq @r
        sep #$20
        dec a
        STALX ABD
        rep #$20
        bra @rd
@e2:    cmp #$20
        bcc @r
        LDAL ABS
        jsr ab_ptr
        LDAL ABF
        asl
        tay
        LDALX ABD
        and #$00FF
        STAL ABT
        phx
        tyx
        LDALX ab_fm
        plx
        CMPL ABT
        bcc @r
        beq @r
        sep #$20
        LDAL ABT
        inc a
        STALX ABD
        rep #$20
        txa
        clc
        ADCL ABT
        tax
        sep #$20
        LDAL ABI
        STALX ABD+1
        rep #$20
        bra @rd
@done:  lda #0
        STAL ABE
        jsr ab_save
@rd:    CALL redraw_win
@r:     rts
ab_click:
        LDAL ABE
        bne @r
        lda #0
        STAL ABI
@l:     LDAL ABI
        CMPL ABN
        bcs @r
        jsr ab_row
        CALL inrect
        bcs @hit
        LDAL ABI
        inc a
        STAL ABI
        cmp #12
        bcc @l
@r:     rts
@hit:   LDAL ABI
        clc
        ADCL ABTOP
        STAL ABS
        lda #0
        STAL ABDL
        CALL redraw_win
        rts
; Zeile ABI der Liste -> RX..RH
ab_row: lda #WX+9
        sta RX
        LDAL ABI
        ldx #10
        CALL gmul
        clc
        adc #WY+19
        sta RY
        lda #88
        sta RW
        lda #10
        sta RH
        rts
ab_draw:
        lda #AB_W
        ldx #AB_H
        jsr yC_bg
        lda #WX+8
        sta RX
        lda #WY+18
        sta RY
        lda #90
        sta RW
        lda #122
        sta RH
        lda #WHITE
        jsr yC_fill
        LDAL ABS                ; Ausschnitt: gewaehlte Zeile sichtbar (12 Zeilen)
        sec
        sbc #11
        bpl *+5
        lda #0
        STAL ABTOP
        LDAL ABF                ; (das Feld, das gerade bearbeitet wird, bleibt)
        STAL ABVT
        lda #0
        STAL ABI
@l:     LDAL ABI
        clc
        ADCL ABTOP
        CMPL ABN
        bcs @det
        STAL ABT2
        jsr ab_row
        LDAL ABT2
        CMPL ABS
        bne @ns
        lda #NAVY
        jsr yC_fill
@ns:    lda RX
        clc
        adc #2
        sta SX
        lda RY
        inc a
        sta SY
        jsr uC_clr
        lda #0
        STAL ABF
        LDAL ABT2
        jsr ab_ptr
        jsr ab_app
        LDAL ABT2
        CMPL ABS
        bne @bk
        lda #WHITE
        bra @co
@bk:    lda #BLACK
@co:    CALL setcolor
        jsr uC_draw
        LDAL ABI
        inc a
        STAL ABI
        cmp #12
        bcc @l
@det:   LDAL ABVT
        STAL ABF
        LDAL ABN                ; rechts: der gewaehlte Eintrag
        bne @some
        lda #WX+106
        sta SX
        lda #WY+22
        sta SY
        jsr uC_clr
        lda #ab_none
        ldx #ab_none_en
        jsr uC_sl
        lda #DKGRAY
        CALL setcolor
        jsr uC_draw
        jmp @help
@some:  LDAL ABF
        pha
        lda #0
        STAL ABI
@f:     lda #WX+106
        sta SX
        LDAL ABI
        ldx #26
        CALL gmul
        clc
        adc #WY+20
        sta SY
        pha
        jsr uC_clr
        LDAL ABI
        asl
        tax
        LDALX ab_ft
        pha
        LDALX ab_fte
        tax
        pla
        jsr uC_sl
        lda #DKGRAY
        CALL setcolor
        jsr uC_draw
        lda #WX+106
        sta SX
        pla
        clc
        adc #10
        sta SY
        jsr uC_clr
        LDAL ABI
        STAL ABF
        LDAL ABS
        jsr ab_ptr
        jsr ab_app
        LDAL ABE
        beq @nc
        LDAL ABI
        cmp 1,s
        bne @nc
        lda #'_'
        jsr uC_ch
@nc:    lda #BLACK
        CALL setcolor
        jsr uC_draw
        LDAL ABI
        inc a
        STAL ABI
        cmp #3
        bcs *+5
        jmp @f
        pla
        STAL ABF
@help:  lda #WX+8
        sta SX
        lda #WY+145
        sta SY
        jsr uC_clr
        LDAL ABE
        beq @h1
        lda #ab_he
        ldx #ab_he_en
        bra @hs
@h1:    LDAL ABDL
        beq @h2
        lda #ab_hd
        ldx #ab_hd_en
        bra @hs
@h2:    lda #ab_hl
        ldx #ab_hl_en
@hs:    jsr uC_sl
        lda #BLACK
        CALL setcolor
        jmp uC_draw
ABTOP:  .word 0
xf_ui_ab:
        jsr ab_open
        rtl
