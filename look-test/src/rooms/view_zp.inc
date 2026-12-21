; The view's variables.
SX      ds 1                    ; the screen shown, 0-7 each way
SY      ds 1
TURN    ds 1                    ; which corner it is seen from, 0-3
CX      ds 1                    ; the cursor's column as seen, 0-7: X runs down to the right
CY      ds 1                    ; and Y down to the left
CZ      ds 1                    ; its level, 0-7
LIFT    ds 1                    ; not 0: it stays at its level. 0: it rides on the ground
TOOL    ds 1                    ; 0 the pick, else a material
BLINK   ds 1                    ; the cursor's cube shows while bit 4 is 0
RPT     ds 1                    ; frames until a held stick moves again
FDOWN   ds 1                    ; fire is being held: for how many frames, up to MENU. $80: the menu was shut
FUSED   ds 1                    ; and has chosen or lifted, so letting go does nothing
ACT     ds 1                    ; 1: fire was tapped, 2: turn the view
SND     ds 1                    ; frames of sound left
LN      ds 1                    ; opening out a screen: the next column. 64: done
KEPT    ds 1                    ; this screen has been made before
EDIT    ds 1                    ; not 0: LoadCol changes a cube on the way, to EDIT-1
FS      ds 1                    ; drawing a screen: the next strip. 16: done
FK      ds 1                    ; and triangle
HN      ds 1                    ; drawing one cube's six triangles: how many are left
HM      ds 1                    ; what with: 0 what is there, 1-8 a material, 9 nothing
GS      ds 1                    ; the cube drawn that way: its left strip
GK      ds 1                    ; and its top triangle
SHOWN   ds 1                    ; not 0: the cursor's cube is in the picture there
STRIP   ds 1                    ; the strip the pointers are set for
TD      ds 1                    ; text to draw: bit 0 the tool, 1 the rest
VI      ds 1
VJ      ds 1
COLS    ds 1                    ; every column's bits together: which levels hold anything
TOPL    ds 1                    ; the highest such level: lines of sight start there
TOPOFF  ds 1                    ; and how far down SOL that is, 17 a level
CLR     ds 1                    ; wiping the picture before a screen is drawn: pieces left
TWO     ds 1                    ; not 0: that strip is across two bytes of the picture
SN      ds 1                    ; after a change: shadows still to draw again, two for each level under it
SS      ds 1                    ; from this strip. On the sheet and the map: the place lit, a column or a screen
SK      ds 1                    ; and this triangle. On the sheet: the level lit
VMODE   ds 1                    ; 0 the cubes, 1 the sheet, 2 the world map
SELN    ds 1                    ; frames SELECT has been held
GOH     ds 1                    ; the triangle being drawn may show the goat: which part of its pictures. 0: no
GOR     ds 1                    ; after its turn: places to draw again
GORN    ds 1                    ; chance
