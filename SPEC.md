# The goatherd, a specification

What the game is, rule by rule. Each rule says whether it is **built** (it is in the look test and its tests check it) or **proposed** (nobody has agreed to it or tried it, and its numbers are guesses). The idea of a goat farmer, and of one goat whose size stands for the herd, is Michael's. On 2026-12-21 he said yes to the goat. The rest was worked out from it by a generative AI model.

[The brief](BRIEF.md) says how the idea came about, and [the look test's guide](look-test/README.md) how to play what there is.

## In a few words

You look after a herd of goats in a world made of cubes. Goats eat the grass bare and must move on. You cannot order them about. You dig and build, and they go where the land lets them. When winter comes to one side of the world, it is summer on the other, and you have to find or dig a way through. Your score is the herd you have at the end.

## Why anyone would play

- **Grass runs out.** So the next screen matters, and the world is there for a reason.
- **Every cube does something.** Two high is a fence, one high is a stair, a row across water is a bridge, a pit two deep is a trap.
- **There is always something coming.** Night, winter, an empty pasture.

## The world

| Rule | |
| --- | --- |
| 64 screens of 8 by 8 columns, 8 cubes high; 32 over and 32 under, sharing the lowest cube; every edge joins up | Built |
| Dig, build, eight materials, the sheet, the map, turning the view | Built |
| Dirt becomes grass again, slowly, if a column beside it has grass on top and nothing stands on it | Proposed |
| What you put down is what you dug up: each material has a count | Proposed, and not needed for the goats to work |

## One goat

### How it moves

| Rule | |
| --- | --- |
| It stands on top of a cube, in an empty place. It is not a cube: it can stand under a roof or on a bridge | Built |
| It takes one step at a time to one of the four columns beside it, about twice a second at most. It mostly keeps on the way it was going | Built |
| It climbs one cube up or down in a step, and never two | Built |
| It does not go into water, nor on to water | Built |
| If what it stands on is dug away, it drops a level at a time | Built |
| Nothing can be built where it stands. The lowest cube of the world cannot be dug from under it | Built |
| If that cube is dug away from the other side, it holds on over the hole, and steps out if it can | Built, not tested |
| It does not leave its screen | Built, until the next rule replaces it |
| If it is within two columns of the edge you leave by, it comes with you | Proposed |

### How it eats

| Rule | |
| --- | --- |
| Standing on grass, it starts to eat one time in four. A meal is about a second and a half, with its head going down and up | Built |
| A meal turns the grass it stands on to dirt | Built |
| It eats only grass. A house of brick is safe, a lawn is not | Built |

### When you are not looking

| Rule | |
| --- | --- |
| It stands still while you are on another screen, on the sheet or on the map | Built |
| When you come back, it has eaten a little for the time you were away | Proposed |
| It shows on the map as a blinking dot, so that you can find it | Proposed |

### How it looks

It fills the outline of one cube, 12 dots by 11, in three pictures: standing, stepping and grazing, each facing left and right. It is dark on ground with a bright top (grass, stone, wood) and bright on the rest, with an edge of the other shade round it. **Built.**

## The herd (proposed)

- **One goat on the screen is the whole herd.** It is drawn in three sizes: a small one for 1 to 3, the one in the look test for 4 to 9, and a large one for 10 or more. The number is on the line of text.
- **It grows in spring**, by one for so many meals in the year.
- **It shrinks when it goes hungry**, by one for each stretch of time with no meal.
- **At none, the game is over.**

## The year (proposed)

- A season is about a minute, so a year is four minutes and a game of five years is twenty.
- The two sides have opposite seasons. In winter the grass does not grow and the ground is one shade darker.
- The herd goes through a hole when you do, if it is beside it. The hole needs a stair of single steps down to it on both sides.

## The hunter (proposed)

- It comes at night, on the screen the herd is on, and walks by the goat's own rules: one step, never two, no water.
- So a wall that keeps the goats in keeps the hunter out. A gap or a stair left by mistake does not.
- It takes one goat and goes.

## The end (proposed)

After five years the game says how big the herd is, how many screens you found and how much grass is left. You can go on for as long as you like.

### Another end: fill the world (proposed)

This comes from Michael's reading of the name: we try to fill the world with goats. A screen that has grass, water and a safe place can keep a goat for good. When the herd has grown enough you leave one there and take the rest on. The map shows which screens have one, and you have won when every screen does, on both sides.

- The goal is plain, and the map shows how far you have come.
- It suits the machine: there is never more than one goat on a screen, and a goat left behind needs only a few bytes.
- What you built stays in use. A bad pen loses its goat later, and the map says so.
- Open: whether all 64 screens is too many. A small game could ask for 16.

## The order to build it in

1. A goat that wanders, eats and climbs. **Done 2026-12-21.**
2. It comes with you to the next screen, and grass grows back. This is the first time there is a reason to go anywhere.
3. The herd's number and its three sizes.
4. Seasons on two sides, and going through together.
5. The hunter.
6. A title, levels and an end.

After each step, play it and decide again. If step 2 is no fun, the later ones will not save it.

## What the cartridge has left

| | |
| --- | --- |
| The console's own memory | None free, and the stack uses the last byte it can. The goat has 13 bytes of its own |
| Cartridge RAM | 19K of 32K is used. What the herd and the year need goes here |
| Cartridge ROM | 32K, with four of the sixteen slices empty |
| Time | One goat costs a new screen about 8 frames. A second creature on the screen has not been tried |

## Questions

1. Can you find the goat on grass? It is the hardest place to see it.
2. Is it better that the goat follows you, or that you have to lead it with grass and walls?
3. Is twenty minutes the right length?
4. The name: see [the brief](BRIEF.md#the-name).
