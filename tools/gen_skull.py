#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""The main screen's skull (DUNGEONQUEST): drawn large, shaded, then brought down to W x H. Each pixel a nibble:
0 nothing, 1..13 the bone's shades (dark to light), 14 an eye socket's rim, 15 its core (lit red with the effects).
python3 tools/gen_skull.py OUT.png firmware/src/app/skull.h (the table is kept in the tree)"""
import math, random, sys
from PIL import Image, ImageDraw, ImageFilter

W, H, K = 38, 44, 8                       # the skull, and the drawing's scale
w, h = W * K, H * K
rng = random.Random(7)

mask = Image.new("L", (w, h), 0)          # the skull's outline
md = ImageDraw.Draw(mask)
cx = w / 2
md.ellipse([cx - 18.5 * K, 0.5 * K, cx + 18.5 * K, 30 * K], fill=255)          # the cranium
md.polygon([(cx - 17.5 * K, 18 * K), (cx - 16.5 * K, 26 * K), (cx - 14.5 * K, 30 * K), (cx - 9.5 * K, 33 * K),
            (cx + 9.5 * K, 33 * K), (cx + 14.5 * K, 30 * K), (cx + 16.5 * K, 26 * K), (cx + 17.5 * K, 18 * K)], fill=255)
md.rounded_rectangle([cx - 9 * K, 30 * K, cx + 9 * K, 43.5 * K], radius=3 * K, fill=255)   # the maxilla, the teeth

dark = Image.new("L", (w, h), 0)          # the holes: eyes (255), nose and teeth gaps (128)
dd = ImageDraw.Draw(dark)
for s in (-1, 1):
    ex = cx + s * 8.6 * K
    dd.ellipse([ex - 5.4 * K, 17.5 * K, ex + 5.4 * K, 27.5 * K], fill=200)
    dd.polygon([(ex - s * 5.2 * K, 20 * K), (ex + s * 5.6 * K, 18.5 * K), (ex + s * 2 * K, 16.8 * K)], fill=200)  # brow slant
    dd.ellipse([ex - 2.4 * K, 20.5 * K, ex + 2.4 * K, 25 * K], fill=255)          # where it glows
dd.polygon([(cx, 26.5 * K), (cx - 3.4 * K, 33.5 * K), (cx - 1.2 * K, 34.5 * K), (cx, 33.5 * K), (cx + 1.2 * K, 34.5 * K),
            (cx + 3.4 * K, 33.5 * K)], fill=128)                                  # the nose
dd.rectangle([cx - 8 * K, 39.4 * K, cx + 8 * K, 40.4 * K], fill=128)              # the bite
for i in range(-4, 4):
    x = cx + (i + 0.5) * 2.3 * K
    dd.rectangle([x - 0.45 * K, 36.8 * K, x + 0.45 * K, 43.5 * K], fill=128)     # between the teeth

# the bone's light: from above left, darker toward the edges, the temples sunk, the cheekbones and brow lit
shade = Image.new("L", (w, h), 0)
px = shade.load()
for y in range(h):
    for x in range(w):
        u, v = (x - cx) / (19 * K), (y - 15 * K) / ((16 if y < 15 * K else 30) * K)
        r = math.sqrt(u * u + v * v)
        l = 0.92 - 0.45 * max(0.0, r - 0.35) - 0.12 * (x - cx) / (19 * K) - 0.08 * (y / h)
        if 17 * K < y < 30 * K and abs(x - cx) > 15 * K:
            l -= 0.25                       # the temples
        if 14 * K < y < 17 * K and 3 * K < abs(x - cx) < 15 * K:
            l += 0.10                       # the brow
        if 27 * K < y < 31 * K and 9 * K < abs(x - cx) < 16 * K:
            l += 0.10                       # the cheekbones
        if 33 * K < y < 36.5 * K:
            l -= 0.30                       # the teeth's roots in shadow
        elif y >= 36.5 * K:
            l += 0.12                       # the teeth
        px[x, y] = int(max(0.0, min(1.0, l)) * 255)
shade = shade.filter(ImageFilter.GaussianBlur(K))
ao = dark.point(lambda v: 255 if v > 150 else 0).filter(ImageFilter.GaussianBlur(2.2 * K))   # round the holes, darker
from PIL import ImageChops
shade = ImageChops.subtract(shade, ao.point(lambda v: int(v * 0.55)))

small_m = mask.resize((W, H), Image.BOX)
small_d = dark.resize((W, H), Image.BOX)
small_s = shade.resize((W, H), Image.BOX)
nib = []
for y in range(H):
    for x in range(W):
        m, d, s = small_m.getpixel((x, y)), small_d.getpixel((x, y)), small_s.getpixel((x, y))
        if m < 110:
            n = 0
        elif d > 150:
            n = 15 if d > 215 else 14       # an eye: its core, its rim
        elif d > 50:
            n = 1                           # the nose, the teeth's gaps: the darkest bone
        else:
            n = int(s / 255 * 12 + rng.uniform(-0.9, 0.9) + 0.5)   # (a grain: old bone)
            n = max(2, min(13, n + 1))
        nib.append(n)

# a picture of it, eyes dark and lit, x6
bg, bone, acc = (11, 8, 7), (238, 226, 202), (228, 66, 46)
def col(n, lit):
    if n == 0: return bg
    if n >= 14:
        c0 = (5, 4, 4)
        t = (1.0 if n == 15 else 0.35) * lit
        return tuple(int(c0[i] + (acc[i] - c0[i]) * t) for i in range(3))
    t = n / 13 * 0.85
    return tuple(int(bg[i] + (bone[i] - bg[i]) * t) for i in range(3))
im = Image.new("RGB", (W * 2 + 4, H), bg)
for y in range(H):
    for x in range(W):
        im.putpixel((x, y), col(nib[y * W + x], 0))
        im.putpixel((x + W + 4, y), col(nib[y * W + x], 1))
im.resize((im.width * 6, H * 6), Image.NEAREST).save(sys.argv[1])
if len(sys.argv) > 2:
    b = [nib[i] << 4 | nib[i + 1] for i in range(0, len(nib), 2)]
    lines = [f"#define SKULL_W {W}", f"#define SKULL_H {H}", f"static const uint8_t SKULL[{len(b)}] = {{"]
    for i in range(0, len(b), 19):
        lines.append("    " + ", ".join(f"0x{v:02x}" for v in b[i:i + 19]) + ",")
    lines.append("};")
    open(sys.argv[2], "w").write("\n".join(lines) + "\n")
print("ok")
