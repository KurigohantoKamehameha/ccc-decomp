#!/usr/bin/env python3
"""Show only the instructions that differ, aligned, ignoring branch distances and addresses.

One extra instruction shifts every later line in sdiff.py; here it shows up alone.

  python3 tools/insdiff.py NAME FILE C|CPP
"""
import difflib
import os
import re
import subprocess
import sys

TOOLS = os.path.dirname(os.path.abspath(__file__))


def clean(s):
    s = re.sub(r'^\s*[<\d ]*\)\s+', '', s)
    s = re.sub(r'\. \+ 4 \+ .*', 'LABEL', re.sub(r'\s+', ' ', s.strip()))
    s = re.sub(r'^(lui \$\w+), .*', r'\1, HI', s)
    return re.sub(r', -?0x[0-9A-F]+(?=\(\$(?!sp)\w+\)$)|, -0x[0-9A-F]+$|, 0x0$', ', X', s)


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    out = subprocess.run([sys.executable, TOOLS + '/sdiff.py', *sys.argv[1:], '--all'], capture_output=True, text=True).stdout
    target, ours = [], []
    for line in out.split('\n'):
        m = re.match(r'^ *([0-9a-f]+) [ *] (.*)$', line)
        if not m:
            continue
        for side, text in ((target, m[2][:36]), (ours, m[2][36:])):
            text = clean(text)
            if text and text != '-':
                side.append((m[1], text))
    sm = difflib.SequenceMatcher(None, [x[1] for x in target], [x[1] for x in ours], autojunk=False)
    for tag, i, j, k, q in sm.get_opcodes():
        if tag == 'equal':
            continue
        print('-- %s at %s' % (tag, target[min(i, len(target) - 1)][0]))
        for x in target[max(0, i - 3):i]:
            print('        ', x[1])
        for x in target[i:j]:
            print('  target ', x[1])
        for x in ours[k:q]:
            print('  ours   ', x[1])
        for x in target[j:j + 2]:
            print('        ', x[1])
    print(out.strip().split('\n')[-1] if out.strip() else 'no output from sdiff.py')


if __name__ == '__main__':
    main()
