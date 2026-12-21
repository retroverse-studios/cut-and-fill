; View: a screen of the world, 8 by 8 columns of 8 cubes, from above a corner.
; The stick moves the cursor along the two edges of the ground, and off an
; edge to the next screen. Fire puts a cube of the material shown, or takes
; one away with the pick. Fire held: left and right choose, up and down lift
; the cursor. SELECT turns the view, and held for a third of a second goes on
; to the next way of looking: the cubes, the sheet, the world map. RESET
; makes the land new again.

V_TRI_TICKS     = 24            ; one triangle, with the goat in it
V_FAR_TICKS     = 18            ; and in a strip where it is not
V_LAST_TICKS    = 46            ; the last column, and the cursor put on the ground
V_LAND_TICKS    = 21            ; and of one that is still as it was made: 19.0
V_GOAT_TICKS    = 43            ; the goat's turn, or the grass's, which looks at three columns
V_NEXT_TICKS    = 6             ; deciding what the cursor's cube does next
V_ACT_TICKS     = 44            ; a cube put or taken: 38.8
V_WIPE_TICKS    = 23            ; a quarter of the picture wiped: 21.5
V_STRIP_TICKS   = 25            ; a column of one side of the strip: 22.7, or a place of the menu
V_OS_TIM        = 29            ; the picture off after it: 19 lines less than the kit's
V_COL_TICKS     = 14            ; one column opened out: 12.2
V_ASK_TICKS     = 19            ; and one that must ask the side beneath: 16.7
V_FLAT_TICKS    = 49            ; one unit of the sheet, its column opened out first: 47 at most
V_MAP_TICKS     = 37            ; one row of one screen of the map: 35.1
SEL_HOLD        = 20            ; frames that make a hold
FLAT_UNITS      = 96
FIRST_K         = 7             ; the triangles of a strip that are on the picture
LAST_K          = 30

        SUBROUTINE
ViewInit                        ; Seed has set the cursor's place and the rest
        lda #0
        sta COLUBK
        lda #2                  ; this frame's length and colour
        ldx #SL_FLAT
        jsr Far
; ViewFlip: show the screen SX, SY from the corner TURN.
ViewFlip
        lda #0
        sta LN
        sta EDIT
        sta COLS
        jsr Redraw
        jsr KeptPtr             ; has it been made?
        ldx #RAM_KEPT
        jsr Rd4
        lda PK
        sta KEPT
        jsr Beneath             ; and the one beneath it?
        jsr KeptPtr
        ldx #RAM_KEPT
        jsr Rd4
        lsr PK
        bcc Beneath
        lda KEPT
        ora #$80
        sta KEPT
; Beneath: from this column to the one beneath it, and back again. The world
; is a sheet folded in half: under row y of the 64 is row 63 - y.
Beneath lda SY
        eor #7
        sta SY
        lda g2
        eor #7
        sta g2
        rts

; Redraw: the whole picture again, in whichever way of looking.
Redraw  lda #0
        sta FS
        sta HN
        sta SN
        sta SHOWN
        sta BLINK
        lda #4
        sta CLR
        lda #$FF
        sta STRIP
        lda #$43                ; both halves of the text, and the strip's 16 pieces
        sta TD
        ldx #0                  ; the first strip's first triangle; or the map's first row
        lda VMODE
        beq .cubes
        stx FK
        rts
.cubes  jmp FirstK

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
        beq .first
        lda #V_OS_TIM
        sta TIM64T
        bne .units
.first  lda #2
        ldx #SL_FLAT
        jsr Far
        lda LN
        cmp #64
        bcc .units              ; no moving until the ground is known
        lda ACT
        cmp #4
        beq .units              ; nor until the under side is
        ldx #SL_INPUT
        jsr Far
        ldx TMP                 ; what it asks for
        beq .units
        dex
        beq .settle
        dex
        beq .redraw
        dex
        beq .flip
        jsr Ride                ; the cursor was lifted: back on the ground, it rides again
        eor CZ
        sta LIFT
.settle jsr Settle
        jmp .units
.redraw jsr Redraw
        jmp .units
.flip   jsr ViewFlip
.units  lda LN
        cmp #64
        bcs .open
        cmp #63
        bne .col
        TIME_LEFT V_LAST_TICKS
        bcc .out2
.col    lda KEPT
        cmp #$80
        bne .short
        TIME_LEFT V_ASK_TICKS   ; new here, but not to the side beneath: that is asked too
        bcc .out2
.short  TIME_LEFT V_COL_TICKS
        bcc .out2
        jsr LoadCol
        inc LN
        lda LN
        cmp #64
        bne .units
        lda #1                  ; all there: say so, and put the cursor on the ground
        sta PK
        ora KEPT
        sta KEPT
        jsr KeptPtr
        ldx #RAM_KEPT
        jsr Wr4
        jsr SetTop
        jsr Settle
        lda VMODE
        bne .units
        ldx #0
        jsr FirstK
        jmp .units
.out2   rts
.open   lda CLR
        beq .wiped
        TIME_LEFT V_WIPE_TICKS
        bcc .out2
        jsr WipePic
        jmp .units
.wiped  lda VMODE
        beq .cubes
        jmp ViewFlat
.cubes  lda FS
        cmp #16
        bcs .drawn
        lda TD                  ; the text and the strip come before the cubes
        beq .tri
        jmp .text
.tri    lda FS                  ; only two strips can have the goat in them
        sec
        sbc GOST
        cmp #2
        lda #V_FAR_TICKS
        bcs .far
        lda #V_TRI_TICKS
.far    sta TMP
        lda INTIM
        bmi .out2
        cmp TMP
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
.idle   lda ACT
        cmp #4
        beq .next1
        lda SN                  ; the shadows under a cube just put or taken
        beq .next1
        lda SHOWN
        bne .next1
        TIME_LEFT V_TRI_TICKS
        bcc .out
        jsr ShadTri
        jmp .units
.next1  TIME_LEFT V_NEXT_TICKS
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
.rest   lda SHOWN               ; the goat's turn and the grass's, when nothing else is going on
        ora GOR
        ora SN
        ora ACT
        bne .text
        TIME_LEFT V_GOAT_TICKS
        bcc .text
        lda #1
.turn   jsr Goat                ; A: what it wants to do next with column LN, or nothing
        tax
        beq .text
        pha
        jsr LoadCol
        pla
        bne .turn
.out    rts
.text   lda TD
        beq .out
        and #3
        bne ViewText
        TIME_LEFT V_STRIP_TICKS
        bcc .out
        ldx #SL_STRIP
        bne .far2
ViewText
        TIME_LEFT TEXT_TICKS+4
        bcc .out
        lda #0
        ldx #SL_FLAT
.far2   jsr Far
        jmp .units

; ViewFlat: the work of the sheet and the map. Comes back for more while
; there is time.
        SUBROUTINE
ViewFlat
        lda TD                  ; the text first
        and #3
        beq .look
        jmp ViewText
.look   lda VMODE
        cmp #2
        bne .sheet
        jmp .map
.sheet  lda HN                  ; the cursor's three places, being lit or put out
        bne .lit
        jsr Cell
        ldx SHOWN
        beq .page
        cmp SS                  ; the cursor has left the place that is lit
        bne .put
.page   lda FS
        cmp #FLAT_UNITS
        bcs .next
        sta GK
        TIME_LEFT V_FLAT_TICKS
        bcc .out0
        inc FS
        lda #0
        sta HM
        jsr SheetUnit
        jmp ViewFlat
.out0   rts
.lit
        TIME_LEFT V_FLAT_TICKS
        bcc .out0
        dec HN
        lda #3
        ldx #SL_FLAT
        jsr Far
        jsr SheetUnit
        jmp ViewFlat
.next   lda ACT
        beq .show
        TIME_LEFT V_ACT_TICKS
        bcc .out
        jsr ViewNext
        lda LN
        cmp #64
        bcc .out                ; the view was turned
.show   jsr Cell
        ldx SHOWN
        beq .off
        lda CZ
        cmp SK
        bne .put
        lda BLINK
        and #$10
        beq .out
.put    lda #0
        sta HM
        sta SHOWN
        beq .three
.off    tax
        lda BLINK
        and #$10
        bne .out
        stx SS
        lda CZ
        sta SK
        lda #1
        sta SHOWN
        sta HM
.three  lda #3
        sta HN
.again  jmp ViewFlat
.out    rts

.map    ldx #V_MAP_TICKS        ; the world map
        lda FK
        beq .long
        lda GS
        bne .long
        ldx #V_LAND_TICKS       ; a row of a screen nobody has been to
.long   stx TMP
        lda INTIM
        bmi .out
        cmp TMP
        bcc .out
        ldx #SL_MAP
        jsr Far
        lda TMP
        bne .again
        rts

; Cell: A = the cursor's column on the screen, 0 to 63.
Cell    lda CY
        asl
        asl
        asl
        ora CX
        rts

; SheetUnit: open out the column of unit GK, and draw it.
SheetUnit
        lda GK
        cmp #64
        bcc .col
        lsr
        and #15
        cmp #8
        bcs .alongy
        sta LN                  ; the first cut is along X, at the cursor's Y
        lda CY
        asl
        asl
        asl
        ora LN
        bcc .col
.alongy and #7                  ; the second along Y, at its X
        asl
        asl
        asl
        ora CX
.col    sta LN
        jsr LoadCol
        lda #64
        sta LN
        lda #1
        ldx #SL_FLAT
        jmp Far

; ShadTri: the next triangle that a change may have put in the light or in
; the dark. First the tops its shadow falls on: a level down and a column
; along from it, two levels and two columns, and so on. Then the walls two
; and three columns behind it, which it may shut in a pit.
        SUBROUTINE
ShadTri lda #0
        sta HM
        dec SN
        lda SN
        cmp #8
        bcc .wall
        sbc #8
        lsr
        tay
        iny                     ; how many levels down
        sty TMP
        tya
        adc SS                  ; the carry: the right-hand strip
        tax
        lda TMP
        asl
        adc TMP
        adc SK
        tay
        jmp DrawTri
.wall   tay
        lda SS
        adc WallS,y
        tax
        lda SK
        clc
        adc WallK,y
        tay
        jmp DrawTri
WallS   .byte 2, 2, 3, 3, -1, -1, -2, -2
WallK   .byte -1, 0, -2, -1, -1, 0, -2, -1

; SetTop: something has changed, or a screen has opened: the highest level,
; and where the goat is.
SetTop  lda #0
Goat    ldx #SL_GOAT            ; the goat's routine A
        jmp Far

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

; ViewNext: nothing is being drawn. What a tap of fire or SELECT asked for,
; then the cursor's cube: take it away if it has moved or blinks off, put it
; in if it should show. Leaves HN at 6 if there is a cube to draw.
        SUBROUTINE
ViewNext
        lda ACT
        cmp #4
        beq .under
        lda SN
        bne .cursor             ; not until the last change's shadows are done
        lda ACT
        beq .cursor
        cmp #2
        bne .hand
        ldx #0
        stx ACT
        lda CY                  ; a quarter turn: the same column, seen from the next corner
        eor #7
        ldx CX
        sta CX
        stx CY
        lda #4
        jsr Goat
        inc TURN
        lda TURN
        and #3
        sta TURN
        jmp ViewFlip
.hand   ldx #0
        stx ACT
        cmp #3
        bne .build
        lda CZ                  ; down, from the bottom of a hole right through?
        bne .cursor
        jsr CtCursor
        lda CT
        beq .fall
        bne .cursor
.under  jsr Under
        lda #$43                ; the strip shows that side too
        sta TD
        lda #0
        sta ACT
        beq .cursor
.build  jsr ViewBuild
        lda VMODE
        beq .cursor
        rts                     ; the sheet lights its own places
.fall   sta LIFT
        jsr Beneath
        lda TURN                ; the same place in the mirror
        and #1
        eor #1
        tax
        lda CX,x
        eor #7
        sta CX,x
        lda #7
        jsr Goat
        jmp ViewFlip
.cursor jsr CurHex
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
.show   ldx GOR                 ; the goat has done something: draw it, and what it left
        beq .blink
        dec GOR
        lda GOD-1,x
        sta GS
        lda GOOK-1,x
        sta GK
        lda #0
        sta HM
        beq .six
.blink  lda BLINK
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

; CurHex: where the cursor's cube is in the picture: VI its strip, VJ and A its top triangle.
CurHex  lda CX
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
        rts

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
        cpx #16
        bcs .no
        cpx STRIP
        beq .same
        jsr SetStrip
.same   sty g2
        sty TMP                 ; its top row, as the kernel counts: 94 - 3k
        tya
        asl
        adc TMP
        eor #$FF
        adc #95
        sta PY
        lda #SL_TILES           ; lit, unless Look finds a top in shadow
        sta TSL
        ldx STRIP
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
.no     rts
.look   tax
        lda g2                  ; is this triangle one of the goat's six?
        sec
        sbc GOK
        cmp #3
        bcs .far
        ldy STRIP
        cpy GOST
        beq .half
        dey
        cpy GOST
        bne .far
        adc #2                  ; and the carry
.half   tay
        lda HexHalf,y
        sec                     ; the pictures start at 1
        adc GOF
        sta GOH
.far    jmp Look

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
        lsr
        bcc .new
        jmp .kept
.new    lda KEPT
        beq .land
        jsr Beneath             ; the lowest cube is the one beneath's too, as that has been seen
        jsr WorldPtr
        jsr Rd4
        jsr Beneath
        lda PK
        and #$0F
        sta TB0
.land   lda g2                  ; the land: a nibble a column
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
        lda KEPT
        beq .whole
        jsr Floor
.whole  jsr WorldPtr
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

; Floor: the lowest cube of the column in PK is TB0. With none there, the
; whole column is gone: the hole goes right through.
Floor   lda TB0
        beq .hole
        lda PK
        and #$F0
        ora TB0
        sta PK
        rts
.hole   ldx #3
.z      sta PK,x
        dex
        bpl .z
        rts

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
        jsr Cell
        sta LN
        jsr LoadCol
        lda #64
        sta LN
        rts

; Ride: A = the level a cursor on the ground has here. The pick is on the
; top cube; a material is above it, or in the water.
        SUBROUTINE
Ride    jsr CtCursor
RideCt
        ldx #7
.top    lda CT,x
        bne .found
        dex
        bne .top
.found  lda TOOL
        beq .is
        lda CT,x
        beq .is                 ; a hole right through: at the very bottom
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
.out
SetTD   lda #0
        sta BLINK
        lda TD
        ldx FDOWN               ; the menu is up: it says itself what to draw
        cpx #MENU
        beq .menu
        and #1
        ora #$40
.menu   ora #2
        sta TD
        rts

; Under: the lowest cube of the cursor's column has changed. Tell the column
; beneath, unless that has never been seen: then LoadCol will ask.
Under   bit KEPT
        bpl .out2
        jsr CtCursor
        lda CT
        pha
        jsr Beneath
        jsr WorldPtr
        jsr Rd4
        pla
        sta TB0
        jsr Floor
        jsr WorldBank
        jsr Wr4
        jmp Beneath
.out2   rts

; ViewBuild: fire was tapped.
        SUBROUTINE
ViewBuild
        lda #3
        jsr Goat
        tax
        beq .free
        jmp Goat                ; the goat is there: it says what it thinks of that
.free
        jsr CtCursor
        ldx #SL_STOCK           ; can it be done? And what you have after it
        jsr Far
        tax
        beq .no
        bmi .through
        stx EDIT
        jsr CtCursor
        lda #0
        sta EDIT
        lda CZ
        bne .own
        lda #4                  ; the lowest cube belongs to the under side too: next
        sta ACT
.own    jsr SetTop
        ldx #1                  ; draw it again as it is now
        lda VMODE
        bne .flat
        jsr CurHex
        sta GK
        sta SK
        lda VI
        sta GS
        sta SS
        lda CZ                  ; and then what its shadow falls on, and the walls behind
        asl
        adc #8
        sta SN
        bpl .was
.flat   jsr Cell
        sta SS
        lda CZ
        sta SK
.was    stx SHOWN
        lda LIFT                ; Settle, but the column is in CT as it is now
        bne .set
        jsr RideCt
        sta CZ
.set    jsr SetTD
        lda #$10                ; and leave it clear to see for a moment
        sta BLINK
        lda #5
        .byte $2C
.no     lda #6
        jmp Goat
.through
        rts
