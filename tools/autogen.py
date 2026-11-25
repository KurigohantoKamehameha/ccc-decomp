#!/usr/bin/env python3
"""Draft C for the simplest unmatched functions from their instruction shape.

usage: autogen.py OUT_BATCH.py [MAX_INSNS]
Recognises common one-liners (getters, setters, forwarding calls, flag set/clear, globals,
constants, empty functions) and writes a batch file (CANDS = {func: [variants]}) for
tools/lm.py. Nothing is trusted: only variants that compile to the exact original words are
kept (tools/autosave.py).
"""
import glob
import os
import re
import sys

sys.path.insert(0, 'tools')
from target import lines_of  # noqa: E402

X = 'extern "C" '
txt = open('asm/0.s').read()
funcs = [(n, int(sz, 16), int(a, 16)) for n, sz, a in re.findall(
    r'^nonmatching (\w+), (0x[0-9A-F]+)\n\nglabel \w+\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})', txt, re.M)]
done = {os.path.basename(f)[:-4] for f in glob.glob('src/*.cpp')}
MAXI = int(sys.argv[2]) if len(sys.argv) > 2 else 8

FWD = ['addiu sp, sp, -0x10', 'sw ra, 0x0(sp)', 'jal F', 'MID', 'lw ra, 0x0(sp)', 'jr ra', 'addiu sp, sp, 0x10']


def num(s):
    return int(s, 16) if '0x' in s else int(s)


def st(off, decl):
    """struct S with one member at offset off."""
    if off == 0:
        return 'struct S { %s; };\n' % decl
    return 'struct S { char pad[0x%X]; %s; };\n' % (off, decl)


def gen(name, ls):
    """Return a list of candidate sources for name, or []."""
    s = ' | '.join(ls)
    f = name
    m = re.fullmatch(r'jr ra \| nop', s)
    if m:
        return [X + 'void %s(void){ }' % f]
    m = re.fullmatch(r'jr ra \| (lw|lwc1|lhu|lh|lbu|lb) (v0|f0), (-?0x[0-9A-F]+|0)\(a0\)', s)
    if m:
        t = {'lw': ['int', 'void*'], 'lwc1': ['float'], 'lhu': ['unsigned short'], 'lh': ['short'],
             'lbu': ['unsigned char'], 'lb': ['signed char', 'char']}[m.group(1)]
        off = num(m.group(3))
        return [st(off, '%s v' % ty) + X + '%s %s(S* s){ return s->v; }' % (ty, f) for ty in t]
    m = re.fullmatch(r'jr ra \| (sw|swc1|sh|sb) (a1|f12|zero), (-?0x[0-9A-F]+|0)\(a0\)', s)
    if m:
        op, r, off = m.group(1), m.group(2), num(m.group(3))
        ty = {'sw': ['int', 'void*'], 'swc1': ['float'], 'sh': ['short'], 'sb': ['unsigned char']}[op]
        if r == 'zero':
            return [st(off, '%s v' % t) + X + 'void %s(S* s){ s->v = 0; }' % f for t in ty]
        return [st(off, '%s v' % t) + X + 'void %s(S* s, %s x){ s->v = x; }' % (f, t) for t in ty]
    m = re.fullmatch(r'(ori|addiu) a1, zero, (-?0x[0-9A-F]+) \| jr ra \| (sw|sb|sh) a1, (-?0x[0-9A-F]+|0)\(a0\)', s)
    if m:
        k, op, off = num(m.group(2)), m.group(3), num(m.group(4))
        ty = {'sw': 'int', 'sb': 'unsigned char', 'sh': 'short'}[op]
        return [st(off, '%s v' % ty) + X + 'void %s(S* s){ s->v = %d; }' % (f, k)]
    m = re.fullmatch(r'andi a1, a1, 0xFF \| jr ra \| sb a1, (-?0x[0-9A-F]+|0)\(a0\)', s)
    if m:
        off = num(m.group(1))
        return [st(off, 'unsigned char v') + X + 'void %s(S* s, unsigned char x){ s->v = x; }' % f]
    m = re.fullmatch(r'jr ra \| ori v0, zero, (0x[0-9A-F]+)', s)
    if m:
        return [X + 'int %s(void){ return %d; }' % (f, num(m.group(1)))]
    if s == 'jr ra | or v0, zero, zero':
        return [X + 'int %s(void){ return 0; }' % f, X + 'void* %s(void){ return 0; }' % f]
    if s == 'jr ra | or v0, a0, zero':
        return [X + 'void* %s(void* p){ return p; }' % f, X + 'int %s(int p){ return p; }' % f]
    m = re.fullmatch(r'jr ra \| addiu v0, a0, (0x[0-9A-F]+)', s)
    if m:
        off = num(m.group(1))
        return [st(off, 'char v[4]') + X + 'void* %s(S* s){ return s->v; }' % f,
                st(off, 'int v') + X + 'int* %s(S* s){ return &s->v; }' % f]
    m = re.fullmatch(r'lui (\w+), %hi\((D_\w+)\) \| jr ra \| (lw|lwc1|lbu|lhu|lh|lb) (v0|f0), %lo\(\2\)\(\1\)', s)
    if m:
        d, op = m.group(2), m.group(3)
        ty = {'lw': ['int', 'void*'], 'lwc1': ['float'], 'lbu': ['unsigned char'], 'lhu': ['unsigned short'],
              'lh': ['short'], 'lb': ['signed char']}[op]
        return [X + '%s %s;\n' % (t, d) + X + '%s %s(void){ return %s; }' % (t, f, d) for t in ty]
    m = re.fullmatch(r'lui v0, %hi\((D_\w+)\) \| jr ra \| addiu v0, v0, %lo\(\1\)', s)
    if m:
        d = m.group(1)
        return [X + 'char %s[];\n' % d + X + 'void* %s(void){ return %s; }' % (f, d)]
    m = re.fullmatch(r'lui (\w+), %hi\((D_\w+)\) \| jr ra \| (sw|swc1|sb|sh) (a0|f12|zero), %lo\(\2\)\(\1\)', s)
    if m:
        d, op, r = m.group(2), m.group(3), m.group(4)
        ty = {'sw': ['int', 'void*'], 'swc1': ['float'], 'sb': ['unsigned char'], 'sh': ['short']}[op]
        if r == 'zero':
            return [X + '%s %s;\n' % (t, d) + X + 'void %s(void){ %s = 0; }' % (f, d) for t in ty]
        return [X + '%s %s;\n' % (t, d) + X + 'void %s(%s x){ %s = x; }' % (f, t, d) for t in ty]
    m = re.fullmatch(r'andi a0, a0, 0xFF \| lui a1, %hi\((D_\w+)\) \| jr ra \| sb a0, %lo\(\1\)\(a1\)', s)
    if m:
        d = m.group(1)
        return [X + 'unsigned char %s;\n' % d + X + 'void %s(unsigned char x){ %s = x; }' % (f, d)]
    m = re.fullmatch(r'lui a0, %hi\((D_\w+)\) \| lw v0, %lo\(\1\)\(a0\) \| jr ra \| sltu v0, zero, v0', s)
    if m:
        d = m.group(1)
        return [X + 'int %s;\n' % d + X + 'int %s(void){ return %s != 0; }' % (f, d),
                X + 'void* %s;\n' % d + X + 'int %s(void){ return %s != 0; }' % (f, d)]
    m = re.fullmatch(r'lui a0, %hi\((D_\w+)\) \| lw v0, %lo\(\1\)\(a0\) \| jr ra \| sltiu v0, v0, (0x[0-9A-F]+)', s)
    if m:
        d, k = m.group(1), num(m.group(2))
        vs = [X + 'unsigned int %s;\n' % d + X + 'int %s(void){ return %s < %d; }' % (f, d, k)]
        if k == 1:
            vs += [X + 'int %s;\n' % d + X + 'int %s(void){ return %s == 0; }' % (f, d),
                   X + 'void* %s;\n' % d + X + 'int %s(void){ return %s == 0; }' % (f, d)]
        return vs
    m = re.fullmatch(r'lw a1, (-?0x[0-9A-F]+|0)\(a0\) \| ori a1, a1, (0x[0-9A-F]+) \| jr ra \| sw a1, \1\(a0\)', s)
    if m:
        off, k = num(m.group(1)), num(m.group(2))
        return [st(off, 'unsigned int v') + X + 'void %s(S* s){ s->v |= 0x%X; }' % (f, k)]
    m = re.fullmatch(r'lw a1, (-?0x[0-9A-F]+|0)\(a0\) \| addiu a2, zero, (-0x[0-9A-F]+) \| and a1, a1, a2 \| jr ra \| sw a1, \1\(a0\)', s)
    if m:
        off, k = num(m.group(1)), num(m.group(2))
        return [st(off, 'unsigned int v') + X + 'void %s(S* s){ s->v &= ~0x%X; }' % (f, ~k & 0xFFFFFFFF),
                st(off, 'int v') + X + 'void %s(S* s){ s->v &= %d; }' % (f, k)]
    # forwarding calls
    if len(ls) == 7 and ls[0] == FWD[0] and ls[1] == FWD[1] and ls[4:] == FWD[4:] and ls[2].startswith('jal '):
        callee = ls[2][4:]
        mid = ls[3]
        if not re.fullmatch(r'func_\w+|\w+', callee):
            return []
        if mid == 'nop':
            return [X + 'int %s(int, int, int, int);\n' % callee + X + 'int %s(int a, int b, int c, int d){ return %s(a, b, c, d); }' % (f, callee),
                    X + 'void %s(void*);\n' % callee + X + 'void %s(void* a){ %s(a); }' % (f, callee)]
        m = re.fullmatch(r'addiu a0, a0, (0x[0-9A-F]+)', mid)
        if m:
            off = num(m.group(1))
            return [st(off, 'char v[4]') + X + 'void %s(void*);\n' % callee + X + 'void %s(S* s){ %s(s->v); }' % (f, callee),
                    st(off, 'char v[4]') + X + 'int %s(void*, int, int, int);\n' % callee + X + 'int %s(S* s, int b, int c, int d){ return %s(s->v, b, c, d); }' % (f, callee)]
        m = re.fullmatch(r'lw a0, (-?0x[0-9A-F]+|0)\(a0\)', mid)
        if m:
            off = num(m.group(1))
            return [st(off, 'void* v') + X + 'void %s(void*);\n' % callee + X + 'void %s(S* s){ %s(s->v); }' % (f, callee),
                    st(off, 'void* v') + X + 'int %s(void*, int, int, int);\n' % callee + X + 'int %s(S* s, int b, int c, int d){ return %s(s->v, b, c, d); }' % (f, callee)]
        if mid == 'or a0, a1, zero':
            return [X + 'int %s(int, int, int);\n' % callee + X + 'int %s(void* o, int a, int b, int c){ return %s(a, b, c); }' % (f, callee),
                    X + 'void %s(int);\n' % callee + X + 'void %s(void* o, int a){ %s(a); }' % (f, callee)]
        m = re.fullmatch(r'ori a0, zero, (0x[0-9A-F]+)', mid)
        if m:
            k = num(m.group(1))
            return [X + 'int %s(int);\n' % callee + X + 'int %s(void){ return %s(%d); }' % (f, callee, k),
                    X + 'void %s(int);\n' % callee + X + 'void %s(void){ %s(%d); }' % (f, callee, k)]
    m = re.fullmatch(r'addiu sp, sp, -0x10 \| lui a0, %hi\((D_\w+)\) \| sw ra, 0x0\(sp\) \| jal (\w+) \| addiu a0, a0, %lo\(\1\) \| lw ra, 0x0\(sp\) \| jr ra \| addiu sp, sp, 0x10', s)
    if m:
        d, callee = m.group(1), m.group(2)
        return [X + 'char %s[];\n' % d + X + 'int %s(void*);\n' % callee + X + 'int %s(void){ return %s(%s); }' % (f, callee, d),
                X + 'char %s[];\n' % d + X + 'void %s(void*);\n' % callee + X + 'void %s(void){ %s(%s); }' % (f, callee, d)]
    return []


out = {}
for n, sz, a in funcs:
    if a >= 0x0896E000 or n in done or sz // 4 > MAXI:
        continue
    ls = [re.sub(r'\s+', ' ', l.split(' /*')[0]).strip().replace('$', '') for l in lines_of(n)]
    c = gen(n, ls)
    if c:
        out[n] = c
with open(sys.argv[1], 'w') as fh:
    fh.write('CANDS = %r\n' % out)
print(len(out), 'functions drafted')
