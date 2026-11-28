; ================================================================
; GS/OS95 Browser: Datei hochladen (<input type=file>), Bank X6
; Das Feld ist ein Textfeld fuer den Pfad (z. B. *:Downloads:BILD.GIF).
; Formular mit Dateifeld und POST: multipart/form-data. Erst alle anderen
; Felder, dann die Datei (in Stuecken von 1 KB gelesen und gesendet).
; Aufrufe: xf_up_mark (beim Anlegen des Felds), xf_up_chk (beim Absenden),
; xf_up_send (statt req_build + Schreiben, Verbindung steht schon).
; ================================================================
UP_CH  = 1024                   ; Stueck
UP_BUF = $0000                  ; Sendepuffer in der Pufferbank (WB_RAW, noch leer)
F_VAL6 = 34

; Feld A ist Dateifeld (X = 1) oder nicht (X = 0)
xf_up_mark:
        and #$00FF
        cmp #14
        bcs @r
        phx
        tax
        pla
        sep #$20
        STALX QUPF
        rep #$20
@r:     rtl
; Formular A hat ein Dateifeld? C=1
xf_up_chk:
        and #$00FF
        STAL QUPFRM
        jsr up_ptr
        ldx #0
@l:     txa
        cmp HNFLD
        bcs @n
        LDALX QUPF
        and #$00FF
        beq @nx
        phx
        txa
        jsr up_rec
        inc a
        tay
        lda [PSRC],y
        plx
        and #$00FF
        CMPL QUPFRM
        bne @nx
        txa
        STAL QUPFI               ; dieses Feld wird gesendet
        sec
        rtl
@nx:    inx
        bra @l
@n:     clc
        rtl
up_ptr: lda NWB
        sta PSRC+2
        stz PSRC
        rts
; Feld A -> A = Datensatz (A*100 + WB_FLD)
up_rec: and #$00FF
        ldx #100
        CALL gmul
        clc
        adc #WB_FLD
        rts

; ---------- Senden ----------
xf_up_send:
        jsr up_send
        rtl
up_send:
        jsr up_ptr
        lda #0                  ; Teile (ohne Datei) in QUPB bauen
        STAL QUPN
        lda #0
        STAL QUPI
@f:     LDAL QUPI
        cmp HNFLD
        bcc *+5
        brl @fe
        jsr up_rec
        STAL QUPR
        tay
        lda [PSRC],y            ; Art
        and #$00FF
        STAL QUPT
        iny
        lda [PSRC],y            ; Formular
        and #$00FF
        CMPL QUPFRM
        beq *+5
        brl @nx
        LDAL QUPT
        beq @nx2
        cmp #7                  ; nicht angekreuzt
        beq @nx2
        cmp #3                  ; nur der gedrueckte Knopf
        bne @u
        LDAL QUPI
        cmp FSUB
        bne @nx2
@u:     LDAL QUPR                ; ohne Namen nicht
        clc
        adc #2
        tay
        lda [PSRC],y
        and #$00FF
        beq @nx2
        LDAL QUPI
        CMPL QUPFI
        beq @nx2                ; Datei: spaeter
        ldx #up_t1              ; --B, Content-Disposition, name="
        jsr up_s
        LDAL QUPR
        clc
        adc #2
        jsr up_b                ; Name
        ldx #up_t2              ; "  Leerzeile
        jsr up_s
        LDAL QUPR
        clc
        adc #F_VAL6
        jsr up_b                ; Wert
        ldx #up_crlf
        jsr up_s
@nx2:   bra @nx
@nx:    LDAL QUPI
        inc a
        STAL QUPI
        brl @f
@fe:    LDAL QUPFI               ; Kopf des Dateiteils
        jsr up_rec
        STAL QUPR
        ldx #up_t1
        jsr up_s
        LDAL QUPR
        clc
        adc #2
        jsr up_b
        ldx #up_t3              ; "; filename="
        jsr up_s
        jsr up_path             ; Pfad -> QUPP, Dateiname -> QUPB
        ldx #up_t4              ; "  Content-Type ... Leerzeile
        jsr up_s
        lda #9                  ; Groesse: GetFileInfo, EOF bei +36
        STAL QUPPB
        lda #QUPP
        STAL QUPPB+2
        phk
        phk
        pla
        and #$00FF
        STAL QUPPB+4
        lda #$2006
        ldx #QUPPB
        jsr x6_gsos
        bcc @sz
        rts                     ; Datei fehlt: Fehler (C=1)
@sz:    LDAL QUPPB+36            ; EOF (hoechstens 64 KB)
        STAL QUPSZ
        LDAL QUPPB+38
        beq @sz2
        sec
        rts
@sz2:   LDAL QUPN                ; Laenge = Teile + Datei + Schluss
        clc
        ADCL QUPSZ
        clc
        adc #up_tend_e-up_tend-1
        STAL QUPLEN
        jsr up_head             ; Anfragekopf senden
        bcc *+3
        rts
        lda #0                  ; Teile senden (QUPB, je 1 KB)
        STAL QUPI
@p:     LDAL QUPI
        CMPL QUPN
        bcs @pe
        jsr up_ptr
        ldy #0
@pc:    tya
        clc
        ADCL QUPI
        CMPL QUPN
        bcs @ps
        cpy #UP_CH
        bcs @ps
        tax
        LDALX QUPB
        sep #$20
        sta [PSRC],y
        rep #$20
        iny
        bra @pc
@ps:    sty WCNT
        tya
        clc
        ADCL QUPI
        STAL QUPI
        jsr up_wr
        bcc @p
        rts
@pe:    jsr up_file             ; Datei
        bcc *+3
        rts
        ldx #up_tend            ; Schluss
        jsr up_sx
        rts

; Text X (diese Bank) an QUPB
up_s:   jsr x6_kb2
        lda [LP2]
        and #$00FF
        STAL QUPK
        ldy #1
@l:     tya
        dec a
        CMPL QUPK
        bcs @r
        lda [LP2],y
        jsr up_c
        iny
        bra @l
@r:     rts
x6_kb2: txa
        jmp x6_kb
; Zeichenkette (Laengenbyte + Text) im Puffer bei A an QUPB
up_b:   STAL QUPQ
        tay
        lda [PSRC],y
        and #$00FF
        STAL QUPK
        lda #0
        STAL QUPJ
@l:     LDAL QUPJ
        CMPL QUPK
        bcs @r
        inc a
        STAL QUPJ
        clc
        ADCL QUPQ
        tay
        lda [PSRC],y
        and #$00FF
        jsr up_c
        bra @l
@r:     rts
up_c:   phx                     ; Zeichen A an QUPB (Umlaute als UTF-8 waere schoener)
        pha
        LDAL QUPN
        cmp #1500
        bcs @x
        tax
        pla
        sep #$20
        STALX QUPB
        rep #$20
        INCL QUPN
        plx
        rts
@x:     pla
        plx
        rts
; Pfad aus dem Feldwert nach QUPP (Klasse 1), Dateiname (nach dem letzten ':') an QUPB
up_path:
        LDAL QUPR
        clc
        adc #F_VAL6
        STAL QUPQ
        tay
        lda [PSRC],y
        and #$00FF
        STAL QUPK
        STAL QUPP
        lda #0
        STAL QUPJ
        STAL QUPNM               ; Anfang des Namens
@l:     LDAL QUPJ
        CMPL QUPK
        bcs @n
        tax
        inc a
        STAL QUPJ
        clc
        ADCL QUPQ
        tay
        lda [PSRC],y
        and #$00FF
        sep #$20
        STALX QUPP+2
        rep #$20
        cmp #':'
        bne @l
        LDAL QUPJ
        STAL QUPNM
        bra @l
@n:     LDAL QUPNM               ; Dateiname anhaengen
        tax
@m:     txa
        CMPL QUPK
        bcs @r
        LDALX QUPP+2
        and #$00FF
        jsr up_c
        inx
        bra @m
@r:     rts
; Anfragekopf (POST Pfad ...) in die Pufferbank und senden. C=1 Fehler
up_head:
        jsr up_ptr
        lda #UP_BUF
        STAL QUPW
        ldx #up_h1              ; POST
        jsr up_hs
        lda #WB_PATH
        jsr up_hb
        LDAL QUPHN               ; leerer Pfad: "/"
        bne @p
        lda #'/'
        jsr up_hc
@p:     ldx #up_h2              ; HTTP/1.0, Host:
        jsr up_hs
        lda #WB_HOST
        jsr up_hb
        ldx #up_h3              ; User-Agent, Content-Type, Content-Length:
        jsr up_hs
        LDAL QUPLEN              ; Laenge dezimal
        ldx #0
@d:     phx
        ldx #10
        CALL gdiv
        plx
        lda GMR
        pha
        inx
        lda GMC
        bne @d
@o:     pla
        clc
        adc #'0'
        phx
        jsr up_hc
        plx
        dex
        bne @o
        ldx #up_h4              ; Connection: close, Leerzeile
        jsr up_hs
        LDAL QUPW
        sec
        sbc #UP_BUF
        sta WCNT
        jmp up_wr
up_hc:  pha                     ; Zeichen A in die Pufferbank
        LDAL QUPW
        tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
        INCL QUPW
        rts
up_hs:  jsr x6_kb2              ; Text X (diese Bank)
        lda [LP2]
        and #$00FF
        STAL QUPK
        ldy #1
@l:     tya
        dec a
        CMPL QUPK
        bcs @r
        lda [LP2],y
        phy
        jsr up_hc
        ply
        iny
        bra @l
@r:     rts
up_hb:  STAL QUPQ                ; Zeichenkette im Puffer bei A
        tay
        lda [PSRC],y
        and #$00FF
        STAL QUPHN
        lda #0
        STAL QUPJ
@l:     LDAL QUPJ
        CMPL QUPHN
        bcs @r
        inc a
        STAL QUPJ
        clc
        ADCL QUPQ
        tay
        lda [PSRC],y
        jsr up_hc
        bra @l
@r:     rts
up_wr:  lda #UP_BUF             ; WCNT Bytes ab UP_BUF senden
        sta WPTR
        JSLF xf_tcp_write
        rts
; Datei QUPP in Stuecken senden
up_file:
        lda #2                  ; Open
        STAL QUPPB
        lda #QUPP
        STAL QUPPB+4
        phk
        phk
        pla
        and #$00FF
        STAL QUPPB+6
        lda #$2010
        ldx #QUPPB
        jsr x6_gsos
        bcc *+3
        rts
        LDAL QUPPB+2
        STAL QUPRF
@rd:    lda #4                  ; Read 1 KB nach NWB:UP_BUF
        STAL QUPPB
        LDAL QUPRF
        STAL QUPPB+2
        lda #UP_BUF
        STAL QUPPB+4
        lda NWB
        STAL QUPPB+6
        lda #UP_CH
        STAL QUPPB+8
        lda #0
        STAL QUPPB+10
        STAL QUPPB+12
        lda #$2012
        ldx #QUPPB
        jsr x6_gsos
        LDAL QUPPB+12
        beq @e
        sta WCNT
        jsr up_ptr
        jsr up_wr
        bcs @x
        LDAL QUPPB+12
        cmp #UP_CH
        bcs @rd
@e:     jsr up_cls
        clc
        rts
@x:     jsr up_cls
        sec
        rts
up_cls: lda #1
        STAL QUPPB
        LDAL QUPRF
        STAL QUPPB+2
        lda #$2014
        ldx #QUPPB
        jmp x6_gsos
; Text X (diese Bank) direkt senden
up_sx:  jsr x6_kb2
        lda [LP2]
        and #$00FF
        sta WCNT
        jsr up_ptr
        ldy #0
@l:     cpy WCNT
        bcs @s
        iny
        lda [LP2],y
        dey
        sep #$20
        sta [PSRC],y
        rep #$20
        iny
        bra @l
@s:     jmp up_wr

up_t1:   .byte up_t1e-up_t1-1,"--GSOS95-U",13,10,"Content-Disposition: form-data; name=",$22
up_t1e:
up_t2:   .byte 5,$22,13,10,13,10
up_t3:   .byte 13,$22,"; filename=",$22
up_t4:   .byte up_t4e-up_t4-1,$22,13,10,"Content-Type: application/octet-stream",13,10,13,10
up_t4e:
up_crlf: .byte 2,13,10
up_h1:   .byte 5,"POST "
up_h2:   .byte 17," HTTP/1.0",13,10,"Host: "
up_h3:   .byte up_h3e-up_h3-1,13,10,"User-Agent: GS/OS95",13,10,"Content-Type: multipart/form-data; boundary=GSOS95-U",13,10,"Content-Length: "
up_h3e:
up_h4:   .byte 23,13,10,"Connection: close",13,10,13,10
up_tend: .byte up_tend_e-up_tend-1,13,10,"--GSOS95-U--",13,10
up_tend_e:
QUPF:    .res 14                 ; Dateifeld je Feld
QUPFRM:  .res 2
QUPFI:   .res 2
QUPI:    .res 2
QUPR:    .res 2
QUPT:    .res 2
QUPN:    .res 2
QUPK:    .res 2
QUPJ:    .res 2
QUPQ:    .res 2
QUPNM:   .res 2
QUPSZ:   .res 2
QUPLEN:  .res 2
QUPRF:   .res 2
QUPP:    .res 66                 ; Pfad (Laengenwort + Text)
QUPPB:   .res 40
QUPW:    .res 2
QUPHN:   .res 2
QUPB:    .res 1502
