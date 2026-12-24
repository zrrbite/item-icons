"""Render each item big, shrink to icon size, cut to a small palette, build a contact sheet."""
import os, subprocess, sys, tempfile
from PIL import Image, ImageFilter, ImageDraw, ImageEnhance
HERE = os.path.dirname(os.path.abspath(__file__))
ITEMS = "sword axe morningstar shield helm potion_red potion_blue scroll tome ring amulet pouch".split()
BIG, COLORS = 1024, {64: 48, 32: 32}
tmp = tempfile.mkdtemp(); exe = os.path.join(tmp, "render")
subprocess.check_call(["clang++", "-O3", "-ffast-math", "-std=c++17", os.path.join(HERE, "render.cpp"), "-o", exe])

def shrink(im, n):
    small = im.convert("RGBa").resize((n, n), Image.BOX).convert("RGBA")
    a = small.getchannel("A").point(lambda v: 255 if v >= 110 else 0)   # hard 1-bit edge
    rgb = small.convert("RGB").filter(ImageFilter.UnsharpMask(0.7, 70 if n == 64 else 90, 0))
    rgb = ImageEnhance.Color(rgb).enhance(.82).point(lambda v: int(255 * (v / 255) ** 1.18))   # muted, late-90s grade
    # darken the silhouette so icons read on any slot colour
    inner = a.filter(ImageFilter.MinFilter(3))
    edge = Image.composite(Image.new("L", (n, n), 0), a, inner)
    rgb = Image.composite(rgb.point(lambda v: int(v * .62)), rgb, edge)
    rgb.paste((0, 0, 0), mask=a.point(lambda v: 255 - v))
    q = rgb.quantize(COLORS[n], Image.MEDIANCUT, dither=Image.NONE).convert("RGB")
    q.putalpha(a); return q

def slot(n):
    s = Image.effect_noise((n, n), 14).convert("L").filter(ImageFilter.GaussianBlur(.6))
    s = Image.merge("RGB", [s.point(lambda v, k=k: int(v * k)) for k in (.40, .37, .33)])
    d = ImageDraw.Draw(s)
    d.line([(0, n-1), (0, 0), (n-1, 0)], fill=(18, 16, 14)); d.line([(n-1, 0), (n-1, n-1), (0, n-1)], fill=(104, 95, 80))
    return s

icons = {}
for it in ITEMS:
    raw = os.path.join(tmp, it); subprocess.check_call([exe, it, str(BIG), raw])
    im = Image.frombytes("RGBA", (BIG, BIG), open(raw, "rb").read())
    for n in (64, 32):
        os.makedirs(f"{HERE}/{n}", exist_ok=True)
        icons[it, n] = shrink(im, n); icons[it, n].save(f"{HERE}/{n}/{it}.png")

def sheet(n, cols, zoom, bg=True):
    c = n + 4 if bg else n; rows = -(-len(ITEMS) // cols); g = 2 if bg else 0
    S = Image.new("RGBA", (cols * (c + g) + g, rows * (c + g) + g), (30, 26, 22, 255) if bg else (0, 0, 0, 0))
    for i, it in enumerate(ITEMS):
        x, y = g + i % cols * (c + g), g + i // cols * (c + g)
        if bg: S.paste(slot(c), (x, y))
        ic = icons[it, n]; o = (c - n) // 2; S.paste(ic, (x + o, y + o), ic)
    return S.resize((S.width * zoom, S.height * zoom), Image.NEAREST)
sheet(64, 4, 1, False).save(f"{HERE}/sheet_64.png"); sheet(32, 4, 1, False).save(f"{HERE}/sheet_32.png")
a, b = sheet(64, 4, 4), sheet(32, 4, 4)
P = Image.new("RGB", (a.width + b.width + 24, a.height), (30, 26, 22)); P.paste(a, (0, 0)); P.paste(b, (a.width + 24, 0))
t = sheet(64, 4, 1); P.paste(t, (a.width + 24, b.height + 24)); P.save(f"{HERE}/preview.png")
