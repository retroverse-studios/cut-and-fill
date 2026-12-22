# The tide game

A new direction for Cut & Fill, talked through on 2026-12-22. A [first test of it](#the-first-test) can be played. The goatherd game in [`SPEC.md`](SPEC.md) is what the look test plays, and it stays as it is.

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
- **C** has plain sides and cubes a third larger, 6 by 6 columns to a screen. It is the easiest to read, and the one chosen. In this picture only three levels fit above the ground at the back of the screen, where there are four now, so a hill of four is cut off at the top.

A wall hides the ground just behind it, in all three. Reclaimed land has to be at least two columns deep to be seen, or you turn the view.

## The first test

Michael chose C on 2026-12-22, and the first test was built the same day, in [`tide-test/`](tide-test/README.md). **[Play it](https://cut-and-fill.retroverse.studio/play-tide.html).** It is one piece of coast, three tides, earth, stone and one goat. If holding back the sea is no fun, stop there.

These are its rules, all built:

- The sea comes in from the two outer edges, to 2, then 3, then 4 cubes high. It goes anywhere lower that it can reach.
- Low tide has no clock. LET SEA IN is one of the things to have in hand, and fire does it.
- As the sea goes out it takes the top cube off bare earth it was level with. Grass holds earth, stone does not wash away, and earth a cube higher is safe.
- The holes dug in the shore are filled again, so there is more earth after each tide.
- Grass the sea has covered dies. Then grass spreads one square, over dry earth.
- The goat stays on grass while the sea is out. While the sea comes in it climbs if it can.
- You lose if the goat is caught by the sea, or if fewer than 4 squares are green after a tide. With nothing built, the 15 at the start go to 17, 8 and 0. A plain wall of earth round the high ground ends with 12.
- There are no caves or roofs. A column is a height, which makes the drawing simpler and the land easier to read.

The picture now leaves out the lowest cube's walls, so four levels fit at the back and not three.

## Open

1. Is it fun? Is it too easy, with earth so plentiful?
2. Should low tide have a clock?
3. What next: wood and driftwood, more goats, or a second island?
