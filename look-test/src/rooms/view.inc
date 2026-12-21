; View: a screen of the world, 8 by 8 columns of 8 cubes, from above a corner.
; The stick moves the cursor along the two edges of the ground, and off an
; edge to the next screen. Fire puts a cube of the material shown, or takes
; one away with the pick. Fire held: left and right choose, up and down lift
; the cursor. SELECT turns the view, and held for a third of a second goes on
; to the next way of looking: the cubes, the sheet, the world map. RESET
; makes the land new again.

V_TRI_TICKS     = 17            ; one triangle: 14.6 at most, on a screen with something at the top level, and the calls round it
V_LAST_TICKS    = 40            ; the last column, and the cursor put on the ground
V_LAND_TICKS    = 21            ; and of one that is still as it was made: 19.0
V_NEXT_TICKS    = 6             ; deciding what the cursor's cube does next
V_ACT_TICKS     = 44            ; a cube put or taken
V_WIPE_TICKS    = 22            ; a quarter of the picture wiped: 20.4
V_COL_TICKS     = 14            ; one column opened out: 12.2
V_FLAT_TICKS    = 46            ; one unit of the sheet, its column opened out first: 44 at most
V_MAP_TICKS     = 37            ; one row of one screen of the map: 35.1
SEL_HOLD        = 20            ; frames that make a hold
FLAT_UNITS      = 96
FIRST_K         = 7             ; the triangles of a strip that are on the picture
LAST_K          = 30

        SUBROUTINE
ViewInit                        ; Seed has set the cursor's place and the rest
        lda #BLUE
        sta COLUBK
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
        lda #3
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
        bne .units
        lda #2
        ldx #SL_FLAT
        jsr Far
        lda TMP
        beq .same
        jsr Redraw
.same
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
.idle   lda SN                  ; the shadows under a cube just put or taken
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
.rest   lda TD
        beq .out
        TIME_LEFT TEXT_TICKS+4
        bcc .out
        lda #0
        ldx #SL_FLAT
        jsr Far
        jmp .idle
.out    rts

; ViewFlat: the work of the sheet and the map. Comes back for more while
; there is time.
        SUBROUTINE
ViewFlat
        lda VMODE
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
        beq .text
.put    lda #0
        sta HM
        sta SHOWN
        beq .three
.off    tax
        lda BLINK
        and #$10
        bne .text
        stx SS
        lda CZ
        sta SK
        lda #1
        sta SHOWN
        sta HM
.three  lda #3
        sta HN
.again  jmp ViewFlat
.text   lda TD
        beq .out
        TIME_LEFT TEXT_TICKS+4
        bcc .out
        lda #0
        ldx #SL_FLAT
        jsr Far
        jmp ViewFlat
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
        beq .text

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

; ShadTri: the next triangle of the tops that a change may put in the sun or
; in the shade: a level down and a column along from it, two levels and two
; columns, and so on.
        SUBROUTINE
ShadTri lda #0
        sta HM
        dec SN
        lda SN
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

; ViewNext: nothing is being drawn. What a tap of fire or SELECT asked for,
; then the cursor's cube: take it away if it has moved or blinks off, put it
; in if it should show. Leaves HN at 6 if there is a cube to draw.
        SUBROUTINE
ViewNext
        lda SN
        bne .cursor             ; not until the last change's shadows are done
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
        lda VMODE
        beq .cursor
        rts                     ; the sheet lights its own places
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
        cpx #16
        bcs .no
        cpx STRIP
        beq .same
        jsr SetStrip
.same   sty TMP                 ; its top row, as the kernel counts: 101 - 3k
        tya
        asl
        adc TMP
        eor #$FF
        adc #102
        sta PY
        lda INKOR               ; which set of faces: one ink, or two by whether the
        bne .one                ; triangle's top row is a green one or an orange one
        tya
        and #1
        clc
        adc #SL_TILES+2
        sta TSL
        adc #2
        bne .sets
.one    lda #SL_TILES
        sta TSL
        lda #SL_TILES+1
.sets   sta TSHD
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
        ldx #1                  ; draw it again as it is now
        lda VMODE
        bne .flat
        lda CX
        clc
        adc #7
        sec
        sbc CY
        sta GS
        sta SS
        lda #7
        sec
        sbc CZ
        asl
        adc CX
        adc CY
        sta GK
        sta SK
        lda CZ                  ; and then the tops its shadow falls on
        asl
        sta SN
        bpl .was
.flat   jsr Cell
        sta SS
        lda CZ
        sta SK
.was    stx SHOWN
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
        lda btn                 ; SELECT: a tap turns, a hold is the next way of looking
        and #2
        beq .let
        lda SELN
        cmp #SEL_HOLD+1
        bcs .nosel
        inc SELN
        cmp #SEL_HOLD
        bne .nosel
        inc VMODE
        lda VMODE
        cmp #3
        bcc .mode
        lda #0
        sta VMODE
        jmp ViewFlip            ; from the map: the screen may be another one
.mode   jmp Redraw
.let    lda SELN
        beq .nosel
        ldx #0
        stx SELN
        cmp #SEL_HOLD+1
        bcs .nosel
        lda VMODE
        cmp #2
        beq .nosel
        lda #2
        sta ACT
.nosel  lda btnNew
        bpl .nofire
        lda VMODE
        cmp #2
        bne .hand
        lda #0                  ; the map: go there
        sta VMODE
        jmp ViewFlip
.hand   lda #1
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
.move   lda VMODE
        cmp #2
        bne .step
        txa                     ; the map: a screen at a time, north at the top
        asl
        asl
        tax
        bpl .screen
.step   txa                     ; one step at a time: 0 +x, 1 -x, 2 +y, 3 -y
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
        ldx FS                  ; on the sheet the cuts are through another place now
        cpx #65
        bcc .rest
        ldx #64
        stx FS
.rest
        jmp Settle
.edge   txa                     ; off the screen: which way that is depends on the corner
        asl
        asl
        ora TURN
        tax
.screen lda SX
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
        lda VMODE
        cmp #2
        bne .walk
        lda #2
        sta TD
        lda #0
        sta BLINK
        rts
.walk   lda CX,y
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

