# Cut & Fill, the look test: one screen of cubes, seen from above a corner.
# `make` builds it, `make test` checks it in the kit's cycle-exact 6507,
# `make run` plays it in Stella, `make shot` saves a screenshot.

NAME     := lookcubes
KIT      := ../kit
ROM      := build/$(NAME).bin
GEN      := build/gen
DASM_INC := $(shell dirname $$(dirname $$(readlink -f $$(which dasm))))/machines/atari2600
PY       := python3
SRC      := $(wildcard src/*.asm src/*.inc src/rooms/*.inc $(KIT)/src/*.inc)
TABLES   := $(GEN)/font.inc $(GEN)/flat.inc
SLICES   := 16
CHECK    := $(HOME)/.claude/skills/atari-2600/scripts/check.mjs

all: $(ROM)

$(GEN)/font.inc: $(KIT)/tools/make_font.py
	@mkdir -p $(GEN)
	$(PY) $(KIT)/tools/make_font.py $@
$(GEN)/flat.inc: tools/blocks.py
	@mkdir -p $(GEN)
	$(PY) tools/blocks.py $(GEN)

# The ROM must be exactly SLICES x 2K.
$(ROM): $(SRC) $(TABLES)
	dasm src/main.asm -Isrc -I$(KIT)/src -I$(GEN) -I$(DASM_INC) -f3 -v0 -o$@ -lbuild/$(NAME).lst -sbuild/$(NAME).sym
	@size=$$(wc -c < $@); want=$$(( $(SLICES) * 2048 )); if [ $$size -ne $$want ]; then echo "FAIL: ROM is $$size bytes, not $$want"; exit 1; fi

# The parts do not depend on each other: `make -j8 test` runs them at once.
test: test-build test-turn test-walk test-sheet test-world test-through test-ink test-goat1 test-goat2 test-goat3 test-pen test-bridge test-follow test-stay test-grow test-stock test-menu test-fence test-food test-side test-steady test-long1 test-long2 test-long3
test-%: $(ROM)
	$(PY) tests/test_look.py $*

run: $(ROM)
	stella -bs 3E $(ROM)

# A ROM that opens on the sheet (1) or the map (2), for pictures: the checker has no SELECT.
build/open%.bin: $(ROM)
	dasm src/main.asm -Isrc -I$(KIT)/src -I$(GEN) -I$(DASM_INC) -f3 -v0 -DOPEN_ON=$* -o$@

# The same with 99 of everything, to build a scene for a picture.
build/stock.bin: $(ROM)
	dasm src/main.asm -Isrc -I$(KIT)/src -I$(GEN) -I$(DASM_INC) -f3 -v0 -DSTOCK_ON=153 -o$@

shot: $(ROM)
	node $(CHECK) $(ROM) --cart 3E --frames 200 --shots 198,199
	$(PY) tools/shot.py build/$(NAME)-f198.png build/$(NAME)-f199.png build/shot.png

.DELETE_ON_ERROR:
.PHONY: all test run shot
