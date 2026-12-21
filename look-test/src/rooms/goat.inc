; Goat: what the goat does. Called through Far, with a number in A.
;   0  a screen has opened, or something on it changed: the highest level, and is the goat here?
;   1  its turn: LN = the column to look at. LoadCol opens it out, and changes it if a meal is over
;   2  and with that column in CT, what it does
;   3  fire was tapped: A = 1 if the goat is in the way
;   4  the view was turned
;   5  the sound of a cube put or dug, 6 of one that cannot be, 7 of falling through the world
; It stands in the empty place at GOP, GOZ of screen GOS, seen as the cursor is, from corner TURN.
; GOM is what it is at: 0 looks at its own column, 1 at the next one, 5 down to 2 eats, 6 has eaten;
; and in bits 6 and 7 the way it is going: 0 +x, 1 -x, 2 +y, 3 -y.
GO_REST = 18                    ; frames between steps, at least
GO_CHEW = 14
GO_FALL = 4
G_GRAZE = 60                    ; the pictures, 30 bytes each: standing, a step, grazing, and the three facing left
G_LEFT  = 90

        SUBROUTINE
GoatMain
        tax
        beq .top
        dex
        beq .j1
        dex
        beq .j2
        dex
        beq .hit
        dex
        beq .turn
        lda SndC-1,x            ; 5 to 7
        sta AUDC0
        ldy SndF-1,x
        dex
        bne .f
        lda TOOL                ; the pick's is lower
        bne .f
        ldy #20
.f      sty AUDF0
        lda SndN,x
        sta SND
        lda #6
        sta AUDV0
        rts
SndC    .byte 8, 6, 14
SndF    .byte 12, 24, 30
SndN    .byte 4, 10, 30
.turn   lda GOP                 ; 4: a quarter turn, as the cursor makes it
        lsr
        lsr
        lsr
        lsr
        eor #7
        sta TMP
        lda GOP
        asl
        asl
        asl
        asl
        ora TMP
        sta GOP
        rts
.j1     jmp GoatThink
.j2     jmp GoatAct

.hit    bit GOK                 ; 3: nothing goes where it stands, nor is the lowest cube
        bmi .free               ; dug out from under it
        lda CY
        asl
        asl
        asl
        asl
        ora CX
        cmp GOP
        bne .free
        lda GOM                 ; its ground may change: it stops eating to look
        and #$C0
        sta GOM
        lda CZ
        ldx TOOL
        beq .pick
        cmp GOZ
        beq .no
.free   lda #0
        rts
.pick   tax
        bne .free
.no     lda #1
        rts

.top    lda SY
        asl
        asl
        asl
        ora SX
        eor GOS
        asl                     ; bit 7 of GOS is its shade
        beq GoatTop
        lda #$80                ; on another screen: it waits there
        sta GOK
        lda COLS
        jmp HighTop
; GoatTop: where the goat is in the picture, and the highest level with that counted.
GoatTop lda GOP
        and #7
        sta TMP
        lda GOP
        lsr
        lsr
        lsr
        lsr
        sta g1
        eor #7
        clc
        adc TMP
        sta GOST                ; x + 7 - y
        lda #7
        sec
        sbc GOZ
        asl
        adc TMP
        adc g1
        sta GOK                 ; x + y + 2 (7 - z)
        ldx GOZ
        lda COLS
        ora GoBit,x
; HighTop: the highest level with anything on it, from A. Every line of sight
; starts there and not in the empty air above.
HighTop ldx #7
        ldy #0
.l      asl
        bcs .is
        pha
        tya
        clc
        adc #17
        tay
        pla
        dex
        bne .l
.is     stx TOPL
        sty TOPOFF
        rts
GoBit   .byte 1, 2, 4, 8, 16, 32, 64, 128

        SUBROUTINE
GoatThink
        lda CZ                  ; LoadCol changes a cube at CZ: 2 puts that back
        sta TB1
        lda #0
        sta EDIT
        ldx #3                  ; chance
        lda GORN
.r      asl
        bcc .s
        eor #$1D
.s      dex
        bne .r
        sta GORN
        lda GOP
        jsr .col
        lda GOM
        and #7
        cmp #1
        beq .next
        cmp #2
        bne .out
        ldx GOZ                 ; the meal is over: its grass is dirt
        dex
        stx CZ
        lda #DIRT+1
        sta EDIT
.out    rts
.next   lda GOM
        rol
        rol
        rol
        and #3
        tax
        lda GOP
        clc
        adc GoStep,x
        sta TB1+1               ; the column it would go to
        and #$88
        bne .edge
        lda TB1+1
.col    sta TMP                 ; row x 16 + column, to row x 8 + column
        and #$70
        lsr
        sta g1
        lda TMP
        and #7
        ora g1
        sta LN
        rts
.edge   lda #$FF                ; it does not leave the screen
        sta TB1+1
        rts
GoStep  .byte 1, -1, 16, -16

        SUBROUTINE
GoatAct lda TB1
        sta CZ
        lda #64
        sta LN
        lda #0
        sta EDIT
        lda GOM
        and #7
        beq .j0
        cmp #1
        beq .j1
        cmp #6
        beq .j0
        cmp #2
        beq .eaten
        dec GOM                 ; it chews: head down, head up
        lda GOF
        eor #G_GRAZE            ; 0 and 60, or 90 and 150: 60 apart, and never a carry
        ldx GOF
        cpx #G_LEFT
        bcc .chew
        lda #G_LEFT+G_LEFT+G_GRAZE
        sbc GOF
.chew   sta GOF
        lda #GO_CHEW
        sta GOT
        jmp GoatSame
.j0     jmp .own
.j1     jmp .step
.eaten  lda GOM
        ora #6                  ; 2 to 6
        sta GOM
        jsr Shade
        jsr Stand
        lda #GO_REST
        sta GOT
        jsr GoatSame            ; draw the goat, and the ground under it
        inc GOOK
        inc GOOK
        inc GOR
        rts

.own    lda GOM
        and #$C0
        sta GOM
        ldy GOZ
        lda CT-1,y
        bne .ground
        cpy #2
        bcc .go                 ; over a hole right through it holds on
        dec GOZ                 ; nothing under it: down a level
        lda #GO_FALL
        sta GOT
        jmp GoatMove
.ground tax
        lda GOS
        pha
        jsr Shade
        pla
        cmp GOS
        beq .same
        jsr GoatSame
.same   cpx #GRASS
        bne .go
        lda GORN
        and #3
        bne .go
        lda GOM                 ; it eats
        ora #5
        sta GOM
        jsr Stand
        clc
        adc #G_GRAZE
        sta GOF
        lda #GO_CHEW
        sta GOT
        jmp GoatSame
.go     lda GORN                ; on its way: mostly on as it was going
        and #$1C
        bne .ahead
        jsr NewWay
.ahead  inc GOM
        rts

.step   dec GOM
        lda TB1+1
        cmp #$FF
        beq .cannot
        ldy GOZ
        lda CT,y
        beq .clear
        cmp #WATER
        beq .cannot
        cpy #7
        bcs .cannot
        lda CT+1,y              ; a cube in the way: up one, if there is room on it
        bne .cannot
        iny
        bne .can
.clear  lda CT-1,y
        beq .down
        cmp #WATER
        bne .can
        beq .cannot
.down   cpy #2                  ; nothing to stand on: down one, if there is something there
        bcc .cannot
        lda CT-2,y
        beq .cannot
        cmp #WATER
        beq .cannot
        dey
.can    sty GOZ
        lda TB1+1
        sta GOP
        tya
        pha
        jsr Shade
        pla
        lda GOM                 ; it faces the way it goes: +x and -y are to the right
        asl
        lda #0
        rol
        sta TMP
        lda GOM
        asl
        asl
        lda #0
        rol
        eor TMP
        beq .right
        lda #G_LEFT
.right  sta TMP
        lda GOP                 ; and its legs change at every step
        lsr
        lsr
        lsr
        lsr
        eor GOP
        lsr
        lda TMP
        bcc .legs
        adc #29                 ; and the carry
.legs   sta GOF
        lda #GO_REST
        sta GOT
        jmp GoatMove
.cannot lda #GO_CHEW
        sta GOT
; NewWay: a way to go, by chance.
NewWay  lda GOM
        and #7
        sta GOM
        lda GORN
        and #$C0
        ora GOM
        sta GOM
        rts

; Stand: the standing picture, facing as it does. A = GOF.
Stand   lda #0
        ldx GOF
        cpx #G_LEFT
        bcc .st
        lda #G_LEFT
.st     sta GOF
        rts

; Shade: dark on bright ground and bright on dark, from the column in CT. Keeps X.
Shade   ldy GOZ
        lda CT-1,y
        tay
        lda GOS
        and #$7F
        cpy #GRASS
        beq .dark
        cpy #STONE
        beq .dark
        cpy #WOOD
        bne .sh
.dark   ora #$80
.sh     sta GOS
        rts

; GoatMove: draw it where it is now, and then the place it has left.
GoatMove
        jsr GoatSame
        inc GOR
        jmp GoatTop
; GoatSame: draw it again where it is.
GoatSame
        lda GOST
        sta GOD
        lda GOK
        sta GOOK
        lda #1
        sta GOR
        rts
