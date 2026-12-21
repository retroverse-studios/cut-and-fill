; Strip: the side view above the picture. A cut through both sides of the
; world along the cursor's row: the upper side stands on top, and the under
; side hangs beneath it. A small figure shows where the cursor is.
; While the menu is up it is drawn there instead: see MenuPiece.
; Called through Far for one piece of work. TD / 4 counts them down from 16:
; a column of the cut, 12 dots wide, on one of the two sides. Each side has a
; RAM bank of its own, laid out as the picture is, 8 rows of it used: on the
; upper side levels 7 to 0, and on the under side a row that is not shown and
; then levels 1 to 7. The lowest cube is both sides', and is drawn once.

; CUTUP, CUTDN: 8 rows of dots at TB0 from the column at CT, by the tables
; named: the upper side, turned over, and the under side, whose ground is a
; chequer and so has a table for even levels and one for odd.
        MAC CUTUP
N       SET 0
        REPEAT 8
        ldx CT+N
        lda {1},x
        sta TB0+7-N
N       SET N + 1
        REPEND
        ENDM
        MAC CUTDN
        lda #0
        sta TB0
N       SET 1
        REPEAT 7
        ldx CT+N
        IF N & 1
        lda {2},x
        ELSE
        lda {1},x
        ENDIF
        sta TB0+N
N       SET N + 1
        REPEND
        ENDM

        SUBROUTINE
StripWork
        lda TD
        sec
        sbc #4
        sta TD
        lsr
        lsr
        lsr
        sta VI                  ; the column of the cut, 0-7
        lda #0
        rol
        sta HM2                 ; 0 the upper side, 1 the under side
        lda FDOWN
        cmp #MENU
        bne .cut
        jmp MenuPiece
.cut
        ldx TURN                ; the column of the world it is, as LoadCol has it
        beq .t0
        dex
        beq .t1
        dex
        beq .t2
        lda CY
        eor #7
        ldy VI
        jmp .xy
.t2     lda CY
        eor #7
        tay
        lda VI
        eor #7
        jmp .xy
.t1     lda VI
        eor #7
        tay
        lda CY
        jmp .xy
.t0     lda VI
        ldy CY
.xy     sta g1
        sty g2
        lda SY
        sta VJ
        jsr StripPtr            ; the side the cursor is on: it has been made
        jsr Rd4
        ldx #0                  ; is that the side wanted?
        lda SY
        cmp #4
        bcc .which
        inx
.which  cpx HM2
        beq .have
        lda PK                  ; no: the one beneath, and its lowest cube is this one's
        and #$0F
        sta TB1+4
        lda g2
        eor #7
        sta g2
        lda SY
        eor #7
        sta VJ
        bit KEPT
        bpl .land
        jsr StripPtr
        jsr Rd4
        jmp .floor
.land   lda g2                  ; nobody has been there: the land, a nibble a column
        asl
        asl
        asl
        asl
        sta lp
        lda SX
        asl
        asl
        asl
        ora g1
        lsr
        php
        asl lp
        ora lp
        sta lp
        lda VJ
        ora #$F0
        sta lp+1
        jsr LandRd
        plp
        bcc .even
        lsr
        lsr
        lsr
        lsr
.even   and #$0F
        asl
        asl
        tax
        ldy #0
.k      lda StripKind,x
        sta PK,y
        inx
        iny
        cpy #4
        bne .k
.floor  lda TB1+4
        bne .low
        ldx #3                  ; a hole right through
.z      sta PK,x
        dex
        bpl .z
        bmi .have
.low    lda PK
        and #$F0
        ora TB1+4
        sta PK

.have   ldx #0                  ; unpack it
        ldy #0
.u      lda PK,x
        pha
        and #$0F
        sta CT,y
        pla
        lsr
        lsr
        lsr
        lsr
        sta CT+1,y
        iny
        iny
        inx
        cpx #4
        bne .u
.rows   lda VI                  ; 12 dots are a byte and a half: which bytes?
        lsr
        php
        sta TMP
        asl
        adc TMP                 ; 3 bytes for two columns. The carry is clear
        plp
        bcc .left
        adc #1                  ; and the carry: the third
.left   sta TMP
        lda VI                  ; the whole byte
        lsr
        lda HM2
        bcs .odd
        bne .d1
        CUTUP Up8L
        jmp .you
.d1     CUTDN Dn8, Dn8+9
        jmp .you
.odd    bne .d4
        CUTUP Up8R
        jmp .you
.d4     CUTDN Dn8R, Dn8R+9
.you    jsr StripYou
        lda #0
        jsr .put
        lda VI                  ; and the half: the byte both columns have a part of
        lsr
        bcc .even4
        jmp .right
.even4  inc TMP
        lda HM2
        bne .d2
        CUTUP Up4L
        jmp .l
.d2     CUTDN Dn4L, Dn4L+9
.l      lda #$0F
        jmp .put
.right  dec TMP
        lda HM2
        bne .d3
        CUTUP Up4R
        jmp .r
.d3     CUTDN Dn4R, Dn4R+9
.r      lda #$F0
.put
StripPut
        sta HF                  ; the dots to leave
        ldy TMP
        lda ColWLo,y
        sta ca
        sta cawr
        lda ColWHi,y
        sta cawr+1
        and #$FB
        sta ca+1
        ldy #7
        lda #RAM_CUT
        clc
        adc HM2
        ldx #$FF
        stx STRIP               ; ca is DrawTri's too
        jmp Put8B

; StripYou: the figure, if this is the cursor's column and side. It is put
; in the other way round to what is there, so it shows in front of a hill.
        SUBROUTINE
StripYou
        lda VI
        cmp CX
        bne .no
        lda SY
        lsr
        lsr
        cmp HM2
        bne .no
        lda CZ
        ldx TOOL
        bne .on
        clc
        adc #1                  ; the pick is in the top cube: you stand on it
.on     cmp #6
        bcc .fits
        lda #5
.fits   ldy HM2
        bne .down
        eor #7
        sec
        sbc #2                  ; the head's row
        tay
        ldx #0
.u      jsr .row
        iny
        inx
        cpx #3
        bne .u
        rts
.down   tay                     ; the feet's row
        ldx #2
.d      jsr .row
        iny
        dex
        bpl .d
.no     rts
.row    lda VI
        lsr
        lda StripMan,x
        bcc .l
        asl
        asl
        asl
        asl
.l      eor TB0,y
        sta TB0,y
        rts
StripMan .byte $02, $07, $05

; FIGROWS, FIGPART: rows 2 to 6 of a place, from two tables of figures or from one, and back.
        MAC FIGROWS
.r      ldy {2}
        lda {1},y
        ldy {4}
        ora {3},y
        eor g2
        sta TB0+2,x
        inc CT
        inc CT+1
        inx
        cpx #5
        bne .r
        rts
        ENDM
        MAC FIGPART
.r      ldy {2}
        lda {1},y
        eor g2
        and g1
        sta TB0+2,x
        inc {2}
        inx
        cpx #5
        bne .r
        rts
        ENDM

; MenuPiece: place VI of the menu, 12 dots wide: on the upper side its picture, and on the
; under side how many you have. What is in hand is the other way round, light on dark.
        SUBROUTINE
MenuPiece
        lda VI                  ; the whole byte is 0, 2, 3, 5, 6, 8, 9 or 11, and the shared one is beside it
        lsr
        php
        sta TMP
        asl
        adc TMP
        plp
        bcc .l
        adc #1                  ; and the carry
.l      sta TMP
        ldx VI
        lda HM2
        bne .count
        jsr .rows
        ldy #7
.a      lda MenuA,x
        eor g2
        sta TB0,y
        dex
        dey
        bpl .a
        jsr .whole
        jsr .rows
        ldy #7
.b      lda MenuB,x
        eor g2
        and g1
        sta TB0,y
        dex
        dey
        bpl .b
        bmi .part
.count  ldy #50                 ; which figures: 50 is none
        sty TB1+3
        sty TB1+4
        lda MenuTool,x
        beq .blank
        bmi .blank
        asl
        asl
        sta lp
        lda #>STOCK
        sta lp+1
        ldx #RAM_KEPT
        jsr Rd4
        lda PK
        and #$0F
        jsr .five
        sta TB1+4
        lda PK
        lsr
        lsr
        lsr
        lsr
        beq .blank
        jsr .five
        sta TB1+3
.blank  jsr .rows
        lda g2                  ; the rows over and under the figures
        sta TB0
        sta TB0+1
        sta TB0+7
        lda #0
        jsr .figs
        jsr .whole
        lda g2
        and g1
        sta TB0
        sta TB0+1
        sta TB0+7
        lda #1
        jsr .figs
.part   lda VI                  ; the byte it shares
        lsr
        bcs .left
        inc TMP
        inc TMP
.left   dec TMP
        lda g1
        eor #$FF
        .byte $2C
.whole  lda #0
        jmp StripPut
; .rows: X = the last row of place VI, g1 its dots of the shared byte, g2 = $FF if it is in hand.
.rows   ldy #0
        ldx VI
        lda MenuTool,x
        cmp TOOL
        bne .not
        dey
.not    sty g2
        txa
        lsr
        lda #$F0
        bcc .hi
        lda #$0F
.hi     sta g1
        txa
        asl
        asl
        asl
        adc #7
        tax
        rts
.five   sta TB0                 ; A times 5
        asl
        asl
        adc TB0
        rts
; .figs: rows 2 to 6: the figures' dots of the whole byte, A = 0, or of the shared one, 1.
; In 12 dots the tens are at 2 to 4 and the ones at 6 to 8, and Figure has them at bits 5 to 3.
; The dots that run over into the next byte are in FigUp and FigDown.
.figs   tay                     ; Z: the whole byte
        lda TB1+3
        sta CT
        lda TB1+4
        sta CT+1
        lda VI
        lsr
        ldx #0
        tya
        bne .share
        bcs .odd
        FIGROWS FigDown, CT+1, Figure, CT
.odd    FIGROWS FigUp, CT, Figure, CT+1
.share  bcs .odd2
        FIGPART FigUp, CT+1
.odd2   FIGPART FigDown, CT

;       what is in each place, as TOOL has it
MenuTool .byte 0, DIRT, STONE, WOOD, LEAF, HAY, SAND, $FF

; StripPtr: lp on column g1, g2 of the screen SX, VJ in the world's RAM, X its bank.
StripPtr
        lda g2
        asl
        asl
        asl
        ora g1
        asl
        asl
        sta lp
        lda SX
        and #3
        ora #$F0
        sta lp+1
        lda VJ
        asl
        asl
        asl
        ora SX
        lsr
        lsr
        clc
        adc #RAM_WORLD
        tax
        rts

;       12 dots a column. For the even ones the first 8 and then 4, for the odd ones 4 and then 8.
;       air, grass, dirt, stone, wood, leaves, brick, water, sand
Up8L    .byte $00, $FF, $FF, $FF, $1F, $1F, $FF, $92, $FF
Up4L    .byte $00, $F0, $F0, $F0, $80, $80, $F0, $40, $F0
Up4R    .byte $00, $0F, $0F, $0F, $01, $01, $0F, $09, $0F
Up8R    .byte $00, $FF, $FF, $FF, $F8, $F8, $FF, $24, $FF
Dn8     .byte $00, $AA, $AA, $AA, $1F, $1F, $AA, $92, $AA       ; even levels, then odd
        .byte $00, $55, $55, $55, $1F, $1F, $55, $92, $55
Dn8R    .byte $00, $AA, $AA, $AA, $F8, $F8, $AA, $24, $AA
        .byte $00, $55, $55, $55, $F8, $F8, $55, $24, $55
Dn4L    .byte $00, $A0, $A0, $A0, $80, $80, $A0, $40, $A0
        .byte $00, $50, $50, $50, $80, $80, $50, $40, $50
Dn4R    .byte $00, $0A, $0A, $0A, $01, $01, $0A, $09, $0A
        .byte $00, $05, $05, $05, $01, $01, $05, $09, $05
