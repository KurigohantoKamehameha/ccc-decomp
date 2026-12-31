#!/usr/bin/env python3
"""Finds where the game's pictures show a button and writes port/psp/symbol_places.h: checksums and places, nothing of the pictures.

find_symbols.py DATA_FOLDER   (the folder the installer makes, with "english" in it for the places of the English version)
"""
import glob
import os
import struct
import sys
from concurrent.futures import ProcessPoolExecutor

from unpack_files import Archive, unpack_pak

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'psp', 'symbol_places.h')
MASK = 0xFFFFFFFF
PRIMES = 0x9E3779B1, 0x85EBCA77, 0xC2B2AE3D, 0x27D4EB2F, 0x165667B1
SEED = 0x53594D42
KEY_SIZE = 128
BITS = {0: 16, 1: 16, 2: 16, 3: 32, 4: 4, 5: 8}

# Pictures: file, number, and for every button x, y, width, height and how it looks. DISC has a background of its own, BARE has none and
# gets one, PANEL stands on a plain one, SIGN on a black disc in front of a drawing,
# BRIGHT has a dark letter. The buttons are those of the Japanese version; the English one shows the other of the two.
DISC, BARE, PANEL, PAGE, SIGN, BRIGHT = 'DISC', 'BARE', 'PANEL', 'PAGE', 'SIGN', 'BRIGHT'
BACKGROUNDS = {DISC: 'NOTHING', BARE: 'NOTHING', PANEL: 'PICTURE', PAGE: 'PICTURE', SIGN: 'DISC', BRIGHT: 'NOTHING'}


def disc(button, x, y=1, kind=DISC):
    return button, x, y, 14, 14, kind


PROMPTS = {
    'battle/interface/btl_menu.txb': {
        36: [disc('CROSS', 1, 31), disc('CIRCLE', 66, 31)],
        108: [('SQUARE', 0, 2, 11, 11, BARE)],
        109: [('CIRCLE', 1, 2, 12, 12, BARE)],
        110: [('CIRCLE', 1, 2, 12, 12, BARE)],
        111: [('CIRCLE', 1, 2, 12, 12, BARE)],
        177: [('L', 1, 2, 13, 11, BRIGHT)],
        178: [('R', 1, 2, 13, 11, BRIGHT)],
    },
    # The sign over doors and people
    'interface/cmn/i_bpt.txb': {0: [disc('CIRCLE', 24, 13, SIGN)]},
    'interface/dungeon/i_dun.txb': {172: [('SQUARE', 36, 20, 8, 8, PANEL)]},
    'interface/equip/equip_00.txb': {
        6: [disc('CIRCLE', 3)], 7: [disc('TRIANGLE', 1)], 8: [disc('SQUARE', 1)], 9: [disc('SQUARE', 1)]},
    'interface/infomatrixex/0000.txb': {45: [disc('CROSS', 0)], 132: [disc('CIRCLE', 0)]},
    'interface/item/item_00.txb': {5: [disc('SQUARE', 0)], 6: [disc('SQUARE', 0)]},
    'interface/myroom/myroom.txb': {52: [disc('CROSS', 0)]},
    'interface/nameentry/0000.txb': {
        7: [disc('TRIANGLE', 1)], 8: [disc('SQUARE', 1)],
        9: [('L', 2, 3, 13, 11, DISC), ('R', 16, 3, 13, 11, DISC)],
        38: [('SELECT', 3, 3, 43, 11, DISC)]},
    'interface/option/option_00.txb': {14: [disc('SQUARE', 4)]},
    'interface/select/i_select.txb': {11: [disc('CIRCLE', 1)], 12: [disc('CROSS', 0)]},
    'interface/shop/shop_00.txb': {
        5: [disc('CIRCLE', 3)], 6: [disc('TRIANGLE', 1)], 7: [disc('SQUARE', 1)], 8: [disc('SQUARE', 1)],
        39: [disc('CIRCLE', 10)], 40: [disc('CROSS', 2)], 42: [disc('CIRCLE', 1)]},
    'interface/status/0000.txb': {
        34: [disc('SQUARE', 2)], 35: [disc('SQUARE', 1)],
        36: [('L', 2, 1, 13, 11, DISC), ('R', 16, 1, 13, 11, DISC)],
        37: [('L', 2, 1, 13, 11, DISC), ('R', 16, 1, 13, 11, DISC)]},
    'interface/title/0000.txb': {18: [disc('CIRCLE', 3), disc('CROSS', 59)], 20: [disc('SQUARE', 0)]},
    'interface/gallery/gallery_tex.txb': {1: [disc('CIRCLE', 4), disc('CROSS', 76)]},
    'interface/sg/sgselect_tex.txb': {49: [disc('CROSS', 0)]},
}

# Pictures that the English version arranges in another way.
ENGLISH_PROMPTS = {'interface/title/0000.txb': {18: [disc('CIRCLE', 95)], 20: [disc('SQUARE', 0)]}}

# The pages of the tutorial, whose buttons stand in the middle of sentences: button, x, y and the pages.
# Pages that look the same have the same checksum and are listed once.
PAGES = [
    ('TRIANGLE', 138, 233, [(0, 0)]),
    ('TRIANGLE', 88, 233, [(i, 0) for i in (2, 3, 4)]),
    ('SQUARE', 118, 233, [(i, 0) for i in (10, 42, 46, 47, 48, 49)]),
    ('SQUARE', 225, 233, [(i, 0) for i in (*range(20, 26), *range(50, 56))]),
    ('CIRCLE', 223, 233, [(i, 0) for i in (62, 64)]),
    ('CIRCLE', 124, 233, [(i, 1) for i in (62, 64)]),
    ('SQUARE', 14, 253, [(66, 2)]),
]


def turn(value, bits):
    return (value << bits | value >> 32 - bits) & MASK


def make_hash(data, seed=SEED):
    """xxHash with 32 bits, the same as Hash_Make32."""
    p1, p2, p3, p4, p5 = PRIMES
    at = 0
    if len(data) >= 16:
        lanes = [(seed + p1 + p2) & MASK, (seed + p2) & MASK, seed, (seed - p1) & MASK]
        for at in range(0, len(data) - 15, 16):
            for i, word in enumerate(struct.unpack_from('<4I', data, at)):
                lanes[i] = turn((lanes[i] + word * p2) & MASK, 13) * p1 & MASK
        at += 16
        h = turn(lanes[0], 1) + turn(lanes[1], 7) + turn(lanes[2], 12) + turn(lanes[3], 18) & MASK
    else:
        h = seed + p5 & MASK
    h = h + len(data) & MASK
    while at + 4 <= len(data):
        h = turn((h + struct.unpack_from('<I', data, at)[0] * p3) & MASK, 17) * p4 & MASK
        at += 4
    for byte in data[at:]:
        h = turn((h + byte * p5) & MASK, 11) * p1 & MASK
    h = (h ^ h >> 15) * p2 & MASK
    h = (h ^ h >> 13) * p3 & MASK
    return h ^ h >> 16


def read_pictures(data):
    count = struct.unpack_from('<I', data)[0]
    is_named = count >> 31
    count &= 0x7FFFFFFF
    at = count * 4 + 19 & ~15
    for size in struct.unpack_from('<%dI' % count, data, 4):
        at += 64 if is_named else 0
        yield data[at:at + size]
        at += size


class Picture:
    def __init__(self, data):
        images, palettes = struct.unpack_from('<2I', data)
        self.format, self.is_blocks, self.width, self.height, self.stride, _, size = struct.unpack_from('<6HI', data, 16)
        self.bits = BITS[self.format]
        start = 16 + 32 * images
        at = start + sum(struct.unpack_from('<I', data, 28 + 32 * i)[0] for i in range(images))
        self.pixels = data[start:start + size]
        kind, count, _ = struct.unpack_from('<HHI', data, at)
        colors = at + 16 * palettes
        self.palette = [self.read_color(data, colors, kind, i) for i in range(count)]
        self.tiles = None
        if struct.unpack_from('<I', data, 36)[0] & 1:
            at = colors + sum(struct.unpack_from('<I', data, at + 16 * i + 4)[0] for i in range(palettes))
            self.across, down, _, self.size = struct.unpack_from('<2i2h', data, at)
            self.tiles = struct.unpack_from('<%dh' % (self.across * down), data, at + 20)

    @staticmethod
    def read_color(data, at, kind, index):
        if kind == 3:
            return tuple(data[at + index * 4:at + index * 4 + 4])
        value = struct.unpack_from('<H', data, at + index * 2)[0]
        if kind == 0:
            color = [(value >> i & 31) * 8 for i in (0, 5, 10)] + [255 * (value >> 15)]
        elif kind == 1:
            color = [(value & 31) * 8, (value >> 5 & 63) * 4, (value >> 11) * 8, 255]
        else:
            color = [(value >> i & 15) * 17 for i in (0, 4, 8, 12)]
        return (0, 0, 0, 0) if color[:3] == [0, 248 if kind == 0 else 252, 0] else tuple(color)

    def get_parts(self):
        """What the game gives to the renderer as a texture: x, y, width, height, contents and bytes in a row."""
        if not self.tiles:
            row = self.stride * self.bits // 8
            yield 0, 0, self.width, self.height, self.pixels[:row * self.height], row
            return
        row = self.size * self.bits // 8
        for i, tile in enumerate(self.tiles):
            if tile >= 0:
                yield (i % self.across * self.size, i // self.across * self.size, self.size, self.size,
                       self.pixels[tile * row * self.size:(tile + 1) * row * self.size], row)

    def get_index(self, x, y):
        for left, top, width, height, contents, row in self.get_parts():
            if left <= x < left + width and top <= y < top + height:
                at, line = (x - left) * self.bits // 8, y - top
                place = (line & ~7) * row + (at & ~15) * 8 + (line & 7) * 16 + (at & 15) if self.is_blocks else line * row + at
                value = contents[place]
                return value >> (x - left & 1) * 4 & 15 if self.bits == 4 else value
        return None


def get_light(color):
    return color[0] * 3 + color[1] * 6 + color[2]


def find_colors(picture, x, y, width, height, kind):
    seen = {}
    for v in range(y, y + height):
        for u in range(x, x + width):
            index = picture.get_index(u, v)
            if index is not None and picture.palette[index][3] >= 64:
                seen[index] = seen.get(index, 0) + 1
    if kind in (BARE, SIGN):
        solid = [i for i, color in enumerate(picture.palette) if color[3] >= 200]
        back = min(solid, key=lambda i: get_light(picture.palette[i]))
    elif kind == PANEL:
        back = picture.get_index(x - 1, y)
    elif kind == BRIGHT:
        back = max(sorted(seen, key=seen.get)[-2:], key=lambda i: get_light(picture.palette[i]))
    else:
        back = max(seen, key=seen.get)
    light = get_light(picture.palette[back])
    return max(seen, key=lambda i: (abs(get_light(picture.palette[i]) - light), seen[i])), back


def find_places(data, wanted):
    places = set()
    pictures = list(read_pictures(data))
    for number, buttons in wanted.items():
        picture = Picture(pictures[number])
        for button, x, y, width, height, kind in buttons:
            ink, back = find_colors(picture, x, y, width, height, kind)
            grow = 3 if kind == PANEL else 0
            for left, top, across, down, contents, row in picture.get_parts():
                if x - grow < left + across and x + width + grow > left and y - grow < top + down and y + height + grow > top:
                    places.add((make_hash(contents[:KEY_SIZE]), len(contents), make_hash(contents), x - left, y - top, width, height,
                                grow, button, BACKGROUNDS[kind], ink, back))
    return places


def read_wanted(is_english=False):
    wanted = {**PROMPTS, **ENGLISH_PROMPTS} if is_english else dict(PROMPTS)
    for button, x, y, pages in PAGES:
        for file, page in pages:
            wanted.setdefault('interface/tutorial/tutorial_other_%02d.txb' % file, {})[page] = [disc(button, x, y, PAGE)]
    return wanted


def search_pack(job):
    path, name = job
    wanted = read_wanted()
    try:
        files = unpack_pak(Archive(path).read(name))
    except Exception:
        return set()
    return {(file, place) for file in wanted if file in files for place in find_places(files[file], wanted[file])}


def search_file(path):
    name = path.split('.pak/', 1)[1]
    wanted = read_wanted(True)
    with open(path, 'rb') as file:
        return {(name, place) for place in find_places(file.read(), wanted[name])} if name in wanted else set()


def main():
    folder = sys.argv[1]
    archive = os.path.join(folder, 'PSP_GAME', 'INSDIR', 'GAME.DNS')
    packs = [(archive, name) for name in Archive(archive).files if name.endswith('.pak') and not name.startswith(('pack/ev_', 'pack/chara', 'pack/hougu'))]
    english = glob.glob(os.path.join(folder, 'english', 'pack', '**', '*.txb'), recursive=True)
    with ProcessPoolExecutor() as pool:
        found = set().union(*pool.map(search_pack, packs, chunksize=8), *pool.map(search_file, english, chunksize=8))
    missing = set(read_wanted()) - {name for name, _ in found}
    if missing:
        sys.exit('not found: ' + ', '.join(sorted(missing)))
    lines = []
    for key, size, contents, x, y, width, height, grow, button, behind, ink, back in sorted({place for _, place in found}):
        lines.append('    {0x%08X, %d, 0x%08X, %d, %d, %d, %d, %d, SYMBOL_%s, BEHIND_%s, %d, %d},\n' %
                     (key, size, contents, x, y, width, height, grow, button, behind, ink, back))
    with open(OUT, 'w') as file:
        file.write('// Made by port/tools/find_symbols.py. In the order of the first three numbers.\n')
        file.writelines(lines)
    print(len(lines), 'places')


if __name__ == '__main__':
    main()
