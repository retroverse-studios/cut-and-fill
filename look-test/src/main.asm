; Cut & Fill, the look test: a world of cubes seen from above one corner,
; on the lab kit's picture of 96 by 80 dots, drawn by the console's own 6507.
; It is here to be looked at: does it read as land made of cubes, and is it
; good to build with? ../kit/KIT.md explains the kit, tools/blocks.py the view.

        processor 6502

SLICES          = 16            ; 32K. Each slice is 2K; the last is the kit's fixed slice
SL_MENU         = 0             ; room 0, where the kit starts: here, the room that clears the world
SL_VIEW         = 1             ; the room that shows a screen of cubes
SL_LAND         = 2             ; the land as it is made
SL_TILES        = 3             ; the pictures of the cubes' faces, four sets, 3 to 6
SL_FLAT         = 7             ; the flat views and the text
SL_MAP          = 8             ; the world map
SL_INPUT        = 9             ; the controls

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
SOL             = $F100         ; in RAM_WORK: a byte a column, a bit a cube, 16 columns to a row
TYP             = $F200         ; and a byte a cube: its material
WOFFS           = $400          ; add to write

AIR             = 0             ; the materials, as tools/blocks.py numbers them
STONE           = 3
WATER           = 7
SKY             = 240           ; the first of the five empty rows in the tables of faces
TEXT_ROW        = 74
FLOOR           = STONE         ; what the lowest cube is until it is changed
ONE_INK         = $EC           ; laid over the three inks, it makes them one
PLAN_ROW        = 4             ; where the plan and the map start in the picture

        org ROOMZP
; used by the routines in the fixed slice
lp      ds 2                    ; four bytes in cartridge RAM, or one of the land
CT      ds 8                    ; a column: a material a cube, lowest first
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
TSHD    ds 1                    ; and the one for a top in shadow
INKOR   ds 1                    ; 0: three inks. Else one: this is laid over them all
SHAREDZP_END
        include "rooms/view_zp.inc"
VIEWZP_END
        IF VIEWZP_END > $EE
            ECHO "the variables leave under 18 bytes for the stack", VIEWZP_END
            ERR
        ENDIF
        ECHO "zero page:", [$EE - VIEWZP_END]d, "bytes free"
ZPEND   = VIEWZP_END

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

        org [SL_TILES + 2] * $800
        rorg $F000
        include "tiles2.inc"

        org [SL_TILES + 3] * $800
        rorg $F000
        include "tiles3.inc"

        org SL_FLAT * $800
        rorg $F000
        include "rooms/flat.inc"
        include "flat.inc"
        ECHO "slice 7, the flat views:", [$F800 - *]d, "bytes free"

        org SL_MAP * $800
        rorg $F000
        include "rooms/map.inc"
        include "kindtop.inc"
        ECHO "slice 8, the map:", [$F800 - *]d, "bytes free"

        org SL_INPUT * $800
        rorg $F000
        include "rooms/input.inc"
        ECHO "slice 9, the controls:", [$F800 - *]d, "bytes free"

        org 10 * $800
        rorg $F000
        ds (SLICES - 11) * $800, $FF

        include "kit_fixed.inc"
