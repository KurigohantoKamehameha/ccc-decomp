#!/usr/bin/env python3
"""Minimal loader for the FATE_MAIN PRX: address translation and import table parsing."""
import json
import os
import struct
import sys

BASE = 0x08804000          # PPSSPP load address of FATE_MAIN
SEG_OFF = 0xA0             # file offset of the loadable segment (vaddr 0)
SEG_SIZE = 0x2295E8
TEXT_SIZE = 0x1A27AC
MODINFO = 0x1A3170         # .rodata.sceModuleInfo (relative vaddr)

HERE = os.path.dirname(os.path.abspath(__file__))


class Prx:
    def __init__(self, path):
        self.data = open(path, 'rb').read()
        self.nids = json.load(open(os.path.join(HERE, 'data', 'nids.json')))

    # relative vaddr (0-based) <-> absolute PSP address
    @staticmethod
    def abs(rel):
        return rel + BASE if rel < BASE else rel

    @staticmethod
    def rel(addr):
        return addr - BASE if addr >= BASE else addr

    def u32(self, addr):
        return struct.unpack_from('<I', self.data, SEG_OFF + self.rel(addr))[0]

    def u16(self, addr):
        return struct.unpack_from('<H', self.data, SEG_OFF + self.rel(addr))[0]

    def u8(self, addr):
        return self.data[SEG_OFF + self.rel(addr)]

    def cstr(self, addr):
        o = SEG_OFF + self.rel(addr)
        return self.data[o:self.data.index(b'\0', o)].decode('ascii', 'replace')

    def words(self, start=0, size=TEXT_SIZE):
        o = SEG_OFF + self.rel(start)
        return struct.unpack_from('<%dI' % (size // 4), self.data, o)

    def imports(self):
        """Yield (library, nid, name, stub_address)."""
        stub_top, stub_end = self.u32(MODINFO + 0x2C), self.u32(MODINFO + 0x30)
        p = stub_top
        while p < stub_end:
            name_ptr = self.u32(p)
            entsize = self.u8(p + 8)
            nfunc = self.u16(p + 10)
            nid_ptr, func_ptr = self.u32(p + 12), self.u32(p + 16)
            lib = self.cstr(name_ptr) if name_ptr else '?'
            for i in range(nfunc):
                nid = '%08X' % self.u32(nid_ptr + 4 * i)
                yield lib, nid, self.nids.get(nid, 'nid_' + nid), self.abs(func_ptr + 8 * i)
            p += entsize * 4


if __name__ == '__main__':
    prx = Prx(sys.argv[1] if len(sys.argv) > 1 else 'bin/jp_dump.bin')
    for lib, nid, name, stub in prx.imports():
        print('%08X  %-22s %s  %s' % (stub, lib, nid, name))


def relocs(prx, sec_off=0x22A2F8, sec_size=0x62B10):
    """Parse the text relocation section (PSP type 0x700000A0).
    Returns {absolute_address: (type, ofsbase, addrbase)} for relocated words."""
    out = {}
    seg_vaddr = [0x0, 0x229600]
    for o in range(sec_off, sec_off + sec_size, 8):
        r_off, info = struct.unpack_from('<II', prx.data, o)
        typ, ofsbase, addrbase = info & 0xFF, (info >> 8) & 0xFF, (info >> 16) & 0xFF
        out[BASE + seg_vaddr[ofsbase] + r_off] = (typ, ofsbase, addrbase)
    return out
