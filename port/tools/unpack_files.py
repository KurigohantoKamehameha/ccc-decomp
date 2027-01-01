#!/usr/bin/env python3
"""Lists or unpacks the files of the installed game, for making mods.

usage: unpack_files.py GAME.DNS                       lists everything: size and name
       unpack_files.py GAME.DNS OUT [PATTERN ...]     unpacks what matches, for example 'pack/*' or '*.at3'
                                                      a .pak or .cmp file becomes a folder with the files in it

GAME.DNS is data/PSP_GAME/INSDIR/GAME.DNS next to the program. A folder can stand in its place, such as data/english with the files of
the translation. Unpacking everything takes about a minute and 1.6 GB. What it writes can be changed and put into the mods folder.
The unpacked files belong to the game: never share them.
"""
import fnmatch
import mmap
import multiprocessing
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
        at, size, full = self.files[name]
        data = self.data[at:at + size]
        # Some tools leave out the mark at the start.
        return decompress(data) if size < full else data


def decode_cmp(data):
    """The game's own compression for packs, which refers back to the last 4096 bytes (src/system/Lz_Decode.cpp)."""
    size, = struct.unpack_from('<I', data, 4)
    # The 4078 zeros the game's window starts with
    out, at, flags = bytearray(0xFEE), 8, 0
    while at < len(data):
        flags >>= 1
        if not flags & 0x100:
            flags = data[at] | 0xFF00
            at += 1
            if at >= len(data):
                break
        if flags & 1:
            out.append(data[at])
            at += 1
            continue
        if at + 1 >= len(data):
            break
        place, length = data[at] | (data[at + 1] & 0xF0) << 4, (data[at + 1] & 15) + 3
        at += 2
        source = len(out) - ((len(out) - place) & 0xFFF or 0x1000)
        for i in range(source, source + length):
            out.append(out[i] if i >= 0 else 0)
    return bytes(out[0xFEE:0xFEE + size])


def unpack_pak(data):
    """The files in a pack by name. Packs without names give nothing."""
    if data[:4] == b'IECP':
        data = decode_cmp(data)
    if len(data) < 4:
        return {}
    count, = struct.unpack_from('<I', data, 0)
    if not count & 0x80000000:
        return {}
    count &= 0x7FFFFFFF
    at, files = (count * 4 + 4 + 15) & ~15, {}
    for index, size in enumerate(struct.unpack_from('<%dI' % count, data, 4)):
        name = data[at:at + 64].split(b'\0')[0].decode('shift_jis', 'replace')
        # Some packs end with an empty entry that only names their folder.
        if size or (name and not name.endswith('/')):
            files[name or 'without name %d' % index] = data[at + 64:at + 64 + size]
        at += 64 + size
    return files


class Folder:
    def __init__(self, path):
        self.path, self.files = path, {}
        for folder, _, names in os.walk(path):
            for name in names:
                file = os.path.join(folder, name)
                self.files[os.path.relpath(file, path).replace(os.sep, '/')] = (0, 0, os.path.getsize(file))

    def read(self, name):
        with open(os.path.join(self.path, name), 'rb') as file:
            return file.read()


def open_files(path):
    return Folder(path) if os.path.isdir(path) else Archive(path)


def save(folder, name, data):
    path = os.path.normpath(os.path.join(folder, *name.split('/')))
    if not path.startswith(os.path.normpath(folder) + os.sep):
        sys.exit('a file with the strange name %r was left out' % name)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'wb') as file:
        file.write(data)


def start(path, out):
    global s_files, s_out
    s_files, s_out = open_files(path), out


def unpack(name):
    data = s_files.read(name)
    inner = unpack_pak(data) if name.lower().endswith(('.pak', '.cmp')) else {}
    for part, content in inner.items():
        save(s_out, name + '/' + part, content)
    if not inner:
        save(s_out, name, data)
    return len(inner) or 1


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    files = open_files(sys.argv[1]).files
    if len(sys.argv) == 2:
        for name, (_, _, size) in sorted(files.items()):
            print('%10d  %s' % (size, name))
        return
    patterns = sys.argv[3:] or ['*']
    names = [name for name in sorted(files) if any(fnmatch.fnmatch(name.lower(), pattern.lower()) for pattern in patterns)]
    count = 0
    with multiprocessing.Pool(initializer=start, initargs=sys.argv[1:3]) as pool:
        for done, written in enumerate(pool.imap_unordered(unpack, names, chunksize=4), 1):
            count += written
            if done % 1000 == 0:
                print('%d of %d' % (done, len(names)), flush=True)
    print('%d files from %d unpacked to %s' % (count, len(names), sys.argv[2]))


if __name__ == '__main__':
    main()
