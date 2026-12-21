#!/bin/sh
# Pictures of the cartridge in shots/, played by joystick in the checker's
# emulator. Each is two neighbouring frames joined, as the eye joins them.
cd "$(dirname "$0")/.." || exit 1
make build/open1.bin build/open2.bin > /dev/null 2>&1
shoot() {       # name, ROM, frame, presses
    cp "$2" "build/$1.bin"
    node ~/.claude/skills/atari-2600/scripts/check.mjs "build/$1.bin" --cart 3E --frames $(($3 + 4)) \
         --shots $3,$(($3 + 1)) $4 < /dev/null | grep TIMING
    python3 tools/shot.py "build/$1-f$3.png" "build/$1-f$(($3 + 1)).png" "shots/$1.png"
}
last() { tr ' ' '\n' < "$1" | tail -1 | sed 's/.*-//'; }
shoot start build/lookcubes.bin 110 "" &
shoot map build/open2.bin 296 "" &
(python3 tools/build_scene.py > build/house.txt 2>/dev/null
 shoot house build/lookcubes.bin $(($(last build/house.txt) + 40)) "$(cat build/house.txt)") &
(SCENE=tower python3 tools/build_scene.py > build/tower.txt 2>/dev/null
 F=$(($(last build/tower.txt) + 40))
 shoot tower build/lookcubes.bin $F "$(cat build/tower.txt)") &
wait
