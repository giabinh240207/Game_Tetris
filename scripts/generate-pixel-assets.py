#!/usr/bin/env python3
"""Generate crisp, pixel-perfect 2D retro arcade PNG assets for Game_Tetris.

Uses only Python's standard library (zlib + struct) so every pixel has exact
RGBA integer values with zero anti-aliasing blur.
"""

from __future__ import annotations

import random
import struct
import zlib
from pathlib import Path

ASSETS_DIR = Path(__file__).resolve().parents[1] / "Assets"


class Canvas:
    def __init__(self, width: int, height: int, bg=(0, 0, 0, 0)):
        self.w = width
        self.h = height
        rgba = [bg[0], bg[1], bg[2], bg[3] if len(bg) > 3 else 255]
        self.px = [list(rgba) for _ in range(width * height)]

    def set(self, x: int, y: int, color):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y * self.w + x] = [color[0], color[1], color[2], color[3] if len(color) > 3 else 255]

    def get(self, x: int, y: int):
        if 0 <= x < self.w and 0 <= y < self.h:
            return tuple(self.px[y * self.w + x])
        return (0, 0, 0, 0)

    def fill_rect(self, x: int, y: int, w: int, h: int, color):
        for py in range(y, y + h):
            for px in range(x, x + w):
                self.set(px, py, color)

    def stroke_rect(self, x: int, y: int, w: int, h: int, color):
        for px in range(x, x + w):
            self.set(px, y, color)
            self.set(px, y + h - 1, color)
        for py in range(y, y + h):
            self.set(x, py, color)
            self.set(x + w - 1, py, color)

    def blit(self, other: "Canvas", dx: int, dy: int):
        for y in range(other.h):
            for x in range(other.w):
                c = other.get(x, y)
                if c[3] > 0:
                    self.set(dx + x, dy + y, c)

    def scale_nearest(self, factor: int) -> "Canvas":
        out = Canvas(self.w * factor, self.h * factor)
        for y in range(self.h):
            for x in range(self.w):
                c = self.get(x, y)
                out.fill_rect(x * factor, y * factor, factor, factor, c)
        return out

    def save_png(self, path: Path):
        raw = bytearray()
        for y in range(self.h):
            raw.append(0)  # Filter type 0 (None)
            row_start = y * self.w
            for x in range(self.w):
                r, g, b, a = self.px[row_start + x]
                raw.extend((r, g, b, a))

        def chunk(tag: bytes, data: bytes) -> bytes:
            return (
                struct.pack(">I", len(data))
                + tag
                + data
                + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)
            )

        ihdr = struct.pack(">IIBBBBB", self.w, self.h, 8, 6, 0, 0, 0)
        png = (
            b"\x89PNG\r\n\x1a\n"
            + chunk(b"IHDR", ihdr)
            + chunk(b"IDAT", zlib.compress(bytes(raw), 9))
            + chunk(b"IEND", b"")
        )
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(png)


def make_empty_tile() -> Canvas:
    """30x30 dark recessed arcade matrix cell."""
    c = Canvas(30, 30, (13, 15, 25, 255))
    c.stroke_rect(0, 0, 30, 30, (9, 10, 18, 255))
    c.stroke_rect(1, 1, 28, 28, (20, 24, 40, 255))
    c.fill_rect(2, 2, 26, 26, (14, 17, 29, 255))
    # Subtle recessed corner dots
    for cx, cy in ((3, 3), (26, 3), (3, 26), (26, 26)):
        c.set(cx, cy, (25, 31, 52, 255))
    # Faint center crosshair pixel
    c.set(14, 14, (19, 23, 38, 255))
    c.set(15, 15, (19, 23, 38, 255))
    return c


def make_tetromino_tile(base, light, spec, mid_dark, deep_dark) -> Canvas:
    """30x30 classic arcade beveled Tetromino block with inner jewel facet."""
    c = Canvas(30, 30, (10, 11, 18, 255))
    # 1px crisp dark outer border at 0 and 29
    c.fill_rect(1, 1, 28, 28, base)

    # 3px classic 45-degree mitered bevel (rows/cols 1..3 and 26..28)
    for b in range(1, 4):
        span_start = b
        span_end = 29 - b
        for x in range(span_start, span_end):
            c.set(x, b, light)
            c.set(x, 29 - b, deep_dark if b < 3 else mid_dark)
        for y in range(span_start, span_end):
            c.set(b, y, light)
            c.set(29 - b, y, deep_dark if b < 3 else mid_dark)
        # Miter diagonals
        c.set(29 - b, b, base)
        c.set(b, 29 - b, base)

    # Inner recessed/raised classic arcade facet (7..22)
    c.stroke_rect(6, 6, 18, 18, mid_dark)
    for x in range(7, 23):
        c.set(x, 7, light)
        c.set(x, 22, deep_dark)
    for y in range(7, 23):
        c.set(7, y, light)
        c.set(22, y, deep_dark)
    c.fill_rect(8, 8, 14, 14, base)

    # Crisp specular pixel gleam in top-left bevel & inner jewel
    for gx, gy in ((2, 2), (3, 2), (4, 2), (2, 3), (3, 3), (2, 4), (8, 8), (9, 8), (8, 9)):
        c.set(gx, gy, spec)

    return c


PALETTES = {
    # id: (filename, base, light, spec, mid_dark, deep_dark)
    1: ("block_l.png", (240, 124, 24), (255, 184, 77), (255, 236, 179), (184, 80, 10), (108, 42, 4)),
    2: ("block_j.png", (38, 106, 242), (104, 170, 255), (196, 226, 255), (20, 66, 168), (10, 34, 98)),
    3: ("block_i.png", (24, 210, 230), (112, 246, 255), (210, 255, 255), (12, 144, 166), (6, 80, 98)),
    4: ("block_o.png", (242, 204, 28), (255, 240, 104), (255, 255, 196), (184, 142, 10), (110, 78, 4)),
    5: ("block_s.png", (44, 214, 68), (120, 250, 134), (206, 255, 212), (22, 148, 42), (10, 84, 22)),
    6: ("block_t.png", (188, 54, 236), (228, 128, 255), (248, 206, 255), (128, 24, 172), (74, 10, 104)),
    7: ("block_z.png", (236, 46, 60), (255, 118, 128), (255, 200, 206), (166, 20, 32), (94, 8, 16)),
}


def generate_blocks():
    sheet = Canvas(30 * 8, 30, (0, 0, 0, 0))
    empty = make_empty_tile()
    empty.save_png(ASSETS_DIR / "block_empty.png")
    sheet.blit(empty, 0, 0)

    for idx in range(1, 8):
        fname, base, light, spec, mid_d, deep_d = PALETTES[idx]
        tile = make_tetromino_tile(base, light, spec, mid_d, deep_d)
        tile.save_png(ASSETS_DIR / fname)
        sheet.blit(tile, idx * 30, 0)

    sheet.save_png(ASSETS_DIR / "blocks_sheet.png")


def make_mini_stud(base, light, deep_dark) -> Canvas:
    """3x3 logical pixel mini-block used to construct the TETRIS logo."""
    c = Canvas(3, 3, base)
    c.set(0, 0, light)
    c.set(1, 0, light)
    c.set(0, 1, light)
    c.set(2, 0, base)
    c.set(0, 2, base)
    c.set(2, 1, deep_dark)
    c.set(1, 2, deep_dark)
    c.set(2, 2, deep_dark)
    return c


def generate_logo():
    """Generate colorful 3D-extruded pixel-art TETRIS logo (432x108 px)."""
    letters = [
        # (glyph 5x7 grid, palette_id)
        (["XXXXX", "..X..", "..X..", "..X..", "..X..", "..X..", "..X.."], 7),  # T - Red
        (["XXXXX", "X....", "X....", "XXXX.", "X....", "X....", "XXXXX"], 1),  # E - Orange
        (["XXXXX", "..X..", "..X..", "..X..", "..X..", "..X..", "..X.."], 4),  # T - Yellow
        (["XXXX.", "X...X", "X...X", "XXXX.", "X.X..", "X..X.", "X...X"], 5),  # R - Green
        (["XXXXX", "..X..", "..X..", "..X..", "..X..", "..X..", "XXXXX"], 3),  # I - Cyan
        ([".XXXX", "X....", "X....", ".XXX.", "....X", "....X", "XXXX."], 6),  # S - Magenta
    ]
    # Logical canvas: each glyph cell = 3x3 logical px -> letter = 15x21, gap = 2 -> 6*15 + 5*2 = 100
    lw, lh = 108, 27
    logical = Canvas(lw, lh, (0, 0, 0, 0))

    start_x = 4
    start_y = 2
    # Pass 1: Dark arcade extrusion & outline
    for idx, (rows, pal_id) in enumerate(letters):
        lx = start_x + idx * 17
        for gy, row in enumerate(rows):
            for gx, ch in enumerate(row):
                if ch == "X":
                    px = lx + gx * 3
                    py = start_y + gy * 3
                    # Deep 3D drop shadow (+2, +3)
                    logical.fill_rect(px + 2, py + 3, 3, 3, (8, 9, 16, 255))
                    logical.fill_rect(px + 1, py + 2, 3, 3, (22, 28, 52, 255))
                    # 1px crisp dark outline around stud
                    logical.fill_rect(px - 1, py - 1, 5, 5, (10, 12, 22, 255))

    # Pass 2: Beveled colorful studs
    for idx, (rows, pal_id) in enumerate(letters):
        _, base, light, spec, _, deep_d = PALETTES[pal_id]
        stud = make_mini_stud(base, light, deep_d)
        lx = start_x + idx * 17
        first_spec = True
        for gy, row in enumerate(rows):
            for gx, ch in enumerate(row):
                if ch == "X":
                    px = lx + gx * 3
                    py = start_y + gy * 3
                    logical.blit(stud, px, py)
                    if first_spec:
                        logical.set(px, py, spec)
                        first_spec = False

    # Scale 4x integer -> 432 x 108 crisp pixel banner
    logical.scale_nearest(4).save_png(ASSETS_DIR / "logo_tetris.png")


def make_button_9slice(
    outer_rim, border_hi, border_lo, fill_top, fill_bot, corner_pip
) -> Canvas:
    """24x24 logical -> 48x48 (2x pixel scale) 9-slice arcade button (12px margins)."""
    c = Canvas(24, 24, (0, 0, 0, 0))
    # Octagonal chamfered silhouette (cut 2px corners)
    for y in range(24):
        for x in range(24):
            # Chamfer mask
            if (x == 0 and y < 2) or (x == 1 and y == 0):
                continue
            if (x == 23 and y < 2) or (x == 22 and y == 0):
                continue
            if (x == 0 and y > 21) or (x == 1 and y == 23):
                continue
            if (x == 23 and y > 21) or (x == 22 and y == 23):
                continue
            c.set(x, y, outer_rim)

    # Inner body (inset by 1px)
    for y in range(1, 23):
        for x in range(1, 23):
            if (x == 1 and y == 1) or (x == 22 and y == 1) or (x == 1 and y == 22) or (x == 22 and y == 22):
                continue
            body = fill_top if y < 12 else fill_bot
            c.set(x, y, body)

    # Bevel border at inset 1..2
    for x in range(2, 22):
        c.set(x, 1, border_hi)
        c.set(x, 2, border_hi if x < 21 else border_lo)
        c.set(x, 22, border_lo)
        c.set(x, 21, border_lo)
    for y in range(2, 22):
        c.set(1, y, border_hi)
        c.set(2, y, border_hi if y < 21 else border_lo)
        c.set(22, y, border_lo)
        c.set(21, y, border_lo)

    # Corner arcade rivets
    for rx, ry in ((4, 4), (19, 4), (4, 19), (19, 19)):
        c.set(rx, ry, corner_pip)

    return c.scale_nearest(2)


def generate_buttons():
    normal = make_button_9slice(
        outer_rim=(7, 8, 15, 255),
        border_hi=(58, 72, 118, 255),
        border_lo=(16, 20, 36, 255),
        fill_top=(25, 31, 52, 255),
        fill_bot=(20, 25, 43, 255),
        corner_pip=(78, 96, 150, 255),
    )
    normal.save_png(ASSETS_DIR / "btn_normal.png")

    hover = make_button_9slice(
        outer_rim=(12, 34, 52, 255),
        border_hi=(72, 240, 255, 255),
        border_lo=(26, 128, 176, 255),
        fill_top=(36, 52, 88, 255),
        fill_bot=(28, 40, 70, 255),
        corner_pip=(255, 226, 92, 255),
    )
    hover.save_png(ASSETS_DIR / "btn_hover.png")


def icon_from_ascii(art: list[str], palette: dict[str, tuple]) -> Canvas:
    """Convert 16x16 ASCII pixel map to 32x32 crisp 2x pixel icon."""
    c = Canvas(16, 16, (0, 0, 0, 0))
    for y, row in enumerate(art):
        for x, ch in enumerate(row):
            if ch in palette:
                c.set(x, y, palette[ch])
    return c.scale_nearest(2)


def generate_icons():
    outline = (8, 10, 18, 255)
    hi = (235, 246, 255, 255)
    mid = (140, 174, 222, 255)
    sh = (72, 94, 140, 255)
    cyan = (64, 232, 255, 255)
    gold = (255, 214, 74, 255)
    gold_sh = (186, 132, 20, 255)
    red = (244, 68, 82, 255)

    # 1. Gear icon (Settings)
    gear_art = [
        "......OOOO......",
        ".....OHHHMO.....",
        "..OO.OHMMMO.OO..",
        ".OHHOOMMMMOOHHO.",
        ".OHHHHHHHHHMMMO.",
        "..OOHHHOOOOMMOO.",
        "OOOOHOOO..OOMOOO",
        "OHHHHOO....OMMMO",
        "OHMMHOO....OMSSO",
        "OOOOMOOO..OOSSOO",
        "..OOMMMOOOSSSSO.",
        ".OMMMSSSSSSSSSO.",
        ".OSSOSSSSSSOSSO.",
        "..OO.OSSSSO.OO..",
        ".....OSSSSO.....",
        "......OOOO......",
    ]
    icon_from_ascii(gear_art, {"O": outline, "H": hi, "M": mid, "S": sh}).save_png(
        ASSETS_DIR / "icon_settings.png"
    )

    # 2. Guide icon (Arcade Book with golden '?' emblem & white page edge)
    guide_art = [
        "..OOOOOOOOOOOO..",
        ".OCCCCCCCCCCCCO.",
        ".OCHHHHHHHHHMCO.",
        ".OCHMMMGGGMMMCO.",
        ".OCHMMGGMGGMMCO.",
        ".OCHMMMMMGGMMCO.",
        ".OCHMMMMGGMMMCO.",
        ".OCHMMMMGGMMMCO.",
        ".OCHMMMMMMMMMCO.",
        ".OCHMMMMGGMMMCO.",
        ".OCHMMMMMMMMMCO.",
        ".OSSSSSSSSSSSSO.",
        ".OWWWWWWWWWWWWO.",
        ".OSSSSSSSSSSSSO.",
        "..OOOOOOOOOOOO..",
        "................",
    ]
    icon_from_ascii(
        guide_art,
        {
            "O": outline,
            "C": (38, 106, 242, 255),
            "H": (92, 162, 255, 255),
            "M": (24, 54, 132, 255),
            "S": (16, 36, 92, 255),
            "W": hi,
            "G": gold,
        },
    ).save_png(ASSETS_DIR / "icon_guide.png")

    # 3. Back arrow icon
    back_art = [
        "................",
        "......OOOO......",
        ".....OHHMO......",
        "....OHHHMO......",
        "...OHHHHMO......",
        "..OHHHHHOOOOOO..",
        ".OHHHHHHHHHHHMO.",
        ".OHHHHHHHHHHHMO.",
        ".OSSSSSSSSSSSMO.",
        "..OSSSSSOOOOOO..",
        "...OSSSSMO......",
        "....OSSSMO......",
        ".....OSSMO......",
        "......OOOO......",
        "................",
        "................",
    ]
    icon_from_ascii(back_art, {"O": outline, "H": cyan, "M": mid, "S": sh}).save_png(
        ASSETS_DIR / "icon_back.png"
    )

    # 4. Sound ON icon
    sound_on_art = [
        "................",
        "......OOO.......",
        ".....OHHMO..CC..",
        "....OHHHMO....C.",
        ".OOOOHHHMO.CC..C",
        "OHHHHHHHMO..C..C",
        "OHHHHHHHMO...C.C",
        "OHHHHHHHMO...C.C",
        "OSSSSSSSMO...C.C",
        "OSSSSSSSMO..C..C",
        ".OOOOSSSMO.CC..C",
        "....OSSSMO....C.",
        ".....OSSMO..CC..",
        "......OOO.......",
        "................",
        "................",
    ]
    icon_from_ascii(
        sound_on_art, {"O": outline, "H": gold, "M": gold_sh, "S": gold_sh, "C": cyan}
    ).save_png(ASSETS_DIR / "icon_sound_on.png")

    # 5. Sound OFF icon
    sound_off_art = [
        "................",
        "......OOO.......",
        ".....OHHMO......",
        "....OHHHMO......",
        ".OOOOHHHMO.R...R",
        "OHHHHHHHMO.RR.RR",
        "OHHHHHHHMO..RRR.",
        "OHHHHHHHMO...R..",
        "OSSSSSSSMO..RRR.",
        "OSSSSSSSMO.RR.RR",
        ".OOOOSSSMO.R...R",
        "....OSSSMO......",
        ".....OSSMO......",
        "......OOO.......",
        "................",
        "................",
    ]
    icon_from_ascii(
        sound_off_art, {"O": outline, "H": mid, "M": sh, "S": sh, "R": red}
    ).save_png(ASSETS_DIR / "icon_sound_off.png")


def generate_background():
    """860x680 Dark 2D Retro Arcade background (#0D0E15) with subtle pixel grid & stars."""
    w, h = 860, 680
    c = Canvas(w, h, (13, 14, 21, 255))

    # Subtle vertical cosmic gradient (#0A0B11 -> #121524 -> #0B0C13)
    for y in range(h):
        t = 1.0 - abs((y / (h - 1)) * 2.0 - 1.0)
        r = int(10 + 7 * t)
        g = int(11 + 9 * t)
        b = int(18 + 16 * t)
        for x in range(w):
            c.set(x, y, (r, g, b, 255))

    # Faint 30px pixel grid lines
    for x in range(0, w, 30):
        for y in range(0, h, 2):
            r, g, b, _ = c.get(x, y)
            c.set(x, y, (r + 4, g + 5, b + 9, 255))
    for y in range(0, h, 30):
        for x in range(0, w, 2):
            r, g, b, _ = c.get(x, y)
            c.set(x, y, (r + 4, g + 5, b + 9, 255))

    # Deterministic pixel starfield
    rng = random.Random(202604)
    star_colors = [
        (36, 46, 78, 255),
        (52, 68, 112, 255),
        (44, 110, 148, 255),
        (110, 96, 58, 255),
    ]
    for _ in range(140):
        sx = rng.randrange(8, w - 8, 2)
        sy = rng.randrange(8, h - 8, 2)
        col = star_colors[rng.randrange(len(star_colors))]
        c.fill_rect(sx, sy, 2, 2, col)
        if rng.random() < 0.16:
            # Tiny 4-point pixel twinkle
            dim = (col[0] // 2 + 8, col[1] // 2 + 10, col[2] // 2 + 16, 255)
            c.fill_rect(sx - 2, sy, 2, 2, dim)
            c.fill_rect(sx + 2, sy, 2, 2, dim)
            c.fill_rect(sx, sy - 2, 2, 2, dim)
            c.fill_rect(sx, sy + 2, 2, 2, dim)

    # Subtle decorative falling Tetromino silhouettes along outer margins
    ghost_shapes = [
        (24, 90, [(0, 0), (1, 0), (2, 0), (1, 1)], (22, 27, 46, 255)),
        (42, 480, [(0, 0), (0, 1), (0, 2), (1, 2)], (21, 26, 44, 255)),
        (762, 120, [(0, 0), (1, 0), (1, 1), (2, 1)], (22, 27, 46, 255)),
        (750, 500, [(0, 0), (0, 1), (0, 2), (0, 3)], (20, 28, 48, 255)),
    ]
    for bx, by, cells, tint in ghost_shapes:
        for cx, cy in cells:
            px, py = bx + cx * 24, by + cy * 24
            c.stroke_rect(px, py, 22, 22, tint)
            c.stroke_rect(px + 2, py + 2, 18, 18, (17, 21, 36, 255))

    # Crisp arcade outer screen frame
    c.stroke_rect(4, 4, w - 8, h - 8, (28, 36, 62, 255))
    c.stroke_rect(6, 6, w - 12, h - 12, (18, 22, 38, 255))
    c.save_png(ASSETS_DIR / "bg_menu.png")


def generate_board_frame():
    """324x624 pixel-art arcade bezel wrapping the 300x600 (10x20 * 30px) playfield."""
    bezel = 12
    w, h = 300 + bezel * 2, 600 + bezel * 2
    c = Canvas(w, h, (0, 0, 0, 0))

    # Outer dark contour with 2px chamfered corners
    c.fill_rect(0, 0, w, h, (7, 8, 14, 255))
    for cx, cy in ((0, 0), (w - 2, 0), (0, h - 2), (w - 2, h - 2)):
        c.fill_rect(cx, cy, 2, 2, (0, 0, 0, 0))

    # Metallic slate bezel layers
    c.fill_rect(2, 2, w - 4, h - 4, (28, 35, 58, 255))
    # Top/left light bevel, bottom/right shadow bevel
    c.fill_rect(2, 2, w - 4, 2, (64, 80, 128, 255))
    c.fill_rect(2, 2, 2, h - 4, (54, 68, 112, 255))
    c.fill_rect(2, h - 4, w - 4, 2, (14, 18, 32, 255))
    c.fill_rect(w - 4, 2, 2, h - 4, (14, 18, 32, 255))

    # Neon cyan inner arcade trim around the 300x600 grid well
    c.stroke_rect(bezel - 3, bezel - 3, 306, 606, (16, 42, 68, 255))
    c.stroke_rect(bezel - 2, bezel - 2, 304, 604, (56, 206, 240, 255))
    c.stroke_rect(bezel - 1, bezel - 1, 302, 602, (10, 12, 20, 255))

    # Recessed dark well interior
    c.fill_rect(bezel, bezel, 300, 600, (11, 13, 22, 255))

    # Golden pixel corner rivets
    for rx, ry in ((5, 5), (w - 8, 5), (5, h - 8), (w - 8, h - 8)):
        c.fill_rect(rx, ry, 3, 3, (255, 212, 78, 255))
        c.set(rx + 2, ry + 2, (156, 110, 18, 255))

    c.save_png(ASSETS_DIR / "board_frame.png")


def main():
    ASSETS_DIR.mkdir(parents=True, exist_ok=True)
    generate_blocks()
    generate_logo()
    generate_buttons()
    generate_icons()
    generate_background()
    generate_board_frame()
    generated = sorted(p.name for p in ASSETS_DIR.glob("*.png"))
    print(f"Generated {len(generated)} PNG files in {ASSETS_DIR}:")
    for name in generated:
        print(" -", name)


if __name__ == "__main__":
    main()
