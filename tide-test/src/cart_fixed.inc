; This cartridge's part of the fixed slice: what runs while its RAM, or the
; pictures' slice, is in the window.

; Look: what the triangle at column X, seen at the top level, shows. ORI says
; which way it lies. Down the line of sight a level at a time: a top, then the
; two walls behind it. TID is the tile, DEP how near it is. Carry set if the
; picture does not show that already.
        MAC SIGHT                       ; the three columns to try, and where to go for each
        lda EH,x
        cmp LV
        bcs {2}
        lda EH-{1},x
        cmp LV
        bcs {3}
        lda EH-17,x
        cmp LV
        bcs {4}
        txa
        sbc #16                         ; 17, as the carry is clear
        tax
        dec LV
        ENDM

        SUBROUTINE
Look    lda #RAM_LAND
        sta $3E
        lda #TOP
        sta LV
        bit ORI
        bmi .l
.r      SIGHT 1, LookR0, LookR1, LookR2
        bne .r
        beq .sky
.l      SIGHT 16, LookL0, LookL1, LookL2
        bne .l
.sky    lda #0
        sta DEP
        beq .is
LookR0     lda #0                          ; TL TR LU LD RU RD are 0 to 5
        beq .top
LookL0     lda #1
.top    ldy #3
        bne .hit
LookR1     dex
        lda #4
        bne .mid
LookL1     txa
        sbc #16
        tax
        lda #2
.mid    ldy #2
        bne .hit
LookR2     ldy #3
        bne .back
LookL2     ldy #5
.back   txa
        sbc #17
        tax
        tya
        ldy #1
.hit    sta TID
        sty DEP
        lda LV
        asl
        asl
        ora DEP
        sta DEP
        lda HT,x
        cmp LV
        bcc .sea
        bne .deep
        lda FL,x
        lsr
        bcs .grass
.deep   ldy LV
        lda ST,x
        and Bit-1,y
        bne .stone
        lda #1
        bne .m
.grass  lda #7
        bne .m
.stone  lda #13
        bne .m
.sea    lda #19
.m      clc
        adc TID
.is     sta TID
        ldy OIX
        cmp OLD,y
        clc
        beq Back
        sta OLD+WOFFS,y
        sec
Back    ldy curslice
        sty $3F
        rts

; Forget: OLD is not to be trusted here: the cursor or the goat is in it.
Forget  ldy #RAM_LAND
        sty $3E
        ldy OIX
        lda #$FF
        sta OLD+WOFFS,y
        bne Back

; TilePut: tile TID, with the goat over it if GOV says so, to triangle TS, TK.
        MAC ROW                         ; row {1}: keep the dots in {2}
        lda (ca),y
        and #{2}
        ora TB+{1}
        sta (cw),y
        dey
        ENDM
        SUBROUTINE
Far     ldx #SL_HANDS                   ; call routine A of that slice
        stx curslice
        stx $3F
        jsr $F000
        ldx #SL_MENU
        stx curslice
        stx $3F
        rts

TilePut lda #SL_TILES
        sta $3F
        ldx TID
        ldy Mul7,x
N       SET 0
        REPEAT 7
        lda TileTab+N,y
        sta TB+N
N       SET N + 1
        REPEND
        bit GOV
        bpl .nog
        ldy GOX
N       SET 0
        REPEAT 7
        lda TB+N
        ora GoatEdge+N,y
        eor GoatEdge+N,y
        ora GoatLit+N,y
        sta TB+N
N       SET N + 1
        REPEND
.nog    ldx TS
        lda ColWLo,x
        sta ca
        sta cw
        lda ColWHi,x
        sta cw+1
        and #$FB
        sta ca+1
        lda #RAM_PIC
        sta $3E
        lda TK                          ; its top row, as the kernel counts: 87 - 4k
        asl
        asl
        eor #$FF
        clc
        adc #88
        tay
        ldx TK
        bit ORI
        bmi .left
        ROW 0, $FC
        ROW 1, $F0
        ROW 2, $C0
        ROW 3, $00
        ROW 4, $C0
        ROW 5, $F0
        cpx #LAST_K                     ; the last one's last row is the text's
        beq .b
        ROW 6, $FC
        jmp Back
.left   ROW 0, $3F
        ROW 1, $0F
        ROW 2, $03
        ROW 3, $00
        ROW 4, $03
        ROW 5, $0F
        cpx #LAST_K
        beq .b
        ROW 6, $3F
.b      jmp Back

; Column X of the land: read to A, or written from it. X and A are kept, Y is not.
        MAC RDWR
Rd{1}   ldy #RAM_LAND
        sty $3E
        lda {1},x
        jmp Back
Wr{1}   ldy #RAM_LAND
        sty $3E
        sta {1}+WOFFS,x
        jmp Back
        ENDM
        RDWR EH
        RDWR HT
        RDWR ST
        RDWR FL

; Near: A = the flags of the four columns beside X, together.
Near    ldy #RAM_LAND
        sty $3E
        lda FL-1,x
        ora FL+1,x
        ora FL-16,x
        ora FL+16,x
        jmp Back

; TurnOut: column X to its place Y in the turned land. TurnIn: and back into use.
TurnOut lda #RAM_LAND
        sta $3E
        lda HT,x
        sta HTT+WOFFS,y
        lda ST,x
        sta STT+WOFFS,y
        lda FL,x
        sta FLT+WOFFS,y
        jmp Back
TurnIn  lda #RAM_LAND
        sta $3E
        lda HTT,x
        sta HT+WOFFS,x
        sta EH+WOFFS,x
        lda STT,x
        sta ST+WOFFS,x
        lda FLT,x
        sta FL+WOFFS,x
        jmp Back

; ClrLand: page X of the land's bank, 0 to 3.
        SUBROUTINE
ClrLand lda #RAM_LAND
        sta $3E
        txa
        ora #$F4
        sta wp+1
        lda #0
        sta wp
        tay
.c      sta (wp),y
        iny
        bne .c
        jmp Back

Bit     .byte 1, 2, 4, 8, 16
