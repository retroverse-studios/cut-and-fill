; Goat: what the goat does, how grass grows, and the sounds. Called through Far, with a number in A.
;   0  a screen has opened, or something on it changed: the highest level, and is the goat here?
;   1  nothing else is going on: the goat's turn, or the grass's. LN = a column to look at, and
;      A = the number to come back with when LoadCol has it in CT; A = 0: that was all
;   2  the goat has looked: what it does
;   3  fire was tapped: A = 0, or the goat is there, and A is the sound to make
;   4  the view was turned
;   5  the sound of a cube put or dug, 6 of one that cannot be, 7 of falling through the world,
;   8  to 10 the goat's voice: it comes, it stays, it cannot come
;  11  to 13 grass: beside the place, the place, and when it has grown
;  14  the goat comes over the edge after you: a place for it?
; It stands in the empty place at GOP, GOZ of screen GOS, seen as the cursor is, from corner TURN.
; GOM is what it is at: 0 looks at its own column, 1 at the next one, 5 down to 2 eats, 6 has eaten,
; and with bit 3 as well it is hay or leaves that it eats, and nothing is left of it;
; 7 is on its way over an edge (GOP is then where the cursor came in, GOF the places tried, and
; GOD and GOOK the screen and the place it will be in if there is no room). Bit 4: something was in
; its way, and it goes round. Bit 5: it follows you. Bits 6 and 7: the way it goes, 0 +x, 1 -x, 2 +y, 3 -y.
GO_REST = 18                    ; frames between steps, at least
GO_CHEW = 14
GO_FALL = 4
G_GRAZE = 60                    ; the pictures, 30 bytes each: standing, a step, grazing, and the three facing left
G_LEFT  = 90

        SUBROUTINE
GoatMain
        sta TMP
        asl
        tax
        lda GoTab+1,x
        pha
        lda GoTab,x
        pha
        rts
GoTab   .word GoatTop0-1, GoatTurn-1, GoatAct-1, GoatHit-1, GoatView-1
        .word GoatSnd-1, GoatSnd-1, GoatSnd-1, GoatSnd-1, GoatSnd-1, GoatSnd-1
        .word GrassBy-1, GrassAt-1, GrassUp-1, GoatIn-1

GoatSnd ldx TMP                 ; 5 to 10
        lda SndC-5,x
        sta AUDC0
        ldy SndF-5,x
        cpx #5
        bne .f
        lda TOOL                ; the pick's is lower
        bne .f
        ldy #20
.f      sty AUDF0
        lda SndN-5,x
        sta SND
        lda #6
        sta AUDV0
        rts
SndC    .byte 8, 6, 14, 1, 1, 1
SndF    .byte 12, 24, 30, 5, 8, 11
SndN    .byte 4, 10, 30, $40+26, $40+16, $40+34         ; $40: a bleat, which shakes: see FlatFrame

GoatView                        ; a quarter turn, as the cursor makes it
        jsr Back
        lda GOP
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

; Back: if it was on its way here, it stays where it was.
Back    lda GOM
        and #7
        cmp #7
        bne .here
        lda GOD
        sta GOS
        lda GOOK
        sta GOP
        lda #0
        sta GOF
        lda GOM
        and #$E0
        sta GOM
.here   rts

        SUBROUTINE
GoatHit bit GOK                 ; nothing goes where it stands, nor is the lowest cube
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
        and #$F0
        sta GOM
        lda CZ
        ldx TOOL
        beq .pick
        cmp GOZ
        beq .call
.free   lda #0
        rts
.pick   tax
        bne .free
        lda #6
        rts
.call   lda TD                  ; you have touched it: it follows, or it stops following
        ora #1
        sta TD
        lda GOM
        eor #$20
        sta GOM
        and #$20
        beq .stay
        lda #8
        rts
.stay   lda #9
        rts

        SUBROUTINE
GoatTop0
        jsr .same
        beq .home
        jsr Back                ; you have gone on before it could come
        jsr .same
        bne .away
.home   lda GOM
        and #7
        cmp #7
        bne GoatTop
.away   lda #$80                ; on another screen: it waits there
        sta GOK
        lda COLS
        jmp HighTop
.same   lda SY
        asl
        asl
        asl
        ora SX
        eor GOS
        asl                     ; bit 7 of GOS is its shade
        rts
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
GoatTurn
        lda CZ                  ; LoadCol changes a cube at CZ: the last stage puts that back
        sta TB1
        ldx #3                  ; chance: 255 numbers in turn. This is called for 16 frames of every 32, while the
        lda BLINK               ; cursor is blinked off, and one more now and then makes it 49 steps in that time:
        and #$1F                ; with 48, or 51, what happens at even times would only ever see a few of them
        cmp #$17
        bne .stir
        inx
.stir   lda GORN
.r      asl
        bcc .s
        eor #$1D
.s      dex
        bne .r
        sta GORN
        lda GOM
        and #7
        cmp #7
        beq .coming
        bit GOK
        bmi .grass
        lda GOT
        bne .grass
        jsr .think
        lda #2
        rts
.coming jmp GoatNext

.grass  lda BLINK               ; now and then: is there bare ground for the grass to grow on? By the
        and #$17                ; blink, as by the frames it could be a time when the cursor is always shown
        cmp #$14
        bne .none
        lda frame
        lsr
        lsr
        lsr
        lsr
        eor GORN
        and #15
        tax
        lda GORN                ; any place
        eor frame
        and #$77
        sta TB1+1               ; and one within two steps of it: so grass grows past a fence
        clc
        adc GrassTo,x
        tay
        and #$88
        bne .none
        tya
        jsr ColOf
        lda #11
        rts
.none   lda #0
        rts

.think
        lda GOP
        jsr ColOf
        lda GOM
        and #7
        cmp #1
        beq .next
        cmp #2
        bne .out
        ldx GOZ                 ; the meal is over: its grass is dirt
        dex
        stx CZ
        lda GOM
        and #$08
        beq .bare
        lda #AIR+1              ; hay and leaves are gone
        .byte $2C
.bare   lda #DIRT+1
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
ColOf   sta TMP                 ; LN = place A: row x 16 + column, to row x 8 + column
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

GrassTo .byte 1, -1, 16, -16, 2, -2, 32, -32, 17, 15, -15, -17, 1, -1, 16, -16

; Grass: bare dirt with grass on top of a column one or two steps away becomes grass.
        SUBROUTINE
GrassBy jsr TopCube
        cmp #GRASS
        bne .none
        lda TB1+1
        bit GOK                 ; not where the goat stands
        bmi .free
        cmp GOP
        beq .none
.free   jsr ColOf
        lda #12
        rts
GrassAt jsr TopCube
        cmp #DIRT
        bne .none
        txa
        beq .none               ; the lowest cube is the other side's too
        stx CZ
        lda #GRASS+1
        sta EDIT
        lda #13
        rts
GrassUp lda TB1+1               ; draw that cube again
        and #7
        sta TMP
        lda TB1+1
        lsr
        lsr
        lsr
        lsr
        sta g1
        eor #7
        clc
        adc TMP
        sta GOD
        lda #7
        sec
        sbc CZ
        asl
        adc TMP
        adc g1
        sta GOOK
        lda #1
        sta GOR
.none   jsr Tidy
        lda #0
        rts

; Tidy: as things were before LoadCol was asked for a column.
Tidy    lda TB1
        sta CZ
        lda #64
        sta LN
        lda #0
        sta EDIT
        rts

; TopCube: A = the cube at the top of the column in CT, X its level. A = 0: a hole right through.
TopCube ldx #7
.t      lda CT,x
        bne .is
        dex
        bpl .t
        inx
.is     rts

; Over the edge. The goat was beside you and following: it goes to one of the four places
; round the one you came in at, or to that one, if it can stand there and it is no more than
; two levels up or down. If there is none it stays where it was.
        SUBROUTINE
GoatNext
        ldx GOF
        cpx #5
        bcs .lost
        lda GOP
        clc
        adc GoNear,x
        sta TB1+1
        and #$88
        beq .look
        inc GOF
        bne GoatNext
.look   lda TB1+1
        jsr ColOf
        lda #14
        rts
.lost   jsr Back
        jsr Tidy
        lda #10
        bne .voice
GoatIn  jsr TopCube
        inx                     ; the level it would stand at
        cmp #AIR
        beq .not
        cmp #WATER
        beq .not
        cpx #8
        bcs .not
        cmp #WOOD
        bne .lev
        cpx GOZ                 ; on to wood only from its own level, or from above
        beq .lev
        bcs .not
.lev    txa
        sec
        sbc GOZ
        clc
        adc #2
        cmp #5
        bcs .not
        stx GOZ
        lda TB1+1
        sta GOP
        lda GOM
        and #$E0
        sta GOM
        lda #0
        sta GOF
        jsr Shade
        lda #GO_REST
        sta GOT
        jsr GoatTop
        jsr GoatSame
        jsr Tidy
        lda TD
        ora #1
        sta TD
        lda #8
.voice  sta TMP
        jsr GoatSnd
        lda #0
        rts
.not    inc GOF
        jsr Tidy
        lda #0
        rts
GoNear  .byte 1, -1, 16, -16, 0

        SUBROUTINE
GoatAct jsr Tidy
        jsr .act
        lda #0
        rts
.act    lda GOM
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
        ldy GOZ
        lda CT-1,y
        bne .left
        lda #GO_FALL            ; hay or leaves: it drops, and what they shaded is drawn again
        sta GOT
        lda GOST
        sta SS
        ldx GOK
        inx
        inx
        stx SK
        tya                     ; 8 and two for each level under the one that is gone
        asl
        adc #6
        sta SN
        lda TD                  ; and the strip
        and #3
        ora #$40
        sta TD
.left   jsr GoatSame            ; draw the goat, and the ground under it
        inc GOOK
        inc GOOK
        inc GOR
        rts

.own    lda GOM
        and #$F0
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
.same   lda GOM
        and #$20
        beq .free
        jsr Away                ; following: when it is beside you it stops, and may eat
        cmp #2
        bcs .go
        jsr .free
        lda GOM
        and #7
        cmp #1
        bne .fed
        dec GOM
        lda #GO_REST
        sta GOT
.fed    rts
.free   ldy #5                  ; what it stands on: is it food?
        cpx #GRASS
        beq .food
        cpx #HAY
        beq .hay
        cpx #LEAF
        bne .go
.hay    ldy GOZ                 ; not the lowest cube, which is the under side's too
        cpy #2
        bcc .go
        ldy #8+5
.food   lda GORN
        and #3
        bne .go
        tya                     ; it eats
        ora GOM
        sta GOM
        jsr Stand
        clc
        adc #G_GRAZE
        sta GOF
        lda #GO_CHEW
        sta GOT
        jmp GoatSame
.go     lda GOM
        and #$20
        bne .after
        lda GORN                ; on its way: mostly on as it was going
        and #$1C
        bne .ahead
.any    jsr NewWay
.ahead  inc GOM
        rts
.after  lda GOM                 ; after you: but round what was in its way
        and #$10
        beq .to
        eor GOM
        sta GOM
        jmp .ahead
.to     jsr Away
        lda GORN
        and #$1C
        beq .any
        ldx #0                  ; TB1+2, +3 are how far you are along each way
        lda TB1+2
        beq .y
        lda TB1+3
        beq .way
        bit GORN
        bvs .way
.y      inx
.way    lda TB1+2,x
        asl                     ; carry: back
        txa
        rol                     ; 0 +x, 1 -x, 2 +y, 3 -y
        lsr
        ror
        ror
        sta TMP
        lda GOM
        and #$3F
        ora TMP
        sta GOM
        jmp .ahead

.step   dec GOM
        lda TB1+1
        cmp #$FF
        beq .cannot
        ldy GOZ
        lda CT,y
        beq .clear
        cmp #WATER
        beq .cannot
        cmp #WOOD               ; never up on to wood: that is what makes it a fence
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
        lda GOM
        ora #$10
        sta GOM
; NewWay: a way to go, by chance.
NewWay  lda GOM
        and #$3F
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

; Away: A = how many steps away the cursor is, TB1+2 and TB1+3 how far along each way. Keeps X.
        SUBROUTINE
Away    lda GOP
        and #7
        sta TMP
        lda CX
        sec
        sbc TMP
        sta TB1+2
        jsr .abs
        sta g1
        lda GOP
        lsr
        lsr
        lsr
        lsr
        sta TMP
        lda CY
        sec
        sbc TMP
        sta TB1+3
        jsr .abs
        clc
        adc g1
        rts
.abs    bpl .p
        eor #$FF
        clc
        adc #1
.p      rts
