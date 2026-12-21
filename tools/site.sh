#!/bin/sh
# Brings the web page up to date: the ROM, the pictures, and the pages made
# from the markdown. Needs the landing kit beside this project.
#     sh tools/site.sh          build
#     sh tools/site.sh check    say what is out of date, and change nothing
cd "$(dirname "$0")/.." || exit 1
make -C look-test > /dev/null || exit 1
if [ "$1" = check ]; then
    cmp look-test/build/lookcubes.bin site/cut-and-fill.bin || exit 1
    for n in house sheet map under menu; do cmp "look-test/shots/$n.png" "site/assets/$n.png" || exit 1; done
    exec node ../landing-kit/pages.mjs check
fi
cat look-test/build/lookcubes.bin > site/cut-and-fill.bin
for n in house sheet map under menu; do cat "look-test/shots/$n.png" > "site/assets/$n.png"; done
python3 tools/site_art.py
node ../landing-kit/pages.mjs
