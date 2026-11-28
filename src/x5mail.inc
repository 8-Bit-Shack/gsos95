; ================================================================
; GS/OS95: E-Mail-Konto (about:email), Versand per SMTP aus dem Editor
; (Apfel-M), Newsserver. Bank X5.
; Konto in *:SYSTEM:GSOS95.MAIL, Zeilen "schluessel=wert".
; Versand: Editortext "An: ...", "Betreff: ...", Leerzeile, Text.
; AUTH LOGIN, wenn ein Name eingetragen ist; Port 465 verschluesselt mit
; der CoGS-Karte (TLS), sonst unverschluesselt (25, 587).
; ================================================================
MAF_N  = 8                      ; Felder
MAF_SZ = 50                     ; je Feld: Laenge + bis 48 Zeichen

; ---------- Konto laden / speichern ----------
ma_load:
        ldx #0                  ; leeren
        lda #0
@z:     STALX MAFLD
        inx
        inx
        cpx #MAF_N*MAF_SZ
        bcc @z
        jsr ma_pb
        lda #2                  ; Open
        STAL MAPB
        lda #$2010
        ldx #MAPB
        jsr x5_gsos
        bcc *+3
        rts
        LDAL MAPB+2
        STAL MAREF
        lda #4                  ; Read
        STAL MAPB
        LDAL MAREF
        STAL MAPB+2
        lda #MABUF
        STAL MAPB+4
        phk
        phk
        pla
        and #$00FF
        STAL MAPB+6
        lda #500
        STAL MAPB+8
        lda #0
        STAL MAPB+10
        STAL MAPB+12
        lda #$2012
        ldx #MAPB
        jsr x5_gsos
        LDAL MAPB+12
        bcc *+5
        lda #0
        STAL MALEN
        jsr ma_close
        ; Zeilen "schluessel=wert"
        lda #MABUF
        jsr x5_kb
        ldy #0
@ln:    tya
        CMPL MALEN
        bcs @r
        jsr ma_key              ; Schluessel bei Y -> X = Feld, Y hinter '='
        bcs @sk
        jsr ma_fadr             ; Wert bis Zeilenende
@v:     tya
        CMPL MALEN
        bcs @r
        lda [LP2],y
        and #$00FF
        cmp #13
        beq @nl
        cmp #10
        beq @nl
        jsr ma_put
        iny
        bra @v
@sk:    tya                     ; Zeile ueberspringen
        CMPL MALEN
        bcs @r
        lda [LP2],y
        and #$00FF
        cmp #13
        beq @nl
        iny
        bra @sk
@nl:    iny
        bra @ln
@r:     rts
ma_close:
        lda #1
        STAL MAPB
        LDAL MAREF
        STAL MAPB+2
        lda #$2014
        ldx #MAPB
        jmp x5_gsos
; Parameterblock: Pfad (fuer Open/Create)
ma_pb:  lda #MAPATH
        STAL MAPB+4
        phk
        phk
        pla
        and #$00FF
        STAL MAPB+6
        rts
; Schluessel ab [LP2],y (bis '=') in der Tabelle? C=0: X = Feld, Y hinter '='
ma_key: lda #0
        STAL X5K
@k:     LDAL X5K
        cmp #MAF_N
        bcs @no
        asl
        tax
        LDALX ma_keys           ; Schluessel (Laenge + Text) ueber [PDST]
        sta PDST
        phk
        phk
        pla
        and #$00FF
        sta PDST+2
        lda [PDST]
        and #$00FF
        STAL X5H0
        phy
        ldx #0
@c:     txa
        CMPL X5H0
        bcs @end
        phy
        txy
        iny
        lda [PDST],y
        ply
        and #$00FF
        STAL X5T
        lda [LP2],y
        and #$00FF
        ora #$20
        CMPL X5T
        bne @nx
        iny
        inx
        bra @c
@end:   lda [LP2],y
        and #$00FF
        cmp #'='
        bne @nx
        iny
        pla                     ; (gemerktes Y weg)
        LDAL X5K
        tax
        clc
        rts
@nx:    ply
        INCL X5K
        bra @k
@no:    sec
        rts
; Feld X -> MAFP = Anfang des Feldes (Laengenbyte), Feld leeren
ma_fadr:
        txa
        ldx #MAF_SZ
        CALL gmul
        STAL MAFP
        tax
        lda #0
        sep #$20
        STALX MAFLD
        rep #$20
        rts
; Zeichen A an Feld MAFP
ma_put: phx
        pha
        LDAL MAFP
        tax
        LDALX MAFLD
        and #$00FF
        cmp #MAF_SZ-2
        bcs @r
        inc a
        sep #$20
        STALX MAFLD
        rep #$20
        clc
        ADCL MAFP
        tax
        lda 1,s
        sep #$20
        STALX MAFLD
        rep #$20
@r:     pla
        plx
        rts
ma_keys: .addr mk_pop, mk_smtp, mk_user, mk_pass, mk_from, mk_news, mk_nuser, mk_npass
mk_pop:   .byte 3,"pop"
mk_smtp:  .byte 4,"smtp"
mk_user:  .byte 4,"user"
mk_pass:  .byte 4,"pass"
mk_from:  .byte 4,"from"
mk_news:  .byte 4,"news"
mk_nuser: .byte 5,"nuser"
mk_npass: .byte 5,"npass"
MAPATH: .word 20
        .byte "*:SYSTEM:GSOS95.MAIL"

ma_save:
        lda #0                  ; Text bauen
        STAL MALEN
        lda #0
        STAL X5K
@f:     LDAL X5K
        cmp #MAF_N
        bcs @w
        asl
        tax
        LDALX ma_keys
        jsr x5_kb
        lda [LP2]
        and #$00FF
        STAL X5T
        ldy #1
@kc:    tya
        dec a
        CMPL X5T
        bcs @kq
        lda [LP2],y
        jsr ma_bc
        iny
        bra @kc
@kq:    lda #'='
        jsr ma_bc
        LDAL X5K
        ldx #MAF_SZ
        CALL gmul
        tax
        LDALX MAFLD
        and #$00FF
        STAL X5T
@vc:    LDAL X5T
        beq @ve
        inx
        LDALX MAFLD
        jsr ma_bc
        DECL X5T
        bra @vc
@ve:    lda #13
        jsr ma_bc
        INCL X5K
        bra @f
@w:     lda #MAPATH             ; Create (Fehler egal), Open, Write, SetEOF, Close
        STAL MAPB+2
        phk
        phk
        pla
        and #$00FF
        STAL MAPB+4
        lda #3
        STAL MAPB
        lda #$00C3
        STAL MAPB+6
        lda #$0004
        STAL MAPB+8
        lda #$2001
        ldx #MAPB
        jsr x5_gsos
        jsr ma_pb
        lda #2
        STAL MAPB
        lda #$2010
        ldx #MAPB
        jsr x5_gsos
        bcc *+3
        rts
        LDAL MAPB+2
        STAL MAREF
        lda #4
        STAL MAPB
        LDAL MAREF
        STAL MAPB+2
        lda #MABUF
        STAL MAPB+4
        phk
        phk
        pla
        and #$00FF
        STAL MAPB+6
        LDAL MALEN
        STAL MAPB+8
        lda #0
        STAL MAPB+10
        lda #$2013
        ldx #MAPB
        jsr x5_gsos
        lda #3
        STAL MAPB
        LDAL MAREF
        STAL MAPB+2
        lda #0
        STAL MAPB+4
        STAL MAPB+8
        LDAL MALEN
        STAL MAPB+6
        lda #$2018
        ldx #MAPB
        jsr x5_gsos
        jmp ma_close
; Zeichen A an MABUF
ma_bc:  phx
        and #$00FF
        pha
        LDAL MALEN
        cmp #500
        bcs @r
        tax
        lda 1,s
        sep #$20
        STALX MABUF
        rep #$20
        INCL MALEN
@r:     pla
        plx
        rts

; Laenge von Feld A -> A (Z=1 leer)
ma_flen:
        ldx #MAF_SZ
        CALL gmul
        tax
        LDALX MAFLD
        and #$00FF
        rts

; ---------- about:email ----------
; C=0: Seite ab 0 in der Pufferbank (HO = Ende); BBSGO = 1: WB_TURL laden
xf_mail_cmd:
        jsr ma_load
        jsr x5n_ptr
        lda #0
        STAL MASAVED
        ldy #WB_TURL            ; '?' suchen
        BRD
        clc
        adc #WB_TURL+1
        STAL X5E
        ldy #WB_TURL+1
@q:     tya
        CMPL X5E
        bcs @page
        BRD
        iny
        cmp #'?'
        bne @q
        BRD                     ; ?inbox / ?news
        ora #$20
        cmp #'i'
        bne @q2
        jmp ma_inbox
@q2:    cmp #'r'                ; ?re: Antwort im Editor
        bne @q3
        lda #1
        STAL MRGO
        jsr x5n_ptr
        stz HPLAIN
        stz HO
        lda #ma_tre
        ldx #ma_tre_en
        jsr h5_zl
        clc
        rtl
@q3:    cmp #'n'
        bne @pairs
        iny
        BRD
        dey
        ora #$20
        cmp #'p'                ; ?np: neuer Beitrag im Editor
        bne @q4
        lda #2
        STAL MRGO
        jsr x5n_ptr
        stz HPLAIN
        stz HO
        lda #ma_tnp
        ldx #ma_tnp_en
        jsr h5_zl
        clc
        rtl
@q4:    cmp #'e'
        bne @pairs
        jmp ma_news
@pairs: jsr ma_query
        LDAL MASAVED
        beq @page
        jsr ma_save
@page:  jsr ma_page
        clc
        rtl

; "schluessel=wert&..." ab Y bis X5E (Werte %xx und + entschluesselt)
ma_query:
        lda #MAQK               ; Schluessel in MAQK sammeln (fuer ma_key)
        jsr x5_kb
@p:     tya
        CMPL X5E
        bcc *+3
        rts
        ldx #0
@k:     tya
        CMPL X5E
        bcs @kx
        BRD
        cmp #'&'
        beq @kx
        sep #$20
        STALX MAQK
        rep #$20
        iny
        inx
        cmp #'='
        beq @kx
        cpx #12
        bcc @k
@kx:    phy
        lda #MAQK
        jsr x5_kb
        ldy #0
        jsr ma_key
        ply
        bcs @skip
        jsr ma_fadr
        lda #1
        STAL MASAVED
@v:     tya
        CMPL X5E
        bcs @r
        BRD
        cmp #'&'
        beq @amp
        cmp #'+'
        bne @pc
        lda #' '
        bra @put
@pc:    cmp #'%'
        bne @put
        iny
        jsr x5_hex2
@put:   jsr ma_put
        iny
        bra @v
@skip:  tya                     ; Paar ohne bekannten Schluessel
        CMPL X5E
        bcs @r
        BRD
        iny
        cmp #'&'
        bne @skip
        jmp @p
@amp:   iny
        jmp @p
@r:     rts

; Seite mit Formular
ma_page:
        jsr x5n_ptr
        stz HPLAIN
        stz HO
        lda #ma_t1
        ldx #ma_t1_en
        jsr h5_zl
        LDAL MASAVED
        beq @ns
        lda #ma_tsv
        ldx #ma_tsv_en
        jsr h5_zl
@ns:    lda #ma_tform
        jsr h5_z
        lda #0
        STAL X5K
@f:     LDAL X5K
        cmp #MAF_N
        bcc *+5
        jmp @fe
        asl
        tax
        lda LANG
        beq @d
        LDALX ma_lab_en
        bra @l
@d:     LDALX ma_lab
@l:     jsr h5_z
        lda #ma_tin1            ; <input name="
        jsr h5_z
        LDAL X5K
        asl
        tax
        LDALX ma_keys
        jsr x5_kb
        lda [LP2]
        and #$00FF
        tax
        ldy #1
@kn:    lda [LP2],y
        and #$00FF
        jsr h5_c
        iny
        dex
        bne @kn
        lda #ma_tin2            ; " size=30 value="
        jsr h5_z
        LDAL X5K
        ldx #MAF_SZ
        CALL gmul
        tax
        LDALX MAFLD
        and #$00FF
        STAL X5T
@vc:    LDAL X5T
        beq @ve
        inx
        LDALX MAFLD
        and #$00FF
        jsr h5_esc
        DECL X5T
        bra @vc
@ve:    lda #ma_tin3            ; "></p>
        jsr h5_z
        INCL X5K
        jmp @f
@fe:    lda #ma_t2
        ldx #ma_t2_en
        jmp h5_zl
ma_lab:    .addr ma_lpop, ma_lsmtp, ma_luser, ma_lpass, ma_lfrom, ma_lnews, ma_lnuser, ma_lnpass
ma_lab_en: .addr ma_lpop_en, ma_lsmtp_en, ma_luser_en, ma_lpass_en, ma_lfrom_en, ma_lnews_en, ma_lnuser_en, ma_lnpass_en

; Posteingang: WB_TURL = pop[s]://name:pw@server/, dann laden
ma_inbox:
        lda #0
        jsr ma_flen
        bne @ok
        jsr ma_page
        clc
        rtl
@ok:    lda #0                  ; Port 995: pops://
        jsr ma_port
        ldx #u5_ppop
        cmp #995
        bne @p
        ldx #u5_ppops
@p:     lda #2                  ; Anmeldung: Feld 2 (Name) und 3 (Passwort)
        ldy #3
        jsr ma_turl
        lda #1
        sta BBSGO
        stz HO
        clc
        rtl
; Newsserver: WB_TURL = news://[name:pw@]server/
ma_news:
        lda #5
        jsr ma_flen
        bne @ok
        jsr ma_page
        clc
        rtl
@ok:    ldx #u5_pnews
        lda #6
        ldy #7
        jsr ma_turl
        lda #1
        sta BBSGO
        stz HO
        clc
        rtl
; WB_TURL = Praefix X + Feld A ':' Feld Y '@' + Server (Feld 0 bzw. 5) + "/"
ma_turl:
        phy
        pha
        phx
        ldy #WB_TURL
        lda #0
        BWR
        pla                     ; Praefix
        jsr x5_kb
        lda [LP2]
        and #$00FF
        tax
        ldy #1
@p:     lda [LP2],y
        and #$00FF
        jsr x5_tbc
        iny
        dex
        bne @p
        pla                     ; Name
        sta MATU
        jsr ma_flen
        beq @nn
        lda MATU
        jsr ma_tenc
        lda #':'
        jsr x5_tbc
        lda 1,s
        jsr ma_tenc
        lda #'@'
        jsr x5_tbc
@nn:    ply                     ; (Passwortfeld weg)
        lda MATU                ; Server: Name 2 -> 0, Name 6 -> 5
        cmp #6
        lda #0
        bcc @s
        lda #5
@s:     jsr ma_tcp
        lda #'/'
        jmp x5_tbc
MATU = C1                       ; (Direct Page, nur hier)
; Feld A an WB_TURL: unveraendert (ma_tcp) bzw. mit %xx (ma_tenc)
ma_tcp: pha
        lda #0
        STAL MAENC
        pla
        bra ma_ty
ma_tenc:
        pha
        lda #1
        STAL MAENC
        pla
ma_ty:  ldx #MAF_SZ
        CALL gmul
        tax
        LDALX MAFLD
        and #$00FF
        STAL X5T
@l:     LDAL X5T
        beq @r
        inx
        LDALX MAFLD
        and #$00FF
        pha
        LDAL MAENC
        beq @raw
        lda 1,s
        jsr url_ok5
        bcs @raw
        lda #'%'
        jsr x5_tbc
        lda 1,s
        lsr
        lsr
        lsr
        lsr
        jsr ma_hx
        jsr x5_tbc
        lda 1,s
        and #$000F
        jsr ma_hx
        jsr x5_tbc
        pla
        bra @n
@raw:   pla
        jsr x5_tbc
@n:     DECL X5T
        bra @l
@r:     rts
ma_hx:  cmp #10
        bcc @d
        adc #'A'-11
        rts
@d:     adc #'0'
        rts
; unveraendert in einer Adresse? C=1 ja
url_ok5:
        cmp #'0'
        bcc @s
        cmp #'9'+1
        bcc @y
        cmp #'A'
        bcc @n
        cmp #'Z'+1
        bcc @y
        cmp #'a'
        bcc @s
        cmp #'z'+1
        bcc @y
@s:     cmp #'-'
        beq @y
        cmp #'.'
        beq @y
        cmp #'_'
        beq @y
@n:     clc
        rts
@y:     sec
        rts
; Port im Feld A ("server:port") -> A (0 = keiner)
ma_port:
        ldx #MAF_SZ
        CALL gmul
        tax
        LDALX MAFLD
        and #$00FF
        STAL X5T
        lda #0
        STAL X5H0
@l:     LDAL X5T
        beq @r
        inx
        DECL X5T
        LDALX MAFLD
        and #$00FF
        cmp #':'
        bne @l
@d:     LDAL X5T                ; Ziffern
        beq @r
        inx
        DECL X5T
        LDALX MAFLD
        and #$00FF
        sec
        sbc #'0'
        cmp #10
        bcs @r
        pha
        LDAL X5H0
        asl
        asl
        clc
        ADCL X5H0
        asl
        clc
        adc 1,s
        STAL X5H0
        pla
        bra @d
@r:     LDAL X5H0
        rts

; ================================================================
; Versand aus dem Editor (Apfel-M). A = 0 gesendet, 1 kein Konto,
; 2 kein Empfaenger, 3 Netzfehler, 4 Server lehnt ab, 5 Anmeldung
; abgelehnt, 6 Port 465/563 braucht eine TLS-Karte, 7 Beitrag gesendet,
; 8 Server erlaubt kein Schreiben, 9 kein News-Server, 10 Anhang fehlt
; ================================================================
xf_mail_send:
        jsr ma_load
        lda #1                  ; SMTP-Server?
        jsr ma_flen
        bne @a
        lda #1
        rtl
@a:     lda EDP                 ; Editortext
        sta PDST
        lda EDP+2
        sta PDST+2
        jsr ms_parse
        LDAL MSSUB
        and #$00FF
        STAL MSSUBL
        LDAL MSTO
        and #$00FF
        STAL MSTOL
        LDAL MSNG               ; "Newsgroups:" -> Beitrag per NNTP
        and #$00FF
        STAL MSNGL
        beq @ml
        lda #5
        jsr ma_flen
        bne @ns
        lda #9
        rtl
@ns:    lda #5
        STAL MSSRV
        lda #119
        bra @b
@ml:    LDAL MSTO
        and #$00FF
        bne @mb
        lda #2
        rtl
@mb:    lda #1
        STAL MSSRV
        lda #25
@b:     STAL MSPORT
        JSLF xf_net_mem
        bcc @c
        lda #3
        rtl
@c:     jsr ms_aopen            ; Anhang oeffnen (falls angegeben)
        bcc @c2
        lda #10
        rtl
@c2:    jsr ms_run
        pha
        jsr ms_aclose
        pla
        rtl
ms_run: jsr x5n_ptr
        LDAL MSSRV              ; WB_HOST = Server ohne Port
        jsr ma_whost
        LDAL MSSRV
        jsr ma_port
        beq @p
        STAL MSPORT
@p:     JSLF xf_net_start
        bcs @ne
        jsr x5n_ptr
        stz NTLS
        LDAL MSPORT
        cmp #465
        beq @t5
        cmp #563
        bne @nt
@t5:    lda NCAPS
        and #CAP_TLS
        bne @tl
        lda #6
        rts
@tl:    lda #1
        sta NTLS
@nt:    lda NCAPS
        and #CAP_NAME
        bne @rs
        JSLF xf_net_resolve
        bcs @ne
@rs:    LDAL MSPORT
        sta DPORT
        JSLF xf_tcp_open
        bcc @go
@ne:    lda #3
        rts
@go:    LDAL MSNGL
        beq @sm
        jsr ms_news
        bra @cl
@sm:    jsr ms_dialog
@cl:    pha
        JSLF xf_tcp_close
        pla
        rts

; Server (Feld A) ohne ":port" nach WB_HOST
ma_whost:
        ldx #MAF_SZ
        CALL gmul
        tax
        LDALX MAFLD
        and #$00FF
        STAL X5T
        ldy #WB_HOST
        lda #0
        BWR
@l:     LDAL X5T
        beq @r
        inx
        DECL X5T
        LDALX MAFLD
        and #$00FF
        cmp #':'
        beq @r
        phx
        pha
        ldy #WB_HOST
        BRD
        inc a
        BWR
        clc
        adc #WB_HOST
        tay
        pla
        BWR
        plx
        bra @l
@r:     rts

; Editortext: "An:"/"To:" -> MSTO, "Betreff:"/"Subject:" -> MSSUB, Text ab MSBODY
ms_parse:
        lda #0
        STAL MSTO
        STAL MSSUB
        STAL MSNG
        STAL MSREF
        STAL MSATT
        lda EDLEN
        STAL MSBODY
        ldy #0
@ln:    cpy EDLEN
        bcc *+3
        rts
        lda [PDST],y            ; Leerzeile: Text beginnt dahinter
        and #$00FF
        cmp #13
        bne @h
        iny
        tya
        STAL MSBODY
        rts
@h:     ldx #ms_kto
        jsr ms_key
        bcs @h2
        ldx #MSTO
        bra @val
@h2:    ldx #ms_kto2
        jsr ms_key
        bcs @h3
        ldx #MSTO
        bra @val
@h3:    ldx #ms_ksub
        jsr ms_key
        bcs @h4
        ldx #MSSUB
        bra @val
@h4:    ldx #ms_ksub2
        jsr ms_key
        bcs @h5
        ldx #MSSUB
        bra @val
@h5:    ldx #0                  ; Newsgroups/References/Anhang
@h6:    phx
        LDALX ms_kx
        tax
        jsr ms_key
        bcc @h7
        plx
        inx
        inx
        cpx #8
        bcc @h6
        bra @sk
@h7:    plx
        LDALX ms_kf
        tax
@val:   txa                     ; Wert (ohne Leerzeichen vorn) ins Feld X
        STAL MSF
@sp:    lda [PDST],y
        and #$00FF
        cmp #' '
        bne @v
        iny
        bra @sp
@v:     cpy EDLEN
        bcs @nl
        lda [PDST],y
        and #$00FF
        cmp #13
        beq @nl
        pha                     ; Feld ueber [LP2] (diese Bank)
        LDAL MSF
        jsr x5_kb
        lda [LP2]
        and #$00FF
        cmp #78
        bcs @vf
        inc a
        sep #$20
        sta [LP2]
        rep #$20
        phy
        tay
        lda 3,s
        sep #$20
        sta [LP2],y
        rep #$20
        ply
        pla
        iny
        bra @v
@vf:    pla
        iny
        bra @v
@sk:    cpy EDLEN               ; andere Kopfzeile: weiter
        bcs @r
        lda [PDST],y
        and #$00FF
        iny
        cmp #13
        bne @sk
        jmp @ln
@nl:    iny
        jmp @ln
@r:     rts
; steht ab Y der Schluessel X (Laenge + Text, klein)? C=0: Y dahinter
ms_key: phy
        txa
        jsr x5_kb
        lda [LP2]
        and #$00FF
        STAL X5T
        ldx #1
@l:     txa
        dec a
        CMPL X5T
        bcs @y
        lda [PDST],y
        and #$00FF
        ora #$20
        sta MSKC
        phy
        txy
        lda [LP2],y
        ply
        and #$00FF
        cmp MSKC
        bne @n
        iny
        inx
        bra @l
@y:     pla
        clc
        rts
@n:     ply
        sec
        rts
MSKC = C2                       ; (Direct Page, nur hier)
ms_kto:   .byte 3,"an:"
ms_kto2:  .byte 3,"to:"
ms_ksub:  .byte 8,"betreff:"
ms_ksub2: .byte 8,"subject:"
ms_kng:   .byte 11,"newsgroups:"
ms_kref:  .byte 11,"references:"
ms_katt:  .byte 7,"anhang:"
ms_katt2: .byte 7,"attach:"
ms_kx:    .addr ms_kng, ms_kref, ms_katt, ms_katt2
ms_kf:    .addr MSNG, MSREF, MSATT, MSATT

; SMTP-Dialog. A = Ergebnis (siehe oben)
ms_dialog:
        lda #2
        jsr x5n_rd
        bcs @ne
        jsr x5n_code
        cmp #220
        bne @rej
        jsr x5n_q0              ; EHLO, sonst HELO
        lda #ms_cehlo
        jsr x5n_qs
        jsr ms_cmd
        bcs @ne
        cmp #250
        beq @auth
        jsr x5n_q0
        lda #ms_chelo
        jsr x5n_qs
        jsr ms_cmd
        bcs @ne
        cmp #250
        bne @rej
@auth:  lda #2                  ; Name eingetragen: AUTH LOGIN
        jsr ma_flen
        beq @from
        jsr x5n_q0
        lda #ms_cauth
        jsr x5n_qs
        jsr ms_cmd
        bcs @ne
        cmp #334
        bne @aerr
        jsr x5n_q0
        lda #2
        jsr ms_qb64
        jsr ms_cmd
        bcs @ne
        cmp #334
        bne @aerr
        jsr x5n_q0
        lda #3
        jsr ms_qb64
        jsr ms_cmd
        bcs @ne
        cmp #235
        beq @from
@aerr:  lda #5
        rts
@ne:    lda #3
        rts
@rej:   lda #4
        rts
@from:  jsr x5n_q0              ; MAIL FROM:<absender>
        lda #ms_cfrom
        jsr x5n_qs
        jsr ms_qfrom
        lda #'>'
        jsr x5n_qc
        jsr ms_cmd
        bcs @ne
        cmp #250
        bne @rej
        lda #0                  ; RCPT TO je Adresse (, oder ; getrennt)
        STAL MSIX
@rc:    jsr ms_naddr
        bcs @data
        jsr x5n_q0
        lda #ms_crcpt
        jsr x5n_qs
        jsr ms_qaddr
        lda #'>'
        jsr x5n_qc
        jsr ms_cmd
        bcs @ne
        cmp #250
        beq @rc
        cmp #251
        beq @rc
        bra @rej
@data:  jsr x5n_q0
        lda #ms_cdata
        jsr x5n_qs
        jsr ms_cmd
        bcs @ne
        cmp #354
        bne @rej
        jsr ms_body
        bcs @ne
        lda #2
        jsr x5n_rd
        bcs @ne
        jsr x5n_code
        cmp #250
        bne @rej
        jsr x5n_q0
        lda #mn_cquit
        jsr x5n_qs
        jsr x5n_send
        lda #0
        rts
; senden, Antwort lesen -> A = Code. C=1 Netzfehler
ms_cmd: jsr x5n_send
        bcs @r
        lda #2
        jsr x5n_rd
        bcs @r
        jsr x5n_code
        clc
@r:     rts
; Absender (Feld 4, sonst Name)
ms_qfrom:
        lda #4
        jsr ma_flen
        bne @f
        lda #2
        bra @q
@f:     lda #4
@q:
; Feld A unveraendert an den Befehl
ms_qfld:
        ldx #MAF_SZ
        CALL gmul
        tax
        LDALX MAFLD
        and #$00FF
        STAL X5T
@l:     LDAL X5T
        beq @r
        inx
        LDALX MAFLD
        and #$00FF
        jsr x5n_qc
        DECL X5T
        bra @l
@r:     rts
; naechste Adresse aus MSTO ab MSIX -> MSA..MSB (ohne Leerzeichen, <>). C=1 keine
ms_naddr:
@sp:    LDAL MSIX
        CMPL MSTOL
        bcs @no
        tax
        LDALX MSTO+1
        and #$00FF
        cmp #' '
        beq @s
        cmp #','
        beq @s
        cmp #';'
        beq @s
        cmp #'<'
        beq @s
        txa
        STAL MSA
@e:     LDAL MSIX
        CMPL MSTOL
        bcs @d
        tax
        LDALX MSTO+1
        and #$00FF
        cmp #','
        beq @d
        cmp #';'
        beq @d
        cmp #'>'
        beq @d
        cmp #' '
        beq @d
        INCL MSIX
        bra @e
@d:     LDAL MSIX
        STAL MSB
        clc
        rts
@s:     INCL MSIX
        bra @sp
@no:    sec
        rts
ms_qaddr:
        LDAL MSA
        tax
@l:     txa
        CMPL MSB
        bcs @r
        LDALX MSTO+1
        and #$00FF
        jsr x5n_qc
        inx
        bra @l
@r:     rts
; Feld A Base64-verschluesselt an den Befehl
ms_qb64:
        ldx #MAF_SZ
        CALL gmul
        STAL MSBI
        tax
        LDALX MAFLD
        and #$00FF
        STAL X5T
        INCL MSBI
@g:     LDAL X5T
        bne *+3
        rts
        lda #0                  ; drei Bytes (fehlende = 0)
        STAL MSG3
        STAL MSG3+2
        ldy #0
@b:     LDAL X5T
        beq @bx
        LDAL MSBI
        tax
        LDALX MAFLD
        tyx
        sep #$20
        STALX MSG3
        rep #$20
        INCL MSBI
        DECL X5T
        iny
        cpy #3
        bcc @b
@bx:    tya
        STAL MSBN
        jsr ms_b64g
        jmp @g
; drei Bytes MSG3 (MSBN davon gueltig) als vier Zeichen
ms_b64g:
        LDAL MSG3               ; b0 >> 2
        and #$00FF
        lsr
        lsr
        jsr ms_b64c
        LDAL MSG3               ; (b0 & 3) << 4 | b1 >> 4
        and #$0003
        asl
        asl
        asl
        asl
        STAL X5H0
        LDAL MSG3+1
        and #$00FF
        lsr
        lsr
        lsr
        lsr
        ORAL X5H0
        jsr ms_b64c
        LDAL MSBN
        cmp #2
        bcs @t3
        lda #'='
        jsr x5n_qc
        lda #'='
        jmp x5n_qc
@t3:    LDAL MSG3+1             ; (b1 & 15) << 2 | b2 >> 6
        and #$000F
        asl
        asl
        STAL X5H0
        LDAL MSG3+2
        and #$00FF
        lsr
        lsr
        lsr
        lsr
        lsr
        lsr
        ORAL X5H0
        jsr ms_b64c
        LDAL MSBN
        cmp #3
        bcs @t4
        lda #'='
        jmp x5n_qc
@t4:    LDAL MSG3+2
        and #$003F
        jmp ms_b64c
ms_b64c:
        tax
        LDALX ms_b64t
        and #$00FF
        jmp x5n_qc
ms_b64t: .byte "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"

; Kopf und Text senden (umbrechen in Pakete), Ende "CR LF . CR LF"
ms_body:
        jsr x5n_q0
        lda #ms_hfrom
        jsr x5n_qs
        jsr ms_qfrom
        LDAL MSNGL
        beq @em
        lda #ms_hng             ; News: Newsgroups, References
        jsr x5n_qs
        lda #MSNG
        jsr ms_qp
        LDAL MSREF
        and #$00FF
        beq @te
        lda #ms_href
        jsr x5n_qs
        lda #MSREF
        jsr ms_qp
        bra @te
@em:    lda #ms_hto
        jsr x5n_qs
        lda #MSTO
        jsr ms_qp
@te:    lda #ms_hsub
        jsr x5n_qs
        jsr ms_qsub
        LDAL MSAOPEN
        beq @hr
        lda #ms_hmix
        bra @hq
@hr:    lda #ms_hrest
@hq:    jsr x5n_qs
        lda #1
        STAL MNBOL
        LDAL MSBODY
        tay
@l:     cpy EDLEN
        bcs @end
        LDAL MNQ
        cmp #400
        bcc @c
        phy
        jsr x5n_sraw
        ply
        bcs @r
        jsr x5n_q0
@c:     lda [PDST],y
        and #$00FF
        cmp #13
        bne @n
        lda #13
        jsr x5n_qc
        lda #10
        jsr x5n_qc
        lda #1
        STAL MNBOL
        bra @nx
@n:     pha
        LDAL MNBOL
        beq @n2
        lda 1,s
        cmp #'.'
        bne @n2
        lda #'.'
        jsr x5n_qc
@n2:    lda #0
        STAL MNBOL
        pla
        jsr ms_utf
@nx:    iny
        bra @l
@end:   LDAL MSAOPEN
        beq @en
        jsr ms_attq
        bcs @r
@en:    lda #ms_tend
        jsr x5n_qs
        jmp x5n_sraw
@r:     rts
; Feld A (Laengenbyte + Text, diese Bank) an den Befehl
ms_qp:  STAL MSF
        jsr x5_kb
        lda [LP2]
        and #$00FF
        STAL X5T
        ldy #1
@l:     tya
        dec a
        CMPL X5T
        bcs @r
        lda [LP2],y
        and #$00FF
        jsr x5n_qc
        iny
        bra @l
@r:     rts

; ---------- NNTP: Beitrag senden ----------
ms_news:
        lda #2
        jsr x5n_rd
        bcs @ne
        jsr x5n_code
        cmp #200
        beq @ok
        cmp #201
        beq @nop
        bra @rej
@ok:    lda #6                  ; Anmeldung, wenn ein Name eingetragen ist
        jsr ma_flen
        beq @post
        jsr x5n_q0
        lda #nn_cusr
        jsr x5n_qs
        lda #6
        jsr ms_qfld
        jsr ms_cmd
        bcs @ne
        cmp #281
        beq @post
        cmp #381
        bne @aerr
        jsr x5n_q0
        lda #nn_cpas
        jsr x5n_qs
        lda #7
        jsr ms_qfld
        jsr ms_cmd
        bcs @ne
        cmp #281
        beq @post
@aerr:  lda #5
        rts
@ne:    lda #3
        rts
@rej:   lda #4
        rts
@nop:   lda #8
        rts
@post:  jsr x5n_q0
        lda #nn_cpost
        jsr x5n_qs
        jsr ms_cmd
        bcs @ne
        cmp #440
        beq @nop
        cmp #340
        bne @rej
        jsr ms_body
        bcs @ne
        lda #2
        jsr x5n_rd
        bcs @ne
        jsr x5n_code
        cmp #240
        bne @rej
        jsr x5n_q0
        lda #mn_cquit
        jsr x5n_qs
        jsr x5n_send
        lda #7
        rts

; ---------- Anhang ----------
; Datei aus MSATT oeffnen. C=1 nicht gefunden (C=0 auch ohne Anhang)
ms_aopen:
        lda #0
        STAL MSAOPEN
        LDAL MSATT
        and #$00FF
        bne @a
        clc
        rts
@a:     STAL MFPATH
        tax
@c:     LDALX MSATT
        sep #$20
        STALX MFPATH+1
        rep #$20
        dex
        bne @c
        lda #2
        STAL MFPB
        lda #MFPATH
        STAL MFPB+4
        phk
        phk
        pla
        and #$00FF
        STAL MFPB+6
        lda #$2010
        ldx #MFPB
        jsr x5_gsos
        bcs @r
        LDAL MFPB+2
        STAL MFREF
        lda #1
        STAL MSAOPEN
        clc
@r:     rts
ms_aclose:
        LDAL MSAOPEN
        beq @r
        lda #0
        STAL MSAOPEN
        lda #1
        STAL MFPB
        LDAL MFREF
        STAL MFPB+2
        lda #$2014
        ldx #MFPB
        jsr x5_gsos
@r:     rts
; Dateiname (hinter dem letzten : oder /) an den Befehl
ms_qfn: LDAL MSATT
        and #$00FF
        STAL X5T
        tax
@s:     cpx #1
        beq @f
        LDALX MSATT
        and #$00FF
        cmp #':'
        beq @f0
        cmp #'/'
        beq @f0
        dex
        bra @s
@f0:    inx
@f:     txa
        dec a
        CMPL X5T
        bcs @r
        LDALX MSATT
        and #$00FF
        jsr x5n_qc
        inx
        bra @f
@r:     rts
; Anhang als Base64-Teil senden. C=1 Netzfehler
ms_attq:
        lda #ms_hatt1
        jsr x5n_qs
        jsr ms_qfn
        lda #ms_hatt2
        jsr x5n_qs
        jsr ms_qfn
        lda #ms_hatt3
        jsr x5n_qs
        lda #0
        STAL MSCOL
@rd:    lda #4                  ; Read 510 Bytes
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
        lda #510
        STAL MFPB+8
        lda #0
        STAL MFPB+10
        STAL MFPB+12
        lda #$2012
        ldx #MFPB
        jsr x5_gsos
        LDAL MFPB+12
        STAL MSAN
        bne *+5
        jmp @end
        lda #0
        STAL MSAI
@g:     LDAL MSAI               ; je drei Bytes
        CMPL MSAN
        bcs @rd
        lda #0
        STAL MSG3
        STAL MSG3+2
        ldy #0
@b:     LDAL MSAI
        CMPL MSAN
        bcs @bx
        tax
        LDALX MFB
        tyx
        sep #$20
        STALX MSG3
        rep #$20
        INCL MSAI
        iny
        cpy #3
        bcc @b
@bx:    tya
        STAL MSBN
        jsr ms_b64g
        INCL MSCOL              ; 19 Gruppen = 76 Zeichen je Zeile
        LDAL MSCOL
        cmp #19
        bcc @q
        lda #0
        STAL MSCOL
        lda #13
        jsr x5n_qc
        lda #10
        jsr x5n_qc
@q:     LDAL MNQ
        cmp #400
        bcc @g
        jsr x5n_sraw
        bcs @r
        jsr x5n_q0
        bra @g
@end:   lda #ms_hend
        jsr x5n_qs
        clc
@r:     rts
; Zeichen A (Mac Roman) als UTF-8
ms_utf: cmp #$80
        bcs @u
        jmp x5n_qc
@u:     pha
        ldx #0
@l:     LDALX ms_mac
        and #$00FF
        beq @q
        cmp 1,s
        beq @f
        inx
        inx
        bra @l
@f:     lda #$C3
        jsr x5n_qc
        LDALX ms_mac+1
        and #$00FF
        jsr x5n_qc
        pla
        rts
@q:     pla
        lda #'?'
        jmp x5n_qc
ms_mac: .byte $8A,$A4, $9A,$B6, $9F,$BC, $80,$84, $85,$96, $86,$9C, $A7,$9F, 0
; Betreff: ASCII unveraendert, sonst =?UTF-8?Q?...?=
ms_qsub:
        ldx #0
@t:     txa
        CMPL MSSUBL
        bcs @plain
        LDALX MSSUB+1
        and #$0080
        bne @q
        inx
        bra @t
@plain: ldx #0
@p:     txa
        CMPL MSSUBL
        bcs @r
        LDALX MSSUB+1
        and #$00FF
        jsr x5n_qc
        inx
        bra @p
@r:     rts
@q:     lda #ms_qpre
        jsr x5n_qs
        ldx #0
@ql:    txa
        CMPL MSSUBL
        bcs @qe
        LDALX MSSUB+1
        and #$00FF
        cmp #' '
        bne @q1
        lda #'_'
        jsr x5n_qc
        bra @qn
@q1:    jsr url_ok5             ; Buchstaben, Ziffern unveraendert
        bcs @q2
        phx
        jsr ms_qhex
        plx
        bra @qn
@q2:    jsr x5n_qc
@qn:    inx
        bra @ql
@qe:    lda #'?'
        jsr x5n_qc
        lda #'='
        jmp x5n_qc
; Zeichen A als =XX (Umlaute als UTF-8 =C3=XX)
ms_qhex:
        cmp #$80
        bcc @one
        pha
        ldx #0
@l:     LDALX ms_mac
        and #$00FF
        beq @o
        cmp 1,s
        beq @f
        inx
        inx
        bra @l
@o:     pla
        lda #'?'
        bra @one
@f:     lda #$C3
        jsr @one
        LDALX ms_mac+1
        and #$00FF
        jsr @one
        pla
        rts
@one:   pha
        lda #'='
        jsr x5n_qc
        lda 1,s
        lsr
        lsr
        lsr
        lsr
        and #$000F
        jsr ma_hx
        jsr x5n_qc
        pla
        and #$000F
        jsr ma_hx
        jmp x5n_qc

MAPB:   .res 20
MAREF:  .res 2
MALEN:  .res 2
MAFP:   .res 2
MAKP:   .res 2
MAENC:  .res 2
MASAVED: .res 2
MAQK:   .res 14
MAFLD:  .res MAF_N*MAF_SZ
MABUF:  .res 512
MSTO:   .res 80
MSSUB:  .res 80
MSBODY: .res 2
MSPORT: .res 2
MSF:    .res 2
MSIX:    .res 2
MSA:    .res 2
MSB:    .res 2
MSG3:   .res 4
MSBI:   .res 2
MSBN:   .res 2
MSTOL:  .res 2
MSSUBL: .res 2
MSNG:   .res 80
MSNGL:  .res 2
MSREF:  .res 80
MSATT:  .res 80
MSSRV:  .res 2
MSAOPEN: .res 2
MSAN:   .res 2
MSAI:   .res 2
MSCOL:  .res 2
