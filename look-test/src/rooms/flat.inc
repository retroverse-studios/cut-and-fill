; Flat: the sheet, and the line of text. Called through Far, with a number in A.
;   0  the text TD asks for
;   1  unit GK of the sheet, from the column in CT
; The sheet has the plan on the left, each column from above with its height,
; and on the right two cuts through the cursor: along X above, along Y below.
; Units 0 to 63 are the plan's columns; then two a column of each cut, its
; upper four levels and its lower four. HM not 0 lights the cursor's place,
; column SS and level SK.
;   2  what is done once a frame. TMP not 0: draw the picture again
;   3  GK = the unit for place HN of the cursor's three
        tax
        beq .text
        dex
        beq FlatUnit
        dex
        beq .frame
        jmp FlatLit
.frame  jmp FlatFrame
.text   jmp FlatText

        SUBROUTINE
FlatUnit
        lda GK
        cmp #64
        bcc .plan
        jmp .cut
.plan   ldx #7                  ; the top cube
.top    lda CT,x
        bne .found
        dex
        bne .top
        lda CT
.found  asl
        asl
        sta g1                  ; its pattern
        cmp #0
        bne .is
        ldx #8                  ; a hole right through: no height
.is     stx g2                  ; its level: the height less one
        lda GK                  ; the ink of its first row
        lsr
        lsr
        lsr
        tax
        lda PlanInk,x
        sta TB1+3
        ldy #0
.row    lda g1
        jsr FlatPat
        cpy #1
        bcc .put
        and #$E0                ; the box the height is in
.put    sta TB0,y
        iny
        cpy #8
        bne .row
        lda g2
        asl
        asl
        adc g2
        tax
        ldy #2
.dig    lda Digits,x
        ora TB0,y
        sta TB0,y
        inx
        iny
        cpy #7
        bne .dig
        lda HM
        beq .dark
        ldx #7
.inv    lda TB0,x
        eor #$FF
        sta TB0,x
        dex
        bpl .inv
.dark   lda #0
        sta HF
        lda GK
        and #7
        tay
        jsr FlatCol
        lda GK                  ; row 4 + 8 x its row of the plan
        and #$38
        eor #$FF
        sec
        adc #79-PLAN_ROW
        tay
        jmp Put8

.cut    sbc #64
        lsr                     ; carry: the lower half
        sta g1                  ; 0-7 the first cut, 8-15 the second
        lda #7
        bcc .up
        lda #3
.up     sta g2                  ; the level at the top of this half
        lda g1
        and #7
        lsr
        php
        clc
        adc #8                  ; bytes 8 to 11 of the picture
        tay
        jsr FlatCol
        lda #$0F
        plp
        bcc .even
        lda #$F0
.even   sta HF                  ; the neighbour's half of the byte stays
        jsr .two
        dec g2
        dec g2
.two    lda g2                  ; two levels, 8 rows. The ink of the first
        lsr
        tax
        lda g1
        cmp #8
        lda CutInk,x
        adc #0
        sta TB1+3
        ldy #0
.lev    tya
        lsr
        lsr
        eor #$FF
        sec
        adc g2                  ; the level of this row
        tax
        stx TMP
        lda CT,x
        asl
        asl
        jsr FlatPat
        ldx HM
        beq .plain
        ldx TMP
        cpx SK
        bne .plain
        eor #$FF
.plain  sta tptr
        lda HF
        eor #$FF
        and tptr
        sta TB0,y
        iny
        cpy #8
        bne .lev
        lda #7                  ; the row: 0 or 40, and 4 a level down from the top one
        sec
        sbc g2
        asl
        asl
        ldx g1
        cpx #8
        bcc .first
        adc #39                 ; and the carry
.first  eor #$FF
        sec
        adc #79
        tay
        jmp Put8

; FlatPat: A = row Y of the pattern at A, for one ink or for three. TB1+3
; is the ink of row 0. Keeps Y.
FlatPat sta TB1+4
        lda INKOR
        bne .mono
        tya
        clc
        adc TB1+3
        tax
        lda Mod3,x
        ora TB1+4
        tax
        lda FlatInks,x
        rts
.mono   tya
        and #3
        ora TB1+4
        tax
        lda FlatMono,x
        rts
Mod3    .byte 0, 1, 2, 0, 1, 2, 0, 1, 2, 0, 1
PlanInk .byte 1, 0, 2, 1, 0, 2, 1, 0    ; the picture's row, 4 + 8n, less its threes
CutInk  .byte 0, 1, 2, 0                ; 8 x (3 - n); the second cut is 40 rows down, one ink on

; FlatCol: ca and cawr on byte column Y of the picture.
FlatCol lda ColWLo,y
        sta ca
        sta cawr
        lda ColWHi,y
        sta cawr+1
        and #$FB
        sta ca+1
        rts

; FlatLit: GK = place HN of the three the cursor has: the plan, and in each cut
; the half that has its level.
        SUBROUTINE
FlatLit
        lda SK
        lsr
        lsr
        eor #1                  ; 0 the upper half, 1 the lower
        sta TMP
        ldx HN
        beq .c2
        lda SS
        dex
        bne .go                 ; the plan
        and #7
        clc
        adc #32
        bne .half
.c2     lda SS
        lsr
        lsr
        lsr
        clc
        adc #40
.half   asl
        ora TMP
.go     sta GK
        rts

; FlatFrame: once a frame. The console's switches. The left difficulty switch: B a solid picture that flickers, A
; a steady one with a dark line under each row. The steady one needs both players in the even place, and on
; odd frames the kit has put them 8 dots right of it.
        SUBROUTINE
FlatFrame
        lda #0
        sta TMP
        lda SWCHB               ; TV type: colour is three inks, black and white one
        ldx #0
        and #$08
        bne .inks
        ldx #ONE_INK
.inks   cpx INKOR
        beq .same
        stx INKOR
        inc TMP                 ; the picture must be drawn again
.same   lda SWCHB
        and #$40
        beq .tick
        lda frame
        lsr
        bcc .tick
        lda #$40                ; 4 left, twice
        sta HMP0
        sta HMP1
        sta WSYNC
        sta HMOVE
        sta WSYNC
        sta HMOVE
        jsr Return
        jsr Return
        sta HMCLR
.tick   inc BLINK               ; the cursor blinks, and a sound ends
        lda SND
        beq .out
        dec SND
        bne .out
        lda #0
        sta AUDV0
.out    rts

; FlatText: half a line: what is in hand, or where.
        SUBROUTINE
FlatText
        lda #TEXT_ROW
        sta trow
        lda TD
        lsr
        bcc .where
        asl
        sta TD
        lda #0
        sta tcol
        ldx TOOL
        ldy VMODE
        cpy #2
        bne .tool
        ldx #9                  ; the map
.tool   lda Times12,x
        clc
        adc #<ToolName
        sta tptr
        lda #>ToolName
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jmp DrawStr
.where  lda #0
        sta TD
        ldx #11                 ; "E4 OVER  3 N", or UNDER
        lda #32
.c      sta TB0,x
        dex
        bpl .c
        ldx #4
        ldy #4
        lda SY                  ; rows 4 to 7 of the world are the under side of 3 to 0
        cmp #4
        bcc .side
        eor #7
        ldy #9
.side   clc
        adc #"1"
        sta TB0+1
.s      lda Sides,y
        sta TB0+3,x
        dey
        dex
        bpl .s
        clc
        lda SX
        adc #"A"
        sta TB0
        lda VMODE
        cmp #2
        beq .map
        lda CZ
        clc
        adc #"0"
        sta TB0+9
        ldx TURN
        lda Compass,x
        sta TB0+11
.map    lda #12
        sta tcol
        sta tlen
        lda #TB0
        sta tptr
        lda #0
        sta tptr+1
        jmp DrawStr

Sides   .byte "OVER UNDER"
Compass .byte "NESW"
Times12 .byte 0, 12, 24, 36, 48, 60, 72, 84, 96, 108
ToolName
        .byte "PICK        "
        .byte "GRASS       "
        .byte "DIRT        "
        .byte "STONE       "
        .byte "WOOD        "
        .byte "LEAVES      "
        .byte "BRICK       "
        .byte "WATER       "
        .byte "SAND        "
        .byte "THE WORLD   "
