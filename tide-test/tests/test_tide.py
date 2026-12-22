"""Check the tide test in the kit's cycle-exact 6507, beside the model in tools/tide.py.

    python3 tests/test_tide.py [part...]      (from tide-test/, after make)

Parts: start, turn, hands, idle, dike, lost, chance1 to chance3. `make -j8 test` runs them side
by side. The land, the counts and the picture must be the model's, dot for dot, and every
frame 262 lines.
"""
import os, random, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path[:0] = [os.path.join(ROOT, "..", "kit", "tools"), os.path.join(ROOT, "tools")]
from labtest import Lab, report     # noqa: E402
from make_font import G             # noqa: E402
import tide as T                    # noqa: E402
PLAY, FLOOD, WAIT, EBB, GROW, COUNT, SEE, OVER, LOAD = range(9)


class Tide:
    def __init__(self):
        self.lab = Lab(os.path.join(ROOT, "build", "tidecubes.bin"), os.path.join(ROOT, "build", "tidecubes.sym"))
        self.r = []; self.land = T.Land(); self.steps = 0; self.was = None; self.tide = 1; self.pictures = 0; self.turns = 0
        self.until(lambda: self.z("PH") == PLAY and self.z("GON")); self.idle()

    def z(self, n, i=0): return self.lab.z(n, i)
    def check(self, ok, what): self.r.append((bool(ok), what))
    def bad(self, what): self.r.append((False, what))
    def cell(self, n): v = self.z(n); return v & 7, v >> 4

    def frame(self, *a, **k):
        self.lab.frame(*a, **k); self.watch()

    def watch(self):
        """The goat goes by chance: say only whether it may."""
        now = self.cell("GC"), self.z("GON"), self.turns; was, self.was = self.was, now
        if not was or was == now or was[2] != now[2] or not now[1] or not was[1]: return
        a, b = was[0], now[0]; self.steps += 1
        ok = abs(a[0] - b[0]) + abs(a[1] - b[1]) == 1 and b in self.land.c and 0 <= abs(self.land.c[a][0] - self.land.c[b][0]) <= 1 and self.land.c[b][0] and b not in self.land.wet
        if self.z("PH") == WAIT: ok = ok and self.land.c[b][0] >= self.land.c[a][0]
        if self.z("PH") == PLAY and self.land.c[a][2] and not self.land.c[b][2]: ok = False
        if not ok: self.bad(f"the goat may not go from {a} to {b}")

    def until(self, f, most=600):
        for n in range(most):
            if f(): return n
            self.lab.frame()
        self.bad("waited too long"); return most

    def quiet(self): return not self.z("HN") and not self.z("QN") and self.z("FS") == 12 and not self.z("TD") and not self.z("ACT")
    def idle(self):
        for _ in range(300):
            if self.quiet(): return
            self.frame()
        self.bad("never finished drawing")

    def ram(self, page, p): return self.lab.m.e3ram[1][page + p[1] * 16 + p[0]]

    def same(self, what):
        """The land, the counts and the picture against the model's."""
        for _ in range(200):
            if self.quiet() and not self.z("SHOWN"): break
            self.frame()
        L = self.land
        for p, c in L.c.items():
            got = [self.ram(0x200, p), self.ram(0x208, p), self.ram(0x300, p) & 1, self.ram(0x300, p) >> 2 & 1, self.ram(0x300, p) >> 1 & 1]
            if got != [c[0], c[1], int(c[2]), int(c[3]), int(p in L.wet)]: self.bad(f"{what}: column {p} is {got}, not {c}, wet {p in L.wet}"); break
        n = [int(f"{v:x}") for v in (self.z("HAVE"), self.z("HAVE", 1))]
        if n != [min(99, L.earth), min(99, L.stone)]: self.bad(f"{what}: in stock {n}, not {L.earth}, {L.stone}")
        if not L.wet and int(f"{self.z('GREEN'):x}") != L.green(): self.bad(f"{what}: green {self.z('GREEN'):x}, not {L.green()}")
        goat = (self.cell("GC"), self.z("GP")) if self.z("GON") else None
        g = {p for p in self.lab.picture() if p[1] < T.ROWS}; w = T.render(L, goat); self.pictures += 1
        if g != w: self.bad(f"{what}: the picture differs in {len(g ^ w)} dots: {sorted(g ^ w)[:4]}")

    def text(self): return self.lab.text(74, G)
    def says(self, t):
        self.idle(); got = self.text(); self.check(got == t, f"it says '{t}'" + ("" if got == t else f", NOT '{got}'"))

    def push(self, stick="", fire=False, select=False):
        for _ in range(2): self.frame(stick, fire, False, select)
        for _ in range(2): self.frame()

    def to(self, p):
        while self.cell("CUR") != p:
            i, j = self.cell("CUR"); self.push("R" if i < p[0] else "L" if i > p[0] else "D" if j < p[1] else "U")

    def tool(self, n):
        while self.z("TOOL") != n:
            for s in ("", "R", "R", "", ""): self.frame(s, True)
            self.frame(); self.frame()

    def tap(self): self.idle(); self.push(fire=True); self.until(lambda: not self.z("ACT")); self.idle()

    def do(self, p, m=0):
        """Dig at p, or put m there, on both. False if it cannot be done."""
        self.to(p); self.tool(m); self.idle()
        # the goat may step on between the look and the tap: so look again after it
        before = self.ram(0x200, p); self.tap(); after = self.ram(0x200, p)
        may = self.land.c[p][0] > 0 if not m else self.land.c[p][0] < T.TOP and (self.land.earth, self.land.stone)[m - 1] > 0
        if before == after:
            if may and self.cell("GC") != p and self.was and self.was[0] != p: self.bad(f"nothing done at {p} with tool {m}")
            return False
        if not (self.land.put(p, m) if m else self.land.dig(p)): self.bad(f"tool {m} should do nothing at {p}")
        return True

    def turn(self):
        self.idle(); self.lab.frame(select=True); self.lab.frame(select=True); self.lab.frame(); self.until(lambda: self.z("PH") == PLAY and self.quiet())
        self.land.turn(); self.turns += 1; self.was = None

    def sea(self, look=True):
        """Let the sea in, and go with it until it is out. Returns the phase after it."""
        self.tool(3); self.idle(); g0 = self.cell("GC"); self.push(fire=True)
        for lev in range(2, self.tide + 2):
            self.until(lambda: self.z("PH") == WAIT and self.z("LEV") == lev, 900)
            self.land.flood(lev); wet = self.cell("GC") in self.land.wet
            if wet and self.z("GON"): self.bad(f"the goat stands in the sea at level {lev}")
            self.idle()
            if look: self.same(f"tide {self.tide}, the sea at {lev}")
        self.until(lambda: self.z("PH") == SEE, 900)
        self.land.ebb(); self.was = None
        self.until(lambda: self.z("PH") in (PLAY, OVER), 300); self.tide += 1; self.was = None
        self.same(f"after tide {self.tide - 1}")
        return self.z("PH")


def start(t):
    t.same("at the start"); t.says("PICK        HERE 2 SEA 2")
    for _ in range(1500): t.frame()
    t.same("after 25 seconds"); t.check(t.steps > 15, f"the goat took {t.steps} steps, all allowed")

def turn(t):
    for n in range(4): t.turn(); t.same(f"turned {n + 1} times"); t.do((n, 4)); t.same("and dug")
    c = t.cell("CUR"); t.lab.frame(fire=True); t.lab.frame("U", True); t.lab.frame("", True); t.lab.frame(); t.until(lambda: t.z("PH") == PLAY and t.quiet())
    t.land.turn(); t.turns += 1; t.was = None; t.same("turned with fire held and up")
    t.check(t.cell("CUR") == (5 - c[1], c[0]), "the cursor stays on its column")

def hands(t):
    t.do((3, 3), 1); t.check(t.land.earth == 0, "nothing in hand, nothing built")
    for n in range(4): t.do((4, 4))
    t.check(t.land.c[4, 4][0] == 0, "a column can be dug away"); t.same("a hole")
    for p in ((0, 0), (0, 0), (5, 5), (4, 3), (4, 3)): t.do(p)
    t.same("stone dug"); t.check(t.land.stone == 2, "stone is counted by itself")
    for n in range(6): t.do((2, 4), 1 + n % 2); t.same("built up")
    t.do((4, 4), 1); t.same("the hole filled"); t.tool(1); t.says(f"EARTH {t.land.earth:02d}    HERE 1 SEA 2")
    for p in ((5, 0), (0, 5), (5, 5), (0, 0)): t.to(p); [t.push(s) for s in "RDLU"]; t.to(p)
    t.tool(3); t.says("LET SEA IN  TIDE 1 OF 3 ")

def idle(t):
    for n in (17, 8, 0): ph = t.sea(); t.check(t.land.green() == n, f"with nothing built, {n} green squares are left")
    t.check(ph == OVER and t.z("MSG") == (5 if not t.z("GON") else 4), "and the game is lost: " + t.text())
    t.lab.frame(fire=True); t.until(lambda: t.z("PH") == PLAY and t.z("GON")); t.land = T.Land(); t.was = None; t.idle(); t.same("fire starts again")

def dike(t):
    """A plan that wins: raise the rim of the high ground with earth from the shore."""
    keep = {p for p in t.land.c if sum(p) <= 4}
    for tide in (1, 2, 3):
        for p in [p for p, c in t.land.c.items() if c[0] == 1]: t.do(p)
        for p in sorted(keep):
            tries = 0
            while (5 in p or any(q not in keep for q in t.land.near(p))) and t.land.c[p][0] < tide + 1 and tries < 30:
                if not t.do(p, 1): tries += 1; [t.frame() for _ in range(40)]
        t.same(f"ready for tide {tide}"); ph = t.sea()
    t.check(ph == OVER and t.land.green() >= T.NEED, f"the land is saved, {t.land.green()} green")
    t.says(f"THE LAND IS SAVED!    {t.land.green():02d}")

def lost(t):
    """A goat shut in on low ground drowns."""
    for n in range(40):
        p = t.cell("GC")
        if t.land.c[p][0] == 2: break
        for _ in range(30): t.frame()
        if t.z("GON") and t.land.c[t.cell("GC")][0] == 2: break
    # put it on low ground: the test may, the player cannot
    m = t.lab.m.ram; s = t.lab.sym; m[s["GC"] & 127] = 0x35; m[s["GH"] & 127] = 1
    t.was = None; t.sea(look=False); t.check(t.z("PH") == OVER and not t.z("GON"), "the sea takes a goat that cannot get up"); t.check(t.text().startswith("THE GOAT IS LOST"), t.text())

def chance(t, seed):
    r = random.Random(seed); done = 0
    for tide in range(3):
        for n in range(26):
            k = r.random()
            if k < .1: t.turn()
            else: done += t.do((r.randrange(6), r.randrange(6)), r.choice((0, 0, 1, 1, 2)))
            if n % 3 == 0: t.same(f"move {n}")
        if t.sea() == OVER: break
    t.check(done > 8, f"{done} cubes moved by chance")

PARTS = {"start": start, "turn": turn, "hands": hands, "idle": idle, "dike": dike, "lost": lost,
         **{f"chance{n}": (lambda t, n=n: chance(t, n)) for n in (1, 2, 3)}}
if __name__ == "__main__":
    out = []
    for name in sys.argv[1:] or PARTS:
        t = Tide(); PARTS[name](t); t.check(True, f"{t.pictures} pictures looked at, {t.steps} steps of the goat"); t.lab.finish(t.r); out += t.r
    report(out)
