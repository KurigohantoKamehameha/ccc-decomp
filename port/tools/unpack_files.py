#!/usr/bin/env python3
"""Lists or unpacks the files of the installed game, for making mods.

usage: unpack_files.py GAME.DNS                       lists everything: size and name
       unpack_files.py GAME.DNS OUT [PATTERN ...]     unpacks what matches, for example 'pack/*' or '*.at3'
                                                      a .pak file also becomes a folder with the files in it

GAME.DNS is data/PSP_GAME/INSDIR/GAME.DNS next to the program. The unpacked files belong to the game: never share them.
"""
import fnmatch
import mmap
import os
import struct
import sys


def read_table(data, at):
    """A table of CRI's: a list of dictionaries."""
    if data[at:at + 4] != b'@UTF':
        # Some are hidden behind a simple series of numbers.
        size, = struct.unpack_from('<I', data, at - 8)
        key, plain = 0x655F, bytearray(data[at:at + size])
        for i in range(size):
            plain[i] ^= key & 255
            key = key * 0x4115 & 0xFFFFFFFF
        data, at = bytes(plain), 0
        if data[:4] != b'@UTF':
            sys.exit('this archive cannot be read')
    base = at + 8
    rows_at, strings, blobs, _, columns, width, rows = struct.unpack_from('>IIIIHHI', data, base)
    rows_at, strings, blobs = base + rows_at, base + strings, base + blobs
    kinds = {0: '>B', 1: '>b', 2: '>H', 3: '>h', 4: '>I', 5: '>i', 6: '>Q', 7: '>q', 8: '>f'}

    def text(offset):
        start = strings + offset
        return data[start:data.find(b'\0', start)].decode('shift_jis', 'replace')

    def value(kind, where):
        if kind == 10:
            return text(struct.unpack_from('>I', data, where)[0]), 4
        if kind == 11:
            offset, size = struct.unpack_from('>II', data, where)
            return data[blobs + offset:blobs + offset + size], 8
        return struct.unpack_from(kinds[kind], data, where)[0], struct.calcsize(kinds[kind])

    fields, where = [], base + 24
    for _ in range(columns):
        flags = data[where]
        where += 1
        name = text(struct.unpack_from('>I', data, where)[0])
        where += 4
        constant = None
        if flags >> 4 == 3:
            constant, size = value(flags & 15, where)
            where += size
        fields.append((name, flags >> 4, flags & 15, constant))
    table = []
    for row in range(rows):
        where, entry = rows_at + row * width, {}
        for name, storage, kind, constant in fields:
            entry[name] = constant
            if storage == 5:
                entry[name], size = value(kind, where)
                where += size
        table.append(entry)
    return table


def decompress(data):
    """CRILAYLA: read from its end to its start. The first 256 bytes are kept as they are."""
    size, packed = struct.unpack_from('<II', data, 8)
    out = bytearray(size + 256)
    out[:256] = data[16 + packed:16 + packed + 256]
    at, to, pool, left = 16 + packed - 1, size + 256 - 1, 0, 0

    def bits(count):
        nonlocal at, pool, left
        while left < count:
            pool = (pool << 8 | data[at]) & 0xFFFFFFFF
            at -= 1
            left += 8
        left -= count
        return pool >> left & ((1 << count) - 1)

    while to >= 256:
        if not bits(1):
            out[to] = bits(8)
            to -= 1
            continue
        source, length = to + bits(13) + 3, 3
        for width in (2, 3, 5, 8):
            part = bits(width)
            length += part
            if part != (1 << width) - 1:
                break
        else:
            while part == 255:
                part = bits(8)
                length += part
        for _ in range(length):
            if to < 256:
                break
            out[to] = out[source]
            source -= 1
            to -= 1
    return bytes(out)


class Archive:
    def __init__(self, path):
        with open(path, 'rb') as file:
            self.data = mmap.mmap(file.fileno(), 0, access=mmap.ACCESS_READ)
        if self.data[:4] != b'CPK ':
            sys.exit('%s is not the decrypted archive of the game' % path)
        header = read_table(self.data, 16)[0]
        toc = header['TocOffset']
        base = min(toc, header['ContentOffset'] or toc)
        self.files = {}
        for row in read_table(self.data, toc + 16):
            name = '/'.join(part for part in (row['DirName'], row['FileName']) if part)
            self.files[name] = (base + row['FileOffset'], row['FileSize'], row['ExtractSize'])

    def read(self, name):
        at, size, _ = self.files[name]
        data = self.data[at:at + size]
        return decompress(data) if data[:8] == b'CRILAYLA' else data


def unpack_pak(data):
    """The files in a pack by name. Packs without names give nothing."""
    count, = struct.unpack_from('<I', data, 0)
    if not count & 0x80000000:
        return {}
    count &= 0x7FFFFFFF
    at, files = (count * 4 + 4 + 15) & ~15, {}
    for index, size in enumerate(struct.unpack_from('<%dI' % count, data, 4)):
        name = data[at:at + 64].split(b'\0')[0].decode('shift_jis', 'replace')
        files[name or 'without name %d' % index] = data[at + 64:at + 64 + size]
        at += 64 + size
    return files


def save(folder, name, data):
    path = os.path.normpath(os.path.join(folder, *name.split('/')))
    if not path.startswith(os.path.normpath(folder) + os.sep):
        sys.exit('a file with the strange name %r was left out' % name)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'wb') as file:
        file.write(data)


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    archive = Archive(sys.argv[1])
    if len(sys.argv) == 2:
        for name, (_, _, size) in sorted(archive.files.items()):
            print('%10d  %s' % (size, name))
        return
    patterns = sys.argv[3:] or ['*']
    count = 0
    for name in sorted(archive.files):
        if not any(fnmatch.fnmatch(name.lower(), pattern.lower()) for pattern in patterns):
            continue
        data = archive.read(name)
        inner = unpack_pak(data) if name.lower().endswith('.pak') else {}
        for part, content in inner.items():
            save(sys.argv[2], name + '/' + part, content)
        if not inner:
            save(sys.argv[2], name, data)
        count += 1
    print('%d files unpacked to %s' % (count, sys.argv[2]))


if __name__ == '__main__':
    main()
