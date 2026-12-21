; Flat: the sheet, and the line of text. Called through Far, with a number in A.
;   0  the text TD asks for
;   1  unit GK of the sheet, from the column in CT
; The sheet has the plan on the left, each column from above with its height,
; and on the right two cuts through the cursor: along X above, along Y below.
; Units 0 to 63 are the plan's columns; then two a column of each cut, its
; upper four levels and its lower four. HM not 0 lights the cursor's place,
; column SS and level SK.
;   2  what is done once a frame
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
.two    ldy #0                  ; two levels, 8 rows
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

; FlatPat: A = row Y of the pattern at A. Keeps Y.
FlatPat sta TB1+4
        tya
        and #3
        ora TB1+4
        tax
        lda FlatTab,x
        rts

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
TopTim  .byte 55, 76
TOLD    = 80                    ; frames that the line of text says what was dug
        SUBROUTINE
FlatFrame
        ldy #0                  ; is the strip on? Not for the sheet or the map, nor while a new screen
        lda VMODE               ; is being drawn: its lines are time to draw in
        bne .long
        lda LN
        cmp #64
        bcc .long
        lda FS
        cmp #16
        bcs .top
.long   iny
.top    ldx TopTim,y            ; the picture off before it is that much longer, so that both end on the same line
        sta WSYNC
        stx TIM64T
        sty TMP
        ldx #INK_BW             ; the colour: TV type, and which side of the world this is
        lda SWCHB
        and #$08
        beq .ink
        ldx #INK_OVER
        lda SY
        cmp #4
        bcc .ink
        ldx #INK_UNDER
.ink    stx INK
        txa                     ; bit 0, which the TV chip leaves out, says so to the kernel: 1 for no strip
        ora TMP
        sta INK
        lda SWCHB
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
.tick   lda GOT
        beq .blink
        dec GOT
.blink  inc BLINK               ; the cursor blinks, and a sound ends
        lda BLINK
        cmp #TOLD
        bne .snd
        lda TOOL
        bne .snd
        lda TD                  ; it says PICK again
        ora #1
        sta TD
.snd
        lda SND
        beq .out
        dec SND
        lda SND
        cmp #$41
        bcs .bleat
        and #$3F
        bne .out
        sta SND
        sta AUDV0
.out    rts
.bleat  lsr                     ; the goat's voice shakes: loud and soft, four frames of each
        lsr
        lsr
        lda #8
        bcs .loud
        lda #2
.loud   sta AUDV0
        rts

; FlatText: half a line: what is in hand, or where.
        SUBROUTINE
FlatText
        lda #TEXT_ROW
        sta trow
        lda TD
        lsr
        bcs .hand
        jmp .where
.hand   asl
        sta TD
        lda #0
        sta tcol
        ldx TOOL
        ldy VMODE
        cpy #2
        bne .tool
        ldx #9                  ; the map
.tool   stx tcol                ; whose count? With the pick, for a while after it has dug,
        cpx #1                  ; it is what was dug
        bcs .of
        lda BLINK
        cmp #TOLD
        bcs .none
        jsr Stock
        ldx PK
.of     stx tcol
        cpx #9
        bcs .none
        jsr Stock
.none   ldx tcol
        lda Times12,x
        tax
        ldy #0
.name   lda ToolName,x
        sta TB0,y
        inx
        iny
        cpy #12
        bne .name
        ldx tcol
        lda #0
        sta tcol
        cpx #1
        bcc .who
        cpx #9
        bcs .who
        lda PK                  ; how many, in decimal
        pha
        and #$0F
        ora #"0"
        sta TB0+7
        pla
        lsr
        lsr
        lsr
        lsr
        beq .who
        ora #"0"
        sta TB0+6
.who    bit GOK                 ; GOAT, if it is here and follows you
        bmi .draw
        lda GOM
        and #$20
        beq .draw
        lda VMODE
        cmp #2
        beq .draw
        ldx #3
.goat   lda GoatName,x
        sta TB0+8,x
        dex
        bpl .goat
.draw   lda #12
        ldx VMODE
        bne .zp
        lda #8                  ; beside the cubes: the name, and GOAT above it
        jsr .zp
        lda #TEXT_ROW-6
        sta trow
        lda #0
        sta tcol
        ldy #TB0+8
        lda #4
        bne .at
.where  asl
        and #$FC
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
        lda VMODE
        bne .map
        lda TB0+9               ; beside the cubes there is room for "E4 3 N"
        sta TB0+3
        lda #32
        sta TB0+4
        lda TB0+11
        sta TB0+5
        lda #18
        sta tcol
        lda #6
        bne .zp
.map    lda #12
        sta tcol
.zp     ldy #TB0
.at     sta tlen
        sty tptr
        lda #0
        sta tptr+1
        jmp DrawStr

; Stock: PK = the four bytes kept for material X.
Stock   txa
        asl
        asl
        sta lp
        lda #>STOCK
        sta lp+1
        ldx #RAM_KEPT
        jmp Rd4

GoatName .byte "GOAT"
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
        .byte "HAY         "
        .byte "WATER       "
        .byte "SAND        "
        .byte "THE WORLD   "
