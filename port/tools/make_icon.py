"""Draws the program's icon: a cherry blossom in a broken ring. An own drawing, so that nothing of the game is in the program.

    make_icon.py OUTPUT     writes icon.ico and icon.rc for Windows and icon_pixels.h for the window
"""

import math
import pathlib
import struct
import sys
import zlib

ICON_SIZES = [16, 24, 32, 48, 64, 256]
WINDOW_SIZE = 64
SAMPLES = 3
BACK, RING, PETAL, PETAL_EDGE, MIDDLE = (8, 38, 40), (38, 190, 180), (255, 176, 205), (240, 112, 160), (255, 226, 130)


def is_on_plate(x, y):
    corner = 0.2
    outside = [max(abs(value) - (0.5 - corner), 0) for value in (x, y)]
    return math.hypot(*outside) <= corner


def get_petal(x, y):
    """How far out in its petal a point is: 0 in the middle, 1 at the edge, more outside."""
    angle = math.degrees(math.atan2(x, -y)) % 72
    angle = min(angle, 72 - angle)
    length = 0.33 * math.cos(math.radians(angle * 2.4)) ** 0.4
    if angle < 9:
        length -= 0.05 * (1 - angle / 9)
    return math.hypot(x, y) / max(length, 0.001)


def get_color(x, y, size):
    if not is_on_plate(x, y):
        return None
    radius = math.hypot(x, y)
    petal = get_petal(x, y)
    if radius < 0.06:
        return MIDDLE
    if petal < 1:
        return PETAL if petal < 0.82 else PETAL_EDGE
    # Too fine for the smallest sizes
    if size > 24 and 0.385 < radius < 0.435 and math.degrees(math.atan2(y, x)) % 60 > 12:
        return RING
    return BACK


def draw(size):
    """Rows from the top, each point as red, green, blue and how solid it is."""
    pixels = bytearray()
    steps = [(i + 0.5) / SAMPLES for i in range(SAMPLES)]
    for row in range(size):
        for column in range(size):
            found = [get_color((column + a) / size - 0.5, (row + b) / size - 0.5, size) for a in steps for b in steps]
            solid = [color for color in found if color]
            pixels += bytes(sum(color[i] for color in solid) // len(solid) if solid else 0 for i in range(3))
            pixels.append(255 * len(solid) // len(found))
    return bytes(pixels)


def make_png(size, pixels):
    def chunk(name, data):
        return struct.pack(">I", len(data)) + name + data + struct.pack(">I", zlib.crc32(name + data))

    rows = b"".join(b"\0" + pixels[row * size * 4:(row + 1) * size * 4] for row in range(size))
    return b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", size, size, 8, 6, 0, 0, 0)) + chunk(b"IDAT", zlib.compress(rows, 9)) + \
        chunk(b"IEND", b"")


def make_bitmap(size, pixels):
    rows = []
    for row in reversed(range(size)):
        line = pixels[row * size * 4:(row + 1) * size * 4]
        rows.append(b"".join(bytes((line[i + 2], line[i + 1], line[i], line[i + 3])) for i in range(0, len(line), 4)))
    mask = bytes((size + 31) // 32 * 4 * size)
    return struct.pack("<IiiHHIIiiII", 40, size, size * 2, 1, 32, 0, 0, 0, 0, 0, 0) + b"".join(rows) + mask


def make_icon(pictures):
    head = struct.pack("<HHH", 0, 1, len(pictures))
    place = len(head) + 16 * len(pictures)
    body = b""
    for size, pixels in pictures.items():
        data = make_png(size, pixels) if size > 64 else make_bitmap(size, pixels)
        head += struct.pack("<BBBBHHII", size % 256, size % 256, 0, 0, 1, 32, len(data), place + len(body))
        body += data
    return head + body


def main():
    output = pathlib.Path(sys.argv[1])
    pictures = {size: draw(size) for size in ICON_SIZES}
    (output / "icon.ico").write_bytes(make_icon(pictures))
    (output / "icon.rc").write_text('1 ICON "icon.ico"\n')
    numbers = [str(value) for value in pictures[WINDOW_SIZE]]
    lines = [", ".join(numbers[i:i + 32]) + "," for i in range(0, len(numbers), 32)]
    (output / "icon_pixels.h").write_text(f"#define ICON_SIZE {WINDOW_SIZE}\nstatic const unsigned char s_Icon[] = {{\n" + "\n".join(lines) + "\n};\n")


if __name__ == "__main__":
    main()
