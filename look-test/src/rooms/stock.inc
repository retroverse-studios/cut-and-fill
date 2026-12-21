; Stock: what you have, and what a tap of fire does. Called through Far with the
; cursor's column in CT. Comes back with A = what to make of the cube there, plus 1,
; as EDIT has it; or 0, it cannot be done; or $80, there is nothing to do here, as
; the tap goes through the world.
; What you dig is yours, and what you build with is spent. Grass that is cut
; becomes dirt, and what you get is hay. Water cannot be picked up.
        SUBROUTINE
StockWork
        ldx CZ
        ldy CT,x                ; what is there
        lda TOOL
        beq .pick
        cpy #AIR
        beq .put
        cpy #WATER
        bne .no
.put    tax
        jsr StockGet
        beq .no                 ; none left
        sed
        sec
        sbc #1
        cld
        jsr .keep
        ldx TOOL
        inx
        txa
        rts
.no     lda #0
        rts

.pick   cpy #WATER
        beq .no
        cpy #AIR
        bne .dig
        txa
        bne .no
        lda #3                  ; nothing there at the very bottom: through it
        sta ACT
        lda #$80
        rts
.dig    lda #AIR+1
        cpy #GRASS
        bne .take
        ldy #HAY
        lda #DIRT+1
.take   sta TB0                 ; what to leave
        sty TB0+1               ; and what you get
        tya
        tax
        jsr StockGet
        cmp #$99
        bcs .full               ; the count stops there
        sed
        adc #1
        cld
.full   jsr .keep
        lda TB0+1
        ldy #0                  ; and the line of text says so for a while
        sty lp
        ldy #>STOCK
        sty lp+1
        jsr .put4
        lda TB0
        rts
.keep   ldx #>STOCK             ; A is how many there are now
        stx lp+1
.put4   sta PK
        lda TD
        ora #1
        sta TD
        ldx #RAM_KEPT
        jmp Wr4

; StockGet: A = how many there are of material X.
StockGet
        txa
        asl
        asl
        sta lp
        lda #>STOCK
        sta lp+1
        ldx #RAM_KEPT
        jsr Rd4
        lda PK
        rts
