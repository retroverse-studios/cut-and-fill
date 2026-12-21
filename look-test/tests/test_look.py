"""Check the look test in the kit's cycle-exact 6507, beside the model in
tools/blocks.py.

    python3 tests/test_look.py [part...]      (from look-test/, after make)

Parts: build, turn, walk, sheet, world, through, ink, goat1 to goat3, pen, bridge, follow, stay, grow, stock, menu, fence, food, side, steady, long1 to long3. `make test` runs them side by side. A screen's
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
    after = None                        # called after every frame

    def frame(self, stick="", fire=False, reset=False, select=False):
        lines = self.run.frame(stick=stick, fire=fire, reset=reset, select=select, bw=self.bw)
        if lines != 262: self.bad_frames.append((self.n, lines))
        self.n += 1
        if self.after: self.after()


class Cubes:
    """The cartridge and the model, driven together."""

    def __init__(self, goat=False, have=99):
        """have: how many of each material to start with. The game itself starts with none."""
        self.lab = Lab2(os.path.join(ROOT, "build", "lookcubes.bin"), os.path.join(ROOT, "build", "lookcubes.sym"))
        self.r = []
        self.world = {}                 # the columns of the screens that have been made
        self.made = set()
        self.steps = []; self.meals = 0; self.falls = 0; self.grown = []; self.comes = []; self.here = None; self.with_goat = goat
        while self.z("room") != 1: self.lab.frame()                 # the world has been cleared
        if not goat: self.lab.m.ram[self.lab.sym["GOS"] & 0x7F] = 63       # it waits, far away
        self.stock = {m: have for m in B.TOOLS[1:]}
        for m in self.stock: self.lab.m.e3ram[18][0x100 + 4 * m] = have // 10 * 16 + have % 10
        self.settle()
        self.was = self.goat(); self.lab.after = self.watch

    def z(self, n): return self.lab.z(n)

    def have(self):
        """The counts as the cartridge keeps them."""
        return {m: int(f"{self.lab.m.e3ram[18][0x100 + 4 * m]:x}") for m in B.TOOLS[1:]}

    def settle(self):
        """Wait until the screen is drawn. Returns the frames it took."""
        for n in range(300):
            self.lab.frame()
            if self.z("room") == 1 and self.z("LN") == 64 and self.z("FS") >= (16, 96, 64)[self.z("VMODE")] and not self.z("HN") and not self.z("SN") and not self.z("ACT") and not self.z("TD") & (3 if self.z("VMODE") else 127):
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

    # The goat. The cartridge moves it by chance, so the model does not say what it will do; it says what it may.
    def goat(self):
        """Where it is: its column of the world as seen from the corner now, its level, and what it is at."""
        p = self.z("GOP"); s = self.z("GOS") & 63
        x, y = [(i, j) for i, j in [(p & 7, p >> 4)]][0]
        t = self.z("TURN")
        x, y = [(x, y), (y, 7 - x), (7 - x, 7 - y), (7 - y, x)][t]
        return (s % 8 * 8 + x, s // 8 * 8 + y), self.z("GOZ"), self.z("GOM") & 7

    def ram(self):
        """The screen shown, as the cartridge keeps it: 256 bytes, 4 a column, two cubes a byte."""
        s = self.z("SY") * 8 + self.z("SX")
        return s, bytes(self.lab.m.e3ram[2 + s // 4][s % 4 * 256:s % 4 * 256 + 256])

    def grass(self):
        """What the cartridge has changed in the world: where dirt has become grass, may it?"""
        s, now = self.ram()
        if self.here and self.here[0] == s and self.here[1] != now:
            for n in range(64):
                a, b = self.here[1][n * 4:n * 4 + 4], now[n * 4:n * 4 + 4]
                if a == b: continue
                at = s % 8 * 8 + n % 8, s // 8 * 8 + n // 8; c = self.cube(*at)
                new = [b[z // 2] >> z % 2 * 4 & 15 for z in range(8)]
                if new == c: continue                               # what the test, or the goat, has just done
                z = next(z for z in range(8) if new[z] != c[z])
                by = [(at[0] + i, at[1] + j) for i in range(-2, 3) for j in range(-2, 3) if 0 < abs(i) + abs(j) < 3 and (at[0] + i) // 8 == s % 8 and (at[1] + j) // 8 == s // 8]
                ok = c[z] == B.DIRT and new[z] == B.GRASS and B.height(c) == z + 1 and any(B.top_of(self.cube(*q)) == B.GRASS for q in by) \
                    and not (self.z("GOK") < 128 and self.goat()[0] == at)
                c[z] = new[z]; self.grown.append(at)
                if not ok or new != c: self.r.append((False, f"the world changed at {at}: {c} is now {new}"))
        self.here = s, now

    def watch(self):
        """After every frame: has the goat done something it may not? Has the grass?"""
        if self.z("LN") < 64 or self.z("FS") < 1: self.here = None; self.look0 = None; return
        if self.with_goat: self.watch_goat()
        self.grass()

    def watch_goat(self):
        if self.goat()[2] == 7: return                              # on its way over an edge
        (at, z, m), (at0, z0, m0) = self.goat(), self.was
        self.was = at, z, m
        if m0 == 2 and m == 6:                                      # it has eaten
            c = self.cube(*at)
            if c[z - 1] not in (B.GRASS, B.HAY, B.LEAF) or c[z - 1] != B.GRASS and z < 2: self.r.append((False, f"it ate {B.NAMES[c[z - 1]]} at {at}"))
            self.ate = getattr(self, "ate", []) + [c[z - 1]]
            self.world[at][z - 1] = B.DIRT if c[z - 1] == B.GRASS else B.AIR; self.meals += 1
        if (at, z) == (at0, z0): return
        c, c0 = self.cube(*at), self.cube(*at0)
        if m0 == 7 or (at[0] // 8, at[1] // 8) != (at0[0] // 8, at0[1] // 8):       # it has come over an edge
            ok = abs(z - z0) <= 2 and not c[z] and c[z - 1] not in (B.AIR, B.WATER) and not (c[z - 1] == B.WOOD and z > z0)
            self.comes.append((at0, at))
            if not ok: self.r.append((False, f"it may not come from {at0} level {z0} to {at} level {z}: {c}"))
            return
        if at == at0:
            self.falls += 1; ok = z == z0 - 1 and not c[z]
        else:
            near = abs(at[0] - at0[0]) + abs(at[1] - at0[1]) == 1 and at[0] // 8 == at0[0] // 8 and at[1] // 8 == at0[1] // 8
            ok = near and abs(z - z0) <= 1 and not c[z] and c[z - 1] not in (B.AIR, B.WATER) and not (c[z - 1] == B.WOOD and z > z0)
            self.steps.append((at0, z0, at, z))
        if not ok: self.r.append((False, f"it may not go from {at0} level {z0} to {at} level {z}: {c0} {c}"))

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
        if self.z("VMODE"): return B.sheet(col, self.z("CX"), self.z("CY"))
        goat = None
        if self.z("GOS") & 63 == self.z("SY") * 8 + self.z("SX"):
            i, j, z = self.z("GOP") & 7, self.z("GOP") >> 4, self.z("GOZ")
            goat = i, j, z, self.z("GOF") // 30, self.z("GOS") > 127
        return B.render(col, goat)

    def got(self):
        """The picture with the cursor's cube blinked off."""
        for _ in range(120):
            if not (self.z("TD") and not self.z("VMODE")) and not self.z("SHOWN") and not self.z("HN") and not self.z("SN") and not self.z("GOR") and self.z("FS") >= (16, 96, 64)[self.z("VMODE")]: break
            self.lab.frame()
        if self.z("VMODE"): return {p for p in self.lab.picture() if p[1] < B.ROWS}
        text = lambda x, y: y >= 74 and (x < 32 or x >= 72) or 68 <= y < 74 and x < 16
        return {(x, y - 7) for x, y in self.lab.picture() if 7 <= y < B.ROWS + 7 and not text(x, y)}

    def strip(self):
        """The side view above the cubes, and what it should be."""
        cut = [self.at(i, self.z("CY")) for i in range(8)]; below = self.z("SY") >= 4
        here = [self.cube(*q) for q in cut]; there = []
        for (x, y), c in zip(cut, here):
            d = list(self.cube(x, 63 - y))
            if (x, 63 - y) not in self.world: d = [c[0]] + d[1:] if c[0] else [0] * 8      # nobody has been there
            there.append(d)
        got = tuple({(x, y - top) for x, y in self.lab.picture(bank=b) if y >= top} for b, top in ((19, 72), (20, 73)))
        if self.z("FDOWN") == 16: return got, B.menu({**self.stock}, self.z("TOOL"))
        return got, B.strip(*((there, here) if below else (here, there)), self.z("CX"), below, self.z("CZ") + (not self.z("TOOL")))

    def same(self, what):
        g, w = self.got(), self.want()
        self.r.append((g == w, f"{what}: the picture is the model's, {len(w)} dots" + ("" if g == w else f"; {len(g ^ w)} DIFFER")))
        if self.z("VMODE"): return
        g, w = self.strip()
        if g != w: self.r.append((False, f"{what}: the strip is not the model's: {len(g[0] ^ w[0])} dots of the upper side DIFFER, {len(g[1] ^ w[1])} of the under side"))
        else: self.strips = getattr(self, "strips", 0) + 1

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
        self.still()
        z = self.z("CZ"); at = self.at(self.z("CX"), self.z("CY")); x = self.cube(*at)
        t = self.z("TOOL")
        assert t == m, (t, m)
        if self.with_goat and self.goat()[0] == at and z == (self.goat()[1] if t else 0): pass        # the goat is in the way
        else: self.fire(at, z, t)
        self.tap()
        if self.have() != self.stock: self.r.append((False, f"in stock: {self.have()}, not {self.stock}")); self.stock = self.have()

    def fire(self, at, z, t):
        """What a tap of fire does, in the model: you have what you dig, and spend what you build with."""
        was = self.cube(*at)[z]
        if t:
            if was in (0, B.WATER) and self.stock[t]: self.put(*at, z, t); self.stock[t] -= 1
        elif was == B.GRASS: self.put(*at, z, B.DIRT); self.stock[B.HAY] = min(99, self.stock[B.HAY] + 1)
        elif was not in (B.AIR, B.WATER): self.put(*at, z, 0); self.stock[was] = min(99, self.stock[was] + 1)

    def dig(self, i, j, n=1):
        """Take n cubes off a column. Grass is cut first."""
        self.go(i, j); self.tool(0); h = B.height(self.cube(*self.at(i, j)))
        while B.height(self.cube(*self.at(i, j))) > h - n: self.settle(); self.change(0)

    def still(self):
        """Wait until the goat has just had its turn, so that it does not step between a look and a tap."""
        for _ in range(200):
            if not self.with_goat or self.z("GOK") > 127 or self.z("GOT") > 8 and not self.z("GOR"): break
            self.lab.frame()

    def build(self, m):
        """Fire, unless the goat stands there: that would call it."""
        self.settle(); self.still()
        if self.goat()[0] == self.at(self.z("CX"), self.z("CY")): self.lab.frames(6)
        else: self.change(m)

    def tap(self):
        self.lab.press(fire=True)
        self.settle()

    def go(self, i, j):
        while self.z("CX") != i: self.lab.press("R" if self.z("CX") < i else "L")
        while self.z("CY") != j: self.lab.press("D" if self.z("CY") < j else "U")

    def text(self):
        """The line of text. Beside the cubes it is in two parts, with GOAT above the first."""
        t = self.lab.text(74, G)
        if self.z("VMODE"): return t
        return " ".join(p for p in (t[:8].strip(), self.lab.text(68, G)[:4].strip(), t[18:]) if p)

    def done(self):
        if getattr(self, "strips", 0): self.check(True, f"the strip was the model's {self.strips} times, both sides of it")
        self.lab.finish(self.r)
        return self.r


def build():
    c = Cubes()
    c.same("at the start")
    c.check(c.text() == "PICK E4 2 N", f"the line of text: {c.text()!r}")
    c.go(2, 5); c.tool(B.STONE)
    col = c.cube(*c.at(2, 5))
    top = max(z for z in range(8) if col[z])
    n = 0
    for z in range(8):
        if col[z] in (B.AIR, B.WATER): col[z] = B.STONE; n += 1; c.tap()
    c.check(c.z("CZ") == 7, f"a tower of {n} stones reaches the top: level {c.z('CZ')}")
    c.same("with the tower")
    c.tap(); c.same("one more tap changes nothing")
    c.stock = c.have(); c.go(6, 5); c.tool(0)
    while c.z("CZ"): c.change(0)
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
    c.stock = c.have()
    for n, m in enumerate(B.TOOLS[1:]): c.tool(m); c.go(n, 1); c.change(m)
    c.same("all six materials")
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
    c.tool(B.STONE)
    for _ in range(3): c.change(B.STONE)
    c.same("a tower built on the sheet")
    c.dig(3, 6, 2); c.same("a pit dug on it")
    c.lab.press(select=True); c.lab.frames(3); c.settle(); c.same("turned")
    c.go(7, 4); c.lab.press("R"); c.lab.frames(3); c.settle(); c.same("the next screen")
    c.look(); c.look(); c.check(c.z("VMODE") == 0, "held twice more: the cubes again"); c.same("the cubes")
    return c.done()


def world():
    c = Cubes()
    c.go(2, 2); c.tool(B.STONE)
    for i in (2, 3, 4): c.go(i, 2); c.change(B.STONE)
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
        i, j = min(((i, j) for i in range(8) for j in range(8) if B.height(c.cube(*c.at(i, j))) in (3, 4) and B.WATER not in c.cube(*c.at(i, j))),
                   key=lambda q: abs(q[0] - 5 + t % 2) + abs(q[1] - 6 + t))        # not through a lake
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
    c.check(c.z("INK") & 0xFE == 0xCC, f"the upper side is green: ${c.z('INK'):02X}")
    c.look(); c.look()
    for _ in range(2): c.lab.press("D")
    c.lab.press(fire=True); c.lab.frames(3); c.settle()
    c.check(c.z("INK") & 0xFE == 0x2C and c.z("SY") == 5, f"the under side is gold: ${c.z('INK'):02X}"); c.same("the under side")
    c.lab.bw = True; c.lab.frames(3); c.check(c.z("INK") & 0xFE == 0x0E, "TV type at black and white: white"); c.same("and the same picture")
    c.go(5, 5); c.tool(B.STONE)
    for _ in range(3): c.change(B.STONE)
    c.same("a tower and its shadow")
    c.tool(0); c.change(0); c.change(0); c.same("and with less of it, less shadow")
    return c.done()


def goat1(): return wander(1)
def goat2(): return wander(2)
def goat3(): return wander(3)


def wander(seed):
    """The goat, left to itself, and then with someone building round it."""
    c = Cubes(goat=True); rnd = random.Random(seed)
    c.lab.frames(seed * 7)
    c.same("the goat by the pond")
    for n in range(8):
        c.lab.frames(150 + rnd.randrange(60)); c.same(f"the goat after {len(c.steps)} steps and {c.meals} meals, at {c.goat()[0]}")
    c.check(len(c.steps) > 8 and c.meals > 2, f"it walks and it eats: {len(c.steps)} steps, {c.meals} meals")
    c.tool(rnd.choice([B.STONE, B.DIRT, B.SAND]))
    for n in range(24):                                             # steps and walls for it, and turns of the view
        c.go(rnd.randrange(8), rnd.randrange(8)); c.settle(); c.change(c.z("TOOL"))
        if n % 6 == 5: c.lab.press(select=True); c.lab.frames(3); c.settle(); c.same(f"built round, and turned: {len(c.steps)} steps")
    ups = sum(b[3] > b[1] for b in c.steps); c.lab.frames(300); c.same("after more of its own")
    c.check(ups or seed == 1, f"it climbed {ups} times")
    return c.done()


def pen():
    """What the goat may not cross, what it may, and digging and building where it stands."""
    c = Cubes(goat=True)
    # catch it: walls two high on the four sides of wherever it is, on ground that is level
    def wall(high):
        for _ in range(40):
            (x, y), z, m = c.goat(); n0 = len(c.steps)
            p = c.z("GOP"); i, j = p & 7, p >> 4
            for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                if not (0 <= i + a < 8 and 0 <= j + b < 8): continue
                c.go(i + a, j + b); c.settle(); c.tool(B.STONE)
                while B.height(c.cube(*c.at(i + a, j + b))) < z + high and len(c.steps) == n0: c.build(B.STONE)
                if len(c.steps) != n0: break
            else: return i, j
        return None
    p = wall(2)
    c.check(p, f"walls two high round the goat, at {p}")
    n = len(c.steps); c.lab.frames(900)
    c.check(len(c.steps) == n, "it is still there 15 seconds later"); c.same("the pen")
    i, j = p; z = c.z("GOZ")
    c.go(i, j); c.settle(); c.tool(B.STONE); c.check(c.z("CZ") == z, "the cursor is where the goat is")
    c.change(B.STONE); c.same("nothing is built where it stands"); c.check(c.z("GOM") & 32, "it is called instead")
    c.change(B.STONE); c.check(not c.z("GOM") & 32, "and again, and it is not")
    c.tool(0); c.change(0); c.lab.frames(120)
    c.check(c.z("GOZ") == z - 1 and c.falls == 1, "dig under it and it drops a level"); c.same("in a pit")
    while c.z("CZ"): c.settle(); c.change(0)
    c.check(c.cube(*c.at(i, j))[0], "level 0")
    c.change(0); c.same("the lowest cube stays while it is there"); c.lab.frames(200); c.same("at the bottom")
    c.check(c.z("GOZ") == 1, "it stands on it")
    # and out again: fill the walls' tops down is not needed; it leaves by a stair of one
    side = next((a, b) for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)) if 0 <= i + a < 8 and 0 <= j + b < 8)
    c.go(i + side[0], j + side[1]); c.settle()
    while c.z("CZ") > 1: c.settle(); c.change(0)
    c.lab.frames(700); c.same("with a way out"); c.check(len(c.steps) > n, "it steps out of the pit through the gap")
    # it waits where it was left
    c.look(); at = c.goat(); c.lab.frames(400); c.same("the sheet"); c.check(c.goat()[:2] == at[:2], "it stands still while the sheet is open")
    c.look(); c.look(); c.go(7, c.z("CY")); c.lab.press("R"); c.lab.frames(3); c.settle()
    at = c.goat(); c.lab.frames(400); c.same("the next screen, without it"); c.check(c.goat() == at, "and while you are away")
    c.lab.press("L"); c.lab.frames(3); c.settle(); c.same("back again")
    return c.done()


def call(c, on=True):
    """Touch the goat, so that it follows, or stops following."""
    if not c.z("TOOL"): c.tool(B.WOOD)
    for _ in range(80):
        c.settle(); p = c.z("GOP"); c.go(p & 7, p >> 4)
        if c.z("GOP") == p and c.z("CZ") == c.z("GOZ"):
            c.tap()
            if bool(c.z("GOM") & 32) == on: return True
        if bool(c.z("GOM") & 32) == on: return True
    return False


def far(c):
    """How many steps the goat is from the cursor. 9: its ground is over a level higher or lower."""
    if abs(B.height(c.cube(*c.at(c.z("CX"), c.z("CY")))) - c.z("GOZ")) > 1: return 9
    return abs((c.z("GOP") & 7) - c.z("CX")) + abs((c.z("GOP") >> 4) - c.z("CY"))


def follow():
    """Called, it comes; it crosses the edges with you, in all four ways; told to stay, it stays."""
    c = Cubes(goat=True)
    c.check(call(c), "touched, it follows"); c.lab.frames(4); c.check("GOAT E4" in c.text(), f"and the line of text says so: {c.text()!r}")
    came = 0
    for turn, d in enumerate("RURDLDRU"):
        i = {"R": 7, "L": 0}.get(d); j = {"D": 7, "U": 0}.get(d)
        for k in (7, 5, 3, 1):                                      # a place on that edge with dry ground on both sides
            ci, cj = (i, k) if i is not None else (k, j)
            x, y = c.at(ci, cj); dx, dy = {"R": (1, 0), "L": (-1, 0), "D": (0, 1), "U": (0, -1)}[d]
            x2, y2 = c.at(ci - dx, cj - dy); nx, ny = (2 * x - x2) % 64, (2 * y - y2) % 64
            a, b = c.cube(x, y), c.cube(nx, ny)
            if B.WATER not in (B.top_of(a), B.top_of(b)) and abs(B.height(a) - B.height(b)) <= 1 and B.height(a) < 5: break
        else: continue
        c.go(ci, cj)
        for _ in range(60):
            if far(c) <= 1 and c.z("GOM") & 7 != 7: break
            c.lab.frames(20)
        if far(c) > 1: continue                                     # a cliff in the way
        c.check(True, f"it has come to the {d} edge, at {c.goat()[0]}, after {len(c.steps)} steps")
        c.lab.press(d); c.lab.frames(3); c.settle(); c.lab.frames(60)
        g = c.z("GOS") & 63; here = c.z("SY") * 8 + c.z("SX")
        c.check(g == here, f"over the {d} edge: it is at {c.goat()[0]}, you at {c.at(c.z('CX'), c.z('CY'))}"); came += g == here
        c.same("there")
        if turn == 2: c.lab.press(select=True); c.lab.frames(3); c.settle(); c.lab.frames(80); c.same("turned")
        if g != here: break
    c.check(came >= 4, f"it came over {came} edges")
    c.check(call(c, False), "touched again, it stays"); c.lab.frames(4); c.check("GOAT" not in c.text(), c.text())
    p = c.goat()[0]
    c.go(7, c.z("CY")); c.lab.press("R"); c.lab.frames(3); c.settle(); c.lab.frames(60)
    c.check(c.z("GOK") == 128 and c.goat()[0][0] // 8 == p[0] // 8, "you go on and it does not"); c.same("without it")
    return c.done()


def stay():
    """What keeps it from coming: a fence, water on the other side, going too soon."""
    c = Cubes(goat=True); call(c)
    # going on again before it has come, and turning the view before it has
    for how in ("back", "turn", "map"):
        p = c.goat()[0]
        c.go(7, 6)
        for _ in range(60):
            if far(c) <= 1: break
            c.lab.frames(20)
        c.lab.frame("R"); c.lab.frame()
        while c.z("LN") < 64: c.lab.frame()                         # the first moment it can be done
        c.check(c.z("GOM") & 7 == 7, f"{how}: it is on its way")
        if how == "back":
            c.lab.press("L")
        elif how == "turn": c.lab.press(select=True)
        else:
            c.look(); c.same("the sheet, while it comes"); c.look(); c.same("the map"); c.look()
        c.lab.frames(3); c.settle(); c.lab.frames(90); c.same("after that")
        c.check(c.z("GOM") & 7 != 7, f"it is somewhere: {c.goat()}")
        if how == "turn":
            for _ in range(3): c.lab.press(select=True); c.lab.frames(3); c.settle()
        if how == "map": break
        c.check(c.goat()[0][0] // 8 == 4, "that is where it was")
        while c.z("SX") != 4: c.go(0, 6); c.lab.press("L"); c.lab.frames(3); c.settle()
        c.lab.frames(60); c.same("and back at its screen")
        c.check(c.z("GOK") < 128, "with the goat")
    c.check(c.goat()[0][0] // 8 == 5 and c.z("GOK") < 128, "looking at the map does not stop it")
    # nowhere to stand on the other side: walls three high all round where you come in
    c.check(call(c, False), "it waits here"); c.go(0, 6); c.lab.press("L"); c.lab.frames(3); c.settle()
    c.tool(B.STONE)
    for i, j in ((7, 5), (7, 7), (6, 6), (7, 6)):
        c.go(i, j)
        while B.height(c.cube(*c.at(i, j))) < 7: c.build(B.STONE)
    c.go(7, 6); c.lab.press("R"); c.lab.frames(3); c.settle()
    c.check(call(c), "called again"); c.go(0, 6)
    for _ in range(60):
        if far(c) <= 1: break
        c.lab.frames(20)
    c.check(far(c) <= 1, "it is beside you"); n = len(c.comes)
    c.lab.frame("L"); c.lab.frame()
    while c.z("LN") < 64: c.lab.frame()
    c.check(c.z("GOM") & 7 == 7, "it tries to come"); c.settle(); c.lab.frames(60)
    c.check(c.z("SX") == 4 and c.z("GOK") == 128 and c.goat()[0][0] // 8 == 5 and len(c.comes) == n, f"no room: it is still at {c.goat()[0]}")
    c.same("without it")
    return c.done()


def grow():
    """Grass comes back from beside, on a screen you are on, and never of itself."""
    c = Cubes()
    n = 0
    c.tool(0)
    for i, j in ((3, 7), (4, 7), (5, 7), (6, 7), (4, 6), (5, 6), (6, 6), (7, 6)):
        c.go(i, j); c.settle(); c.change(0)                         # once, and it is cut: dirt is left
    c.same("bare ground"); c.check(sum(B.top_of(c.cube(*c.at(i, j))) == B.DIRT for i in range(8) for j in range(8)) >= 7, "dirt")
    c.go(0, 0); c.lab.frames(2400); a = len(c.grown); c.same(f"40 seconds later {a} are grass again")
    c.look(); c.lab.frames(300); c.same("the sheet"); c.check(len(c.grown) == a, "nothing grows while the sheet is open")
    c.look(); c.look(); c.lab.frames(2400); c.check(len(c.grown) > a > 0, f"and {len(c.grown)} after 80 seconds"); c.same("the cubes")
    return c.done()


def stock():
    """You start with nothing, you have what you dig, and with none left you cannot build."""
    c = Cubes(have=0)
    c.check(c.z("TOOL") == 0 and not any(c.have().values()), "the pick, and nothing else, at the start")
    c.go(5, 5); at = c.at(5, 5); was = list(c.cube(*at))
    c.check(B.top_of(was) == B.GRASS, "on grass"); c.change(0); c.check(c.text().startswith("HAY    1") and c.stock[B.HAY] == 1, f"cut, it gives hay: {c.text()!r}")
    c.check(B.top_of(c.cube(*at)) == B.DIRT and B.height(c.cube(*at)) == B.height(was), "and leaves dirt"); c.same("cut")
    c.lab.frames(120); c.check(c.text().startswith("PICK "), f"soon it says PICK again: {c.text()!r}")
    c.change(0); c.check(c.stock[B.DIRT] == 1, "then the dirt can be dug"); c.same("dug")
    c.tool(B.STONE); c.check(c.text().startswith("STONE  0"), c.text()); c.change(B.STONE); c.same("no stone, so nothing is built")
    c.tool(B.HAY); c.change(B.HAY); c.check(c.stock[B.HAY] == 0 and c.text().startswith("HAY    0"), f"the hay is spent: {c.text()!r}"); c.same("hay put down")
    c.change(B.HAY); c.same("and there is no more")
    i, j = next((i, j) for i in range(8) for j in range(8) if B.top_of(c.cube(*c.at(i, j))) == B.WATER)
    c.go(i, j); c.tool(0); c.change(0); c.same("water cannot be picked up"); c.check(sum(c.have().values()) == 1, f"{c.have()}")
    i, j = next((i, j) for i in range(8) for j in range(8) if B.WOOD in c.cube(*c.at(i, j)))
    n = B.height(c.cube(*c.at(i, j))); c.dig(i, j, c.cube(*c.at(i, j)).count(B.WOOD) + 1)
    c.check(c.stock[B.WOOD] and c.stock[B.LEAF] == 1, f"a tree gives {c.stock[B.WOOD]} wood and its leaves"); c.same("the tree cut down")
    c.look(); c.check(c.text().startswith("WOOD"), f"on the sheet: {c.text()!r}"); c.same("the sheet")
    c.tool(B.WOOD); c.lab.frames(4); c.check(c.text()[:8] == f"WOOD   {c.stock[B.WOOD]}", c.text()); c.change(B.WOOD); c.same("built on the sheet")
    c.lab.press(reset=True); c.lab.frames(20); c.check(not any(c.have().values()) and c.z("TOOL") == 0, "RESET: nothing again")
    c = Cubes(have=98); c.go(5, 5); c.tool(0)
    while c.z("CZ"): c.change(0)
    c.check(max(c.stock.values()) == 99, f"a count stops at 99: {c.stock}")
    return c.done()


def menu():
    """Fire held: the strip is the menu. Left and right choose; let go, and the strip is back."""
    c = Cubes(have=7); c.stock.update({B.DIRT: 12, B.STONE: 99, B.WOOD: 0, B.SAND: 40})
    for m, n in c.stock.items(): c.lab.m.e3ram[18][0x100 + 4 * m] = n // 10 * 16 + n % 10
    def up(what):
        for _ in range(12): c.lab.frame(fire=True)
        g, w = c.strip(); c.check(c.z("FDOWN") == 16 and g == w, f"{what}: the menu, {len(w[0]) + len(w[1])} dots" + ("" if g == w else f"; {len(g[0] ^ w[0])} and {len(g[1] ^ w[1])} DIFFER"))
    for n in range(14):
        c.lab.frame(fire=True)
        if c.z("FDOWN") == 16: break
    c.check(c.z("FDOWN") < 16, "a short press does not bring it up"); t = c.z("TOOL")
    for _ in range(4): c.lab.frame(fire=True)
    up("fire held")
    for d in "RRRRRRRL":
        for s in (d, d, ""): c.lab.frame(s, fire=True)
        up(f"push {d}, {(['PICK'] + B.NAMES[1:])[c.z('TOOL')]}")
    c.check(c.z("TOOL") == B.SAND, "seven to the right is all the way round, and one left is the last"); t = c.z("TOOL")
    c.lab.frames(12); c.settle(); c.check(c.z("TOOL") == t and c.have() == c.stock, "let go: nothing is built"); c.same("the strip again")
    for _ in range(30): c.lab.frame(fire=True)
    c.lab.frames(12); c.settle(); c.same("held and let go with nothing chosen: nothing is built"); c.check(c.have() == c.stock, "or spent")
    for _ in range(30): c.lab.frame(fire=True)
    for s in ("U", "U", "") + ("",) * 14: c.lab.frame(s, fire=True)
    g, w = c.strip(); c.check(c.z("FDOWN") == 128 and g == w and c.z("LIFT"), "a push up lifts the cursor, and the strip shows how high")
    c.lab.frames(12); c.settle(); c.same("let go")
    c.look()
    for d in "RR":
        for s in (d, d, "") + ("",) * 20: c.lab.frame(s, fire=True)
    c.lab.frames(4); c.same("held on the sheet"); c.look(); c.look(); c.same("the cubes again")
    c.look(); c.look(); c.look(); c.same("and once more")
    return c.done()


def round_it(c, m, high, gate=None):
    """Cubes on the sides of the goat, so that it is shut in by a wall that high. Its place, or None. gate: on one
    side, level with the goat, a single cube of this instead; that is done last."""
    for _ in range(150):
        c.settle(); p = c.z("GOP"); i, j, z, n = p & 7, p >> 4, c.z("GOZ"), len(c.steps)
        sides = [(a, b) for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)) if 0 <= i + a < 8 and 0 <= j + b < 8]
        way = [q for q in sides if B.height(c.cube(*c.at(i + q[0], j + q[1]))) == z and B.top_of(c.cube(*c.at(i + q[0], j + q[1]))) != B.WATER] if gate else []
        if gate and not way: c.lab.frames(10); continue
        if gate: sides.remove(way[0]); sides.append(way[0])
        for a, b in sides:
            c.go(i + a, j + b)
            if gate and (a, b) == way[0]:
                c.tool(gate); c.build(gate)
                if len(c.steps) != n: break
                continue
            c.tool(m)
            while (B.height(c.cube(*c.at(i + a, j + b))) < z + high or B.top_of(c.cube(*c.at(i + a, j + b))) == B.WATER) and len(c.steps) == n: c.build(m)
            if len(c.steps) != n: break
        else: return i, j
    return None


def fence():
    """One wood high is a fence, one stone is a stair, and wood level with the ground is a floor."""
    c = Cubes(goat=True)
    p = round_it(c, B.WOOD, 1); z = c.z("GOZ")
    tops = [B.height(c.cube(*c.at(p[0] + a, p[1] + b))) for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)) if 0 <= p[0] + a < 8 and 0 <= p[1] + b < 8]
    c.check(p and z + 1 in tops, f"a fence round the goat at {p}: heights {tops}, and it is at {z}"); c.same("the fence")
    n = len(c.steps); c.lab.frames(1200); c.check(len(c.steps) == n, "20 seconds later it is still there")
    i, j = next((p[0] + a, p[1] + b) for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)) if 0 <= p[0] + a < 8 and 0 <= p[1] + b < 8 and B.height(c.cube(*c.at(p[0] + a, p[1] + b))) == z + 1)
    c.dig(i, j); c.lab.frames(600); c.same("with a gap in it"); c.check(len(c.steps) > n, "it finds the gap")
    p = round_it(c, B.WOOD, 1, gate=B.STONE); n = len(c.steps); z = c.z("GOZ")
    for _ in range(60):
        c.lab.frames(20)
        if len(c.steps) > n: break
    c.check(p and len(c.steps) > n and c.steps[n][3] == z + 1, f"a fence with one stone in it, at {p}: it climbs out over the stone"); c.lab.frames(300); c.same("and is away")
    return c.done()


def food():
    """Hay and leaves beside it: it steps up, eats, and is back on the ground, and they are gone."""
    c = Cubes(goat=True)
    for m in (B.HAY, B.LEAF):
        n = getattr(c, "ate", []).count(m); p = round_it(c, B.STONE, 2, gate=m); f = c.falls
        c.check(p, f"walls round the goat at {p}, and {B.NAMES[m]} on one side"); c.same("the walls")
        for _ in range(200):
            c.lab.frames(10)
            if getattr(c, "ate", []).count(m) > n: break
        c.check(getattr(c, "ate", []).count(m) > n, f"it eats the {B.NAMES[m]}"); c.same("while it drops"); c.lab.frames(60)
        c.check(c.falls > f, "and is on the ground again"); c.same("and it is gone")
    c.check(c.have() == c.stock, "none of that is yours")
    return c.done()


def bridge():
    """Water stops it, a row across the water does not, and a stair takes it up a level at a time."""
    c = Cubes(goat=True)
    c.tool(B.WOOD)
    row = [(i, 3) for i in range(7)]                                # over the pond, from bank to bank
    for i, j in row:
        c.go(i, j); c.settle()
        while B.height(c.cube(*c.at(i, j))) < 3 or B.top_of(c.cube(*c.at(i, j))) == B.WATER: c.build(B.WOOD)
    c.same("a row of wood across the pond")
    c.check(all(c.cube(*b[2])[b[3] - 1] != B.WATER for b in c.steps), "it never walks on water")
    on = lambda: [b for b in c.steps if c.cube(*b[2])[b[3] - 1] == B.WOOD]
    c.check(call(c), "called")
    for i in (0, 2, 4, 6):                                          # lead it over, two columns at a time
        c.go(i, 3)
        for _ in range(60):
            if far(c) <= 1: break
            c.lab.frames(10)
    c.check(len({b[2] for b in on()}) >= 4, f"led over the row, it walked on {len({b[2] for b in on()})} of its columns")
    c.same("the goat on the way")
    return c.done()


def side():
    """The strip: from every corner, on both sides, over a pit, a hole, a wall and a tree, and dark while a screen is drawn."""
    c = Cubes(); c.tool(B.STONE)
    c.go(2, 6)
    for _ in range(5): c.settle(); c.change(B.STONE)
    c.same("a tower, with the figure at its top"); c.check(c.z("CZ") == 7, "level 7")
    c.tool(0); c.go(4, 6)
    for _ in range(12):
        c.settle()
        if B.height(c.cube(*c.at(4, 6))): c.change(0)
    c.go(6, 6); c.settle(); c.same("a hole right through"); g, w = c.strip()
    c.check(not any(48 <= x < 60 and y > 4 for x, y in g[0]) and not any(48 <= x < 60 for x, y in g[1]), "it is a gap in both sides")
    for t in range(4):
        for j in (0, 3, 7): c.go(3, j); c.settle(); c.same(f"corner {'NESW'[c.z('TURN')]}, row {j}")
        c.lab.press(select=True); c.lab.frames(3); c.settle()
    c.go(4, 6); c.settle(); c.tap(); c.lab.frames(3); c.settle()
    c.check(c.z("SY") >= 4, "through it"); c.same("underneath, the figure hangs")
    g, w = c.strip(); c.check(g == w and c.z("SY") >= 4, "on the lower half")
    for d in "RDL": c.go({"R": 7, "L": 0}.get(d, 3), 7 if d == "D" else c.z("CY")); c.lab.press(d); c.lab.frames(2); dark = c.z("INK") & 1; c.settle(); c.same("the next screen"); c.check(dark, "the strip is dark while it is drawn")
    return c.done()


def steady():
    """The left difficulty switch at A: the steady picture keeps time in every view."""
    c = Cubes(goat=True); g = c.lab.m.set_inputs
    c.lab.m.set_inputs = lambda **k: g(**{**k, "left_a": True})
    c.lab.frames(60); c.go(3, 3); c.settle(); c.same("the cubes"); c.lab.press("R"); c.settle()
    c.go(7, 3); c.lab.press("R"); c.lab.frames(3); c.settle(); c.same("the next screen")
    c.look(); c.same("the sheet"); c.look(); c.look(); c.same("the cubes again")
    return c.done()


def long1(): return long(2600)
def long2(): return long(1977)


def long3(): return long(1982, goat=True)


def long(seed, goat=False):
    """A long random play: every so often the picture must still be right."""
    c = Cubes(goat); rnd = random.Random(seed)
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
    parts = sys.argv[1:] or ["build", "turn", "walk", "sheet", "world", "through", "ink", "goat1", "goat2", "goat3", "pen", "bridge", "follow", "stay", "grow", "stock", "menu", "fence", "food", "side", "steady", "long1", "long2", "long3"]
    r = []
    for p in parts: r += [(ok, f"{p}: {t}") for ok, t in globals()[p]()]
    report(r)
