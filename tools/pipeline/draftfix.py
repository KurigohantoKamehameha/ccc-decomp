#!/usr/bin/env python3
"""Apply the mechanical draft fixes that asmfacts can justify, to many drafts at once.

usage: python3 tools/pipeline/draftfix.py DRAFTS.json OUT_CANDS.py [NAMES...]

DRAFTS.json is {name: [score, source]} (gccmatch's GCC_BEST format). For every draft it writes the fixed
source, when anything changed, as a gccmatch candidate file (CANDS = {name: [source]}). Fixes:
- m2c pointer arithmetic: byte offsets on typed pointers and on `&symbol` are made char-pointer adds;
- trailing call arguments the draft dropped, when asmfacts can name their value (a parameter, a constant,
  a field load from a parameter);
- load types in Ghidra casts that disagree with the asm (`*(short *)(param_1 + 0x90)` -> ushort)."""
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'pipeline'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'm2c'))
import asmfacts as A

GTYPE = {'char': 'char', 'unsigned char': 'uchar', 'short': 'short', 'unsigned short': 'ushort', 'int': 'int',
         'float': 'float'}
MTYPE = {'char': 's8', 'unsigned char': 'u8', 'short': 's16', 'unsigned short': 'u16', 'int': 's32', 'float': 'f32'}


def fix_m2c_ptr(s):
    try:
        import m2cfix
        s = m2cfix.ptrfix(s)
    except Exception:
        pass
    return re.sub(r'(?<![\w)])&(\w+) \+ (0x[0-9A-Fa-f]+|\d+)\b', r'(void *)((s8 *)&\1 + \2)', s)


def params(s, name):
    m = re.search(r'\b%s\s*\(([^)]*)\)\s*\{' % re.escape(name), s)
    if not m:
        return []
    out = []
    for p in m.group(1).split(','):
        p = p.strip()
        if not p or p == 'void':
            continue
        out.append((re.search(r'(\w+)\s*$', p).group(1), bool(re.match(r'^(float|f32|double)\b', p)) and '*' not in p))
    return [n for n, fl in out if not fl]


def arg_alias(ins):
    alias = {r: k for k, r in enumerate(A.INT_ARGS)}
    for i in ins[:40]:
        if i['op'] in ('or', 'addu') and len(i['args']) == 3 and i['args'][2] == 'zero' and i['args'][1] in alias:
            alias[i['args'][0]] = alias[i['args'][1]]
    return alias


def value_expr(desc, alias, pnames, m2c):
    if desc in ('zero', '0x0', '0'):
        return '0'
    if re.fullmatch(r'-?0x[0-9A-Fa-f]+|-?\d+', desc):
        return desc
    if desc in alias and alias[desc] < len(pnames):
        return pnames[alias[desc]]
    m = re.fullmatch(r'lw\[(0x[0-9A-Fa-f]+|\d+)\((\w+)\)\]', desc)
    if m and m.group(2) in alias and alias[m.group(2)] < len(pnames):
        p = pnames[alias[m.group(2)]]
        if m2c:
            return 'M2C_FIELD(%s, s32 *, %s)' % (p, m.group(1))
        return '*(int *)((int)%s + %s)' % (p, m.group(1))
    return None


def fix_calls(s, name, ins):
    m2c = 'M2C_' in s
    pn = params(s, name)
    alias = arg_alias(ins)
    for addr, tgt, ia, fa, ur, regs, sure in A.calls(ins):
        if tgt.startswith('jalr') or fa:
            continue
        want = [x for x in ia if x in sure]
        if not want or want != A.INT_ARGS[:len(want)]:
            continue
        mm = list(re.finditer(r'\b%s\s*\(' % re.escape(tgt), s))
        calls = [c for c in mm if not re.search(r'(extern|\bM2C_UNK|\bs32|\bvoid|\bint|\bundefined\w*)\s+\**\s*$', s[max(0, c.start() - 30):c.start()])]
        if len(calls) != 1:
            continue
        c = calls[0]
        depth, j = 1, c.end()
        while j < len(s) and depth:
            depth += {'(': 1, ')': -1}.get(s[j], 0)
            j += 1
        inner = s[c.end():j - 1]
        args = A.top_args(inner) if inner.strip() else []
        have = len(args)
        if have >= len(want):
            continue
        if have == len(want) - 1:
            e0 = value_expr(A.describe(regs[want[0]]), alias, pn, m2c)
            shifted = all(value_expr(A.describe(regs[want[k + 1]]), alias, pn, m2c) in (a.strip(), None) for k, a in enumerate(args))
            if e0 and shifted and not all(value_expr(A.describe(regs[want[k]]), alias, pn, m2c) == a.strip() for k, a in enumerate(args)):
                s = s[:c.end()] + e0 + (', ' + inner if inner.strip() else '') + s[j - 1:]
                s = re.sub(r'\b((?:M2C_UNK|s32|void|int|u32|\?)\s*\**\s*%s)\s*\([^)]*\)\s*;' % re.escape(tgt), r'\1();', s)
                continue
        add = []
        for r in want[have:]:
            e = value_expr(A.describe(regs[r]), alias, pn, m2c)
            if e is None:
                add = None
                break
            add.append(e)
        if not add:
            continue
        new_inner = (inner + ', ' if inner.strip() else '') + ', '.join(add)
        s = s[:c.end()] + new_inner + s[j - 1:]
        s = re.sub(r'\b((?:M2C_UNK|s32|void|int|u32|\?)\s*\**\s*%s)\s*\([^)]*\)\s*;' % re.escape(tgt), r'\1();', s)
    return s


def fix_types(s, name, ins):
    acc = A.fields(ins)
    def rep(m):
        ty, pn, off = m.group(1), int(m.group(2).split('_')[1]) - 1, int(m.group(3), 0)
        want = acc.get('arg%d' % pn, {}).get(off)
        if not want or '/' in want:
            return m.group(0)
        g = GTYPE.get(want)
        if not g or g == ty or ty in ('undefined4', 'int', 'uint', 'float') and g in ('int', 'float'):
            return m.group(0)
        if ty not in ('char', 'byte', 'uchar', 'short', 'ushort', 'undefined1', 'undefined2'):
            return m.group(0)
        return m.group(0).replace('(%s *)' % ty, '(%s *)' % g, 1)
    return re.sub(r'\*\s*\((\w+)\s*\*\)\s*\(\s*\(?\s*(?:int|uint)?\)?\s*(param_\d+)\s*\+\s*(0x[0-9a-fA-F]+|\d+)\s*\)', rep, s)


def fix(name, s):
    try:
        ins = A.parse(name)
    except SystemExit:
        return s
    if 'M2C_' in s:
        s = fix_m2c_ptr(s)
    s = fix_calls(s, name, ins)
    if 'param_' in s:
        s = fix_types(s, name, ins)
    return s


def main():
    drafts = json.load(open(sys.argv[1]))
    names = sys.argv[3:] or list(drafts)
    out = {}
    for n in names:
        v = drafts.get(n)
        if not v or v[0] is None or v[0] == 0:
            continue
        new = fix(n, v[1])
        if new != v[1]:
            out[n] = [new]
    open(sys.argv[2], 'w').write('CANDS = %r\n' % out)
    print('%d of %d drafts changed -> %s' % (len(out), len(names), sys.argv[2]))


if __name__ == '__main__':
    main()
