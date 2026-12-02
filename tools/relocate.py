#!/usr/bin/env python3
import struct
import sys

from prx import BASE, SEG_OFF, SEG_SIZE, Prx

SEG_VADDR = [0x0, 0x229600]
SHT_PSP_REL = 0x700000A0

def rel_sections(data):
    shoff, = struct.unpack_from('<I', data, 0x20)
    shentsize, shnum = struct.unpack_from('<HH', data, 0x2E)
    out = []
    for i in range(shnum):
        sh = struct.unpack_from('<10I', data, shoff + i * shentsize)
        if sh[1] == SHT_PSP_REL:
            out.append((sh[4], sh[5]))
    return out

def entries(data):
    out = []
    for off0, size in rel_sections(data):
        for o in range(off0, off0 + size, 8):
            off, info = struct.unpack_from('<II', data, o)
            out.append((info & 0xFF, SEG_VADDR[(info >> 8) & 0xFF] + off, SEG_VADDR[(info >> 16) & 0xFF]))
    return out

def relocate(data, base=BASE, inverse=False):
    img = bytearray(data[SEG_OFF:SEG_OFF + SEG_SIZE])
    ents = entries(data)
    sign = -1 if inverse else 1
    rd = lambda a: struct.unpack_from('<I', img, a)[0]
    lo_of = {}
    nxt_lo = None
    for i in range(len(ents) - 1, -1, -1):
        lo_of[i] = nxt_lo
        if ents[i][0] == 6:
            nxt_lo = i
    stats = {}
    for i, (typ, where, segbase) in enumerate(ents):
        stats[typ] = stats.get(typ, 0) + 1
        if where >= SEG_SIZE:
            continue
        delta = sign * (base + segbase)
        w = rd(where)
        if typ == 2:
            w = (w + delta) & 0xFFFFFFFF
        elif typ == 4:
            w = (w & 0xFC000000) | ((((w & 0x03FFFFFF) << 2) + delta) >> 2 & 0x03FFFFFF)
        elif typ == 5:
            j = lo_of[i]
            lo = rd(ents[j][1]) & 0xFFFF if j is not None else 0
            lo = lo - 0x10000 if lo & 0x8000 else lo
            full = (((w & 0xFFFF) << 16) + lo) if not inverse else None
            if inverse:
                full = ((w & 0xFFFF) << 16) + lo
            full = (full + delta) & 0xFFFFFFFF
            hi = ((full >> 16) + (1 if full & 0x8000 else 0)) & 0xFFFF
            w = (w & 0xFFFF0000) | hi
        elif typ == 6:
            continue
        else:
            raise ValueError('relocation type %d at %X' % (typ, where))
        struct.pack_into('<I', img, where, w)
    for typ, where, segbase in ents:
        if typ != 6 or where >= SEG_SIZE:
            continue
        delta = sign * (base + segbase)
        w = rd(where)
        w = (w & 0xFFFF0000) | ((w + delta) & 0xFFFF)
        struct.pack_into('<I', img, where, w)
    return bytes(img), stats

def unrelocate(original_file, image, base=BASE):
    tmp = bytearray(original_file)
    tmp[SEG_OFF:SEG_OFF + SEG_SIZE] = image
    seg, _ = relocate(bytes(tmp), base, inverse=True)
    tmp[SEG_OFF:SEG_OFF + SEG_SIZE] = seg
    return bytes(tmp)

if __name__ == '__main__':
    src = sys.argv[1] if len(sys.argv) > 1 else 'bin/jp_dump.bin'
    dst = sys.argv[2] if len(sys.argv) > 2 else 'bin/jp_image.bin'
    data = open(src, 'rb').read()
    img, stats = relocate(data)
    open(dst, 'wb').write(img)
    back = unrelocate(data, img)
    print('%s: %d bytes, relocations by type %s, round trip %s' % (
        dst, len(img), stats, 'OK' if back == data else 'MISMATCH'))
