"""Render each item big, shrink to icon size, cut to a small palette, build a contact sheet."""
import os, random, subprocess, sys, tempfile
from PIL import Image, ImageFilter, ImageDraw, ImageEnhance
HERE = os.path.dirname(os.path.abspath(__file__))
BIG, COLORS = 1024, {64: 48, 32: 32}
tmp = tempfile.mkdtemp(); exe = os.path.join(tmp, "render")
subprocess.check_call(["clang++", "-O3", "-ffast-math", "-std=c++20", os.path.join(HERE, "render.cpp"), "-o", exe])
ITEMS = subprocess.check_output([exe, "--list"], text=True).split()
ONLY = sys.argv[1:]   # name items to re-render just those
if bad := set(ONLY) - set(ITEMS):
    sys.exit(f"unknown item: {', '.join(sorted(bad))}")
COLS = 9 if len(ITEMS) > 12 else 4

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

def slot(n, rnd=random.Random(1)):
    s = Image.new("L", (n, n)); s.putdata([max(0, min(255, int(rnd.gauss(128, 14)))) for _ in range(n * n)])
    s = s.filter(ImageFilter.GaussianBlur(.6))
    s = Image.merge("RGB", [s.point(lambda v, k=k: int(v * k)) for k in (.40, .37, .33)])
    d = ImageDraw.Draw(s)
    d.line([(0, n-1), (0, 0), (n-1, 0)], fill=(18, 16, 14)); d.line([(n-1, 0), (n-1, n-1), (0, n-1)], fill=(104, 95, 80))
    return s

icons = {}
subprocess.check_call([exe, str(BIG), tmp, *ONLY])
for it in ITEMS:
    raw = os.path.join(tmp, it)
    im = Image.frombytes("RGBA", (BIG, BIG), open(raw, "rb").read()) if os.path.exists(raw) else None
    for n in (64, 32):
        os.makedirs(f"{HERE}/{n}", exist_ok=True); path = f"{HERE}/{n}/{it}.png"
        if im: shrink(im, n).save(path)
        icons[it, n] = Image.open(path).convert("RGBA")

def sheet(n, zoom, bg=True):
    c = n + 4 if bg else n; rows = -(-len(ITEMS) // COLS); g = 2 if bg else 0
    S = Image.new("RGBA", (COLS * (c + g) + g, rows * (c + g) + g), (30, 26, 22, 255) if bg else (0, 0, 0, 0))
    for i, it in enumerate(ITEMS):
        x, y = g + i % COLS * (c + g), g + i // COLS * (c + g)
        if bg: S.paste(slot(c), (x, y))
        ic = icons[it, n]; o = (c - n) // 2; S.paste(ic, (x + o, y + o), ic)
    return S.resize((S.width * zoom, S.height * zoom), Image.NEAREST)

for n in (64, 32): sheet(n, 1, False).save(f"{HERE}/sheet_{n}.png")
sheet(64, 2).convert("RGB").save(f"{HERE}/preview.png")
sheet(32, 2).convert("RGB").save(f"{HERE}/preview_32.png")
