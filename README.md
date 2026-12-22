# Cut & Fill

A game of goats and cubes for the **Atari 2600**, seen from above one corner. You look after a herd that eats the grass bare and climbs one step but never two, and you shape the land for it. You dig cubes out of the land and put cubes down, one at a time, and walk from screen to screen across a world of 64. The world has two sides: dig right through it and you come out underneath. No ARM chip in the cartridge: the console's own processor draws every cube. *Cut & Fill* is a working title.

**[Play the tide test](https://cut-and-fill.retroverse.studio/play-tide.html)**, the newest, or [the look test](https://cut-and-fill.retroverse.studio/).

**Status, 2026-12-22:** a new direction is being tried. Dig at low tide, hold at high tide: three tides come in, each a cube higher, and you keep the sea off a goat's grass. [`TIDES.md`](TIDES.md) has the rules, and [`tide-test/`](tide-test/README.md) the cartridge. The rest of this page is about the first direction, the goatherd.

![High tide in the tide test](tide-test/shots/high.png)

**Status, 2026-12-21:** a look test, in its eighth build. You start with nothing: what you dig is yours, and what you build with is spent. Hold fire and a menu shows each material and how many you have. Grass that is cut gives hay, a fence of wood one cube high stops the goat, and some screens are forest. A strip above the cubes shows both worlds from the side at once, with a small figure where you are: standing on top, or hanging underneath. You can walk right round the world, dig, fall through to the under side, lift the cursor to build in the air, and turn the view to see behind things. SELECT held down shows the same place flat, as a plan and two side cuts, and then a map of the whole world. The first goat lives by the pond: it wanders, eats grass, climbs single steps and stays behind a wall two high. Tap fire on it and it follows you, from screen to screen, until you tell it to stay. Put hay beside it and it steps up and eats it. The grass it has eaten grows back. The goal is to fill the world with goats, and that part is not built yet. [`SPEC.md`](SPEC.md) says what is built and what is only planned.

![The first screen: grass, a pond and a tree](look-test/shots/start.png)
![Fire held: the menu above the cubes, with what has been dug so far](look-test/shots/menu.png)
![The goat by the pond](look-test/shots/goat.png)
![The same screen with a stone house built on it by joystick, and a wooden roof](look-test/shots/house.png)
![The under side, a desert with pillars of stone](look-test/shots/under.png)
![The world map](look-test/shots/map.png)

## The web page

The page is in [`site/`](site/) and is published when `main` is pushed. `sh tools/site.sh` brings it up to date: the ROM, the pictures drawn from the game's own cubes by [`tools/site_art.py`](tools/site_art.py), and the pages made from these documents by the studio's [landing kit](https://github.com/retroverse-studios/landing-kit). `sh tools/site.sh check` says what is out of date.

## Read

| File | What |
| --- | --- |
| [`SPEC.md`](SPEC.md) | The game, rule by rule: what is built, what is proposed, and in what order |
| [`TIDES.md`](TIDES.md) | The new direction: hold back the sea. Its rules, and what is open |
| [`tide-test/README.md`](tide-test/README.md) | How to play and build the tide test |
| [`BRIEF.md`](BRIEF.md) | The idea, what the look test found, the name, and the open questions |
| [`look-test/README.md`](look-test/README.md) | How to build and play it, what to look at, and how the drawing works |
| [`PRIOR-ART.md`](PRIOR-ART.md) | The games this one learns from, and their makers |
| [`JOURNAL.md`](JOURNAL.md) | How it came about, step by step |
| [`AI-USE.md`](AI-USE.md) | Which parts generative AI models made, what Michael did, and how the work is checked |

## Who made this, and how

I have followed the Atari 2600 scene for years, mostly from the edges, and I am not an expert on this machine. The people credited in [`PRIOR-ART.md`](PRIOR-ART.md) are. Generative AI models wrote the brief, the code, the tests and the pictures of the cubes, under my direction. [`AI-USE.md`](AI-USE.md) says which parts the models made and how the work is checked.

## Licence

Code under the MIT licence ([`LICENSE`](LICENSE)). Documents and pictures under CC BY-NC-SA 4.0 ([`LICENSE-DOCS`](LICENSE-DOCS)).
