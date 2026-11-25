#!/usr/bin/env python3
"""Disassemble FATE_MAIN code (Allegrex) with import names resolved.

usage: disasm.py ADDR [COUNT]        disassemble COUNT instructions from ADDR
       disasm.py -f ADDR             disassemble one function (until jr ra + delay slot, max 2000)
"""
import struct
import sys

import rabbitizer

from prx import BASE, TEXT_SIZE, Prx

CAT = rabbitizer.InstrCategory.R4000ALLEGREX


class Dis:
    def __init__(self, path='bin/jp_dump.bin'):
        self.p = Prx(path)
        self.names = {stub: name for _, _, name, stub in self.p.imports()}

    def instr(self, addr):
        return rabbitizer.Instruction(self.p.u32(addr), vram=addr, category=CAT)

    def line(self, addr):
        ins = self.instr(addr)
        s = ins.disassemble(immOverride=None)
        if ins.isJumpWithAddress():
            tgt = ins.getInstrIndexAsVram()
            tgt = tgt + BASE if tgt < BASE else tgt
            s = '%s 0x%08X' % (ins.getOpcodeName(), tgt)
            if tgt in self.names:
                s += '  # ' + self.names[tgt]
        return '%08X: %08X  %s' % (addr, self.p.u32(addr), s)

    def range(self, addr, count):
        return [self.line(addr + 4 * i) for i in range(count)]

    def func(self, addr, limit=2000):
        out = []
        for i in range(limit):
            a = addr + 4 * i
            if a >= BASE + TEXT_SIZE:
                break
            out.append(self.line(a))
            if self.instr(a).isReturn():
                out.append(self.line(a + 4))
                break
        return out


if __name__ == '__main__':
    d = Dis()
    args = sys.argv[1:]
    if args and args[0] == '-f':
        print('\n'.join(d.func(int(args[1], 16))))
    else:
        print('\n'.join(d.range(int(args[0], 16), int(args[1]) if len(args) > 1 else 32)))
