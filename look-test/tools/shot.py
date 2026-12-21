"""Join two neighbouring frames into one picture, as the eye does with the
solid picture, which draws half of itself each frame.

    python3 tools/shot.py a.png b.png out.png [row of out...]
"""
import sys
from PIL import Image, ImageChops
a, b, out = sys.argv[1:4]
a, b = Image.open(a).convert("RGB"), Image.open(b).convert("RGB")
px, qx = a.load(), b.load()
im = Image.new("RGB", a.size)
for y in range(a.size[1]):
    for x in range(a.size[0]):
        im.putpixel((x, y), max(px[x, y], qx[x, y], key=sum))
im.save(out)
