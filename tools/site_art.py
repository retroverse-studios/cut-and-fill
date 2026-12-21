"""The web page's pictures, drawn with the game's own cubes and textures.

    python3 tools/site_art.py        writes site/assets/{title,cut,goat-close}.png and mat-*.png

The land, the textures, the shadows and the black pits all come from the look
test's model, look-test/tools/blocks.py. Only the size of the scene differs:
the cartridge draws 8 by 8 columns, and these are bigger.
"""
import os, sys
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "look-test", "tools"))
import blocks as B

OUT = os.path.join(HERE, "..", "site", "assets")
GREEN, GOLD = (132, 232, 132), (224, 180, 84)       # the two sides, as the shots show them
PLACE = {B.TL: (-1, 0), B.TR: (0, 0), B.LU: (-1, 3), B.RU: (0, 3), B.LD: (-1, 6), B.RD: (0, 6)}


def scene(col):
    """The lit dots of any size of land, back to front. col[i][j] is 8 cubes, lowest first."""
    W, H = len(col), len(col[0])
    solid = lambda i, j, z: 0 <= i < W and 0 <= j < H and 0 <= z < B.NZ and col[i][j][z] != B.AIR
    lit = {}
    for n in range(W + H - 1):
        for i in range(max(0, n - H + 1), min(W, n + 1)):
            j = n - i
            for z in range(B.NZ):
                m = col[i][j][z]
                if m == B.AIR: continue
                for h, (sx, sy) in PLACE.items():
                    hidden = solid(i, j, z + 1) if h in (B.TL, B.TR) else solid(i, j + 1, z) if h in (B.LU, B.LD) else solid(i + 1, j, z)
                    if hidden: continue
                    dark = B.in_pit(solid, i, j, z, h)
                    shade = h in (B.TL, B.TR) and B.shaded(solid, i, j, z)
                    x0, y0 = (i - j + sx) * 6, 3 * (i + j) - 6 * z + sy - 2
                    for x, r in B.rows_of(h):
                        lit[x0 + x, y0 + r] = not dark and B.lit_dot(shade, m, h, x, r)
    return {p for p, on in lit.items() if on}


def save(name, dots, colour, box=None, dot=(3, 3), pad=0):
    x0, y0, x1, y1 = box or (min(x for x, _ in dots) - pad, min(y for _, y in dots) - pad,
                             max(x for x, _ in dots) + 1 + pad, max(y for _, y in dots) + 1 + pad)
    im = Image.new("P", (x1 - x0, y1 - y0), 0)
    pal = colour if isinstance(colour, list) else [colour]
    im.putpalette([0, 0, 0] + [v for c in pal for v in c])
    for p in dots:
        if x0 <= p[0] < x1 and y0 <= p[1] < y1: im.putpixel((p[0] - x0, p[1] - y0), dots[p] if isinstance(dots, dict) else 1)
    im = im.resize((im.width * dot[0], im.height * dot[1]), 0)
    im.save(os.path.join(OUT, name), transparency=0, optimize=True)
    print(name, im.size, os.path.getsize(os.path.join(OUT, name)))


FONT = {"C": "111 100 100 100 111", "U": "101 101 101 101 111", "T": "111 010 010 010 010",
        "F": "111 100 110 100 100", "I": "1 1 1 1 1", "L": "100 100 100 100 111", "&": "0100 1010 0101 1010 0111"}


def word(text):
    """The cells of a word: (along, down)."""
    out, x = [], 0
    for ch in text:
        g = FONT[ch].split()
        out += [(x + a, d) for d, row in enumerate(g) for a, b in enumerate(row) if b == "1"]
        x += len(g[0]) + 1
    return out, x - 1


def title():
    """CUT is dug right out of the land. FILL is land put back into a pond."""
    W, H = 19, 18
    col = [[[B.STONE, B.DIRT, B.GRASS] + [0] * 5 for _ in range(H)] for _ in range(W)]
    for i in range(1, W - 1):
        for j in range(9, H - 1): col[i][j][1:3] = [B.SAND, B.WATER]
    for a, d in word("CUT")[0]: col[4 + a][2 + d] = [B.AIR] * 8
    for a, d in word("FILL")[0]: col[3 + a][10 + d][1:3] = [B.DIRT, B.GRASS]
    return scene(col)


def cut_through():
    """The whole world sliced along one row: the upper side, its partner upside down beneath, and a hole."""
    row = 13
    dots = {}
    for x in range(64):
        up, down = B.column(x, row), B.column(x, 63 - row)
        if x in (30, 31): up, down = [0] * 8, [0] * 8
        for z in range(8):
            for a in range(4):
                for b in range(4):
                    if B.flat(up[z], a, b): dots[x * 4 + a, 28 - z * 4 + b] = 1
                    if z and B.flat(down[z], a, b): dots[x * 4 + a, 28 + z * 4 + b] = 2
    return dots


def material(m):
    col = [[[B.AIR] * 8 for _ in range(3)] for _ in range(3)]
    for i in range(3):
        for j in range(3): col[i][j][0] = m
    if m != B.WATER: col[0][0][1] = m
    return scene(col)


def close_up():
    """The goat, cut out of its screenshot and made three times as big."""
    im = Image.open(os.path.join(HERE, "..", "look-test", "shots", "goat.png")).convert("RGB").crop((228, 210, 408, 329))
    im.resize((540, 357), 0).save(os.path.join(OUT, "goat-close.png"), optimize=True)


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    close_up()
    save("title.png", title(), GREEN, dot=(4, 4), pad=1)
    save("cut.png", cut_through(), [GREEN, GOLD], box=(0, 0, 256, 60), dot=(4, 4))
    for m in range(1, 9):
        save(f"mat-{B.NAMES[m].lower()}.png", material(m), GREEN, box=(-18, -9, 18, 24), dot=(4, 4))
