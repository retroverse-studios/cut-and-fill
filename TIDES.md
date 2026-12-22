# The tide game

A new direction for Cut & Fill, talked through on 2026-12-22. **None of it is in the cartridge.** The goatherd game in [`SPEC.md`](SPEC.md) is what the look test plays, and it stays as it is until this has been tried.

**Dig at low tide, hold at high tide, and win land back from the sea for your goats.**

Michael chose the rising sea from several ideas, and said yes to tides that go in and out. The details below are proposals, and the numbers are guesses.

## Why change

The goatherd game has a world to walk through and, so far, nothing you must do in it. The blocks are also hard to tell apart. A sea that comes up gives a reason to build from the first minute, and its edge shows how high everything is.

## One round

1. **Low tide.** The sea floor is bare. Dig it, build, and pick up what washed in.
2. **Warning.** The strip above the picture shows how high the next tide will come.
3. **High tide.** The sea comes in from the edges to that level, and goes anywhere it can reach. A gap in a wall lets it in.
4. **The sea goes out.** Mend and build higher. The next tide is a level higher.

An island is about five tides. Hold through the last and it is saved.

## The rules

- **Digging moves ground, and makes none.** New sand and driftwood come in with each tide, so you do not run out.
- **Land can be won back.** Wall off some sea floor at low tide. If the wall holds, the ground behind it stays dry and turns to grass.
- **The hill is the last resort.** It is safe, but bare rock with nothing to eat.
- **Goats are the score.** They need grass, and more grass feeds more of them.

| | Where it comes from | What it is for |
| --- | --- | --- |
| Earth | Digging, and the shore after a tide | Raising land and growing grass. A wall of it facing the sea loses cubes each tide |
| Stone | Inside the hill, and there is only so much | Walls the sea cannot wash away. Digging it takes away your safe hill |
| Wood | Driftwood, and a few trees | Fences and bridges |

## The world

A chain of about eight islands, in place of 64 screens. A saved island stays green on the map, and some of its goats go with you to the next. The world's second side is set aside for now. It could come back: dig right through, and the water drains out below.

## Telling the blocks apart

![One island at low and high tide, drawn three ways](look-test/shots/mock-tide.png)

Still pictures from [`look-test/tools/mock_tide.py`](look-test/tools/mock_tide.py), not from a cartridge. In B and C the tops are bright, the left walls dim, and the right walls black except for a corner line, whatever a cube is made of. The top tells what it is.

- **A** is the look test's own drawing. Bare sea floor turns to noise, as its tops and its walls look alike.
- **B** has the same size of cube with plain sides.
- **C** has plain sides and cubes a third larger, 6 by 6 columns to a screen. It is the easiest to read. The cost: only three levels fit above the ground at the back of the screen, where there are four now, so a hill of four is cut off at the top. Five tides, each a level higher, do not fit as the picture stands. The drawing code would have to be made again for the new size.

A wall hides the ground just behind it, in all three. Reclaimed land has to be at least two columns deep to be seen, or you turn the view.

## What to try first

One island, a few tides, earth and stone only, and one goat. If holding back the sea is no fun, stop there.

## Open

1. Which way of drawing: A, B or C?
2. How many tides, and does each have to be a whole level higher?
3. Does low tide end after a time, or when you say you are ready?
