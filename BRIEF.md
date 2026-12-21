# Cut & Fill, a brief

A block-building game for the Atari 2600: a world of cubes you dig up and put down. It stands beside [Lot & Block](https://github.com/retroverse-studios/lot-and-block), the city builder. That one is a map seen from straight above. This one has height.

**Status, 2026-12-21:** the look test plays. Michael asked for the game and for the order of the first steps. Everything else here is a proposal.

## What Michael asked for

- A block-building game for the 2600, after Minecraft.
- To look at Lot & Block, and at the old Atari games that gave a view in three dimensions, such as *Q\*bert*.
- Many screens. See if it can be done in one, then four, then 64 or more: a full world.
- A name related to Lot & Block. His list: Stack & Block, Block & Stack, Brick & Mortar.

## Can it be done?

Yes, at 64 screens. The three steps turned out to be one. The cartridge opens out one screen at a time, and the rest of the world waits in the cartridge's memory. So a second screen costs only its 256 bytes. One screen and 64 run the same code.

| | |
| --- | --- |
| A screen | 8 by 8 columns, 8 cubes high: 512 cubes |
| The world | 8 by 8 screens: 64 by 64 columns, 32,768 cubes |
| A cube | 12 dots wide and 12 tall, one of 8 materials |
| Memory for the world | 16K, half a byte a cube |
| Cartridge | 3E: 32K of ROM, about 10K of it used, and 19K of its RAM |
| Opening a new screen | about 40 frames, two thirds of a second |
| Changing one cube | a frame or two |

A cartridge of this kind can hold 32K of RAM, so the world could grow to about 110 screens. Past that, only the changes could be kept.

## What the old games teach

*Q\*bert* draws its cubes as lit tops with darker sides, and that is enough for the eye. *Crystal Castles* and *Congo Bongo* also set a small figure on a solid place seen at a slant. In each, the picture stays still and the figure moves. That suits this machine: the look test draws a screen once, then redraws only the cube that changed.

## The name

**Cut & Fill** is the proposal. It is the earthmover's term for digging soil from one place and using it to build up another. That is the whole game, and it could be its main rule: what you put down is what you dug up. It also sits with the surveyor's terms Lot & Block and Stake & Claim.

- **Brick & Mortar** is the best of Michael's list, but people also say it of shops, and the player mostly digs and piles.
- **Stack & Block** and **Block & Stack** say what you do, but repeat the Block of Lot & Block and are easy to mix up with it.
- **Block & Tackle** is another real term, for lifting gear. It would suit a game about cranes.

A quick web search on 2026-12-21 found no game called Cut & Fill. It was not a full check, and AtariAge was not searched.

## What could make it a game

1. **What you dig is what you have.** Each material has a count. Bricks and planks are made: sand and stone become brick, wood becomes planks.
2. **Water that moves.** Dig a channel from the sea and it fills. Then a dam, a moat or a canal is something you build because it does something.
3. **Day and night.** The colours are two short tables, so dusk costs nothing to draw. What comes at night is open.
4. **Things to find.** Ore low in the ground, something buried on a far screen.
5. **A survey of the world.** One screen showing all 64, with those you have changed marked, as in Lot & Block.

Proposed first: 1, then 2. They make digging matter, and they are this game's own.

## Known limits

- **One colour a row.** Materials are told apart by pattern, not by colour. The blue behind does the work of sky, sea and shadow.
- **Tall things at the back are cut off** by the top of the picture. Turning the view brings them to the front.
- **A world is lost when the power goes off**, as in Lot & Block.

## Questions

1. Does it look right to you, and is it good to build with? (`look-test/README.md` lists what to look at.)
2. The name.
3. A place to make things in peace, or a place with dangers and a goal?
4. Is there a figure who walks, or only a cursor? A figure would be a sprite, and it would make the place feel bigger.

## It is not someone else's game

Cut & Fill takes a kind of game, building with cubes, and no name, creature, picture, sound, text or recipe from Minecraft or any other. [`PRIOR-ART.md`](PRIOR-ART.md) credits what it learns from.
