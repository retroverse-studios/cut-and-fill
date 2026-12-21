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

AIR, GRASS, DIRT, STONE, WOOD, LEAF, BRICK, WATER, SAND = range(9)
NAMES = ["AIR", "GRASS", "DIRT", "STONE", "WOOD", "LEAF", "BRICK", "WATER", "SAND"]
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


SPECKS = {(3, 2), (7, 3), (8, 1)}
KNOT = {(4, 2), (5, 1), (6, 1), (7, 2), (5, 3), (6, 3)}


def dot(m, half, x, r):
    """Is this dot lit? Tops are nearly solid, left walls half lit, right
    walls nearly dark, whatever the material: that is what makes a cube."""
    u, v = face_xy(half, x, r)
    if half in (TL, TR):
        rim = v == 4 - (5 - x if half == TL else x) // 2       # the top's front edge
        return {GRASS: (u, v) not in SPECKS,
                DIRT:  (u + v) % 2 == 0 or v % 2 == 0,
                STONE: not rim,
                WOOD:  not rim and (u, v) not in KNOT,
                LEAF:  (u * 3 + v * 5) % 4 != 0,
                BRICK: not rim and (u + 2 * v) % 6 != 2,
                WATER: v == 2 and 2 < u < 7 or v == 1 and u in (7, 8),
                SAND:  u % 2 == 0 or v % 2 == 0 and u % 4 == 1}[m]
    if half in (LU, LD):
        check = (u + v) % 2 == 0
        return {GRASS: v == 0 or v == 1 and u % 3 != 1 or v > 1 and check and v % 2 == 0,
                DIRT:  check and v % 2 == 0,
                STONE: check,
                WOOD:  u % 2 == 1,
                LEAF:  (u * 3 + v * 5) % 4 < 2,
                BRICK: v % 3 != 2,
                WATER: v % 3 == 1 and u % 4 < 2,
                SAND:  check or v % 2 == 0 and u % 4 == 1}[m]
    return {GRASS: v == 0 or v == 1 and u % 4 == 2,
            DIRT:  u == 2 and v % 3 == 1,
            STONE: u % 4 == 1 and v % 4 == 2 or u % 4 == 3 and v % 4 == 0,
            WOOD:  u % 3 == 1,
            LEAF:  (u * 3 + v * 5) % 7 < 2,
            BRICK: v % 3 == 0 and u % 2 == 0,
            WATER: False,
            SAND:  u % 2 == 0 and v % 2 == 0}[m]


TILES = {(m, h): [sum((0x80 >> x) for x in range(6) if (x, r) in set(rows_of(h)) and dot(m, h, x, r))
                  for r in range(5)] for m in range(1, 9) for h in range(6)}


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


KS = range(7, 31)               # the triangles of a strip that are drawn: middle rows 1 to 70


def render(col, lit=None):
    """The set of lit dots of a screen. col[i][j] is 8 cubes, lowest first."""
    solid = lambda i, j, z: 0 <= i < N and 0 <= j < N and col[i][j][z] != AIR
    out = set()
    for s in range(STRIPS):
        for k in KS:
            hit = look(solid, s, k)
            if hit is None: continue
            i, j, z, h = hit
            mid = triangle(s, k)[1]
            for r, bits in enumerate(TILES[col[i][j][z], h]):
                y = mid - 2 + r
                if 0 <= y < ROWS:
                    out |= {(s * 6 + x, y) for x in range(6) if bits & (0x80 >> x)}
    return out


# ---------------------------------------------------------------- the world
import math
SEA = 2                         # water fills up to and including this level


def ground(x, y):
    """The land's height, 1 to 6, at column x, y of the 64 by 64 world."""
    x += 16                                     # so that the first screen has grass, trees and a shore
    a = math.sin(x / 5.1 + 1.3) + math.sin(y / 6.3 + .4) + math.sin((x + y) / 9.7) + .7 * math.sin((x - y) / 4.3 + 2)
    return max(1, min(6, int(round(2.9 + a * .95))))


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
    elif h == SEA + 1 and any(ground(x + a, y + b) <= SEA for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1))):
        c[h - 1] = SAND
    elif h < 5:
        c[h - 1] = GRASS
        if tree(x, y):
            c[h] = WOOD; c[h + 1] = LEAF
            if h < 5 and (x * 3 + y) % 2: c[h + 1] = WOOD; c[h + 2] = LEAF
    return c


def tree(x, y):
    x += 16
    return (x * 37 + y * 101 + x * y * 7) % 19 == 0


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


# Colours, one for each picture row from the top: what is not lit, and what is.
def ramp(steps):
    """[(first row, colour)...] to 80 colours."""
    return [[c for r, c in steps if r <= y][-1] for y in range(80)]


BG = ramp([(0, 0x80), (73, 0x00)])              # one deep blue: it is the sky, the sea and the shadows
FG = ramp([(0, 0xDE), (22, 0xDC), (56, 0xEC), (73, 0x0E)])


def tables(folder):
    os.makedirs(folder, exist_ok=True)
    shifts = [0, 6, 4, 2]                       # where strips 0, 1, 2, 3 start in their byte
    with open(os.path.join(folder, "tiles.inc"), "w") as f:
        f.write("; made by tools/blocks.py. The half faces, moved to each place in a byte: left byte, right byte.\n")
        flat = [b for m in range(1, 9) for h in range(6) for b in TILES[m, h]]
        flat += [0] * (256 - len(flat))         # 240 to 244: sky
        for n, sh in enumerate(shifts):
            table(f, f"TileL{n}", [b >> sh for b in flat])
            table(f, f"TileR{n}", [(b << (8 - sh)) & 0xFF for b in flat])
    with open(os.path.join(folder, "masks.inc"), "w") as f:
        f.write("; made by tools/blocks.py. Which dots of a byte a triangle leaves alone.\n")
        ml, mr = [], []
        for sh in shifts:
            for half in (TL, TR):
                for r in range(5):
                    b = sum(0x80 >> x for x, rr in rows_of(half) if rr == r)
                    ml.append(~(b >> sh) & 0xFF); mr.append(~(b << (8 - sh)) & 0xFF)
        table(f, "MaskL", ml); table(f, "MaskR", mr)
    with open(os.path.join(folder, "colours.inc"), "w") as f:
        f.write("; made by tools/blocks.py. The kernel counts rows up from the bottom.\n")
        table(f, "RowBg", BG[::-1]); table(f, "RowFg", FG[::-1])
    assert len(KINDS) <= 16
    with open(os.path.join(folder, "land.inc"), "w") as f:
        f.write("; made by tools/blocks.py. The land, a kind of column a nibble, even column low.\n")
        kind = lambda x, y: KINDS.index(tuple(column(x, y)))
        table(f, "Land", [kind(x, y) | kind(x + 1, y) << 4 for y in range(64) for x in range(0, 64, 2)])
    with open(os.path.join(folder, "kinds.inc"), "w") as f:
        f.write("; made by tools/blocks.py. The kinds of column: 8 cubes, lowest first, two to a byte, lower one low.\n")
        table(f, "KindTab", [k[z] | k[z + 1] << 4 for k in KINDS for z in range(0, 8, 2)])


if __name__ == "__main__":
    if sys.argv[1] == "--look":
        from PIL import Image
        ims = []
        def edit(c):
            for i in range(3, 6):
                for j in range(3, 6):
                    t = max(z for z in range(NZ) if c[i][j][z]) 
                    if i < 5 or j < 5: 
                        for z in range(t + 1, 6): c[i][j][z] = BRICK if z < 5 else WOOD
            return c
        flat = [[[STONE, DIRT, GRASS] + [0] * 5 for _ in range(8)] for _ in range(8)]
        for m in range(1, 9):
            for z in range(3, 5): flat[(m - 1) % 4 * 2][1 + (m - 1) // 4 * 4][z] = m
        for c in (flat, edit(screen(2, 2)), screen(1, 4), screen(3, 1), screen(5, 5), screen(6, 3)):
            ims.append(draw(render(c), lambda y: (0, 0, 40), lambda y: (230, 236, 200)))
        W, H = ims[0].size
        o = Image.new("RGB", (W * 3 + 20, H * 2 + 10), (90, 90, 90))
        for n, im in enumerate(ims): o.paste(im, ((n % 3) * (W + 10), (n // 3) * (H + 10)))
        o.save(sys.argv[2])
    else:
        tables(sys.argv[1])
