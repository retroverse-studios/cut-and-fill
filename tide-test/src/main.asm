; Cut & Fill, the tide test: one piece of coast, three tides, earth, stone and
; a goat. Dig at low tide, hold at high tide. On the lab kit's picture of 96 by
; 80 dots; ../kit/KIT.md explains the kit, tools/tide.py the rules and the view.

        processor 6502

SLICES          = 16            ; 32K, as the kit's 6507 wants for a 3E cartridge. Three are used
SL_MENU         = 0             ; room 0, where the kit starts: here, the game
SL_TILES        = 1             ; the pictures
SL_HANDS        = 2             ; the controls and the line of text

KIT_NO_MULTIPLY     = 1         ; parts of the kit this cartridge does not use
KIT_NO_CELLS        = 1
KIT_NO_HELP         = 1
KIT_NO_DOTS         = 1
KIT_KEEP_SELECT     = 1         ; SELECT turns the view
KIT_DISPLAY_SWITCH  = 1         ; the left difficulty switch: solid, or steady

        include "kit_defs.inc"

RAM_LAND        = 1             ; the land, as it is seen now: column X down to the right, Y down to the left, at Y x 16 + X
OLD             = $F000         ; what each triangle of the picture shows: a tile, or $FF, not known
EH              = $F100         ; a column's height, or the sea's if that covers it. Round the land it is 0
HT              = $F200         ; its height, 0 to 5
ST              = $F208         ; which of its cubes are stone, the lowest in bit 0
FL              = $F300         ; bit 0 grass on top, 1 under water, 2 the sea comes in here, 3 grass on its way
HTT             = $F280         ; the same three, while the view is being turned
STT             = $F288
FLT             = $F380
WOFFS           = $400          ; add to write

TOP             = 5             ; the most cubes in a column
TIDES           = 3
NEED            = 4             ; green squares the goat needs
FIRST_K         = 2             ; the triangles of a strip that are drawn
LAST_K          = 19
FULL            = 25            ; the tiles of a lit top
TEXT_ROW        = 74

; These lie over the kit's multiply, which this cartridge leaves out.
ORI     = t0                    ; bit 7: it is tall at its left
OIX     = pSL                   ; its place in OLD
LV      = pSL+1                 ; the level Look is at
DEP     = pSH                   ; how near what it found is
TID     = pSH+1                 ; the tile
OV      = pDL                   ; the cursor or the goat is in it
GOV     = pDL+1                 ; bit 7: the goat is,
GOX     = pDH                   ; and this part of its pictures
FORCE   = pDH+1                 ; draw it whatever it showed

        org ROOMZP
TS      ds 1                    ; the triangle being drawn: its strip
TK      ds 1                    ; and its place down it
TB      ds 7                    ; its seven rows
ca      ds 2                    ; the picture's column: read, write
cw      ds 2
CLRFROM
PH      ds 1                    ; what is going on: see Logic
CI      ds 1                    ; the column a phase is at
CHG     ds 1                    ; it has changed something
W       ds 1                    ; frames to wait
LEV     ds 1                    ; the sea's level
TIDE    ds 1                    ; the tide that comes next, 1 to 3
GREEN   ds 1                    ; green squares, in decimal
LOST    ds 1                    ; the goat is
CUR     ds 1                    ; the cursor's column
TOOL    ds 1                    ; 0 the pick, 1 earth, 2 stone, 3 let the sea in
HAVE    ds 2                    ; earth and stone, in decimal
SHOWN   ds 1                    ; the cursor is in the picture,
KS      ds 1                    ; in this strip
KK      ds 1                    ; from this triangle down
KT      ds 1                    ; bit 7: as a cube of the tiles from here. Else a top: 1 lit, 0 dark
STALE   ds 1                    ; the cursor has moved, or changed
BLINK   ds 1
ACT     ds 1                    ; asked for: 1 what fire does, 2 a turn of the view
FDOWN   ds 1                    ; fire is held,
FUSED   ds 1                    ; and has been used for something else
SELHELD ds 1
RPT     ds 1
FS      ds 1                    ; the whole picture again: the strip. 12: done
FK      ds 1
QN      ds 1                    ; cubes to draw again
QS      ds 5
QK      ds 5
HN      ds 1                    ; triangles left of this one
HS      ds 1
HK      ds 1
GC      ds 1                    ; the goat's column,
GH      ds 1                    ; what it stands on,
GON     ds 1                    ; 1: it is there
GS      ds 1                    ; where it is in the picture
GK      ds 1
GP      ds 1                    ; its picture, 0 to 5
GT      ds 1                    ; frames to its next turn
RND     ds 1
TD      ds 1                    ; text to draw: 1 the left half, 2 the right
MSG     ds 1                    ; 0: the usual. 1 to 5
SND     ds 1
TX      ds 12
ZPEND
        IF ZPEND > $F0
            ECHO "the variables leave under 16 bytes for the stack", ZPEND
            ERR
        ENDIF
        ECHO "zero page:", [$F0 - ZPEND]d, "bytes free"

        seg code
        org SL_MENU * $800
        rorg $F000
        include "rooms/game.inc"
        include "land.inc"
        ECHO "slice 0, the game:", [$F800 - *]d, "bytes free"
        org SL_TILES * $800
        rorg $F000
        include "tiles.inc"
        org SL_HANDS * $800
        rorg $F000
        include "rooms/hands.inc"
        ECHO "slice 2, the controls and the text:", [$F800 - *]d, "bytes free"
        org 3 * $800
        rorg $F000
        ds (SLICES - 4) * $800, $FF
        SUBROUTINE
        include "kit_fixed.inc"
