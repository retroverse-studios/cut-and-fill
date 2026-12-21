# The look test

The first ROM. It is here to be looked at: does it read as land made of cubes, and is it good to build with? Nothing runs out and there is no goal.

![A brick house by the shore](shots/house.png)

## Play it

```
make            build build/lookcubes.bin
make run        play it in Stella
make -j4 test   check it against the model (about a minute)
sh tools/scene_shots.sh     make the pictures in shots/
```

Needs `dasm`, Python 3 and, to play, Stella. In Stella the arrow keys are the stick, the space bar is fire, F1 is SELECT and F2 is RESET (on a Mac laptop, hold Fn too).

| Control | What it does |
| --- | --- |
| Stick | Moves the cursor a cube at a time. Right is down the right-hand edge, down is down the left-hand edge. Off an edge is the next screen |
| Fire | Puts down the material shown at the bottom left, or digs if it says PICK. Keep tapping to go up, or down |
| Fire held, with left or right | Chooses the material, or the pick |
| Fire held, with up or down | Lifts the cursor off the ground, to build in the air. It stays at that level until you bring it back to the ground or change screen |
| SELECT | Turns the view a quarter, to see behind things |
| RESET | Makes the whole land new again |
| Left difficulty switch | B: solid, with a flicker. A: steady, with a dark line under each row and a comb at the left edge |

The cursor is a blinking cube of what you are about to put down, or a blinking hole for the pick. The bottom line shows the material, the screen (A1 to H8), the cursor's level and the corner you are looking from.

## What to look at

1. **The stick.** The cursor moves along the ground's edges, so "right" goes down and to the right. Does that feel natural after a minute?
2. **The materials.** Can you tell stone from sand from brick?
3. **The cursor.** Grass blinking on grass is faint. It may need a frame round it.
4. **The wait at an edge.** Two thirds of a second, drawn left to right. The next screen could be made ready while you stand still.
5. **The colours.** One blue behind, and greens turning to earth in front.

## How it is drawn

A cube seen from above a corner has the outline of a hexagon, so the whole picture falls into triangles: 16 strips across, and in each a triangle every three rows. Each triangle shows half of one face of one cube, or sky. To find out which, the program starts at the eye and steps into the world a cube at a time until it meets something solid. That takes up to 24 steps, and the 6507 does about 300 triangles for a screen.

This also makes building quick. A cube covers six triangles, so when one changes only those six are drawn again. A tunnel, a bridge or an overhang needs no special case.

| File | What |
| --- | --- |
| `tools/blocks.py` | The model: the land, the lines of sight, the materials and colours. Makes the cartridge's tables |
| `src/rooms/view.inc` | The cursor, building, turning, opening out a screen |
| `src/ramcode.inc` | The line of sight, which runs inside the cartridge's RAM |
| `src/cart_fixed.inc` | Putting a triangle in the picture, and the picture's kernel with a colour for each row |
| `src/rooms/seed.inc` | Clears the world at the start and on RESET |
| `tests/test_look.py` | Plays the cartridge beside the model |

It is built on the lab kit, copied into [`../kit/`](../kit/). The cartridge is 32K of ROM in the 3E format, and uses 19K of its RAM: 1K for the picture, 1K for the screen being shown, 16K for the world and 1K to remember which screens have been made.
