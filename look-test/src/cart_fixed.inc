; This cartridge's part of the fixed slice: what must run while cartridge
; RAM, or another slice, is in the window; and the picture's kernel.

; HROW: one line of the picture's flicker kernel. {1}-{6} the columns of
; bytes, {7} 1 on odd frames, {8} 0: this line sets the row's background,
; 1: it sets the colour of its dots. The kit's HLINE without the cursor.
        MAC HROW
        IF {8}
        lda RowFg,y             ; 4
        sta COLUP0              ; 7
        sta COLUP1              ; 10
        ELSE
        lda RowBg,y             ; 4
        sta COLUBK              ; 7
        ENDIF
        lda {1},y
        sta GRP0
        lda {2},y
        sta GRP1
        ldx {5},y               ; 28, or 25
        IF {8}
        nop
        bit frame               ; 33
        ELSE
        nop
        nop
        nop
        nop                     ; 33
        ENDIF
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

; CubeKern: all 80 rows, with a colour for each. The kit comes here early in
; the blank line before the picture.
        SUBROUTINE
CubeKern
        lda #RAM_PIC
        sta $3E
        ldy #79
        lda steady
        beq .flick
        jmp CubeSteady
.flick
        lda frame
        lsr
        bcs .b
.a      sta WSYNC
        HROW COL0,COL2,COL4,COL6,COL8,COL10,0,0
        sta WSYNC
        HROW COL0,COL2,COL4,COL6,COL8,COL10,0,1
        dey
        bpl .a
        jmp HiEnd
.b      sta WSYNC
        HROW COL1,COL3,COL5,COL7,COL9,COL11,1,0
        sta WSYNC
        HROW COL1,COL3,COL5,COL7,COL9,COL11,1,1
        dey
        bpl .b
        jmp HiEnd

        include "colours.inc"

        SUBROUTINE
; TilePut: the five rows at A in the faces' tables to the triangle set up in
; tpL, tpR, ca, cb, MSK and PY.
TilePut tay
        lda #SL_TILES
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


; The steady picture: even columns on each row's top line, odd ones on its
; bottom line, as the kit's scanline kernel, whose comments explain it.
CubeSteady
        sta WSYNC
CubeS   HROW COL0,COL2,COL4,COL6,COL8,COL10,0,0        ; 57
        lda #$80                ; 59
        sta HMP0                ; 62
        sta HMP1                ; 65
        sta WSYNC
        sta HMOVE               ; 3
        lda RowFg,y             ; 7
        sta COLUP0              ; 10
        sta COLUP1              ; 13
        lda COL1,y              ; 17
        sta GRP0                ; 20
        lda COL3,y              ; 24
        sta GRP1                ; 27
        ldx COL9,y              ; 31
        nop                     ; 33
        bit frame               ; 36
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
        jmp HiOff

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

; WipePic: a quarter of the picture above the text, CLR counting down 4 to 1.
        SUBROUTINE
WipePic lda #RAM_PIC
        sta $3E
        ldy CLR
        dec CLR
        ldx WipeTop-1,y
        lda #0
        ldy #19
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
WipeTop .byte 25, 43, 61, 79

; CopyCode: 47 bytes of the code that runs in the work bank, from CT+1 on,
; out of slice 0 and into it. Called with slice 0 in the window.
        SUBROUTINE
CopyCode
        ldy CT+1
        lda #47
        sta TMP
.l      lda RamCode,y
        ldx #RAM_WORK
        stx $3E
        sta $F000+WOFFS,y
        ldx #SL_MENU
        stx $3F
        iny
        dec TMP
        bne .l
        sty CT+1
        rts

; Look and ColPut are in the work bank (src/ramcode.inc): put it in the
; window and go.
Look    lda #RAM_WORK
        sta $3E
        jmp LookR
ColPut  ldx #RAM_WORK
        stx $3E
        jmp ColPutR

Mul30   .byte 0, 30, 60, 90, 120, 150, 180, 210
        include "masks.inc"
        IF (RowBg / 256) != ((RowBg + 79) / 256)
            ECHO "the background colours cross a page", RowBg
            ERR
        ENDIF
        IF (RowFg / 256) != ((RowFg + 79) / 256)
            ECHO "the dots' colours cross a page", RowFg
            ERR
        ENDIF
