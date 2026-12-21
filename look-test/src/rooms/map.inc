; Map: all 64 screens on one, a dot a column, north at the top. Called
; through Far for one piece of work: a row of a screen, 8 dots, or the frame
; round the screen the stick is on, which blinks. TMP = 0: nothing to do.
; A screen that has been made is read from the world's RAM, so what was built
; shows. The rest come from the land in ROM.
        SUBROUTINE
MapWork lda FS
        cmp #64
        bcs .box
        jsr MapRow8
        lda HN                  ; only one screen, where the frame was?
        beq .more
        lda FK
        bne .more
        sta HN
        lda #64
        sta FS
.more   lda #1
        sta TMP
        rts
.box    lda SY
        asl
        asl
        asl
        ora SX
        ldx SHOWN
        beq .frame
        cmp SS
        bne .away
        lda BLINK
        and #$10
        bne .away
.none   lda #0
        sta TMP
        rts
.away   lda SS                  ; draw that screen again over the frame
        sta FS
        lda #0
        sta SHOWN
        inc HN
        bne .more
.frame  tax
        lda BLINK
        and #$10
        bne .none
        stx SS
        inc SHOWN
        jsr MapFrame
        jmp .none

        SUBROUTINE
MapRow8 lda FK
        bne .on
        lda FS                  ; has it been made?
        asl
        asl
        sta lp
        lda #$F0
        sta lp+1
        ldx #RAM_KEPT
        jsr Rd4
        lda PK
        sta GS
.on     lda #0
        sta CT                  ; the dot of the row
        lda FS                  ; the patterns' row: the ink of this row of the picture,
        lsr
        lsr
        lsr
        tax
        lda MapInk,x
        clc
        adc FK
        tax
        lda MapMod,x
        ldx INKOR
        beq .inks
        lda FK                  ; or with one ink, one of four
        and #3
.inks   sta HF
        lda GS
        bne .kept
        lda FS                  ; the land: 32 bytes a row, 4 of them this screen's
        and #7
        asl
        asl
        sta lp
        lda FK
        asl
        asl
        asl
        asl
        asl
        ora lp
        sta lp
        lda FS
        lsr
        lsr
        lsr
        ora #$F0
        sta lp+1
        ldy #4
.pair   sty g2
        jsr LandRd
        pha
        and #$0F
        jsr .kind
        pla
        lsr
        lsr
        lsr
        lsr
        jsr .kind
        inc lp
        ldy g2
        dey
        bne .pair
        beq .end
.kind   tax
        lda KindTop,x
; .dot: the next dot of the row, for the material A / 4.
.dot    ora HF
        tax
        lda INKOR
        bne .mono
        lda MapInks,x
        jmp MapBit
.mono   lda MapMono,x
        jmp MapBit

.kept   lda FK                  ; the world's RAM: 32 bytes a row, 4 a column
        asl
        asl
        asl
        asl
        asl
        sta lp
        lda #8
        sta g2
.col    lda FS
        and #3
        ora #$F0
        sta lp+1
        lda FS
        lsr
        lsr
        clc
        adc #RAM_WORLD
        tax
        jsr Rd4
        ldx #3                  ; the top cube
.t      lda PK,x
        bne .has
        dex
        bpl .t
.has    cmp #$10
        bcc .low
        lsr
        lsr
        and #$FC
        jmp .go
.low    asl
        asl
.go     clc
        jsr .dot
        lda lp
        clc
        adc #4
        sta lp
        dec g2
        bne .col

.end    lda g1
        ldx FK
        sta TB0,x
        inc FK
        cpx #7
        bcc .out
        lda #0
        sta FK
        sta HF
        ldx FS
        inc FS
MapPut  txa                     ; TB0 to screen X's place
        and #7
        tay
        iny
        iny                     ; bytes 2 to 9 of the picture
        lda ColWLo,y
        sta ca
        sta cawr
        lda ColWHi,y
        sta cawr+1
        and #$FB
        sta ca+1
        txa
        and #$38
        eor #$FF
        sec
        adc #79-PLAN_ROW
        tay
        jmp Put8
.out    rts

; MapBit: the next dot of the row into g1, from the left, as pattern A has it.
MapBit  sta TMP
        lda CT
        and #7
        tax
        inc CT
        lda TMP
        and MapMask,x
        cmp #1                  ; carry: lit
        rol g1
        rts
MapMod  .byte 0, 1, 2, 0, 1, 2, 0, 1, 2, 0
MapInk  .byte 1, 0, 2, 1, 0, 2, 1, 0    ; 4 + 8n, less its threes
MapMask .byte $80, $40, $20, $10, $08, $04, $02, $01

        SUBROUTINE
MapFrame
        lda #$81
        ldx #7
.l      sta TB0,x
        dex
        bpl .l
        lda #$FF
        sta TB0
        sta TB0+7
        lda #$7E
        sta HF
        ldx SS
        jmp MapPut

