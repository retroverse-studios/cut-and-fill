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

## 2026-12-21, session 1 continued: a world with two sides

**Asked.** Michael: "Two sided world works, kinda 3-D version of Flatland." A globe, he pointed out, would need a void in the middle to fall into, or a strange set of tunnels, and by the physics each block further down would have to change size. And with more detail in the blocks, a hole, "absence of any colour", should be more obvious.

**Came back.** A third build.

- **The fold.** The model had said a second side needs no memory because both sides share the same cubes. That was wrong: there would be no air underneath to build in. What does work is Michael's earlier remark about a grid mirrored in halves. The 64 screens are folded, 32 over and 32 under, joined at the lowest cube. All the edges now join up as well.
- **The hole.** A black sky was not enough, because the walls of a pit still filled it with dots. Now the walls of a narrow pit are left black.
- **A third ink, blue**, so that water is water. Three inks also need fewer tables than two did, since a triangle comes every three rows.
- **The under side is a desert**, with stone pillars where trees would be. That was the model's idea, so that you can tell the sides apart.

**Mistakes.**

- The claim about memory, above.
- The new flat view wrote its eight rows over two bytes it was still using. The tests caught it.
- Breaking through the floor did too much in one frame, and the picture would have jumped. It is now done over two.
- An old fault came to light with the new land: grass four cubes high was drawn as wood on the map.

**Found.** The Harmony's manual gives 3E files 4K of RAM. This cartridge uses 19K, so it may not run from one.

**Open.** What the under side is for; whether to fit a Harmony; three inks or one; the name.

## 2026-12-21, session 1 continued: back to one colour

**Asked.** Michael had seen the three inks: "Sadly the multicolour seem to make it harder." He suggested one colour and different textures, such as dots, dashes, x's and vertical lines. He also asked how many block types there are, and whether the world has animals or fire, "just curious of the direction the game is going".

**Came back.** A fourth build. The three inks are gone. Each of the eight materials has a texture, and the three faces of a cube keep their three levels of brightness. With one colour to spend, each side of the world has its own: green over, gold under. Mock-ups were compared first; textures alone, without the levels of brightness, looked flat.

**Learned.** The colour rows cost more than they gave. They drew lines across every cube, at the same spacing on all of them, and the eye followed the lines and not the cubes. The black hole, which was hard to find in three inks, is plain in one.

**Open.** The direction. Proposed: blocks you must dig before you can place, then water that flows, fire that spreads, and animals.

## 2026-12-21, session 1 continued: someone to meet

**Asked.** Michael is exploring: it should feel like "an open world you are building", but it needs things to interact with, "some sort of NPC concept". He also asked whether the work is being committed often, with a journal, and pushed to GitHub.

**Came back.** Three ideas, written up in `BRIEF.md` under Someone to meet: settlers who want things built, people on the under side, and animals with one habit each. Nothing was built. The work is committed at each step on this Mac; it is not on GitHub yet.

## 2026-12-21, session 1 continued: a reason to play

**Asked.** Michael: "you could be a farmer of goats or something, the size could represent the number in your herd". He has never played Minecraft and is not sure what the attraction is, "but there needs to be a reason to play the game". He does not want a clone, and does want to acknowledge the inspiration. Were there other builder games on the Atari or other old computers?

**Came back.** A look at older builders, now credited in `PRIOR-ART.md`. In the ones that lasted, building is a way to do something else: get out of the water, look down on an enemy, keep an island fed. The nearest is on this same machine: Save Mary.

From Michael's goats the model worked out a whole game, in `BRIEF.md`: a herd that eats its pasture bare, climbs one step and not two, and winters on the other side of the world.

**Open.** Is that the game?

## 2026-12-21, session 1 continued: in public

**Asked.** Michael: "push it". Then: should there be a first landing page? He had already set up the address, cut-and-fill.retroverse.studio.

**Came back.** A public repository, and a page that plays the look test. The page has two sides, like the world: green at the top, then a slice through the real land with a hole in it, then gold. Its pictures are drawn by the game's own model. In the title, CUT is dug out of the land and FILL is built up in a pond.

**Mistakes.**

- FILL was first piled up on the grass in brick, and could not be read. In the pond it can.
- The page's emulator showed the solid picture as light and dark bars, because it did not blend one frame into the next enough. It blends more now, and there is a button for the steady picture.

## 2026-12-21, session 1 continued: the first goat

**Asked.** Would he like the first goat built? Michael: "On the whole goat thing, yes", and make sure it is documented: the journal, a specification, the commit messages and the README. And: is Cut & Fill still the best name, "perhaps goat-herder or something else"?

**Came back.** A fifth build, with one goat that wanders, eats grass and climbs one step but not two. A specification, `SPEC.md`, which marks every rule as built or only proposed. And three names to think about, in `BRIEF.md`.

**How it got there.**

1. The goat was drawn first in the Python model, at 12 dots by 11. On dirt it was a goat at once. On grass it was lost, bright on bright. A dark goat was plain on grass and lost on dirt. So it is dark on bright ground and bright on dark ground.
2. Both sprites are taken up by the picture, so the goat had to be part of the picture. It is mixed in as each triangle is worked out, and the same line of sight that finds the cubes says whether the goat is hidden.
3. The console's memory was nearly full, with 3 bytes free. The goat needed 13. Ten were found in the kit's multiply, which this cartridge does not use.

**Mistakes, found by the tests.**

- The light and dark pictures were the wrong way round.
- The right half of the goat was a row out, from a carry lost in an addition.
- A triangle with the goat in it took longer than the time set aside, and the frame ran over. Setting aside more for every triangle made a new screen a third slower, so now only the two strips the goat is in get the longer time.

**Found.** At least two games are called Goat Herder already.

**Open.** The name. Whether the goat can be seen well enough on grass. Whether it should follow you or be led.

## 2026-12-21, session 1 continued: what the name means

**Said.** Michael had been thinking of Cut & Fill another way: "cut" as the goat cuts the grass, and we try to "fill" the world with goats. He also likes Hoof & Hollow and Over & Under, and asked for more ideas.

**Came back.** A table of six names in `BRIEF.md`. A better search found that Over & Under, which the model had put forward, is already a game on Steam and on itch.io. And his "fill the world" is a clearer goal than the size of the herd after some years, so it is in `SPEC.md` as another way for the game to end.

**Open.** The name, and which end.

## 2026-12-21, session 1 continued: the goat comes along

**Said.** Michael agreed to "fill the world with goats" as the goal, and to the next step: the goat comes with you and grass grows back.

**Came back.** A sixth build. Fire on the goat calls it, and fire again tells it to stay. It follows you over the edge of the screen if there is room for it there. Bare dirt beside grass turns green again. The specification has the goal and the new rules.

**Decided on the way, by the model.** A goat that always followed could never be left behind, and the goal needs goats left behind. So it is called and told to stay. The button was free for this, since fire on the goat did nothing but make a noise.

**How it got there.** The console has no memory free, so everything new is in bits the goat was not using. Its state had three bits spare: one says it is following, one that something was in its way, and one number means it is on its way over an edge. Grass keeps nothing at all. Now and then the cartridge picks a place by chance and looks whether it is dirt beside grass.

**Mistakes, found by the tests.**

- Grass came back far too slowly, 1 column in 80 seconds. The place and the column beside it came from the same bits of the same number, so most pairs never came up.
- The bridge test had been passing by luck. It waited for the goat to wander on to the planks, and with new chances it did not. A look at four long walks showed the goat wanders as widely as before. The test now calls the goat and leads it over.

**Open.** Whether calling the goat is fun, or too easy. The name.

## 2026-12-21, session 1 continued: what the building is for

**Said.** Michael, after the sixth build: so we do not build towers, we build fences, and mine the forest for the wood? Do we need a display for the tools and the stock? Do we want fences because goats eat all the grass, or can we harvest grass for hay, and dig holes for water? Not every hole is water, and you can still dig through to the other side. Or skip that, and have a flat world of 64? Is there a map of where we have been and where the goats are? And an easy way to travel, perhaps by digging up a portal key?

**Came back.** A set of proposed rules in `SPEC.md`, "Making a home for a goat". The main one: a goat settles where there is water it can reach and grass it cannot. The fence protects the grass, not the goat. And in place of a portal key, a settled goat opens the way to its screen on the map.

**Open.** All of it, until he has said.

## 2026-12-21, session 1 continued: hay, water and which way is up

**Said.** Michael agreed to the main rule: water the goat can reach, grass it cannot. He asked: if you put hay on an empty place, will grass grow, or does it need water? Should gravity be flipped underneath, with the floor at the top of the screen? Do we wrap round at the last screen? Can water run from one screen to the next along a trench? And he likes the two worlds, green on top and desert beneath.

**Came back.** Hay has seed in it, and turns to grass if water is near. Water runs along a ditch and on over the edge. Both are in `SPEC.md`, proposed. The edges were checked by walking the cartridge right round: east and west wrap on the same side, and north and south go over the rim to the other side and back.

**Tried.** A picture of the under side turned upside down, `look-test/shots/mock-upside-down.png`. The land stops looking like ground and looks like the inside corner of a box. The model's advice is to turn the picture over for a moment as you fall through, then have it the right way up.

**Open.** Which way up the under side is.

## 2026-12-21, session 1 continued: a side view above the picture

**Said.** Michael agreed that the upside-down picture is hard to understand. Could the top few lines be a flat side view, so that the cubes keep their usual look and the side view tells you that you are underneath? Or would that take too much of the screen? If space is tight, the line of text could go, and fire held could bring up a menu.

**Came back.** Mock-ups. Three were drawn:

1. A small side view in the black corner under the cubes, which costs no TV lines. Too small to read.
2. A strip above the picture, with both worlds solid. Two lumps, with nothing to say which was which.
3. The same strip as wide as the picture, green over gold, with a figure that stands on top or hangs beneath. This one reads. It is in `SPEC.md` as a proposal.

**Open.** Whether to build it.

## 2026-12-21, session 1 continued: the strip is built

**Said.** Michael, of the mock-up: better than he imagined, since you see the profile of both worlds. Build it.

**Came back.** A seventh build with the strip in it: green land on top, gold desert beneath, and a small figure that stands or hangs. The words OVER and UNDER are gone from the cubes' view.

**How it got there.**

- The strip was going to cost 30 TV lines. The text moved into the two black corners beside the cubes, and so the strip cost 18.
- The strip is two more small pictures, and the routine that draws the cubes draws them too, one after the other. So it works with the solid and the steady picture, and in black and white, with no routine of its own.
- With less time between pictures, a new screen took 72 frames to draw in place of 47. So the strip is dark while a screen is drawn, and its lines are used to work in. Now it takes 54.

**Mistakes, found by the tests.**

- The strip borrowed a byte the cubes need to be 0. Some textures were a row out after it.
- Its pieces took longer than the time set aside, and frames ran over. Looking the dots up by material made them quick enough.
- Going from the cubes to the sheet changed the length of the picture in the middle of a frame.
- With the goat following, the world map's title would have read THE WORGOAT. That was there before.

**Open.** Is the strip high enough? Each level is one row of dots, and most of the land is three or four high.

## 2026-12-21, session 1 continued: what each material is for

**Said.** Michael asked what the eight materials are for. In the program, only grass, dirt and water did anything; the other five were for looks. He agreed to a job for each, with hay in place of brick. Then he worked on having one clear picture of the whole game in his head. Is what you dig your stock, and do you build from it? Does that make things run out? Is wood always wood, a bridge in a hole and a fence on the ground? If a goat grows to the size of a cube, does another small one turn up somewhere? How do we explain in a manual that they breed? Perhaps the small goat is really a small herd. He still has a little trouble telling the blocks apart, but wants to go on and adjust the look later.

**Came back.** Yes to his picture, with a page in `SPEC.md` called "The big picture", written the way a manual might say it. Dig one, have one. Wood has one rule: a goat never steps up on to it. The goat is the herd, never bigger than a cube, and when it is full grown it divides: half stay and half go on with you. The numbers are proposals.

**Found while writing it down.**

- The world has 64 wood in all, in 42 trees. That is one a screen, too few for fences.
- A fence round a patch of grass stops the grass spreading, as grass spreads one column and the fence is in it. The main rule of the game would not have worked with a real fence. It has to spread two columns.

**Open.** Whether grass and water should be the two things you cannot carry. How a herd of 8 plays; the number is a guess.

## 2026-12-21, session 1 continued: trees, islands and a use for stone

**Said.** Michael asked what stone could be for: a building for cheese, though there is no market, or something goats like to climb, so that happy goats breed faster. How long until unfed goats die, and does hay go on the goat's cube or the one beside it? It need not be realistic, but it must be consistent and make some sense. Are there islands to bridge? Do the goats always follow, or is there a hired hand? Could trees be grown, perhaps from wood, or where there is grass, in two sizes?

**Came back.** One line to hold it together, which he liked: hay makes grass, leaves make trees, wood fences and floats, stone climbs and sinks. A goat eats what it stands on. Trees grow from leaves on grass near water. A stone peak makes a herd grow faster. No cheese and no hired hand for now. He said yes to all of it, and that it is coming together well.

**Found.** The map was counted: each side is one big land and one small piece, so nobody would need a bridge. It is to be made again as islands. And a stone bridge would have been as good as a wooden one, so stone has to sink.

**Next.** Stock counts and the menu, and nothing more until they have been played.

## 2026-12-21, session 1 continued: what you dig is what you have

**Said.** Yes to all of the last part, and that it is coming together well.

**Came back.** An eighth build. You start with a pick and nothing else. What you dig is counted and what you build is spent. Fire held turns the strip into a menu, with a picture and a number for each of six materials. Grass that is cut gives hay. Wood stops the goat, one cube high. The goat eats hay and leaves. The upper side has forests, with 198 wood in place of 64. Grass gets past a fence, as it now spreads two columns.

**How it got there.**

- The rules for the stock went into an empty slice of the cartridge, and that made room in the one that was full.
- The menu is drawn by the routine that draws the strip, a place at a time. All of it takes 8 frames. When you choose, only the places from the right-most change leftwards are drawn, so the choice shows in two or three.
- For about a second after you dig, the text says what you got and how many you have, and then PICK again.

**Mistakes, found by the tests.**

- How fast grass grew back depended on the moment you started. Grass was looked at every 16 frames, the cursor blinks every 16 frames, and the goat and the grass have a turn only while the cursor is blinked off. In a run where the two fell badly, almost nothing grew. It now goes by the blink.
- A goat shut in tried only three of its four ways, for the same kind of reason: it tried again after a fixed time, and the chance numbers came round in step with that.
- The test of falling through the world tried to dig a hole through the pond and never finished. Water cannot be dug any more.
- The model of the picture put a row of the goat above the top edge. The cartridge was right.

**Open.** Is it a good start, with nothing in hand? Is the menu quick enough, and does it stay away when you only tap?

## 2026-12-22, session 1 continued: the sea comes in

**Asked.** A review of where the game stands, and then other ideas. It is early, and Michael is open to change. The blocks are hard to tell apart, turning the view helps a little, and there could be fewer screens.

**Came back.** The review said it is a sound prototype with nothing to win or lose. Five ideas: a smaller goatherd game, leading goats home, matching a shape, free building, and a rising sea. Michael chose the sea: "we get the Minecraft mechanic, but something different." An open world is cool, but with nothing to do it will be boring. He asked if land could be reclaimed, what there is to manage, how you keep building up as the water rises, or whether you climb a mountain.

**Came back again.** The sea goes out as well as in, each tide a level higher. Low tide is for digging and high tide for holding. Each tide brings sand and driftwood, so you do not run out. A wall that holds wins land. "Tides work."

**Tried.** Still pictures of one island at low and high tide, drawn three ways. The first try was poor: bare sea floor was noise, and the wall hid all the land behind it. Bright tops, dim left walls and black right walls fixed the first. Deeper land behind the wall helped the second.

**Found.** Bigger cubes are much easier to read, but leave room for only three levels above the ground at the back. Five tides, each a level higher, do not fit.

**Open.** Which drawing, how many tides, and what ends low tide. The plan is in `TIDES.md`.

## 2026-12-22, session 1 continued: the tide test

**Asked.** "Let's try C."

**Came back.** A second cartridge, beside the look test: one piece of coast, three tides, earth and stone, one goat. It can be won and lost, the first that can.

**How it got there.**

- The rules were written in Python first, and tried. With nothing built the green squares go from 15 to 17, 8 and 0. A plain earth wall round the high ground ends with 12.
- A cube 16 dots wide makes a strip of the picture exactly a byte wide. That did away with most of the look test's drawing code, so the program was written afresh and not changed over.
- Leaving out the lowest cube's walls gave back the level that the larger cubes had cost.
- The sea leaves grassed earth alone and takes the top off bare earth. So a new wall holds for one tide, and for longer if grass has had time to grow on it.

**Mistakes, found by the tests.** Some frames were too long, as the time set aside for a triangle was less than the slowest needs. After a turn of the view the goat could be left undrawn, where the ground under it looked as it had before.

**Changed on the way.** The goat walked down to the beach while a wall was being built, and drowned outside it. There is no calling it in this test. Now a goat on grass stays on grass while the sea is out.

**Open.** Is it fun? Is there too much earth? Should low tide have a clock?
