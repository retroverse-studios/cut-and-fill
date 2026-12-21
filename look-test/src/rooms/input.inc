; Input: the controls, read once a frame through Far. TMP says what the view
; must do about them, as it holds the routines: 0 nothing, 1 settle the
; cursor on the ground, 2 draw the picture again, 3 open a screen, 4 the
; cursor was lifted or let down.
        SUBROUTINE
ViewInput
        lda #0
        sta TMP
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
        beq .flip               ; from the map: the screen may be another one
.mode   lda #2
        sta TMP
        rts
.flip   lda #3
        sta TMP
        rts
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
        beq .flip
.hand   lda #1
        sta FDOWN
        lda #0
        sta FUSED
.nofire lda FDOWN
        bne .down1
        jmp .stick
.down1
        lda btn
        bmi .held
        ldx FDOWN               ; let go
        lda #0
        sta FDOWN
        cpx #MENU
        bne .shut
        jsr .strip              ; the menu goes, and the strip is drawn again
.shut   lda FUSED
        bne .done
        lda #1
        sta ACT
.done   rts
.held   lda joyNew              ; fire held
        bne .push2
        lda FDOWN               ; for a quarter of a second: the menu
        cmp #MENU
        bcs .done
        inc FDOWN
        cmp #MENU-1
        bne .done
        sta FUSED
.strip  lda TD                  ; the strip's 16 pieces again
        and #3
        ora #$40
        sta TD
        rts
.push2  sta FUSED
        ldx TOOL
        ldy ToolNext,x          ; right: the next tool
        asl
        bcs .tool
        ldy ToolLast,x          ; left: the one before
        asl
        bcc .hv
.tool   sty TOOL
        lda #$43
        ldy FDOWN
        cpy #MENU
        bne .all
        ldy TOOL                ; the menu is up: from the place further right of the two that change
        lda ToolAt,x
        cmp ToolAt,y
        bcs .at
        lda ToolAt,y
.at     cmp TD                  ; or more, if more is still to be drawn
        bcs .all
        lda TD
        ora #3
.all    sta TD
        lda #MENU
        sta FDOWN
        lda #0                  ; nothing dug lately
        sta PK
        sta lp
        lda #>STOCK
        sta lp+1
        ldx #RAM_KEPT
        jsr Wr4
        jmp .settle
.hv     tay                     ; bit 7: down
        lda #$80                ; the menu goes: the strip shows the level
        sta FDOWN
        jsr .strip
        tya
        bpl .up
        lda CZ                  ; down
        bne .down
        lda #3                  ; from the bottom: through, if there is a hole
        sta ACT
        rts
.down   dec CZ
        jmp .lift
.up     lda CZ
        cmp #7
        bcs .top
        inc CZ
.lift   lda #4
        sta TMP
.top    rts
.settle lda #1
        sta TMP
        rts

.stick  lda joy
        bne .push
        lda #1
        sta RPT
        rts
.push   lda joyNew
        bne .first
        dec RPT
        beq .again
        rts
.again  lda #6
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
.rest   jmp .settle
.edge   txa                     ; off the screen: which way that is depends on the corner
        asl
        asl
        ora TURN
        tax
.screen lda SX                  ; the world goes on round every edge
        clc
        adc StepX,x
        and #7
        sta SX
        lda SY
        clc
        adc StepY,x
        and #7
        sta SY
        lda VMODE
        cmp #2
        bne .walk
        lda #2
        sta TD
        lda #0
        sta BLINK
        rts
.walk   sty g2
        jsr GoatNear            ; carry: the goat comes too
        php
        ldy g2
        lda CX,y
        eor #7
        sta CX,y
        lda #0
        sta LIFT
        plp
        bcc .alone
        jsr GoatGoes
.alone  jmp .flip

;             turn 0  1  2  3
StepX   .byte      1, 0,-1, 0           ; +x
        .byte     -1, 0, 1, 0           ; -x
        .byte      0, 1, 0,-1           ; +y
        .byte      0,-1, 0, 1           ; -y
StepY   .byte      0,-1, 0, 1
        .byte      0, 1, 0,-1
        .byte      1, 0,-1, 0
        .byte     -1, 0, 1, 0

; What comes after each tool, and before it: 0 the pick, then what can be carried. Not grass, nor water.
ToolNext .byte 2, 0, 3, 4, 5, 6, 8, 0, 0
ToolLast .byte 8, 0, 0, 2, 3, 4, 5, 0, 6
; Its place in the menu: TD for the pieces up to there, and the text.
ToolAt  .byte $0B, 0, $13, $1B, $23, $2B, $33, 0, $3B

; GoatNear: does it come over the edge with you? Carry set if it follows you, stands
; beside you or where you are, and your ground is no more than a level from its own.
        SUBROUTINE
GoatNear
        bit GOK
        bmi .no
        lda GOM
        and #$20
        beq .no
        lda LIFT
        bne .no
        lda GOP
        and #7
        sec
        sbc CX
        bpl .x
        eor #$FF
        clc
        adc #1
.x      sta g1
        lda GOP
        lsr
        lsr
        lsr
        lsr
        sec
        sbc CY
        bpl .y
        eor #$FF
        clc
        adc #1
.y      clc
        adc g1
        cmp #2
        bcs .no
        lda CZ                  ; the pick is in the top cube, a material above it
        ldx TOOL
        bne .z
        adc #1                  ; the carry is clear
.z      sec
        sbc GOZ
        clc
        adc #1
        cmp #3
        bcs .no
        sec
        rts
.no     clc
        rts

; GoatGoes: it is on its way to the screen SX, SY, where the cursor comes in at CX, CY.
GoatGoes
        lda GOS
        sta GOD
        lda GOP
        sta GOOK
        lda GOS
        and #$80
        sta GOS
        lda SY
        asl
        asl
        asl
        ora SX
        ora GOS
        sta GOS
        lda CY
        asl
        asl
        asl
        asl
        ora CX
        sta GOP
        lda GOM
        and #$E0
        ora #7
        sta GOM
        lda #0
        sta GOF
        sta GOR
        sta GOT
        lda #$80
        sta GOK
        rts
