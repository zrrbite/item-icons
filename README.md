# item-icons

Low-res fantasy inventory icons in the spirit of late-90s isometric CRPGs.
All designs are original; no game assets are used.

![Preview](preview.png)

Each icon is a small 3D model written as a signed distance field, raymarched at
1024×1024, then shrunk, muted and cut to a small palette. That is roughly how
the look was made at the time: render big, reduce hard.

| Path | What |
| --- | --- |
| `64/`, `32/` | One PNG per item, 1-bit transparency, at most 48 / 32 colours |
| `sheet_64.png`, `sheet_32.png` | Transparent sprite sheets |
| `render.cpp` | The models, materials and raymarcher |
| `build.py` | Compiles the renderer, renders, shrinks, quantises, lays out sheets |

## Build

Needs `clang++` and Python with Pillow.

```sh
python3 -m venv .venv && .venv/bin/pip install -r requirements.txt
.venv/bin/python build.py
```
