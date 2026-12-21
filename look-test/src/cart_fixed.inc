; This cartridge's part of the fixed slice: what must run while cartridge
; RAM, or another slice, is in the window; and the picture's kernel.

; HROW: one line of the picture's flicker kernel. {1}-{6} the columns of
; bytes, {7} 1 on odd frames. The kit's HLINE without the cursor.
        MAC HROW
        jsr Return              ; 12
        bit frame               ; 15
        lda {1},y               ; 19
        sta GRP0
        lda {2},y
        sta GRP1
        ldx {5},y               ; 33
        IF {7}
        bit frame               ; 36
        ENDIF
        lda {3},y               ; 37 / 40, and from here as HLINE
        sta GRP0
        lda {4},y
        sta GRP1
        stx GRP0
        lda {6},y
        sta GRP1                ; 57 / 60
        ENDM

; CubeKern: the picture. The sheet, the map and a screen still being drawn are
; one pass of 80 rows. The cubes with the strip above them are three, a blank line after each: 8 rows of the strip, the upper
; side in green; 7 rows, the under side in gold; and the 73 rows of the cubes.
; The kit comes here early in the blank line before the picture.
PASS    = $FF                   ; the passes left, at the bottom of the stack
        SUBROUTINE
CubeKern
        lda INK                 ; is the strip on? As it was when the frame began
        lsr
        lda #4
        bcc .cubes
        lda #2
.cubes  pha
        jsr Pass
        lda INK
        lsr
        bcc .rows
        ldy #79
.rows   lda SWCHB               ; the left difficulty switch
        and #$40
        beq .flick
        jmp CubeSteady
.flick
        lda frame
        lsr
        bcs .b
.a      sta WSYNC
        HROW COL0,COL2,COL4,COL6,COL8,COL10,0
        sta WSYNC
        HROW COL0,COL2,COL4,COL6,COL8,COL10,0
        dey
        bpl .a
        sta WSYNC
        jsr Pass
        bne .a
.b      sta WSYNC
        HROW COL1,COL3,COL5,COL7,COL9,COL11,1
        sta WSYNC
        HROW COL1,COL3,COL5,COL7,COL9,COL11,1
        dey
        bpl .b
        sta WSYNC
        jsr Pass
        bne .b

; Pass: a blank line. The next pass's RAM, its top row in Y and its colour; and
; not 0 to go back with. After the last, on to the kit.
Pass    lda #0
        sta GRP0
        sta GRP1
        dec PASS
        ldx PASS
        beq .end
        ldy PassRow-1,x
        lda PassBank-1,x
        sta $3E
        lda INK
        dex
        beq .ink
        cmp #INK_BW
        beq .ink
        lda PassInk-1,x
.ink    sta COLUP0
        sta COLUP1
        cpy #0
        rts                     ; 64 cycles from the jsr
.end    jsr Return              ; so that the timer for what follows ends well inside a line
        jmp HiOff
PassRow .byte 72, 6, 7
PassBank .byte RAM_PIC, RAM_CUT+1, RAM_CUT
PassInk .byte INK_UNDER, INK_OVER

        include "masks.inc"

        SUBROUTINE
; TilePut: the five rows at A in the faces' tables to the triangle set up in
; tpL, tpR, ca, cb, MSK and PY.
TilePut tay
        lda TSL
        sta $3F
        lda TWO                 ; is the strip across two bytes?
        beq .one
        ldx #0
.c      lda (tpL),y
        sta TB0,x
        lda (tpR),y
        sta TB1,x
        iny
        inx
        cpx #5
        bne .c
        jsr GoatMix
        lda #RAM_PIC
        sta $3E
        ldx MSK
        ldy PY
N       SET 0
        REPEAT 5
        lda (ca),y
        and MaskL+N,x
        ora TB0+N
        sta (cawr),y
        lda (cb),y
        and MaskR+N,x
        ora TB1+N
        sta (cbwr),y
        dey
N       SET N + 1
        REPEND
Restore lda curslice
        sta $3F
        rts
.one    ldx #0
.d      lda (tpL),y
        sta TB0,x
        iny
        inx
        cpx #5
        bne .d
        jsr GoatMix
        lda #RAM_PIC
        sta $3E
        ldx MSK
        ldy PY
N       SET 0
        REPEAT 5
        lda (ca),y
        and MaskL+N,x
        ora TB0+N
        sta (cawr),y
        dey
N       SET N + 1
        REPEND
        jmp Restore


        SUBROUTINE
; The steady picture: even columns on each row's top line, odd ones on its
; bottom line, as the kit's scanline kernel, whose comments explain it.
CubeSteady
        sta WSYNC
CubeS   HROW COL0,COL2,COL4,COL6,COL8,COL10,0        ; 57
        lda #$80                ; 59
        sta HMP0                ; 62
        sta HMP1                ; 65
        sta WSYNC
        sta HMOVE               ; 3
        jsr Return              ; 15
        bit frame               ; 18
        lda COL1,y              ; 22
        sta GRP0                ; 25
        lda COL3,y              ; 29
        sta GRP1                ; 32
        ldx COL9,y              ; 36
        lda COL5,y              ; 40
        sta GRP0                ; 43
        lda COL7,y              ; 47
        sta GRP1                ; 50
        stx GRP0                ; 53
        lda COL11,y             ; 57
        sta GRP1                ; 60
        lda #0                  ; 62
        sta HMP0                ; 65
        sta HMP1                ; 68
        dey                     ; 70
        sta HMOVE               ; 73
        bpl CubeS               ; 76
        IF >CubeS != >*
            ECHO "the steady kernel's loop crosses a page"
            ERR
        ENDIF
        jsr Pass
        bne CubeSteady

; GoatSee: the line of sight for a triangle the goat may be in has met a cube:
; place X of SOL, level Y. If that is nearer the eye than the goat, the goat is
; hidden there. Along the line the level goes down, and in a level X does.
        SUBROUTINE
GoatSee lda GOH
        beq .out
        cpy GOZ
        bcc .out
        bne .hid
        cpx GOP
        bcc .out
.hid    lda #0
        sta GOH
.out    rts

; GoatMix: the goat's part of this triangle, if any, over the half face at
; TB0. Its dots and the edge round it are lit, and then one of the two put out.
GoatMix ldy GOH
        beq .out
        lda #SL_GOATS
        sta $3F
        jsr MixOr
        lda GOS
        asl                     ; the carry: a dark goat with a lit edge
        lda #SL_GOATS+2
        sbc #0
        sta $3F
        jsr MixEor
        lda #0
        sta GOH
        rts

; Rd4, Wr4: the four bytes at lp in RAM bank X, to PK or from it. lp is the
; read address for both.
        SUBROUTINE
Rd4     stx $3E
        ldy #3
.l      lda (lp),y
        sta PK,y
        dey
        bpl .l
        jmp Restore
Wr4     stx $3E
        lda lp+1
        ora #$04
        sta lp+1
        ldy #3
.w      lda PK,y
        sta (lp),y
        dey
        bpl .w
        jmp Restore

; LandRd: A = the byte at lp of the land.
LandRd  lda #SL_LAND
        sta $3F
        ldy #0
        lda (lp),y
        ldx curslice
        stx $3F
        rts

; ClrPage: 256 bytes from page A of RAM bank X, a write address, to 0.
        SUBROUTINE
ClrPage stx $3E
        sta lp+1
        lda #0
        sta lp
        tay
.l      sta (lp),y
        iny
        bne .l
        jmp Restore

; WipePic: a quarter of the picture, CLR counting down 4 to 1.
        SUBROUTINE
WipePic lda #RAM_PIC
        sta $3E
        ldy CLR
        dec CLR
        ldx WipeTop-1,y
        lda #0
        ldy #20
.w
N       SET 0
        REPEAT 4
        sta $F400+N*256,x
        sta $F451+N*256,x
        sta $F4A2+N*256,x
N       SET N + 1
        REPEND
        dex
        dey
        bne .w
        jmp Restore
WipeTop .byte 19, 39, 59, 79

; Look is in the work bank (src/ramcode.inc): put it in the window and go.
Look    lda #RAM_WORK
        sta $3E
        jmp LookR

; ColPut: a column to the work bank: the materials in CT to column LN (row x
; 8 + column), and A, a bit a cube, to column Y (row x 16 + column).
        SUBROUTINE
ColPut  ldx #RAM_WORK
        stx $3E
        sta SOL+WOFFS,y
        ldx LN
N       SET 0
        REPEAT 8
        lda CT+N
        sta TYP+WOFFS+N*64,x
N       SET N + 1
        REPEND
        jmp Restore

; Put8: the 8 rows at TB0 to the picture at (ca), Y the top row as the kernel
; counts. HF: the dots of each byte to leave as they are.
        SUBROUTINE
Put8    lda #RAM_PIC
Put8B   sta $3E                 ; or another bank laid out the same way
        ldx #0
.l      lda (ca),y
        and HF
        ora TB0,x
        sta (cawr),y
        dey
        inx
        cpx #8
        bne .l
        jmp Restore

; Far: call routine A of slice X, and come back to the view's slice.
Far     stx curslice
        stx $3F
        jsr $F000
        ldx #SL_VIEW
        stx curslice
        stx $3F
        rts

ZBit    .byte 1, 2, 4, 8, 16, 32, 64, 128
ZLo     .byte 0, 64, 128, 192, 0, 64, 128, 192
Mul30   .byte 0, 30, 60, 90, 120, 150, 180, 210
