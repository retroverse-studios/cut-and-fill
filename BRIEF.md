# Cut & Fill, a brief

A block-building game for the Atari 2600: a world of cubes you dig up and put down. It stands beside [Lot & Block](https://github.com/retroverse-studios/lot-and-block), the city builder. That one is a map seen from straight above. This one has height.

**Status, 2026-12-21:** the look test plays, in its fifth build, with one goat in it. The rules are in [`SPEC.md`](SPEC.md). What Michael has asked for and said is in the first two sections. Everything else here is a proposal.

## What Michael asked for

- A block-building game for the 2600, after Minecraft.
- To look at Lot & Block, and at the old Atari games that gave a view in three dimensions, such as *Q\*bert*.
- Many screens. See if it can be done in one, then four, then 64 or more: a full world.
- A name related to Lot & Block. His list: Stack & Block, Block & Stack, Brick & Mortar.

## What Michael has said since, 2026-12-21

| He said | What was done |
| --- | --- |
| Moving the cursor works, and he likes turning the view | Kept as they are |
| Depth reads well, but height does not: a tower or a hole is hard to see | Tall things now cast a shadow. The sheet shows the same place flat |
| Offer a view from the top and one from the side, beside the 3D one, his favourite | The sheet: a plan with each column's height as a number, and two side cuts through the cursor. You can build on it |
| Do we need a map of the whole world? | Yes. All 64 screens at a dot a column, with what you have built. Fire goes to a screen |
| Every second line might give a kind of colour | It was built twice, with two inks and with three. He found it made things harder to see, so it is gone: git has it, at 0cc530e |
| A limit on depth and height is fine | 8 levels, as before: see Known limits |
| Is the world flat or round? The one with two sides works: a 3D *Flatland* | It has two sides, and you can dig through: see below |
| A globe would imply a void in the middle, or strange tunnels, or blocks that change size with depth | Agreed: no globe |
| With more detail in the blocks, a hole should show better, as the absence of any colour | The sky is black, and so is the inside of a narrow pit |
| One colour, and a different texture for each material: dots, dashes, x's, upright lines | Done. Green on the upper side, gold underneath |
| Are there animals, or fire? | A goat. No fire |
| It should feel like an open world you are building, with things to interact with, some sort of NPC | The goat is the first |
| You could be a farmer of goats, and the goat's size could stand for the number in the herd. There has to be a reason to play | He said yes to it: [`SPEC.md`](SPEC.md) |
| It must not be a clone of Minecraft, but the inspiration should be acknowledged | See It is not someone else's game, and [`PRIOR-ART.md`](PRIOR-ART.md) |

## A world with two sides

Take the 64 screens as a sheet of paper and fold it in half. Rows 1 to 4 are the upper side and the other four lie face down beneath them, each screen under its partner. The line of text says which you are on: `E4 OVER` has `E4 UNDER` below it.

- **The two sides share their lowest cube.** Dig it out and the hole goes right through, taking with it whatever stood over it on the other side. Tap the pick again, or push down, and you come out there. Any cube stops the hole up again.
- **The edges join.** East meets west. Walk off the south or the north edge and you go over the rim to the other side.
- **The under side is a desert**, with pillars of stone where the upper side has trees, so you can tell at once where you are.
- **It costs no memory.** The world is still 64 screens, 32 a side.

Turned down: a globe, where digging comes out far across the map. As Michael says, it needs a void or odd tunnels in the middle, and a player would have to remember which places are opposite.

Not decided: whether the under side should play differently, and whether water should pour through a hole.

## Can it be done?

Yes, at 64 screens. The three steps turned out to be one. The cartridge opens out one screen at a time, and the rest of the world waits in the cartridge's memory. So a second screen costs only its 256 bytes. One screen and 64 run the same code.

| | |
| --- | --- |
| A screen | 8 by 8 columns, 8 cubes high: 512 cubes |
| Materials | 8: grass, dirt, stone, wood, leaves, brick, water, sand. Room in the world's memory for 15 |
| The world | 8 by 8 screens: 64 by 64 columns, 32,768 cubes |
| A cube | 12 dots wide and 12 tall, one of 8 materials |
| Memory for the world | 16K, half a byte a cube |
| Cartridge | 3E: 32K of ROM, about 24K of it used, and 19K of its RAM |
| Opening a new screen | about 56 frames, nearly a second |
| Opening the sheet, and the map | two thirds of a second, and about two seconds |
| Changing one cube | a frame or two |

A cartridge of this kind can hold 32K of RAM, so the world could grow to about 110 screens. Past that, only the changes could be kept.

## What the old games teach

*Q\*bert* draws its cubes as lit tops with darker sides, and that is enough for the eye. *Crystal Castles* and *Congo Bongo* also set a small figure on a solid place seen at a slant. In each, the picture stays still and the figure moves. That suits this machine: the look test draws a screen once, then redraws only the cube that changed.

## The name

**Cut & Fill** was the first proposal, and is the working title. It is the earthmover's term for digging soil from one place and using it to build up another. That is the whole game, and it could be its main rule: what you put down is what you dug up. It also sits with the surveyor's terms Lot & Block and Stake & Claim.

- **Brick & Mortar** is the best of Michael's list, but people also say it of shops, and the player mostly digs and piles.
- **Stack & Block** and **Block & Stack** say what you do, but repeat the Block of Lot & Block and are easy to mix up with it.
- **Block & Tackle** is another real term, for lifting gear. It would suit a game about cranes.

A quick web search on 2026-12-21 found no game called Cut & Fill. It was not a full check, and AtariAge was not searched.

**Now that there are goats**, Michael asks whether it is still the best name. It says what you do, digging and building, but not why, and nobody would guess a goat from it.

- **Over & Under** is the model's proposal. The world has two sides, the line of text already says OVER and UNDER, and moving the herd from one to the other is the heart of the plan. It has the shape of Lot & Block and Stake & Claim. Against it: it is a common phrase, so it is harder to search for. One quick search found no Atari game with the name.
- **Goat Herder** is plain and says it at once, but at least two games have it already, one on [itch.io](https://aletheia.itch.io/goat-herder) and one on [ModDB](https://www.moddb.com/games/goat-herder).
- **Hoof & Hollow** has the goat and the hole in it. One quick search found no game with exactly this name.

Not decided. Changing it means a new address and repository name, so it is easiest done early.

## What could make it a game

1. **What you dig is what you have.** Each material has a count. Bricks and planks are made: sand and stone become brick, wood becomes planks.
2. **Water that moves.** Dig a channel from the sea and it fills. Then a dam, a moat or a canal is something you build because it does something.
3. **Day and night.** The picture's colour is one number, so dusk costs nothing to draw. What comes at night is open.
4. **Things to find.** Ore low in the ground, something buried on a far screen.
5. **Fire.** A material that flickers, spreads through wood and leaves and stops at water, stone or a gap you dig. The rule is a small cellular automaton, as in Firebreak in the [Hands-on CA Lab](https://github.com/retroverse-studios/hands-on-ca-lab).
6. **Animals.** A creature one cube in size that moves a cube at a time. The cursor already does this, so a few on a screen look possible. Not tried.

2, 5 and 6 are one idea: cubes that do things by themselves, by looking at their neighbours. A world that carries on around you, and that you shape by digging and building, would be this game's own.

Proposed order: 1, then 2, then 5, then 6. Only the screen you are on would be alive.

### Someone to meet

Michael wants it to feel like an open world that you are building, with things in it to interact with: some sort of NPC. Ideas so far, none agreed and none tried:

- **Settlers.** Someone wanders in and wants something you can build: a roof, water close by, a wall, a bridge. Build it and they stay, and another comes. You answer by digging and building, so it needs no menus. What they want fits on the line of text.
- **Those underneath.** The under side has its own people. Drop a block down a hole and something else may come back up. Some mornings there is a hole you did not dig.
- **Animals with one habit each.** A goat climbs one step but not two, so a wall two high is a fence. A mole digs. A beaver dams running water.

A creature could be one more kind of cube. It would then be drawn, kept in the world and seen on the map by what is there already. A screen you are not on would stand still, and catch up a little when you come back.

First test proposed: one animal that walks about a screen, climbs one step and not two. It would show whether a moving cube reads as something alive.

### A reason to play: the goatherd

Michael asked whether you could be a farmer of goats, with the size of the goat standing for the number in your herd. This is that idea worked out. He has said yes to the goat, and the first one is built. [`SPEC.md`](SPEC.md) has the rules, and says which are built; it takes over from this section where they differ.

**You have a herd, and it must eat.** The herd is one goat on the screen. It grows bigger as the herd does, and shrinks if you lose some. The goat wanders by itself.

- Goats eat grass, and grass eaten becomes dirt. It grows back slowly. So you cannot stay where you are, and the open world has a purpose: the next pasture.
- A goat climbs one step but not two. That makes every block matter: two high is a fence, one high is a stair, a row across water is a bridge.
- **The two sides have opposite seasons.** When it is winter on top the grass stops growing, and it is summer underneath. Find or dig a way through and take the herd down. In spring, bring it back.
- Something hunts at night. A pen with a wall two high keeps it out, unless you left a gap.

The score is the size of the herd after some number of years, or you go on for as long as you like. It is building with a purpose, as in Save Mary and The Sentinel, and it owes little to Minecraft: no crafting, no mining for ore, no monsters to fight.

What it needs, in order: a goat that walks, climbs and eats (done); grass that grows back and a goat that comes with you; the herd's size; seasons; a hunter.

Open: whether seasons on two sides are plain enough to a new player, and whether the goat follows you, or has to be led by leaving it only one way to go.

## Known limits

- **One colour.** Materials are told apart by texture alone.
- **Height.** 8 levels. Grass is three cubes thick, so from there you can dig 2 and build 5. On the highest cliffs you can dig 5 and build 2. Below the lowest cube is the under side.
- **Tall things at the back are cut off** by the top of the picture. In the back corner only one cube above the grass is seen whole; in the front half, all five. Turning the view brings the back to the front, and the sheet shows everything.
- **A pit one cube wide is a small black patch** in the 3D view. A wider one is plainer, and the side cuts show either at once.
- **It may not run from a Harmony.** That cartridge's manual gives 3E files 4K of RAM, and this one uses 19K. Whether an UnoCart or a PlusCart gives more is not known yet; the kit's `tests/3e/HARDWARE.md` has a file that shows it. The world in RAM would have to shrink to fit 4K, by keeping only the changes.
- **The map draws an unvisited screen as it was made**, so a hole dug through from the other side shows there only after a visit.
- **A world is lost when the power goes off**, as in Lot & Block.

## Questions

1. Do the textures tell the materials apart? And do the sheet and the shadows settle the trouble with height? (`look-test/README.md` lists what to look at.)
2. The name.
3. Is the goatherd's plan the right one after the first goat? `SPEC.md` has the next steps.
4. Is there a figure who walks, or only a cursor? A figure would be a sprite, and it would make the place feel bigger.
5. Is the under side for wintering the herd, as `SPEC.md` has it?
6. Should it run from a Harmony, at the cost of remembering fewer changes?

## It is not someone else's game

Cut & Fill takes a kind of game, building with cubes, and no name, creature, picture, sound, text or recipe from Minecraft or any other. [`PRIOR-ART.md`](PRIOR-ART.md) credits what it learns from.
