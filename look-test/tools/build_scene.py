"""Build a small house with the joystick, and print the presses for the
checker, so a screenshot is of the cartridge and not of the model. The house, the
hole and the menu are played with 99 of everything: see build/stock.bin in the Makefile.

    python3 tools/build_scene.py > build/scene.txt
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "tests"))
import test_look as T
import blocks as B

log = []                                        # (button, first frame, last)
real = T.Lab2.frame


def frame(self, stick="", fire=False, reset=False, select=False):
    for name, on in (("up", "U" in stick), ("down", "D" in stick), ("left", "L" in stick), ("right", "R" in stick),
                     ("fire", fire), ("select", select)):
        if on:
            if log and any(e[0] == name and e[2] == self.n - 1 for e in log[-8:]):
                next(e for e in reversed(log) if e[0] == name and e[2] == self.n - 1)[2] = self.n
            else:
                log.append([name, self.n, self.n])
    real(self, stick, fire, reset, select)


T.Lab2.frame = frame
c = T.Cubes(goat=True, have=0 if os.environ.get("SCENE") == "menu" else 99)          # the presses must suit a world with the goat in it


def clear(i, j):
    """Wait while the goat is in the way."""
    while (c.z("GOP") & 7, c.z("GOP") >> 4) == (i, j): c.lab.frames(4)


c.lab.frames(80)
marks = [c.lab.n]
if os.environ.get("SCENE") in ("hole", "under"):   # a tower, a pit two deep, and a hole right through
    c.go(6, 3); c.tool(B.STONE)
    for _ in range(3): c.change(B.STONE)
    c.tool(0)
    for i, j, n in ((6, 6, 2), (4, 6, 3), (4, 5, 3)):
        c.go(i, j)
        h = B.height(c.cube(*c.at(i, j)))
        while B.height(c.cube(*c.at(i, j))) > h - n: clear(i, j); c.settle(); c.change(0)      # grass is cut first
    if os.environ["SCENE"] == "under":
        c.lab.press(fire=True); c.lab.frames(3); c.settle(); c.go(7, 7)
    else: c.go(1, 6)                # the strip shows the cursor's row: this one has a hole in it
    c.lab.frames(40)
    print(" ".join(f"--tap {n}@{a}-{b}" for n, a, b in log)); sys.exit()
flat = {(i, j): max(z for z in range(8) if c.cube(*c.at(i, j))[z]) for i in range(8) for j in range(8)}
print("ground", [[flat[i, j] for i in range(8)] for j in range(8)], file=sys.stderr)


def put(i, j, upto, m):
    c.go(i, j); c.tool(m)
    n = 0
    while c.z("CZ") <= upto and n < 8:
        z = c.z("CZ"); clear(i, j); c.settle(); c.tap(); n += 1
        if c.z("CZ") == z: break


if os.environ.get("SCENE") == "menu":              # some digging, and then fire held
    for i, j, n in ((5, 5, 2), (6, 5, 3), (7, 6, 1), (4, 1, 1), (3, 6, 1)):
        c.go(i, j); c.tool(0); h = B.height(c.cube(*c.at(i, j)))
        while B.height(c.cube(*c.at(i, j))) > h - n: clear(i, j); c.settle(); c.change(0)
    c.dig(7, 0, 2); c.go(4, 4)
    for s in [""] * 20 + ["R", "R"] + [""] * 14 + ["R", "R"] + [""] * 14 + ["R", "R"] + [""] * 60: c.lab.frame(s, fire=True)
    print(" ".join(f"--tap {n}@{a}-{b}" for n, a, b in log)); sys.exit()
A, D = [int(v) for v in os.environ.get("AT", "5,4").split(",")]
g = flat[A, D]
walls = [(0, 0), (1, 0), (2, 0), (2, 1), (2, 2), (0, 2), (0, 1)]        # a gap at 1, 2: the door
for i, j in walls: put(A + i, D + j, g + 2, B.STONE)
marks.append(c.lab.n)
for i, j in [(0, 0), (1, 0), (2, 0), (0, 1), (2, 1)]: put(A + i, D + j, g + 3, B.WOOD)
c.go(0, 7)
c.lab.frames(40)
marks.append(c.lab.n)
print(" ".join(f"--tap {n}@{a}-{b}" for n, a, b in log))
print("marks", marks, file=sys.stderr)
c.lab.press(select=True)
