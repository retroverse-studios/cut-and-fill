"""Check the look test in the kit's cycle-exact 6507, beside the model in
tools/blocks.py.

    python3 tests/test_look.py [part...]      (from look-test/, after make)

Parts: build, turn, walk, sheet, world, through, ink, long1, long2. `make test` runs them side by side. A screen's
picture must be the model's dot for dot, and every frame 262 lines.
"""
import os, random, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
KIT = os.path.join(os.path.dirname(ROOT), "kit")
sys.path.insert(0, os.path.join(KIT, "tools"))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from labtest import Lab, report     # noqa: E402
from make_font import G             # noqa: E402
import blocks as B                  # noqa: E402


class Lab2(Lab):
    """The kit's Lab, with the console's TV type switch."""
    bw = False

    def frame(self, stick="", fire=False, reset=False, select=False):
        lines = self.run.frame(stick=stick, fire=fire, reset=reset, select=select, bw=self.bw)
        if lines != 262: self.bad_frames.append((self.n, lines))
        self.n += 1


class Cubes:
    """The cartridge and the model, driven together."""

    def __init__(self):
        self.lab = Lab2(os.path.join(ROOT, "build", "lookcubes.bin"), os.path.join(ROOT, "build", "lookcubes.sym"))
        self.r = []
        self.world = {}                 # the columns of the screens that have been made
        self.made = set()
        self.lab.frames(12)
        self.settle()

    def z(self, n): return self.lab.z(n)

    def settle(self):
        """Wait until the screen is drawn. Returns the frames it took."""
        for n in range(300):
            self.lab.frame()
            if self.z("room") == 1 and self.z("LN") == 64 and self.z("FS") >= (16, 96, 64)[self.z("VMODE")] and not self.z("HN") and not self.z("SN") and not self.z("ACT") and not self.z("TD"):
                if self.z("VMODE") != 2: self.make(self.z("SX"), self.z("SY"))
                return n
        self.r.append((False, "a screen was not finished in 300 frames"))

    def make(self, sx, sy):
        """A screen seen for the first time. Its lowest cubes are those of the screen beneath, if that has been
        seen; and where one is gone, the hole goes right through."""
        if (sx, sy) in self.made: return
        self.made.add((sx, sy))
        for x in range(sx * 8, sx * 8 + 8):
            for y in range(sy * 8, sy * 8 + 8):
                c = B.column(x, y)
                if (x, 63 - y) in self.world:
                    c[0] = self.world[x, 63 - y][0]
                    if not c[0]: c = [0] * 8
                self.world[x, y] = c

    def cube(self, x, y):
        """The model's column at x, y of the world."""
        return self.world.get((x, y)) or B.column(x, y)

    def put(self, x, y, z, m):
        """Change a cube of the model."""
        self.world[x, y][z] = m
        if z == 0 and (x, 63 - y) in self.world:
            if m: self.world[x, 63 - y][0] = m
            else: self.world[x, 63 - y] = [0] * 8

    def at(self, i, j):
        """The column of the world seen at i, j."""
        x, y = [(i, j), (j, 7 - i), (7 - i, 7 - j), (7 - j, i)][self.z("TURN")]
        return self.z("SX") * 8 + x, self.z("SY") * 8 + y

    def want(self):
        if self.z("VMODE") == 2:
            return B.world_map(lambda x, y: B.top_of(self.cube(x, y)))
        col = [[self.cube(*self.at(i, j)) for j in range(8)] for i in range(8)]
        return B.sheet(col, self.z("CX"), self.z("CY")) if self.z("VMODE") else B.render(col)

    def got(self):
        """The picture with the cursor's cube blinked off."""
        for _ in range(60):
            if not self.z("SHOWN") and not self.z("HN") and not self.z("SN") and self.z("FS") >= (16, 96, 64)[self.z("VMODE")]: break
            self.lab.frame()
        return {p for p in self.lab.picture() if p[1] < B.ROWS}

    def same(self, what):
        g, w = self.got(), self.want()
        self.r.append((g == w, f"{what}: the picture is the model's, {len(w)} dots" + ("" if g == w else f"; {len(g ^ w)} DIFFER")))

    def check(self, ok, what): self.r.append((bool(ok), what))

    def hold(self, stick):
        """Fire held, then a push: chooses or lifts."""
        for s in ("", stick, stick, "", ""): self.lab.frame(s, fire=True)
        self.lab.frames(4)

    def tool(self, m):
        while self.z("TOOL") != m: self.hold("R")

    def look(self):
        """SELECT held: the next way of looking."""
        for _ in range(26): self.lab.frame(select=True)
        self.lab.frames(3)
        return self.settle()

    def change(self, m):
        """Fire, on the cartridge and in the model."""
        z = self.z("CZ"); at = self.at(self.z("CX"), self.z("CY")); x = self.cube(*at)
        t = self.z("TOOL")
        assert t == m
        if t == 0 or x[z] in (0, B.WATER): self.put(*at, z, t)
        self.tap()

    def tap(self):
        self.lab.press(fire=True)
        self.settle()

    def go(self, i, j):
        while self.z("CX") != i: self.lab.press("R" if self.z("CX") < i else "L")
        while self.z("CY") != j: self.lab.press("D" if self.z("CY") < j else "U")

    def text(self): return self.lab.text(74, G)

    def done(self):
        self.lab.finish(self.r)
        return self.r


def build():
    c = Cubes()
    c.same("at the start")
    c.check(c.text() == "GRASS       E4 OVER  3 N", f"the line of text: {c.text()!r}")
    c.go(2, 5); c.tool(B.BRICK)
    col = c.cube(*c.at(2, 5))
    top = max(z for z in range(8) if col[z])
    n = 0
    for z in range(8):
        if col[z] in (B.AIR, B.WATER): col[z] = B.BRICK; n += 1; c.tap()
    c.check(c.z("CZ") == 7, f"a tower of {n} bricks reaches the top: level {c.z('CZ')}")
    c.same("with the tower")
    c.tap(); c.same("one more tap changes nothing")
    c.go(6, 5); c.tool(B.PICK if hasattr(B, "PICK") else 0)
    col = c.cube(*c.at(6, 5))
    for z in range(7, 0, -1):
        if col[z]: col[z] = B.AIR; c.tap()
    c.check(c.z("CZ") == 0, f"the pick digs to the lowest cube: level {c.z('CZ')}")
    c.same("a shaft")
    # a bridge: a cube with nothing under it
    c.tool(B.WOOD); c.go(4, 5)
    c.lab.frames(2)
    for _ in range(3): c.hold("U")
    z = c.z("CZ"); c.check(c.z("LIFT"), f"fire held and up lifts the cursor: level {z}")
    for i in (4, 5, 6):
        c.go(i, 5); c.check(c.z("CZ") == z, "it stays at its level")
        x = c.cube(*c.at(i, 5))
        if x[z] in (0, B.WATER): x[z] = B.WOOD
        c.tap()
    c.same("a bridge in the air")
    for m in range(1, 9):
        c.tool(m); c.go(m - 1, 1)
        z = c.z("CZ"); x = c.cube(*c.at(m - 1, 1))
        if x[z] in (0, B.WATER): x[z] = m
        c.tap()
    c.same("all eight materials")
    return c.done()


def turn():
    c = Cubes()
    c.go(1, 6); c.tool(B.STONE)
    for _ in range(3):
        z = c.z("CZ"); c.cube(*c.at(1, 6))[z] = B.STONE; c.tap()
    here = c.at(c.z("CX"), c.z("CY"))
    for n in range(4):
        c.lab.press(select=True); c.lab.frames(3); f = c.settle()
        c.check(c.at(c.z("CX"), c.z("CY")) == here, f"turned: the cursor is on the same column, and the view took {f} frames")
        c.same(f"seen from the {'NESW'[c.z('TURN')]} corner")
    return c.done()


def walk():
    """Off every edge, from every corner."""
    c = Cubes()
    for t in range(4):
        for d, (dx, dy) in zip("RDLU", [(1, 0), (0, 1), (-1, 0), (0, -1)]):
            i, j = c.z("CX"), c.z("CY")
            if d in "RL": c.go(7 if d == "R" else 0, j)
            else: c.go(i, 7 if d == "D" else 0)
            x0, y0 = c.at(c.z("CX"), c.z("CY")); x1, y1 = c.at(c.z("CX") - dx, c.z("CY") - dy)
            c.lab.press(d); c.lab.frames(3); c.settle()
            now = c.at(c.z("CX"), c.z("CY"))
            c.check(now == ((2 * x0 - x1) % 64, (2 * y0 - y1) % 64), f"off the {d} edge from corner {'NESW'[t]}: the next column of the world, {now}")
            c.same("there")
        c.lab.press(select=True); c.lab.frames(3); c.settle()
    for _ in range(9 * 8):
        c.lab.press("R")
        if c.z("LN") < 64 or c.z("FS") < 16: c.settle()
    c.same("after 72 columns east, more than once round the world")
    c.lab.press(reset=True); c.lab.frames(20); c.settle()
    c.world = {}; c.made = set(); c.make(c.z("SX"), c.z("SY")); c.same("after RESET")
    return c.done()


def sheet():
    c = Cubes()
    f = c.look(); c.check(c.z("VMODE") == 1, f"SELECT held opens the sheet, in {f} frames"); c.same("the sheet")
    c.go(5, 2); c.same("with the cursor moved")
    c.tool(B.BRICK)
    for _ in range(3): c.change(B.BRICK)
    c.same("a tower built on the sheet")
    c.go(3, 6); c.tool(0); c.change(0); c.change(0); c.same("a pit dug on it")
    c.lab.press(select=True); c.lab.frames(3); c.settle(); c.same("turned")
    c.go(7, 4); c.lab.press("R"); c.lab.frames(3); c.settle(); c.same("the next screen")
    c.look(); c.look(); c.check(c.z("VMODE") == 0, "held twice more: the cubes again"); c.same("the cubes")
    return c.done()


def world():
    c = Cubes()
    c.go(2, 2); c.tool(B.BRICK)
    for i in (2, 3, 4): c.go(i, 2); c.change(B.BRICK)
    c.look(); f = c.look(); c.check(c.z("VMODE") == 2, f"held twice: the world map, drawn in {f} frames")
    c.same("the map, with what was built")
    c.check(c.text() == "THE WORLD   E4 OVER     ", f"its text: {c.text()!r}")
    for d in "RRDDL": c.lab.press(d)
    c.settle(); c.same("the frame moved about")
    c.check((c.z("SX"), c.z("SY")) == (5, 5), "to screen F3 of the under side"); c.check(c.text()[12:].strip() == "F3 UNDER", c.text())
    c.lab.press(fire=True); c.lab.frames(3); c.settle()
    c.check(c.z("VMODE") == 0, "fire goes there"); c.same("the cubes there")
    return c.done()


def through():
    """Digging right through the world, from every corner, and what the two sides share."""
    c = Cubes()
    for t in range(4):
        i, j = 5 - t % 2, 6 - t
        c.go(i, j); c.tool(0)
        here = c.at(i, j)
        while c.cube(*here)[0]: c.change(0)
        c.same("a hole right through")
        c.lab.press(fire=True); c.lab.frames(3); f = c.settle()
        now = c.at(c.z("CX"), c.z("CY"))
        c.check(now == (here[0], 63 - here[1]), f"the pick again: through to {now} on the under side, in {f} frames")
        c.check(not any(c.cube(*now)), "and the hole is there too"); c.same("the under side")
        c.tool(B.WOOD); c.change(B.WOOD); c.same("the hole stopped up from beneath")
        c.lab.press(select=True); c.lab.frames(3); c.settle()
        c.tool(0); c.change(0); c.change(0) if any(c.cube(*now)) else None
        c.same("and opened again, seen from the next corner")
        c.tool(B.STONE)
        c.hold("D"); c.lab.frames(3); c.settle()
        c.check(c.at(c.z("CX"), c.z("CY")) == here, "a push down goes back up, whatever is in hand"); c.same("the upper side")
    c.look(); c.same("the sheet, with a hole in the plan"); c.look(); c.same("the map, with holes")
    return c.done()


def ink():
    """The one colour of the picture."""
    c = Cubes()
    c.check(c.z("INK") == 0xCC, f"the upper side is green: ${c.z('INK'):02X}")
    c.look(); c.look()
    for _ in range(2): c.lab.press("D")
    c.lab.press(fire=True); c.lab.frames(3); c.settle()
    c.check(c.z("INK") == 0x2C and c.z("SY") == 5, f"the under side is gold: ${c.z('INK'):02X}"); c.same("the under side")
    c.lab.bw = True; c.lab.frames(3); c.check(c.z("INK") == 0x0E, "TV type at black and white: white"); c.same("and the same picture")
    c.go(5, 5); c.tool(B.STONE)
    for _ in range(3): c.change(B.STONE)
    c.same("a tower and its shadow")
    c.tool(0); c.change(0); c.change(0); c.same("and with less of it, less shadow")
    return c.done()


def long1(): return long(2600)
def long2(): return long(1977)


def long(seed):
    """A long random play: every so often the picture must still be right."""
    c = Cubes(); rnd = random.Random(seed)
    for n in range(120):
        a = rnd.random()
        if a < .45: c.lab.press(rnd.choice("RDLU")); c.settle()
        elif a < .6: c.hold(rnd.choice("RL"))
        elif a < .66: c.hold(rnd.choice("UD"))
        elif a < .69: c.lab.press(select=True); c.lab.frames(3); c.settle()
        elif a < .72:
            c.look()
            if c.z("VMODE") == 2: c.same("the map on the way"); c.look()
        else:
            c.settle()
            if c.z("TOOL") == 0 and not c.cube(*c.at(c.z("CX"), c.z("CY")))[0]: c.tap(); continue      # through
            c.change(c.z("TOOL"))
        if n % 24 == 23: c.settle(); c.same(f"after {n + 1} random moves, screen {c.z('SX')},{c.z('SY')}")
    return c.done()


if __name__ == "__main__":
    parts = sys.argv[1:] or ["build", "turn", "walk", "sheet", "world", "through", "ink", "long1", "long2"]
    r = []
    for p in parts: r += [(ok, f"{p}: {t}") for ok, t in globals()[p]()]
    report(r)
