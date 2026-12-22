# How AI was used to make Cut & Fill

Some people in the Atari 2600 scene would rather not play or support games made with AI. This page is here so they can decide with the facts in front of them. It will be updated as the game is built.

## Where the project is

Two test cartridges. The look test draws a world of cubes with a goat in it, and lets you build. The tide test is a short game of holding back the sea. Both play on the [web page](https://cut-and-fill.retroverse.studio/). There is no manual or painting yet.

## What generative AI models did

- **Design.** Wrote the brief, the specification, the plan for a tide game, the prior-art list and the README, worked out the game from the idea of a goat farmer, chose the size of a cube, a screen and the world, and proposed the name Cut & Fill.
- **Code.** Wrote the 6507 assembly of both tests, and the Python model of the world and the view that makes its tables.
- **Pictures in the game.** The patterns of the eight materials, the colours, and the shape of the land, all written as sums. The goat's three pictures and the seven in the menu, drawn dot by dot.
- **Web page.** Wrote the page and its words, and the script that draws its pictures from the game's own cubes.
- **Sound.** Chose the numbers of the three sounds.
- **Tests.** Wrote the tests described below.

More than one model may be used as the work goes on.

## What I did

I brought the idea: a block-building game for the 2600, seen in three dimensions as some of the old games were, on many screens that grow into a full world, and a sister to Lot & Block. After playing the first build I asked for a map of the world and for flat views, from the top and from the side, because heights and holes were hard to read. I also suggested using every second TV line to get more colour, which was tried with two and with three; I found it made the cubes harder to read, and asked for one colour with a different texture for each material. I asked whether the world is flat or round, and chose the one with two sides. I also said that a hole should show as the absence of any colour. I wanted an open world with something in it to interact with and a reason to play, and had the idea that you are a farmer of goats, with the size of the goat standing for the number in the herd. I read the name as the goat cutting the grass and us filling the world with goats, and chose that as the goal of the game. I asked for the side view of both worlds above the cubes, and for a menu on fire held. I asked what each material is for, and agreed to a use for each: hay from cut grass, wood for fences, leaves that grow into trees, stone for goats to climb. That what you dig is your stock, that a small goat stands for a small herd, and that trees should be grown are mine too. I later said an open world with nothing to do in it would be boring, and chose a rising sea, with tides, as the direction to try next, and picked the larger cubes with plain sides from three drawings. I asked that it not be a clone of Minecraft, and that the games it learns from be named.

I am a long-time watcher of the 2600 scene who makes things with AI. I am not an expert on this machine. The people credited in [`PRIOR-ART.md`](PRIOR-ART.md) are.

## What AI did not make

The games this one learns from, credited with their makers in [`PRIOR-ART.md`](PRIOR-ART.md), and the ways of drawing on this machine that the 2600 scene's programmers worked out. The [dasm](https://dasm-assembler.github.io/) assembler and the [Stella](https://stella-emu.github.io/) emulator. The web page plays the game in [6502.ts](https://github.com/6502ts/6502.ts) by Christian Speckner. The lab kit under the look test is this studio's own, made the same way as this game.

## How the work is checked

- I play the builds: in Stella, in the browser, and from a Harmony cartridge on a real Atari 2600, early in the build and again when a game is finished. I also have an UnoCart and a Wi-Fi cartridge and plan to test on those. I played the first look test on 2026-12-21: moving the cursor works, I like turning the view, and it was hard to see how high or deep something was. The shadows, the flat views and the map were made because of that.
- I check the work by playing it. I do not review the code line by line; the automated checks below do that job.
- A script plays the look test in a cycle-exact model of the 6507: it builds towers, digs shafts, bridges a gap, turns the view, walks off every edge from every corner, builds and digs on the flat sheet, travels by the world map, falls through the world and climbs back, pens the goat in with stone and with wood, feeds it hay and leaves, digs under it, counts what is dug and spent, opens the menu and chooses from it, leads it over a bridge and over the edges of the screen, looks for places it cannot follow, waits for grass to grow back, leaves the goat to wander, and makes 360 random moves. Every step and meal of the goat, and every patch of new grass, is checked against the rules. Each time, the picture and the strip above it must match a model written in Python, dot for dot, and every frame must be 262 TV lines.

- Another script plays the tide test the same way: it digs and builds, turns the view, loses by doing nothing, wins by building a wall, drowns a goat, and plays three games by chance. The land, the counts and every dot of the picture must match a model written in Python.

Mistakes may remain. If you find one, please [open an issue](https://github.com/retroverse-studios/cut-and-fill/issues) or send a pull request.

## The project history

The commits carry a co-author line that names the model which helped. Treat the whole of *Cut & Fill* as made with AI help.

More of this kind of work is at [2600.retroverse.studio](https://2600.retroverse.studio/) and [worlds.retroverse.studio](https://worlds.retroverse.studio/), and the way of working is the subject of the book [*Design the Game, Direct the AI*](https://michael-borck.github.io/design-the-game-direct-ai/).
