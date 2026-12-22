; The game. Low tide: the stick moves the cursor, fire does what the tool in
; hand does. Fire held: left and right choose the tool, up and down turn the
; view, as SELECT does. RESET starts again.

TRI_TICKS       = 19            ; one triangle: 15.2 with the goat in it, and what calls it
LOGIC_TICKS     = 20            ; one step of anything else
CLR_TICKS       = 47            ; a page of the land's bank wiped

        SUBROUTINE
TideInit
        ldx #ZPEND-CLRFROM-1
        lda #0
.z      sta CLRFROM,x
        dex
        bpl .z
        lda #P_LOAD
        sta PH
        lda #12
        sta FS
        lda #$33                ; in the middle of the grass
        sta CUR
        lda #$22
        sta GC
        lda frame
        ora #1
        sta RND
        rts

        SUBROUTINE
TideWork
        cmp #0
        bne Units
        lda #1
        jsr Far
        jsr Ticks
Units   lda TD
        beq .notext
        TIME_LEFT TEXT_TICKS+8
        bcc .out
        lda #0
        jsr Far
        jmp Units
.notext TIME_LEFT TRI_TICKS
        bcc .out
        lda HN
        ora QN
        beq .full
        jsr HexTri
        jmp Units
.full   lda FS
        cmp #12
        bcs .logic
        sta TS
        lda FK
        sta TK
        lda #0
        sta FORCE
        jsr Tri
        inc FK
        lda FK
        cmp #LAST_K+1
        bcc Units
        lda #FIRST_K
        sta FK
        inc FS
        bne Units
.logic  TIME_LEFT LOGIC_TICKS
        bcc .out
        jsr Logic
        bcs Units
.out    rts

; Redraw: the whole picture again. Only what has changed is put.
Redraw  lda #0
        sta FS
        lda #FIRST_K
        sta FK
        rts

; ---------------------------------------------------------------- drawing
        SUBROUTINE
HexTri  lda HN
        bne .on
        dec QN
        ldx QN
        lda QS,x
        sta HS
        lda QK,x
        sta HK
        lda #6
        sta HN
        sta FORCE
.on     dec HN
        ldx HN
        lda HexK,x
        clc
        adc HK
        sta TK
        cpx #3                  ; the last three are in the strip to the right
        lda HS
        adc #0
        sta TS
Tri     ldx TS
        cpx #12
        bcs .off
        lda TK
        cmp #FIRST_K
        bcc .off
        cmp #LAST_K+1
        bcs .off
        adc Mul20,x
        sec
        sbc #FIRST_K
        sta OIX
        lda TK                  ; the column seen at the top level: X = (k + s - 5) / 2, 16 more to keep it above 0
        clc
        adc TS
        adc #27
        lsr
        sta g1
        ror ORI                 ; the half left over: which way it lies
        lda TK                  ; Y = k - X
        sec
        sbc g1
        asl
        asl
        asl
        asl
        clc
        adc g1
        sec
        sbc #16
        tax
        jsr Look
        bcs .draw
        lda FORCE
        bne .draw
.off    rts
.draw   lda #0
        sta OV
        sta GOV
        lda SHOWN
        beq .nocur
        lda KS
        ldy KK
        jsr InHex
        bcc .nocur
        lda KT
        bpl .top
        and #$7F
        clc
        adc HexHalf,x
        bne .cur
.top    ldy g2                  ; only the top: lit, or dark
        bne .nocur
        tay
        beq .cur
        lda #FULL
        cpx #3
        bcc .cur
        lda #FULL+1
.cur    sta TID
        inc OV
.nocur  lda GON
        beq .put
        lda GS
        ldy GK
        jsr InHex
        bcc .put
        lda GH                  ; is it nearer than what is there?
        asl
        asl
        adc #7
        sec
        sbc g2
        cmp DEP
        bcc .put
        beq .put
        ldy GP
        lda Mul42,y
        clc
        adc Mul7H,x
        sta GOX
        lda #$80
        sta GOV
        inc OV
.put    lda OV
        beq .plain
        jsr Forget
.plain  jmp TilePut

; InHex: is the triangle in the cube at strip A, triangle Y? Carry set, and X which of its six, g2 how far down.
        SUBROUTINE
InHex   sta g1
        sty g2
        lda TK
        sec
        sbc g2
        cmp #3
        bcs .no
        sta g2
        lda TS
        sec
        sbc g1
        cmp #2
        bcs .no
        tax
        lda g2
        cpx #0
        beq .l
        adc #2                  ; and the carry
.l      tax
        sec
        rts
.no     clc
        rts

; HexOf: g1, g2 = the strip and the top triangle of the cube at column X, level A.
HexOf   asl
        eor #$FF
        sec
        adc #8
        sta g2                  ; 8 - 2z
        txa
        lsr
        lsr
        lsr
        lsr
        sta gy
        clc
        adc g2
        sta g2
        txa
        and #7
        pha
        clc
        adc g2
        sta g2
        pla
        sec
        sbc gy
        clc
        adc #5
        sta g1
        rts

; Push: the cube at g1, g2 is to be drawn again.
Push    ldx QN
        lda g1
        sta QS,x
        lda g2
        sta QK,x
        inc QN
        rts

HexK    .byte 0, 1, 2, 0, 1, 2
HexHalf .byte 0, 2, 3, 1, 4, 5
Mul20   .byte 0, 20, 40, 60, 80, 100, 120, 140, 160, 180, 200, 220
Mul42   .byte 0, 42, 84, 126, 168, 210
Mul7H   .byte 0, 7, 14, 21, 28, 35

; ---------------------------------------------------------------- what happens
P_PLAY  = 0
P_FLOOD = 1
P_WAIT  = 2
P_EBB   = 3
P_GROW  = 4
P_COUNT = 5
P_SEE   = 6
P_OVER  = 7
P_LOAD  = 8
P_TURN  = 9
P_IN    = 10
; Logic: one step of whatever is going on. Carry set if there may be more to do now.
Logic   ldx PH
        lda LogHi,x
        pha
        lda LogLo,x
        pha
        rts
LogLo   .byte <(Play-1), <(Flood-1), <(Wait-1), <(Ebb-1), <(Grow-1), <(Count-1), <(See-1), <(Over-1), <(Load-1), <(Turn-1), <(In-1)
LogHi   .byte >(Play-1), >(Flood-1), >(Wait-1), >(Ebb-1), >(Grow-1), >(Count-1), >(See-1), >(Over-1), >(Load-1), >(Turn-1), >(In-1)

; Next: on to the next column. After the last, phase A, from the first; carry set either way.
        SUBROUTINE
Next    inc CI
        ldy CI
        pha
        tya
        and #7
        cmp #6
        bne .ok
        tya
        adc #9                  ; and the carry
        sta CI
.ok     pla
        ldy CI
        cpy #$60
        bcc .more
        sta PH
        ldy #0
        sty CI
        rts                     ; carry set, Y 0: that was the last
.more   sec
        ldy #1
        rts

; Low tide.
        SUBROUTINE
Play    lda ACT
        beq .idle
        lda SHOWN
        bne .hide
        lda ACT
        ldx #0
        stx ACT
        cmp #2
        bne .fire
        lda #P_TURN
        sta PH
.more   sec
        rts
.fire   jmp Fire
.idle   lda BLINK
        and #$10
        bne .off
        lda STALE
        beq .on
        lda SHOWN
        bne .hide
.on     lda SHOWN
        bne .goat
        sta STALE
        inc SHOWN
        jmp ShowCur
.off    lda SHOWN
        beq .goat
.hide   lda #0
        sta SHOWN
        lda KS
        sta g1
        lda KK
        sta g2
        jsr Push
        sec
        rts
.goat   jmp Goat

; ShowCur: work out how the cursor is to be drawn, and have it drawn.
        SUBROUTINE
ShowCur ldx CUR
        jsr RdHT
        ldy TOOL
        beq .top
        cpy #3
        beq .top
        cmp #TOP
        beq .top
        ldy TOOL                ; the cube that fire would put there
        ldx CubeOf-1,y
        stx KT
        ldx CUR
        jmp .is
.top    sta g1
        ldy #1
        cmp #0
        beq .lit                ; a hole: its floor, lit
        jsr RdFL
        lsr
        bcs .dark
        jsr TopStone
        beq .light
.dark   ldy #0
        beq .k
.light  ldy #1
.k      sty KT
        lda g1
        sec
        sbc #1
        jmp .is
.lit    sty KT
.is     jsr HexOf
        lda g1
        sta KS
        lda g2
        sta KK
        jsr Push
        sec
        rts
CubeOf  .byte $80+1, $80+13

; TopStone: not 0 if the top cube of column X, whose height is g1, is stone.
TopStone
        jsr RdST
        ldy g1
        and Bit-1,y
        rts

; Fire: what the tool does.
        SUBROUTINE
Fire    ldy TOOL
        cpy #3
        bne .cube
        jmp .sea
.cube   ldx CUR
        cpx GC                  ; not under the goat
        beq .no1
        jsr RdHT
        sta g1
        ldy TOOL
        bne .put
        cmp #0
        bne .has
.no1    jmp .no
.has    jsr TopStone
        beq .e
        ldy g1                  ; stone: that cube is gone
        lda Bit-1,y
        eor #$FF
        sta g2
        jsr RdST
        and g2
        jsr WrST
        ldy #1
        bne .take
.e      ldy #0
.take   lda HAVE,y
        cmp #$99
        bcs .most
        sed
        adc #1
        cld
        sta HAVE,y
.most   lda g1
        sec
        sbc #1
        pha
        jsr Height
        pla
        jmp .draw
.put    cmp #TOP
        beq .no
        lda HAVE-1,y
        beq .no
        sed
        sec
        sbc #1
        cld
        sta HAVE-1,y
        dey
        beq .low
        ldy g1
        lda Bit,y
        sta g2
        jsr RdST
        ora g2
        jsr WrST
.low    lda g1
        clc
        adc #1
        jsr Height
        lda g1
.draw   ldx CUR                 ; the cube at level A has come or gone
        jsr HexOf
        jsr Push
        lda #3
        sta TD
        lda #$10                ; and clear to see for a moment
        sta BLINK
        ldx #$0C
        lda #6
        bne .beep
.no     ldx #$1C
        lda #12
.beep   jsr Beep
        sec
        rts
.sea    lda #2
        sta LEV
        lda #1
        sta MSG
        lda #3
        sta TD
        lda #P_FLOOD
        sta PH
        sec
        rts

; Height: column X is A cubes high now, and bare.
Height  jsr WrHT
        jsr WrEH
        jsr RdFL
        lsr
        bcc .bare
        asl
        jsr WrFL
        sed
        lda GREEN
        sec
        sbc #1
        cld
        sta GREEN
.bare   rts

Beep    stx AUDF0
        sta SND
        lda #4
        sta AUDC0
        lda #6
        sta AUDV0
        rts

; The sea comes in to LEV, a column at a time, over and over until nothing changes.
        SUBROUTINE
Flood   ldx CI
        jsr RdFL
        sta g1
        and #2
        beq .dry
        jsr RdEH
        cmp LEV
        beq .next
        bne .wet
.dry    jsr RdHT
        cmp LEV
        bcs .next
        lda g1
        and #4
        bne .wet
        jsr Near
        and #2
        beq .next
.wet    lda g1
        ora #2
        jsr WrFL
        lda LEV
        jsr WrEH
        inc CHG
.next   lda #P_FLOOD
        jsr Next
        tya
        bne .out
        lda CHG
        sty CHG
        bne .out
        lda #P_WAIT
        sta PH
        ldx #40
        lda TIDE                ; longer at the top
        cmp LEV
        bcs .w
        ldx #110
.w      stx W
        ldx GC                  ; is the goat in it?
        jsr RdFL
        and #2
        beq .safe
        lda GON
        beq .safe
        dec GON
        inc LOST
        ldx #$1F
        lda #40
        jsr Beep
.safe   jsr Redraw
.out    sec
        rts

Wait    lda W
        beq .up
        jmp Goat
.up     ldx #P_FLOOD
        lda TIDE
        cmp LEV
        bcc .top
        inc LEV
        bne .ph
.top    ldx #P_EBB
.ph     stx PH
        sec
        rts

; The sea goes out. It leaves its bed filled and what it covered bare, and takes the top off bare earth it was level with.
        SUBROUTINE
Ebb     ldx CI
        jsr RdFL
        sta g2
        and #2
        beq .dry
        lda g2
        and #$FE
        jsr WrFL
        jsr RdHT
        cmp #1
        bcs .next
        lda #1
        jsr WrHT
        jmp .next
.dry    jsr RdHT
        sta g1
        cmp LEV
        bne .next
        lda g2
        lsr
        bcs .next
        jsr TopStone
        bne .next
        lda g2
        and #4
        bne .wash
        jsr Near
        and #2
        beq .next
.wash   lda g1
        sec
        sbc #1
        jsr WrHT
.next   lda #P_GROW
        jsr Next
        rts

; Grass spreads a column, over dry earth.
        SUBROUTINE
Grow    lda #0
        sta GREEN
        ldx CI
        jsr RdFL
        sta g2
        and #3
        bne .next
        jsr RdHT
        sta g1
        cmp #0
        beq .next
        jsr TopStone
        bne .next
        jsr Near
        lsr
        bcc .next
        lda g2
        ora #8
        jsr WrFL
.next   lda #P_COUNT
        jsr Next
        rts

; The land as it is now, dry, and its green squares counted.
        SUBROUTINE
Count   ldx CI
        jsr RdFL
        cmp #8
        bcc .old
        ora #1
.old    and #5
        jsr WrFL
        lsr
        bcc .bare
        sed
        lda GREEN
        adc #0                  ; and the carry
        cld
        sta GREEN
.bare   jsr RdHT
        jsr WrEH
        lda #P_SEE
        jsr Next
        tya
        bne .out
        lda #20
        sta W
        ldx GC
        jsr RdHT
        jsr GoatAt
        jsr GoatDraw            ; what is under it may look as it did
        jsr Redraw
.out    sec
        rts

; GoatAt: the goat is on column X now, A cubes high.
GoatAt  stx GC
        sta GH
        jsr HexOf
        lda g1
        sta GS
        lda g2
        sta GK
        rts

; And what that means.
        SUBROUTINE
See     lda W
        beq .now
        clc
        rts
.now    ldx #5
        lda LOST
        bne .over
        dex
        lda GREEN
        cmp #NEED
        bcc .over
        dex
        lda TIDE
        cmp #TIDES
        bcs .over
        ldy #P_PLAY
        ldx #2
        lda TIDE                ; before the first there is nothing to say
        bne .say
        tax
        inc GON
        lda GC                  ; the goat comes on
        jsr GoatDraw
        ldx #0
        ldy #P_PLAY
.say    inc TIDE
        bne .set
.over   ldy #P_OVER
.set    sty PH
        stx MSG
        lda #3
        sta TD
        ldx #$08
        lda #20
        jsr Beep
        sec
        rts
GoatDraw
        lda GS
        sta g1
        lda GK
        sta g2
        jmp Push

Over    clc
        rts

; The land as it is made.
        SUBROUTINE
Load    lda W                   ; first its bank wiped, a page at a time
        cmp #4
        bcs .cells
        TIME_LEFT CLR_TICKS
        bcs .wipe
        rts
.wipe   ldx W
        jsr ClrLand
        inc W
        clc
        rts
.cells  jmp LoadCell

        SUBROUTINE
LoadCell
        ldy CHG
        lda LandTab,y
        sta g2
        and #7
        sta g1
        ldx CI
        jsr WrHT
        lda g2
        and #$10
        beq .soft
        ldy g1
        lda Bit,y
        sec
        sbc #1
        jsr WrST
.soft   lda g2
        and #8
        lsr
        lsr
        lsr
        sta g2
        txa
        and #7
        cmp #5
        beq .edge
        cpx #$50
        bcc .in
.edge   lda g2
        ora #4
        sta g2
.in     lda g2
        jsr WrFL
        inc CHG
        lda #P_COUNT
        jsr Next
        tya
        bne .out
        sty CHG
        sty GREEN
.out    sec
        rts

; A quarter turn: column X, Y goes to 5 - Y, X.
        SUBROUTINE
Turned  txa                     ; Y = where column X goes
        lsr
        lsr
        lsr
        lsr
        eor #$FF
        sec
        adc #5
        sta g1
        txa
        and #7
        asl
        asl
        asl
        asl
        ora g1
        tay
        rts
Turn    ldx CI
        jsr Turned
        jsr TurnOut
        lda #P_IN
        jmp Next
In      ldx CI
        jsr TurnIn
        lda #P_PLAY
        jsr Next
        tya
        bne .out
        ldx CUR
        jsr Turned
        sty CUR
        ldx GC
        jsr Turned
        tya
        tax
        lda GH
        jsr GoatAt
        jsr GoatDraw            ; what is under it may look as it did
        jsr Redraw
.out    sec
        rts

; ---------------------------------------------------------------- the goat
; It takes a step to a column beside it, one cube up or down at most, never
; into a hole nor the sea. On grass, it stays on grass. While the sea comes in it goes up if it can, and not down.
        SUBROUTINE
Goat    lda GON
        beq .none
        lda GT
        beq .turn
.none   clc
        rts
.turn   lda RND
        bne .some
        lda #$5A                ; 0 would stay 0
.some   lsr
        bcc .r
        eor #$B8
.r      sta RND
        ldx #8
        lda PH
        bne .rise
        lda RND
        and #15
        adc #24
        tax
        stx GT
        lda RND
        and #$30
        beq .graze
        jsr .way
        bcc .stay
        lda LV                  ; 0, 1 or 2: a cube down, level, or up
        cmp #3
        bcs .stay
        ldx TS                  ; and off the grass only if it is not on any
        jsr RdFL
        lsr
        bcs .go
        ldx GC
        jsr RdFL
        lsr
        bcs .stay
        bcc .go
.rise   stx GT
        lda #4                  ; each way in turn: up?
        sta TID
.up     jsr .way
        bcc .n
        lda LV
        cmp #2
        beq .go
.n      inc RND
        dec TID
        bne .up
        jsr .way                ; or level
        bcc .stay
        lda LV
        cmp #1
        beq .go
.stay   ldx #0
        beq .pose
.graze  ldx #2
.pose   stx g1
        ldx GP
        lda Side,x
        clc
        adc g1
        cmp GP
        beq .same
        sta GP
        jsr GoatDraw
.same   sec
        rts
.go     jsr GoatDraw            ; off the old place
        ldx TS
        jsr RdHT
        jsr GoatAt
        jsr GoatDraw
        ldy GP                  ; the legs, and which way it faces
        ldx TK
        lda Face,x
        cpy #1
        beq .st
        cpy #4
        beq .st
        clc
        adc #1
.st     sta GP
        sec
        rts
; .way: carry set if the goat may be on the column that way (RND). TS is the column, LV how much higher, plus 1.
.way    lda RND
        and #3
        sta TK
        tax
        lda GC
        clc
        adc Ways,x
        tax
        stx TS
        jsr RdFL
        and #2
        bne .no
        jsr RdHT
        cmp #0
        beq .no
        sec
        sbc GH
        clc
        adc #1
        sta LV
        sec
        rts
.no     clc
        rts
Ways    .byte 1, -1, 16, -16
Face    .byte 0, 3, 3, 0
Side    .byte 0, 0, 0, 3, 3, 3

; ---------------------------------------------------------------- once a frame
        SUBROUTINE
Ticks   inc BLINK
        lda PH
        cmp #P_LOAD             ; W counts pages then
        beq .w
        lda W
        beq .w
        dec W
.w      lda GT
        beq .g
        dec GT
.g      lda SND
        beq .quiet
        dec SND
        bne .sea
.quiet  lda #0
        sta AUDV0
.sea    ldy #0                  ; the sea is heard while it is in
        lda PH
        beq .v
        cmp #P_EBB
        bcs .v
        lda #8
        sta AUDC1
        lda BLINK
        lsr
        lsr
        and #7
        clc
        adc #12
        sta AUDF1
        ldy #4
.v      sty AUDV1
        ldx #0                  ; the picture: solid, or steady
        lda SWCHB
        and #$40
        bne .st
        inx
.st     stx flicker
        rts

