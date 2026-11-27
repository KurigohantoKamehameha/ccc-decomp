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

# LM_REGION=cri drafts the CRI library (built with Sony psp-gcc) instead of the SNC game code.
REGIONS = {'game': [(0x08804000, 0x0896E000), (0x0899EFF8, 0x089A67AC)], 'cri': [(0x0896E000, 0x08987F38)], 'libc': [(0x08987F38, 0x089933E4)]}


def in_region(a):
    return any(lo <= a < hi for lo, hi in REGIONS[os.environ.get('LM_REGION', 'game')])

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
    m = re.fullmatch(r'jr ra \| (lw|lwc1|lhu|lh|lbu|lb) (v0|f0), (0x[0-9A-F]+|0)\(a0\)', s)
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

    # --- call patterns (prologue addiu sp,-0x10 / sw ra) ---
    P = r'addiu sp, sp, -0x10'
    E = r'lw ra, 0x0\(sp\) \| jr ra \| addiu sp, sp, 0x10'
    m = re.fullmatch(P + r' \| lui a0, %hi\((D_\w+)\) \| lw a0, %lo\(\1\)\(a0\) \| sw ra, 0x0\(sp\) \| beqz a0, \w+ \| nop \| jal (\w+) \| nop \| ' + E, s)
    if m:
        d, g = m.group(1), m.group(2)
        return [X + 'void* %s;\n' % d + X + 'void %s(void*);\n' % g + X + 'void %s(void){ if (%s) %s(%s); }' % (f, d, g, d),
                X + 'void* %s;\n' % d + X + 'int %s(void*);\n' % g + X + 'void %s(void){ void* p = %s; if (p) %s(p); }' % (f, d, g)]
    m = re.fullmatch(P + r' \| lui a0, %hi\((D_\w+)\) \| lw a0, %lo\(\1\)\(a0\) \| sw ra, 0x0\(sp\) \| beqz a0, \w+ \| nop \| jal (\w+) \| nop \| ' + E + r' \| (or v0, zero, zero|addiu v0, zero, (-0x[0-9A-F]+)) \| ' + E, s)
    if m:
        d, g = m.group(1), m.group(2)
        k = num(m.group(4)) if m.group(4) else 0
        return [X + 'void* %s;\n' % d + X + 'int %s(void*);\n' % g + X + 'int %s(void){ if (%s) return %s(%s); return %d; }' % (f, d, g, d, k),
                X + 'void* %s;\n' % d + X + 'int %s(void*);\n' % g + X + 'int %s(void){ void* p = %s; if (!p) return %d; return %s(p); }' % (f, d, k, g)]
    m = re.fullmatch(r'lui a1, %hi\((D_\w+)\) \| lw a0, %lo\(\1\)\(a1\) \| beqz a0, \w+ \| ori a2, zero, (0x[0-9A-F]+) \| sb a2, (0x[0-9A-F]+|0)\(a0\) \| sw zero, %lo\(\1\)\(a1\) \| jr ra \| nop', s)
    if m:
        d, k, off = m.group(1), num(m.group(2)), num(m.group(3))
        S = st(off, 'unsigned char v')
        return [S + X + 'S* %s;\n' % d + X + 'void %s(void){ if (%s) { %s->v = %d; %s = 0; } }' % (f, d, d, k, d),
                S + X + 'S* %s;\n' % d + X + 'void %s(void){ S* p = %s; if (p) { p->v = %d; %s = 0; } }' % (f, d, k, d)]
    m = re.fullmatch(P + r' \| sw ra, 0x0\(sp\) \| beqz a0, \w+ \| andi a1, a1, 0x1 \| beqz a1, \w+ \| nop \| jal (\w+) \| nop \| ' + E, s)
    if m:
        g = m.group(1)
        return [X + 'void %s(void*);\n' % g + X + 'void %s(void* p, int flag){ if (p && (flag & 1)) %s(p); }' % (f, g)]
    m = re.fullmatch(P + r' \| sw ra, 0x0\(sp\) \| jal (\w+) \| nop \| or a0, v0, zero \| beqz a0, \w+ \| nop \| jal (\w+) \| nop \| ' + E, s)
    if m:
        g, h = m.group(1), m.group(2)
        return [X + 'void* %s(void);\n' % g + X + 'void %s(void*);\n' % h + X + 'void %s(void){ void* p = %s(); if (p) %s(p); }' % (f, g, h),
                X + 'void* %s(int, int, int, int);\n' % g + X + 'void %s(void*);\n' % h + X + 'void %s(int a, int b, int c, int d){ void* p = %s(a, b, c, d); if (p) %s(p); }' % (f, g, h)]
    m = re.fullmatch(P + r' \| sw ra, 0x0\(sp\) \| jal (\w+) \| nop \| (bnez|beqz) v0, \w+ \| nop \| ori v0, zero, 0x1 \| ' + E + r' \| or v0, zero, zero \| ' + E, s)
    if m:
        g, br = m.group(1), m.group(2)
        cond = '!' if br == 'bnez' else ''
        return [X + 'int %s(int, int, int, int);\n' % g + X + 'int %s(int a, int b, int c, int d){ if (%s%s(a, b, c, d)) return 1; return 0; }' % (f, cond, g),
                X + 'int %s(int, int, int, int);\n' % g + X + 'int %s(int a, int b, int c, int d){ int r = 0; if (%s%s(a, b, c, d)) r = 1; return r; }' % (f, cond, g)]
    m = re.fullmatch(P + r' \| sw s0, 0x0\(sp\) \| sw ra, 0x4\(sp\) \| jal (\w+) \| or s0, a0, zero \| or v0, s0, zero \| lw s0, 0x0\(sp\) \| lw ra, 0x4\(sp\) \| jr ra \| addiu sp, sp, 0x10', s)
    if m:
        g = m.group(1)
        return [X + 'void %s(void*, int, int, int);\n' % g + X + 'void* %s(void* p, int b, int c, int d){ %s(p, b, c, d); return p; }' % (f, g)]
    m = re.fullmatch(P + r' \| sw ra, 0x0\(sp\) \| jal (\w+) \| nop \| or a0, v0, zero \| beqz a0, \w+ \| nop \| (lw v0, (0x[0-9A-F]+|0)\(a0\)|addiu v0, a0, (0x[0-9A-F]+)) \| ' + E + r' \| or v0, zero, zero \| ' + E, s)
    if m:
        g = m.group(1)
        if m.group(3) is not None:
            off = num(m.group(3))
            S = st(off, 'int v')
            return [S + X + 'S* %s(int, int, int, int);\n' % g + X + 'int %s(int a, int b, int c, int d){ S* p = %s(a, b, c, d); if (!p) return 0; return p->v; }' % (f, g),
                    S + X + 'S* %s(int, int, int, int);\n' % g + X + 'int %s(int a, int b, int c, int d){ S* p = %s(a, b, c, d); if (p) return p->v; return 0; }' % (f, g)]
        off = num(m.group(4))
        S = st(off, 'char v[4]')
        return [S + X + 'S* %s(int, int, int, int);\n' % g + X + 'void* %s(int a, int b, int c, int d){ S* p = %s(a, b, c, d); if (!p) return 0; return p->v; }' % (f, g),
                S + X + 'S* %s(int, int, int, int);\n' % g + X + 'void* %s(int a, int b, int c, int d){ S* p = %s(a, b, c, d); if (p) return p->v; return 0; }' % (f, g)]
    m = re.fullmatch(P + r' \| sw s0, 0x0\(sp\) \| sw ra, 0x4\(sp\) \| jal (\w+) \| or s0, a0, zero \| or a0, (s0|v0), zero \| jal (\w+) \| or a1, (v0|s0), zero \| lw s0, 0x0\(sp\) \| lw ra, 0x4\(sp\) \| jr ra \| addiu sp, sp, 0x10', s)
    if m:
        g, h = m.group(1), m.group(3)
        if m.group(2) == 's0':
            return [X + 'int %s(void*, int, int, int);\n' % g + X + 'int %s(void*, int);\n' % h + X + 'int %s(void* a, int b, int c, int d){ return %s(a, %s(a, b, c, d)); }' % (f, h, g),
                    X + 'int %s(void*);\n' % g + X + 'int %s(void*, int);\n' % h + X + 'int %s(void* a){ return %s(a, %s(a)); }' % (f, h, g)]
        return [X + 'void* %s(int, int, int, int);\n' % g + X + 'int %s(void*, int);\n' % h + X + 'int %s(int a, int b, int c, int d){ return %s(%s(a, b, c, d), a); }' % (f, h, g)]
    m = re.fullmatch(P + r' \| sw s0, 0x0\(sp\) \| sw ra, 0x4\(sp\) \| jal (\w+) \| or s0, a0, zero \| or a0, v0, zero \| beqz a0, \w+ \| nop \| jal (\w+) \| or a1, s0, zero \| lw s0, 0x0\(sp\) \| lw ra, 0x4\(sp\) \| jr ra \| addiu sp, sp, 0x10', s)
    if m:
        g, h = m.group(1), m.group(2)
        return [X + 'void* %s(int, int, int, int);\n' % g + X + 'void %s(void*, int);\n' % h + X + 'void %s(int a, int b, int c, int d){ void* p = %s(a, b, c, d); if (p) %s(p, a); }' % (f, g, h)]
    m = re.fullmatch(P + r' \| sw s0, 0x0\(sp\) \| or s0, a0, zero \| sw s1, 0x4\(sp\) \| sw ra, 0x8\(sp\) \| jal (\w+) \| or s1, a2, zero \| or a0, s0, zero \| or a1, v0, zero \| jal (\w+) \| or a2, s1, zero \| lw s0, 0x0\(sp\) \| lw s1, 0x4\(sp\) \| lw ra, 0x8\(sp\) \| jr ra \| addiu sp, sp, 0x10', s)
    if m:
        g, h = m.group(1), m.group(2)
        return [X + 'int %s(void*, int);\n' % g + X + 'int %s(void*, int, int);\n' % h + X + 'int %s(void* a, int b, int c){ return %s(a, %s(a, b), c); }' % (f, h, g),
                X + 'int %s(void*, int);\n' % g + X + 'void %s(void*, int, int);\n' % h + X + 'void %s(void* a, int b, int c){ %s(a, %s(a, b), c); }' % (f, h, g)]
    m = re.fullmatch(r'jr ra \| (lw|lwc1|lhu|lh|lbu|lb) (v0|f0), (-0x[0-9A-F]+)\(a0\)', s)
    if m:
        t = {'lw': 'int', 'lwc1': 'float', 'lhu': 'unsigned short', 'lh': 'short', 'lbu': 'unsigned char', 'lb': 'signed char'}[m.group(1)]
        k = -num(m.group(3))
        return [X + '%s %s(char* p){ return *(%s*)(p - %d); }' % (t, f, t, k)]
    return []


out = {}
for n, sz, a in funcs:
    if not in_region(a) or n in done or sz // 4 > MAXI:
        continue
    ls = [re.sub(r'\s+', ' ', l.split(' /*')[0]).strip().replace('$', '') for l in lines_of(n)]
    c = gen(n, ls)
    if c:
        out[n] = c
with open(sys.argv[1], 'w') as fh:
    fh.write('CANDS = %r\n' % out)
print(len(out), 'functions drafted')
