#!/usr/bin/env python3
"""Draft C (one inline-asm block, as Sony's vector library is written) for VFPU leaf functions.

usage: autovfpu.py OUT.py FUNC...   -> CANDS for tools/gccmatch.py
Handles bodies made of VFPU words plus mfc1/mtc1/lwc1/swc1/stack adjust, returning a0 (v0 = a0)
or a float (f0) or nothing.
"""
import re
import sys
import os

sys.path.insert(0, os.path.dirname(__file__))
import lm


def body(name):
    m = re.search(r'^[gj]label %s\n(.*?)^endlabel %s' % (name, name), lm.TXT, re.M | re.S)
    out = []
    for line in m.group(1).splitlines():
        mm = re.match(r'\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+(.*)', line)
        if not mm:
            continue
        t = mm.group(1).strip()
        c = re.search(r'/\* (.*?) \*/', t)
        if t.startswith('.word') and c:
            out.append(('v', c.group(1)))
        else:
            op = t.split()[0]
            out.append((op, t))
    return out


def draft(name):
    ins = body(name)
    if len(ins) < 3 or ins[-2][0] != 'jr':
        return None
    seq = ins[:-2] + [ins[-1]]
    ret = 'void'
    lines = []
    frame = 0
    for op, t in seq:
        if op == 'nop':
            continue
        if op == 'addu' and re.match(r'addu\s+\$v0, \$a0, \$zero', t):
            ret = 'a0'
            continue
        if op == 'addiu' and '$sp, $sp' in t:
            frame = 1
            continue
        if op == 'lwc1' and t.endswith('$f0, 0x0($sp)') or (op == 'lwc1' and '$f0,' in t and '($sp)' in t):
            ret = 'float'
            continue
        if op in ('v', 'mfc1', 'mtc1', 'lwc1', 'swc1', 'lw', 'sw', 'addiu', 'addu', 'lui', 'ori'):
            if op == 'v':
                lines.append(t)
            else:
                lines.append(re.sub(r'\s+', ' ', t, count=1))
            continue
        return None
    REGN = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
            's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']
    raw = lines
    lines = [re.sub(r'\$(%s)\b' % '|'.join(REGN), lambda m: '$%d' % REGN.index(m.group(1)), l) for l in lines]
    asm = ''.join('"%s\\n"\n  ' % l.replace('VFPU_', '') for l in lines)
    nargs = max([int(r) for r in re.findall(r'\$a([0-3])', ''.join(raw))] + [0]) + 1
    params = ', '.join('void* a%d' % i for i in range(nargs))
    fargs = sorted(set(re.findall(r'\$f(1[2-9])', ''.join(raw))))
    if fargs:
        params += ''.join(', float f%s' % f for f in fargs)
    cands = []
    for wrap in (0, 1):
        a = asm
        if wrap:
            a = '".set push\\n.set noreorder\\n"\n  ' + asm + '".set pop\\n"\n  '
        if ret == 'a0':
            cands.append('void* %s(%s){\n __asm__ volatile(\n  %s: : : "memory");\n return a0; }' % (name, params, a))
        elif ret == 'float':
            cands.append('float %s(%s){\n float r;\n __asm__ volatile(\n  %s: : : "memory");\n return r; }' % (name, params, a))
        else:
            cands.append('void %s(%s){\n __asm__ volatile(\n  %s: : : "memory"); }' % (name, params, a))
    return cands


if __name__ == '__main__':
    C = {}
    for f in sys.argv[2:]:
        try:
            d = draft(f)
        except Exception as e:
            d = None
        if d:
            C[f] = d
    open(sys.argv[1], 'w').write('CANDS = %r\n' % C)
    print(len(C), 'drafted of', len(sys.argv) - 2)
