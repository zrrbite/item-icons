# item-icons

Low-res fantasy inventory icons in the spirit of late-90s isometric CRPGs.
72 items: weapons, armour, jewellery, treasure, potions, papers, food and oddments.
All designs are original; no game assets are used.

![Preview](preview.png)

The 32×32 set is in [`preview_32.png`](preview_32.png).

Each icon is a small 3D model written as a signed distance field, raymarched at
1024×1024, then shrunk, muted and cut to a small palette. That is roughly how
the look was made at the time: render big, reduce hard.

| Path | What |
| --- | --- |
| `64/`, `32/` | One PNG per item, 1-bit transparency, at most 48 / 32 colours |
| `sheet_64.png`, `sheet_32.png` | Transparent sprite sheets |
| `items.h` | The item list, in sheet order |
| `items_*.h` | The models |
| `sdf.h` | Vector maths, SDF primitives, shared types |
| `render.cpp` | Materials, lighting and the raymarcher |
| `build.py` | Compiles the renderer, renders, shrinks, quantises, lays out sheets |

## Build

Needs `clang++` and Python with Pillow.

```sh
python3 -m venv .venv && .venv/bin/pip install -r requirements.txt
.venv/bin/python build.py
```

`build.py sword tome` re-renders just those two and rebuilds the sheets.

## Add an icon

Write a model function (a distance and a material per part) in one of the
`items_*.h` files, then add a row to `items.h`. A colour variant of an existing
model is only the row: see how `potion_blue` sets its `Look`.
