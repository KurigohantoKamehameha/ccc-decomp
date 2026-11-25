#!/usr/bin/env python3
"""Print a function's instructions as a JSON list for the decomp.me match harness.

usage: target.py FUNC_NAME_OR_ADDR

Lines come from asm/0.s (splat output): comments dropped, `$` kept, branch labels replaced
by the target's offset from the function start (hex), which is how decomp.me's objdump-based
diff prints branch targets. The harness (tools/match_harness.js) normalises both sides.
"""
import json
import re
import sys


def lines_of(name):
    txt = open('asm/0.s').read()
    if re.fullmatch(r'(0x)?[0-9A-Fa-f]{8}', name):
        addr = '%08X' % int(name, 16)
        g = re.search(r'^glabel (\w+)\n\s*/\* [0-9A-F]+ %s ' % addr, txt, re.M)
        name = g.group(1) if g else 'func_' + addr
    m = re.search(r'^glabel %s\n(.*?)^endlabel %s' % (re.escape(name), re.escape(name)), txt, re.M | re.S)
    if not m:
        sys.exit('no function ' + name)
    body = m.group(1).split('\n')
    start = None
    labels = {}
    ins = []
    for l in body:
        lm = re.match(r'\s*(\.L[0-9A-F]+|jlabel \S+|alabel \S+):?\s*$', l)
        c = re.match(r'\s*/\* ([0-9A-F]+) ([0-9A-F]{8}) [0-9A-F]+ \*/\s*(.*)$', l)
        if c:
            addr = int(c.group(2), 16)
            if start is None:
                start = addr
            ins.append((addr, c.group(3).strip()))
        elif lm:
            pass
    # label addresses: a label line is followed by the instruction at its address
    addr_iter = iter(body)
    pending = []
    for l in body:
        lm = re.match(r'\s*(\.L[0-9A-F]+):\s*$', l)
        if lm:
            pending.append(lm.group(1))
            continue
        c = re.match(r'\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ', l)
        if c and pending:
            for p in pending:
                labels[p] = int(c.group(1), 16)
            pending = []
    out = []
    for addr, text in ins:
        text = re.sub(r'(\.L[0-9A-F]+)', lambda m: '%x' % (labels[m.group(1)] - start) if m.group(1) in labels else m.group(1), text)
        out.append(text)
    return out


if __name__ == '__main__':
    print(json.dumps(lines_of(sys.argv[1])))
