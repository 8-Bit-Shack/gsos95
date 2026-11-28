; ================================================================
; GS/OS95 Browser: IRC wie bei mIRC (Teil von x4.s, XCODE4)
; xf_irc_fmt: eine empfangene Zeile (TN_IN, TNLL) aufbereiten:
;   Uhrzeit, <nick> Text, * Aktionen (/me), -nick- Notizen, *nick* privat,
;   <nick:#kanal> aus anderen Kanaelen, Betreten/Verlassen/Gehen/Namen auf
;   Deutsch oder Englisch, mIRC-Steuerzeichen (fett, Farben weg), UTF-8,
;   eigener Spitzname in einer Zeile -> ganze Zeile fett.
;   Antworten (PONG, JOIN nach 001, CTCP VERSION/PING, NICK bei 433) kommen
;   in die Sendeschlange (WB_REQ, TNPEND/TNPU wie tn_qbeg/tn_qend).
; xf_irc_cmd: Eingabezeile (WB_URL) senden: Text an den Kanal, /me, /msg,
;   /join (wechselt den Kanal), /query (Gespraechspartner), /part, /quit,
;   /nick, /names, sonst "/befehl rest" -> BEFEHL rest.
; Ausgabe fuer den Schirm: TN_OUT (IRCN Bytes), Code2 gibt sie mit tn_put aus
; (Latin-1 ab $A0 ueber tn_hi, $80..$86 sind schon Umlaute der Schrift).
; ================================================================
TN_OUT  = $F200
IRMAX   = $03F0

        .pushseg
        .segment "BSS"
IRCN:   .res 2                  ; Bytes in TN_OUT
IRSK:   .res 2                  ; 0 = Schirm, 1 = Sendeschlange
IRBASE: .res 2                  ; Zeile: Anfang im Puffer
IRLIM:  .res 2                  ;        Laenge
IRBD:   .res 2                  ; fett gerade an
IRBB:   .res 2                  ; fett als Grundzustand (eigener Name)
IRP:    .res 2
IRNS:   .res 2                  ; Absender
IRNE:   .res 2
IRCS:   .res 2                  ; Befehl
IRCE:   .res 2
IRP1:   .res 2                  ; erster Wert
IRP1E:  .res 2
IRP1C:  .res 2                  ; erster Wert begann mit ':'
IRTX:   .res 2                  ; Text nach ':'
IRF:    .res 2
IRA:    .res 2
IRB:    .res 2
IRL:    .res 2
IRL2:   .res 2
IRT:    .res 2
IRT2:   .res 2
IRT3:   .res 2
IRT4:   .res 2
IRT5:   .res 2
IRS1:   .res 2
IRS2:   .res 2
IRMX:   .res 2
        .popseg

; ---------- Zeichen holen: A = Index -> A (C=1 hinter dem Ende) ----------
ir_rd:  cmp IRLIM
        bcs @e
        clc
        adc IRBASE
        tay
        lda [PSRC],y
        and #$00FF
        clc
        rts
@e:     lda #0
        sec
        rts
ir_lc:  cmp #'A'
        bcc @r
        cmp #'Z'+1
        bcs @r
        ora #$20
@r:     rts
ir_isd: cmp #'0'                ; Ziffer? C=1 ja
        bcc @n
        cmp #'9'+1
        bcs @n
        sec
        rts
@n:     clc
        rts

; ---------- Ausgabe ----------
ir_o:   pha                     ; auf den Schirm (TN_OUT)
        lda IRCN
        cmp #IRMAX
        bcs @x
        clc
        adc #TN_OUT
        tay
        pla
        sep #$20
        sta [PSRC],y
        rep #$20
        inc IRCN
        rts
@x:     pla
        rts
ir_r:   ldy UWR                 ; in die Sendeschlange
        cpy #WB_URL-1
        bcs @r
        sep #$20
        sta [PSRC],y
        rep #$20
        inc UWR
@r:     rts
ir_put: ldx IRSK
        bne @q
        jmp ir_o
@q:     cmp #$80                ; Umlaute der Schrift als UTF-8 senden
        bcc @r
        ldx IRBASE
        cpx #TN_IN
        beq @r
        cmp #$87
        bcs @r
        sec
        sbc #$80
        tax
        lda #$C3
        jsr ir_r
        LDALX ir_utf
        and #$00FF
@r:     jmp ir_r
ir_utf: .byte $A4,$B6,$BC,$84,$96,$9C,$9F
; Text X (diese Bank, Laenge + Text)
ir_os:  jsr ha_lp
        lda [LP2]
        and #$00FF
        sta IRL
        ldy #1
@l:     cpy IRL
        beq @c
        bcs @r
@c:     lda [LP2],y
        and #$00FF
        phy
        jsr ir_put
        ply
        iny
        bra @l
@r:     rts
; Text X (diese Bank): Deutsch, dahinter Englisch
ir_osl: lda LANG
        beq @d
        jsr ha_lp
        lda [LP2]
        and #$00FF
        sec
        adc LP2
        tax
@d:     jmp ir_os
; Text X (Hauptbank, Laenge + Text)
ir_om:  stx IRT5
        lda a:0,x
        and #$00FF
        sta IRL
        ldx #0
@l:     cpx IRL
        bcs @r
        inx
        phx
        txa
        clc
        adc IRT5
        tax
        lda a:0,x
        and #$00FF
        jsr ir_put
        plx
        bra @l
@r:     rts
; Zeilenstueck A..X-1 unveraendert
ir_or:  stx IRT2
        sta IRT
@l:     lda IRT
        cmp IRT2
        bcs @r
        jsr ir_rd
        bcs @r
        jsr ir_put
        inc IRT
        bra @l
@r:     rts
ir_onk: lda IRNS                ; Absender
        ldx IRNE
        jmp ir_or
ir_op1: lda IRP1
        ldx IRP1E
        jmp ir_or
ir_bset:
        lda IRBD
        beq @a
        lda #$11
        jmp ir_o
@a:     lda #$10
        jmp ir_o

; ---------- Text ab A bis zum Zeilenende, mit mIRC-Zeichen und UTF-8 ----------
ir_otx: sta IRT
@l:     lda IRT
        jsr ir_rd
        bcc @g
        jmp @end
@g:     inc IRT
        cmp #$02                ; fett an/aus
        bne @n1
        lda IRBD
        eor #1
        sta IRBD
        jsr ir_bset
        bra @l
@n1:    cmp #$0F                ; alles zuruecksetzen
        bne @n2
        lda IRBB
        cmp IRBD
        beq @l
        sta IRBD
        jsr ir_bset
        bra @l
@n2:    cmp #$03                ; Farbe: Ziffern (und ,Ziffern) weglassen
        bne @n3
        jsr ir_dig
        jsr ir_dig
        lda IRT
        jsr ir_rd
        cmp #','
        bne @l
        lda IRT
        inc a
        jsr ir_rd
        jsr ir_isd
        bcc @l
        inc IRT
        jsr ir_dig
        jsr ir_dig
        bra @l
@n3:    cmp #$20
        bcc @l
        cmp #$80
        bcc @put
        cmp #$87                ; eigene Eingabe: Umlaute der Schrift
        bcs @n4
        ldx IRBASE
        cpx #TN_IN
        bne @put
@n4:    cmp #$C2
        beq @u2
        cmp #$C3
        beq @u3
        cmp #$C0
        bcs @um
        cmp #$A0                ; Latin-1
        bcs @put
        jmp @l
@u2:    ldx #0
        bra @u
@u3:    ldx #$40
@u:     stx IRT2
        lda IRT
        jsr ir_rd
        bcs @lat
        cmp #$80
        bcc @lat
        cmp #$C0
        bcs @lat
        inc IRT
        clc
        adc IRT2
        cmp #$A0
        bcs @put
        jmp @l
@lat:   lda IRT2                ; kein UTF-8: Zeichen selbst (Latin-1)
        beq @c2
        lda #$C3
        bra @put
@c2:    lda #$C2
        bra @put
@um:    lda IRT                 ; anderes UTF-8: Folgebytes weglassen
        jsr ir_rd
        bcs @q
        cmp #$80
        bcc @q
        cmp #$C0
        bcs @q
        inc IRT
        bra @um
@q:     lda #'?'
@put:   jsr ir_o
        jmp @l
@end:   rts
ir_dig: lda IRT
        jsr ir_rd
        jsr ir_isd
        bcc @r
        inc IRT
@r:     rts

; ---------- Zeile anfangen / beenden ----------
ir_beg: stz IRBD
        stz IRBB
        pha                     ; [hh:mm]
        pha
        pha
        pha
        TOOL $0D03              ; ReadTimeHex
        pla
        xba
        and #$00FF
        sta IRT4                ; Minute
        pla
        and #$00FF
        sta IRT3                ; Stunde
        pla
        pla
        lda #'['
        jsr ir_o
        lda IRT3
        jsr ir_n2
        lda #':'
        jsr ir_o
        lda IRT4
        jsr ir_n2
        lda #']'
        jsr ir_o
        lda #' '
        jmp ir_o
ir_n2:  ldx #0
@t:     cmp #10
        bcc @o
        sbc #10
        inx
        bra @t
@o:     pha
        txa
        clc
        adc #'0'
        jsr ir_o
        pla
        clc
        adc #'0'
        jmp ir_o
ir_end: lda IRBD
        beq @n
        stz IRBD
        lda #$10
        jsr ir_o
@n:     lda #$0A
        jmp ir_o

; ---------- Sendeschlange ----------
ir_qb:  lda #1
        sta IRSK
        lda TNPEND
        bne @c
        lda #WB_REQ
        sta UWR
        lda #1
        sta TNPEND
        rts
@c:     lda TNPU
        sta UWR
        rts
ir_qe:  lda #13
        jsr ir_r
        lda #10
        jsr ir_r
        lda UWR
        sta TNPU
        stz IRSK
        rts

; ---------- Zerlegen ----------
ir_w:   lda IRP                 ; bis zum Leerzeichen
        jsr ir_rd
        bcs @r
        cmp #' '
        beq @r
        inc IRP
        bra ir_w
@r:     rts
ir_ss:  lda IRP                 ; Leerzeichen ueberspringen
        jsr ir_rd
        bcs @r
        cmp #' '
        bne @r
        inc IRP
        bra ir_ss
@r:     rts
ir_parse:
        stz IRNS
        stz IRNE
        stz IRP
        stz IRP1C
        lda #0
        jsr ir_rd
        cmp #':'
        bne @c
        lda #1
        sta IRNS
        sta IRP
@nk:    lda IRP                 ; Spitzname bis '!' oder Leerzeichen
        jsr ir_rd
        bcs @ne
        cmp #'!'
        beq @ne
        cmp #' '
        beq @ne
        inc IRP
        bra @nk
@ne:    lda IRP
        sta IRNE
        jsr ir_w
        jsr ir_ss
@c:     lda IRP
        sta IRCS
        jsr ir_w
        lda IRP
        sta IRCE
        jsr ir_ss
        lda IRP
        sta IRP1
        jsr ir_rd
        cmp #':'
        bne @p
        inc IRP1
        inc IRP1C
@p:     jsr ir_w
        lda IRP
        sta IRP1E
        lda IRCE                ; Text nach dem ersten ':' hinter dem Befehl
        sta IRP
@t:     lda IRP
        jsr ir_rd
        bcs @tn
        inc IRP
        cmp #':'
        bne @t
        lda IRP
        sta IRTX
        rts
@tn:    lda IRLIM
        sta IRTX
        rts
; Befehl IRCS..IRCE gleich Text X (diese Bank, gross/klein egal)? C=1 ja
ir_is:  jsr ha_lp
        lda [LP2]
        and #$00FF
        sta IRL
        lda IRCE
        sec
        sbc IRCS
        cmp IRL
        bne @n
        ldx #0
@l:     cpx IRL
        bcs @y
        txa
        clc
        adc IRCS
        jsr ir_rd
        jsr ir_lc
        sta IRT
        txy
        iny
        lda [LP2],y
        and #$00FF
        jsr ir_lc
        cmp IRT
        bne @n
        inx
        bra @l
@y:     sec
        rts
@n:     clc
        rts
; Stueck IRA..IRB gleich Text X (Hauptbank, gross/klein egal)? C=1 ja
ir_eqm: stx IRT5
        lda a:0,x
        and #$00FF
        sta IRL2
        lda IRB
        sec
        sbc IRA
        cmp IRL2
        bne @n
        ldx #0
@l:     cpx IRL2
        bcs @y
        txa
        clc
        adc IRA
        jsr ir_rd
        jsr ir_lc
        sta IRT4
        phx
        txa
        clc
        adc IRT5
        tax
        lda a:1,x
        plx
        and #$00FF
        jsr ir_lc
        cmp IRT4
        bne @n
        inx
        bra @l
@y:     sec
        rts
@n:     clc
        rts
; Stueck IRA..IRB nach X (Hauptbank, Laenge + Text, hoechstens IRMX)
ir_setm:
        stx IRT5
        lda IRB
        sec
        sbc IRA
        cmp IRMX
        bcc @k
        lda IRMX
@k:     sta IRL2
        sep #$20
        sta a:0,x
        rep #$20
        ldx #0
@l:     cpx IRL2
        bcs @r
        txa
        clc
        adc IRA
        jsr ir_rd
        pha
        txa
        clc
        adc IRT5
        tay
        pla
        sep #$20
        sta a:1,y
        rep #$20
        inx
        bra @l
@r:     rts

; eigener Name im Text? -> ganze Zeile fett
ir_hl:  lda TNNICK
        and #$00FF
        beq @r
        sta IRL2
        lda IRTX
        sta IRT3
@o:     lda IRT3
        clc
        adc IRL2
        cmp IRLIM
        beq @k
        bcs @r
@k:     ldx #0
@i:     txa
        clc
        adc IRT3
        jsr ir_rd
        jsr ir_lc
        sta IRT4
        lda TNNICK+1,x
        and #$00FF
        jsr ir_lc
        cmp IRT4
        bne @nx
        inx
        cpx IRL2
        bcc @i
        lda #1
        sta IRBB
        sta IRBD
        lda #$11
        jmp ir_o
@nx:    inc IRT3
        bra @o
@r:     rts

; JOIN #kanal in die Schlange
ir_join:
        lda TNCH
        and #$00FF
        beq @r
        jsr ir_qb
        ldx #irs_join
        jsr ir_os
        ldx #TNCH
        jsr ir_om
        jmp ir_qe
@r:     rts

; ================= empfangene Zeile =================
xf_irc_fmt:
        jsr wf_ptr
        stz IRCN
        stz IRSK
        lda #TN_IN
        sta IRBASE
        lda TNLL
        sta IRLIM
        beq @r
        jsr ir_parse
        jsr ir_disp
        lda NLDY
        beq @r
        stz NLDY
        JSLF xf_nl_ref
@r:     rtl

ir_disp:
        ldx #irs_ping
        jsr ir_is
        bcc @n0
        jsr ir_qb               ; PING :x -> PONG :x
        ldx #irs_pong
        jsr ir_os
        lda IRCE
        inc a
        ldx IRLIM
        jsr ir_or
        jmp ir_qe
@n0:    ldx #irs_priv
        jsr ir_is
        bcc @n1
        stz IRF
        jmp ir_msg
@n1:    ldx #irs_note
        jsr ir_is
        bcc @n2
        lda #1
        sta IRF
        jmp ir_msg
@n2:    ldx #irs_cjoin
        jsr ir_is
        bcc @n3
        jsr nl_join
        ldx #irt_join1
        stx IRS1
        ldx #irt_join2
        stx IRS2
        lda #1
        jmp ir_ev
@n3:    ldx #irs_part
        jsr ir_is
        bcc @n4
        jsr nl_part
        ldx #irt_part1
        stx IRS1
        ldx #irt_part2
        stx IRS2
        lda #3
        jmp ir_ev
@n4:    ldx #irs_quit
        jsr ir_is
        bcc @n5
        jsr nl_quit
        ldx #irt_quit
        stx IRS1
        ldx #irt_leer
        stx IRS2
        lda #4
        jmp ir_ev
@n5:    ldx #irs_nick
        jsr ir_is
        bcc @n6
        jsr nl_nick
        lda IRNS                ; das bin ich? dann neuen Namen merken
        sta IRA
        lda IRNE
        sta IRB
        ldx #TNNICK
        jsr ir_eqm
        bcc @n5a
        lda IRP1
        sta IRA
        lda IRP1E
        sta IRB
        lda #11
        sta IRMX
        ldx #TNNICK
        jsr ir_setm
@n5a:   ldx #irt_nick
        stx IRS1
        ldx #irt_leer
        stx IRS2
        lda #1
        jmp ir_ev
@n6:    ldx #irs_topic
        jsr ir_is
        bcc @n7
        ldx #irt_topic
        stx IRS1
        ldx #irt_leer
        stx IRS2
        lda #8
        jmp ir_ev
@n7:    ldx #irs_kick
        jsr ir_is
        bcc @n8
        jsr nl_kick
        jsr ir_beg              ; "* op hat name aus #kanal geworfen (grund)"
        ldx #irs_star
        jsr ir_os
        jsr ir_onk
        ldx #irt_kick1
        jsr ir_osl
        lda IRA
        ldx IRB
        jsr ir_or
        ldx #irt_kick2
        jsr ir_osl
        jsr ir_op1
        ldx #irt_kick3
        jsr ir_osl
        jmp ir_rsn
@n8:    lda IRCS                ; Zahl?
        jsr ir_rd
        jsr ir_isd
        bcc @oth
        jmp ir_num
@oth:   jsr ir_beg              ; sonst: "* nick BEFEHL rest"
        ldx #irs_star
        jsr ir_os
        lda IRNE
        beq @o2
        jsr ir_onk
        lda #' '
        jsr ir_o
@o2:    lda IRCS
        jsr ir_otx
        jmp ir_end

; Ereignis: "* nick" Text IRS1 [Wert 1] Text IRS2 [(Grund)] [Text]
; A: Bit 0 Wert 1, Bit 1 Grund wenn Wert 1 kein ':' hatte, Bit 2 Grund immer,
;    Bit 3 Text ohne Klammern
ir_ev:  sta IRF
        jsr ir_beg
        ldx #irs_star
        jsr ir_os
        jsr ir_onk
        ldx IRS1
        jsr ir_osl
        lda IRF
        lsr
        bcc @a
        jsr ir_op1
@a:     ldx IRS2
        jsr ir_osl
        lda IRF
        and #8
        beq @b
        lda IRTX
        jsr ir_otx
        bra @e
@b:     lda IRF
        and #4
        bne @g
        lda IRF
        and #2
        beq @e
        lda IRP1C
        bne @e
@g:     lda IRTX
        cmp IRLIM
        bcs @e
        ldx #irs_par
        jsr ir_os
        lda IRTX
        jsr ir_otx
        lda #')'
        jsr ir_o
@e:     jmp ir_end

; " (Grund)" und Zeilenende
ir_rsn: lda IRTX
        cmp IRLIM
        bcs @e
        ldx #irs_par
        jsr ir_os
        lda IRTX
        jsr ir_otx
        lda #')'
        jsr ir_o
@e:     jmp ir_end

; Zahlen-Antworten des Servers
ir_num: ldx #irs_001
        jsr ir_is
        bcc @a
        jsr ir_join             ; angemeldet: Kanal betreten
        bra @show
@a:     ldx #irs_433            ; Name belegt: anderen nehmen
        jsr ir_is
        bcc @b
        lda TNNICK
        and #$00FF
        cmp #11
        bcs @x
        tax
        inc a
        sep #$20
        sta TNNICK
        lda #'_'
        sta TNNICK+1,x
        rep #$20
        bra @s
@x:     sep #$20                ; voll: letztes Zeichen aendern
        lda TNNICK+11
        eor #1
        sta TNNICK+11
        rep #$20
@s:     jsr ir_qb
        ldx #irs_nicks
        jsr ir_os
        ldx #TNNICK
        jsr ir_om
        jsr ir_qe
        bra @show
@b:     ldx #irs_366            ; Ende der Namen, Themen-Setzer: still
        jsr ir_is
        bcs @r
        ldx #irs_333
        jsr ir_is
        bcs @r
        ldx #irs_353
        jsr ir_is
        bcc @c
        jsr nl_353
        jsr ir_beg
        ldx #irt_names
        jsr ir_osl
        bra @t
@c:     ldx #irs_332
        jsr ir_is
        bcc @show
        jsr ir_beg
        ldx #irt_topic2
        jsr ir_osl
        bra @t
@show:  jsr ir_beg
@t:     lda IRTX
        cmp IRLIM
        bcc @tx
        lda IRP1E               ; kein ':': alles nach dem ersten Wert
@tx:    jsr ir_otx
        jmp ir_end
@r:     rts

; PRIVMSG (IRF=0) / NOTICE (IRF=1)
ir_msg: lda IRTX
        jsr ir_rd
        cmp #$01
        beq @ctcp
        jmp @plain
@ctcp:  lda IRTX                ; CTCP: Wort nach $01
        inc a
        sta IRCS
        sta IRP
@cw:    lda IRP
        jsr ir_rd
        bcs @cwe
        cmp #' '
        beq @cwe
        cmp #$01
        beq @cwe
        inc IRP
        bra @cw
@cwe:   lda IRP
        sta IRCE
        ldx #irs_act
        jsr ir_is
        bcc @c2
        jsr ir_beg              ; /me: "* nick tut etwas"
        jsr ir_hl
        ldx #irs_star
        jsr ir_os
        jsr ir_onk
        lda #' '
        jsr ir_o
        lda IRCE
        inc a
        jsr ir_otx
        jmp ir_end
@c2:    lda IRF
        bne @crep
        ldx #irs_ver
        jsr ir_is
        bcc @c3
        jsr ir_qb               ; NOTICE nick :\1VERSION ...\1
        ldx #irs_notes
        jsr ir_os
        jsr ir_onk
        ldx #irs_verr
        jsr ir_os
        jsr ir_qe
        bra @cshow
@c3:    ldx #irs_ping
        jsr ir_is
        bcc @cshow
        jsr ir_qb               ; NOTICE nick :\1PING x\1 (unveraendert zurueck)
        ldx #irs_notes
        jsr ir_os
        jsr ir_onk
        ldx #irs_col
        jsr ir_os
        lda IRTX
        ldx IRLIM
        jsr ir_or
        jsr ir_qe
@cshow: jsr ir_beg              ; "* CTCP VERSION von nick"
        ldx #irs_ctcp
        jsr ir_os
        lda IRCS
        ldx IRCE
        jsr ir_or
        ldx #irt_von
        jsr ir_osl
        jsr ir_onk
        jmp ir_end
@crep:  jsr ir_beg              ; CTCP-Antwort: "-nick- VERSION ..."
        jsr @dash
        lda IRCS
        jsr ir_otx
        jmp ir_end
@plain: jsr ir_beg
        jsr ir_hl
        lda IRF
        beq @pm
        jsr @dash               ; Notiz
        bra @tx
@pm:    lda IRP1
        jsr ir_rd
        cmp #'#'
        beq @ch
        cmp #'&'
        beq @ch
        lda #'*'                ; privat
        jsr ir_o
        jsr ir_onk
        lda #'*'
        jsr ir_o
        lda #' '
        jsr ir_o
        bra @tx
@ch:    lda #'<'
        jsr ir_o
        jsr ir_onk
        lda IRP1                ; anderer Kanal als der aktuelle: <nick:#kanal>
        sta IRA
        lda IRP1E
        sta IRB
        ldx #TNCH
        jsr ir_eqm
        bcs @gt
        lda #':'
        jsr ir_o
        jsr ir_op1
@gt:    lda #'>'
        jsr ir_o
        lda #' '
        jsr ir_o
@tx:    lda IRTX
        jsr ir_otx
        jmp ir_end
@dash:  lda #'-'
        jsr ir_o
        jsr ir_onk
        lda #'-'
        jsr ir_o
        lda #' '
        jmp ir_o

; ================= Anmeldung =================
; irc://name[:passwort]@rechner: Name statt GS95xxxx, Passwort -> PASS.
; Schreibt "[PASS pw CR LF] NICK name" nach WB_REQ (UWR), USER haengt Code2 an.
xf_irc_hi:
        jsr wf_ptr
        stz IRCN                ; Hilfezeile
        ldx #irt_help
        jsr ir_osl
        lda #$0A
        jsr ir_o
        lda #WB_REQ
        sta UWR
        lda #1
        sta IRSK
        lda #WB_AUTH+1
        sta IRBASE
        ldy #WB_AUTH
        lda [PSRC],y
        and #$00FF
        sta IRLIM
        beq @nk
        stz IRP
@c:     lda IRP                 ; Name bis ':'
        jsr ir_rd
        bcs @ce
        cmp #':'
        beq @ce
        inc IRP
        bra @c
@ce:    stz IRA
        lda IRP
        sta IRB
        beq @pw
        lda #11
        sta IRMX
        ldx #TNNICK
        jsr ir_setm
@pw:    lda IRP
        inc a
        cmp IRLIM
        bcs @nk
        ldx #irs_pass
        jsr ir_os
        lda IRP
        inc a
        ldx IRLIM
        jsr ir_or
        lda #13
        jsr ir_r
        lda #10
        jsr ir_r
@nk:    ldx #irs_nicks
        jsr ir_os
        ldx #TNNICK
        jsr ir_om
        stz IRSK
        rtl

; ================= Eingabezeile senden =================
xf_irc_cmd:
        jsr wf_ptr
        stz IRCN
        stz IRSK
        lda #WB_URL+1
        sta IRBASE
        ldy #WB_URL
        lda [PSRC],y
        and #$00FF
        sta IRLIM
        beq @r
        lda #0
        jsr ir_rd
        cmp #'/'
        beq @sl
        lda #0                  ; Text an den Kanal
        jsr ir_say
@r:     rtl
@sl:    stz IRCS
        lda #1
        sta IRP
        jsr ir_w
        lda IRP
        sta IRCE
        jsr ir_ss
        lda IRP
        sta IRA                 ; Rest
        jsr ir_w
        lda IRP
        sta IRB                 ; erstes Wort des Rests: IRA..IRB
        jsr ir_ss
        lda IRP
        sta IRP1                ; danach
        jsr ir_cmd
        rtl

ir_cmd: ldx #icm_leute
        jsr ir_is
        bcs @nl
        ldx #icm_nicks
        jsr ir_is
        bcc @n0
@nl:    JSLF xf_nl_open
        rts
@n0:    ldx #icm_me
        jsr ir_is
        bcc @n1
        jmp ir_me
@n1:    ldx #icm_msg
        jsr ir_is
        bcc @n2
        jmp ir_pmsg
@n2:    ldx #icm_join
        jsr ir_is
        bcc @n3
        jsr ir_chan             ; Kanal merken (mit #)
        jmp ir_join
@n3:    ldx #icm_query
        jsr ir_is
        bcc @n4
        lda #32
        sta IRMX
        ldx #TNCH
        jsr ir_setm
        rts
@n4:    ldx #icm_part
        jsr ir_is
        bcs @dflt
        ldx #icm_names
        jsr ir_is
        bcs @dflt
        ldx #icm_quit
        jsr ir_is
        bcc @gen
        jsr ir_qb               ; QUIT :grund
        ldx #irs_quitc
        jsr ir_os
        lda IRA
        cmp IRLIM
        bcc @q1
        ldx #irs_bye
        jsr ir_os
        jmp ir_qe
@q1:    ldx IRLIM
        jsr ir_or
        jmp ir_qe
@dflt:  lda IRA                 ; ohne Wert: aktueller Kanal
        cmp IRLIM
        bcc @gen
        jsr ir_qb
        jsr ir_ucmd
        lda #' '
        jsr ir_r
        ldx #TNCH
        jsr ir_om
        jmp ir_qe
@gen:   jsr ir_qb               ; /befehl rest -> BEFEHL rest
        jsr ir_ucmd
        lda IRA
        cmp IRLIM
        bcs @g2
        lda #' '
        jsr ir_r
        lda IRA
        ldx IRLIM
        jsr ir_or
@g2:    jmp ir_qe
ir_ucmd:
        lda IRCS                ; Befehlswort gross (ohne '/')
        inc a
        sta IRT3
@l:     lda IRT3
        cmp IRCE
        bcs @r
        jsr ir_rd
        cmp #'a'
        bcc @p
        cmp #'z'+1
        bcs @p
        and #$DF
@p:     jsr ir_r
        inc IRT3
        bra @l
@r:     rts
; erstes Wort des Rests als Kanal nach TNCH ('#' davor, wenn es fehlt)
ir_chan:
        lda IRA
        jsr ir_rd
        cmp #'#'
        beq @k
        cmp #'&'
        beq @k
        lda #31
        sta IRMX
        ldx #TNCH+1
        jsr ir_setm
        sep #$20
        lda TNCH+1
        inc a
        sta TNCH
        lda #'#'
        sta TNCH+1
        rep #$20
        rts
@k:     lda #32
        sta IRMX
        ldx #TNCH
        jmp ir_setm
; Text ab A an den aktuellen Kanal (oder Gespraechspartner)
ir_say: sta IRA
        lda TNCH
        and #$00FF
        bne @go
        jsr ir_beg              ; kein Kanal
        ldx #irt_nochan
        jsr ir_osl
        jmp ir_end
@go:    jsr ir_qb
        ldx #irs_privs
        jsr ir_os
        ldx #TNCH
        jsr ir_om
        ldx #irs_col
        jsr ir_os
        lda IRA
        ldx IRLIM
        jsr ir_or
        jsr ir_qe
        jsr ir_beg              ; selbst zeigen
        lda #'<'
        jsr ir_o
        ldx #TNNICK
        jsr ir_om
        lda #'>'
        jsr ir_o
        lda #' '
        jsr ir_o
        lda IRA
        jsr ir_otx
        jmp ir_end
; /me text
ir_me:  lda TNCH
        and #$00FF
        bne @go
        rts
@go:    jsr ir_qb
        ldx #irs_privs
        jsr ir_os
        ldx #TNCH
        jsr ir_om
        ldx #irs_cact
        jsr ir_os
        lda IRA
        ldx IRLIM
        jsr ir_or
        lda #1
        jsr ir_r
        jsr ir_qe
        jsr ir_beg
        ldx #irs_star
        jsr ir_os
        ldx #TNNICK
        jsr ir_om
        lda #' '
        jsr ir_o
        lda IRA
        jsr ir_otx
        jmp ir_end
; /msg ziel text
ir_pmsg:
        lda IRP1
        cmp IRLIM
        bcc @go
        rts
@go:    jsr ir_qb
        ldx #irs_privs
        jsr ir_os
        lda IRA
        ldx IRB
        jsr ir_or
        ldx #irs_col
        jsr ir_os
        lda IRP1
        ldx IRLIM
        jsr ir_or
        jsr ir_qe
        jsr ir_beg              ; "-> *ziel* text"
        ldx #irs_to
        jsr ir_os
        lda IRA
        ldx IRB
        jsr ir_or
        lda #'*'
        jsr ir_o
        lda #' '
        jsr ir_o
        lda IRP1
        jsr ir_otx
        jmp ir_end

; ---------- Texte ----------
irs_ping:  .byte 4,"PING"
irs_pong:  .byte 5,"PONG "
irs_priv:  .byte 7,"PRIVMSG"
irs_note:  .byte 6,"NOTICE"
irs_cjoin: .byte 4,"JOIN"
irs_part:  .byte 4,"PART"
irs_quit:  .byte 4,"QUIT"
irs_nick:  .byte 4,"NICK"
irs_topic: .byte 5,"TOPIC"
irs_001:   .byte 3,"001"
irs_433:   .byte 3,"433"
irs_366:   .byte 3,"366"
irs_333:   .byte 3,"333"
irs_353:   .byte 3,"353"
irs_kick:  .byte 4,"KICK"
irs_332:   .byte 3,"332"
irs_act:   .byte 6,"ACTION"
irs_ver:   .byte 7,"VERSION"
irs_join:  .byte 5,"JOIN "
irs_nicks: .byte 5,"NICK "
irs_pass:  .byte 5,"PASS "
irs_privs: .byte 8,"PRIVMSG "
irs_notes: .byte 7,"NOTICE "
irs_col:   .byte 2," :"
irs_cact:  .byte 10," :",1,"ACTION "
irs_verr:  .byte irs_verr_e-irs_verr-1," :",1,"VERSION GS/OS95 (Apple IIgs)",1
irs_verr_e:
irs_quitc: .byte 6,"QUIT :"
irs_bye:   .byte 7,"GS/OS95"
irs_star:  .byte 2,"* "
irs_par:   .byte 2," ("
irs_ctcp:  .byte 7,"* CTCP "
irs_to:    .byte 4,"-> *"
icm_leute: .byte 6,"/leute"
icm_nicks: .byte 6,"/nicks"
icm_me:    .byte 3,"/me"
icm_msg:   .byte 4,"/msg"
icm_join:  .byte 5,"/join"
icm_query: .byte 6,"/query"
icm_part:  .byte 5,"/part"
icm_names: .byte 6,"/names"
icm_quit:  .byte 5,"/quit"
; Deutsch, dahinter Englisch
irt_join1: .byte 5," hat "
           .byte 12," has joined "
irt_join2: .byte 9," betreten"
           .byte 0
irt_part1: .byte 5," hat "
           .byte 10," has left "
irt_part2: .byte 10," verlassen"
           .byte 0
irt_quit:  .byte 13," ist gegangen"
           .byte 9," has quit"
irt_nick:  .byte 13," hei",$86,"t jetzt "
           .byte 17," is now known as "
irt_topic: .byte 18," setzt das Thema: "
           .byte 17," sets the topic: "
irt_kick1: .byte 5," hat "
           .byte 12," has kicked "
irt_kick2: .byte 5," aus "
           .byte 6," from "
irt_kick3: .byte 9," geworfen"
           .byte 0
irt_leer:  .byte 0
           .byte 0
irt_names: .byte 12,"* Im Kanal: "
           .byte 14,"* In channel: "
irt_topic2: .byte 9,"* Thema: "
           .byte 9,"* Topic: "
irt_von:   .byte 5," von "
           .byte 6," from "
irt_help:  .byte irt_help1-irt_help-1,"[Befehle: /join #kanal, /msg name text, /me, /query name, /leute, /part, /nick, /quit]"
irt_help1: .byte irt_help2-irt_help1-1,"[Commands: /join #name, /msg nick text, /me, /query nick, /nicks, /part, /nick, /quit]"
irt_help2:
irt_nochan: .byte 36,"* Kein Kanal: /join #kanal eingeben."
           .byte 31,"* No channel: type /join #name."
