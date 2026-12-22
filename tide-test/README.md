# The tide test

A small cartridge that asks one question: is it fun to hold back the sea? One piece of coast, three tides, earth, stone and one goat. The rules are in [`../TIDES.md`](../TIDES.md#the-first-test).

![Low tide: the shore is bare](shots/low.png)
![High tide, with an earth wall round the high ground](shots/high.png)

## Play it

[In the browser](https://cut-and-fill.retroverse.studio/play-tide.html), or `make run` here for Stella.

| | |
| --- | --- |
| Stick | Moves the cursor |
| Fire | Digs, or puts down what is in hand |
| Fire held, left and right | Chooses: PICK, EARTH, STONE, LET SEA IN |
| Fire held, up and down | Turns the view a quarter, as SELECT does (F1 in Stella) |
| RESET (F2) | Starts again. So does fire, when a game is over |
| Left difficulty | B a solid picture that flickers, A a steady one with dark lines |

The line of text says how high the ground is under the cursor, and how high the sea will come next.

## How the drawing works

A cube is 16 dots wide, so the picture falls into 12 strips of 8 dots. That is one byte of the picture, so nothing has to be shifted, as it does in the look test. In a strip there is a triangle every 4 rows, and each shows half of one face of one cube. The program follows the line of sight down through the land for each, and keeps a note of what each triangle shows. When the sea moves, only those that change are drawn.

`make -j8 test` plays it beside the model in `tools/tide.py`: every rule, count and dot.
