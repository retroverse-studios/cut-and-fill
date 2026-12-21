"""The model of the look test: the world, the view and the pictures of the cubes.

    python3 tools/blocks.py build/gen      write the tables the cartridge includes
    python3 tools/blocks.py --look out.png draw sample screens as a TV would shape them

A screen of the world is 8 by 8 columns, 8 cubes high. It is seen from above
one corner. A cube is 12 dots wide and 12 tall, and its outline is a hexagon,
so the picture falls into triangles: 16 strips across, each 6 dots wide, and
in each strip a triangle every 3 rows. Each triangle shows half of one face of
one cube, or sky. To find which, walk from the eye into the world a cube at a
time until something solid is met. Changing one cube changes only 6 triangles.
"""
import os, sys

N, NZ = 8, 8                    # columns each way on a screen, and cubes high
SCREENS = 8                     # screens each way in the world
STRIPS, SW = 16, 6              # strips across, dots in a strip
ROWS = 72                       # picture rows; the line of text is under them
OY = 26                         # the picture row of the back corner of the ground, at level 0

AIR, GRASS, DIRT, STONE, WOOD, LEAF, HAY, WATER, SAND = range(9)
NAMES = ["AIR", "GRASS", "DIRT", "STONE", "WOOD", "LEAF", "HAY", "WATER", "SAND"]
TL, TR, LU, LD, RU, RD = range(6)   # the halves of the three faces a cube shows
HR = (2, 2, 1, 1, 0, 0)             # a triangle's half height, from its tall side


def rows_of(half):
    """The dots of a half face: (x in the strip 0-5, row 0-4)."""
    tall_right = half in (TL, LD, RU)
    return [(x, r) for x in range(6) for r in range(5) if abs(r - 2) <= HR[5 - x if tall_right else x]]


def face_xy(half, x, r):
    """Where a dot is on its face. A top: along 0-11 and down 0-4. A wall: from
    the cube's front edge 0-5, and down from the wall's top 0-5."""
    y = {TL: 0, TR: 0, LU: 3, RU: 3, LD: 6, RD: 6}[half] + r    # down from the hexagon's top
    if half == TL: return x, y
    if half == TR: return x + 6, y
    u = 5 - x if half in (LU, LD) else x
    return u, y - (5 - u // 2)


def dot(m, half, x, r):
    """Is this dot lit? There is one colour, so each material has a texture of
    its own, the same on all three faces. Tops are the brightest, left walls
    about half as bright and right walls nearly dark: that makes it a cube."""
    u, v = face_xy(half, x, r)
    if half in (TL, TR):
        rim = v == 4 - (5 - x if half == TL else x) // 2                # the top's front edge
        return {GRASS: (u, v) not in {(3, 2), (7, 3), (8, 1), (5, 1)},          # solid, with specks
                DIRT:  u % 2 == 0 and v % 2 == 0,                               # dots
                STONE: not rim,                                                 # plain slabs
                WOOD:  u % 3 != 1,                                              # upright lines
                LEAF:  (u + v) % 4 == 0 or (u - v) % 4 == 0 or v == 2 and u % 4 == 1,    # x's
                HAY:   (u + v) % 4 < 2,                                         # slanting straws
                WATER: v == 2 and 2 < u < 7 or v == 1 and u in (7, 8),          # a wave here and there
                SAND:  (u + v) % 2 == 0}[m]                                     # a fine chequer
    if half in (LU, LD):
        return {GRASS: v == 0 or v == 1 and u % 2 == 0 or v > 1 and v % 2 == 1 and u % 3 == 1,
                DIRT:  v % 2 == 1 and u % 3 == 1,
                STONE: u != 5 and v != 5 and (u + v) % 2 == 0,
                WOOD:  u % 2 == 1,
                LEAF:  (u + v) % 4 == 0 or (u - v) % 4 == 0,
                HAY:   (u + v) % 3 == 0,
                WATER: v % 3 == 1 and u % 4 < 2,
                SAND:  u % 2 == 0 and v % 2 == 0 or u % 4 == 1 and v % 4 == 1}[m]
    return {GRASS: v == 0 or v == 1 and u % 4 == 2,
            DIRT:  v % 4 == 1 and u % 3 == 1,
            STONE: u == 5 and v % 2 == 0 or v == 5 and u % 2 == 1,
            WOOD:  u % 3 == 1,
            LEAF:  (u + v) % 4 == 0 and v % 2 == 0,
            HAY:   (u + v) % 6 == 0,
            WATER: False,
            SAND:  u % 4 == 0 and v % 2 == 0}[m]


def lit_dot(shade, m, h, x, r):
    """Shade 1: a top in shadow."""
    return dot(m, h, x, r) and not (shade and h in (TL, TR) and (face_xy(h, x, r)[0] + r) % 2)


# Two sets of the 48 half faces: lit, and the same with the tops in shadow.
SETS = [{(m, h): [sum((0x80 >> x) for x in range(6) if (x, r) in set(rows_of(h)) and lit_dot(st, m, h, x, r))
                  for r in range(5)] for m in range(1, 9) for h in range(6)} for st in range(2)]


# ---------------------------------------------------------------- the view
def triangle(s, k):
    """Triangle k of strip s: (tall side is right, its middle row)."""
    return (s + k) % 2 == 1, OY - 6 * NZ + 2 + 3 * k


def look(solid, s, k):
    """What triangle k of strip s shows: (i, j, z, half), or None for sky.
    solid(i, j, z) says whether a cube is there; off the screen is not."""
    right, _ = triangle(s, k)
    c = s - 7 if right else s - 8           # i - j of the column whose top it could be
    q = k                                   # i + j of that column at the top level
    i, j = (q + c) // 2, (q - c) // 2
    for z in range(NZ - 1, -1, -1):
        if solid(i, j, z): return i, j, z, TL if right else TR
        if right:
            if solid(i - 1, j, z): return i - 1, j, z, RU
            if solid(i - 1, j - 1, z): return i - 1, j - 1, z, LD
        else:
            if solid(i, j - 1, z): return i, j - 1, z, LU
            if solid(i - 1, j - 1, z): return i - 1, j - 1, z, RD
        i -= 1; j -= 1
    return None


# ---------------------------------------------------------------- the goat
# It fills the outline of one cube, 12 dots by 11, and faces right; facing left is its
# mirror image. What is lit gets a dark edge a dot wide, so it shows on grass and on black.
GOAT = {
    "stand": """
............
......##....
........#...
.......####.
.#.....##.#.
..#######...
..######....
..######....
..#.#.##....
..#.#..#....
............""",
    "walk": """
............
......##....
........#...
.......####.
#......##.#.
.########...
..######....
..######....
...##.#.#...
..#..##.....
............""",
    "graze": """
............
............
............
.#..........
..######....
..#######...
..######.##.
..#.#..####.
..#.#..#.##.
..#.#..#....
............"""}
POSES = [(n, left) for left in (0, 1) for n in ("stand", "walk", "graze")]


def goat_dots(pose):
    """What is lit, and its dark edge: two sets of (0-11, 0-10)."""
    name, left = POSES[pose]
    lit = {(11 - x if left else x, y) for y, row in enumerate(GOAT[name].split()) for x, ch in enumerate(row) if ch == "#"}
    near = {(x + a, y + b) for x, y in lit for a in (-1, 0, 1) for b in (-1, 0, 1)}
    return lit, near - lit


HEX = {TL: (0, 0), LU: (0, 3), LD: (0, 6), TR: (6, 0), RU: (6, 3), RD: (6, 6)}       # where each half face is in the outline


def goat_tiles(pose, part):
    """The goat cut into the six half faces of a cube, 5 rows each. part 0: all its dots, 1 the edge, 2 the rest."""
    lit, edge = goat_dots(pose)
    dots = (lit | edge, edge, lit)[part]
    return [[sum(0x80 >> x for x, rr in rows_of(h) if rr == r and (HEX[h][0] + x, HEX[h][1] + r) in dots) for r in range(5)] for h in range(6)]


def dark_on(m):
    """The goat is dark on ground with a bright top, and bright on the rest."""
    return m in (GRASS, STONE, WOOD)


KS = range(7, 31)               # the triangles of a strip that are drawn: middle rows 1 to 70


def shaded(solid, i, j, z):
    """The sun is low over the left-hand edge: is the top of this cube in shadow?"""
    return any(solid(i - n, j, z + n) for n in range(1, NZ - z))


def in_pit(solid, i, j, z, half):
    """Is this wall inside a narrow pit, with ground two or three columns in front of it? Then it is black."""
    if half in (LU, LD): return solid(i, j + 2, z) or solid(i, j + 3, z)
    return half in (RU, RD) and (solid(i + 2, j, z) or solid(i + 3, j, z))


def render(col, goat=None):
    """The set of lit dots of a screen. col[i][j] is 8 cubes, lowest first. goat is
    (i, j, z, pose, dark): it stands in an empty place, and what is nearer the eye hides it."""
    solid = lambda i, j, z: 0 <= i < N and 0 <= j < N and col[i][j][z] != AIR
    out = set()
    for s in range(STRIPS):
        for k in KS:
            hit = look(solid, s, k)
            if hit is None: continue
            i, j, z, h = hit
            if in_pit(solid, i, j, z, h): continue
            top = triangle(s, k)[1] - 2
            sh = h in (TL, TR) and shaded(solid, i, j, z)
            st = int(sh)
            for r, bits in enumerate(SETS[st][col[i][j][z], h]):
                if 0 <= top + r < ROWS:
                    out |= {(s * 6 + x, top + r) for x in range(6) if bits & (0x80 >> x)}
    if goat:
        there = lambda i, j, z: solid(i, j, z) or (i, j, z) == goat[:3]
        for s in range(STRIPS):
            for k in KS:
                hit = look(there, s, k)
                if hit is None or hit[:3] != goat[:3]: continue
                top = triangle(s, k)[1] - 2
                all_, off = goat_tiles(goat[3], 0)[hit[3]], goat_tiles(goat[3], 2 if goat[4] else 1)[hit[3]]
                for r in range(5):
                    if not 0 <= top + r < ROWS: continue
                    out |= {(s * 6 + x, top + r) for x in range(6) if all_[r] & (0x80 >> x)}
                    out -= {(s * 6 + x, top + r) for x in range(6) if off[r] & (0x80 >> x)}
    return out


# ---------------------------------------------------------------- the flat views
# The sheet: on the left the plan, from straight above, each column with its
# height; on the right two cuts through the cursor, one along each way.
def flat(m, x, y):
    """A material seen flat: a pattern of 4 by 4 dots, with the texture of its cube."""
    x, y = x % 4, y % 4
    return {AIR: 0, GRASS: (x, y) != (1, 1), DIRT: x % 2 == 0 and y % 2 == 0, STONE: 1, WOOD: x % 2 == 0,
            LEAF: (x + y) % 4 == 0 or (x - y) % 4 == 0, HAY: (x + y) % 4 < 2, WATER: y == 1 and x < 2, SAND: (x + y) % 2 == 0}[m]


PLAN_Y, CUT_Y, CUT_X = 4, (0, 40), 64
DIGITS = {1: (2, 6, 2, 2, 7), 2: (7, 1, 7, 4, 7), 3: (7, 1, 3, 1, 7), 4: (5, 5, 7, 1, 1), 5: (7, 4, 7, 1, 7), 6: (7, 4, 7, 5, 7),
          7: (7, 1, 1, 2, 2), 8: (7, 5, 7, 5, 7)}


def height(c): return max([z + 1 for z in range(NZ) if c[z]], default=0)
def top_of(c): return c[height(c) - 1] if height(c) else AIR


def plan_cell(c):
    """8 rows of 8 dots: the top cube's material, and the height in a dark box."""
    h = height(c); m = top_of(c)
    rows = [sum(0x80 >> x for x in range(8) if flat(m, x, y)) for y in range(8)]
    for y in range(1, 8):
        rows[y] &= ~0x1F & 0xFF
        if h and 2 <= y < 7: rows[y] |= DIGITS[h][y - 2] << 1
    return rows


MAN = [(1,), (0, 1, 2), (0, 2)]         # the figure on the strip: head, arms, legs


def strip(over, under, c, below, z):
    """The side view above the picture: 8 columns of the upper side, the 8 beneath them, and the
    figure on column c, standing at level z, on the under side if below. Two sets of dots: the
    upper side, rows 0 to 7 for levels 7 to 0, and the under side, rows 0 to 6 for levels 1 to 7."""
    a, b = set(), set()
    for i in range(N):
        for lev in range(NZ):
            for m, row, out, side in ((over[i][lev], 7 - lev, a, 0), (under[i][lev], lev - 1, b, 1)):
                if m == AIR or row < 0: continue
                for x in range(12):
                    lit = x % 3 == 0 if m == WATER else 3 <= x < 9 if m in (WOOD, LEAF) else not side or (x + lev) % 2 == 0
                    if lit: out.add((i * 12 + x, row))
    z = min(z, 5)
    for r, xs in enumerate(MAN):
        row = z + 1 - r if below else 5 - z + r
        if row >= 0: (b if below else a).symmetric_difference_update((c * 12 + 5 + x, row) for x in xs)
    return a, b


# ---------------------------------------------------------------- the menu
# While fire is held the strip is the menu: eight places 12 dots wide, a picture in each on
# the upper rows and how many you have on the lower. The last place is empty.
TOOLS = (0, DIRT, STONE, WOOD, LEAF, HAY, SAND)         # what can be in hand. 0 is the pick
ICONS = """
...#####....  ............  ...#####....  .#..#..#..#.  ......###...  .#.#.#.#.#..  ............
..#..#..#...  ............  ..##.####...  .##########.  ....#####...  ..#.#.#.#...  ............
.#...#...#..  ....##......  .###.#####..  .#..#..#..#.  ...###.##...  ...#.#.#....  ......#.....
.....#......  ...#..#.....  .####.####..  .#..#..#..#.  ..###.###...  ...#####....  ....#.#.#...
.....#......  ..#.#..#....  .###..####..  .##########.  ..##.###....  ...#.#.#....  ...#.#.#.#..
.....#......  .#.#..#.#...  .##########.  .#..#..#..#.  ..#.###.....  ..#.#.#.#...  ..#.#.#.#.#.
.....#......  .##########.  .##########.  .#..#..#..#.  .#..........  .#.#.#.#.#..  .#.#.#.#.#..
............  ............  ............  ............  ............  ............  ............"""
FIG = {0: (7, 5, 5, 5, 7), 9: (7, 5, 7, 1, 7), **DIGITS}


def icon(slot):
    """The 8 rows of a place, 12 dots each, the leftmost the highest bit."""
    if slot >= len(TOOLS): return [0] * 8
    return [int(row.split()[slot].replace(".", "0").replace("#", "1"), 2) for row in ICONS.strip().split("\n")]


def menu(stock, tool):
    """Two sets of dots, as strip() gives. stock[m] is how many there are of a material."""
    a, b = set(), set()
    for slot in range(8):
        up = icon(slot); down = [0] * 7
        if 0 < slot < len(TOOLS):
            n = stock[TOOLS[slot]]
            for r in range(5): down[1 + r] = (FIG[n // 10][r] << 7 if n > 9 else 0) | FIG[n % 10][r] << 3
        if slot < len(TOOLS) and TOOLS[slot] == tool: up = [v ^ 0xFFF for v in up]; down = [v ^ 0xFFF for v in down]
        for rows, out in ((up, a), (down, b)):
            out |= {(slot * 12 + x, r) for r, v in enumerate(rows) for x in range(12) if v & (0x800 >> x)}
    return a, b


def sheet(col, cx, cy):
    out = set()
    for i in range(N):
        for j in range(N):
            for y, b in enumerate(plan_cell(col[i][j])):
                out |= {(i * 8 + x, PLAN_Y + j * 8 + y) for x in range(8) if b & (0x80 >> x)}
    for cut in (0, 1):
        for n in range(N):
            c = col[n][cy] if cut == 0 else col[cx][n]
            for z in range(NZ):
                out |= {(CUT_X + n * 4 + x, CUT_Y[cut] + (7 - z) * 4 + y) for x in range(4) for y in range(4) if flat(c[z], x, y)}
    return out


# ---------------------------------------------------------------- the world
import math
SEA = 2                         # water fills up to and including this level


# The world is a sheet folded in half: rows 0 to 31 of the 64 are the upper side
# and 32 to 63 the under side, so that column x, y has x, 63 - y beneath it. The
# two share their lowest cube. Off any edge the world goes on at the other one.
def ground(x, y):
    """The land's height, 1 to 6, at column x, y of the 64 by 64 world."""
    t = math.tau / 64
    a = math.sin(2 * x * t + PH[0]) + math.sin(2 * y * t + PH[1]) + math.sin((x + y) * t + PH[2]) + .7 * math.sin(3 * (x - y) * t + PH[3])
    return max(1, min(6, int(round(2.9 + a * .95))))


PH = (5.8, 5.9, 2.2, 2.2)       # chosen so that the first screen has grass, a tree and a pond


def under(y): return y >= 32


def column(x, y):
    """The 8 cubes of a column as the land is made, lowest first."""
    h = ground(x, y)
    c = [AIR] * NZ
    for z in range(h):
        c[z] = STONE if z < h - 2 or h >= 5 else DIRT
    c[0] = STONE
    if h <= SEA:
        c[h - 1] = SAND
        for z in range(h, SEA + 1): c[z] = WATER
        c[0] = STONE
    elif h == SEA + 1 and any(ground(x + a, y + b) <= SEA for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1))):
        c[h - 1] = SAND
    elif h < 5:
        c[h - 1] = SAND if under(y) else GRASS          # underneath it is a desert, with pillars for trees
        if tree(x, y):
            trunk, crown = (STONE, STONE) if under(y) else (WOOD, LEAF)
            c[h] = trunk; c[h + 1] = crown
            if (x * 3 + y) % 2: c[h + 1] = trunk; c[h + 2] = crown
    return c


def tree(x, y):
    """A few on every screen; and on the upper side, where a slow wave is high, a forest."""
    n = (x + 16) * 37 + y * 101 + (x + 16) * y * 7
    if n % 19 == 0: return True
    t = math.tau / 64
    wood = math.sin(3 * x * t + WOODS[0]) + math.sin(4 * y * t + WOODS[1]) + math.sin((2 * x - 3 * y) * t + WOODS[2])
    return not under(y) and wood > WOODS[3] and n % 3 == 0


WOODS = (0, math.tau / 8, 0, 0)


def screen(sx, sy):
    return [[column(sx * 8 + i, sy * 8 + j) for j in range(N)] for i in range(N)]


# ---------------------------------------------------------------- pictures to look at
def ntsc(c):
    """An approximate RGB for an NTSC colour byte."""
    hue, lum = c >> 4, (c & 14) / 14
    y = .08 + lum * .86 if c else 0
    if hue == 0: i = q = 0
    else:
        a = math.radians(-(hue - 1) * 25.7 + 123 + 57 -  0)
        i, q = math.cos(a - math.radians(33)) * .23 * -1, math.sin(a - math.radians(33)) * .23
        i, q = .24 * math.cos(math.radians(103 - 25.7 * (hue - 1) - 90)), .24 * math.sin(math.radians(103 - 25.7 * (hue - 1) - 90))
    r, g, b = y + .956 * i + .621 * q, y - .272 * i - .647 * q, y - 1.106 * i + 1.703 * q
    return tuple(max(0, min(255, int(v * 255))) for v in (r, g, b))


def draw(dots, bg, fg, rows=ROWS):
    from PIL import Image
    im = Image.new("RGB", (96, rows))
    for y in range(rows):
        for x in range(96):
            im.putpixel((x, y), fg(y) if (x, y) in dots else bg(y))
    return im.resize((96 * 6, rows * 7), 0)


KINDS = sorted({tuple(column(x, y)) for x in range(64) for y in range(64)})


def table(f, name, vals):
    f.write(name + "\n")
    vals = list(vals)
    for i in range(0, len(vals), 16):
        f.write("        .byte " + ",".join(f"${v:02X}" for v in vals[i:i + 16]) + "\n")


def world_map(top):
    """All 64 screens, a dot a column. top(x, y) is the material on top."""
    return {(16 + x, PLAN_Y + y) for x in range(64) for y in range(64) if flat(top(x, y), x, y)}


def tables(folder):
    os.makedirs(folder, exist_ok=True)
    shifts = [0, 6, 4, 2]                       # where strips 0, 1, 2, 3 start in their byte
    for st, tiles in enumerate(SETS):
        with open(os.path.join(folder, f"tiles{st}.inc"), "w") as f:
            f.write("; made by tools/blocks.py. The half faces, moved to each place in a byte: left byte, right byte.\n")
            flat_ = [b for m in range(1, 9) for h in range(6) for b in tiles[m, h]]
            flat_ += [0] * (256 - len(flat_))   # 240 to 244: sky
            for n, sh in enumerate(shifts):
                table(f, f"Tile{st}L{n}", [b >> sh for b in flat_])
                table(f, f"Tile{st}R{n}", [(b << (8 - sh)) & 0xFF for b in flat_])
    for part in range(3):
        with open(os.path.join(folder, f"goat{part}.inc"), "w") as f:
            f.write("; made by tools/blocks.py. The goat's six pictures in half faces, as the cubes are. Byte 0 is not used.\n")
            flat_ = [0] + [b for p in range(len(POSES)) for h in goat_tiles(p, part) for b in h]
            for n, sh in enumerate(shifts):
                table(f, f"Goat{part}L{n}", [b >> sh for b in flat_])
                if n == 0: f.write(["MixOr   MIX ora", "MixEor  MIX eor", "        MIX eor"][part] + "\n")     # in the space left over: see main.asm
                f.write("        ds 255 - [[* - 1] & $FF]\n")
                table(f, f"Goat{part}R{n}", [(b << (8 - sh)) & 0xFF for b in flat_])
                f.write("        ds 255 - [[* - 1] & $FF]\n")
    with open(os.path.join(folder, "flat.inc"), "w") as f:
        f.write("; made by tools/blocks.py. The materials seen flat: 4 rows each, the 4 dots twice over.\n")
        table(f, "FlatTab", [17 * sum(8 >> x for x in range(4) if flat(m, x, y)) for m in range(9) for y in range(4)])
        table(f, "Digits", [b << 1 for h in range(1, 9) for b in DIGITS[h]] + [0] * 5)          # and nothing, for a hole right through
    with open(os.path.join(folder, "masks.inc"), "w") as f:
        f.write("; made by tools/blocks.py. Which dots of a byte a triangle leaves alone.\n")
        ml, mr = [], []
        for sh in shifts:
            for half in (TL, TR):
                for r in range(5):
                    b = sum(0x80 >> x for x, rr in rows_of(half) if rr == r)
                    ml.append(~(b >> sh) & 0xFF); mr.append(~(b << (8 - sh)) & 0xFF)
        table(f, "MaskL", ml); table(f, "MaskR", mr)
    assert len(KINDS) <= 16
    with open(os.path.join(folder, "land.inc"), "w") as f:
        f.write("; made by tools/blocks.py. The land, a kind of column a nibble, even column low.\n")
        kind = lambda x, y: KINDS.index(tuple(column(x, y)))
        table(f, "Land", [kind(x, y) | kind(x + 1, y) << 4 for y in range(64) for x in range(0, 64, 2)])
    with open(os.path.join(folder, "kindtop.inc"), "w") as f:
        f.write("; made by tools/blocks.py. The flat patterns again, and the material on top of each kind of column, times 4.\n")
        table(f, "MapTab", [17 * sum(8 >> x for x in range(4) if flat(m, x, y)) for m in range(9) for y in range(4)])
        table(f, "KindTop", [4 * top_of(k) for k in KINDS])
    with open(os.path.join(folder, "kinds.inc"), "w") as f:
        f.write("; made by tools/blocks.py. The kinds of column: 8 cubes, lowest first, two to a byte, lower one low.\n")
        table(f, "KindTab", [k[z] | k[z + 1] << 4 for k in KINDS for z in range(0, 8, 2)])
    with open(os.path.join(folder, "menu.inc"), "w") as f:
        f.write("; made by tools/blocks.py. The menu's pictures, 8 rows a place: the whole byte of the 12 dots, then the byte shared with the place beside it.\n")
        half = [slot % 2 for slot in range(8) for _ in range(8)]; rows = [v for slot in range(8) for v in icon(slot)]
        table(f, "MenuA", [v & 0xFF if odd else v >> 4 for v, odd in zip(rows, half)])
        table(f, "MenuB", [v >> 8 if odd else (v & 15) << 4 for v, odd in zip(rows, half)])
        figs = [b << 3 for n in range(10) for b in FIG[n]] + [0] * 5
        table(f, "Figure", figs)
        table(f, "FigUp", [b << 4 & 0xFF for b in figs])
        table(f, "FigDown", [b >> 4 for b in figs])
    with open(os.path.join(folder, "kinds2.inc"), "w") as f:
        f.write("; made by tools/blocks.py. The kinds of column again, for the strip's slice.\n")
        table(f, "StripKind", [k[z] | k[z + 1] << 4 for k in KINDS for z in range(0, 8, 2)])


if __name__ == "__main__":
    if sys.argv[1] == "--look":
        from PIL import Image
        ims = []
        def edit(c):
            for i in range(3, 6):
                for j in range(3, 6):
                    t = max(z for z in range(NZ) if c[i][j][z]) 
                    if i < 5 or j < 5: 
                        for z in range(t + 1, 6): c[i][j][z] = STONE if z < 5 else WOOD
            return c
        flat = [[[STONE, DIRT, GRASS] + [0] * 5 for _ in range(8)] for _ in range(8)]
        for m in range(1, 9):
            for z in range(3, 5): flat[(m - 1) % 4 * 2][1 + (m - 1) // 4 * 4][z] = m
        for c in (flat, edit(screen(2, 2)), screen(1, 4), screen(3, 1), screen(5, 5), screen(6, 3)):
            ims.append(draw(render(c), lambda y: (0, 0, 0), lambda y: (150, 220, 120)))
        W, H = ims[0].size
        o = Image.new("RGB", (W * 3 + 20, H * 2 + 10), (90, 90, 90))
        for n, im in enumerate(ims): o.paste(im, ((n % 3) * (W + 10), (n // 3) * (H + 10)))
        o.save(sys.argv[2])
    else:
        tables(sys.argv[1])
