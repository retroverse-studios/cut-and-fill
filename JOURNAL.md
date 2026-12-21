# Journal

What was asked, what came back, what was turned down and why, in the order it happened. Newest at the bottom. Where Michael's words are in quotation marks, only spelling and slips are changed. "The model" is the generative AI model in the session. This is the raw material for a `MAKING-OF.md` later. The full record of each session is kept on Michael's machine in `journal-raw/`, which is not in git.

## 2026-12-21, session 1: is it possible?

**Asked.** "I want to create a Minecraft clone for the Atari 2600. So some world block building game." Look at Lot & Block, and at old Atari games with a 3D view: Q\*bert, "a weird 3D pyramid". "I like a multiple screen version, perhaps initial 4, but be good to expand into a full world." See if it can be done in one screen, then four, then 64 or more. And a good name: Stack & Block, Block & Stack, Brick & Mortar.

**Came back.** A look test that plays, with all 64 screens; a brief; and a proposed name, Cut & Fill.

**How it got there.**

1. Four sizes of cube were drawn in Python at the 2600's dot shape. Even the first sketch read as land made of cubes. The 12-dot cube was kept: the 8-dot one was too small to tell materials apart, and the 16-dot one left a screen of only 6 by 6.
2. The materials were drawn again with more detail, and got worse: the picture turned to noise. What makes a cube is a nearly solid top, a half-lit left wall and a dark right wall, so every material now keeps to that and differs only in small ways.
3. The view falls into triangles, each showing half of one face of one cube. So the program follows a line of sight for each triangle, and changing a cube redraws six triangles and not the screen.
4. One, four and 64 screens turned out to be the same program, so the look test went straight to 64.

**Mistakes, found by the tests.**

- A screen first took a full second to draw. Wiping the picture, skipping the sky and starting each line of sight at the highest cube brought it to two thirds.
- The frame in which a screen opened was 4 lines too long, which would make a television jump. Three more overruns of a line turned up in the random play. All fixed.
- A short cut for triangles that fit in one byte of the picture was used on the wrong strips, and every screen came out wrong until the test said so.
- The drawing code did not fit in the part of the cartridge that is always in reach. The routine that follows lines of sight is now copied into the cartridge's RAM and run there.

**Decided.** Nothing yet: the name, the look and what kind of game it is are for Michael.

**Open.** The questions in `BRIEF.md`.
