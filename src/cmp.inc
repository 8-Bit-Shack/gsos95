; ================================================================
; GS/OS95 2.1.90: Dateien vergleichen (Fensterart 64, Bank X5)
; Explorer: zwei Dateien markieren, Kontextmenue > Vergleichen.
; Text: Zeilen wie diff (laengste gemeinsame Teilfolge), "-" nur in A
; (rot), "+" nur in B (gruen), " " gleich. Hoechstens 250 Zeilen und
; 32 KB je Datei. Enthaelt eine Datei Null-Bytes: Bytevergleich.
; Die Ausgabe steht im Zeilenpuffer von g9.inc (Blaettern wie Protokoll).
; ================================================================
CMKIND = 64
CM_W   = 304
CM_H   = 180
CM_VIS = 16
CM_MAXL = 250
CM_MAXB = 32000

CMPA:   .res 68                 ; Pfade (Laenge 2 Bytes + Zeichen)
CMPB:   .res 68
CMHA:   .res 4                  ; Griffe der Dateien
CMHB:   .res 4
CMSA:   .res 2                  ; Laengen
CMSB:   .res 2
CMHD:   .res 4                  ; Tabelle der Teilfolgen
CMNA:   .res 2                  ; Zeilen
CMNB:   .res 2
CMOA:   .res CM_MAXL*2          ; Zeilenanfang
CMLA:   .res CM_MAXL*2          ; Zeilenlaenge
CMXA:   .res CM_MAXL*2          ; Pruefsumme
CMOB:   .res CM_MAXL*2
CMLB:   .res CM_MAXL*2
CMXB:   .res CM_MAXL*2
CMI:    .res 2
CMJ:    .res 2
CMK:    .res 2
CMT:    .res 2
CMT2:   .res 2
CMW:    .res 2                  ; Zeilenbreite der Tabelle (CMNB + 1)
CMDEL:  .res 2
CMADD:  .res 2
CMTR:   .res 2                  ; gekuerzt
CMCOL:  .res 2                  ; g9_show farbig
CMBS:   .res 2
CMSK:   .res 2                  ; gleiche Zeilen ausgelassen
CMLE:   .res 2                  ; letzte gleiche Zeile (A)
CMAF:   .res 2                  ; nach einer Aenderung: eine gleiche Zeile zeigen
CMPB0:  .res 16                 ; GS/OS-Parameter
CMRD:   .res 16

; ---------- oeffnen (aus dem Explorer, DB = Hauptbank) ----------
xf_cm_open:
        lda #0
        STAL G9L
        STAL G9TOP
        CALL sel_list
        lda SLN
        cmp #2
        beq @two
        jsr t5_clr
        lda #cm_t2
        ldx #cm_t2_en
        jsr t5_sl
        jsr g9_t5
        bra @w
@two:   lda sellist             ; Pfade holen
        sta IDX
        CALL entry_path
        ldx #CMPA
        jsr cm_cp
        lda sellist+2
        sta IDX
        CALL entry_path
        ldx #CMPB
        jsr cm_cp
        jsr cm_run
@w:     jsr g9_count
        lda #CMKIND
        ldx #CM_W
        ldy #CM_H
        jsr x5_open
        rtl
; srcpath (Hauptbank) -> Puffer X (diese Bank), hoechstens 64 Zeichen
cm_cp:  txa
        jsr x5_kb
        lda srcpath
        cmp #65
        bcc *+5
        lda #64
        sta [LP2]
        tax
        ldy #2
@c:     dex
        bmi @e
        lda srcpath,y
        sep #$20
        sta [LP2],y
        rep #$20
        iny
        bra @c
@e:     rts

; ---------- vergleichen: Ergebnis als Zeilen in den Puffer ----------
cm_run: lda #0
        STAL CMHA
        STAL CMHA+2
        STAL CMHB
        STAL CMHB+2
        STAL CMHD
        STAL CMHD+2
        STAL CMDEL
        STAL CMADD
        STAL CMTR
        lda #CMPA               ; Kopf: A: name, B: name
        ldx #'A'
        jsr cm_head
        lda #CMPB
        ldx #'B'
        jsr cm_head
        lda #CMPA
        ldx #CMHA
        jsr cm_load
        bcc @la
        lda #CMPA
        bra @err
@la:    STAL CMSA
        lda #CMPB
        ldx #CMHB
        jsr cm_load
        bcc @lb
        lda #CMPB
@err:   pha
        jsr t5_clr
        lda #cm_t3
        ldx #cm_t3_en
        jsr t5_sl
        pla
        jsr cm_name
        jsr g9_t5
        jmp cm_free
@lb:    STAL CMSB
        jsr cm_bin              ; Null-Bytes: Bytevergleich
        bcc @txt
        jsr cm_bytes
        jmp cm_free
@txt:   ldx #0                  ; Zeilen zerlegen
        jsr cm_lines
        ldx #2
        jsr cm_lines
        jsr cm_lcs
        bcc @ok
        jsr t5_clr              ; kein Speicher
        lda #cm_t5
        ldx #cm_t5_en
        jsr t5_sl
        jsr g9_t5
        jmp cm_free
@ok:    jsr cm_walk
        jmp cm_free

; Kopfzeile "A: name"
cm_head:
        pha
        jsr t5_clr
        txa
        jsr t5_ch
        lda #':'
        jsr t5_ch
        lda #' '
        jsr t5_ch
        pla
        jsr cm_name
        jmp g9_t5
; letzten Teil des Pfades A (diese Bank) an T5
cm_name:
        jsr x5_kb
        lda [LP2]
        and #$00FF
        inc a
        inc a
        STAL CMT2               ; Ende (Index hinter dem letzten Zeichen)
        tay
@f:     cpy #3                  ; letzten ':' suchen
        bcc @s
        dey
        lda [LP2],y
        and #$00FF
        cmp #':'
        bne @f
        iny
        bra @c
@s:     ldy #2
@c:     tya
        CMPL CMT2
        bcs @r
        lda [LP2],y
        and #$00FF
        phy
        jsr t5_ch
        ply
        iny
        bra @c
@r:     rts

; Datei A (Pfad, diese Bank) in einen neuen Griff (X = CMHA/CMHB) lesen.
; A = Laenge, C=1 Fehler
cm_load:
        STAL CMPB0+4            ; Open: pCount 2, refNum, Pfad (lang)
        txa
        STAL CMT
        lda #2
        STAL CMPB0
        phk
        phk
        pla
        and #$00FF
        STAL CMPB0+6
        lda #$2010
        ldx #CMPB0
        jsr x5_gsos
        bcc *+3
        rts
        LDAL CMPB0+2            ; refNum (Open legt ihn an +2)
        STAL CMRD+2
        lda #2                  ; GetEOF
        STAL CMRD
        lda #$2019
        ldx #CMRD
        jsr x5_gsos
        LDAL CMRD+6             ; ueber 64 KB oder zu gross: kuerzen
        bne @big
        LDAL CMRD+4
        cmp #CM_MAXB
        bcc @sz
@big:   lda #CM_MAXB
        STAL CMTR
@sz:    STAL CMK
        pha                     ; NewHandle(Groesse + 1)
        pha
        pea $0000
        LDAL CMK
        inc a
        pha
        lda USERID
        pha
        pea $C010
        pea $0000
        pea $0000
        TOOL $0902
        pla
        tax
        pla
        bcs @cf
        pha                     ; Griff merken (CMT = Variable in dieser Bank)
        phx
        LDAL CMT
        jsr x5_kb
        pla
        sta [LP2]
        pla
        ldy #2
        sta [LP2],y
        LDAL CMT
        tax
        jsr cm_ptr              ; PSRC = Inhalt
        lda #4                  ; Read: ref, Puffer, Anzahl
        STAL CMRD
        lda PSRC
        STAL CMRD+4
        lda PSRC+2
        STAL CMRD+6
        LDAL CMK
        STAL CMRD+8
        lda #0
        STAL CMRD+10
        lda #$2012
        ldx #CMRD
        jsr x5_gsos
        lda #1                  ; Close
        STAL CMRD
        lda #$2014
        ldx #CMRD
        jsr x5_gsos
        LDAL CMK
        clc
        rts
@cf:    lda #1
        STAL CMRD
        lda #$2014
        ldx #CMRD
        jsr x5_gsos
        sec
        rts
; Griff an X (diese Bank) -> PSRC = Inhalt
cm_ptr: txa
        jsr x5_kb
        lda [LP2]
        sta PSRC
        ldy #2
        lda [LP2],y
        sta PSRC+2
        ldy #2
        lda [PSRC],y
        tax
        lda [PSRC]
        sta PSRC
        stx PSRC+2
        rts
; PSRC = Datei A (X=0) oder B (X=2); CMK = Laenge
cm_pab: txa
        beq @a
        ldx #CMHB
        jsr cm_ptr
        LDAL CMSB
        bra @r
@a:     ldx #CMHA
        jsr cm_ptr
        LDAL CMSA
@r:     STAL CMK
        rts

; Null-Byte in einer der Dateien? C=1 -> Bytevergleich
cm_bin: ldx #0
        jsr @one
        bcs @r
        ldx #2
@one:   jsr cm_pab
        ldy #0
@l:     tya
        CMPL CMK
        bcs @n
        lda [PSRC],y
        and #$00FF
        beq @y
        iny
        bra @l
@n:     clc
@r:     rts
@y:     sec
        rts

; Bytevergleich: Anzahl verschiedener Bytes, erste Abweichung
cm_bytes:
        lda #0
        STAL CMI                ; Position
        STAL CMJ                ; verschieden
        lda #$FFFF
        STAL CMT2               ; erste
@l:     LDAL CMI
        CMPL CMSA
        bcs @e
        CMPL CMSB
        bcs @e
        ldx #0
        jsr cm_pab
        LDAL CMI
        tay
        lda [PSRC],y
        and #$00FF
        STAL CMT
        ldx #2
        jsr cm_pab
        LDAL CMI
        tay
        lda [PSRC],y
        and #$00FF
        CMPL CMT
        beq @n
        INCL CMJ
        LDAL CMT2
        cmp #$FFFF
        bne @n
        LDAL CMI
        STAL CMT2
@n:     INCL CMI
        bra @l
@e:     jsr t5_clr              ; "Binaer: n Bytes verschieden, erste bei $xxxx"
        LDAL CMJ
        bne @d
        LDAL CMSA
        CMPL CMSB
        bne @d
        lda #cm_t4              ; gleich
        ldx #cm_t4_en
        jsr t5_sl
        jmp g9_t5
@d:     lda #cm_t6
        ldx #cm_t6_en
        jsr t5_sl
        LDAL CMJ
        ldx #0
        jsr t5_num
        lda #cm_t7
        ldx #cm_t7_en
        jsr t5_sl
        LDAL CMT2
        cmp #$FFFF
        bne @h
        LDAL CMSA               ; nur die Laenge verschieden
        CMPL CMSB
        bcc @h0
        LDAL CMSB
        bra @h
@h0:    LDAL CMSA
@h:     ldx #0
        jsr t5_num
        jsr g9_t5
        jsr t5_clr              ; Groessen
        lda #'A'
        jsr t5_ch
        lda #' '
        jsr t5_ch
        LDAL CMSA
        ldx #0
        jsr t5_num
        lda #cm_t8
        ldx #cm_t8_en
        jsr t5_sl
        LDAL CMSB
        ldx #0
        jsr t5_num
        lda #cm_t9
        ldx #cm_t9_en
        jsr t5_sl
        jmp g9_t5

; Zeilen der Datei X (0 = A, 2 = B) -> Anfang, Laenge, Pruefsumme
cm_lines:
        txa                     ; (X merken)
        STAL CMT
        jsr cm_pab
        lda #0
        STAL CMI                ; Zeile
        STAL CMJ                ; Anfang der Zeile
        ldy #0
@l:     tya                     ; Ende der Datei: letzte Zeile (wenn nicht leer)
        CMPL CMK
        bcs @eof
        lda [PSRC],y
        and #$00FF
        cmp #13
        beq @eol
        cmp #10
        beq @eol
        iny
        bra @l
@eol:   jsr @store
        lda [PSRC],y            ; CR LF: beides ueberspringen
        and #$00FF
        iny
        cmp #13
        bne @nx
        tya
        CMPL CMK
        bcs @nx
        lda [PSRC],y
        and #$00FF
        cmp #10
        bne @nx
        iny
@nx:    tya
        STAL CMJ
        LDAL CMI
        cmp #CM_MAXL
        bcc @l
        lda #1                  ; mehr Zeilen: gekuerzt
        STAL CMTR
        bra @end
@eof:   tya
        CMPL CMJ
        beq @end
        jsr @store
@end:   LDAL CMT
        bne @b
        LDAL CMI
        STAL CMNA
        rts
@b:     LDAL CMI
        STAL CMNB
        rts
; Zeile CMJ..Y-1 als Nummer CMI eintragen (Pruefsumme h = h*31 + c)
@store: phy
        LDAL CMI
        asl
        tax
        LDAL CMT
        bne @sb
        LDAL CMJ
        STALX CMOA
        tya
        sec
        SBCL CMJ
        STALX CMLA
        bra @h
@sb:    LDAL CMJ
        STALX CMOB
        tya
        sec
        SBCL CMJ
        STALX CMLB
@h:     lda #0
        STAL CMT2
        LDAL CMJ
        tay
@hl:    tya
        cmp 1,s
        bcs @he
        LDAL CMT2               ; *31 = *32 - 1
        asl
        asl
        asl
        asl
        asl
        sec
        SBCL CMT2
        STAL CMT2
        lda [PSRC],y
        and #$00FF
        clc
        ADCL CMT2
        STAL CMT2
        iny
        bra @hl
@he:    LDAL CMI
        asl
        tax
        LDAL CMT
        bne @xb
        LDAL CMT2
        STALX CMXA
        bra @hx
@xb:    LDAL CMT2
        STALX CMXB
@hx:    INCL CMI
        ply
        rts

; Tabelle L[i][j] = laengste gemeinsame Teilfolge von A[i..], B[j..]
; ((NA+1) * (NB+1) Bytes, von hinten gefuellt). C=1 kein Speicher
cm_lcs: LDAL CMNB
        inc a
        STAL CMW
        LDAL CMNA
        inc a
        tax
        LDAL CMW
        CALL gmul               ; (hoechstens 251 * 251 = 63001)
        STAL CMK
        pha
        pha
        pea $0000
        LDAL CMK
        pha
        lda USERID
        pha
        pea $C010
        pea $0000
        pea $0000
        TOOL $0902
        pla
        STAL CMHD
        pla
        STAL CMHD+2
        bcc *+3
        rts
        ldx #CMHD
        jsr cm_ptr
        LDAL CMNA               ; i = NA .. 0
        STAL CMI
        LDAL CMK                ; Anfang der letzten Zeile = Groesse - W
        sec
        SBCL CMW
        STAL CMBS
@il:    LDAL CMNB               ; j = NB .. 0
        STAL CMJ
@jl:    LDAL CMBS               ; Y = i*W + j
        clc
        ADCL CMJ
        tay
        LDAL CMI
        CMPL CMNA
        beq @z
        LDAL CMJ
        CMPL CMNB
        beq @z
        jsr cm_eq               ; A[i] == B[j]?
        bcc @ne
        tya                     ; L[i+1][j+1] + 1
        clc
        ADCL CMW
        inc a
        tax
        phy
        txy
        lda [PSRC],y
        ply
        and #$00FF
        inc a
        cmp #256
        bcc @st
        lda #255
        bra @st
@ne:    tya                     ; max(L[i+1][j], L[i][j+1])
        clc
        ADCL CMW
        phy
        tay
        lda [PSRC],y
        and #$00FF
        STAL CMT
        lda 1,s
        inc a
        tay
        lda [PSRC],y
        and #$00FF
        ply
        CMPL CMT
        bcs @st
        LDAL CMT
        bra @st
@z:     lda #0
@st:    sep #$20
        sta [PSRC],y
        rep #$20
        LDAL CMJ
        beq @jn
        dec a
        STAL CMJ
        bra @jl
@jn:    LDAL CMI
        beq @done
        dec a
        STAL CMI
        LDAL CMBS
        sec
        SBCL CMW
        STAL CMBS
        jmp @il
@done:  clc
        rts
; Y = CMI * CMW + CMJ
cm_ix:  LDAL CMI
        tax
        LDAL CMW
        CALL gmul
        clc
        ADCL CMJ
        tay
        rts
; Zeile CMI von A gleich Zeile CMJ von B? (Pruefsumme und Laenge) C=1 ja
cm_eq:  phy
        LDAL CMI
        asl
        tax
        LDALX CMXA
        STAL CMT
        LDALX CMLA
        STAL CMT2
        LDAL CMJ
        asl
        tax
        LDALX CMXB
        CMPL CMT
        bne @n
        LDALX CMLB
        CMPL CMT2
        bne @n
        ply
        sec
        rts
@n:     ply
        clc
        rts

; Weg durch die Tabelle: Zeilen mit " ", "-", "+" ausgeben
cm_walk:
        lda #0
        STAL CMI
        STAL CMJ
        STAL CMSK               ; 2.1.91: gleiche Zeilen nur als Umgebung
        STAL CMAF
@l:     LDAL CMI
        CMPL CMNA
        bcc *+5                 ; Rest von B: "+"
        jmp @ra
        LDAL CMJ
        CMPL CMNB
        bcc *+5                 ; Rest von A: "-"
        jmp @rd
        jsr cm_eq
        bcc @ne
        jsr cm_same             ; gleiche Zeile (oder nur zaehlen)
        INCL CMI
        INCL CMJ
        bra @l
@ne:    ldx #CMHD               ; L[i+1][j] >= L[i][j+1] ? "-" : "+"
        jsr cm_ptr
        jsr cm_ix
        tya
        clc
        ADCL CMW
        tay
        lda [PSRC],y
        and #$00FF
        STAL CMT
        jsr cm_ix
        iny
        lda [PSRC],y
        and #$00FF
        CMPL CMT
        beq @del
        bcs @add
@del:   jsr cm_ctx
        lda #'-'
        ldx #0
        jsr cm_out
        INCL CMDEL
        INCL CMI
        jmp @l
@add:   jsr cm_ctx
        lda #'+'
        ldx #2
        jsr cm_out
        INCL CMADD
        INCL CMJ
        jmp @l
@rd:    LDAL CMI
        CMPL CMNA
        bcs @sum
        jsr cm_ctx
        lda #'-'
        ldx #0
        jsr cm_out
        INCL CMDEL
        INCL CMI
        bra @rd
@ra:    LDAL CMJ
        CMPL CMNB
        bcs @sum
        jsr cm_ctx
        lda #'+'
        ldx #2
        jsr cm_out
        INCL CMADD
        INCL CMJ
        bra @ra
@sum:   LDAL CMSK               ; ausgelassene gleiche Zeilen am Ende
        cmp #2
        bcc @s0
        LDAL CMDEL
        ORAL CMADD
        beq @s0
        jsr cm_dots
@s0:    jsr t5_clr              ; Zusammenfassung
        LDAL CMDEL
        ORAL CMADD
        bne @d
        lda #cm_t4
        ldx #cm_t4_en
        jsr t5_sl
        bra @tr
@d:     LDAL CMDEL
        ldx #0
        jsr t5_num
        lda #cm_t10
        ldx #cm_t10_en
        jsr t5_sl
        LDAL CMADD
        ldx #0
        jsr t5_num
        lda #cm_t11
        ldx #cm_t11_en
        jsr t5_sl
@tr:    LDAL CMTR
        beq @g
        lda #cm_t12
        ldx #cm_t12_en
        jsr t5_sl
@g:     jmp g9_t5
; gleiche Zeile CMI: direkt nach einer Aenderung zeigen, sonst nur merken
cm_same:
        LDAL CMAF
        beq @k
        lda #0
        STAL CMAF
        lda #' '
        ldx #0
        jmp cm_out
@k:     INCL CMSK
        LDAL CMI
        STAL CMLE
        rts
; vor einer Aenderung: "..." fuer ausgelassene Zeilen, dann die letzte gleiche
cm_ctx: lda #1
        STAL CMAF
        LDAL CMSK
        beq @r
        cmp #2
        bcc @c
        jsr cm_dots
@c:     lda #0
        STAL CMSK
        LDAL CMI                ; letzte gleiche Zeile ausgeben
        pha
        LDAL CMLE
        STAL CMI
        lda #' '
        ldx #0
        jsr cm_out
        pla
        STAL CMI
@r:     rts
cm_dots:
        jsr t5_clr
        lda #' '
        jsr t5_ch
        lda #'.'
        jsr t5_ch
        lda #'.'
        jsr t5_ch
        lda #'.'
        jsr t5_ch
        jmp g9_t5
; Zeile mit Vorzeichen A aus Datei X (0 A, CMI / 2 B, CMJ) an den Puffer
cm_out: pha
        txa
        STAL CMT2
        jsr t5_clr
        pla
        jsr t5_ch
        LDAL CMT2
        tax
        jsr cm_pab
        LDAL CMT2
        bne @b
        LDAL CMI
        asl
        tax
        LDALX CMOA
        STAL CMT
        LDALX CMLA
        bra @c
@b:     LDAL CMJ
        asl
        tax
        LDALX CMOB
        STAL CMT
        LDALX CMLB
@c:     cmp #60                 ; hoechstens 60 Zeichen
        bcc *+5
        lda #60
        clc
        ADCL CMT
        STAL CMK
        LDAL CMT
        tay
@l:     tya
        CMPL CMK
        bcs @e
        lda [PSRC],y
        and #$00FF
        cmp #9                  ; Tab -> Leerzeichen
        bne @t
        lda #' '
@t:     cmp #' '
        bcc @n
        jsr t5_ch
@n:     iny
        bra @l
@e:     jmp g9_t5

; Griffe freigeben
cm_free:
        ldx #CMHA
        jsr @f
        ldx #CMHB
        jsr @f
        ldx #CMHD
@f:     txa
        jsr x5_kb
        ldy #2
        lda [LP2],y
        ora [LP2]
        beq @r
        lda [LP2],y
        pha
        lda [LP2]
        pha
        TOOL $1002              ; DisposeHandle
        txa                     ; (TOOL kann LP2 aendern: neu)
        jsr x5_kb
        lda #0
        sta [LP2]
        ldy #2
        sta [LP2],y
@r:     rts

; ---------- Fenster ----------
cm_draw:
        lda #CM_W
        ldx #CM_H
        jsr x5_bg
        lda #WX+6
        sta SX
        lda #WY+16
        sta SY
        lda #CM_VIS
        STAL G9VIS
        lda #58
        STAL G9CW
        lda #1
        STAL CMCOL
        jsr g9_show
        lda #0
        STAL CMCOL
        rts
cm_key: lda KEYC
        cmp #$1B
        bne @1
        jmp g9_esc
@1:     cmp #$0B                ; hoch
        bne @2
        LDAL G9TOP
        beq @r
        dec a
        bra @s
@2:     cmp #$0A                ; runter
        bne @r
        LDAL G9NL
        sec
        sbc #CM_VIS
        bmi @r
        CMPL G9TOP
        beq @r
        bcc @r
        LDAL G9TOP
        inc a
@s:     STAL G9TOP
        CALL redraw_win
@r:     rts
; Test: Pfade stehen schon in CMPA/CMPB
xf_cm_test:
        lda #0
        STAL G9L
        STAL G9TOP
        jsr cm_run
        jsr g9_count
        lda #CMKIND
        ldx #CM_W
        ldy #CM_H
        jsr x5_open
        rtl
