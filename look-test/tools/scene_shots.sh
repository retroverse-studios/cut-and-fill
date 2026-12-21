#!/bin/sh
# Pictures of the cartridge in shots/: the first screen, and a house built on it by joystick.
cd "$(dirname "$0")/.." && python3 tools/build_scene.py > build/scene.txt 2>/dev/null
N=$(tr ' ' '\n' < build/scene.txt | tail -1 | sed 's/.*-//'); F=$((N + ${LATE:-40}))
node ~/.claude/skills/atari-2600/scripts/check.mjs build/lookcubes.bin --cart 3E --frames $((F + 4)) \
     --shots 128,129,$F,$((F + 1)) $(cat build/scene.txt) < /dev/null | grep "TIMING"
python3 tools/shot.py build/lookcubes-f128.png build/lookcubes-f129.png shots/start.png
python3 tools/shot.py build/lookcubes-f$F.png build/lookcubes-f$((F + 1)).png shots/house.png
