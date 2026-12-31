#!/usr/bin/env python3
"""Mark a 64-bit Windows program so that Windows gives it memory below 2 GB only (Microsoft's /LARGEADDRESSAWARE:NO).

usage: low_addresses.py PROGRAM.exe

The game keeps addresses in 4 bytes, and the linker of MinGW-w64 has no option for this in 64-bit programs.
"""
import struct
import sys

LARGE_ADDRESS_AWARE = 0x20


def main():
    with open(sys.argv[1], 'r+b') as program:
        program.seek(0x3C)
        header = struct.unpack('<I', program.read(4))[0]
        program.seek(header)
        if program.read(4) != b'PE\0\0':
            sys.exit('%s is not a Windows program' % sys.argv[1])
        program.seek(header + 22)
        flags = struct.unpack('<H', program.read(2))[0]
        program.seek(header + 22)
        program.write(struct.pack('<H', flags & ~LARGE_ADDRESS_AWARE))


if __name__ == '__main__':
    main()
