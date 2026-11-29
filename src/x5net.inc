; ================================================================
; GS/OS95 Browser: E-Mail lesen (pop://, pops://) und Newsgroups (news://,
; nntp://), Bank X5. Verbindung baut web_load auf (wie bei ftp://),
; hier laeuft der Dialog; die Seite entsteht als HTML ab MN_HT in der
; Pufferbank. Anmeldung steht in der Adresse: pop://name:passwort@server/
; Dazu Helfer fuer url.inc (Schemata, Anmeldung "name:pw@" in WB_AUTH).
; ================================================================
MN_HT   = $4000                 ; HTML der Seite
MN_LIM  = $3F00                 ; Antworten bis hier
MNART   = 30                    ; Zeilen je Uebersicht

; ---------- url.inc: Schema [US..UP) erkennen -> A = USCH, C=0 ----------
xf_url_sch:
        lda UP
        cmp US
        bne *+5
        jmp @no
        bcs *+5
        jmp @no
        cmp UE
        bcc *+5
        jmp @no
        lda #u5_tab
        jsr x5_kb
        lda #0
        STAL X5I
@l:     LDAL X5I
        tay
        lda [LP2],y             ; Laenge des Schemas
        and #$00FF
        beq @no
        STAL X5J
        lda UP
        sec
        sbc US
        CMPL X5J
        bne @nx
        lda #0
        STAL X5K                ; Zeichen vergleichen
@c:     LDAL X5K
        CMPL X5J
        bcs @hit
        clc
        adc US
        tay
        BRD
        ora #$20
        STAL X5T
        LDAL X5I
        clc
        ADCL X5K
        inc a
        tay
        lda [LP2],y
        and #$00FF
        CMPL X5T
        bne @nx0
        INCL X5K
        bra @c
@nx0:   jsr x5_kb0
@nx:    LDAL X5I                ; naechster Eintrag: Laenge + Zeichen + Art
        clc
        ADCL X5J
        inc a
        inc a
        STAL X5I
        bra @l
@hit:   LDAL X5I
        clc
        ADCL X5J
        inc a
        tay
        lda [LP2],y
        and #$00FF
        clc
        rtl
@no:    sec
        rtl
x5_kb0: lda #u5_tab
        jmp x5_kb
u5_tab: .byte 3,"pop",8, 4,"pops",10, 4,"news",9, 4,"nntp",9, 0
u5_pre: .addr u5_ppop, u5_pnews, u5_ppops
u5_ppop:  .byte 6,"pop://"
u5_pnews: .byte 7,"news://"
u5_ppops: .byte 7,"pops://"
u5_port:  .word 110, 119, 995

; Vorgabe-Port fuer USCH >= 8 -> A
xf_url_port:
        lda USCH
        sec
        sbc #8
        asl
        tax
        LDALX u5_port
        rtl

; Praefix (ab USCH 8) an WB_TURL, dann "name:pw@" nach WB_AUTH (ab USCH 7)
xf_url_pre:
        lda USCH
        cmp #8
        bcc @au
        sec
        sbc #8
        asl
        tax
        LDALX u5_pre
        jsr x5_kb
        lda [LP2]
        and #$00FF
        STAL X5J
        ldy #1
@p:     tya
        dec a
        CMPL X5J
        bcs @au
        lda [LP2],y
        and #$00FF
        jsr x5_tbc
        iny
        bra @p
@au:    ldy #WB_AUTH
        lda #0
        BWR
        ldy US                  ; '@' vor dem ersten / ? #
@s:     cpy UE
        bcs @no
        BRD
        cmp #'/'
        beq @no
        cmp #'?'
        beq @no
        cmp #'#'
        beq @no
        cmp #'@'
        beq @at
        iny
        bra @s
@no:    rtl
@at:    tya
        STAL X5J
        ldy US
@c:     tya
        CMPL X5J
        bcs @d
        BRD
        jsr x5_tbc
        BRD
        phy
        pha
        ldy #WB_AUTH
        BRD
        cmp #95
        bcs @sk
        inc a
        BWR
        clc
        adc #WB_AUTH
        tay
        pla
        pha
        BWR
@sk:    pla
        ply
        iny
        bra @c
@d:     lda #'@'
        jsr x5_tbc
        LDAL X5J
        inc a
        sta US
        rtl

; Zeichen A an WB_TURL (Laengenbyte + Text)
x5_tbc: phy
        pha
        ldy #WB_TURL
        BRD
        cmp #255
        bcs @r
        inc a
        BWR
        clc
        adc #WB_TURL
        tay
        lda 1,s
        BWR
@r:     pla
        ply
        rts

; url_join: absoluter Link mit pop:, pops:, news:, nntp:, mailto:? C=0 ja
xf_url_abs:
        ldy US
        ldx #0
@l:     LDALX u5_abs
        and #$00FF
        beq @no
        STAL X5J
        STAL X5K
        txa
        STAL X5I
        phy
@c:     inx
        BRD
        ora #$20
        sep #$20
        CMPLX u5_abs
        rep #$20
        bne @nx
        iny
        DECL X5K
        bne @c
        ply
        clc
        rtl
@nx:    ply
        LDAL X5I
        sec
        ADCL X5J
        tax
        bra @l
@no:    sec
        rtl
u5_abs: .byte 4,"pop:",5,"pops:",5,"news:",5,"nntp:",0

; ================================================================
; Netz: Befehl senden, Antwort lesen
; ================================================================
x5n_ptr:
        lda NWB
        sta PSRC+2
        stz PSRC
        rts
; Befehl leeren / Zeichen A / Text A (diese Bank) / Zahl A
x5n_q0: lda #0
        STAL MNQ
        rts
x5n_qc: phy
        pha
        LDAL MNQ
        cmp #$1F0
        bcs @r
        clc
        adc #WB_REQ
        tay
        lda 1,s
        BWR
        INCL MNQ
@r:     pla
        ply
        rts
x5n_qs: phy
        jsr x5_kb
        lda [LP2]
        and #$00FF
        STAL X5SN
        ldy #1
@l:     tya
        dec a
        CMPL X5SN
        bcs @e
        lda [LP2],y
        and #$00FF
        jsr x5n_qc
        iny
        bra @l
@e:     ply
        rts
x5n_qn: ldx #0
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
        jsr x5n_qc
        dex
        bne @o
        rts
; Anmeldung: A = 0 Name, 1 Passwort (%xx entschluesselt) an den Befehl
x5n_qa: STAL X5K
        jsr x5n_ptr
        ldy #WB_AUTH
        BRD
        clc
        adc #WB_AUTH+1
        STAL X5J                ; Ende
        ldy #WB_AUTH+1
        LDAL X5K
        beq @l
@sk:    tya                     ; Passwort: hinter dem ersten ':'
        CMPL X5J
        bcs @r
        BRD
        iny
        cmp #':'
        bne @sk
@l:     tya
        CMPL X5J
        bcs @r
        BRD
        cmp #':'
        bne @c
        LDAL X5K
        beq @r
        lda #':'
@c:     cmp #'%'
        bne @p
        iny
        jsr x5_hex2
@p:     jsr x5n_qc
        iny
        bra @l
@r:     rts
; zwei Hexziffern ab [PSRC],y -> A (Y zeigt aufs zweite)
x5_hex2:
        BRD
        jsr x5_hexd
        asl
        asl
        asl
        asl
        STAL X5T
        iny
        BRD
        jsr x5_hexd
        ORAL X5T
        rts
x5_hexd:
        cmp #'A'
        bcc @d
        ora #$20
        sbc #'a'-10
        and #$000F
        rts
@d:     and #$000F
        rts
; Anmeldung vorhanden? Z=0 ja
x5n_hasa:
        ldy #WB_AUTH
        BRD
        rts
; CR LF anhaengen und senden. C=1 Netzfehler
x5n_send:
        lda #13
        jsr x5n_qc
        lda #10
        jsr x5n_qc
x5n_sraw:
        LDAL MNQ
        sta WCNT
        lda #WB_REQ
        sta WPTR
        JSLF xf_tcp_write
        rts

; Zeit
x5n_t0: pha
        pha
        TOOL $2503              ; GetTick
        pla
        STAL MNT0
        pla
        rts
x5n_el: pha
        pha
        TOOL $2503
        pla
        sec
        SBCL MNT0
        tax
        pla
        txa
        rts

; Antwort lesen. A = 0 eine Zeile, 1 mehrzeilig bis ".", 2 SMTP/FTP (bis "nnn ")
; C=0: A = erstes Zeichen der (letzten) Statuszeile, MNLS = ihr Anfang
x5n_rd: STAL MNMODE
        stz WPTR
        LDAL MNLIMX             ; (Anhang: mehr Platz)
        bne @lim
        lda #MN_LIM
@lim:   sta NLIM
        lda #0
        STAL MNTR
        jsr x5n_t0
@chk:   jsr x5n_ptr
        jsr x5n_done
        bcs @ok
        lda WPTR
        cmp NLIM
        bcc @poll
        lda #1
        STAL MNTR
        bra @ok
@poll:  lda WPTR
        STAL MNW0
        JSLF xf_tcp_poll
        bcc @p2
        lda WPTR                ; zu: noch neue Daten?
        CMPL MNW0
        bne @chk
        lda WPTR
        bne @ok
        lda #4                  ; NE_CONN
        sta NERR
        sec
        rts
@p2:    lda WPTR
        CMPL MNW0
        beq @tm
        jsr x5n_t0
        bra @chk
@tm:    jsr x5n_el
        cmp #1200               ; 20 s
        bcc @chk
        lda #5                  ; NE_TIME
        sta NERR
        sec
        rts
@ok:    jsr x5n_ptr
        LDAL MNLS
        tay
        BRD
        clc
        rts
; fertig? C=1
x5n_done:
        lda #0
        STAL MNLS
        LDAL MNMODE
        cmp #1
        beq @m
        bcs @s
        ldy #0                  ; eine Zeile: irgendwo LF
@l:     cpy WPTR
        bcs @n
        BRD
        cmp #10
        beq @y
        iny
        bra @l
@y:     sec
        rts
@n:     clc
        rts
@m:     ldy #0                  ; mehrzeilig: erste Zeile ganz da?
@m1:    cpy WPTR
        bcs @n
        BRD
        cmp #10
        beq @m2
        iny
        bra @m1
@m2:    ldy #0                  ; Fehler: nur eine Zeile
        BRD
        cmp #'-'
        beq @y
        cmp #'4'
        beq @y
        cmp #'5'
        beq @y
        lda WPTR                ; Ende "CR LF . CR LF"
        cmp #5
        bcc @n
        sec
        sbc #5
        tay
        BRD
        cmp #13
        bne @n
        iny
        BRD
        cmp #10
        bne @n
        iny
        BRD
        cmp #'.'
        bne @n
        iny
        BRD
        cmp #13
        bne @n
        sec
        rts
@s:     ldy #0                  ; SMTP: Zeile mit Leerzeichen an Stelle 4
@s0:    tya
        STAL X5T                ; Zeilenanfang
@s1:    cpy WPTR
        bcs @n
        BRD
        cmp #10
        beq @s2
        iny
        bra @s1
@s2:    phy
        LDAL X5T
        clc
        adc #3
        tay
        BRD
        ply
        iny
        cmp #'-'
        beq @s0
        LDAL X5T
        STAL MNLS
        sec
        rts
; dreistellige Zahl am Anfang der Statuszeile -> A
x5n_code:
        LDAL MNLS
        tay
        lda #0
        STAL X5T
        ldx #3
@l:     BRD
        sec
        sbc #'0'
        cmp #10
        bcs @r
        pha
        LDAL X5T
        asl
        asl
        clc
        ADCL X5T
        asl
        clc
        adc 1,s
        STAL X5T
        pla
        iny
        dex
        bne @l
@r:     LDAL X5T
        rts

; ================================================================
; HTML-Seite ab MN_HT
; ================================================================
h5_begin:
        jsr x5n_ptr
        stz HPLAIN
        lda #MN_HT
        sta HO
        rts
h5_fin: lda HO
        sta HE
        lda #MN_HT
        sta HR
        clc
        rts
h5_c:   pha                     ; Mitschnitt (Antwort, Anhang)?
        LDAL MRCAP
        bne @cap
        pla
        phy
        ldy HO
        cpy #WB_TXT-16
        bcs @r
        BWR
        inc HO
@r:     ply
        rts
@cap:   pla
        jmp mr_out
; Text A (diese Bank, 0 am Ende)
h5_z:   phy
        jsr x5_kb
        ldy #0
@l:     lda [LP2],y
        and #$00FF
        beq @r
        jsr h5_c
        iny
        bra @l
@r:     ply
        rts
h5_zl:  ldy LANG
        beq @d
        txa
@d:     jmp h5_z
h5_esc: pha
        LDAL MRCAP
        bne @cap
        pla
        cmp #'<'
        beq @lt
        cmp #'&'
        beq @am
        cmp #'"'
        beq @qu
        jmp h5_c
@lt:    lda #h5_slt
        bra @s
@am:    lda #h5_sam
        bra @s
@qu:    lda #h5_squ
@s:     jmp h5_z
@cap:   pla
        jmp mr_out
h5_slt: .byte "&lt;",0
h5_sam: .byte "&amp;",0
h5_squ: .byte "&quot;",0
h5_num: ldx #0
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
        jsr h5_c
        dex
        bne @o
        rts
; Zeichenkette (Laengenbyte + Text) in der Pufferbank ab Y
h5_bs:  BRD
        STAL X5SN
        iny
@l:     LDAL X5SN
        beq @r
        BRD
        jsr h5_esc
        iny
        DECL X5SN
        bra @l
@r:     rts
; Adresse dieses Servers: schema://[anmeldung@]rechner:port/
h5_url: LDAL MNPR
        jsr h5_z
        ldy #WB_AUTH
        BRD
        beq @h
        jsr h5_bs
        lda #'@'
        jsr h5_c
@h:     ldy #WB_HOST
        jsr h5_bs
        lda #':'
        jsr h5_c
        LDAL MNPORT
        jsr h5_num
        lda #'/'
        jmp h5_c
; Zeile [Y..X) aus dem Antwortpuffer, geschuetzt
h5_rng: txa
        STAL X5E
@l:     tya
        CMPL X5E
        bcs @r
        BRD
        cmp #' '
        bcc @n
        jsr h5_esc
@n:     iny
        bra @l
@r:     rts
; Fehlerseite: Text A/X, dazu die letzte Serverzeile
mn_err: phx
        pha
        jsr h5_begin
        lda #mn_eh
        jsr h5_z
        pla
        plx
        jsr h5_zl
        lda #mn_br
        jsr h5_z
        jsr x5n_ptr
        LDAL MNLS
        tay
        ldx WPTR
        cpx #200
        bcc @e
        ldx #200
@e:     jsr h5_rng
        jmp h5_fin

; ================================================================
; Einsprung nach dem Verbinden (web.s): C=0 Seite steht, C=1 Netzfehler
; ================================================================
xf_mn_run:
        jsr x5n_ptr
        lda WPORT
        STAL MNPORT
        lda USCH
        cmp #9
        bne @pop
        lda #u5_hnews
        STAL MNPR
        jsr mn_news
        bra @q
@pop:   lda #u5_hpop
        ldx USCH
        cpx #10
        bne @p
        lda #u5_hpops
@p:     STAL MNPR
        jsr mn_pop
@q:     php                     ; abmelden (Fehler egal)
        bcs @x
        jsr x5n_q0
        lda #mn_cquit
        jsr x5n_qs
        jsr x5n_send
@x:     JSLF xf_tcp_close
        plp
        bcs @ne
        rtl
@ne:    lda #0
        rtl
u5_hpop:  .byte "pop://",0
u5_hpops: .byte "pops://",0
u5_hnews: .byte "news://",0

; Pfad: Zahl hinter "/" -> A (0 = keine)
mn_pnum:
        ldy #WB_PATH
        BRD
        STAL X5E
        lda #0
        STAL X5T
        ldy #WB_PATH+2
@l:     tya
        sec
        sbc #WB_PATH+1
        CMPL X5E
        bcs @r
        BRD
        sec
        sbc #'0'
        cmp #10
        bcs @r
        pha
        LDAL X5T
        asl
        asl
        clc
        ADCL X5T
        asl
        clc
        adc 1,s
        STAL X5T
        pla
        iny
        bra @l
@r:     LDAL X5T
        rts

; ---------- POP3 ----------
mn_pop: lda #0
        jsr x5n_rd
        bcc *+3
        rts
        cmp #'+'
        beq @a
@se:    lda #mn_tsrv
        ldx #mn_tsrv_en
        jmp mn_err
@a:     jsr x5n_hasa
        bne @au
        jsr h5_begin            ; ohne Anmeldung: Hinweis
        lda #mn_tnoa
        ldx #mn_tnoa_en
        jsr h5_zl
        jmp h5_fin
@au:    jsr x5n_q0
        lda #mn_cuser
        jsr x5n_qs
        lda #0
        jsr x5n_qa
        jsr x5n_send
        bcc *+3
        rts
        lda #0
        jsr x5n_rd
        bcc *+3
        rts
        cmp #'+'
        bne @ae
        jsr x5n_q0
        lda #mn_cpass
        jsr x5n_qs
        lda #1
        jsr x5n_qa
        jsr x5n_send
        bcc *+3
        rts
        lda #0
        jsr x5n_rd
        bcc *+3
        rts
        cmp #'+'
        beq @in
@ae:    lda #mn_tauth
        ldx #mn_tauth_en
        jmp mn_err
@in:    jsr mn_pnum
        STAL MNN
        bne *+5
        jmp mp_list
        jsr mn_patt             ; "?a=K": Anhang speichern
        beq *+5
        jmp mp_att
        jmp mp_msg

; Posteingang: STAT, dann je Nachricht TOP n 0 (neueste zuerst)
mp_list:
        jsr x5n_q0
        lda #mn_cstat
        jsr x5n_qs
        jsr x5n_send
        bcc *+3
        rts
        lda #0
        jsr x5n_rd
        bcc *+3
        rts
        cmp #'+'
        beq @st
        lda #mn_tsrv
        ldx #mn_tsrv_en
        jmp mn_err
@st:    ldy #4                  ; "+OK n ..."
        jsr mn_dnum
        STAL MNCNT
        STAL MNN
        jsr h5_begin
        lda #mn_tin1
        ldx #mn_tin1_en
        jsr h5_zl
        LDAL MNCNT
        jsr h5_num
        lda #mn_tin2
        ldx #mn_tin2_en
        jsr h5_zl
        LDAL MNCNT
        bne @l0
        lda #mn_tnone
        ldx #mn_tnone_en
        jsr h5_zl
        bra @f
@l0:    lda #0
        STAL MNI
@l:     LDAL MNN
        beq @f
        LDAL MNI
        cmp #MNART
        bcs @f
        jsr mn_html_save        ; HTML liegt ab MN_HT, Antworten davor
        jsr x5n_q0
        lda #mn_ctop
        jsr x5n_qs
        LDAL MNN
        jsr x5n_qn
        lda #mn_ctop0
        jsr x5n_qs
        jsr x5n_send
        bcs @ne
        lda #1
        jsr x5n_rd
        bcs @ne
        jsr mn_html_rest
        cmp #'+'
        bne @nx
        lda #mn_tp1             ; <p><a href="...n">
        jsr h5_z
        jsr h5_url
        LDAL MNN
        jsr h5_num
        lda #mn_tp2
        jsr h5_z
        jsr mn_entry
@nx:    DECL MNN
        INCL MNI
        bra @l
@f:     lda #mn_tfoot
        ldx #mn_tfoot_en
        jsr h5_zl
        jmp h5_fin
@ne:    rts
; HO bleibt beim Lesen erhalten (WPTR beginnt bei 0, HTML ab MN_HT)
mn_html_save:
        rts
mn_html_rest:
        pha
        jsr x5n_ptr
        pla
        rts
; Zahl ab Y in der Antwort -> A
mn_dnum:
        lda #0
        STAL X5T
@l:     BRD
        sec
        sbc #'0'
        cmp #10
        bcs @r
        pha
        LDAL X5T
        asl
        asl
        clc
        ADCL X5T
        asl
        clc
        adc 1,s
        STAL X5T
        pla
        iny
        bra @l
@r:     LDAL X5T
        rts
; Eintrag aus den Kopfzeilen im Puffer: Betreff (Link), Absender, Datum
mn_entry:
        jsr mn_body0
        lda #mn_hsub
        jsr mn_hdr
        bcc @s
        lda #mn_tnosub
        ldx #mn_tnosub_en
        jsr h5_zl
        bra @a
@s:     jsr h5_hval
@a:     lda #mn_tp3             ; </a><br><small>
        jsr h5_z
        lda #mn_hfrom
        jsr mn_hdr
        bcs @d
        jsr h5_hval
@d:     lda #mn_tsep
        jsr h5_z
        lda #mn_hdate
        jsr mn_hdr
        bcs @e
        jsr h5_hval
@e:     lda #mn_tp4
        jmp h5_z

; Kopfzeile A (Name mit ':', klein, 0 am Ende) im Kopf der Antwort suchen.
; C=0: Wert Y..X (Folgezeilen gehoeren dazu)
mn_hdr: STAL X5H0
        LDAL MNBODY             ; Kopf beginnt hinter der Statuszeile
        tay
@ln:    cpy WPTR
        bcs @no
        BRD
        cmp #13
        beq @no                 ; Leerzeile: Kopf zu Ende
        cmp #10
        beq @no
        phy                     ; Name vergleichen
        LDAL X5H0
        jsr x5_kb
        ldx #0
@c:     txa
        phy
        tay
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
@skip:  cpy WPTR                ; bis hinter das Zeilenende
        bcs @no
        BRD
        iny
        cmp #10
        bne @skip
        bra @ln
@no:    sec
        rts
@hit:   pla                     ; Y = hinter dem ':'
@sp:    BRD
        cmp #' '
        bne @v
        iny
        bra @sp
@v:     phy                     ; Ende: Zeilenende ohne folgende Leerzeichen-Zeile
        tyx
@e:     txy
        cpy WPTR
        bcs @ee
        BRD
        cmp #10
        beq @lf
        inx
        bra @e
@lf:    iny
        BRD
        cmp #' '
        beq @fold
        cmp #9
        beq @fold
@ee:    ply
        clc
        rts
@fold:  inx
        bra @e

; Kopfwert Y..X ausgeben; =?zeichensatz?Q|B?text?= wird entschluesselt
h5_hval:
        txa
        STAL X5E
@l:     tya
        CMPL X5E
        bcc *+3
        rts
        BRD
        cmp #'='
        bne @ch
        iny
        BRD
        dey
        cmp #'?'
        beq @ew
@ch:    BRD
        cmp #' '
        bcc @n
        jsr h5_esc
@n:     iny
        bra @l
@ew:    iny                     ; =? Zeichensatz ?
        iny
@cs:    tya
        CMPL X5E
        bcs @x
        BRD
        iny
        cmp #'?'
        bne @cs
        BRD                     ; Q oder B
        ora #$20
        STAL X5ENC
        iny
        iny                     ; hinter '?'
@tx:    tya
        CMPL X5E
        bcs @x
        BRD
        cmp #'?'
        bne @t1
        iny                     ; ?= Ende
        BRD
        cmp #'='
        bne @tx
        iny
        jsr h5_b64f             ; Rest von Base64 ausgeben
        BRD                     ; Leerraum zwischen zwei Kodierworten weg
        cmp #' '
        bne @l
        phy
@w:     iny
        BRD
        cmp #' '
        beq @w
        cmp #13
        beq @w
        cmp #10
        beq @w
        cmp #'='
        bne @wr
        iny
        BRD
        dey
        cmp #'?'
        bne @wr
        pla
        jmp @l
@wr:    ply
        jmp @l
@x:     rts
@t1:    pha
        LDAL X5ENC
        cmp #'b'
        beq @b
        pla
        cmp #'_'
        bne @q1
        lda #' '
        jsr h5_c
        iny
        bra @tx
@q1:    cmp #'='
        bne @q2
        iny
        jsr x5_hex2
@q2:    jsr h5_esc
        iny
        jmp @tx
@b:     pla
        jsr h5_b64c
        iny
        jmp @tx

; Base64: Zeichen A einspeisen (Ausgabe ueber h5_esc)
h5_b64c:
        jsr x5_b64v
        bcs @r
        pha
        lda #0
        STAL MNB64O
        pla
        jmp b64_in
@r:     rts
h5_b64f:
        lda #0
        STAL MNB64O
        jmp b64_fl
; Wert A (0..63) in die Warteschlange; bei vier Werten drei Bytes ausgeben
b64_in: phx
        pha
        LDAL X5B64N
        tax
        pla
        sep #$20
        STALX X5B64Q
        rep #$20
        inx
        txa
        STAL X5B64N
        cmp #4
        bcc @r
        jsr b64_fl
@r:     plx
        rts
; Warteschlange ausgeben (2 Werte: 1 Byte, 3: 2 Bytes, 4: 3 Bytes), leeren
b64_fl: phy
        LDAL X5B64N
        cmp #2
        bcc @z
        LDAL X5B64Q             ; q0<<2 | q1>>4
        and #$00FF
        asl
        asl
        STAL X5T
        LDAL X5B64Q+1
        and #$00FF
        lsr
        lsr
        lsr
        lsr
        ORAL X5T
        jsr b64_o
        LDAL X5B64N
        cmp #3
        bcc @z
        LDAL X5B64Q+1           ; (q1&15)<<4 | q2>>2
        and #$000F
        asl
        asl
        asl
        asl
        STAL X5T
        LDAL X5B64Q+2
        and #$00FF
        lsr
        lsr
        ORAL X5T
        jsr b64_o
        LDAL X5B64N
        cmp #4
        bcc @z
        LDAL X5B64Q+2           ; (q2&3)<<6 | q3
        and #$0003
        xba
        lsr
        lsr
        STAL X5T
        LDAL X5B64Q+3
        and #$00FF
        ORAL X5T
        jsr b64_o
@z:     lda #0
        STAL X5B64N
        ply
        rts
b64_o:  and #$00FF
        pha
        LDAL MNB64O
        bne @m
        pla
        jmp h5_esc
@m:     LDAL MRCAP              ; Anhang: jedes Byte
        cmp #3
        bne @m2
        pla
        jmp mf_put
@m2:    pla
        cmp #13
        beq @r
        jmp mn_out
@r:     rts

; Wert eines Base64-Zeichens -> A, C=1 kein Base64-Zeichen
x5_b64v:
        cmp #'A'
        bcc @lo
        cmp #'Z'+1
        bcs @l2
        sbc #'A'-1
        clc
        rts
@l2:    cmp #'a'
        bcc @no
        cmp #'z'+1
        bcs @no
        sbc #'a'-26-1
        clc
        rts
@lo:    cmp #'0'
        bcc @ps
        cmp #'9'+1
        bcs @no
        adc #52-'0'
        clc
        rts
@ps:    cmp #'+'
        bne @sl
        lda #62
        clc
        rts
@sl:    cmp #'/'
        bne @no
        lda #63
        clc
        rts
@no:    sec
        rts

; ---------- eine Nachricht (RETR) ----------
mp_msg: jsr x5n_q0
        lda #mn_cretr
        jsr x5n_qs
        LDAL MNN
        jsr x5n_qn
        jsr x5n_send
        bcc *+3
        rts
        lda #1
        jsr x5n_rd
        bcc *+3
        rts
        cmp #'+'
        beq @ok
        lda #mn_tnomsg
        ldx #mn_tnomsg_en
        jmp mn_err
@ok:    jsr h5_begin
        jsr mn_title
        lda #mn_tback1          ; <p><a href="...">Posteingang</a></p>
        jsr h5_z
        jsr h5_url
        lda #mn_tback2
        ldx #mn_tback2_en
        jsr h5_zl
        lda #mn_treply
        ldx #mn_treply_en
        jsr h5_zl
        jsr mn_render
        jmp h5_fin

; Nachricht im Puffer (hinter der Statuszeile) zeigen: Kopf, dann Text
mn_render:
        jsr x5n_ptr
        jsr mn_body0            ; MNBODY = hinter der Statuszeile
        lda #0
        STAL X5I
@h:     LDAL X5I                ; Von, An, Betreff, Datum
        cmp #4
        bcs @hx
        asl
        tax
        LDALX mn_shw
        jsr mn_hdr
        bcs @hn
        phx
        phy
        lda #mn_tb1
        jsr h5_z
        LDAL X5I
        asl
        tax
        lda LANG
        beq @de
        LDALX mn_shwe
        bra @hl
@de:    LDALX mn_shwd
@hl:    jsr h5_z
        lda #mn_tb2
        jsr h5_z
        ply
        plx
        jsr h5_hval
        lda #mn_br
        jsr h5_z
@hn:    INCL X5I
        bra @h
@hx:    jsr mr_head             ; Absender und Betreff fuer die Antwort
        ; Inhalt: Art, Kodierung, Grenze (bei multipart den ersten Textteil)
        jsr mn_ctype
        jsr mn_bstart           ; Y = Anfang des Textes
        LDAL MNMP
        beq @one
        jsr mn_part             ; Teil suchen, Y = sein Text
        bcc @one
        lda #mn_tnotext
        ldx #mn_tnotext_en
        jmp h5_zl
@one:   tya
        STAL MRYQ
        LDAL MNHTML
        bne @html
        lda #mn_tpre
        jsr h5_z
        jsr mn_text
        lda #mn_tpre2
        jsr h5_z
        jmp mr_body             ; Zitat fuer die Antwort, Anhaenge
@html:  jsr mn_text
        jmp mr_body

; <title>Betreff</title>
mn_title:
        jsr mn_body0
        lda #mn_hsub
        jsr mn_hdr
        bcs @r
        phx
        phy
        lda #nn_tg1
        jsr h5_z
        ply
        plx
        jsr h5_hval
        lda #mn_ttl2
        jmp h5_z
@r:     rts
; MNBODY = Anfang der Zeile hinter der Statuszeile
mn_body0:
        ldy #0
@l:     cpy WPTR
        bcs @r
        BRD
        iny
        cmp #10
        bne @l
@r:     tya
        STAL MNBODY
        rts
; Y = hinter der Leerzeile ab MNBODY (Anfang des Textes)
mn_bstart:
        LDAL MNBODY
        tay
@l:     cpy WPTR
        bcs @r
        BRD
        cmp #13
        beq @cr
        cmp #10
        beq @lf
@sk:    cpy WPTR                ; Zeile ueberspringen
        bcs @r
        BRD
        iny
        cmp #10
        bne @sk
        bra @l
@cr:    iny
@lf:    iny
@r:     rts
; Content-Type und -Transfer-Encoding des Kopfes ab MNBODY auswerten
mn_ctype:
        lda #0
        STAL MNMP
        STAL MNHTML
        STAL MNENC
        lda #mn_hcte
        jsr mn_hdr
        bcs @ct
        jsr mn_enc
@ct:    lda #mn_hctype
        jsr mn_hdr
        bcs @r
        txa
        STAL X5E
        BRD                     ; multipart/...?
        ora #$20
        cmp #'m'
        bne @tx
        lda #1
        STAL MNMP
        jmp mn_bound
@tx:    iny                     ; text/html?
        iny
        iny
        iny
        iny
        BRD
        ora #$20
        cmp #'h'
        bne @r
        lda #1
        STAL MNHTML
@r:     rts
; Kodierung ab Y: q(uoted-printable) = 1, b(ase64) = 2, sonst 0
mn_enc: BRD
        ora #$20
        ldx #0
        cmp #'q'
        bne @b
        ldx #1
@b:     cmp #'b'
        bne @s
        ldx #2
@s:     txa
        STAL MNENC
        rts
; boundary="..." im Wert Y..X5E -> MNBND (Laenge + Text)
mn_bound:
@l:     tya
        CMPL X5E
        bcs @no
        BRD
        ora #$20
        cmp #'b'
        bne @n
        phy
        ldx #0
@c:     LDALX mn_sbnd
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
@n:     iny
        bra @l
@no:    lda #0
        STAL MNMP
        rts
@hit:   pla
        BRD
        cmp #'"'
        bne @g
        iny
@g:     lda #0
        STAL MNBL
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
        LDAL MNBL
        cmp #70
        bcs @gf
        tax
        inc a
        STAL MNBL
        pla
        sep #$20
        STALX MNBND
        rep #$20
        iny
        bra @gl
@gf:    pla
@gx:    rts
mn_sbnd: .byte "boundary=",0
; ersten Teil mit text/plain (sonst text/html, sonst den ersten) suchen.
; Y = Anfang des Textes, C=0 gefunden; MNENC/MNHTML/MNEND gesetzt
mn_part:
        lda #$FFFF
        STAL MNPH               ; erster HTML-Teil
@nx:    jsr mn_nbnd             ; naechste "--grenze"-Zeile
        bcs @end
        tya
        STAL MNBODY             ; Kopf des Teils
        lda #0
        STAL MNENC
        STAL MNHTML
        lda #mn_hcte
        jsr mn_hdr
        bcs @ct
        jsr mn_enc
@ct:    lda #mn_hctype
        jsr mn_hdr
        bcs @plain              ; ohne Angabe: Text
        BRD
        ora #$20
        cmp #'t'
        bne @skip
        iny
        iny
        iny
        iny
        iny
        BRD
        ora #$20
        cmp #'p'
        beq @plain
        cmp #'h'
        bne @skip
        LDAL MNPH
        cmp #$FFFF
        bne @skip
        LDAL MNBODY
        STAL MNPH
        LDAL MNENC
        STAL MNPE
@skip:  LDAL MNBODY
        tay
        bra @nx
@plain: jsr mn_bstart
        clc
        rts
@end:   LDAL MNPH               ; kein Text: HTML-Teil
        cmp #$FFFF
        beq @no
        STAL MNBODY
        LDAL MNPE
        STAL MNENC
        lda #1
        STAL MNHTML
        jsr mn_bstart
        clc
        rts
@no:    sec
        rts
; ab Y die naechste Zeile "--grenze" suchen; Y = hinter ihr. C=1 keine
mn_nbnd:
@l:     cpy WPTR
        bcs @no
        BRD
        cmp #'-'
        bne @sk
        jsr mn_isb
        bcc @y
@sk:    cpy WPTR
        bcs @no
        BRD
        iny
        cmp #10
        bne @sk
        bra @l
@y:     cpy WPTR                ; Rest der Zeile ueberspringen
        bcs @no
        BRD
        iny
        cmp #10
        bne @y
        clc
        rts
@no:    sec
        rts
; steht bei Y "--grenze"? C=0 ja (Y bleibt)
mn_isb: phy
        BRD
        cmp #'-'
        bne @no
        iny
        BRD
        cmp #'-'
        bne @no
        iny
        ldx #0
@l:     txa
        CMPL MNBL
        bcs @y
        BRD
        sep #$20
        CMPLX MNBND
        rep #$20
        bne @no
        iny
        inx
        bra @l
@y:     ply
        clc
        rts
@no:    ply
        sec
        rts

; Text ab Y bis zum Ende (oder zur Grenze) ausgeben: Punkte am Zeilenanfang,
; quoted-printable, Base64; CR weg. Text-Teile geschuetzt, HTML roh
mn_text:
        lda #1
        STAL MNBOL              ; am Zeilenanfang
        STAL MNB64O
        lda #0
        STAL X5B64N
@l:     cpy WPTR
        bcc *+5
        jmp b64_fl
        LDAL MNBOL
        beq @c
        BRD
        cmp #'.'
        bne @b0
        iny                     ; ".." -> ".", "." + CR LF = Ende
        BRD
        cmp #'.'
        beq @c0
        jmp b64_fl
@b0:    LDAL MNMP               ; Grenze?
        beq @c
        BRD
        cmp #'-'
        bne @c
        jsr mn_isb
        bcs @c
        jmp b64_fl
@c0:
@c:     lda #0
        STAL MNBOL
        BRD
        cmp #10
        bne @c1
        lda #1
        STAL MNBOL
        LDAL MNENC
        cmp #2
        beq @nx
        lda #10
        jsr mn_out
        bra @nx
@c1:    cmp #13
        beq @nx
        pha
        LDAL MNENC
        cmp #1
        beq @qp
        cmp #2
        beq @b64
        pla
        jsr mn_out
        bra @nx
@qp:    pla
        cmp #'='
        bne @q2
        iny
        BRD
        cmp #13                 ; weicher Umbruch
        beq @soft
        cmp #10
        beq @soft2
        jsr x5_hex2
@q2:    jsr mn_out
        bra @nx
@soft:  iny                     ; CR LF ueberspringen
@soft2: bra @nx
@b64:   pla
        jsr x5_b64v
        bcs @nx
        jsr mn_b64o
@nx:    iny
        jmp @l
; Zeichen ausgeben: Text geschuetzt, HTML roh
mn_out: pha
        LDAL MNHTML
        bne @h
        pla
        jmp h5_esc
@h:     pla
        jmp h5_c
; Base64-Wert A (Ausgabe ueber mn_out)
mn_b64o:
        pha
        lda #1
        STAL MNB64O
        pla
        jmp b64_in

; ---------- NNTP ----------
mn_news:
        lda #0
        jsr x5n_rd
        bcc *+3
        rts
        jsr x5n_code
        cmp #200
        beq @ok
        cmp #201
        beq @ok
        lda #mn_tsrv
        ldx #mn_tsrv_en
        jmp mn_err
@ok:    jsr x5n_hasa
        beq @p
        jsr x5n_q0
        lda #nn_cusr
        jsr x5n_qs
        lda #0
        jsr x5n_qa
        jsr x5n_send
        bcc *+3
        rts
        lda #0
        jsr x5n_rd
        bcc *+3
        rts
        jsr x5n_code
        cmp #281
        beq @p
        cmp #381
        bne @ae
        jsr x5n_q0
        lda #nn_cpas
        jsr x5n_qs
        lda #1
        jsr x5n_qa
        jsr x5n_send
        bcc *+3
        rts
        lda #0
        jsr x5n_rd
        bcc *+3
        rts
        jsr x5n_code
        cmp #281
        beq @p
@ae:    lda #mn_tauth
        ldx #mn_tauth_en
        jmp mn_err
@p:     jsr nn_path
        jsr mr_sgrp
        LDAL MNGRP
        and #$00FF
        bne @g
        jmp nn_home
@g:     LDAL MNN
        beq @gl
        jmp nn_art
@gl:    jmp nn_group

; Pfad: /gruppe, /gruppe?bis, /gruppe/nummer, /?g=gruppe -> MNGRP, MNUP, MNN
nn_path:
        lda #0
        STAL MNGRP
        STAL MNUP
        STAL MNN
        ldy #WB_PATH
        BRD
        clc
        adc #WB_PATH+1
        STAL X5E
        ldy #WB_PATH+2          ; hinter '/'
        tya
        CMPL X5E
        bcc *+3
        rts
        BRD
        cmp #'?'                ; Formular: ?g=gruppe
        bne @n
        iny
        iny
        iny
@n:     tya
        CMPL X5E
        bcs @e
        BRD
        cmp #'/'
        beq @art
        cmp #'?'
        beq @up
        cmp #'&'
        beq @e
        cmp #'+'
        beq @e
        cmp #' '+1
        bcc @e
        pha
        LDAL MNGRP
        and #$00FF
        inc a
        cmp #80
        bcs @f
        sep #$20
        STAL MNGRP
        rep #$20
        tax
        pla
        jsr x5_lower
        sep #$20
        STALX MNGRP
        rep #$20
        iny
        bra @n
@f:     pla
        bra @e
@art:   iny
        jsr mn_dnum
        STAL MNN
        rts
@up:    iny
        jsr mn_dnum
        STAL MNUP
@e:     rts
x5_lower:
        cmp #'A'
        bcc @r
        cmp #'Z'+1
        bcs @r
        ora #$20
@r:     rts
; "GROUP name" senden. C=1 Netzfehler; A = Code
nn_grp: jsr x5n_q0
        lda #nn_cgrp
        jsr x5n_qs
        jsr nn_qg
        jsr x5n_send
        bcc *+3
        rts
        lda #0
        jsr x5n_rd
        bcc *+3
        rts
        jsr x5n_code
        clc
        rts
nn_qg:  LDAL MNGRP
        and #$00FF
        STAL MNGL
        ldx #0
@l:     txa
        CMPL MNGL
        bcs @r
        LDALX MNGRP+1
        and #$00FF
        jsr x5n_qc
        inx
        bra @l
@r:     rts
; Gruppenname an die Seite
h5_grp: LDAL MNGRP
        and #$00FF
        STAL MNGL
        ldx #0
@l:     txa
        CMPL MNGL
        bcs @r
        LDALX MNGRP+1
        and #$00FF
        jsr h5_esc
        inx
        bra @l
@r:     rts

; Uebersicht einer Gruppe (neueste zuerst)
nn_group:
        jsr nn_grp
        bcc *+3
        rts
        cmp #211
        beq @ok
        lda #nn_tnogrp
        ldx #nn_tnogrp_en
        jmp mn_err
@ok:    ldy #4                  ; "211 anzahl erste letzte"
        jsr mn_dnum
        iny
        jsr mn_dnum
        STAL MNF
        iny
        jsr mn_dnum
        STAL MNL
        LDAL MNUP               ; obere Grenze
        beq @u
        CMPL MNL
        bcs @u
        STAL MNL
@u:     LDAL MNL
        sec
        sbc #MNART-1
        bcc @lo
        CMPL MNF
        bcs @l2
@lo:    LDAL MNF
@l2:    STAL MNLO
        jsr x5n_q0
        lda #nn_cxov
        jsr x5n_qs
        LDAL MNLO
        jsr x5n_qn
        lda #'-'
        jsr x5n_qc
        LDAL MNL
        jsr x5n_qn
        jsr x5n_send
        bcc *+3
        rts
        lda #1
        jsr x5n_rd
        bcc *+3
        rts
        jsr x5n_code
        cmp #224
        beq @ov
        lda #nn_tnoov
        ldx #nn_tnoov_en
        jmp mn_err
@ov:    jsr h5_begin
        lda #nn_tg1             ; <title>gruppe</title><h1>gruppe</h1>
        jsr h5_z
        jsr h5_grp
        lda #nn_tg2
        jsr h5_z
        jsr h5_grp
        lda #nn_tg3
        jsr h5_z
        lda #nn_tnpost
        ldx #nn_tnpost_en
        jsr h5_zl
        jsr mn_body0            ; Zeilenanfaenge sammeln
        LDAL MNBODY
        tay
        lda #0
        STAL MNK
@cl:    cpy WPTR
        bcs @ce
        BRD
        cmp #'.'
        beq @ce
        LDAL MNK
        cmp #32
        bcs @ce
        asl
        tax
        tya
        STALX MNLA
        INCL MNK
@sk:    cpy WPTR
        bcs @ce
        BRD
        iny
        cmp #10
        bne @sk
        bra @cl
@ce:    LDAL MNK
        bne @ol
        lda #nn_tempty
        ldx #nn_tempty_en
        jsr h5_zl
@ol:    LDAL MNK                ; rueckwaerts ausgeben
        beq @ft
        dec a
        STAL MNK
        asl
        tax
        LDALX MNLA
        STAL MNLS0
        lda #mn_tp1
        jsr h5_z
        jsr h5_url
        jsr h5_grp
        lda #'/'
        jsr h5_c
        LDAL MNLS0              ; Feld 0: Nummer
        tay
        jsr mn_dnum
        jsr h5_num
        lda #mn_tp2
        jsr h5_z
        lda #1                  ; Betreff
        jsr nn_fld
        jsr h5_hval
        lda #mn_tp3
        jsr h5_z
        lda #2                  ; Absender
        jsr nn_fld
        jsr h5_hval
        lda #mn_tsep
        jsr h5_z
        lda #3                  ; Datum
        jsr nn_fld
        jsr h5_hval
        lda #mn_tp4
        jsr h5_z
        bra @ol
@ft:    LDAL MNLO               ; aeltere
        CMPL MNF
        beq @nf
        bcc @nf
        lda #mn_tp1
        jsr h5_z
        jsr h5_url
        jsr h5_grp
        lda #'?'
        jsr h5_c
        LDAL MNLO
        dec a
        jsr h5_num
        lda #mn_tp2
        jsr h5_z
        lda #nn_told
        ldx #nn_told_en
        jsr h5_zl
        lda #nn_tend
        jsr h5_z
@nf:    lda #mn_tp1             ; alle Gruppen
        jsr h5_z
        jsr h5_url
        lda #mn_tp2
        jsr h5_z
        lda #nn_tall
        ldx #nn_tall_en
        jsr h5_zl
        lda #nn_tend
        jsr h5_z
        jmp h5_fin
; Feld A (Tab-getrennt) der Zeile MNLS0 -> Y..X
nn_fld: STAL X5K
        LDAL MNLS0
        tay
@l:     LDAL X5K
        beq @s
@t:     cpy WPTR
        bcs @s
        BRD
        iny
        cmp #10
        beq @s0
        cmp #9
        bne @t
        DECL X5K
        bra @l
@s0:    dey
@s:     tya                     ; Anfang merken
        STAL X5K
        tyx                     ; Ende: Tab oder Zeilenende
@e:     txy
        cpy WPTR
        bcs @r
        BRD
        cmp #9
        beq @r
        cmp #13
        beq @r
        cmp #10
        beq @r
        inx
        bra @e
@r:     LDAL X5K
        tay
        rts

; ein Beitrag
nn_art: jsr nn_grp
        bcc *+3
        rts
        cmp #211
        beq @ok
        lda #nn_tnogrp
        ldx #nn_tnogrp_en
        jmp mn_err
@ok:    jsr x5n_q0
        lda #nn_cart
        jsr x5n_qs
        LDAL MNN
        jsr x5n_qn
        jsr x5n_send
        bcc *+3
        rts
        lda #1
        jsr x5n_rd
        bcc *+3
        rts
        jsr x5n_code
        cmp #220
        beq @a
        lda #nn_tnoart
        ldx #nn_tnoart_en
        jmp mn_err
@a:     jsr h5_begin
        jsr mn_title
        lda #mn_tp1             ; zurueck zur Gruppe
        jsr h5_z
        jsr h5_url
        jsr h5_grp
        lda #mn_tp2
        jsr h5_z
        lda #nn_tback
        ldx #nn_tback_en
        jsr h5_zl
        jsr h5_grp
        lda #nn_tend
        jsr h5_z
        lda #mn_treply
        ldx #mn_treply_en
        jsr h5_zl
        jsr mn_render
        jmp h5_fin

; Startseite eines Servers: bekannte Gruppen, Feld fuer einen Namen
nn_home:
        jsr h5_begin
        lda #nn_th1
        ldx #nn_th1_en
        jsr h5_zl
        ldy #WB_HOST
        jsr h5_bs
        lda #nn_th2
        ldx #nn_th2_en
        jsr h5_zl
        lda #nn_glist
        jsr x5_kb
        ldy #0
@g:     lda [LP2],y             ; Gruppen (0-getrennt, 0 0 am Ende)
        and #$00FF
        beq @f
        phy
        lda #mn_tp1
        jsr h5_z
        jsr h5_url
        lda #nn_glist
        jsr x5_kb
        ply
        jsr @nm
        phy
        lda #mn_tp2
        jsr h5_z
        lda #nn_glist
        jsr x5_kb
        ply
        jsr @nm
        phy
        lda #nn_tend
        jsr h5_z
        lda #nn_glist
        jsr x5_kb
        ply
@sk:    lda [LP2],y
        iny
        and #$00FF
        bne @sk
        bra @g
@f:     lda #nn_tf1             ; <form action="news://...
        jsr h5_z
        jsr h5_url
        lda #nn_tf2
        ldx #nn_tf2_en
        jsr h5_zl
        jmp h5_fin
@nm:    phy                     ; Name ab Y ausgeben (LP2 bleibt)
@n1:    lda [LP2],y
        and #$00FF
        beq @n2
        jsr h5_c
        iny
        bra @n1
@n2:    ply
        rts
mn_shw:  .addr mn_hfrom, mn_hto, mn_hsub, mn_hdate
mn_shwd: .addr mn_lfrom, mn_lto, mn_lsub, mn_ldate
mn_shwe: .addr mn_lfrom_en, mn_lto_en, mn_lsub_en, mn_ldate_en
nn_glist: .byte "comp.sys.apple2",0,"comp.sys.apple2.programmer",0,"comp.sys.apple2.gno",0
          .byte "comp.sys.apple2.marketplace",0,"comp.emulators.apple2",0,"comp.sys.apple2.comm",0,0

MNQ:    .res 2
MNMODE: .res 2
MNTR:   .res 2
MNT0:   .res 2
MNW0:   .res 2
MNLS:   .res 2
MNLS0:  .res 2
MNPR:   .res 2
MNPORT: .res 2
MNN:    .res 2
MNI:    .res 2
MNK:    .res 2
MNCNT:  .res 2
MNBODY: .res 2
MNMP:   .res 2
MNHTML: .res 2
MNENC:  .res 2
MNPH:   .res 2
MNPE:   .res 2
MNBOL:  .res 2
MNB64O: .res 2
MNF:    .res 2
MNL:    .res 2
MNLO:   .res 2
MNUP:   .res 2
MNLA:   .res 64
MNGRP:  .res 82
MNBND:  .res 72
MNBL:   .res 2
MNGL:   .res 2
X5I:    .res 2
X5J:    .res 2
X5K:    .res 2
X5E:    .res 2
X5T:    .res 2
X5H0:   .res 2
X5ENC:  .res 2
X5B64N: .res 2
X5B64Q: .res 4
