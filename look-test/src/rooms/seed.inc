; Seed: forget every change to the world, then go to the view. RESET in the
; view comes back here. The land itself is made a screen at a time, the
; first time it is looked at.
        SUBROUTINE
SeedInit
        lda #0
        sta CT                  ; units done
        sta CT+1                ; bytes of code copied
        ldx #COPYCODE_N-1       ; the routine that copies it has to run outside the window: in zero
.c      lda CopyTo,x            ; page, where the view's variables will be
        sta SX,x
        dex
        bpl .c
        rts

SeedWork
        TIME_LEFT 44
        bcc .out
        ldy CT
        cpy #SEED_PAGES
        bcs .go
        inc CT
        ldx SeedBank,y          ; 256 bytes a unit
        lda SeedPage,y
        jmp ClrPage
.go     cpy #SEED_PAGES+5       ; then the code that runs there
        bcs .done
        inc CT
        jmp CopyCode
.done   lda #0
        ldx #VIEWZP_END-SX-1    ; the view's variables
.z      sta SX,x
        dex
        bpl .z
        sta tpL
        sta tpR
        lda #4                  ; a pond and a tree, near the middle of the upper side
        sta SX
        lda #3
        sta SY
        lda #5
        sta CX
        sta CY
        lda #1
        sta RPT
        sta GOT
        sta GORN
        lda #3 * 8 + 4 + $80    ; the goat, on grass by the pond
        sta GOS
        lda #$63
        sta GOP
        lda #3
        sta GOZ
        lda #0
        sta GOF
        sta GOM
    IFCONST STOCK_ON            ; only for pictures and tests: something to build with from the start
        ldx #WATER-1
.s      txa
        asl
        asl
        adc #8
        sta lp
        lda #>STOCK
        sta lp+1
        lda #STOCK_ON
        sta PK
        stx TMP
        ldx #RAM_KEPT
        jsr Wr4
        ldx TMP
        dex
        bpl .s
    ENDIF
    IFCONST OPEN_ON
        lda #OPEN_ON            ; only for pictures: see the Makefile
        sta VMODE
    ENDIF
        lda #ROOM_VIEW
        sta nextroom
.out    rts

SeedBank .byte RAM_KEPT, RAM_KEPT, RAM_WORK, RAM_WORK, RAM_WORK, RAM_WORK
        .byte RAM_CUT, RAM_CUT, RAM_CUT, RAM_CUT, RAM_CUT+1, RAM_CUT+1, RAM_CUT+1, RAM_CUT+1
SeedPage .byte $F4, $F5, $F4, $F5, $F6, $F7
        .byte $F4, $F5, $F6, $F7, $F4, $F5, $F6, $F7
SEED_PAGES = * - SeedPage

; CopyCode: 47 bytes of the code that runs in the work bank, from CT+1 on,
; out of slice 0 and into it. Called with slice 0 in the window.
CopyTo
        rorg SX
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
COPYCODE_N = * - SX
        rorg CopyTo + COPYCODE_N

        include "ramcode.inc"
