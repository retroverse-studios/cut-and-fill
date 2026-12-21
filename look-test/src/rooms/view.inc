; View: a screen of the world, 8 by 8 columns of 8 cubes, from above a corner.
; The stick moves the cursor along the two edges of the ground, and off an
; edge to the next screen. Fire puts a cube of the material shown, or takes
; one away with the pick. Fire held: left and right choose, up and down lift
; the cursor. SELECT turns the view. RESET makes the land new again.

V_TRI_TICKS     = 17            ; one triangle: 14.3 at most, on a screen with something at the top level, and the calls round it
V_LAST_TICKS    = 40            ; the last column, and the cursor put on the ground
V_NEXT_TICKS    = 6             ; deciding what the cursor's cube does next
V_ACT_TICKS     = 44            ; a cube put or taken
V_WIPE_TICKS    = 22            ; a quarter of the picture wiped: 20.4
V_COL_TICKS     = 14            ; one column opened out: 12.2
FIRST_K         = 7             ; the triangles of a strip that are on the picture
LAST_K          = 30

        SUBROUTINE
ViewInit
        lda #4                  ; a shore with trees, near the middle of the world
        sta SX
        lda #3
        sta SY
        sta CX
        sta CY
        lda #0
        sta TURN
        sta LIFT
        sta TOOL
        sta FDOWN
        sta FUSED
        sta ACT
        sta SND
        sta tpL
        sta tpR
        lda #1
        sta RPT
        inc TOOL
; ViewFlip: show the screen SX, SY from the corner TURN.
ViewFlip
        lda #0
        sta LN
        sta FS
        sta HN
        sta SHOWN
        sta EDIT
        sta BLINK
        sta COLS
        lda #4
        sta CLR
        lda #$FF
        sta STRIP
        lda #3
        sta TD
        jsr KeptPtr             ; has it been made?
        ldx #RAM_KEPT
        jsr Rd4
        lda PK
        sta KEPT
        rts

; KeptPtr: lp on this screen's four bytes in RAM_KEPT.
KeptPtr jsr ScreenNo
        asl
        asl
        sta lp
        lda #$F0
        sta lp+1
        rts
ScreenNo
        lda SY
        asl
        asl
        asl
        ora SX
        rts

; Called twice a frame. A = 0 the first time: read the controls then.
        SUBROUTINE
ViewWork
        cmp #0
        bne .units
        jsr ViewDisplay
        jsr ViewTick
        lda LN
        cmp #64
        bcc .units              ; no moving until the ground is known
        jsr ViewInput
.units  lda LN
        cmp #64
        bcs .open
        cmp #63
        bne .col
        TIME_LEFT V_LAST_TICKS
        bcc .out2
.col    TIME_LEFT V_COL_TICKS
        bcc .out2
        jsr LoadCol
        inc LN
        lda LN
        cmp #64
        bne .units
        lda #1                  ; all there: say so, and put the cursor on the ground
        sta PK
        sta KEPT
        jsr KeptPtr
        ldx #RAM_KEPT
        jsr Wr4
        jsr SetTop
        jsr Settle
        ldx #0
        jsr FirstK
        jmp .units
.out2   rts
.open   lda FS
        cmp #16
        bcs .drawn
        lda CLR
        beq .tri
        TIME_LEFT V_WIPE_TICKS
        bcc .out2
        jsr WipePic
        jmp .units
.tri    TIME_LEFT V_TRI_TICKS
        bcc .out2
        ldx FS
        ldy FK
        jsr DrawTri
        ldx FS
        lda LastK,x             ; below that the ground has ended
        cmp FK
        inc FK
        bcs .more
        inc FS
        inx
        cpx #16
        bcs .more
        jsr FirstK
.more   jmp .units
.drawn  lda HN
        beq .idle
        TIME_LEFT V_TRI_TICKS
        bcc .out
        jsr HexTri
        jmp .units
.idle   TIME_LEFT V_NEXT_TICKS
        bcc .out
        lda ACT
        beq .next
        TIME_LEFT V_ACT_TICKS
        bcc .out
.next   jsr ViewNext
        lda HN
        bne .again
        lda LN
        cmp #64
        bcs .rest
.again  jmp .units
.rest   lda TD
        beq .out
        TIME_LEFT TEXT_TICKS+4
        bcc .out
        jsr ViewText
        jmp .idle
.out    rts

; SetTop: the highest level with anything on it, from COLS. Every line of
; sight starts there and not in the empty air above.
        SUBROUTINE
SetTop  ldx #7
        ldy #0
        lda COLS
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

; FirstK: FK = the first triangle of strip X that is not sure to be sky.
        SUBROUTINE
FirstK  lda #37                 ; LastK is 30 less the strip's distance from the middle
        sec
        sbc LastK,x
        clc
        adc #7                  ; so this is 14 + that distance
        sec
        sbc TOPL
        sec
        sbc TOPL                ; less two a level
        cmp #FIRST_K
        bcs .ok
        lda #FIRST_K
.ok     sta FK
        rts

; ViewDisplay: the left difficulty switch: B a solid picture that flickers, A
; a steady one with a dark line under each row. The steady one needs both players in the even place, and on
; odd frames the kit has put them 8 dots right of it.
        SUBROUTINE
ViewDisplay
        lda #0
        sta COLUBK
        lda SWCHB
        and #$40
        sta steady
        beq .out
        lda frame
        lsr
        bcc .out
        lda #$40                ; 4 left, twice
        sta HMP0
        sta HMP1
        sta WSYNC
        sta HMOVE
        sta WSYNC
        sta HMOVE
        jsr Return
        jsr Return
        sta HMCLR
.out    rts

        SUBROUTINE
ViewTick
        inc BLINK
        lda SND
        beq .out
        dec SND
        bne .out
        lda #0
        sta AUDV0
.out    rts

; ViewNext: nothing is being drawn. What a tap of fire or SELECT asked for,
; then the cursor's cube: take it away if it has moved or blinks off, put it
; in if it should show. Leaves HN at 6 if there is a cube to draw.
        SUBROUTINE
ViewNext
        lda ACT
        beq .cursor
        ldx #0
        stx ACT
        cmp #2
        bne .build
        lda CY                  ; a quarter turn: the same column, seen from the next corner
        eor #7
        ldx CX
        sta CX
        stx CY
        inc TURN
        lda TURN
        and #3
        sta TURN
        jmp ViewFlip
.build  jsr ViewBuild
.cursor lda CX                  ; where the cursor's cube is in the picture
        clc
        adc #7
        sec
        sbc CY
        sta VI
        lda #7
        sec
        sbc CZ
        asl
        adc CX
        adc CY
        sta VJ
        lda SHOWN
        beq .show
        lda VI
        cmp GS
        bne .hide
        lda VJ
        cmp GK
        bne .hide
        lda BLINK
        and #$10
        beq .out
.hide   lda #0
        sta SHOWN
        sta HM
        beq .six
.show   lda BLINK
        and #$10
        bne .out
        lda VI
        sta GS
        lda VJ
        sta GK
        inc SHOWN
        lda TOOL
        bne .m
        lda #9                  ; the pick shows the hole it would leave
.m      sta HM
.six    lda #6
        sta HN
.out    rts

; HexTri: the next of the six triangles of the cube at GS, GK.
        SUBROUTINE
HexTri  dec HN
        ldx HN
        lda HexK,x
        clc
        adc GK
        tay
        lda GS
        cpx #3
        adc #0                  ; the last three are in the strip to the right
        tax
        jmp DrawTri
HexK    .byte 0, 1, 2, 0, 1, 2
HexHalf .byte 0, 10, 15, 5, 20, 25      ; TL LU LD, TR RU RD, five rows each

; DrawTri: triangle Y of strip X. Off the picture, nothing.
        SUBROUTINE
DrawTri cpy #FIRST_K
        bcc .no
        cpy #LAST_K+1
        bcs .no
        cpx STRIP
        beq .same
        jsr SetStrip
.same   lda RowTop,y
        sta PY
        tya                     ; the column at the top level: X = (k + s - 7) / 2
        clc
        adc STRIP
        sec
        sbc #7
        lsr
        sta TMP
        lda #0                  ; the carry: the triangle is tall at its left
        bcc .r
        lda #5
.r      sta ORI
        clc
        adc SMask,x
        sta MSK
        tya
        sec
        sbc TMP                 ; Y = k - X
        asl
        asl
        asl
        asl
        clc
        adc TMP
        sec
        sbc TOPOFF              ; at the highest level that has anything
        ldy FS                  ; a cube of the cursor's?
        cpy #16
        bcc .look
        ldy HM
        beq .look
        cpy #9
        beq .hole
        ldx HN
        lda HexHalf,x
        clc
        adc Mul30-1,y
        jmp TilePut
.hole   lda #SKY
        jmp TilePut
.look   tax
        jmp Look
.no     rts

; SetStrip: the pointers for strip X. Keeps X and Y.
        SUBROUTINE
SetStrip
        stx STRIP
        sty TMP
        inx                     ; the first and last of every four strips fit in one
        txa                     ; byte: TilePut has a shorter way for those
        dex
        and #2
        sta TWO
        txa
        and #3                  ; where it starts in its byte: 0, 6, 4 or 2 dots in
        asl
        ora #$F0
        sta tpL+1
        ora #1
        sta tpR+1
        ldy SCol,x
        lda ColWLo,y
        sta ca
        sta cawr
        lda ColWHi,y
        sta cawr+1
        and #$FB
        sta ca+1
        cpy #11
        bcs .last
        iny
.last   lda ColWLo,y
        sta cb
        sta cbwr
        lda ColWHi,y
        sta cbwr+1
        and #$FB
        sta cb+1
        ldy TMP
        rts

SCol    .byte 0, 0, 1, 2, 3, 3, 4, 5, 6, 6, 7, 8, 9, 9, 10, 11
LastK   .byte 23, 24, 25, 26, 27, 28, 29, 30, 30, 29, 28, 27, 26, 25, 24, 23
SMask   .byte 0, 10, 20, 30, 0, 10, 20, 30, 0, 10, 20, 30, 0, 10, 20, 30
RowTop                          ; triangle k's top row, as the kernel counts
N       SET 0
        REPEAT LAST_K + 1
        IF N < FIRST_K
        .byte 0
        ELSE
        .byte 101 - 3 * N
        ENDIF
N       SET N + 1
        REPEND

; LoadCol: open out column LN of the view into the work bank: from the
; world's RAM if this screen has been made, and if not from the land, and
; then it is written to the world. EDIT changes the cube at level CZ first.
        SUBROUTINE
LoadCol lda LN
        and #7
        sta VI
        lda LN
        lsr
        lsr
        lsr
        sta VJ
        ldx TURN                ; the column of the world it is
        beq .t0
        dex
        beq .t1
        dex
        beq .t2
        lda VJ                  ; seen from corner 3: x = 7 - j, y = i
        eor #7
        ldy VI
        jmp .xy
.t2     lda VJ                  ; x = 7 - i, y = 7 - j
        eor #7
        tay
        lda VI
        eor #7
        jmp .xy
.t1     lda VI                  ; x = j, y = 7 - i
        eor #7
        tay
        lda VJ
        jmp .xy
.t0     lda VI
        ldy VJ
.xy     sta g1
        sty g2
        lda KEPT
        bne .kept
        lda g2                  ; the land: a nibble a column
        asl
        asl
        asl
        asl
        sta lp
        lda SX
        asl
        asl
        asl
        ora g1
        lsr
        php                     ; the carry: the odd column
        asl lp
        ora lp
        sta lp
        lda SY
        ora #$F0
        sta lp+1
        jsr LandRd
        plp
        bcc .even
        lsr
        lsr
        lsr
        lsr
.even   and #$0F
        asl
        asl
        tax
        ldy #0
.k      lda KindTab,x
        sta PK,y
        inx
        iny
        cpy #4
        bne .k
        jsr WorldPtr
        jmp .write
.kept   jsr WorldPtr
        jsr Rd4
        lda EDIT
        beq .open
        lda CZ                  ; two cubes a byte, the lower one low
        lsr
        tay
        ldx EDIT
        dex
        txa
        bcs .hi
        sta TMP
        lda PK,y
        and #$F0
        jmp .put
.hi     asl
        asl
        asl
        asl
        sta TMP
        lda PK,y
        and #$0F
.put    ora TMP
        sta PK,y
.write  jsr WorldBank
        jsr Wr4
.open   ldx #0                  ; unpack it, and make a bit a cube on the way
        ldy #0
.u      lda PK,x
        and #$0F
        sta CT,y
        cmp #1
        ror TMP
        lda PK,x
        lsr
        lsr
        lsr
        lsr
        sta CT+1,y
        cmp #1
        ror TMP
        iny
        iny
        inx
        cpx #4
        bne .u
        lda TMP
        ora COLS
        sta COLS
        lda VJ
        asl
        asl
        asl
        asl
        ora VI
        tay
        lda TMP
        jmp ColPut

; WorldPtr: lp on column g1, g2 of this screen in the world's RAM, X its bank.
WorldPtr
        lda g2
        asl
        asl
        asl
        ora g1
        asl
        asl
        sta lp
        lda SX
        and #3
        ora #$F0
        sta lp+1
WorldBank
        jsr ScreenNo
        lsr
        lsr
        clc
        adc #RAM_WORLD
        tax
        rts

; CtCursor: the cursor's column into CT.
CtCursor
        lda CY
        asl
        asl
        asl
        ora CX
        sta LN
        jsr LoadCol
        lda #64
        sta LN
        rts

; Ride: A = the level a cursor on the ground has here. The pick is on the
; top cube; a material is above it, or in the water.
        SUBROUTINE
Ride    jsr CtCursor
        ldx #7
.top    lda CT,x
        bne .found
        dex
        bne .top
.found  lda TOOL
        beq .is
        lda CT,x
        cmp #WATER              ; the sea is filled from its bed up
        bne .above
.bed    dex
        lda CT,x
        cmp #WATER
        beq .bed
.above  inx
        cpx #8
        bcc .is
        ldx #7
.is     txa
        rts

; Settle: put the cursor on the ground, unless it has been lifted.
        SUBROUTINE
Settle  lda LIFT
        bne .out
        jsr Ride
        sta CZ
.out    lda #0
        sta BLINK
        lda TD
        ora #2
        sta TD
        rts

; ViewBuild: fire was tapped.
        SUBROUTINE
ViewBuild
        jsr CtCursor
        ldx CZ
        ldy CT,x                ; what is there
        lda TOOL
        beq .pick
        tya
        beq .ok
        cmp #WATER
        beq .ok
        bne .no
.pick   cpx #0                  ; the lowest cube stays: the world has a floor
        beq .no
        tya
        beq .no
.ok     ldx TOOL
        inx
        stx EDIT
        jsr CtCursor
        lda #0
        sta EDIT
        jsr SetTop
        lda SHOWN               ; draw it again as it is now
        bne .was
        lda CX
        clc
        adc #7
        sec
        sbc CY
        sta GS
        lda #7
        sec
        sbc CZ
        asl
        adc CX
        adc CY
        sta GK
.was    lda #1
        sta SHOWN
        jsr Settle
        lda #$10                ; and leave it clear to see for a moment
        sta BLINK
        lda #8                  ; a tap; the pick's is lower
        sta AUDC0
        ldx TOOL
        lda #12
        cpx #0
        bne .f
        lda #20
.f      sta AUDF0
        lda #4
        bne .snd
.no     lda #6
        sta AUDC0
        lda #24
        sta AUDF0
        lda #10
.snd    sta SND
        lda #6
        sta AUDV0
        rts

; The controls.
        SUBROUTINE
ViewInput
        lda btnNew
        lsr
        bcc .noreset
        lda #ROOM_SEED
        sta nextroom
        rts
.noreset
        lsr                     ; SELECT: turn
        bcc .nosel
        lda #2
        sta ACT
.nosel  lda btnNew
        bpl .nofire
        lda #1
        sta FDOWN
        lda #0
        sta FUSED
.nofire lda FDOWN
        beq .stick
        lda btn
        bmi .held
        lda #0
        sta FDOWN
        lda FUSED
        bne .done
        lda #1
        sta ACT
.done   rts
.held   lda joyNew              ; fire held
        beq .done
        sta FUSED
        asl
        bcc .hl
        inc TOOL                ; right: the next tool
        lda TOOL
        cmp #9
        bcc .tool
        lda #0
        sta TOOL
        beq .tool
.hl     bpl .hv
        dec TOOL                ; left: the one before
        bpl .tool
        lda #8
        sta TOOL
.tool   lda #3
        sta TD
        jmp Settle
.hv     asl
        bpl .up
        lda CZ                  ; down
        beq .done
        dec CZ
        jmp .lift
.up     lda CZ
        cmp #7
        bcs .done
        inc CZ
.lift   jsr Ride                ; back on the ground, it rides again
        eor CZ
        sta LIFT
        jmp Settle

.stick  lda joy
        bne .push
        lda #1
        sta RPT
        rts
.push   lda joyNew
        bne .first
        dec RPT
        bne .done
        lda #6
        bne .go
.first  lda #14
.go     sta RPT
        ldx #0                  ; right is down the right-hand edge
        lda joy
        bmi .move
        inx                     ; left is back up it
        asl
        bmi .move
        inx                     ; down is down the left-hand edge
        asl
        bmi .move
        inx
.move   txa                     ; one step at a time: 0 +x, 1 -x, 2 +y, 3 -y
        lsr
        tay                     ; which of CX and CY
        lda CX,y
        bcs .less
        cmp #7
        beq .edge
        adc #1
        bne .set
.less   beq .edge
        sbc #1
.set    sta CX,y
        jmp Settle
.edge   txa                     ; off the screen: which way that is depends on the corner
        asl
        asl
        ora TURN
        tax
        lda SX
        clc
        adc StepX,x
        cmp #8
        bcs .wall
        sta TMP
        lda SY
        adc StepY,x
        cmp #8
        bcs .wall
        sta SY
        lda TMP
        sta SX
        lda CX,y
        eor #7
        sta CX,y
        lda #0
        sta LIFT
        jmp ViewFlip
.wall   rts

;             turn 0  1  2  3
StepX   .byte      1, 0,-1, 0           ; +x
        .byte     -1, 0, 1, 0           ; -x
        .byte      0, 1, 0,-1           ; +y
        .byte      0,-1, 0, 1           ; -y
StepY   .byte      0,-1, 0, 1
        .byte      0, 1, 0,-1
        .byte      1, 0,-1, 0
        .byte     -1, 0, 1, 0

; ViewText: half a line: what is in hand, or where.
        SUBROUTINE
ViewText
        lda #TEXT_ROW
        sta trow
        lda TD
        lsr
        bcc .where
        asl
        sta TD
        lda #0
        sta tcol
        ldx TOOL
        lda Times12,x
        clc
        adc #<ToolName
        sta tptr
        lda #>ToolName
        adc #0
        sta tptr+1
        lda #12
        sta tlen
        jmp DrawStr
.where  lda #0
        sta TD
        ldx #11                 ; "E4 LEVEL 3 N"
.c      lda WhereTxt,x
        sta TB0,x
        dex
        bpl .c
        clc
        lda SX
        adc #"A"
        sta TB0
        lda SY
        adc #"1"
        sta TB0+1
        lda CZ
        adc #"0"
        sta TB0+9
        ldx TURN
        lda Compass,x
        sta TB0+11
        lda #12
        sta tcol
        sta tlen
        lda #TB0
        sta tptr
        lda #0
        sta tptr+1
        jmp DrawStr

WhereTxt .byte "   LEVEL    "
Compass .byte "NESW"
Times12 .byte 0, 12, 24, 36, 48, 60, 72, 84, 96
ToolName
        .byte "PICK        "
        .byte "GRASS       "
        .byte "DIRT        "
        .byte "STONE       "
        .byte "WOOD        "
        .byte "LEAVES      "
        .byte "BRICK       "
        .byte "WATER       "
        .byte "SAND        "
