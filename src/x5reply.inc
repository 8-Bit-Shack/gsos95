; ================================================================
; GS/OS95: E-Mail beantworten und Anhaenge speichern (Bank X5)
; Beim Zeigen einer Nachricht wird mitgeschnitten (MRCAP): Absender,
; Betreff und der Text als Zitat ("> "), umgesetzt nach Mac Roman.
; "Antworten" (about:email?re) setzt MRGO; die Hauptschleife oeffnet dann
; den Editor mit "An:", "Betreff: Re: ..." und dem Zitat (xf_ed_text).
; Anhaenge: pop://.../N?a=K speichert Teil K nach *:Downloads.
; MRCAP: 0 aus, 1 Kopfwert, 2 Zitat, 3 Datei
; ================================================================
MRMAX = 1800

; Absender und Betreff mitschneiden (Kopf ab MNBODY)
mr_head:
        lda #0
        STAL MRLEN
        STAL MRVALID
        STAL MRU
        lda #mn_hfrom
        jsr mn_hdr
        bcs @s
        lda #1
        STAL MRCAP
        jsr h5_hval
@s:     LDAL MRLEN
        STAL MRF1               ; Absender: 0..MRF1
        lda #mn_hsub
        jsr mn_hdr
        bcs @e
        lda #1
        STAL MRCAP
        jsr h5_hval
@e:     LDAL MRLEN
        STAL MRS1               ; Betreff: MRF1..MRS1
        lda #0
        STAL MRNEWS
        LDAL MNPR
        cmp #u5_hnews
        bne @m
        lda #1
        STAL MRNEWS
        lda #mn_hmid            ; News: Message-ID fuer References
        jsr mn_hdr
        bcs @m
        lda #1
        STAL MRCAP
        jsr h5_hval
@m:     LDAL MRLEN
        STAL MRM1               ; Message-ID: MRS1..MRM1
        lda #0
        STAL MRCAP
        rts
; Gruppe merken (fuer Antworten und neue Beitraege)
mr_sgrp:
        ldx #0
@l:     LDALX MNGRP
        STALX MRGRP
        inx
        inx
        cpx #82
        bcc @l
        rts
; Gruppe als Kopfzeile "Newsgroups: name" an MRED
mr_eng: lda #mr_tng
        jsr mr_es0
        LDAL MRGRP
        and #$00FF
        STAL X5E
        ldx #1
@g:     txa
        dec a
        CMPL X5E
        bcs @r
        LDALX MRGRP
        jsr mr_ec
        inx
        bra @g
@r:     lda #13
        jmp mr_ec
; neuer Beitrag: Editor mit "Newsgroups:" und leerem Betreff
mr_npost:
        lda #0
        STAL MREL
        jsr mr_eng
        lda #mr_tsub
        ldx #mr_tsub_en
        jsr mr_es
        LDAL MREL
        STAL MRCUR
        lda #13
        jsr mr_ec
        lda #13
        jsr mr_ec
        jmp mr_eto

; 2.4.12: neue E-Mail an den gewaehlten Eintrag des Adressbuchs
mr_eadr:
        lda #0
        STAL MREL
        lda #mr_tto
        ldx #mr_tto_en
        jsr mr_es
        LDAL ABS
        asl
        asl
        asl
        asl
        STAL X5E
        asl
        asl
        clc
        ADCL X5E                ; *80
        tax
        LDALX ABD+48
        and #$00FF
        tay
@l:     tya
        beq @e
        inx
        LDALX ABD+48
        jsr mr_ec
        dey
        bra @l
@e:     lda #13
        jsr mr_ec
        lda #mr_tsub
        ldx #mr_tsub_en
        jsr mr_es
        LDAL MREL
        STAL MRCUR
        lda #13
        jsr mr_ec
        lda #13
        jsr mr_ec
        jmp mr_eto

; nach dem Text: Zitat mitschneiden, Anhaenge auflisten
mr_body:
        LDAL MNHTML
        bne @a
        LDAL MRYQ
        tay
        lda #2
        STAL MRCAP
        lda #1
        STAL MRBOL
        lda #0
        STAL MRU
        jsr mn_text
        lda #0
        STAL MRCAP
@a:     lda #1
        STAL MRVALID
        LDAL MNMP               ; Anhaenge nur bei pop:// und multipart
        beq @r
        LDAL MNPR
        cmp #u5_hnews
        beq @r
        jsr mn_body0
        jsr mn_bstart
        lda #0
        STAL MNK
@p:     jsr mn_nbnd
        bcs @r
        INCL MNK
        tya
        STAL MNBODY
        jsr mr_fname            ; Dateiname? -> MNPV
        bcs @nx
        lda #mn_tatt            ; <p>Anhang: <a href="...N?a=K">name</a></p>
        ldx #mn_tatt_en
        jsr h5_zl
        jsr h5_url
        LDAL MNN
        jsr h5_num
        lda #mn_tatt2
        jsr h5_z
        LDAL MNK
        jsr h5_num
        lda #mn_tp2
        jsr h5_z
        ldx #0
@n:     txa
        CMPL MNPVL
        bcs @ne
        LDALX MNPV
        and #$00FF
        jsr h5_esc
        inx
        bra @n
@ne:    lda #nn_tend
        jsr h5_z
@nx:    LDAL MNBODY
        tay
        bra @p
@r:     rts

; Dateiname des Teils ab MNBODY (Content-Disposition filename=, sonst
; Content-Type name=) -> MNPV/MNPVL. C=1 keiner
mr_fname:
        lda #mn_hdisp
        jsr mn_hdr
        bcs @ct
        txa
        STAL X5E
        lda #mr_kfn
        jsr mr_pval
        bcc @r
@ct:    lda #mn_hctype
        jsr mn_hdr
        bcs @r
        txa
        STAL X5E
        lda #mr_kname
        jsr mr_pval
@r:     rts
mr_kfn:   .byte "filename=",0
mr_kname: .byte "name=",0
; Wert des Parameters (Name A, klein, 0 am Ende) im Bereich Y..X5E -> MNPV. C=1 fehlt
mr_pval:
        STAL X5H0
@l:     tya
        CMPL X5E
        bcs @no
        phy
        LDAL X5H0
        jsr x5_kb
        ldx #0
@c:     phy
        txy
        lda [LP2],y
        ply
        and #$00FF
        beq @hit
        STAL X5T
        BRD
        ora #$20
        CMPL X5T
        bne @nm
        iny
        inx
        bra @c
@nm:    ply
        iny
        bra @l
@no:    sec
        rts
@hit:   pla
        BRD
        cmp #'"'
        bne @g
        iny
@g:     lda #0
        STAL MNPVL
@gl:    tya
        CMPL X5E
        bcs @gx
        BRD
        cmp #'"'
        beq @gx
        cmp #';'
        beq @gx
        cmp #' '
        bcc @gx
        pha
        LDAL MNPVL
        cmp #60
        bcs @gf
        tax
        inc a
        STAL MNPVL
        pla
        sep #$20
        STALX MNPV
        rep #$20
        iny
        bra @gl
@gf:    pla
@gx:    LDAL MNPVL
        beq @no
        clc
        rts

; ---------- Mitschnitt: Byte A (UTF-8 -> Mac Roman), Datei-Modus ----------
mr_out: and #$00FF
        pha
        LDAL MRCAP
        cmp #3
        bne @t
        pla
        jmp mf_put
@t:     pla
        cmp #$80
        bcs @hi
        pha
        lda #0
        STAL MRU
        pla
        cmp #13
        beq @r
        cmp #10
        bne @ch
        lda #13
        jsr mr_put
        lda #1
        STAL MRBOL
@r:     rts
@ch:    cmp #9
        beq *+5
        jmp mr_cq
        lda #' '
        jmp mr_cq
@hi:    cmp #$C0
        bcc @cont
        STAL MRLD               ; Anfangsbyte: Zahl der Folgebytes
        and #$00E0
        cmp #$00C0
        bne @l3
        lda #1
        bra @lu
@l3:    LDAL MRLD
        and #$00F0
        cmp #$00E0
        bne @l4
        lda #2
        bra @lu
@l4:    lda #3
@lu:    STAL MRU
        rts
@cont:  sta MRCB_
        LDAL MRU
        beq @lat                ; ohne Anfang: Latin-1 ($80..$BF)
        dec a
        STAL MRU
        bne @w
        LDAL MRLD
        cmp #$C3
        bne @q
        ldx #0                  ; C3 xx -> Umlaut
@m:     LDALX mr_c3
        and #$00FF
        beq @q
        cmp MRCB_
        beq @f
        inx
        inx
        bra @m
@f:     LDALX mr_c3+1
        and #$00FF
        bra mr_cq
@lat:
@q:     lda #'?'
        bra mr_cq
@w:     rts
MRCB_ = C1                      ; (Direct Page, nur hier)
mr_c3:  .byte $A4,$8A, $B6,$9A, $BC,$9F, $84,$80, $96,$85, $9C,$86, $9F,$A7
        .byte $A9,$8E, $A8,$8F, $A0,$88, $A2,$89, $AB,$91, $AA,$90, $A7,$8D, 0
; Zeichen mit "> " am Zeilenanfang (Zitat)
mr_cq:  pha
        LDAL MRCAP
        cmp #2
        bne @n
        LDAL MRBOL
        beq @n
        lda #0
        STAL MRBOL
        lda #'>'
        jsr mr_put
        lda #' '
        jsr mr_put
@n:     pla
mr_put: phx
        pha
        LDAL MRLEN
        cmp #MRMAX
        bcs @r
        tax
        inc a
        STAL MRLEN
        lda 1,s
        sep #$20
        STALX MRTXT
        rep #$20
@r:     pla
        plx
        rts

; ---------- Antwort im Editor oeffnen (aus der Hauptschleife) ----------
mr_eopen:
        LDAL MRVALID
        bne *+3
        rts
        lda #0
        STAL MREL
        LDAL MRNEWS
        beq @mail
        jsr mr_eng
        jmp @sub
@mail:  lda #mr_tto             ; "An: " / "To: "
        ldx #mr_tto_en
        jsr mr_es
        LDAL MRF1               ; Adresse: zwischen < > oder alles
        STAL X5E
        ldx #0
@lt:    txa
        CMPL X5E
        bcs @all
        LDALX MRTXT
        and #$00FF
        cmp #'<'
        beq @in
        inx
        bra @lt
@in:    inx
@ia:    txa
        CMPL X5E
        bcs @fe
        LDALX MRTXT
        and #$00FF
        cmp #'>'
        beq @fe
        jsr mr_ec
        inx
        bra @ia
@all:   ldx #0
@a2:    txa
        CMPL X5E
        bcs @fe
        LDALX MRTXT
        jsr mr_ec
        inx
        bra @a2
@fe:    lda #13
        jsr mr_ec
@sub:   lda #mr_tsub
        ldx #mr_tsub_en
        jsr mr_es
        LDAL MRF1               ; "Re: " nur, wenn nicht schon da
        tax
        LDALX MRTXT
        ora #$2020
        cmp #$6572              ; "re"
        bne @re
        LDALX MRTXT+2
        and #$00FF
        cmp #':'
        beq @sb
@re:    lda #mr_tre
        jsr mr_es0
@sb:    LDAL MRF1
        tax
@s2:    txa
        CMPL MRS1
        bcs @se
        LDALX MRTXT
        jsr mr_ec
        inx
        bra @s2
@se:    lda #13
        jsr mr_ec
        LDAL MRNEWS             ; News: References: <id>
        beq @nr
        LDAL MRM1
        CMPL MRS1
        beq @nr
        lda #mr_tref
        jsr mr_es0
        LDAL MRS1
        tax
@r2:    txa
        CMPL MRM1
        bcs @r3
        LDALX MRTXT
        jsr mr_ec
        inx
        bra @r2
@r3:    lda #13
        jsr mr_ec
@nr:    lda #13
        jsr mr_ec
        LDAL MREL               ; Schreibmarke: leere Zeile fuer die Antwort
        STAL MRCUR
        lda #13
        jsr mr_ec
        lda #13
        jsr mr_ec
        LDAL MRM1               ; Zitat
        tax
@q:     txa
        CMPL MRLEN
        bcs @qe
        LDALX MRTXT
        jsr mr_ec
        inx
        bra @q
@qe:
mr_eto: lda #MRED               ; in den Editor
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        LDAL MRCUR
        tax
        LDAL MREL
        JSLF xf_ed_text
        rts
; Zeichen A ans Ende von MRED
mr_ec:  phx
        and #$00FF
        pha
        LDAL MREL
        cmp #MRMAX+300
        bcs @r
        tax
        inc a
        STAL MREL
        lda 1,s
        sep #$20
        STALX MRED
        rep #$20
@r:     pla
        plx
        rts
; Text A/X (Laengenbyte, Deutsch/Englisch) bzw. A (mr_es0) an MRED
mr_es:  ldy LANG
        beq mr_es0
        txa
mr_es0: phx
        jsr x5_kb
        lda [LP2]
        and #$00FF
        tax
        ldy #1
@l:     txa
        beq @r
        lda [LP2],y
        jsr mr_ec
        iny
        dex
        bra @l
@r:     plx
        rts

; ---------- Anhang speichern: pop://.../N?a=K ----------
; "?a=" im Pfad? A = K (0 = nein)
mn_patt:
        ldy #WB_PATH
        BRD
        clc
        adc #WB_PATH+1
        STAL X5E
        ldy #WB_PATH+1
@l:     tya
        CMPL X5E
        bcs @no
        BRD
        iny
        cmp #'?'
        bne @l
        BRD
        ora #$20
        cmp #'a'
        bne @no
        iny
        iny
        jsr mn_dnum
        STAL MNATT
        rts
@no:    lda #0
        STAL MNATT
        rts

mp_att: lda #$7E00              ; viel Platz fuer die Nachricht
        STAL MNLIMX
        jsr x5n_q0
        lda #mn_cretr
        jsr x5n_qs
        LDAL MNN
        jsr x5n_qn
        jsr x5n_send
        bcs @nx
        lda #1
        jsr x5n_rd
@nx:    php
        pha
        lda #0
        STAL MNLIMX
        pla
        plp
        bcc *+3
        rts
        cmp #'+'
        beq @ok
@nf:    lda #mn_tnoatt
        ldx #mn_tnoatt_en
        jmp mn_err
@ok:    jsr mn_body0
        jsr mn_ctype
        LDAL MNMP
        beq @nf
        jsr mn_bstart
        lda #0
        STAL MNK
@p:     jsr mn_nbnd
        bcs @nf
        INCL MNK
        CMPL MNATT
        bne @p
        tya                     ; Teil K: Kopf, Kodierung, Name
        STAL MNBODY
        lda #0
        STAL MNENC
        lda #mn_hcte
        jsr mn_hdr
        bcs @fn
        jsr mn_enc
@fn:    jsr mr_fname
        bcc @nm
        lda #mr_dnm             ; ohne Namen: ANHANG
        jsr x5_kb
        ldy #0
@dn:    lda [LP2],y
        and #$00FF
        beq @dn2
        sep #$20
        tyx
        STALX MNPV
        rep #$20
        iny
        bra @dn
@dn2:   tya
        STAL MNPVL
@nm:    jsr mf_open
        bcc @w
        lda #mn_tnosave
        ldx #mn_tnosave_en
        jsr h5_begin
        jsr h5_zl
        jmp h5_fin
@w:     jsr mn_bstart           ; Text des Teils entschluesselt in die Datei
        lda #3
        STAL MRCAP
        lda #1
        STAL MNHTML
        jsr mn_text
        lda #0
        STAL MRCAP
        jsr mf_close
        jsr h5_begin            ; Ergebnis
        lda #mn_tsaved
        ldx #mn_tsaved_en
        jsr h5_zl
        ldx #0
@pn:    txa
        CMPL MFPATH
        bcs @pe
        LDALX MFPATH+2
        and #$00FF
        jsr h5_esc
        inx
        bra @pn
@pe:    lda #fp_tok2
        jsr h5_z
        LDAL MFT
        jsr h5_num
        lda #fp_tby
        jsr h5_z
        lda #mn_tp1
        jsr h5_z
        jsr h5_url
        LDAL MNN
        jsr h5_num
        lda #mn_tp2
        jsr h5_z
        lda #mn_tback3
        ldx #mn_tback3_en
        jsr h5_zl
        lda #nn_tend
        jsr h5_z
        jmp h5_fin
mr_dnm: .byte "ANHANG",0

; Datei *:Downloads:NAME (ProDOS-tauglich) anlegen und oeffnen. C=1 Fehler
mf_open:
        ldx #0                  ; "*:Downloads"
@c:     LDALX mf_dir+2
        sep #$20
        STALX MFPATH+2
        rep #$20
        inx
        cpx #11
        bcc @c
        lda #11
        STAL MFPATH
        jsr mf_pb               ; Ordner anlegen (Fehler egal)
        lda #5
        STAL MFPB
        lda #$00C3
        STAL MFPB+6
        lda #$000F
        STAL MFPB+8
        lda #0
        STAL MFPB+10
        STAL MFPB+12
        lda #$000D
        STAL MFPB+14
        lda #$2001
        ldx #MFPB
        jsr x5_gsos
        lda #':'                ; Name: Buchstaben, Ziffern, Punkt; hoechstens 15
        jsr mf_pc
        lda #0
        STAL MNK
        tax
@n:     txa
        CMPL MNPVL
        bcs @ne
        LDAL MNK
        cmp #15
        bcs @ne
        LDALX MNPV
        and #$00FF
        jsr x5_lower
        cmp #'a'
        bcc @nd
        cmp #'z'+1
        bcs @np
        and #$00DF              ; gross
        bra @ok
@nd:    cmp #'0'
        bcc @np
        cmp #'9'+1
        bcs @np
        pha                     ; Ziffer vorn: A davor
        LDAL MNK
        bne @d1
        lda #'A'
        jsr mf_pc
        INCL MNK
@d1:    pla
        bra @ok
@np:    lda #'.'
        pha
        LDAL MNK
        bne @d2
        pla
        lda #'A'
        bra @ok
@d2:    pla
@ok:    jsr mf_pc
        INCL MNK
        inx
        bra @n
@ne:    jsr mf_pb               ; Datei anlegen ($06), oeffnen
        lda #4
        STAL MFPB
        lda #$00C3
        STAL MFPB+6
        lda #$0006
        STAL MFPB+8
        lda #0
        STAL MFPB+10
        STAL MFPB+12
        lda #$2001
        ldx #MFPB
        jsr x5_gsos
        lda #MFPATH
        STAL MFPB+4
        phk
        phk
        pla
        and #$00FF
        STAL MFPB+6
        lda #2
        STAL MFPB
        lda #$2010
        ldx #MFPB
        jsr x5_gsos
        bcs @r
        LDAL MFPB+2
        STAL MFREF
        lda #0
        STAL MFN
        STAL MFT
        STAL MFT+2
        lda #2                  ; SetEOF 0 (falls es die Datei schon gab)
        jsr mf_seteof
        clc
@r:     rts
mf_dir: .word 11
        .byte "*:Downloads"
; Zeichen A an MFPATH
mf_pc:  phx
        pha
        LDAL MFPATH
        tax
        inc a
        STAL MFPATH
        pla
        sep #$20
        STALX MFPATH+2
        rep #$20
        plx
        rts
; Parameterblock: Pfad bei +2
mf_pb:  lda #MFPATH
        STAL MFPB+2
        phk
        phk
        pla
        and #$00FF
        STAL MFPB+4
        rts
mf_seteof:
        lda #3
        STAL MFPB
        LDAL MFREF
        STAL MFPB+2
        lda #0
        STAL MFPB+4
        STAL MFPB+6
        STAL MFPB+8
        lda #$2018
        ldx #MFPB
        jmp x5_gsos
; Byte A in die Datei (Puffer 512)
mf_put: phx
        phy
        and #$00FF
        pha
        LDAL MFN
        tax
        pla
        sep #$20
        STALX MFB
        rep #$20
        INCL MFN
        INCL MFT
        bne @c
        INCL MFT+2
@c:     LDAL MFN
        cmp #512
        bcc @r
        jsr mf_flush
@r:     ply
        plx
        rts
mf_flush:
        LDAL MFN
        beq @r
        lda #4                  ; Write
        STAL MFPB
        LDAL MFREF
        STAL MFPB+2
        lda #MFB
        STAL MFPB+4
        phk
        phk
        pla
        and #$00FF
        STAL MFPB+6
        LDAL MFN
        STAL MFPB+8
        lda #0
        STAL MFPB+10
        lda #$2013
        ldx #MFPB
        jsr x5_gsos
        lda #0
        STAL MFN
@r:     rts
mf_close:
        jsr mf_flush
        lda #1
        STAL MFPB
        LDAL MFREF
        STAL MFPB+2
        lda #$2014
        ldx #MFPB
        jmp x5_gsos

MRCAP:  .res 2
MRNEWS: .res 2
MRM1:   .res 2
MRGRP:  .res 82
MRGO:   .res 2
MRVALID: .res 2
MRLEN:  .res 2
MRF1:   .res 2
MRS1:   .res 2
MRYQ:    .res 2
MRBOL:  .res 2
MRU:    .res 2
MRLD:   .res 2
MREL:   .res 2
MRCUR:  .res 2
MNLIMX: .res 2
MNATT:  .res 2
MNPV:   .res 64
MNPVL:  .res 2
MFPB:   .res 18
MFREF:  .res 2
MFN:    .res 2
MFT:    .res 4
MFPATH: .res 2+82
MFB:    .res 512
MRTXT:  .res MRMAX+2
MRED:   .res MRMAX+302
