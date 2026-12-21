; Cut & Fill, the look test: a world of cubes seen from above one corner,
; on the lab kit's picture of 96 by 80 dots, drawn by the console's own 6507.
; It is here to be looked at: does it read as land made of cubes, and is it
; good to build with? ../kit/KIT.md explains the kit, tools/blocks.py the view.

        processor 6502

SLICES          = 16            ; 32K. Each slice is 2K; the last is the kit's fixed slice
SL_MENU         = 0             ; room 0, where the kit starts: here, the room that clears the world
SL_VIEW         = 1             ; the room that shows a screen of cubes
SL_LAND         = 2             ; the land as it is made
SL_TILES        = 3             ; the pictures of the cubes' faces, lit, and with tops in shadow
SL_FLAT         = 5             ; the flat views and the text
SL_MAP          = 6             ; the world map
SL_INPUT        = 7             ; the controls
SL_GOAT         = 8             ; what the goat does
SL_GOATS        = 9             ; its pictures: all its dots, then the edge round it, then the goat
SL_STRIP        = 12            ; the side view above the picture, and the menu
SL_STOCK        = 13            ; what you have, and what fire does to it

KIT_NO_MULTIPLY     = 1         ; parts of the kit this cartridge does not use
KIT_NO_CELLS        = 1
KIT_NO_HELP         = 1
KIT_NO_DOTS         = 1
KIT_KEEP_SELECT     = 1         ; SELECT turns the view

        include "kit_defs.inc"

ROOM_SEED       = 0
ROOM_VIEW       = 1
RAM_WORK        = 1             ; the screen shown, opened out for drawing
RAM_WORLD       = 2             ; the world, 2 to 17: 4 screens a bank
RAM_KEPT        = 18            ; which screens have been made
RAM_CUT         = 19            ; the strip above the picture: the upper side, and in the next bank the under side
SOL             = $F100         ; in RAM_WORK: a byte a column, a bit a cube, 16 columns to a row
TYP             = $F200         ; and a byte a cube: its material
WOFFS           = $400          ; add to write

AIR             = 0             ; the materials, as tools/blocks.py numbers them
GRASS           = 1
DIRT            = 2
STONE           = 3
WOOD            = 4
LEAF            = 5
HAY             = 6
WATER           = 7
SAND            = 8
SKY             = 240           ; the first of the five empty rows in the tables of faces
TEXT_ROW        = 74
STOCK           = $F100         ; in RAM_KEPT: how many you have, in decimal, 4 bytes a material. The first is what was dug last
MENU            = 16            ; FDOWN: fire has been held this long, and the menu is up. $80: up or down shut it
FLOOR           = STONE         ; what the lowest cube is until it is changed
INK_OVER        = $CC           ; the one colour: green on the upper side,
INK_UNDER       = $2C           ; gold on the under side, white with TV type at black and white
INK_BW          = $0E
PLAN_ROW        = 4             ; where the plan and the map start in the picture

        org ROOMZP
; used by the routines in the fixed slice
lp      ds 2                    ; four bytes in cartridge RAM, or one of the land
CT      ds 8                    ; a column: a material a cube, lowest first
HM2     = CT + 9                ; the strip's: which side it is drawing. This is tpL+1, set again for each strip of cubes
PK      = CT + 4                ; a column packed, two cubes a byte: LoadCol unpacks it upwards in place
tpL     ds 2                    ; the faces' pictures, for this strip's place in a byte
tpR     ds 2
ca      ds 2                    ; the picture's two columns of bytes under this strip: read, write
cawr    ds 2
cb      ds 2
cbwr    ds 2
TB0     ds 5                    ; a half face on its way to the picture
TB1     ds 5
ORI     ds 1                    ; 0: the triangle is tall at its right side. 5: at its left
MSK     ds 1                    ; its mask
PY      ds 1                    ; its top row, as the kernel counts
HF      ds 1                    ; which half of which face
TMP     ds 1
TSL     ds 1                    ; the slice with the set of faces to use
INK     ds 1                    ; the colour of the picture
SHAREDZP_END
; The goat. These lie over the kit's multiply, which this cartridge leaves out.
GOP     = pSL                   ; its place on its screen: row x 16 + column, as seen from corner TURN
GOZ     = pSL+1                 ; its level
GOS     = pSL+2                 ; its screen, 0 to 63. Bit 7: it is drawn dark
GOM     = pSL+3                 ; what it is at, and which way it goes: see rooms/goat.inc
GOD     = pSL+4                 ; the strip to draw again after a move
GOST    = GOD+1                 ; and the one it is in now
GOOK    = pSL+6                 ; the top triangle, the same
GOK     = GOOK+1                ; $80: it is not on this screen
GOF     = mb                    ; its picture: 30 bytes each
GOT     = t0                    ; frames until its next turn
        include "rooms/view_zp.inc"
VIEWZP_END
        IF VIEWZP_END > $EE
            ECHO "the variables leave under 18 bytes for the stack", VIEWZP_END
            ERR
        ENDIF
        ECHO "zero page:", [$EE - VIEWZP_END]d, "bytes free"
ZPEND   = VIEWZP_END

; MIX: five rows of the goat, from the pages of the slice this is in, on to
; the half face at TB0 and TB1. It fits in what a page of pictures leaves free.
        MAC MIX
        ldy GOH
        ldx #0
.l      lda TB0,x
        {1} (tpL),y
        sta TB0,x
        lda TB1,x
        {1} (tpR),y
        sta TB1,x
        iny
        inx
        cpx #5
        bne .l
        rts
        ENDM

        seg code

        org SL_MENU * $800
        rorg $F000
        include "rooms/seed.inc"

        org SL_VIEW * $800
        rorg $F000
        include "rooms/view.inc"
        include "kinds.inc"
        ECHO "slice 1, the view:", [$F800 - *]d, "bytes free"

        org SL_LAND * $800
        rorg $F000
        include "land.inc"

        org [SL_TILES + 0] * $800
        rorg $F000
        include "tiles0.inc"

        org [SL_TILES + 1] * $800
        rorg $F000
        include "tiles1.inc"

        org SL_FLAT * $800
        rorg $F000
        include "rooms/flat.inc"
        include "flat.inc"
        ECHO "slice 5, the flat views:", [$F800 - *]d, "bytes free"

        org SL_MAP * $800
        rorg $F000
        include "rooms/map.inc"
        include "kindtop.inc"
        ECHO "slice 6, the map:", [$F800 - *]d, "bytes free"

        org SL_INPUT * $800
        rorg $F000
        include "rooms/input.inc"
        ECHO "slice 7, the controls:", [$F800 - *]d, "bytes free"

        org SL_GOAT * $800
        rorg $F000
        include "rooms/goat.inc"
        ECHO "slice 8, the goat:", [$F800 - *]d, "bytes free"

        org [SL_GOATS + 0] * $800
        rorg $F000
        include "goat0.inc"
        org [SL_GOATS + 1] * $800
        rorg $F000
        include "goat1.inc"
        org [SL_GOATS + 2] * $800
        rorg $F000
        include "goat2.inc"

        org SL_STRIP * $800
        rorg $F000
        include "rooms/strip.inc"
        include "kinds2.inc"
        include "menu.inc"
        ECHO "slice 12, the strip:", [$F800 - *]d, "bytes free"

        org SL_STOCK * $800
        rorg $F000
        include "rooms/stock.inc"
        ECHO "slice 13, the stock:", [$F800 - *]d, "bytes free"

        org 14 * $800
        rorg $F000
        ds (SLICES - 15) * $800, $FF

        SUBROUTINE
        include "kit_fixed.inc"
