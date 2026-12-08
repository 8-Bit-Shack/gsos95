; ================================================================
; GS/OS95: kleines JavaScript (Bank X6, Daten in einer eigenen 64-KB-Bank)
; Teil 1: Speicher, Einsprung, Lexer, Werte, Heap, Zahlen
;
; Der Interpreter fuehrt beim Lesen aus (kein Syntaxbaum). Nicht genommene
; Zweige werden mit JSKIP > 0 nur gelesen. Schleifen und Funktionen springen
; im Text zurueck (Token-Lage). Waehrend des Interpreters ist DB = JS-Bank;
; alle Variablen stehen dort an festen Adressen (>= $0200, damit ca65
; absolute Adressierung nimmt). Hauptbank-Zugriffe nur mit MAINDB/JSDB.
; Zahlen: 32 Bit mit festem Komma, 3 Nachkommastellen (1000 = 1).
; ================================================================

; ---------- Lage in der JS-Bank ----------
JPOS   = $0200                  ; Lesestelle (absolut in der Bank)
JEND   = $0202                  ; Ende des Quelltexts
JTK    = $0204                  ; Token-Art
JTS    = $0206                  ; Anfang (Name/Zahl) bzw. Inhalt (Text)
JTL    = $0208                  ; Laenge
JTNL   = $020A                  ; Zahl
JTNH   = $020C
JTP    = $020E                  ; Lage des Tokens (fuer Spruenge)
JNLB   = $0210                  ; Zeilenwechsel vor dem Token
VT     = $0212                  ; Wert: Art, unten, oben
VL     = $0214
VH     = $0216
JBT     = $0218                  ; zweiter Wert
JBL     = $021A
JBH     = $021C
VSP    = $021E                  ; Wertestapel
HTOP   = $0220                  ; Heap
GTOP   = $0222                  ; globale Variablen: naechster freier Eintrag
LTOP   = $0224                  ; lokale Variablen
LFB    = $0226                  ; Rahmen der laufenden Funktion
JDEP   = $0228                  ; Aufruftiefe
JSKIP  = $022A                  ; > 0: nur lesen
JFLOW  = $022C                  ; 1 break, 2 continue, 3 return
RETT   = $022E
RETL   = $0230
RETH   = $0232
LVK    = $0234                  ; Ziel einer Zuweisung: 0 keins, 1 Variable,
LVA    = $0236                  ;  2 Eigenschaft, 3 Index, 4 neue globale Variable
LVT    = $0238                  ; Empfaenger (Wert)
LVL    = $023A
LVH    = $023C
LVN    = $023E                  ; Name: Lage, Laenge (2, 4) / Index-Wert (3)
LVNL   = $0240
LVI    = $0242
OTOP   = $0244                  ; Ausgabe document.write
JT0    = $0246                  ; Zwischenwerte
JT1    = $0248
JT2    = $024A
JT3    = $024C
JT4    = $024E
JT5    = $0250
JT6    = $0252
JT7    = $0254
JSTEP  = $0256                  ; Schrittzaehler (gegen Endlosschleifen)
JSTEPH = $0258
JSAVS  = $025A                  ; Stapelzeiger fuer Fehlerabbruch
JERR   = $025C
JLOAD  = $025E                  ; 1: Seite wird geladen (document.write geht)
JNAV   = $0260                  ; 1 Adresse (JNAVS), 2 zurueck, 3 neu laden
JNAVS  = $0262
JRND   = $0264
JRNDH  = $0266
JFNP   = $0268                  ; Rumpf-Lage beim Aufruf
JARGN  = $026A
JCONF  = $026C                  ; Ergebnis confirm
JM0    = $026E                  ; Rechnen 64 Bit
JM1    = $0270
JM2    = $0272
JM3    = $0274
JD0    = $0276
JD1    = $0278
JSGN   = $027A
JRES   = $027C                  ; Ergebnis des Handlers (fuer onclick/onsubmit)
JREST  = $027E
JLAST  = $0280                  ; Art des letzten Ausdrucks
JNOW   = $0282                  ; Uhrzeit (7 Woerter)
JTITLE = $0292                  ; Seitentitel (Heap-Text)
JURL   = $0294                  ; Adresse der Seite (Heap-Text)
JNFRM  = $0296                  ; Zahl der Formulare
JHN    = $0298                  ; Merker Heap fuer Ausdruecke
JFIELD = $029A                  ; Feld, das zuletzt geaendert wurde
JDIRTY = $029C                  ; Felder geaendert -> neu zeichnen
JSTR0  = $02A0                  ; 16 Bytes Zwischentext
VSTK   = $0400                  ; Wertestapel bis $09FF (6 Bytes je Wert)
VSTKE  = $0A00
GVAR   = $0A00                  ; globale Variablen bis $1FFF (24 Bytes)
GVARE  = $2000
LVAR   = $2000                  ; lokale Variablen bis $27FF
LVARE  = $2800
JSRC   = $2800                  ; Quelltext bis $67FF
JSRCE  = $6400                  ; ($6400..$67FF: Tabellen aus js7.inc)
HEAP   = $6800                  ; Texte, Felder, Objekte bis $BFFF
HEAPE  = $C000
JOUT   = $C000                  ; Ausgabe bis $D7FF
JOUTE  = $D800
JSAVE  = $D800                  ; Hintergrund unter dem Meldungsfenster

; Variablen-Eintrag: +0 Laenge, +1..15 Name, +16 Art, +18 unten, +20 oben
VE_T   = 16
VE_L   = 18
VE_H   = 20
VE_SZ  = 24

; Wertarten
T_UND  = 0
T_NUM  = 1
T_STR  = 2
T_BOOL = 3
T_NULL = 4
T_OBJ  = 5                      ; VL Art (1..) bzw. Heap-Lage, VH Zusatz
T_FUN  = 6                      ; VL Lage von '(' im Quelltext
T_NAT  = 7                      ; VL Nummer der eingebauten Funktion
NANH   = $8000                  ; NaN: oben $8000, unten 0

; Objektarten (VL < HEAP)
JO_DOC  = 1
JO_WIN  = 2
JO_NAV  = 3
JO_MATH = 4
JO_LOC  = 5
JO_HIST = 6
JO_FORMS = 7
JO_FORM = 8                      ; VH Formularnummer
JO_ELEM = 9                      ; VH Formularnummer
JO_FLD  = 10                     ; VH Feldnummer
JO_SCR  = 11
JO_DUMMY = 12                    ; nimmt alles an, liefert undefined
JO_IMGS = 13
; Heap-Objekte: +0 Art
HO_ARR = 1                      ; +2 Anzahl, +4 Platz, +6.. Werte
HO_DATE = 2                     ; +2 Jahr, Monat, Tag, Stunde, Minute, Sekunde, Wochentag

; Token-Arten
K_EOF  = 0
K_ID   = 1
K_NUM  = 2
K_STR  = 3
K_LP   = 4                      ; (
K_RP   = 5
K_LB   = 6                      ; {
K_RB   = 7
K_LS   = 8                      ; [
K_RS   = 9
K_SEMI = 10
K_COM  = 11
K_DOT  = 12
K_QM   = 13
K_COL  = 14
K_ASG  = 15                     ; =
K_EQ   = 16                     ; ==
K_SEQ  = 17                     ; ===
K_NE   = 18
K_SNE  = 19
K_LT   = 20
K_LE   = 21
K_GT   = 22
K_GE   = 23
K_ADD  = 24
K_SUB  = 25
K_MUL  = 26
K_DIV  = 27
K_MOD  = 28
K_NOT  = 29
K_AND  = 30
K_OR   = 31
K_INC  = 32
K_DEC  = 33
K_ADDA = 34                     ; +=
K_SUBA = 35
K_MULA = 36
K_DIVA = 37
K_MODA = 38
K_BAND = 39                     ; & | ^ ~ (gelesen, einfach gerechnet)
K_BOR  = 40
K_BXOR = 41
K_BNOT = 42
K_OTH  = 43                     ; sonstiges Zeichen
K_VAR  = 64
K_IF   = 65
K_ELSE = 66
K_WHILE = 67
K_FOR  = 68
K_DO   = 69
K_FUNC = 70
K_RET  = 71
K_BRK  = 72
K_CONT = 73
K_NEW  = 74
K_TRUE = 75
K_FALSE = 76
K_NULL = 77
K_TYPEOF = 78
K_THIS = 79
K_IN   = 80
K_SWITCH = 81
K_CASE = 82
K_DEFLT = 83
K_TRY  = 84
K_CATCH = 85
K_FINAL = 86
K_VOID = 87
K_DEL  = 88
K_LET  = 89

; Hauptbank fuer DB setzen / JS-Bank wieder setzen
.macro MAINDB
        sep #$20
        lda MYBANK
        pha
        plb
        rep #$20
.endmacro
.macro JSDB
        sep #$20
        LDAL QJBANK
        pha
        plb
        rep #$20
.endmacro

QJBANK: .word 0                 ; Bank des JS-Speichers (0 = nicht da)
QJHND:  .res 4

; ---------- Speicher holen (einmal) ----------
; C=1: kein Speicher
js_mem: LDAL QJBANK
        beq @n
        clc
        rts
@n:     pha                     ; NewHandle 64 KB, fest, ab Bankanfang
        pha
        pea $0001
        pea $0000
        lda USERID
        pha
        pea $C01C
        pea 0
        pea 0
        TOOL $0902
        pla
        STAL QJHND
        pla
        STAL QJHND+2
        bcc @g
        sec
        rts
@g:     LDAL QJHND
        sta PB
        LDAL QJHND+2
        sta PB+2
        ldy #2                  ; Bank aus dem Griff (Lage +0 = Bankanfang)
        lda [PB],y
        and #$00FF
        STAL QJBANK
        clc
        rts

; ---------- Neue Seite: alles leer ----------
; (DB = JS-Bank)
js_reset:
        lda #VSTK
        sta VSP
        lda #HEAP
        sta HTOP
        lda #GVAR
        sta GTOP
        lda #LVAR
        sta LTOP
        sta LFB
        stz JDEP
        stz JSKIP
        stz JFLOW
        stz JNAV
        stz JNFRM
        lda #JSRC
        sta JEND
        lda #JOUT
        sta OTOP
        lda JRND
        bne @r
        lda #$5A3C
        sta JRND
@r:     rts

; ---------- Lexer ----------
; Zeichen an X (absolut) -> A (0 am Ende)
js_ch:  cpx JEND
        bcs @e
        lda a:0,x
        and #$00FF
        rts
@e:     lda #0
        rts

; Token ab JTP neu lesen
js_at:  sta JPOS
; naechstes Token
js_next:
        stz JNLB
        ldx JPOS
@ws:    jsr js_ch
        bne *+5
        jmp @eof
        cmp #$0A
        beq @nl
        cmp #$0D
        beq @nl
        cmp #' '+1
        bcs @nw
        inx
        bra @ws
@nl:    lda #1
        sta JNLB
        inx
        bra @ws
@nw:    cmp #'/'                ; Kommentare
        bne @c2
        lda a:1,x
        and #$00FF
        cmp #'/'
        beq @lc
        cmp #'*'
        bne @tok
        inx
        inx
@bc:    jsr js_ch
        beq @eof
        cmp #'*'
        bne @bc1
        lda a:1,x
        and #$00FF
        cmp #'/'
        bne @bc1
        inx
        inx
        bra @ws
@bc1:   inx
        bra @bc
@lc:    jsr js_ch               ; bis Zeilenende
        beq @eof
        cmp #$0A
        beq @ws
        cmp #$0D
        beq @ws
        inx
        bra @lc
@c2:    cmp #'<'                ; "<!--" wie Zeilenkommentar
        bne @c3
        lda a:1,x
        cmp #$2D21              ; "!-"
        bne @tok
        lda a:3,x
        and #$00FF
        cmp #'-'
        bne @tok
        bra @lc
@c3:    cmp #'-'                ; "-->" wie Zeilenkommentar
        bne @tok
        lda a:1,x
        cmp #$3E2D              ; "->"
        bne @tok
        bra @lc
@eof:   stx JPOS
        stx JTP
        lda #K_EOF
        sta JTK
        rts
@tok:   stx JTP
        jsr js_ch
        cmp #'"'
        beq @str
        cmp #$27
        beq @str
        cmp #'0'
        bcc @p
        cmp #'9'+1
        bcc @num
        jsr js_idc
        bcs @id
        cmp #'.'                ; .5
        bne @p
@p:     jmp js_punct
@num:   jmp js_number
@str:   sta JT0                 ; Text: Inhalt bis zum gleichen Zeichen
        inx
        stx JTS
@s1:    jsr js_ch
        beq @se
        cmp JT0
        beq @se
        cmp #'\'
        bne @s2
        inx
@s2:    inx
        bra @s1
@se:    txa
        sec
        sbc JTS
        sta JTL
        cpx JEND
        bcs @s3
        inx
@s3:    stx JPOS
        lda #K_STR
        sta JTK
        rts
@id:    stx JTS
@i1:    inx
        jsr js_ch
        jsr js_idc
        bcs @i1
        cmp #'0'
        bcc @ie
        cmp #'9'+1
        bcc @i1
@ie:    stx JPOS
        txa
        sec
        sbc JTS
        sta JTL
        lda #K_ID
        sta JTK
        jmp js_kw

; Buchstabe, _ oder $? C=1 ja
js_idc: cmp #'_'
        beq @y
        cmp #'$'
        beq @y
        cmp #'A'
        bcc @n
        cmp #'Z'+1
        bcc @y
        cmp #'a'
        bcc @n
        cmp #'z'+1
        bcc @y
        cmp #$80                ; Umlaute in Namen
        bcs @y
@n:     clc
        rts
@y:     sec
        rts

; Zahl ab X: dezimal (mit Komma) oder 0x.. -> JTNL/JTNH (Festkomma)
js_number:
        stz JTNL
        stz JTNH
        cmp #'0'
        bne @dec
        lda a:1,x
        and #$00DF
        cmp #'X'
        bne @dec
        inx
        inx
@hx:    jsr js_ch               ; hexadezimal (ganzzahlig)
        jsr js_hexd
        bcc @hxe
        pha
        ldy #4
@h4:    asl JTNL
        rol JTNH
        dey
        bne @h4
        pla
        ora JTNL
        sta JTNL
        inx
        bra @hx
@hxe:   jsr js_k1000            ; in Festkomma
        jmp @end
@dec:   jsr js_ch               ; ganzer Teil
        cmp #'0'
        bcc @fr
        cmp #'9'+1
        bcs @fr
        and #$0F
        pha
        jsr js_mul10
        pla
        clc
        adc JTNL
        sta JTNL
        lda JTNH
        adc #0
        sta JTNH
        inx
        bra @dec
@fr:    jsr js_k1000
        jsr js_ch
        cmp #'.'
        bne @ex
        inx
        lda #100                ; Nachkommastellen (bis drei)
        sta JT1
@f1:    jsr js_ch
        cmp #'0'
        bcc @ex
        cmp #'9'+1
        bcs @ex
        and #$0F
        sta JT2
        lda JT1
        beq @f2
        ldy JT2                 ; Ziffer * Stellenwert
        lda #0
@f3:    cpy #0
        beq @f4
        clc
        adc JT1
        dey
        bra @f3
@f4:    clc
        adc JTNL
        sta JTNL
        lda JTNH
        adc #0
        sta JTNH
        lda JT1                 ; 100 -> 10 -> 1 -> 0
        cmp #100
        bne @f5
        lda #10
        bra @f6
@f5:    cmp #10
        bne @f7
        lda #1
        bra @f6
@f7:    lda #0
@f6:    sta JT1
@f2:    inx
        bra @f1
@ex:    jsr js_ch               ; 1e3: Exponent (nur ganz, positiv)
        and #$00DF
        cmp #'E'
        bne @end
        inx
        jsr js_ch
        cmp #'+'
        bne @e1
        inx
@e1:    jsr js_ch
        cmp #'0'
        bcc @end
        cmp #'9'+1
        bcs @end
        and #$0F
        tay
        inx
@e2:    cpy #0
        beq @e1
        jsr js_mul10
        dey
        bra @e2
@end:   stx JPOS
        lda #K_NUM
        sta JTK
        rts
; JTN *= 10 (X, Y bleiben)
js_mul10:
        lda JTNL
        sta JT3
        lda JTNH
        sta JT4
        asl JTNL                ; *2
        rol JTNH
        asl JTNL                ; *4
        rol JTNH
        lda JTNL                ; *5
        clc
        adc JT3
        sta JTNL
        lda JTNH
        adc JT4
        sta JTNH
        asl JTNL                ; *10
        rol JTNH
        rts
; JTN *= 1000
js_k1000:
        phy
        jsr js_mul10
        jsr js_mul10
        jsr js_mul10
        ply
        rts
; Hexziffer? C=1, A = Wert
js_hexd:
        cmp #'0'
        bcc @n
        cmp #'9'+1
        bcc @d
        and #$00DF
        cmp #'A'
        bcc @n
        cmp #'F'+1
        bcs @n
        sbc #'A'-11
        sec
        rts
@d:     and #$0F
        sec
        rts
@n:     clc
        rts

; Satzzeichen ab X: erstes Zeichen ueber js_pc1, Mehrzeichen ueber js_pcm
js_punct:
        stx JT0
        lda a:1,x
        and #$00FF
        sta JT2                 ; zweites Zeichen
        lda a:0,x
        and #$00FF
        cmp #$80
        bcs @oth
        tax
        LDALX js_pc1
        and #$00FF
        beq @oth
        cmp #$80
        bcs @m
        ldx #1
@set:   sta JTK
        txa
        clc
        adc JT0
        sta JPOS
        rts
@oth:   lda #K_OTH
        ldx #1
        bra @set
@m:     and #$007F              ; Gruppe: einfach, a, Code a, b, Code b, Code a+'='
        sta JT3
        asl
        clc
        adc JT3
        asl
        tax
        LDALX js_pcm+1
        and #$00FF
        cmp JT2
        beq @ma
        LDALX js_pcm+3
        and #$00FF
        cmp JT2
        beq @mb
        LDALX js_pcm
        and #$00FF
        ldx #1
        bra @set
@mb:    LDALX js_pcm+4
        and #$00FF
        ldx #2
        bra @set
@ma:    LDALX js_pcm+5          ; drittes Zeichen '='?
        and #$00FF
        beq @ma2
        sta JT3
        phx
        ldx JT0
        lda a:2,x
        plx
        and #$00FF
        cmp #'='
        bne @ma2
        lda JT3
        ldx #3
        bra @set
@ma2:   LDALX js_pcm+2
        and #$00FF
        ldx #2
        jmp @set

; Schluesselwort? (JTS/JTL) -> JTK; Suche nur unter gleichem Anfangsbuchstaben
js_kw:  lda JTL
        cmp #9
        bcs @r
        cmp #2
        bcc @r
        ldx JTS
        lda a:0,x
        and #$00FF
        sta JT3                 ; erster Buchstabe
        sec
        sbc #'a'
        bcc @r
        cmp #26
        bcs @r
        tax
        LDALX js_kwix
        and #$00FF
        cmp #$FF
        beq @r
        tay
@l:     tyx
        LDALX js_kwtab+1        ; anderer Anfangsbuchstabe: fertig
        and #$00FF
        cmp JT3
        bne @r
        LDALX js_kwtab
        and #$00FF
        beq @r
        cmp JTL
        bne @nx
        jsr js_kweq
        bcc @nx
        tya
        clc
        adc JTL
        tax
        LDALX js_kwtab+1
        and #$00FF
        sta JTK
@r:     rts
@nx:    tyx
        LDALX js_kwtab
        and #$00FF
        sec
        adc #1
        sta JT0
        tya
        clc
        adc JT0
        tay
        bra @l
; Tabelleneintrag ab Y gleich Token-Text? C=1 ja (Y bleibt)
js_kweq:
        stz JT1
@c:     lda JT1
        cmp JTL
        bcs @y
        lda JTS
        clc
        adc JT1
        tax
        lda a:0,x
        and #$00FF
        sta JT2
        tya
        clc
        adc JT1
        tax
        LDALX js_kwtab+1
        and #$00FF
        cmp JT2
        bne @n
        inc JT1
        bra @c
@y:     sec
        rts
@n:     clc
        rts

; Token erwartet: A = Art; sonst Fehler
js_want:
        cmp JTK
        bne js_fail
        jmp js_next
; Token A da? dann ueberlesen, C=1
js_opt: cmp JTK
        bne @n
        jsr js_next
        sec
        rts
@n:     clc
        rts

; ---------- Fehler: Skript abbrechen ----------
js_fail:
        lda #1
        sta JERR
        ldx JSAVS
        txs
        rts                     ; zurueck an den Einsprung (js_go)

; ---------- Wertestapel ----------
js_push:
        ldx VSP
        cpx #VSTKE-6
        bcs js_fail
        lda VT
        sta a:0,x
        lda VL
        sta a:2,x
        lda VH
        sta a:4,x
        txa
        clc
        adc #6
        sta VSP
        rts
js_popb:
        lda VSP
        sec
        sbc #6
        sta VSP
        tax
        lda a:0,x
        sta JBT
        lda a:2,x
        sta JBL
        lda a:4,x
        sta JBH
        rts
js_popv:
        lda VSP
        sec
        sbc #6
        sta VSP
        tax
        lda a:0,x
        sta VT
        lda a:2,x
        sta VL
        lda a:4,x
        sta VH
        rts
js_und: stz VT
        stz VL
        stz VH
        rts
js_bool:                        ; A (0/1) -> Wahrheitswert
        sta VL
        lda #T_BOOL
        sta VT
        stz VH
        rts
js_num: sta VL                  ; A ganzzahlig -> Zahl (x1000)
        stz VH
        lda #T_NUM
        sta VT
        jmp js_vk1000
js_vk1000:                      ; VL/VH *= 1000
        lda JTNL
        pha
        lda JTNH
        pha
        lda VL
        sta JTNL
        lda VH
        sta JTNH
        jsr js_k1000
        lda JTNL
        sta VL
        lda JTNH
        sta VH
        pla
        sta JTNH
        pla
        sta JTNL
        rts

; ---------- Heap ----------
; A Bytes holen -> A = Lage (Fehler: Abbruch)
js_alloc:
        clc
        adc HTOP
        bcs @f
        cmp #HEAPE
        bcs @f
        ldx HTOP
        sta HTOP
        txa
        rts
@f:     jmp js_fail
; neuer Text mit Laenge A -> A = Lage (Laenge steht schon drin)
js_snew:
        pha
        clc
        adc #2
        jsr js_alloc
        tax
        pla
        sta a:0,x
        txa
        rts
; Wert = Text an Lage A
js_sval:
        sta VL
        lda #T_STR
        sta VT
        stz VH
        rts
; Text aus X6-Tabelle (Laenge + Zeichen) an Lage A -> Wert
js_x6str:
        sta JT5
        tax
        jsr js_x6b
        sta JT6
        jsr js_snew
        sta JT7
        ldy #0
@l:     cpy JT6
        bcs @e
        tya
        clc
        adc JT5
        tax
        inx
        jsr js_x6b
        pha
        tya
        clc
        adc JT7
        tax
        pla
        sep #$20
        sta a:2,x
        rep #$20
        iny
        bra @l
@e:     lda JT7
        jmp js_sval

; Text-Token (JTS/JTL) mit Escapes -> Heap-Text, Wert
js_tokstr:
        lda JTL
        jsr js_snew
        sta JT5
        ldx JTS
        ldy #0                  ; Ausgabe-Index
        lda JTS
        clc
        adc JTL
        sta JT6
@l:     cpx JT6
        bcs @e
        lda a:0,x
        and #$00FF
        inx
        cmp #'\'
        bne @put
        lda a:0,x
        and #$00FF
        inx
        cmp #'n'
        bne @e1
        lda #$0D
        bra @put
@e1:    cmp #'t'
        bne @e2
        lda #' '
        bra @put
@e2:    cmp #'r'
        bne @e3
        lda #$0D
        bra @put
@e3:    cmp #'u'                ; ä -> Latin-1
        bne @e4
        lda a:2,x
        jsr js_hex2
        sta JT7
        lda a:0,x
        jsr js_hex2
        bne @q                  ; > 255: Fragezeichen
        lda JT7
        inx
        inx
        inx
        inx
        bra @put
@q:     inx
        inx
        inx
        inx
        lda #'?'
        bra @put
@e4:    cmp #'x'
        bne @put
        lda a:0,x
        jsr js_hex2
        inx
        inx
@put:   phx
        pha
        tya
        clc
        adc JT5
        tax
        pla
        sep #$20
        sta a:2,x
        rep #$20
        iny
        plx
        bra @l
@e:     tya
        ldx JT5                 ; tatsaechliche Laenge
        sta a:0,x
        lda JT5
        jmp js_sval
; zwei Hexziffern in A (unten zuerst) -> A
js_hex2:
        pha
        and #$00FF
        jsr js_hexd
        asl
        asl
        asl
        asl
        sta JT4
        pla
        xba
        and #$00FF
        jsr js_hexd
        ora JT4
        rts

; Byte aus Bank X6 an X -> A
js_x6b: phb
        phk
        plb
        lda a:0,x
        plb
        and #$00FF
        rts

; ---------- Tabellen des Lesers (X6) ----------
; js_pc1: Code je Zeichen (0 sonst, $80+n = Gruppe n in js_pcm)
js_pc1:
        .byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        .byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        .byte 0, $81, 0, 0, 0, $8A, $84, 0, K_LP, K_RP, $88, $86, K_COM, $87, K_DOT, $89
        .byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, K_COL, K_SEMI, $82, $80, $83, K_QM
        .byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        .byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, K_LS, 0, K_RS, K_BXOR, 0
        .byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        .byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, K_LB, $85, K_RB, K_BNOT, 0
js_pcm:
        .byte K_ASG, '=', K_EQ, $FF, 0, K_SEQ ; =
        .byte K_NOT, '=', K_NE, $FF, 0, K_SNE ; !
        .byte K_LT, '=', K_LE, $FF, 0, 0 ; <
        .byte K_GT, '=', K_GE, $FF, 0, 0 ; >
        .byte K_BAND, '&', K_AND, $FF, 0, 0 ; &
        .byte K_BOR, '|', K_OR, $FF, 0, 0 ; |
        .byte K_ADD, '+', K_INC, '=', K_ADDA, 0 ; +
        .byte K_SUB, '-', K_DEC, '=', K_SUBA, 0 ; -
        .byte K_MUL, '=', K_MULA, $FF, 0, 0 ; *
        .byte K_DIV, '=', K_DIVA, $FF, 0, 0 ; /
        .byte K_MOD, '=', K_MODA, $FF, 0, 0 ; %
js_kwix:
        .byte $FF, 0, 7, 37, 58, 64, $FF, $FF, 95, $FF, $FF, 103, $FF
        .byte 108, $FF, $FF, $FF, 119, 127, 135, $FF, 160, 171, $FF, $FF, $FF
js_kwtab:
        .byte 5, "break", K_BRK
        .byte 5, "const", K_LET
        .byte 8, "continue", K_CONT
        .byte 4, "case", K_CASE
        .byte 5, "catch", K_CATCH
        .byte 2, "do", K_DO
        .byte 7, "default", K_DEFLT
        .byte 6, "delete", K_DEL
        .byte 4, "else", K_ELSE
        .byte 3, "for", K_FOR
        .byte 8, "function", K_FUNC
        .byte 5, "false", K_FALSE
        .byte 7, "finally", K_FINAL
        .byte 2, "if", K_IF
        .byte 2, "in", K_IN
        .byte 3, "let", K_LET
        .byte 3, "new", K_NEW
        .byte 4, "null", K_NULL
        .byte 6, "return", K_RET
        .byte 6, "switch", K_SWITCH
        .byte 4, "true", K_TRUE
        .byte 6, "typeof", K_TYPEOF
        .byte 4, "this", K_THIS
        .byte 3, "try", K_TRY
        .byte 3, "var", K_VAR
        .byte 4, "void", K_VOID
        .byte 5, "while", K_WHILE
        .byte 0, 0
