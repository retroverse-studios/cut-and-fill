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

## 2026-12-21, session 1 continued: height, colour and a map

**Asked.** Michael had played it. "Moving the cursor works, I like the flip option so I can see the screen from the other side." Then: is a map of the world needed? It is "hard to see height perception", so offer a view from the top and one from the side as well, "combined with the 3-D projection (my favourite)", or other ways to show a hole or a tower. Is 2 or 3 deep and 2 or 3 high right? Is the world flat or round, so that digging deep takes you to the other side, or is that too hard to build or to understand? And an idea: the beam goes left to right, so using every second line "may be able to have pseudo colour or something". He also asked whether the project is in git with a journal and an AI-use page. It is.

**Came back.** A second build, with four things added.

- **Shadows.** The sun is low on the left, so a tower darkens the ground beside it.
- **Two inks**, from his idea. Rows are green and orange in turn. A material that lights only the green rows is green, only the orange ones orange, and both is sand or stone. It costs the console no time while it draws, because the faces were already kept as tables: there are now more tables.
- **The sheet**, opened by holding SELECT: a plan with heights as numbers, and two side cuts through the cursor. Building works there too.
- **The world map**, by holding SELECT again: a dot a column, with what has been built on it. Fire goes to a screen.

On flat or round, the model proposed a world with two sides instead of a globe; the reasons are in `BRIEF.md`.

**Mistakes.**

- The new variables grew into the space the processor's stack uses, and the game broke in odd ways. The tests caught it. Four bytes were saved by unpacking a column on top of itself.
- The picture's first line started late, so every frame was a line too long, until a few instructions were moved out of the way.
- On the sheet, moving the cursor while it was blinked off left the side cuts showing the old place.
- One time in a comment was a guess written as a measurement. It was then measured, and corrected.

**Open.** Two inks or one; whether height now reads well enough; flat, two-sided or round; the name.
