"""Build a small house with the joystick, and print the presses for the
checker, so a screenshot is of the cartridge and not of the model.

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
c = T.Cubes()
c.lab.frames(80)
marks = [c.lab.n]
if os.environ.get("SCENE") == "tower":          # a tower and a pit, for the shadow and the cuts
    c.go(4, 1); c.tool(B.STONE)
    for _ in range(4): c.change(B.STONE)
    c.tool(0)
    for i, j in ((5, 5), (6, 5), (5, 6), (6, 6)):
        c.go(i, j); c.change(0); c.change(0)
    c.go(4, 5); c.lab.frames(40)
    print(" ".join(f"--tap {n}@{a}-{b}" for n, a, b in log)); sys.exit()
flat = {(i, j): max(z for z in range(8) if c.cube(*c.at(i, j))[z]) for i in range(8) for j in range(8)}
print("ground", [[flat[i, j] for i in range(8)] for j in range(8)], file=sys.stderr)


def put(i, j, upto, m):
    c.go(i, j); c.tool(m)
    n = 0
    while c.z("CZ") <= upto and n < 8:
        z = c.z("CZ"); c.tap(); n += 1
        if c.z("CZ") == z: break


A, D = [int(v) for v in os.environ.get("AT", "3,3").split(",")]
g = flat[A, D]
walls = [(0, 0), (1, 0), (2, 0), (2, 1), (2, 2), (0, 2), (0, 1)]        # a gap at 1, 2: the door
for i, j in walls: put(A + i, D + j, g + 2, B.BRICK)
marks.append(c.lab.n)
for i, j in [(0, 0), (1, 0), (2, 0), (0, 1), (2, 1)]: put(A + i, D + j, g + 3, B.WOOD)
c.go(0, 7)
c.lab.frames(40)
marks.append(c.lab.n)
print(" ".join(f"--tap {n}@{a}-{b}" for n, a, b in log))
print("marks", marks, file=sys.stderr)
c.lab.press(select=True)
