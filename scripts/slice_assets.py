#!/usr/bin/env python3
"""Slice, clean, and alpha-key all sprites from ASSET SHEET - TETRIS RETRO.

Refined Technical Artist pipeline:
- Exact centroid-aligned 40x40 crops for all 7 SINGLE TILES (zero grid wobble).
- Perimeter flood-fill + connected-component despeckling + edge fringe cleanup
  for all buttons, frames, and icons (eliminates 1-2px JPEG DCT speckles).
- Un-multiplied glow alpha extraction for FX_1..FX_5 (pure luminous gold/cyan sparks).
- Clean dark interior wells for frame_next, frame_hold, and panel_modal.
"""

from __future__ import annotations

import math
import struct
import subprocess
import tempfile
import zlib
from collections import deque
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT_DIR = ROOT / "Assets" / "sprites"
DEFAULT_SHEET_JPG = Path(
    "/Users/giabinhne/.gemini/antigravity/brain/5f3fb9bd-2f43-4c39-af04-255882046d13"
    "/.user_uploaded/media_1796402269111_66abe544.jpg"
)

BG_RGB = (21, 24, 38)


def decode_jpeg_macos(jpg_path: Path) -> tuple[int, int, bytearray]:
    objc_src = r"""
#import <Foundation/Foundation.h>
#import <CoreGraphics/CoreGraphics.h>
#import <ImageIO/ImageIO.h>
#include <cstdio>
#include <vector>
int main(int argc, char** argv) {
    if (argc < 3) return 1;
    NSData* data = [NSData dataWithContentsOfFile:[NSString stringWithUTF8String:argv[1]]];
    if (!data) return 2;
    CGImageSourceRef src = CGImageSourceCreateWithData((__bridge CFDataRef)data, nullptr);
    if (!src) return 3;
    CGImageRef img = CGImageSourceCreateImageAtIndex(src, 0, nullptr);
    if (!img) return 4;
    size_t w = CGImageGetWidth(img), h = CGImageGetHeight(img);
    std::vector<uint8_t> rgba(w * h * 4, 0);
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef ctx = CGBitmapContextCreate(
        rgba.data(), w, h, 8, w * 4, cs,
        kCGImageAlphaPremultipliedLast | kCGBitmapByteOrder32Big
    );
    CGContextDrawImage(ctx, CGRectMake(0, 0, w, h), img);
    FILE* f = fopen(argv[2], "wb");
    uint32_t dims[2] = {(uint32_t)w, (uint32_t)h};
    fwrite(dims, 4, 2, f);
    fwrite(rgba.data(), 1, rgba.size(), f);
    fclose(f);
    return 0;
}
"""
    with tempfile.TemporaryDirectory() as tmp:
        bin_path = Path(tmp) / "jpg2rgba"
        raw_path = Path(tmp) / "sheet.rgba"
        subprocess.run(
            [
                "clang++", "-std=c++17", "-x", "objective-c++", "-",
                "-framework", "Foundation", "-framework", "CoreGraphics",
                "-framework", "ImageIO", "-o", str(bin_path),
            ],
            input=objc_src.encode("utf-8"),
            check=True,
        )
        subprocess.run([str(bin_path), str(jpg_path), str(raw_path)], check=True)
        blob = raw_path.read_bytes()
        w, h = struct.unpack("<II", blob[:8])
        return w, h, bytearray(blob[8:])


def save_png(path: Path, w: int, h: int, rgba: bytes | bytearray):
    raw = bytearray()
    stride = w * 4
    for y in range(h):
        raw.append(0)
        row_off = y * stride
        raw.extend(rgba[row_off : row_off + stride])

    def chunk(tag: bytes, payload: bytes) -> bytes:
        return (
            struct.pack(">I", len(payload))
            + tag
            + payload
            + struct.pack(">I", zlib.crc32(tag + payload) & 0xFFFFFFFF)
        )

    ihdr = struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0)
    png = (
        b"\x89PNG\r\n\x1a\n"
        + chunk(b"IHDR", ihdr)
        + chunk(b"IDAT", zlib.compress(bytes(raw), 9))
        + chunk(b"IEND", b"")
    )
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(png)


class SubImage:
    def __init__(self, w: int, h: int, buf: bytearray):
        self.w = w
        self.h = h
        self.buf = buf

    @classmethod
    def crop_from(cls, sw: int, src: bytearray, x1: int, y1: int, x2: int, y2: int) -> "SubImage":
        cw = x2 - x1 + 1
        ch = y2 - y1 + 1
        out = bytearray(cw * ch * 4)
        for y in range(ch):
            s_off = ((y1 + y) * sw + x1) * 4
            d_off = y * cw * 4
            out[d_off : d_off + cw * 4] = src[s_off : s_off + cw * 4]
        return cls(cw, ch, out)

    def get_rgba(self, x: int, y: int) -> tuple[int, int, int, int]:
        i = (y * self.w + x) * 4
        return self.buf[i], self.buf[i + 1], self.buf[i + 2], self.buf[i + 3]

    def set_rgba(self, x: int, y: int, r: int, g: int, b: int, a: int):
        i = (y * self.w + x) * 4
        self.buf[i] = r
        self.buf[i + 1] = g
        self.buf[i + 2] = b
        self.buf[i + 3] = a

    def fill_rect(self, x1: int, y1: int, x2: int, y2: int, rgba: tuple[int, int, int, int]):
        r, g, b, a = rgba
        for y in range(max(0, y1), min(self.h, y2 + 1)):
            for x in range(max(0, x1), min(self.w, x2 + 1)):
                self.set_rgba(x, y, r, g, b, a)

    def clean_closed_sprite(self, keep_largest_only: bool = True):
        """Remove outer dark background + JPEG ringing speckles around closed-border UI/frames."""

        def is_outer_bg(x: int, y: int) -> bool:
            r, g, b, _ = self.get_rgba(x, y)
            luma = 0.299 * r + 0.587 * g + 0.114 * b
            # True black pixel borders on sheet have luma <= 11; bright frame edges have luma >= 45
            if luma <= 11.5:
                return False
            dist = math.sqrt((r - BG_RGB[0]) ** 2 + (g - BG_RGB[1]) ** 2 + (b - BG_RGB[2]) ** 2)
            return dist <= 18.5

        visited = bytearray(self.w * self.h)
        q: deque[tuple[int, int]] = deque()

        for x in range(self.w):
            for y in (0, self.h - 1):
                if is_outer_bg(x, y) and not visited[y * self.w + x]:
                    visited[y * self.w + x] = 1
                    q.append((x, y))
        for y in range(self.h):
            for x in (0, self.w - 1):
                if is_outer_bg(x, y) and not visited[y * self.w + x]:
                    visited[y * self.w + x] = 1
                    q.append((x, y))

        while q:
            cx, cy = q.popleft()
            self.set_rgba(cx, cy, 0, 0, 0, 0)
            for nx, ny in (
                (cx - 1, cy), (cx + 1, cy), (cx, cy - 1), (cx, cy + 1),
                (cx - 1, cy - 1), (cx + 1, cy - 1), (cx - 1, cy + 1), (cx + 1, cy + 1),
            ):
                if 0 <= nx < self.w and 0 <= ny < self.h:
                    idx = ny * self.w + nx
                    if not visited[idx] and is_outer_bg(nx, ny):
                        visited[idx] = 1
                        q.append((nx, ny))

        # Despeckle: iteratively prune dangling 1px dark JPEG burrs on the outer contour
        for _ in range(3):
            to_clear = []
            for y in range(self.h):
                for x in range(self.w):
                    r, g, b, a = self.get_rgba(x, y)
                    if a == 0:
                        continue
                    luma = 0.299 * r + 0.587 * g + 0.114 * b
                    if luma > 38.0:
                        continue
                    ortho_opaque = 0
                    for nx, ny in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
                        if 0 <= nx < self.w and 0 <= ny < self.h and self.get_rgba(nx, ny)[3] > 0:
                            ortho_opaque += 1
                    if ortho_opaque <= 1:
                        to_clear.append((x, y))
            for x, y in to_clear:
                self.set_rgba(x, y, 0, 0, 0, 0)

        # Remove detached small speckle islands
        comp_vis = bytearray(self.w * self.h)
        comps: list[list[tuple[int, int]]] = []
        for y in range(self.h):
            for x in range(self.w):
                idx = y * self.w + x
                if comp_vis[idx] or self.get_rgba(x, y)[3] == 0:
                    continue
                cq = deque([(x, y)])
                comp_vis[idx] = 1
                pixels = []
                while cq:
                    px, py = cq.popleft()
                    pixels.append((px, py))
                    for nx, ny in ((px - 1, py), (px + 1, py), (px, py - 1), (px, py + 1)):
                        if 0 <= nx < self.w and 0 <= ny < self.h:
                            nidx = ny * self.w + nx
                            if not comp_vis[nidx] and self.get_rgba(nx, ny)[3] > 0:
                                comp_vis[nidx] = 1
                                cq.append((nx, ny))
                comps.append(pixels)

        if comps:
            largest_len = max(len(c) for c in comps)
            for c in comps:
                if (keep_largest_only and len(c) < largest_len) or len(c) < 16:
                    for px, py in c:
                        self.set_rgba(px, py, 0, 0, 0, 0)

    def extract_crisp_label_text(self, y_limit: int):
        """Extract bright pixel text above a frame (e.g. NEXT, HOLD) and give it a clean 1px dark outline."""
        mask = [[False] * self.w for _ in range(y_limit)]
        for y in range(y_limit):
            for x in range(self.w):
                r, g, b, _ = self.get_rgba(x, y)
                luma = 0.299 * r + 0.587 * g + 0.114 * b
                if luma >= 95.0:
                    mask[y][x] = True

        for y in range(y_limit):
            for x in range(self.w):
                if mask[y][x]:
                    r, g, b, _ = self.get_rgba(x, y)
                    self.set_rgba(x, y, r, g, b, 255)
                else:
                    near_letter = False
                    for ny in range(max(0, y - 1), min(y_limit, y + 2)):
                        for nx in range(max(0, x - 1), min(self.w, x + 2)):
                            if mask[ny][nx]:
                                near_letter = True
                                break
                        if near_letter:
                            break
                    if near_letter:
                        self.set_rgba(x, y, 8, 10, 18, 255)
                    else:
                        self.set_rgba(x, y, 0, 0, 0, 0)

    def extract_luminous_fx(self):
        """Un-multiply glowing particles from BG_RGB so sparks have zero dark muddy halo."""
        for y in range(self.h):
            for x in range(self.w):
                r, g, b, _ = self.get_rgba(x, y)
                dr = max(0, r - BG_RGB[0])
                dg = max(0, g - BG_RGB[1])
                db = max(0, b - BG_RGB[2])
                peak = max(dr, dg, db)
                if peak <= 14:
                    self.set_rgba(x, y, 0, 0, 0, 0)
                else:
                    alpha = min(255, int((peak - 14) * 255 / 115))
                    scale = 255.0 / max(peak, 1)
                    cr = min(255, int(r + dr * 0.35 * (scale / 3.0)))
                    cg = min(255, int(g + dg * 0.35 * (scale / 3.0)))
                    cb = min(255, int(b + db * 0.35 * (scale / 3.0)))
                    self.set_rgba(x, y, cr, cg, cb, alpha)

    def trim_transparent(self) -> "SubImage":
        minx, miny, maxx, maxy = self.w, self.h, -1, -1
        for y in range(self.h):
            for x in range(self.w):
                if self.get_rgba(x, y)[3] > 16:
                    if x < minx:
                        minx = x
                    if x > maxx:
                        maxx = x
                    if y < miny:
                        miny = y
                    if y > maxy:
                        maxy = y
        if maxx < minx or maxy < miny:
            return self
        return SubImage.crop_from(self.w, self.buf, minx, miny, maxx, maxy)

    def save(self, path: Path):
        save_png(path, self.w, self.h, self.buf)


def crop_uniform_tile(w: int, sheet: bytearray, search_box: tuple[int, int, int, int]) -> SubImage:
    """Find exact center of the colored face of a SINGLE TILE and output a uniform 40x40 tile."""
    x1, y1, x2, y2 = search_box
    xs, ys = [], []
    for y in range(y1, y2 + 1):
        for x in range(x1, x2 + 1):
            i = (y * w + x) * 4
            r, g, b = sheet[i], sheet[i + 1], sheet[i + 2]
            sat = max(r, g, b) - min(r, g, b)
            luma = 0.299 * r + 0.587 * g + 0.114 * b
            if sat >= 38 and luma >= 42:
                xs.append(x)
                ys.append(y)
    cx = round(sum(xs) / len(xs))
    cy = round(sum(ys) / len(ys))
    # Colored bevel face is 36x36; +2px crisp dark border on each side -> 40x40 uniform square
    tile = SubImage.crop_from(w, sheet, cx - 19, cy - 19, cx + 20, cy + 20)
    # Crisp 1px dark outer frame + rounded corner pixel transparency
    for i in range(40):
        for edge_x, edge_y in ((i, 0), (i, 39), (0, i), (39, i)):
            r, g, b, _ = tile.get_rgba(edge_x, edge_y)
            tile.set_rgba(edge_x, edge_y, min(r, 10), min(g, 12), min(b, 22), 255)
    for cx_c, cy_c in ((0, 0), (39, 0), (0, 39), (39, 39)):
        tile.set_rgba(cx_c, cy_c, 0, 0, 0, 0)
    return tile


def generate_ghost_tile(path: Path, size: int = 40):
    """Create pixel-sharp dashed Ghost Piece tile matching the GHOST PIECES style on Sheet 1."""
    buf = bytearray(size * size * 4)

    def put(x: int, y: int, r: int, g: int, b: int, a: int):
        if 0 <= x < size and 0 <= y < size:
            i = (y * size + x) * 4
            buf[i], buf[i + 1], buf[i + 2], buf[i + 3] = r, g, b, a

    for y in range(2, size - 2):
        for x in range(2, size - 2):
            put(x, y, 255, 255, 255, 20)

    for i in range(1, size - 1):
        if (i % 8) < 5:
            for t in (1, 2):
                put(i, t, 255, 255, 255, 240)
                put(i, size - 1 - t, 255, 255, 255, 240)
                put(t, i, 255, 255, 255, 240)
                put(size - 1 - t, i, 255, 255, 255, 240)

    for c in (1, 2, 3, 4):
        for d in (1, 2):
            put(c, d, 255, 255, 255, 255)
            put(d, c, 255, 255, 255, 255)
            put(size - 1 - c, d, 255, 255, 255, 255)
            put(size - 1 - d, c, 255, 255, 255, 255)
            put(c, size - 1 - d, 255, 255, 255, 255)
            put(d, size - 1 - c, 255, 255, 255, 255)
            put(size - 1 - c, size - 1 - d, 255, 255, 255, 255)
            put(size - 1 - d, size - 1 - c, 255, 255, 255, 255)

    save_png(path, size, size, buf)


def main():
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    w, h, sheet = decode_jpeg_macos(DEFAULT_SHEET_JPG)

    # 1. Uniform 40x40 SINGLE TILES
    single_tiles = {
        "tile_cyan.png": (36, 392, 83, 440),
        "tile_yellow.png": (89, 392, 137, 440),
        "tile_purple.png": (143, 392, 190, 440),
        "tile_green.png": (197, 392, 244, 440),
        "tile_red.png": (251, 392, 299, 440),
        "tile_blue.png": (306, 392, 353, 440),
        "tile_orange.png": (360, 392, 408, 440),
    }
    for fname, box in single_tiles.items():
        crop_uniform_tile(w, sheet, box).save(OUT_DIR / fname)

    # 2. Ghost Piece Tile
    generate_ghost_tile(OUT_DIR / "tile_ghost.png", 40)

    # 3. Luminous Line-Clear FX (1..5)
    fx_boxes = {
        "fx_1.png": (36, 478, 106, 544),
        "fx_2.png": (112, 478, 178, 544),
        "fx_3.png": (184, 478, 250, 544),
        "fx_4.png": (256, 478, 329, 544),
        "fx_5.png": (333, 478, 405, 544),
    }
    for fname, box in fx_boxes.items():
        sub = SubImage.crop_from(w, sheet, *box)
        sub.extract_luminous_fx()
        sub.save(OUT_DIR / fname)

    # 4. Closed-border Menu Buttons, Mode Icon Boxes, Action Buttons, and Frames
    closed_ui_sprites = {
        "mode_icon_1p.png": (423, 148, 473, 202),
        "btn_single_player.png": (474, 148, 668, 202),
        "mode_icon_2p.png": (423, 209, 473, 263),
        "btn_two_players.png": (474, 209, 668, 263),
        "mode_icon_ai.png": (423, 270, 473, 323),
        "btn_play_vs_ai.png": (474, 270, 669, 323),
        "btn_easy.png": (425, 335, 504, 393),
        "btn_medium.png": (506, 335, 596, 393),
        "btn_hard.png": (597, 335, 678, 393),
        "btn_settings.png": (425, 400, 552, 455),
        "btn_guide.png": (554, 400, 678, 455),
        "btn_start.png": (691, 395, 786, 455),
        "btn_retry.png": (790, 395, 891, 455),
        "btn_pause.png": (894, 395, 995, 455),
        "frame_board.png": (691, 144, 776, 286),
        "frame_score.png": (780, 143, 907, 204),
    }
    for fname, box in closed_ui_sprites.items():
        sub = SubImage.crop_from(w, sheet, *box)
        sub.clean_closed_sprite(keep_largest_only=True)
        sub = sub.trim_transparent()
        sub.save(OUT_DIR / fname)

    # 5. frame_next.png & frame_hold.png (crisp top label + clean dark recessed box)
    next_sub = SubImage.crop_from(w, sheet, 910, 140, 994, 240)
    next_sub.fill_rect(13, 33, 71, 86, (21, 24, 38, 255))
    next_box_part = SubImage.crop_from(next_sub.w, next_sub.buf, 0, 18, next_sub.w - 1, next_sub.h - 1)
    next_box_part.clean_closed_sprite(keep_largest_only=True)
    next_sub.extract_crisp_label_text(18)
    for y in range(next_box_part.h):
        for x in range(next_box_part.w):
            next_sub.set_rgba(x, 18 + y, *next_box_part.get_rgba(x, y))
    next_sub = next_sub.trim_transparent()
    next_sub.save(OUT_DIR / "frame_next.png")

    hold_sub = SubImage.crop_from(w, sheet, 692, 293, 776, 380)
    hold_sub.fill_rect(13, 31, 71, 73, (21, 24, 38, 255))
    hold_box_part = SubImage.crop_from(hold_sub.w, hold_sub.buf, 0, 17, hold_sub.w - 1, hold_sub.h - 1)
    hold_box_part.clean_closed_sprite(keep_largest_only=True)
    hold_sub.extract_crisp_label_text(17)
    for y in range(hold_box_part.h):
        for x in range(hold_box_part.w):
            hold_sub.set_rgba(x, 17 + y, *hold_box_part.get_rgba(x, y))
    hold_sub = hold_sub.trim_transparent()
    hold_sub.save(OUT_DIR / "frame_hold.png")

    # 6. panel_modal.png + crisp pixel titles (GAME OVER, PAUSE, TETRIS RETRO)
    modal_sub = SubImage.crop_from(w, sheet, 782, 249, 998, 384)
    modal_sub.fill_rect(15, 15, modal_sub.w - 16, modal_sub.h - 16, (21, 24, 38, 255))
    modal_sub.clean_closed_sprite(keep_largest_only=True)
    modal_sub = modal_sub.trim_transparent()
    modal_sub.save(OUT_DIR / "panel_modal.png")

    for fname, box in (
        ("title_gameover.png", (846, 269, 928, 322)),
        ("title_pause.png", (851, 333, 923, 355)),
        ("title_tetris_retro.png", (529, 30, 916, 74)),
    ):
        t_sub = SubImage.crop_from(w, sheet, *box)
        t_sub.extract_crisp_label_text(t_sub.h)
        t_sub = t_sub.trim_transparent()
        t_sub.save(OUT_DIR / fname)

    # 7. Icons row
    icon_boxes = {
        "icon_heart.png": (426, 512, 460, 547),
        "icon_star_orange.png": (471, 512, 505, 547),
        "icon_star_gold.png": (516, 512, 550, 547),
        "icon_gear.png": (559, 512, 594, 547),
        "icon_question.png": (606, 512, 635, 547),
        "icon_robot.png": (651, 511, 680, 546),
        "icon_person.png": (691, 511, 721, 548),
        "icon_back.png": (734, 511, 760, 546),
        "icon_next.png": (773, 511, 797, 546),
        "icon_arrow_left.png": (810, 512, 842, 546),
        "icon_arrow_right.png": (852, 512, 883, 546),
    }
    for fname, box in icon_boxes.items():
        sub = SubImage.crop_from(w, sheet, *box)
        sub.clean_closed_sprite(keep_largest_only=False)
        for y in range(sub.h):
            for x in range(sub.w):
                r, g, b, a = sub.get_rgba(x, y)
                if a > 0 and abs(r - BG_RGB[0]) <= 8 and abs(g - BG_RGB[1]) <= 8 and abs(b - BG_RGB[2]) <= 10:
                    sub.set_rgba(x, y, 0, 0, 0, 0)
        sub = sub.trim_transparent()
        sub.save(OUT_DIR / fname)

    files = sorted(OUT_DIR.glob("*.png"))
    print(f"Exported {len(files)} refined sprites:")
    for f in files:
        pw, ph = struct.unpack(">II", f.read_bytes()[16:24])
        print(f"  {f.name:26s} -> {pw:3d} x {ph:3d} px")


if __name__ == "__main__":
    main()
