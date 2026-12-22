#!/bin/sh
# Brings the web page up to date: the ROM, the pictures, and the pages made
# from the markdown. Needs the landing kit beside this project.
#     sh tools/site.sh          build
#     sh tools/site.sh check    say what is out of date, and change nothing
cd "$(dirname "$0")/.." || exit 1
make -C look-test > /dev/null && make -C tide-test > /dev/null || exit 1
if [ "$1" = check ]; then
    cmp look-test/build/lookcubes.bin site/cut-and-fill.bin && cmp tide-test/build/tidecubes.bin site/tide-test.bin && cmp tide-test/shots/high.png site/assets/tide-high.png || exit 1
    for n in house sheet map under menu; do cmp "look-test/shots/$n.png" "site/assets/$n.png" || exit 1; done
    exec node ../landing-kit/pages.mjs check
fi
cat look-test/build/lookcubes.bin > site/cut-and-fill.bin
cat tide-test/build/tidecubes.bin > site/tide-test.bin
cat tide-test/shots/high.png > site/assets/tide-high.png
for n in house sheet map under menu; do cat "look-test/shots/$n.png" > "site/assets/$n.png"; done
python3 tools/site_art.py
node ../landing-kit/pages.mjs
