; ================================================================
; GS/OS95: RAM-Laufwerk sichern und wiederherstellen (Bank X7)
; RAM-Laufwerke (GS/OS-Kennung $000E, z. B. das der AppleSqueezer) verlieren
; beim Ausschalten ihren Inhalt. Ist die Einstellung an (NPREF+2045):
;  - Herunterfahren: Inhalt nach *:RAM.SICHERUNG kopieren. Die vorige
;    Sicherung wird erst zu RAM.SICHERUNG.ALT und nach Erfolg geloescht,
;    bei Fehler zurueckbenannt. Ein leeres RAM-Laufwerk wird nie gesichert
;    (sonst koennte eine gute Sicherung verloren gehen).
;  - Start: Ist das RAM-Laufwerk leer und gibt es eine Sicherung, wird sie
;    zurueckkopiert.
; Benutzt copy_tree/destroy_tree des Explorers (finder.s) mit Fortschritt.
; ================================================================
RDPREF = NPREF+2045

; Geraete-Manager: Taste A
xf_rd_toggle:
        jsr rd_ison             ; 2.1.80: Bit 1 = ausdruecklich gewaehlt,
        eor #1                  ; sonst gilt "an"
        ora #2
        sep #$20
        sta RDPREF
        rep #$20
        CALL save_prefs
        rtl
; A = 1 wenn an
xf_rd_on:
        jsr rd_ison
        rtl
rd_ison:
        lda RDPREF
        and #$0003
        cmp #2
        bcs @e
        lda #1                  ; nie gewaehlt: an
        rts
@e:     and #$0001
        rts

; Herunterfahren (quit_click) und Taste S im Geraete-Manager
xf_rd_save:
        jsr rd_ison
        bne *+3
        rtl
xf_rd_savenow:
        JSLF xf_bk_save         ; 2.1.80: blockweise auf ein SD-Abbild (bk.inc)?
        bcc *+3
        rtl
        jsr rd_find             ; srcpath = RAM-Laufwerk
        bcs *+3
        rtl
        jsr rd_empty
        bcc *+3
        rtl                     ; leer: nichts sichern
        jsr rd_room             ; Platz auf dem Startlaufwerk?
        bcs *+3
        rtl
        ; 2.1.80: Abgleich statt Vollkopie. 1. Neues und Geaendertes
        ; (Typ, Datum, Laenge) kopieren, 2. in der Sicherung loeschen, was es
        ; auf dem RAM-Laufwerk nicht mehr gibt.
        lda #rd_palt            ; Reste einer alten .ALT-Sicherung weg
        ldy #workpath
        jsr rd_cp
        CALL destroy_tree
        lda #rd_pbak
        ldy #dstpath
        jsr rd_cp
        lda #1
        sta CTSYNC
        ldx #0
        JSLF xf_prog_begin      ; A = 1
        lda #1
        CALL copy_tree
        stz CTSYNC
        bcs @f
        ldx #0                  ; 2. Durchgang: Quelle = Sicherung, Ziel = RAM
@sw:    lda srcpath,x
        sta dstpath,x
        inx
        inx
        cpx #64
        bcc @sw
        lda #rd_pbak
        ldy #srcpath
        jsr rd_cp
        lda #1
        sta CTDEL
        sta CTSKIP
        CALL copy_tree
        stz CTDEL
        stz CTSKIP
        bcs @f
        JSLF xf_prog_end
        lda #1
        STAL RDRES
        lda #8                  ; Protokoll
        ldx #$FFFF
        JSLF xf_log_ev
        rtl
@f:     stz CTDEL
        stz CTSKIP
        JSLF xf_prog_end
        lda #2
        STAL RDRES
        rtl

; Abgleich: C=1 wenn dstpath gleich srcpath ist (Typ, Hilfstyp, Datum,
; Laengen); sonst eine abweichende Datei im Ziel loeschen, C=0
xf_rd_same:
        lda srcpath             ; Schnellstart-Kopie nie sichern (qs.inc)
        cmp #15
        bcc @nm
        tax
        ldy #14
@q:     lda srcpath+1,x
        and #$00FF
        sta TMP
        phx
        tyx
        LDALX qs_name
        plx
        and #$00FF
        cmp TMP
        bne @nm
        dex
        dey
        bpl @q
        sec
        rtl
@nm:    lda #srcpath
        ldx #RDG1
        jsr rd_gfi
        bcs @no
        lda #dstpath
        ldx #RDG2
        jsr rd_gfi
        bcs @no                 ; fehlt im Ziel: kopieren
        ldx #8                  ; Typ, Hilfstyp
@c:     LDALX RDG1
        CMPLX RDG2
        bne @del
        inx
        inx
        cpx #14
        bcc @c
        ldx #24                 ; Aenderungsdatum, Laenge, (Bloecke), Res.-Laenge
@c2:    cpx #40
        bcc @cmp
        cpx #44
        bcc @nx
@cmp:   LDALX RDG1
        CMPLX RDG2
        bne @del
@nx:    inx
        inx
        cpx #48
        bcc @c2
        sec
        rtl
@del:   LDAL RDG2+8             ; Ordner im Ziel nicht anfassen
        cmp #$000F
        beq @no
        lda #1
        STAL RDG2
        lda #$2002              ; Destroy dstpath
        ldx #RDG2
        jsr rd_gsos
@no:    clc
        rtl

; Abgleich, 2. Durchgang: gibt es dstpath (RAM) nicht mehr, srcpath
; (Sicherung) loeschen, C=1
xf_rd_gone:
        lda #dstpath
        ldx #RDG2
        jsr rd_gfi
        bcc @keep
        cmp #$0046              ; nur "nicht gefunden"
        bne @keep
        ldx #0
@c:     lda srcpath,x
        sta workpath,x
        inx
        inx
        cpx #64
        bcc @c
        lda DEPTH               ; destroy_tree nutzt DEPTH (copy_tree laeuft)
        pha
        CALL destroy_tree
        pla
        sta DEPTH
        sec
        rtl
@keep:  clc
        rtl

; GetFileInfo (pCount 11) fuer Pfad A (Hauptbank) in Block X (diese Bank)
rd_gfi: pha
        txa
        jsr x7_kb
        lda #11
        sta [LP2]
        pla
        ldy #2
        sta [LP2],y
        lda MYBANK
        and #$00FF
        ldy #4
        sta [LP2],y
        lda #$2006
        jmp rd_gsos
RDG1:   .res 52
RDG2:   .res 52

; Start von GS/OS95 (app.s)
xf_rd_load:
        jsr rd_ison
        bne *+3
        rtl
        JSLF xf_bk_load         ; 2.1.80: blockweise vom SD-Abbild (bk.inc)
        bcc @fl
        CALL redraw_all
        rtl
@fl:
        jsr rd_find
        bcs @fd
        jsr rd_format           ; 2.1.80: nach dem Einschalten ist es unformatiert
        bcs *+3
        rtl
        jsr rd_find
        bcs *+3
        rtl
@fd:
        jsr rd_empty
        bcs *+3
        rtl                     ; nicht leer: nichts ueberschreiben
        lda #rd_pbak            ; gibt es eine Sicherung?
        ldy #workpath
        jsr rd_cp
        lda #$2006
        ldx #gfi_pb
        ldy #workpath
        CALL gsosp
        bcc *+3
        rtl
        ldx #0                  ; dstpath = RAM-Laufwerk, srcpath = Sicherung
@c:     lda srcpath,x
        sta dstpath,x
        inx
        inx
        cpx #64
        bcc @c
        lda #rd_pbak
        ldy #srcpath
        jsr rd_cp
        lda #1
        sta CTSKIP              ; Ziel gibt es schon (Wurzel des Laufwerks)
        lda #1
        ldx #0
        JSLF xf_prog_begin
        CALL copy_tree
        JSLF xf_prog_end
        stz CTSKIP
        CALL redraw_all
        rtl

; erstes RAM-Laufwerk mit Datentraeger suchen: srcpath = ":NAME". C=1 gefunden
rd_find:
        lda #1
        STAL DMI2
@l:     LDAL DMI2
        STAL DMPB+2
        lda #8
        STAL DMPB
        lda #DMNB
        STAL DMPB+4
        phk
        phk
        pla
        and #$00FF
        STAL DMPB+6
        lda #36
        STAL DMNB
        lda #DMPB
        jsr dm_gsos2C
        bcc *+5
        jmp @no
        LDAL DMPB+20
        cmp #$000E
        bne @nx
        lda #2                  ; Volume: Name des Datentraegers
        STAL RDVPB
        lda #DMNB+2
        STAL RDVPB+2
        lda #RDVB
        STAL RDVPB+6
        phk
        phk
        pla
        and #$00FF
        STAL RDVPB+4
        STAL RDVPB+8
        lda #40
        STAL RDVB
        lda #$2008
        ldx #RDVPB
        jsr rd_gsos
        bcs @nx
        LDAL RDVB+4             ; mit ':' beginnen
        and #$00FF
        cmp #':'
        beq @cp
        lda #':'                ; (sonst ':' davor)
        sta srcpath+2
        LDAL RDVB+2
        inc a
        sta srcpath
        ldx #0
@d:     LDALX RDVB+4
        sta srcpath+3,x
        inx
        cpx #34
        bcc @d
        sec
        rts
@cp:    ldx #0
@e:     LDALX RDVB+2
        sta srcpath,x
        inx
        inx
        cpx #38
        bcc @e
        sec
        rts
@nx:    INCL DMI2
        LDAL DMI2
        cmp #64
        bcs *+5
        jmp @l
@no:    clc
        rts

; Platz fuer eine erste Sicherung? Belegte Bloecke des RAM-Laufwerks
; (srcpath) gegen freie des Startlaufwerks (GetFileInfo auf die Wurzel:
; Hilfstyp = Bloecke gesamt, blocksUsed = belegt). Gibt es schon eine
; Sicherung oder ist etwas nicht abfragbar: C=1 (sichern). Sonst RDRES 3.
rd_room:
        lda #rd_pbak
        ldy #workpath
        jsr rd_cp
        lda #workpath
        ldx #RDG1
        jsr rd_gfi
        bcc @ok                 ; Sicherung vorhanden
        lda #0                  ; (Nachbildungen fuellen nicht alles)
        STAL RDG1+40
        STAL RDG2+40
        STAL RDG2+10
        lda #srcpath
        ldx #RDG1
        jsr rd_gfi10
        bcs @ok
        lda #rd_root
        ldy #workpath
        jsr rd_cp
        lda #workpath
        ldx #RDG2
        jsr rd_gfi10
        bcs @ok
        LDAL RDG2+10            ; frei = gesamt - belegt (16 Bit genuegen)
        beq @ok                 ; keine Angabe: nicht pruefen
        CMPL RDG2+40
        bcc @ok                 ; unplausibel: nicht pruefen
        sec
        SBCL RDG2+40
        STAL RDT
        LDAL RDG1+40            ; belegt auf dem RAM-Laufwerk + 16 Reserve
        clc
        adc #16
        CMPL RDT
        bcc @ok
        lda #3
        STAL RDRES
        clc
        rts
@ok:    sec
        rts
rd_gfi10:
        pha
        txa
        jsr x7_kb
        lda #10
        sta [LP2]
        pla
        ldy #2
        sta [LP2],y
        lda MYBANK
        and #$00FF
        ldy #4
        sta [LP2],y
        lda #$2006
        jmp rd_gsos
rd_root: .word 2
         .byte "*:"
RDT:    .res 2

; RAM-Laufwerk ($000E) mit unformatiertem Datentraeger ($52) formatieren,
; wie es die Aufgabe des Treibers spaeter auch taete (ProDOS,
; :AppleSqueezer). C=1 formatiert
rd_format:
        lda #1
        STAL DMI2
@l:     LDAL DMI2
        STAL DMPB+2
        lda #8
        STAL DMPB
        lda #DMNB
        STAL DMPB+4
        jsr lg_bank
        STAL DMPB+6
        lda #36
        STAL DMNB
        lda #DMPB
        jsr dm_gsos2C
        bcc *+5
        jmp @no
        LDAL DMPB+20
        cmp #$000E
        bne @nx
        lda #2
        STAL RDVPB
        lda #DMNB+2
        STAL RDVPB+2
        lda #RDVB
        STAL RDVPB+6
        jsr lg_bank
        STAL RDVPB+4
        STAL RDVPB+8
        lda #40
        STAL RDVB
        lda #$2008
        ldx #RDVPB
        jsr rd_gsos
        bcc @nx                 ; lesbar: nicht anfassen
        cmp #$0052
        bne @nx
        lda #4                  ; Format: Geraet, Name, (Ergebnis), ProDOS
        STAL RDFPB
        lda #DMNB+2
        STAL RDFPB+2
        lda #rd_fname
        STAL RDFPB+6
        jsr lg_bank
        STAL RDFPB+4
        STAL RDFPB+8
        lda #0
        STAL RDFPB+10
        lda #1
        STAL RDFPB+12
        lda #$2024
        ldx #RDFPB
        jsr rd_gsos
        bcs @nx
        sec
        rts
@nx:    INCL DMI2
        LDAL DMI2
        cmp #64
        bcs *+5
        jmp @l
@no:    clc
        rts
rd_fname: .word 14
          .byte ":AppleSqueezer"
RDFPB:  .res 16

; C=1 wenn das Laufwerk srcpath leer ist (kein erster Eintrag)
rd_empty:
        lda #srcpath
        sta wopen_pb+4
        GSOS $2010,wopen_pb
        bcc @o
        clc                     ; nicht lesbar: wie "nicht leer" (nichts tun)
        rts
@o:     lda wopen_pb+2
        sta wdirent_pb+2
        sta wclose_pb+2
        stz wdirent_pb+6
        lda #1
        sta wdirent_pb+8
        GSOS $201C,wdirent_pb
        php
        GSOS $2014,wclose_pb
        plp
        rts                     ; Fehler (kein Eintrag) = C=1 = leer

; GS/OS-String A (diese Bank) nach Y (Hauptbank)
rd_cp:  sta PSRC
        phk
        phk
        pla
        and #$00FF
        sta PSRC+2
        sty PDST
        lda MYBANK
        and #$00FF
        sta PDST+2
        lda [PSRC]
        clc
        adc #2
        tax
        ldy #0
@l:     lda [PSRC],y
        sta [PDST],y
        iny
        iny
        dex
        dex
        bpl @l
        rts
; ChangePath A -> X (beide in dieser Bank)
rd_chp: STAL RDCPB+2
        txa
        STAL RDCPB+6
        phk
        phk
        pla
        and #$00FF
        STAL RDCPB+4
        STAL RDCPB+8
        lda #2
        STAL RDCPB
        lda #$2004
        ldx #RDCPB
        jmp rd_gsos
; GS/OS-Aufruf A mit Parameterblock X (diese Bank)
rd_gsos:
        STAL RDCN
        phk
        phk
        pla
        and #$00FF
        pha
        phx
        LDAL RDCN
        pha
        CALL bz_io              ; 2.2.7: Zugriff zaehlen (Sanduhr)
        jsl $E100B0
        cld                     ; 2.2.1: Dezimalmodus nie aus fremdem Code uebernehmen
        rts

rd_pbak: .word 15
         .byte "*:RAM.SICHERUNG"
rd_palt: .word 19
         .byte "*:RAM.SICHERUNG.ALT"
RDVPB:  .res 12
RDVB:   .res 44
RDCPB:  .res 12
RDCN:   .res 2
RDRES:  .res 2                  ; 1 gesichert, 2 Fehler (Geraete-Manager)
