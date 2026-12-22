"""Still pictures for the tide game: one island at low and at high tide, in three
ways of drawing the cubes. Nothing here is in the cartridge.

    python3 tools/mock_tide.py out.png
"""
import sys
sys.path.insert(0, __file__.rsplit("/", 1)[0])
import blocks as B
from PIL import Image, ImageDraw

A, G, E, S, W, Q = 0, B.GRASS, B.DIRT, B.STONE, B.WOOD, B.WATER     # E is bare earth, G earth with grass on top
# Heights, the back corner first; each row runs towards the right, and rows come towards the left.
# A letter after the height is what is on top: s stone, g grass, e bare earth, w wood.
SMALL = """
4s 4s 4s 3g 3g 3g 2e 1e
4s 5s 4g 3g 3g 3g 2e 1e
4s 4g 3g 3g 3g 2e 2e 1e
3g 3g 3g 3g 3g 2e 1e 1e
2g 2g 2g 3s 2e 2e 1e 1e
2g 2g 2g 3s 2e 1e 1e 1e
2g 2g 2g 3s 1e 1e 1e 1e
3s 3s 3s 3s 1e 1e 1e 1e"""
BIG = """
3g 4s 3g 3g 2e 1e
4s 3g 3g 3g 2e 1e
3g 3g 3g 2e 2e 1e
2g 2g 3s 2e 1e 1e
2g 2g 3s 1e 1e 1e
3s 3s 3s 1e 1e 1e"""
KIND = {"s": S, "g": G, "e": E, "w": W}


def land(text):
    rows = [r.split() for r in text.split("\n") if r]
    n = len(rows)
    col = [[[A] * 8 for _ in range(n)] for _ in range(n)]
    for j, r in enumerate(rows):
        for i, c in enumerate(r):
            h, m = int(c[0]), KIND[c[1]]
            for z in range(h): col[i][j][z] = S if m == S else E if z < h - 1 else m
    return col


def flood(col, level):
    """The sea comes in from the two front edges to `level` cubes, and round anything as high as that."""
    n = len(col); high = lambda i, j: B.height(col[i][j])
    todo = [(i, j) for i in range(n) for j in range(n) if n - 1 in (i, j) and high(i, j) < level]
    wet = set(todo)
    while todo:
        i, j = todo.pop()
        for a, b in ((i + 1, j), (i - 1, j), (i, j + 1), (i, j - 1)):
            if 0 <= a < n and 0 <= b < n and (a, b) not in wet and high(a, b) < level: wet.add((a, b)); todo.append((a, b))
    for i, j in wet:
        for z in range(high(i, j), level): col[i][j][z] = Q
    return col


def plain(m, half, u, v, sw):
    """Shape first. Tops are bright, left walls dim, right walls black but for their
    corner, whatever the cube is made of. Mostly the top tells what it is."""
    if half in (B.TL, B.TR):
        edge = v == sw - 2 - ((sw - 1 - u) if u < sw else u - sw) // 2      # the front edge of the top
        if m == Q: return v == sw // 2 - 1 and sw // 2 <= u < sw + 1
        if m == G: return (u, v) != (sw - 1, sw // 2 - 1)               # solid, one speck a cube
        if m == S: return not edge                                     # a slab with a dark rim
        if m == W: return u % 3 != 1
        return (u + v) % 2 == 0                                        # bare earth, half lit
    if half in (B.LU, B.LD):
        if m == Q: return v % 4 == 1 and u % 4 < 2
        if m == S: return v != sw - 1 and u != sw - 1 and (u + v) % 2 == 0
        return v % 3 == 1 and u % 3 == 1
    return m != Q and u == sw - 1 and v % 2 == 0


def render(col, sw, goat):
    """As blocks.render, for any size of cube: a strip is sw dots wide, and there are twice as many as columns."""
    n, t = len(col), sw // 2
    solid = lambda i, j, z: 0 <= i < n and 0 <= j < n and col[i][j][z] != A
    out = set(); gi, gj = goat; gz = B.height(col[gi][gj])
    for s in range(2 * n):
        for k in range(2 * 8 + 2 * n + 2):
            right = (s + k) % 2 == 1
            c = s - (n - 1) if right else s - n
            i, j = (k + c) // 2, (k - c) // 2
            hit = None
            for z in range(7, -1, -1):
                near = ((i, j, B.TL), (i - 1, j, B.RU), (i - 1, j - 1, B.LD)) if right else ((i, j, B.TR), (i, j - 1, B.LU), (i - 1, j - 1, B.RD))
                for a, b, h in near:
                    if solid(a, b, z): hit = a, b, z, h; break
                if hit: break
                i -= 1; j -= 1
            if not hit: continue
            a, b, z, h = hit
            mid = B.OY - 2 * t * 8 + t - 1 + t * k
            for x in range(sw):
                hr = (x if right else sw - 1 - x) // 2
                for r in range(-hr, hr + 1):
                    v = r + t - 1 + {B.TL: 0, B.TR: 0, B.LU: t, B.RU: t, B.LD: 2 * t, B.RD: 2 * t}[h]
                    if h == B.TL: u = x
                    elif h == B.TR: u = x + sw
                    else:
                        u = sw - 1 - x if h in (B.LU, B.LD) else x
                        v -= sw - 1 - u // 2
                    if plain(col[a][b][z], h, u, v, sw): out.add((s * sw + x, mid + r))
    # The goat is a sprite here, bright with a dark edge, on a cube nothing hides.
    lit, edge = B.goat_dots(0)
    x0 = (n - 1 + gi - gj) * sw + sw - 6; y0 = B.OY + (gi + gj) * t - gz * 2 * t + t - 10
    out -= {(x0 + x, y0 + y) for x, y in edge}
    return out | {(x0 + x, y0 + y) for x, y in lit}


def picture(dots): return B.draw(dots, lambda y: (0, 0, 0), lambda y: (136, 236, 136))


def main(out):
    gap, head = 16, 34
    cases = []
    for level, name in ((1, "LOW TIDE"), (3, "HIGH TIDE")):
        a, b = flood(land(SMALL), level), flood(land(BIG), level)
        g = B.height(a[3][2])
        cases.append((name, [("A  as now", B.render(a, (3, 2, g, 0, True))), ("B  plain sides", render(a, 6, (3, 2))),
                             ("C  plain sides, bigger cubes", render(b, 8, (2, 2)))]))
    w, h = 576, 504
    im = Image.new("RGB", (3 * w + 4 * gap, 2 * (h + head) + gap), (40, 40, 40)); d = ImageDraw.Draw(im)
    for y, (name, row) in enumerate(cases):
        for x, (label, dots) in enumerate(row):
            px, py = gap + x * (w + gap), y * (h + head)
            d.text((px, py + 8), f"{label}: {name.lower()}", fill=(230, 230, 230), font_size=20)
            im.paste(picture({(a, b) for a, b in dots if 0 <= a < 96 and 0 <= b < 72}), (px, py + head))
    im.save(out)


main(sys.argv[1])
