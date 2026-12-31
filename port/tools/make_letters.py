#!/usr/bin/env python3
"""Draws the upright letters of the settings in English as small pictures, in the sizes they are shown in on the PSP's screen.

make_letters.py OpenSans-SemiBold.ttf   (Open Sans by Steve Matteson, SIL Open Font License 1.1; needs ImageMagick)
"""
import math
import os
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'compat', 'label_letters.h')
# Size of the font, height of a cell, and where in it the letters stand. The first is that of the labels in the English patch.
SIZES = [(11.75, 14, 11), (9.75, 12, 9), (15.0, 18, 14)]
LETTERS = [chr(i) for i in range(33, 97)] + ['x', '{', '|', '}', '~']
WIDTH = 256
# Empty space left and right of a letter in its cell
SIDE = 2


class Font:
    def __init__(self, path):
        self.path = path
        self.data = data = open(path, 'rb').read()
        tables = {}
        for i in range(struct.unpack_from('>H', data, 4)[0]):
            name, _, at, _ = struct.unpack_from('>4s3I', data, 12 + 16 * i)
            tables[name] = at
        self.units = struct.unpack_from('>H', data, tables[b'head'] + 18)[0]
        self.wide = struct.unpack_from('>H', data, tables[b'hhea'] + 34)[0]
        self.hmtx = tables[b'hmtx']
        at = tables[b'cmap']
        subs = [struct.unpack_from('>HHI', data, at + 4 + 8 * i) for i in range(struct.unpack_from('>H', data, at + 2)[0])]
        self.cmap = next(at + sub for _, _, sub in subs if struct.unpack_from('>H', data, at + sub)[0] == 4)

    def get_advance(self, letter):
        data, at, code = self.data, self.cmap, ord(letter)
        count = struct.unpack_from('>H', data, at + 6)[0] // 2
        ends, starts, deltas, places = (at + 14 + i * 2 * count + (2 if i else 0) for i in range(4))
        for i in range(count):
            end, start, delta, place = (struct.unpack_from('>H', data, base + 2 * i)[0] for base in (ends, starts, deltas, places))
            if start <= code <= end:
                glyph = code
                if place:
                    glyph = struct.unpack_from('>H', data, places + 2 * i + place + 2 * (code - start))[0]
                glyph = glyph + delta & 0xFFFF
                return struct.unpack_from('>H', data, self.hmtx + 4 * min(glyph, self.wide - 1))[0] / self.units
        raise KeyError(letter)

    def draw(self, letter, size, width, height, base):
        text = {'\\': '\\\\', '%': '%%', "'": "\\'"}.get(letter, letter)
        command = ['magick', '-size', '%dx%d' % (width, height), 'xc:black', '-fill', 'white', '-font', self.path, '-pointsize', str(size),
                   '-draw', "text %d,%d '%s'" % (SIDE, base, text), '-depth', '8', 'gray:-']
        return subprocess.run(command, check=True, capture_output=True).stdout


def main():
    font = Font(sys.argv[1])
    jobs = []
    for size, height, base in SIZES:
        for letter in LETTERS:
            advance = font.get_advance(letter) * size
            jobs.append((letter, size, math.ceil(advance) + 2 * SIDE, height, base))
    with ThreadPoolExecutor() as pool:
        drawn = list(pool.map(lambda job: font.draw(*job), jobs))
    rows, places, x, y, tallest = [], [], 0, 0, 0
    for (letter, size, width, height, _), pixels in zip(jobs, drawn):
        if x + width > WIDTH or height != tallest:
            x, y, tallest = 0, y + tallest, height
            rows += [[0] * WIDTH for _ in range(height)]
        for row in range(height):
            rows[y + row][x:x + width] = [(value + 8) // 17 for value in pixels[row * width:(row + 1) * width]]
        places.append((round(font.get_advance(letter) * size * 16), x, y, width))
        x += width
    height = 1 << (len(rows) - 1).bit_length()
    rows += [[0] * WIDTH for _ in range(height - len(rows))]
    with open(OUT, 'w') as out:
        out.write('// Made by port/tools/make_letters.py from Open Sans SemiBold, which is under the SIL Open Font License 1.1.\n')
        out.write('static const int LETTERS_WIDTH = %d;\nstatic const int LETTERS_HEIGHT = %d;\n' % (WIDTH, height))
        out.write('static const char s_LetterList[] = "%s";\n' % ''.join(LETTERS).replace('\\', '\\\\').replace('"', '\\"'))
        out.write('// How far it goes on, in sixteenths, and the place and width of the picture\n')
        out.write('static const LabelLetter s_Letters[LABEL_SIZE_COUNT][%d] = {\n' % len(LETTERS))
        for i, (size, cell, _) in enumerate(SIZES):
            own = places[i * len(LETTERS):(i + 1) * len(LETTERS)]
            out.write('    {%s},\n' % ',\n     '.join(', '.join('{%d, %d, %d, %d}' % place for place in own[k:k + 7]) for k in range(0, len(own), 7)))
        out.write('};\n// Two pixels in a byte, the left one in the lower half\n')
        out.write('static const unsigned char s_LetterPixels[%d] __attribute__((aligned(16))) = {\n' % (WIDTH * height // 2))
        packed = [row[i] | row[i + 1] << 4 for row in rows for i in range(0, WIDTH, 2)]
        for i in range(0, len(packed), 32):
            out.write('    %s,\n' % ', '.join(map(str, packed[i:i + 32])))
        out.write('};\n')


main()
