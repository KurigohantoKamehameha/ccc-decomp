#!/usr/bin/env python3
"""Write the names of the game's tables, strings and variables as one assembler file, and the functions they point to as a C file.

usage: gen_data.py DATA_OUT FUNCTIONS_OUT [--underscore] [--elf]
       gen_data.py --list JP_DUMP             (JP_DUMP is your own decrypted executable, bin/jp_dump.bin)

Both files hold only names and places, none of the game's data: psp/game_data.c reads that from the player's own executable when the
program starts. Everything keeps its place, because some code reads past the end of one table into the next.
--list writes pointed_functions.txt again, the list of functions the game's data points to. That is only needed when it was wrong.
"""
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
LIST = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'pointed_functions.txt')
RODATA, DATA, BSS, END = 0x089A76A0, 0x08A27430, 0x08A2D600, 0x08B6F504
# What the original start-up code runs before the game: a function and a priority that is always 0.
CONSTRUCTORS = 0x089A6FD8
PARTS = ((RODATA, DATA, 'g_PortRodata'), (DATA, BSS, 'g_PortData'), (BSS, END, 'g_PortBss'))


def symbols():
    """Names of functions by address, and addresses of everything else by name."""
    funcs, data = {}, {}
    for l in open(os.path.join(ROOT, 'symbols/matches.tsv')):
        at = int(l.split('\t')[1], 16)
        funcs[at] = 'func_%08X' % at
    for l in open(os.path.join(ROOT, 'symbols/symbol_addrs.txt')):
        m = re.match(r'(\S+) = 0x([0-9A-Fa-f]+);(.*)', l)
        if m and 'type:func' in m.group(3):
            funcs[int(m.group(2), 16)] = m.group(1)
        elif m:
            data[m.group(1)] = int(m.group(2), 16)
    for top in ('src', 'include/game'):
        for folder, _, files in os.walk(os.path.join(ROOT, top)):
            for f in files:
                for s in re.findall(r'\bD_[0-9A-F]{8}\b', open(os.path.join(folder, f), encoding='latin-1').read()):
                    data.setdefault(s, int(s[2:], 16))
    return funcs, {n: a for n, a in data.items() if RODATA <= a < END}


def write_list(path):
    sys.path.insert(0, os.path.join(ROOT, 'tools'))
    from relocate import BASE, entries, relocate
    dump = open(path, 'rb').read()
    image, _ = relocate(dump)
    funcs, _ = symbols()
    pointed = {struct.unpack_from('<I', image, where)[0] for kind, where, _ in entries(dump) if kind == 2 and RODATA <= BASE + where < BSS}
    lines = ['# Functions the data of the Japanese disc points to, by their address on the PSP. Written by gen_data.py --list.']
    lines += ['%08X' % at for at in sorted(pointed & set(funcs))]
    lines += ['', '# The constructors of global objects, in the order the original start-up code calls them']
    at = CONSTRUCTORS - BASE
    while struct.unpack_from('<I', image, at)[0]:
        lines.append('constructor %08X' % struct.unpack_from('<I', image, at)[0])
        at += 8
    open(LIST, 'w').write('\n'.join(lines) + '\n')


def write_data(path, names, under):
    labels = {}
    for n, a in names.items():
        labels.setdefault(a, []).append(n)
    out = ['# Written by port/tools/gen_data.py: names and places of the game\'s data', '.bss']
    for start, stop, name in PARTS:
        # The next one starts behind this one, never right at its end, because the end of one can be the start of another.
        out += ['.p2align 6', '.space %d' % (start % 64 or 64), '.globl %s%s' % (under, name), '%s%s:' % (under, name)]
        marks = sorted({a for a in labels if start <= a < stop} | {start, stop})
        for a, b in zip(marks, marks[1:]):
            for n in sorted(labels.get(a, [])):
                out += ['.globl %s%s' % (under, n), '%s%s:' % (under, n)]
            out.append('.space %d' % (b - a))
    # The program itself starts video memory at this offset; the name is an address, not a variable.
    out += ['.globl %sD_EC000' % under, '.set %sD_EC000, 0xEC000' % under]
    if '--elf' in sys.argv:
        out.append('.section .note.GNU-stack,"",%progbits')
    open(path, 'w').write('\n'.join(out) + '\n')


def write_functions(path, funcs):
    pointed, constructors = [], []
    for l in open(LIST):
        m = re.match(r'(constructor )?([0-9A-F]{8})$', l.strip())
        if m:
            (constructors if m.group(1) else pointed).append(int(m.group(2), 16))
    out = ['// Written by port/tools/gen_data.py', '#include "%s"' % os.path.join(ROOT, 'port/psp/game_data.h').replace(os.sep, '/')]
    out += ['void %s(void);' % name for name in sorted({funcs[a] for a in pointed + constructors})]
    out += ['const PointedFunction g_PointedFunctions[] = {']
    out += ['    {0x%08X, %s},' % (a, funcs[a]) for a in sorted(pointed)]
    out += ['};', 'const int g_PointedFunctionCount = %d;' % len(pointed), 'void (*const g_PortConstructors[])(void) = {']
    out += ['    %s,' % funcs[a] for a in constructors] + ['    0,', '};']
    open(path, 'w').write('\n'.join(out) + '\n')


def main():
    if sys.argv[1] == '--list':
        write_list(sys.argv[2])
        return
    data, functions = [a for a in sys.argv[1:] if not a.startswith('--')]
    funcs, names = symbols()
    write_data(data, names, '_' if '--underscore' in sys.argv else '')
    write_functions(functions, funcs)


if __name__ == '__main__':
    main()
