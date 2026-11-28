; ================================================================
; GS/OS95 Browser: FTP-Anmeldung aus der Adresse (ftp://name:pw@server/)
; und Hochladen (STOR) ueber die Uthernet II. Bank X5.
; Die Verzeichnisseite hat ein Formular: ...verzeichnis/?put=*:PFAD:DATEI
; ================================================================

; USER/PASS-Befehl nach WB_REQ: A = 0 USER, 1 PASS. X = Ende (fuer ft_send)
xf_ftp_auth:
        STAL FPA
        jsr x5n_q0
        jsr x5n_ptr
        LDAL FPA
        bne @p
        lda #mn_cuser
        jsr x5n_qs
        jsr x5n_hasa
        beq @anon
        lda #0
        jsr x5n_qa
        bra @e
@anon:  lda #fp_anon
        jsr x5n_qs
        bra @e
@p:     lda #mn_cpass
        jsr x5n_qs
        jsr x5n_hasa
        beq @gs
        lda #1
        jsr x5n_qa
        bra @e
@gs:    lda #fp_gs
        jsr x5n_qs
@e:     LDAL MNQ
        clc
        adc #WB_REQ
        tax
        rtl
fp_anon: .byte 9,"anonymous"
fp_gs:   .byte 5,"gs95@"

; "?put=" im Pfad? C=1 ja, FPQ = Stelle des '?'
xf_ftp_isput:
        jsr x5n_ptr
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
        cmp #'?'
        beq @q
        iny
        bra @l
@q:     tya
        STAL FPQ
        iny
        BRD
        ora #$20
        cmp #'p'
        bne @no
        sec
        rtl
@no:    clc
        rtl

; Hochladen. Steuerverbindung steht, angemeldet, TYPE I gesendet.
; C=1, A=$FFFF: Seite steht. C=1, A=0: Netzfehler
xf_ftp_put:
        jsr x5n_ptr
        lda WPORT
        STAL MNPORT
        lda #u5_hftp
        STAL MNPR
        jsr fp_parse            ; Zieldatei FPATH, Name FPNM
        jsr fp_open
        bcc @o
        lda WPTR                ; (keine Serverzeile zeigen)
        STAL MNLS
        lda #fp_tnf
        ldx #fp_tnf_en
        jsr mn_err
        bra @pg
@o:     jsr fp_go
        php
        pha
        jsr fp_close
        pla
        plp
        bcs @ne
@pg:    lda #$FFFF
        sec
        rtl
@ne:    lda #0
        sec
        rtl
u5_hftp: .byte "ftp://",0

; Pfad hinter "put=" (%xx und + entschluesselt) -> FPATH (GS/OS), Name -> FPNM
fp_parse:
        LDAL FPQ
        clc
        adc #5                  ; "?put="
        tay
        ldx #0
@l:     tya
        CMPL X5E
        bcs @e
        BRD
        cmp #'&'
        beq @e
        cmp #'+'
        bne @pc
        lda #' '
        bra @pu
@pc:    cmp #'%'
        bne @pu
        iny
        jsr x5_hex2
@pu:    cmp #'/'                ; ProDOS-Schreibweise erlaubt
        bne @pp
        lda #':'
@pp:    cpx #64
        bcs @n
        sep #$20
        STALX FPATH+2
        rep #$20
        inx
@n:     iny
        bra @l
@e:     txa
        STAL FPATH
        ; Name: hinter dem letzten ':'
        lda #0
        STAL FPNM
@nl:    dex
        bmi @ns
        LDALX FPATH+2
        and #$00FF
        cmp #':'
        bne @nl
@ns:    inx
@nc:    txa
        CMPL FPATH
        bcs @r
        LDALX FPATH+2
        and #$00FF
        phx
        pha
        LDAL FPNM
        and #$00FF
        inc a
        cmp #64
        bcs @nf
        sep #$20
        STAL FPNM
        rep #$20
        tax
        pla
        sep #$20
        STALX FPNM
        rep #$20
        plx
        inx
        bra @nc
@nf:    pla
        plx
@r:     LDAL FPNM
        and #$00FF
        STAL FPNL
        rts

fp_open:
        lda #2                  ; Open
        STAL FPPB
        lda #FPATH
        STAL FPPB+4
        phk
        phk
        pla
        and #$00FF
        STAL FPPB+6
        lda #$2010
        ldx #FPPB
        jsr x5_gsos
        bcs @r
        LDAL FPPB+2
        STAL FPREF
        lda #0
        STAL FPSUM
        STAL FPSUM+2
@r:     rts
fp_close:
        lda #1
        STAL FPPB
        LDAL FPREF
        STAL FPPB+2
        lda #$2014
        ldx #FPPB
        jmp x5_gsos

; Dialog: CWD, PASV, Datenverbindung, STOR, Daten, Ende. C=1 Netzfehler
fp_go:  LDAL FPQ                ; Verzeichnis (zwischen "/" und "?")
        cmp #WB_PATH+3
        bcc @pasv
        jsr x5n_q0
        lda #fp_ccwd
        jsr x5n_qs
        ldy #WB_PATH+1
@d:     tya
        CMPL FPQ
        bcs @ds
        BRD
        cmp #'%'
        bne @dp
        iny
        jsr x5_hex2
@dp:    jsr x5n_qc
        iny
        bra @d
@ds:    jsr fp_cmd
        bcc *+3
        rts
        cmp #300
        bcc @pasv
        lda #fp_tdir
        ldx #fp_tdir_en
        jmp fp_err
@pasv:  jsr x5n_q0
        lda #fp_cpasv
        jsr x5n_qs
        jsr fp_cmd
        bcc *+3
        rts
        cmp #227
        beq @pv
        lda #fp_tpasv
        ldx #fp_tpasv_en
        jmp fp_err
@pv:    jsr fp_ppasv            ; -> DPORT
        lda #1                  ; Datenverbindung auf Socket 1
        sta NSOCK
        JSLF xf_tcp_open
        stz NSOCK
        bcc *+3
        rts
        jsr x5n_ptr
        jsr x5n_q0              ; STOR name
        lda #fp_cstor
        jsr x5n_qs
        ldx #0
@sn:    txa
        CMPL FPNL
        bcs @se
        LDALX FPNM+1
        and #$00FF
        jsr x5n_qc
        inx
        bra @sn
@se:    jsr fp_cmd
        bcc *+3
        rts
        cmp #100
        bcc @nst
        cmp #200
        bcc @send
@nst:   JSLF xf_tcp_fin1
        lda #fp_tstor
        ldx #fp_tstor_en
        jmp fp_err
@send:  lda #4                  ; Read: 1 KB nach $1000 in der Pufferbank
        STAL FPPB
        LDAL FPREF
        STAL FPPB+2
        lda #$1000
        STAL FPPB+4
        lda NWB
        STAL FPPB+6
        lda #1024
        STAL FPPB+8
        lda #0
        STAL FPPB+10
        STAL FPPB+12
        lda #$2012
        ldx #FPPB
        jsr x5_gsos
        LDAL FPPB+12
        beq @fin
        sta WCNT
        clc
        ADCL FPSUM
        STAL FPSUM
        lda #0
        ADCL FPSUM+2
        STAL FPSUM+2
        lda #1
        sta NSOCK
        lda #$1000
        sta WPTR
        JSLF xf_tcp_write
        stz NSOCK
        bcc *+3
        rts
        LDAL FPPB+12
        cmp #1024
        bcs @send
@fin:   JSLF xf_tcp_fin1
        lda #2                  ; 226 auf der Steuerverbindung
        jsr x5n_rd
        bcc *+3
        rts
        jsr x5n_code
        cmp #300
        bcc @ok
        lda #fp_tstor
        ldx #fp_tstor_en
        jmp fp_err
@ok:    jsr h5_begin            ; fertig
        lda #fp_tok1
        ldx #fp_tok1_en
        jsr h5_zl
        ldx #0
@on:    txa
        CMPL FPNL
        bcs @oe
        LDALX FPNM+1
        and #$00FF
        jsr h5_esc
        inx
        bra @on
@oe:    lda #fp_tok2
        jsr h5_z
        LDAL FPSUM              ; Bytes (bis 65535 genau, sonst KB)
        LDAL FPSUM+2
        bne @kb
        LDAL FPSUM
        jsr h5_num
        lda #fp_tby
        jsr h5_z
        bra @lk
@kb:    LDAL FPSUM+2
        xba
        STAL X5T
        LDAL FPSUM
        xba
        and #$00FF
        ORAL X5T
        lsr
        lsr
        jsr h5_num
        lda #fp_tkb
        jsr h5_z
@lk:    lda #mn_tp1             ; zurueck zum Verzeichnis
        jsr h5_z
        jsr h5_url
        ldy #WB_PATH+2
@lp:    tya
        CMPL FPQ
        bcs @le
        BRD
        jsr h5_esc
        iny
        bra @lp
@le:    lda #mn_tp2
        jsr h5_z
        lda #fp_tback
        ldx #fp_tback_en
        jsr h5_zl
        lda #nn_tend
        jsr h5_z
        jsr h5_fin
        clc
        rts
; Fehlerseite (Text A/X und Serverzeile), C=0
fp_err: jsr mn_err
        clc
        rts
; Befehl senden, FTP-Antwort lesen -> A = Code. C=1 Netzfehler
fp_cmd: jsr x5n_send
        bcs @r
        lda #2
        jsr x5n_rd
        bcs @r
        jsr x5n_code
        clc
@r:     rts
; "227 ... (h1,h2,h3,h4,p1,p2)" -> DPORT (die Adresse bleibt die des Servers)
fp_ppasv:
        LDAL MNLS
        tay
@f:     cpy WPTR
        bcs @r
        BRD
        iny
        cmp #'('
        bne @f
        ldx #4                  ; vier Zahlen ueberspringen
@s:     jsr mn_dnum
        iny
        dex
        bne @s
        jsr mn_dnum
        xba
        and #$FF00
        STAL X5H0
        iny
        jsr mn_dnum
        ORAL X5H0
        sta DPORT
@r:     rts

FPA:    .res 2
FPQ:    .res 2
FPREF:  .res 2
FPSUM:  .res 4
FPPB:   .res 16
FPATH:  .res 2+66
FPNM:   .res 66
FPNL:   .res 2
