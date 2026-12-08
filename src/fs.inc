; ================================================================
; GS/OS95 2.1.80: Dateien suchen (Fensterart 52, Bank X7)
; Startmenue > Programme > Zubehoer > Suchen, oder Apfel-F.
; Sucht Namen, die den eingegebenen Text enthalten (Gross/klein egal), auf
; allen Datentraegern ausser 5,25-Zoll-Disketten, bis 8 Ordner tief.
; Return sucht (bzw. oeffnet den markierten Treffer: dessen Ordner),
; Pfeile waehlen, Esc bricht die Suche ab bzw. schliesst das Fenster.
; ================================================================
FSKIND  = 52
FS_W    = 308
FS_H    = 178
FS_RW   = 10
FS_VIS  = 12                    ; sichtbare Treffer
FS_MAX  = 40                    ; Treffer hoechstens
FS_PL   = 66                    ; Bytes je Treffer (GS/OS-String bis 64)
FS_DEEP = 8

xf_fs_open:
        lda #FSKIND
        ldx #FS_W
        ldy #FS_H
        JSLF xf_x6open
        CALL redraw_win
        rtl

; Weiterleitung der Fensterarten ab 52 (x5.s)
xf_x7w_draw:
        lda WIN                 ; ab 53: Bank X8
        cmp #53
        bcc *+7
        JSLF xf_x8w_draw
        rtl
        jsr fs_draw
        rtl
xf_x7w_click:
        lda WIN                 ; ab 53: Bank X8
        cmp #53
        bcc *+7
        JSLF xf_x8w_click
        rtl
        jsr fs_click
        rtl
xf_x7w_key:
        lda WIN                 ; ab 53: Bank X8
        cmp #53
        bcc *+7
        JSLF xf_x8w_key
        rtl
        jsr fs_key
        rtl
xf_x7w_title:
        lda WIN
        cmp #53
        bcc *+7
        JSLF xf_x8w_title
        rtl
        jsr t7_clr
        lda #fs_ttl
        ldx #fs_ttl_en
        jsr t7_sl
        jsr t7_draw
        rtl

; ---------- Zeichnen ----------
fs_draw:
        lda #WX+2
        sta RX
        lda #WY+14
        sta RY
        lda #FS_W-4
        sta RW
        lda #FS_H-16
        sta RH
        lda #WHITE
        jsr x7_fill
        jsr t7_clr              ; Eingabezeile
        lda #fs_tq
        ldx #fs_tq_en
        jsr t7_sl
        ldx #0
@q:     txa
        CMPL FSQN
        bcs @qe
        LDALX FSQ
        jsr t7_ch
        inx
        bra @q
@qe:    lda #'_'
        jsr t7_ch
        lda #WY+17
        jsr fs_line
        jsr t7_clr              ; Zustand
        LDAL FSST
        asl
        tax
        LDALX fs_stt
        pha
        LDALX fs_stte
        tax
        pla
        jsr t7_sl
        LDAL FSST
        cmp #2
        bcc @sd
        LDAL FSN
        jsr t7_num
@sd:    lda #WY+29
        jsr fs_line
        lda #0                  ; Treffer
        STAL FSI
@l:     LDAL FSI
        cmp #FS_VIS
        bcs @f
        clc
        ADCL FSTOP
        CMPL FSN
        bcs @f
        pha
        jsr t7_clr
        pla
        pha
        jsr fs_ent
        pla
        CMPL FSSEL
        bne @n
        LDAL FSI                ; markiert: blau hinterlegen
        ldx #FS_RW
        CALL gmul
        clc
        adc #WY+42
        sta RY
        lda #WX+4
        sta RX
        lda #FS_W-8
        sta RW
        lda #FS_RW
        sta RH
        lda #NAVY
        jsr x7_fill
        lda #WHITE
        bra @c
@n:     lda #BLACK
@c:     pha
        LDAL FSI
        ldx #FS_RW
        CALL gmul
        clc
        adc #WY+43
        sta SY
        lda #WX+6
        sta SX
        pla
        CALL setcolor
        jsr t7_draw
        INCL FSI
        bra @l
@f:     jsr t7_clr              ; Fusszeile
        lda #fs_tfoot
        ldx #fs_tfoot_en
        jsr t7_sl
        lda #WX+6
        sta SX
        lda #WY+FS_H-12
        sta SY
        lda #DKGRAY
        CALL setcolor
        jmp t7_draw
fs_line:
        sta SY
        lda #WX+6
        sta SX
        lda #BLACK
        CALL setcolor
        jmp t7_draw

; Treffer A als Text (Ende des Pfads, wenn er zu lang ist) nach T7
fs_ent: jsr fs_addr             ; X = Versatz in FSR
        txa
        STAL FST
        LDALX FSR
        STAL FSL
        sec
        sbc #50
        bcc @a
        clc
        ADCL FST
        STAL FST
        lda #'.'
        jsr t7_ch
        jsr t7_ch
        lda #50
        STAL FSL
@a:     ldy #0
@c:     tya
        CMPL FSL
        bcs @r
        phy
        tya
        clc
        ADCL FST
        tax
        LDALX FSR+2
        jsr t7_ch
        ply
        iny
        bra @c
@r:     rts
fs_addr:
        ldx #FS_PL
        CALL gmul
        tax
        rts

; ---------- Tasten ----------
fs_key: lda EVREC+2
        and #$007F
        cmp #$1B
        bne @1
        CALL close_win
        CALL redraw_all
        rts
@1:     cmp #$0D
        bne @2
        LDAL FSCHG              ; Text geaendert oder keine Treffer: suchen
        bne @go
        LDAL FSN
        beq @go
        jmp fs_openhit
@go:    jsr fs_search
        jmp @rd
@2:     cmp #$0A
        bne @3
        LDAL FSSEL
        inc a
        CMPL FSN
        bcc *+5
        jmp @rd
        STAL FSSEL
        bra @sc
@3:     cmp #$0B
        bne @4
        LDAL FSSEL
        beq @rd
        dec a
        STAL FSSEL
        bra @sc
@4:     cmp #$08                ; Loeschen
        beq @del
        cmp #$7F
        bne @5
@del:   LDAL FSQN
        beq @rd
        dec a
        STAL FSQN
        bra @chg
@5:     cmp #' '
        bcc @rd
        LDAL FSQN
        cmp #24
        bcs @rd
        tax
        lda EVREC+2
        sep #$20
        STALX FSQ
        rep #$20
        INCL FSQN
@chg:   lda #1
        STAL FSCHG
        bra @rd
@sc:    LDAL FSSEL              ; Markierung sichtbar halten
        CMPL FSTOP
        bcs @s1
        STAL FSTOP
        bra @rd
@s1:    sec
        SBCL FSTOP
        cmp #FS_VIS
        bcc @rd
        LDAL FSSEL
        sec
        sbc #FS_VIS-1
        STAL FSTOP
@rd:    CALL redraw_win
        rts

fs_click:
        lda MY                  ; Zeile unter dem Zeiger
        sec
        sbc DYO
        sec
        sbc #WY+42
        bcc @r
        ldx #FS_RW
        CALL gdiv
        lda GMC
        cmp #FS_VIS
        bcs @r
        clc
        ADCL FSTOP
        CMPL FSN
        bcs @r
        CMPL FSSEL
        beq @o                  ; zweiter Klick: oeffnen
        STAL FSSEL
        CALL redraw_win
@r:     rts
@o:     jmp fs_openhit

; markierten Treffer oeffnen: Ordner (bzw. Ordner, in dem die Datei liegt)
fs_openhit:
        LDAL FSSEL
        jsr fs_addr
        txa
        STAL FST
        LDALX FSR               ; Pfad nach runpath (Hauptbank)
        sta runpath
        ldy #0
@c:     tya
        cmp runpath
        bcs @t
        clc
        ADCL FST
        tax
        LDALX FSR+2
        sep #$20
        sta runpath+2,y
        rep #$20
        iny
        bra @c
@t:     LDAL FSSEL              ; Art des Treffers
        asl
        tax
        LDALX FSTY
        cmp #$000F
        beq @o
        ldx runpath             ; Datei: letzten Namen abschneiden
@b:     dex
        beq @o
        lda runpath+2,x
        and #$00FF
        cmp #':'
        bne @b
        stx runpath
@o:     lda #$000F
        sta runent
        stz runent+2
        CALL close_win
        lda #runent
        JSLF xf_path_open
        CALL redraw_all
        rts

; ---------- Suche ----------
fs_search:
        lda #0
        STAL FSN
        STAL FSSEL
        STAL FSTOP
        STAL FSCHG
        LDAL FSQN
        bne *+3
        rts
        lda #0                  ; '#' am Anfang: im Inhalt von Textdateien suchen
        STAL FSCM
        STAL FSQO
        LDAL FSQ
        and #$00FF
        cmp #'#'
        bne @nc
        lda #1
        STAL FSCM
        STAL FSQO
@nc:    lda #1
        STAL FSST
        CALL redraw_win
        lda #1
        STAL FSDEV
@dev:   LDAL FSDEV              ; DInfo: Blockgeraet, keine 5,25-Zoll-Diskette
        STAL FSDI+2
        lda #8
        STAL FSDI
        lda #FSNB
        STAL FSDI+4
        jsr lg_bank
        STAL FSDI+6
        lda #36
        STAL FSNB
        lda #$202C
        ldx #FSDI
        jsr rd_gsos
        bcc *+5
        jmp @done
        LDAL FSDI+8
        and #$0080
        beq @nx
        LDAL FSDI+20
        beq @nx                 ; $0000: 5,25 Zoll
        lda #2                  ; Volume: Name
        STAL FSVP
        lda #FSNB+2
        STAL FSVP+2
        lda #FSP-2              ; Ergebnis direkt in den Pfadpuffer
        STAL FSVP+6
        jsr lg_bank
        STAL FSVP+4
        STAL FSVP+8
        lda #68
        STAL FSP-2
        lda #$2008
        ldx #FSVP
        jsr rd_gsos
        bcs @nx
        jsr fs_colon
        jsr fs_walk
        bcs @ab
@nx:    INCL FSDEV
        LDAL FSDEV
        cmp #64
        bcs @done
        LDAL FSN
        cmp #FS_MAX
        bcs @done
        jmp @dev
@ab:    lda #3
        STAL FSST
        rts
@done:  lda #2
        STAL FSST
        rts

; Baum ab FSP (Laenge FSP) durchsuchen. C=1: abgebrochen (Esc)
fs_walk:
        lda #0
        STAL FSD
@open:  lda #2                  ; Ordner FSP oeffnen
        STAL FSOP
        lda #FSP
        STAL FSOP+4
        jsr lg_bank
        STAL FSOP+6
        lda #$2010
        ldx #FSOP
        jsr rd_gsos
        bcc @o
        LDAL FSD
        bne @up0
        clc
        rts
@up0:   jmp @strip
@o:     LDAL FSD                ; Ref. und Pfadlaenge merken
        asl
        tax
        LDAL FSOP+2
        STALX FSRS
        LDAL FSP
        STALX FSLS
@next:  LDAL FSN
        cmp #FS_MAX
        bcc @nk
        jmp @close              ; genug Treffer
@nk:    lda $E0C000             ; Esc: abbrechen
        bpl @ne
        and #$007F
        cmp #$1B
        bne @ne
        sta $E0C010
        jsr fs_closeall
        sec
        rts
@ne:    LDAL FSD
        asl
        tax
        LDALX FSRS
        STAL FSGE+2
        lda #7
        STAL FSGE
        lda #0
        STAL FSGE+4
        lda #1
        STAL FSGE+6             ; relativ: naechster Eintrag
        STAL FSGE+8
        lda #FSNM
        STAL FSGE+10
        jsr lg_bank
        STAL FSGE+12
        lda #36
        STAL FSNM
        lda #$201C
        ldx #FSGE
        jsr rd_gsos
        bcc *+5
        jmp @close
        LDAL FSP                ; ":" + Name anhaengen
        tax
        cpx #FS_PL-20
        bcc *+5
        jmp @next
        lda #':'
        sep #$20
        STALX FSP+2
        rep #$20
        inx
        ldy #0
@a:     tya
        CMPL FSNM+2
        bcs @ae
        phy
        phx
        tya
        tax
        LDALX FSNM+4
        plx
        sep #$20
        STALX FSP+2
        rep #$20
        ply
        inx
        iny
        bra @a
@ae:    txa
        STAL FSP
        jsr fs_match
        bcc @nm
        jsr fs_add
@nm:    LDAL FSGE+16            ; Ordner: hinein
        cmp #$000F
        bne @strip
        LDAL FSD
        cmp #FS_DEEP-1
        bcs @strip
        INCL FSD
        jmp @open
@strip: LDAL FSD                ; Pfad wieder auf den Ordner kuerzen
        asl
        tax
        LDALX FSLS
        STAL FSP
        jmp @next
@close: LDAL FSD
        asl
        tax
        LDALX FSRS
        STAL FSCL+2
        lda #1
        STAL FSCL
        lda #$2014
        ldx #FSCL
        jsr rd_gsos
        LDAL FSD
        bne @up
        clc
        rts
@up:    dec a
        STAL FSD
        bra @strip
fs_closeall:
        LDAL FSD
        asl
        tax
        LDALX FSRS
        STAL FSCL+2
        lda #1
        STAL FSCL
        lda #$2014
        ldx #FSCL
        jsr rd_gsos
        LDAL FSD
        beq @r
        dec a
        STAL FSD
        bra fs_closeall
@r:     rts

; FSP mit ':' beginnen lassen
fs_colon:
        LDAL FSP+2
        and #$00FF
        cmp #':'
        beq @r
        LDAL FSP
        tax
@m:     LDALX FSP+1             ; ein Zeichen nach rechts
        sep #$20
        STALX FSP+2
        rep #$20
        dex
        bne @m
        lda #':'
        sep #$20
        STAL FSP+2
        rep #$20
        INCL FSP
@r:     rts

; C=1 wenn der Name FSNM den Suchtext enthaelt
fs_match:
        LDAL FSCM               ; Inhaltssuche: nur Textdateien ($04, $B0)
        beq @nm
        LDAL FSGE+16
        cmp #$0004
        beq @tx
        cmp #$00B0
        beq @tx
        jmp fs_no
@tx:    jmp fs_cmatch
@nm:    LDAL FSNM+2             ; Name nach FSBUF
        STAL FSBN
        tax
        beq fs_no
@c:     dex
        LDALX FSNM+4
        sep #$20
        STALX FSBUF
        rep #$20
        cpx #0
        bne @c
; C=1 wenn FSBUF[0..FSBN) den Suchtext (FSQ ab FSQO) enthaelt
fs_bmatch:
        LDAL FSQN
        sec
        SBCL FSQO
        STAL FSQL
        beq fs_no
        LDAL FSBN
        sec
        SBCL FSQL
        bcc fs_no
        STAL FSL                ; letzte Startstelle
        lda #0
        STAL FST2
@s:     ldy #0
@c:     tya
        CMPL FSQL
        bcs fs_yes
        clc
        ADCL FSQO
        tax
        LDALX FSQ
        jsr fs_up
        STAL FSCH
        tya
        clc
        ADCL FST2
        tax
        LDALX FSBUF
        jsr fs_up
        CMPL FSCH
        bne @nx
        iny
        bra @c
@nx:    LDAL FST2
        inc a
        STAL FST2
        dec a
        CMPL FSL
        bcc @s
fs_no:  clc
        rts
fs_yes: sec
        rts
; Inhalt der Datei FSP durchsuchen (bis 64 KB, Stuecke zu 448 Bytes
; mit Ueberlappung). C=1 gefunden
fs_cmatch:
        lda #2
        STAL FSOP2
        lda #FSP
        STAL FSOP2+4
        jsr lg_bank
        STAL FSOP2+6
        lda #$2010
        ldx #FSOP2
        jsr rd_gsos
        bcs fs_no
        LDAL FSOP2+2
        STAL FSRD+2
        lda #0
        STAL FSBN
        STAL FSCK
@r:     LDAL FSBN               ; hinter die Reste lesen
        clc
        adc #FSBUF
        STAL FSRD+4
        jsr lg_bank
        STAL FSRD+6
        lda #448
        STAL FSRD+8
        lda #0
        STAL FSRD+10
        lda #4
        STAL FSRD
        lda #$2012
        ldx #FSRD
        jsr rd_gsos
        bcs @e
        LDAL FSRD+12
        beq @e
        clc
        ADCL FSBN
        STAL FSBN
        jsr fs_bmatch
        bcs @f
        LDAL FSQL               ; letzte Suchtextlaenge-1 Bytes nach vorn
        dec a
        STAL FST2
        LDAL FSBN
        sec
        SBCL FST2
        tax                     ; Quelle
        ldy #0
@m:     tya
        CMPL FST2
        bcs @md
        LDALX FSBUF
        phx
        tyx
        sep #$20
        STALX FSBUF
        rep #$20
        plx
        inx
        iny
        bra @m
@md:    LDAL FST2
        STAL FSBN
        INCL FSCK
        LDAL FSCK
        cmp #146                ; 146 * 448 = 64 KB
        bcs *+5
        jmp @r
@e:     jsr @cl
        clc
        rts
@f:     jsr @cl
        sec
        rts
@cl:    LDAL FSOP2+2
        STAL FSCL+2
        lda #1
        STAL FSCL
        lda #$2014
        ldx #FSCL
        jmp rd_gsos
fs_up:  and #$00FF
        cmp #'a'
        bcc @r
        cmp #'z'+1
        bcs @r
        and #$00DF
@r:     rts

; Treffer FSP (Art FSGE+16) aufnehmen
fs_add: LDAL FSN
        asl
        tax
        LDAL FSGE+16
        STALX FSTY
        LDAL FSN
        jsr fs_addr
        txa
        STAL FST
        LDAL FSP
        STALX FSR
        ldy #0
@c:     tya
        CMPL FSP
        bcs @e
        tyx
        LDALX FSP+2
        pha
        tya
        clc
        ADCL FST
        tax
        pla
        sep #$20
        STALX FSR+2
        rep #$20
        iny
        bra @c
@e:     INCL FSN
        rts

fs_stt:  .word fs_ts0, fs_ts1, fs_ts2, fs_ts3
fs_stte: .word fs_ts0_en, fs_ts1_en, fs_ts2_en, fs_ts3_en
FSQ:    .res 26
FSCM:   .res 2
FSQO:   .res 2
FSQL:   .res 2
FSBN:   .res 2
FSCK:   .res 2
FSOP2:  .res 8
FSRD:   .res 16
FSBUF:  .res 512
FSQN:   .res 2
FSCHG:  .res 2
FSST:   .res 2                  ; 0 bereit, 1 sucht, 2 fertig, 3 abgebrochen
FSN:    .res 2
FSSEL:  .res 2
FSTOP:  .res 2
FSI:    .res 2
FSL:    .res 2
FST:    .res 2
FSCH:   .res 2
FST2:   .res 2
FSDEV:  .res 2
FSD:    .res 2
FSDI:   .res 22
FSNB:   .res 40
FSVP:   .res 10
        .res 2                  ; Laenge des Ergebnispuffers (Volume)
FSP:    .res 2+FS_PL+40         ; aktueller Pfad (GS/OS-String)
FSOP:   .res 8
FSGE:   .res 18
FSCL:   .res 4
FSNM:   .res 40                 ; Ergebnispuffer GetDirEntry
FSRS:   .res 2*FS_DEEP
FSLS:   .res 2*FS_DEEP
FSTY:   .res 2*FS_MAX
FSR:    .res FS_PL*FS_MAX
