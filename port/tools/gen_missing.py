#!/usr/bin/env python3
"""Write a stand-in for every PSP system call that port/psp does not implement yet.

usage: gen_missing.py OUT [SOURCE...]      (the sources of port/psp)
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))


def main():
    dst, sources = sys.argv[1], sys.argv[2:]
    text = ''.join(open(s).read() for s in sources)
    names = [l.split()[0] for l in open(os.path.join(HERE, '../psp/imports.txt')) if l.strip() and l[0] != '#']
    todo = [n for n in names if not re.search(r'^[^\n;=]*\b%s\s*\([^;{]*\)\s*\{' % n, text, re.M)]
    out = ['#include "missing.h"', '']
    for n in todo:
        out += ['int %s(void)' % n, '{', '    static int seen;', '    return Psp_Missing("%s", &seen);' % n, '}', '']
    open(dst, 'w').write('\n'.join(out))
    print('%d of %d system calls are written' % (len(names) - len(todo), len(names)))


if __name__ == '__main__':
    main()
