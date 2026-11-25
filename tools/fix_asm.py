#!/usr/bin/env python3
"""Make splat's output assemble with upstream GNU as (no Allegrex VFPU support).

usage: fix_asm.py FILE.s ...

Lines GNU as rejects (VFPU instructions: lv.q, vmov, vsync2, ...) are rewritten as
`.word 0xXXXXXXXX` using the encoding splat writes in each line's comment, keeping the
original mnemonic as a comment. Float data that is NaN or infinite is emitted as raw words too (gas would
re-encode it). Run after every `splat split` (tools/split.sh does).
"""
import re
import subprocess
import sys

AS = ['mips-linux-gnu-as', '-EL', '-march=allegrex', '-mabi=eabi', '-G0', '-Iinclude', '-o', '/dev/null']
LINE = re.compile(r'^(\s*/\* [0-9A-F]+ [0-9A-F]{8} )([0-9A-F]{8})( \*/\s*)(.*)$')
DATA = re.compile(r'^(\s*/\* [0-9A-F]+ [0-9A-F]{8} )([0-9A-F]+)( \*/\s*)\.(float|double)\s+(-?nan|-?inf)\b.*$')


def fix_floats(path):
    """NaN/inf payloads are lost when gas re-encodes `.double nan`: emit the raw words."""
    lines = open(path).read().split('\n')
    n = 0
    for i, l in enumerate(lines):
        m = DATA.match(l)
        if m:
            b = bytes.fromhex(m.group(2))
            words = ', '.join('0x%08X' % int.from_bytes(b[j:j + 4], 'little') for j in range(0, len(b), 4))
            lines[i] = '%s%s%s.word      %s /* .%s %s */' % (m.group(1), m.group(2), m.group(3), words, m.group(4), m.group(5))
            n += 1
    if n:
        open(path, 'w').write('\n'.join(lines))
    return n


def fix(path):
    total = fix_floats(path)
    while True:
        r = subprocess.run(AS + [path], capture_output=True, text=True)
        bad = {int(m.group(1)) for m in re.finditer(r'^%s:(\d+): Error' % re.escape(path), r.stderr, re.M)}
        if not bad:
            return total
        lines = open(path).read().split('\n')
        changed = 0
        for n in bad:
            m = LINE.match(lines[n - 1])
            if not m:
                sys.exit('%s:%d: cannot fix: %s\n%s' % (path, n, lines[n - 1], r.stderr[:2000]))
            b = bytes.fromhex(m.group(2))
            word = int.from_bytes(b, 'little')
            lines[n - 1] = '%s%s%s.word      0x%08X /* %s */' % (m.group(1), m.group(2), m.group(3), word, m.group(4).strip())
            changed += 1
        open(path, 'w').write('\n'.join(lines))
        total += changed


if __name__ == '__main__':
    for p in sys.argv[1:]:
        print('%s: %d lines rewritten as .word' % (p, fix(p)))
