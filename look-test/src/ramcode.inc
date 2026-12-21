; The code that runs inside cartridge RAM. This routine needs the work
; bank in the window, and there was no room for it in the fixed slice; so
; it lives in the bank itself, in the part of its first page nothing else
; uses. Seed copies it there out of slice 0. The last 17 bytes of that page
; must stay 0: Look reads them when a line of sight leaves the world.

RamCode
        rorg $F000
; LookR: draw the triangle whose top cube, at the highest level, is column X
; of SOL. From the eye the line of sight goes down through the cubes: at
; each level a top, then the two walls behind it, then the next level. The
; first solid cube met is what the triangle shows.
        SUBROUTINE
LookR   ldy TOPL
        lda ORI
        bne .l
.r      lda SOL,x
        and ZBit,y
        bne .hTL
        lda SOL-1,x
        and ZBit,y
        bne .hRU
        lda SOL-17,x
        and ZBit,y
        bne .hLD
        txa
        sec
        sbc #17
        tax
        dey
        bpl .r
        bmi .sky
.l      lda SOL,x
        and ZBit,y
        bne .hTR
        lda SOL-16,x
        and ZBit,y
        bne .hLU
        lda SOL-17,x
        and ZBit,y
        bne .hRD
        txa
        sec
        sbc #17
        tax
        dey
        bpl .l
.sky    lda GOH
        bne .goat
        lda FS                  ; a screen is drawn on a wiped picture: sky is there
        cmp #16
        bcc .none
.goat   lda #SKY
        jmp TilePut
.none   jmp Restore
.hRU    lda #20                 ; five rows a half face, in tools/blocks.py's order
        dex
        jmp .hit
.hLD    lda #15
        bne .b17
.hRD    lda #25
.b17    sta HF
        txa
        sec
        sbc #17
        jmp .hit2
.hLU    lda #10
        sta HF
        txa
        sec
        sbc #16
        jmp .hit2
.hTR    lda #5
        bne .top
.hTL    lda #0
.top    sta HF                  ; a top is in shadow if, going up a level and one
        stx TMP                 ; column towards the sun at a time, there is a cube
        sty g1
        jsr GoatSee
.sun    dex
        iny
        cpy #8
        bcs .lit
        lda SOL,x
        and ZBit,y
        beq .sun
        lda #SL_TILES+1
        sta TSL
.lit    ldx TMP
        ldy g1
        jmp .is
.hit    sta HF
        txa
.hit2   tax
        jsr GoatSee             ; a wall. In a narrow pit, with ground again two or three
        lda HF                  ; columns in front of it, it is black: so a hole shows
        cmp #20
        bcs .right
        lda SOL+32,x
        ora SOL+48,x
        bcc .front
.right  lda SOL+2,x
        ora SOL+3,x
.front  and ZBit,y
        bne .sky
.is     txa
        sta TMP                 ; row x 16 + column, to row x 8 + column
        and #$70
        lsr
        sta g1
        lda TMP
        and #7
        ora g1
        ora ZLo,y
        tax
        cpy #4
        bcs .high
        lda TYP,x
        bcc .got
.high   lda TYP+256,x
.got    tax
        lda Mul30-1,x
        clc
        adc HF
        jmp TilePut

RAMCODE_N = * - $F000
        IF RAMCODE_N > 235
            ECHO "the code for the work bank is over 235 bytes:", [RAMCODE_N]d
            ERR
        ENDIF
        ECHO "code in the work bank:", [RAMCODE_N]d, "bytes of 235"
        rend
