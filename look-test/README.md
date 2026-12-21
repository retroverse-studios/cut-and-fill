# The look test

The first ROM, in its seventh build. It is here to be looked at: does it read as land made of cubes, is it good to build with, and does the goat seem alive? The goal, to fill the world with goats, is not in it yet. The rules, and the plan, are in [`../SPEC.md`](../SPEC.md).

![A brick house by the pond](shots/house.png)

## Play it

```
make            build build/lookcubes.bin
make run        play it in Stella
make -j8 test   check it against the model (about a minute)
sh tools/scene_shots.sh     make the pictures in shots/
```

It also plays [in the browser](https://cut-and-fill.retroverse.studio/#play), with buttons for the console's switches.

Needs `dasm`, Python 3 and, to play, Stella. In Stella the arrow keys are the stick, the space bar is fire, F1 is SELECT and F2 is RESET (on a Mac laptop, hold Fn too).

| Control | What it does |
| --- | --- |
| Stick | Moves the cursor a cube at a time. Right is down the right-hand edge, down is down the left-hand edge. Off an edge is the next screen, and the world goes on round every edge |
| Fire | Puts down the material shown at the bottom left, or digs if it says PICK. Keep tapping to go up, or down |
| The pick, at the bottom of a hole right through | Goes on to the under side. So does fire held and a push down, whatever is in hand |
| Fire on the goat, with a material in hand | Calls it. It follows you, over the edges of the screen too, and it says GOAT at the bottom left. Again tells it to stay |
| Fire held, with left or right | Chooses the material, or the pick |
| Fire held, with up or down | Lifts the cursor off the ground, to build in the air. It stays at that level until you bring it back to the ground or change screen |
| SELECT, a tap | Turns the view a quarter, to see behind things |
| SELECT, held | The next way of looking: the cubes, the sheet, the world map, and round again |
| TV type switch | Colour: green on the upper side, gold underneath. Black and white: white |
| RESET | Makes the whole land new again |
| Left difficulty switch | B: solid, with a flicker. A: steady, with a dark line under each row and a comb at the left edge |

The eight materials, each with a texture of its own:

| Material | Texture on top |
| --- | --- |
| Grass | Solid, with dark specks |
| Dirt | Dots |
| Stone | Plain slabs with a dark edge |
| Wood | Upright lines |
| Leaves | Small x's |
| Brick | Rows of dashes |
| Water | Dark, with a wave here and there |
| Sand | A fine chequer |

**The goat.** It starts by the pond and does as it likes. It eats grass, which leaves dirt. It climbs or drops one cube in a step and never two, and it keeps out of the water. Touch it and it follows you until you touch it again, but it still goes only where the land lets it. So you build for it:

- a wall two high is a fence, and a pit two deep is a trap;
- one cube, or a row of them each one higher, is a stair;
- a row across the water, level with the bank, is a bridge.

**Taking it with you.** Call it, wait until it is beside you, and go over the edge. It comes if there is somewhere for it to stand. If it cannot come it gives a low bleat and stays where it was.

**Grass** grows back on bare dirt that has grass beside it, one column at a time, every ten to twenty seconds.

You cannot build where it stands. Dig under it and it drops. It waits for you while you are on another screen, the sheet or the map.

![The goat, with bare ground behind it where it has eaten](shots/goat.png)

**The sheet.** On the left, the place from straight above, each column with its height as a number. On the right, two side cuts through the cursor: the upper one along the way right and left move it, the lower one along the way up and down do. Everything works here as it does on the cubes.

![A plan with heights, and two side cuts](shots/sheet.png)

**The world map.** All 64 screens, a dot a column. The upper half is the upper side and the lower half the under side, as if the map had been unfolded: the partner of a place is as far below the middle as the place is above it. The stick moves the frame and fire goes there.

![The world map](shots/map.png)

**The under side.** Dig three cubes down from the grass and you see black: the hole goes right through. Tap once more and you are underneath, in a desert.

![The under side](shots/under.png)

The cursor is a blinking cube of what you are about to put down, or a blinking hole for the pick. Under the cubes, the left corner shows the material, and the right corner the screen (A1 to H4), the cursor's level and the corner you are looking from.

**The strip.** Above the cubes is a side view of both worlds, cut along the row the cursor is on: the green side on top, and the gold desert hanging beneath it. The small figure is you. It stands on the green side and hangs head down from the desert. A gap through both is a hole you can go through. The strip goes dark for a moment while a new screen is drawn.

## What to look at

1. **The strip.** Do you always know which world you are in? Is the figure easy to find? Is it high enough to show hills and holes?
2. **The goat.** Can you find it, on grass above all? Does it seem alive? Is it too quick or too slow? Try to shut it in, then call it, lead it over the pond and take it to the next screen. Is it plain when it is coming and when it is not?
3. **The textures.** Can you tell the eight apart without reading the name?
4. **Holes.** Dig a pit, then one right through. Do they read as holes?
5. **Going through.** Do you know where you are when you come out? Is the desert enough of a sign?
6. **The sheet.** Are the numbers any use, or do the side cuts do the whole job?
7. **SELECT, tapped and held.** Is it easy to get the one you want?
8. **The cursor.** Grass blinking on grass is still faint. It may need a frame round it.
9. **The wait at an edge.** Nearly a second, drawn left to right. The next screen could be made ready while you stand still.

![A stone tower, a hole right through by the pond, and a pit in front](shots/hole.png)

## How it is drawn

A cube seen from above a corner has the outline of a hexagon, so the whole picture falls into triangles: 16 strips across, and in each a triangle every three rows. Each triangle shows half of one face of one cube, or sky. To find out which, the program starts at the eye and steps into the world a cube at a time until it meets something solid. That takes up to 24 steps, and the 6507 does about 300 triangles for a screen.

This also makes building quick. A cube covers six triangles, so when one changes only those six are drawn again. A tunnel, a bridge or an overhang needs no special case.

**Shadows.** When the triangle is the top of a cube, the program looks towards the sun, up a level and along a column at a time, and if it meets a cube the top is drawn from a darker set. After a change it also draws again the tops the shadow may fall on, a stair of pairs of triangles running down to the right.

**Pits.** When the triangle is part of a wall and there is ground again two or three columns in front of it, the wall is inside a narrow pit, and it is left black. After a change the walls behind it are looked at again too.

**The goat.** The two sprites are busy drawing the picture, so the goat is part of it. It fills the outline of one cube, which is six triangles. When one of those is drawn, the line of sight says what is behind, and whether that is nearer the eye than the goat. If it is not, the goat's dots are mixed in before anything goes to the screen. So walls and trees hide it, and it never flickers when something near it is drawn again. Its place, its level and what it is doing take 13 bytes. It has its turn when nothing else is being drawn and the cursor is blinked off.

**One colour.** Tops are the brightest, left walls about half as bright and right walls nearly dark, whatever the material. Rows of different colours were tried and taken out: they broke up the shapes.

**Two sides.** Column x, y of the 64 has x, 63 - y beneath it. Each keeps its own eight cubes, and when the lowest changes the cartridge changes it in the other as well. If the other side has never been seen there is nothing to change yet; it asks when it is made.

| File | What |
| --- | --- |
| `tools/blocks.py` | The model: the land, the lines of sight, the materials and colours. Makes the cartridge's tables |
| `src/rooms/view.inc` | Building, turning, going through, opening out a screen |
| `src/rooms/input.inc` | The controls |
| `src/rooms/flat.inc` | The sheet, the line of text, and the console's switches |
| `src/rooms/map.inc` | The world map |
| `src/ramcode.inc` | The line of sight and the shadows, which run inside the cartridge's RAM |
| `src/cart_fixed.inc` | Putting a triangle in the picture, and the routine that draws the picture |
| `src/rooms/strip.inc` | The side view of both worlds above the cubes |
| `src/rooms/goat.inc` | What the goat does, how the grass grows, and the sounds |
| `src/rooms/seed.inc` | Clears the world at the start and on RESET |
| `tests/test_look.py` | Plays the cartridge beside the model. The goat goes where chance takes it, so the model checks that each step and meal is one it may make |

It is built on the lab kit, copied into [`../kit/`](../kit/). The cartridge is 32K of ROM in the 3E format, and uses 21K of its RAM: 1K for the picture, 2K for the strip above it, 1K for the screen being shown, 16K for the world and 1K to remember which screens have been made.
