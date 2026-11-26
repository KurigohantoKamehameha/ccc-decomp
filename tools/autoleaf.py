#!/usr/bin/env python3
"""Draft C for tiny leaf functions (no calls, no branches): field getters/setters and constants.

usage: autoleaf.py OUT.py FUNC...   -> writes CANDS for tools/gccmatch.py
Handles lw/lh/lhu/lb/lbu/sw/sh/sb off(param), li/lui/ori/addiu/addu moves, return in v0 (v0:v1 as
long long). Each pointer parameter gets its own struct with the fields at the offsets used.
"""
import re
import sys

sys.path.insert(0, __import__('os').path.dirname(__file__))
import lm

LOADS = {'lw': 'int', 'lh': 'short', 'lhu': 'unsigned short', 'lb': 'signed char', 'lbu': 'unsigned char'}
STORES = {'sw': 'int', 'sh': 'short', 'sb': 'char'}
PARAMS = ['a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3']


def body(name):
    m = re.search(r'^[gj]label %s\n(.*?)^endlabel %s' % (name, name), lm.TXT, re.M | re.S)
    ins = []
    for line in m.group(1).splitlines():
        mm = re.match(r'\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+(\S+)\s*(.*)', line)
        if mm:
            ops = [o.strip() for o in re.split(r',(?![^(]*\))', mm.group(2))] if mm.group(2) else []
            ins.append((mm.group(1), ops))
    return ins


def imm(s):
    s = s.strip()
    m = re.match(r'\(0x([0-9A-F]+) >> 16\)', s)
    if m:
        return int(m.group(1), 16) >> 16
    m = re.match(r'\(0x([0-9A-F]+) & 0xFFFF\)', s)
    if m:
        return int(m.group(1), 16) & 0xFFFF
    return int(s, 0)


def draft(name):
    ins = body(name)
    if not ins or ins[-2][0] != 'jr' or ins[-2][1] != ['$ra']:
        return None
    seq = ins[:-2] + ins[-1:]           # delay slot runs before the return
    reg = {}                            # reg -> (expr, type)
    used = set()
    fields = {}                         # param -> {off: type}
    stmts = []
    for op, a in seq:
        a = [x.lstrip('$') for x in a]
        if op in LOADS or op in STORES:
            g = re.match(r'%lo\((\w+)(?: \+ (0x[0-9A-F]+))?\)\((\w+)\)', a[1])
            if g:
                if reg.get(g.group(3), ('',))[0] != 'HI:' + g.group(1):
                    return None
                off, base = int(g.group(2) or '0', 16), 'G:' + g.group(1)
            else:
                m = re.match(r'(-?0x[0-9A-F]+|-?\d+)\((\$?\w+)\)', a[1].replace('$', ''))
                if not m:
                    return None
                off, base = int(m.group(1), 0), m.group(2)
                if base not in PARAMS or base in reg:
                    return None
                used.add(base)
            t = LOADS.get(op) or STORES[op]
            f = fields.setdefault(base, {})
            if off in f and f[off] != t and not (op in STORES and f[off].endswith(t.split()[-1])):
                return None
            f.setdefault(off, t)
            acc = ('%s.f%X' % (base[2:], off)) if base.startswith('G:') else 'p%d->f%X' % (PARAMS.index(base), off)
            if op in LOADS:
                reg[a[0]] = (acc, t)
            else:
                v = a[0]
                if v == 'zero':
                    val = '0'
                elif v in reg:
                    val = reg[v][0]
                elif v in PARAMS:
                    used.add(v)
                    val = 'p%d' % PARAMS.index(v)
                else:
                    return None
                stmts.append('%s = %s;' % (acc, val))
        elif op == 'addiu' and a[1] == 'zero':
            reg[a[0]] = (str(imm(a[2])), 'int')
        elif op == 'addu' and a[2] == 'zero':
            src = a[1]
            if src == 'zero':
                reg[a[0]] = ('0', 'int')
            elif src in reg:
                reg[a[0]] = reg[src]
            elif src in PARAMS:
                used.add(src)
                reg[a[0]] = ('p%d' % PARAMS.index(src), 'int')
            else:
                return None
        elif op == 'lui' and a[1].startswith('%hi('):
            reg[a[0]] = ('HI:' + a[1][4:-1].split(' ')[0], 'hi')
        elif op == 'lui':
            reg[a[0]] = (str(imm(a[1]) << 16), 'int')
        elif op == 'ori' and a[1] in reg and reg[a[1]][0].lstrip('-').isdigit():
            reg[a[0]] = (str(int(reg[a[1]][0]) | imm(a[2])), 'int')
        else:
            return None
    n = max([PARAMS.index(p) for p in used] + [-1]) + 1
    structs, params = [], []
    for g in sorted(k for k in fields if k.startswith('G:')):
        s = 'struct GS_%s {' % g[2:]
        pos, k = 0, 0
        for off in sorted(fields[g]):
            t = fields[g][off]
            if off < pos:
                return None
            if off > pos:
                s += ' char pad%d[%d];' % (k, off - pos)
                k += 1
            s += ' %s f%X;' % (t, off)
            pos = off + {'int': 4, 'short': 2, 'unsigned short': 2, 'signed char': 1, 'unsigned char': 1, 'char': 1}[t]
        structs.append(s + ' }; extern struct GS_%s %s;' % (g[2:], g[2:]))
    for i in range(n):
        p = PARAMS[i]
        if p in fields:
            s = 'struct S%d {' % i
            pos, k = 0, 0
            for off in sorted(fields[p]):
                t = fields[p][off]
                size = {'int': 4, 'short': 2, 'unsigned short': 2, 'signed char': 1, 'unsigned char': 1, 'char': 1}[t]
                if off < pos:
                    return None
                if off > pos:
                    s += ' char pad%d[%d];' % (k, off - pos)
                    k += 1
                s += ' %s f%X;' % (t, off)
                pos = off + size
            structs.append(s + ' };')
            params.append('struct S%d* p%d' % (i, i))
        else:
            params.append('int p%d' % i)
    ret, rtype = None, 'void'
    if 'v0' in reg and 'v1' in reg:
        return None
    if 'v0' in reg:
        if reg['v0'][1] == 'hi':
            return None
        ret, rtype = reg['v0'][0], 'int'
    out = []
    for rt in ([rtype] if rtype == 'void' else ['int', 'unsigned int']):
        r = '\n'.join(structs) + '\n%s %s(%s){ %s%s }' % (
            rt, name, ', '.join(params) or 'void', ' '.join(stmts), (' return %s;' % ret) if ret else '')
        out.append(r)
    return out


if __name__ == '__main__':
    C = {}
    for f in sys.argv[2:]:
        try:
            d = draft(f)
        except Exception:
            d = None
        if d:
            C[f] = d
    open(sys.argv[1], 'w').write('CANDS = %r\n' % C)
    print(len(C), 'drafted of', len(sys.argv) - 2)
