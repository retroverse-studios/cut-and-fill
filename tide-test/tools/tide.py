"""The model of the tide test: the land, the sea's rules and the pictures of the cubes.

    python3 tools/tide.py build/gen        write the tables the cartridge includes
    python3 tools/tide.py --look out.png   the land at the start, and at each tide if nobody does anything

The land is 6 by 6 columns with no holes in them, so a column is a height, 0 to 5,
and which of its cubes are stone. It is seen from above one corner. A cube is 16
dots wide and 16 tall, so the picture falls into 12 strips 8 dots wide, which is
one byte, and in a strip a triangle every 4 rows, as in the look test.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "look-test", "tools"))
import blocks                                           # the goat is the look test's

N, TOP = 6, 5                                           # columns each way, and the most cubes in one
EARTH, GRASS, STONE, WATER = 1, 2, 3, 4
TL, TR, LU, LD, RU, RD = range(6)
HN_HALF = (TL, LU, LD, TR, RU, RD)                      # the six halves of a cube, as they are drawn
K0, K1 = 2, 19                                          # the triangles of a strip that are drawn
ROWS = 74                                               # the text is under them
TIDES, NEED = 3, 4                                      # how many tides, and the green squares the goat needs
LAND = """
4s 4s 3g 3g 2e 1e
4s 3g 3g 2g 2g 1e
3g 3g 3g 2g 1e 1e
3g 2g 2g 2g 1e 1e
2e 2g 1e 1e 1e 1e
1e 1e 1e 1e 1e 1e"""


class Land:
    """cells[i, j] = [height, stone bits, grass, sea edge]"""
    def __init__(self):
        self.c = {}
        for j, r in enumerate(LAND.split("\n")[1:]):
            for i, t in enumerate(r.split()):
                h = int(t[0]); self.c[i, j] = [h, (1 << h) - 1 if t[1] == "s" else 0, t[1] == "g", 5 in (i, j)]
        self.wet = set(); self.level = 1; self.earth = self.stone = 0; self.tide = 1

    def near(self, p): return [q for q in ((p[0] + 1, p[1]), (p[0] - 1, p[1]), (p[0], p[1] + 1), (p[0], p[1] - 1)) if q in self.c]
    def high(self, p): return self.level if p in self.wet else self.c[p][0]
    def green(self): return sum(c[2] for c in self.c.values())
    def stony(self, p): h, s, _, _ = self.c[p]; return h and s >> (h - 1) & 1

    def dig(self, p):
        c = self.c[p]
        if not c[0]: return False
        if self.stony(p): self.stone += 1
        else: self.earth += 1
        c[0] -= 1; c[1] &= (1 << c[0]) - 1; c[2] = False
        return True

    def put(self, p, m):
        c = self.c[p]
        if c[0] == TOP or not (self.earth if m == EARTH else self.stone): return False
        if m == EARTH: self.earth -= 1
        else: self.stone -= 1; c[1] |= 1 << c[0]
        c[0] += 1; c[2] = False
        return True

    def flood(self, level):
        """The sea comes in from its two edges, to anywhere lower than `level` that it can reach."""
        self.level = level; more = True
        while more:
            more = {p for p, c in self.c.items() if p not in self.wet and c[0] < level and (c[3] or any(q in self.wet for q in self.near(p)))}
            self.wet |= more

    def ebb(self):
        """The sea goes out: it washes the top off bare earth it has been level with, fills
        holes in its bed, and kills grass it has covered. Grass spreads one square on dry earth."""
        for p, c in self.c.items():
            if p in self.wet: c[2] = False; c[0] = max(c[0], 1)
            elif c[0] == self.level and not c[2] and not self.stony(p) and (c[3] or any(q in self.wet for q in self.near(p))): c[0] -= 1
        grow = [p for p, c in self.c.items() if p not in self.wet and c[0] and not c[2] and not self.stony(p) and any(self.c[q][2] for q in self.near(p))]
        for p in grow: self.c[p][2] = True
        self.wet = set(); self.level = 1

    def turn(self):
        """A quarter turn of the view."""
        spin = lambda p: (N - 1 - p[1], p[0])
        self.c = {spin(p): c for p, c in self.c.items()}; self.wet = {spin(p) for p in self.wet}


# ---------------------------------------------------------------- the picture
def tall_right(s, k): return (s + k) % 2 == 1
def reach(right, x): return (x if right else 7 - x) // 2        # half the triangle's height at dot x


def tile(m, half):
    """Seven rows of a byte. Tops are bright, left walls dim, right walls black but for their corner."""
    out = [0] * 7
    for x in range(8):
        hr = reach(half in (TL, LD, RU), x)
        for r in range(-hr, hr + 1):
            v = r + 3 + {TL: 0, TR: 0, LU: 4, RU: 4, LD: 8, RD: 8}[half]
            if half in (TL, TR):
                u = x + 8 * (half == TR); edge = v == 6 - (7 - u if u < 8 else u - 8) // 2
                on = {EARTH: (u + v) % 2 == 0, GRASS: (u, v) != (7, 3), STONE: not edge, WATER: v == 3 and 4 <= u < 9, 5: True}[m]
            else:
                left = half in (LU, LD); u = 7 - x if left else x; v -= 7 - u // 2
                if left: on = v % 4 == 1 and u % 4 < 2 if m == WATER else v != 7 and u != 7 and (u + v) % 2 == 0 if m == STONE else v % 3 == 1 and u % 3 == 1
                else: on = m != WATER and u == 7 and v % 2 == 0
            if on: out[r + 3] |= 0x80 >> x
    return out


FULL = 25                                               # tiles: 0 nothing, 1-24 a material's six halves, 25 and 26 a lit top
TILES = [[0] * 7] + [tile(m, h) for m in range(1, 5) for h in range(6)] + [tile(5, TL), tile(5, TR)]
POSES = blocks.POSES


def goat_tiles(pose, part):
    """The goat cut into the six halves of a cube. part 0: its dots and the dark edge round it, 1: its dots."""
    lit, edge = blocks.goat_dots(pose); dots = (lit | edge, lit)[part]; out = []
    for h in HN_HALF:
        y0 = {TL: 0, TR: 0, LU: 4, RU: 4, LD: 8, RD: 8}[h]; x0 = 8 * (h in (TR, RU, RD))
        out.append([sum(0x80 >> x for x in range(8) if abs(r - 3) <= reach(h in (TL, LD, RU), x) and (x0 + x - 2, y0 + r - 2) in dots) for r in range(7)])
    return out


def hexagon(p, z):
    """Where the cube at level z is: its left strip, and its top triangle."""
    return 5 + p[0] - p[1], p[0] + p[1] + 2 * (4 - z)


def look(land, s, k):
    """(tile, how near) of triangle k of strip s: down the line of sight, a level at a time."""
    right = tall_right(s, k); i = (k + s - 5 - (not right)) // 2; j = k - i
    for z in range(TOP - 1, -1, -1):
        for n, (a, b, h) in enumerate(((i, j, TL), (i - 1, j, RU), (i - 1, j - 1, LD)) if right else ((i, j, TR), (i, j - 1, LU), (i - 1, j - 1, RD))):
            if (a, b) in land.c and land.high((a, b)) > z:
                c = land.c[a, b]
                m = WATER if z >= c[0] else STONE if c[1] >> z & 1 else GRASS if c[2] and z == c[0] - 1 else EARTH
                return (m - 1) * 6 + h + 1, (z + 1) * 4 + 3 - n
        i -= 1; j -= 1
    return 0, 0


def render(land, goat=None):
    """The dots lit. goat is (column, pose)."""
    out = set()
    if goat: gs, gk = hexagon(goat[0], land.high(goat[0])); pics = [goat_tiles(goat[1], n) for n in (0, 1)]
    for s in range(12):
        for k in range(K0, K1 + 1):
            t, near = look(land, s, k); rows = TILES[t]
            if goat and 0 <= s - gs < 2 and 0 <= k - gk < 3 and (land.high(goat[0]) + 1) * 4 + 3 - (k - gk) > near:
                n = (s - gs) * 3 + k - gk
                rows = [b & ~a | c for b, a, c in zip(rows, pics[0][n], pics[1][n])]
            out |= {(s * 8 + x, 4 * k - 8 + r) for r, b in enumerate(rows) for x in range(8) if b & 0x80 >> x}
    return {p for p in out if p[1] < ROWS}


def picture(dots):
    return blocks.draw(dots, lambda y: (0, 0, 0), lambda y: (136, 236, 136), ROWS)


# ---------------------------------------------------------------- the cartridge's tables
def tables(folder):
    os.makedirs(folder, exist_ok=True)
    with open(os.path.join(folder, "tiles.inc"), "w") as f:
        f.write("; made by tools/tide.py. The pictures, 7 rows each.\n")
        blocks.table(f, "TileTab", [b for t in TILES for b in t])
        blocks.table(f, "Mul7", [7 * n for n in range(len(TILES))])
        f.write("        ALIGN 256\n")
        for n, name in enumerate(("GoatEdge", "GoatLit")):
            blocks.table(f, name, [b for p in range(len(POSES)) for t in goat_tiles(p, n) for b in t]); f.write("        ALIGN 256\n")
    with open(os.path.join(folder, "land.inc"), "w") as f:
        f.write("; made by tools/tide.py. The land at the start, row by row: height, 8 more for grass, 16 for a hill of stone.\n")
        a = Land(); blocks.table(f, "LandTab", [c[0] | 8 * c[2] | 16 * bool(c[1]) for j in range(N) for i in range(N) for c in [a.c[i, j]]])


if __name__ == "__main__":
    if sys.argv[1] == "--look":
        from PIL import Image
        a = Land(); ims = [picture(render(a, ((2, 2), 0)))]
        for t in range(TIDES):
            for lev in range(2, t + 3): a.flood(lev)
            ims.append(picture(render(a, ((1, 1), 3)))); a.ebb(); print("tide", t + 1, "green", a.green())
        w, h = ims[0].size; o = Image.new("RGB", (2 * w + 10, 2 * h + 10), (60, 60, 60))
        for n, im in enumerate(ims): o.paste(im, (n % 2 * (w + 10), n // 2 * (h + 10)))
        o.save(sys.argv[2])
    else: tables(sys.argv[1])
