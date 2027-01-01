#!/usr/bin/env python3
"""Find the numbers in the tables of the game's executable, so that a big-endian machine can turn them.

usage: find_numbers.py BUILD_FOLDER JP_DUMP [--doubts]      (BUILD_FOLDER of linux-ppc-test, JP_DUMP is bin/jp_dump.bin)

Writes port/psp/number_places.h: where numbers of 2, 4 and 8 bytes lie, and nothing of their values. The sizes come from the debug
information of the build, which has the type of every table the game's code names, and of what the pointers in those tables lead to. What
has no type is text or 4-byte numbers. Bytes, texts and pointers are not listed. Needs pyelftools.
--doubts lists places where two types do not agree.
"""
import bisect
import collections
import os
import re
import struct
import sys
from concurrent.futures import ProcessPoolExecutor

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationHandler

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path[:0] = [os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'port/tools')]
from gen_data import BSS, DATA, RODATA, symbols  # noqa: E402
from relocate import BASE, entries, relocate  # noqa: E402

OUT = os.path.join(ROOT, 'port/psp/number_places.h')
CHARACTERS = ((0, 1),)
POINTER = 'pointer'
MIXED = 'mixed'
REST = 'rest'
NONE = (0, 0xFFFFFFFF)
# The tables of the C library, which the port does not use, are not worth a type.
LIBRARY_BYTES = ((0x08A265C0, 0x08A266E0), (0x08A26A10, 0x08A26E40))

# Vertices the code only copies, as bytes, and how many numbers they have.
COPIED = {'D_08A1F7C8': 12, 'D_08A1F7F8': 20}


def relocate_word(self, stream, relocation, table):
    """The 32-bit PowerPC is not among the machines pyelftools knows."""
    if relocation['r_info_type'] in (1, 24):
        value = table.get_symbol(relocation['r_info_sym'])['st_value'] + relocation['r_addend']
        stream.seek(relocation['r_offset'])
        stream.write(struct.pack('>I', value & 0xFFFFFFFF))


def count_elements(die):
    """Elements of an array, and whether its length is left open."""
    count, is_open = 1, False
    for part in die.iter_children():
        if part.tag == 'DW_TAG_subrange_type':
            last = part.attributes.get('DW_AT_upper_bound')
            length = part.attributes.get('DW_AT_count')
            if length:
                count *= length.value
            elif last and isinstance(last.value, int):
                count *= last.value + 1
            else:
                is_open = True
    return max(1, count), is_open


def members(die):
    fields = []
    for member in die.iter_children():
        has = member.attributes
        if member.tag not in ('DW_TAG_member', 'DW_TAG_inheritance') or 'DW_AT_type' not in has or 'DW_AT_declaration' in has:
            continue
        place = has.get('DW_AT_data_member_location')
        at = place.value if place and isinstance(place.value, int) else 0
        fields += [(at + o, kind, to) for o, kind, to in shape(member.get_DIE_from_attribute('DW_AT_type'))[1]]
    # A colour is one number, although the game names its bytes.
    if {m.attributes['DW_AT_name'].value for m in die.iter_children() if 'DW_AT_name' in m.attributes} == {b'r', b'g', b'b', b'a'}:
        if [kind for _, kind, _ in fields] == [1, 1, 1, 1]:
            return [(0, 4, None)]
    if die.tag == 'DW_TAG_union_type':
        sizes = collections.defaultdict(set)
        for at, kind, _ in fields:
            sizes[at].add(4 if kind == POINTER else kind)
        # Colours and the like: the game takes them as one number.
        if any(len(s) > 1 for s in sizes.values()):
            return [(0, die.attributes['DW_AT_byte_size'].value, None)] if die.attributes['DW_AT_byte_size'].value == 4 else [(0, MIXED, None)]
        fields = list({f[0]: f for f in fields}.values())
    return fields


def shape(die):
    """Size of a type and its numbers as (place, size or POINTER, type it points to). An open array has the negative size of one element."""
    if die is None:
        return 0, []
    has = die.attributes
    inner = die.get_DIE_from_attribute('DW_AT_type') if 'DW_AT_type' in has else None
    if die.tag in ('DW_TAG_typedef', 'DW_TAG_const_type', 'DW_TAG_volatile_type'):
        return shape(inner)
    if die.tag in ('DW_TAG_base_type', 'DW_TAG_enumeration_type'):
        size = has['DW_AT_byte_size'].value
        return size, [(0, size, None)]
    if die.tag in ('DW_TAG_pointer_type', 'DW_TAG_reference_type'):
        return 4, [(0, POINTER, inner.offset if inner else None)]
    if die.tag == 'DW_TAG_array_type':
        size, fields = shape(inner)
        count, is_open = count_elements(die)
        return -size * count if is_open else size * count, [(i * size + o, k, to) for i in range(count) for o, k, to in fields]
    if die.tag in ('DW_TAG_structure_type', 'DW_TAG_class_type', 'DW_TAG_union_type') and 'DW_AT_byte_size' in has:
        return has['DW_AT_byte_size'].value, members(die)
    return 0, []


def read_types(path):
    """Every table a file names: (name, size, numbers, shapes its pointers lead to)."""
    RelocationHandler._do_apply_relocation = relocate_word
    found = []
    with open(path, 'rb') as stream:
        elf = ELFFile(stream)
        if not elf.has_dwarf_info():
            return found
        info = elf.get_dwarf_info()
        for unit in info.iter_CUs():
            for die in unit.iter_DIEs():
                if die.tag != 'DW_TAG_variable' or not {'DW_AT_external', 'DW_AT_type', 'DW_AT_name'} <= set(die.attributes):
                    continue
                size, fields = shape(die.get_DIE_from_attribute('DW_AT_type'))
                targets = {}
                for _, kind, to in fields:
                    if kind == POINTER and to is not None and to not in targets:
                        length, parts = shape(info.get_DIE_from_refaddr(to, unit))
                        targets[to] = length, tuple((o, k) for o, k, _ in parts)
                found.append((die.attributes['DW_AT_name'].value.decode(), size, tuple((o, k) for o, k, _ in fields),
                              tuple((o, targets[to]) for o, k, to in fields if k == POINTER and to is not None)))
    return found


class Tables:
    def __init__(self, dump):
        image, _ = relocate(dump)
        self.data = bytes(image[RODATA - BASE:BSS - BASE]).ljust(BSS - RODATA, b'\0')
        self.pointers = {BASE + w: struct.unpack_from('<I', image, w)[0] for k, w, _ in entries(dump) if k == 2 and RODATA <= BASE + w < BSS}
        self.names = {n: a for n, a in symbols()[1].items() if a < BSS}
        self.starts = sorted(set(self.names.values()) | {BSS})
        self.all_starts = sorted(set(self.starts) | {t for t in self.pointers.values() if RODATA <= t < BSS})
        self.owner = [None] * len(self.data)
        self.units = {}
        self.doubts = set()
        for at in self.pointers:
            self.put(at, 4, POINTER)

    def next(self, starts, at):
        return starts[bisect.bisect_right(starts, at)]

    def put(self, at, kind, who):
        size = 4 if kind == POINTER else kind
        if size == MIXED or at < RODATA or at + size > BSS:
            self.doubts.add((at, who, kind))
            return
        before = {self.owner[at - RODATA + i] for i in range(size)}
        if before == {None}:
            self.owner[at - RODATA:at - RODATA + size] = [at] * size
            self.units[at] = size, who
        elif before != {at} or self.units[at][0] != size:
            self.doubts.add((at, who, size))

    def fits(self, at, fields):
        for offset, kind in fields:
            place = at + offset
            size = 4 if kind == POINTER else kind
            if size == MIXED:
                continue
            if place + size > BSS or any(place + i in self.pointers for i in range(size) if i or size != 4):
                return False
            if kind == POINTER and place not in self.pointers and struct.unpack_from('<I', self.data, place - RODATA)[0] not in NONE:
                return False
            before = {self.owner[place - RODATA + i] for i in range(size)}
            if before != {None} and (before != {place} or self.units[place][0] != size):
                return False
        return True

    def count(self, at, size, fields, end):
        found = 0
        while size and at + (found + 1) * size <= end and self.fits(at + found * size, fields):
            found += 1
        return found

    def text_end(self, at):
        """The end of the text there and the zeros behind it, or 0 when it is something else."""
        end = self.data.find(b'\0', at - RODATA)
        if not is_text(self.data[at - RODATA:end]):
            return 0
        while end < len(self.data) and not self.data[end] and (end + 1) % 4 and end + 1 + RODATA not in self.pointers:
            end += 1
        return end + 1 + RODATA

    def is_named_after_text(self, at, name):
        end = self.data.find(b'\0', at - RODATA)
        text = re.sub(r'[^0-9A-Za-z]+', '_', self.data[at - RODATA:end].decode('latin1')).strip('_')
        return len(text) > 3 and name[2:].startswith(text[:24])

    def put_text(self, at, who):
        if RODATA <= at < BSS and self.owner[at - RODATA] is None:
            for place in range(at, self.text_end(at)):
                if self.owner[place - RODATA] is not None:
                    break
                self.put(place, 1, who)

    def lay(self, at, count, size, fields, who):
        for i in range(count):
            for offset, kind in fields:
                self.put(at + i * size + offset, kind, who)


def is_text(data):
    if any(c < 9 for c in data):
        return False
    for code in ('euc_jp', 'cp932'):
        try:
            data.decode(code)
            return True
        except UnicodeDecodeError:
            pass
    return False


def fill(tables, types):
    """From the surest to the least sure: tables of a known length, texts, tables of an open length, what pointers lead to, the rest."""
    targets = []
    known = sorted([entry for entry in types if entry[0] in tables.names and entry[0] not in COPIED], key=str)
    for name, count in COPIED.items():
        tables.lay(tables.names[name], count, 4, ((0, 4),), name)
    # Texts are named after what they say, and some are declared as a number.
    for name, size, *_ in known:
        if name.startswith('s_') and size > 0 and tables.is_named_after_text(tables.names[name], name):
            tables.put_text(tables.names[name], name)
    # One method lies over the table behind it.
    for name, size, fields, _ in sorted(known, key=lambda entry: entry[0].endswith('_method')):
        if size > 0 and not tables.is_named_after_text(tables.names[name], name):
            tables.lay(tables.names[name], 1, size, fields, name)
    for name, size, fields, leads in known:
        at = tables.names[name]
        if size < 0 and fields == CHARACTERS:
            tables.put_text(at, name)
            continue
        count = tables.count(at, -size, fields, tables.next(tables.starts, at)) if size < 0 else 1
        targets += [(tables.pointers[at + i * abs(size) + o], shape_there, name) for i in range(count) for o, shape_there in leads
                    if at + i * abs(size) + o in tables.pointers]
    for at, (_, fields), name in targets:
        if fields == CHARACTERS:
            tables.put_text(at, 'from ' + name)
    for name, size, fields, _ in known:
        if size < 0 and fields != CHARACTERS:
            at = tables.names[name]
            count = tables.count(at, -size, fields, tables.next(tables.starts, at))
            tables.lay(at, 1 if name.endswith('_method') else count, -size, fields, name)
    for at, (size, fields), name in targets:
        if size > 0 and fields != CHARACTERS and RODATA <= at < BSS and tables.owner[at - RODATA] is None:
            tables.lay(at, tables.count(at, size, fields, tables.next(tables.all_starts, at)), size, fields, 'from ' + name)
    for first, last in LIBRARY_BYTES:
        for at in range(first, last):
            if tables.owner[at - RODATA] is None:
                tables.put(at, 1, 'library')
    at = RODATA
    while at < BSS:
        end = tables.text_end(at) if tables.data[at - RODATA] else 0
        if tables.owner[at - RODATA] is not None:
            at += 1
        elif end - at > 4 and tables.data[at - RODATA + 2]:
            tables.put_text(at, 'text')
        elif at % 4 == 0 and all(o is None for o in tables.owner[at - RODATA:at - RODATA + 4]):
            tables.put(at, 4, REST)
        else:
            at += 1


def find_runs(tables):
    """Neighbours of one size as one run. Pointers may be in it, because they are set afterwards."""
    runs = []
    for at in sorted(tables.units):
        size, who = tables.units[at]
        if runs and who == POINTER and runs[-1][1] == 4 and runs[-1][0] + 4 * runs[-1][2] == at != DATA:
            runs[-1][2] += 1
        if size < 2 or who == POINTER or who == REST and not any(tables.data[at - RODATA:at - RODATA + 4]):
            continue
        # The program keeps the parts before and behind DATA in two places.
        if runs and runs[-1][1] == size and runs[-1][0] + size * runs[-1][2] == at and at != DATA:
            runs[-1][2] += 1
        else:
            runs.append([at, size, 1])
    return runs


def write(runs):
    lines = ['// Written by port/tools/find_numbers.py: where the tables of the executable have numbers of more than one byte.',
             '// Address on the PSP, size of a number, how many of them lie there. Pointers among them are set afterwards.',
             '#ifndef PORT_NUMBER_PLACES_H', '#define PORT_NUMBER_PLACES_H', '', '#include <stdint.h>', '',
             'typedef struct NumberPlace {', '    uint32_t address;', '    uint16_t size;', '    uint16_t count;', '} NumberPlace;', '',
             'static const NumberPlace s_NumberPlaces[] = {']
    for i in range(0, len(runs), 5):
        lines.append('    ' + ' '.join('{0x%08X, %d, %d},' % tuple(r) for r in runs[i:i + 5]))
    lines += ['};', '', '#endif']
    open(OUT, 'w').write('\n'.join(lines) + '\n')


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    objects = [os.path.join(folder, f) for folder, _, files in os.walk(os.path.join(sys.argv[1], 'CMakeFiles/ccc_game.dir'))
               for f in files if f.endswith('.o')]
    with ProcessPoolExecutor(8) as pool:
        types = {entry for found in pool.map(read_types, sorted(objects), chunksize=8) for entry in found}
    tables = Tables(open(sys.argv[2], 'rb').read())
    fill(tables, types)
    runs = []
    for at, size, count in find_runs(tables):
        runs += [(at + i * size, size, min(0xFFFF, count - i)) for i in range(0, count, 0xFFFF)]
    write(runs)
    print('%d numbers in %d places, %d doubts' % (sum(r[2] for r in runs), len(runs), len(tables.doubts)))
    if '--doubts' in sys.argv:
        for at, who, size in sorted(tables.doubts, key=str):
            owner = tables.owner[at - RODATA]
            print('%08X %s says %s, %s' % (at, who, size, tables.units.get(owner)))


if __name__ == '__main__':
    main()
