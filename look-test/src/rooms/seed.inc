; Seed: forget every change to the world, then go to the view. RESET in the
; view comes back here. The land itself is made a screen at a time, the
; first time it is looked at.
        SUBROUTINE
SeedInit
        lda #0
        sta CT                  ; units done
        sta CT+1                ; bytes of code copied
        rts

SeedWork
        TIME_LEFT 44
        bcc .out
        ldy CT
        cpy #5
        bcs .go
        inc CT
        ldx SeedBank,y          ; 256 bytes a unit
        lda SeedPage,y
        jmp ClrPage
.go     cpy #10                 ; then the code that runs there
        bcs .done
        inc CT
        jmp CopyCode
.done   lda #ROOM_VIEW
        sta nextroom
.out    rts

SeedBank .byte RAM_KEPT, RAM_WORK, RAM_WORK, RAM_WORK, RAM_WORK
SeedPage .byte $F4, $F4, $F5, $F6, $F7

        include "ramcode.inc"
