; What did not fit beside the game: the controls, and the line of text. Called through Far: A = 0 the text, 1 the controls.
        tax
        bne Input
        jmp Text

        SUBROUTINE
Input   lda btnNew
        lsr
        bcs .again
        lda PH
        beq .play
        cmp #P_OVER
        bne .out
        lda btnNew              ; it is over: fire starts again
        bpl .out
.again  lda #0
        sta nextroom
.out    rts
.play   lda btnNew
        ora joyNew
        beq .nomsg
        lda MSG                 ; anything at all: the message goes
        beq .nomsg
        lda #0
        sta MSG
        lda #3
        sta TD
.nomsg  lda btnNew
        and #2
        bne .turn
        lda btnNew
        bpl .f
        lda #1
        sta FDOWN
        lda #0
        sta FUSED
.f      lda FDOWN
        beq .stick
        lda btn
        bmi .held
        lda #0                  ; let go
        sta FDOWN
        lda FUSED
        bne .out
        lda #1
        sta ACT
        rts
.held   lda joyNew
        beq .out
        sta FUSED
        ldx TOOL
        asl
        bcs .next
        asl
        bcs .last
.turn   lda #2
        sta ACT
        rts
.next   inx
        .byte $24               ; skip the dex
.last   dex
        txa
        and #3
        sta TOOL
        lda #3
        sta TD
        sta STALE
        lda #0
        sta BLINK
        rts

.stick  lda joy
        bne .push
        sta RPT
        rts
.push   lda joyNew
        bne .first
        dec RPT
        bne .out2
        lda #6
        bne .go
.first  lda #14
.go     sta RPT
        ldx #0                  ; right is down the right-hand edge, left back up it
        lda joy
        bmi .move
        inx
        asl
        bmi .move
        inx                     ; down is down the left-hand edge
        asl
        bmi .move
        inx
.move   lda CUR
        clc
        adc Steps,x
        tay
        and #$0F
        cmp #6
        bcs .out2
        cpy #$60
        bcs .out2
        sty CUR
        lda #2
        ora TD
        sta TD
        sta STALE
        lda #0
        sta BLINK
.out2   rts

Steps   .byte 1, -1, 16, -16

; ---------------------------------------------------------------- the line of text
        SUBROUTINE
Text    lda #TEXT_ROW
        sta trow
        lda TD
        lsr
        bcc .right
        asl                     ; the left half first
        sta TD
        lda #0
        sta tcol
        lda MSG
        beq .tool
        jsr .part
        jmp .out
.tool   lda TOOL
        clc
        adc #11
        jsr .part
        ldy TOOL
        beq .out
        cpy #3
        beq .out
        lda HAVE-1,y
        ldx #6
        jsr .two
        jmp .out
.right  lda #0
        sta TD
        lda #12
        sta tcol
        ldy MSG
        beq .here
        tya
        clc
        adc #5
        jsr .part
        ldx #10
        lda GREEN
        ldy MSG
        cpy #1
        bne .n
        lda TIDE                ; how high it will come
        clc
        adc #1
.n      jsr .two
        jmp .out
.here   lda TOOL
        cmp #3
        beq .which
        lda #15
        jsr .part
        ldx CUR
        jsr RdHT
        ora #$30
        sta TX+5
        lda TIDE
        adc #$31                ; the carry is clear
        sta TX+11
        jmp .out
.which  lda #16
        jsr .part
        lda TIDE
        ora #$30
        sta TX+5
.out    STR TX, 12
        rts
.part   tax                     ; the 12 characters of piece A, 1 to 16
        lda PartLo-1,x
        sta tptr
        lda PartHi-1,x
        sta tptr+1
        ldy #11
.c      lda (tptr),y
        sta TX,y
        dey
        bpl .c
        clc
        rts
.two    pha                     ; A in decimal at place X
        lsr
        lsr
        lsr
        lsr
        ora #$30
        sta TX,x
        pla
        and #15
        ora #$30
        sta TX+1,x
        rts

PartLo
N       SET 0
        REPEAT 16
        .byte <(Parts+N*12)
N       SET N + 1
        REPEND
PartHi
N       SET 0
        REPEAT 16
        .byte >(Parts+N*12)
N       SET N + 1
        REPEND
Parts   .byte "THE TIDE IS "    ; 1 to 5, left halves
        .byte "THE LAND HEL"
        .byte "THE LAND IS "
        .byte "TOO LITTLE G"
        .byte "THE GOAT IS "
        .byte "COMING TO   "    ; and right
        .byte "D. GREEN    "
        .byte "SAVED!      "
        .byte "RASS.       "
        .byte "LOST.       "
        .byte "PICK        "    ; 11 to 14, the tools
        .byte "EARTH       "
        .byte "STONE       "
        .byte "LET SEA IN  "
        .byte "HERE   SEA  "
        .byte "TIDE   OF 3 "
