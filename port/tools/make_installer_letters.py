#!/usr/bin/env python3
"""Takes the outlines of the letters the installer shows out of three fonts, so that it needs no font files.

make_installer_letters.py MPLUS1p-Medium.ttf Orbitron-Medium.ttf NotoSansSC-Medium.ttf   (all under the SIL Open Font License 1.1)

All letters come from setup/texts.c. Curves stay as they are in the fonts; setup/painter.c draws them in any size.
"""
import os
import re
import struct
import sys

PORT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
UNITS = 1000
ASCII = ''.join(map(chr, range(32, 127)))


class Font:
    def __init__(self, path):
        self.data = open(path, 'rb').read()
        self.tables = {}
        for i in range(struct.unpack_from('>H', self.data, 4)[0]):
            name, _, at, _ = struct.unpack_from('>4s3I', self.data, 12 + 16 * i)
            self.tables[name] = at
        self.units = self.get(b'head', 18, 'H')
        self.long = self.get(b'head', 50, 'H')
        self.wide = self.get(b'hhea', 34, 'H')
        at = self.tables[b'cmap']
        subs = [at + struct.unpack_from('>HHI', self.data, at + 4 + 8 * i)[2] for i in range(self.get(b'cmap', 2, 'H'))]
        self.cmap = next(sub for sub in subs if struct.unpack_from('>H', self.data, sub)[0] == 4)

    def get(self, table, at, kind):
        return struct.unpack_from('>' + kind, self.data, self.tables[table] + at)[0]

    def find(self, letter):
        data, at, code = self.data, self.cmap, ord(letter)
        count = struct.unpack_from('>H', data, at + 6)[0] // 2
        for i in range(count):
            end, start, delta, place = (struct.unpack_from('>H', data, at + 14 + k * 2 * count + (2 if k else 0) + 2 * i)[0] for k in range(4))
            if start <= code <= end:
                glyph = code
                if place:
                    glyph = struct.unpack_from('>H', data, at + 16 + 6 * count + 2 * i + place + 2 * (code - start))[0]
                return glyph + delta & 0xFFFF
        return 0

    def get_advance(self, glyph):
        return round(self.get(b'hmtx', 4 * min(glyph, self.wide - 1), 'H') * UNITS / self.units)

    def get_outlines(self, glyph):
        start, end = (self.get(b'loca', 4 * (glyph + k), 'I') if self.long else 2 * self.get(b'loca', 2 * (glyph + k), 'H') for k in (0, 1))
        if start == end:
            return []
        data, at = self.data, self.tables[b'glyf'] + start
        count = struct.unpack_from('>h', data, at)[0]
        at += 10
        if count < 0:
            return self.get_parts(at)
        ends = struct.unpack_from('>%dH' % count, data, at)
        at += 2 * count
        at += 2 + struct.unpack_from('>H', data, at)[0]
        flags = []
        while len(flags) <= ends[-1]:
            flags.append(data[at])
            at += 1
            if flags[-1] & 8:
                flags += flags[-1:] * data[at]
                at += 1
        ways = []
        for short, same in ((2, 16), (4, 32)):
            value, way = 0, []
            for flag in flags:
                if flag & short:
                    value += data[at] if flag & same else -data[at]
                    at += 1
                elif not flag & same:
                    value += struct.unpack_from('>h', data, at)[0]
                    at += 2
                way.append(value)
            ways.append(way)
        points = list(zip(*ways, (flag & 1 for flag in flags)))
        return [points[a:b + 1] for a, b in zip([0] + [e + 1 for e in ends], ends)]

    def get_parts(self, at):
        outlines, flags = [], 32
        while flags & 32:
            flags, glyph = struct.unpack_from('>HH', self.data, at)
            x, y = struct.unpack_from('>hh' if flags & 1 else '>bb', self.data, at + 4)
            if flags & 0xC8 or not flags & 2:
                sys.exit('a letter is made in a way this script does not know')
            at += 8 if flags & 1 else 6
            outlines += [[(a + x, b + y, on) for a, b, on in line] for line in self.get_outlines(glyph)]
        return outlines


def pack(outlines, units):
    numbers = []
    for line in outlines:
        # The first point has to be on the outline.
        first = next((i for i, point in enumerate(line) if point[2]), None)
        if first is None:
            (a, b, _), (c, d, _) = line[-1], line[0]
            line = [((a + c) / 2, (b + d) / 2, 1)] + line
            first = 0
        line = line[first:] + line[:first]
        numbers.append(len(line))
        for x, y, on in line:
            numbers += [round(x * UNITS / units) * 2 + (not on), round(y * UNITS / units)]
    return numbers


def main():
    source = open(os.path.join(PORT, 'setup', 'texts.c'), encoding='utf-8').read() + open(os.path.join(PORT, 'setup', 'setup.c'), encoding='utf-8').read()
    string = r'(?:"(?:[^"\\]|\\.)*"\s*)+'
    chinese = set(''.join(re.findall(r',\s*(%s)\},\n' % string, source)) + '中文')
    texts = set(''.join(re.findall(string, re.sub(r',\s*%s\},\n' % string, '},', source))))
    wanted, chinese = (sorted(set(ASCII) | {letter for letter in text if ord(letter) > 126}) for text in (texts, chinese))
    points, lists = [], []
    for path, letters in ((sys.argv[1], wanted), (sys.argv[2], list(ASCII)), (sys.argv[3], chinese)):
        font, rows = Font(path), []
        for letter in letters:
            glyph = font.find(letter)
            if not glyph:
                print('not in %s: %s' % (os.path.basename(path), letter))
                continue
            outlines = font.get_outlines(glyph)
            rows.append('{%d, %d, %d, %d}' % (ord(letter), font.get_advance(glyph), len(points), len(outlines)))
            points += pack(outlines, font.units)
        lists.append(rows)
    with open(os.path.join(PORT, 'setup', 'letters.h'), 'w') as out:
        out.write('// Made by port/tools/make_installer_letters.py from M PLUS 1p, Orbitron and Noto Sans SC Medium, which are under the SIL Open Font\n'
                  '// License 1.1 (licenses/).\n#define LETTER_UNITS %d\n#define TEXT_GLYPHS %d\n#define TITLE_GLYPHS %d\n#define CHINESE_GLYPHS %d\n' % (UNITS, *map(len, lists)))
        for name, rows in zip(('Text', 'Title', 'Chinese'), lists):
            out.write('static const Glyph s_%sGlyphs[] = {\n' % name)
            for i in range(0, len(rows), 6):
                out.write('    %s,\n' % ', '.join(rows[i:i + 6]))
            out.write('};\n')
        out.write('// For each outline the number of its points, and these: x * 2, plus 1 for one that only pulls the curve, and y\n'
                  'static const short s_Outlines[] = {\n')
        for i in range(0, len(points), 24):
            out.write('    %s,\n' % ', '.join(map(str, points[i:i + 24])))
        out.write('};\n')
    print(*map(len, lists), 'letters,', 2 * len(points), 'bytes')


main()
