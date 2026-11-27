#!/usr/bin/env python3
"""Straight-line translator: C drafts for branch-free leaf functions.

usage: translate.py OUT_BATCH.py [MAX_INSNS]
Symbolically executes functions that have no branches and no calls (only `jr ra` at the end),
turning register values into C expressions. Memory accessed through a pointer becomes a struct
with one field per offset (fields named f<offset>); a loaded value that is itself used as a
pointer gets its own struct. Variants differ in return type. Only exact matches are kept later
(tools/lm.py + runner + tools/autosave.py).
"""
import glob
import os
import re
import struct as pystruct
import sys

sys.path.insert(0, 'tools')
from target import lines_of  # noqa: E402

# LM_REGION=cri drafts the CRI library (built with Sony psp-gcc) instead of the SNC game code.
REGIONS = {'game': [(0x08804000, 0x0896E000), (0x0899EFF8, 0x089A67AC)], 'cri': [(0x0896E000, 0x08987F38)], 'libc': [(0x08987F38, 0x089933E4)]}


def in_region(a):
    return any(lo <= a < hi for lo, hi in REGIONS[os.environ.get('LM_REGION', 'game')])

X = 'extern "C" '
TXT = open('asm/0.s').read()
FUNCS = [(n, int(sz, 16), int(a, 16)) for n, sz, a in re.findall(
    r'^nonmatching (\w+), (0x[0-9A-F]+)\n\nglabel \w+\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})', TXT, re.M)]
DONE = {os.path.basename(f)[:-4] for f in glob.glob('src/*.cpp')}

LT = {'lw': 'int', 'lh': 'short', 'lhu': 'unsigned short', 'lb': 'signed char', 'lbu': 'unsigned char', 'lwc1': 'float'}
ST = {'sw': 'int', 'sh': 'short', 'sb': 'unsigned char', 'swc1': 'float'}


class Fail(Exception):
    pass


def num(s):
    s = s.strip()
    neg = s.startswith('-')
    t = s.lstrip('-')
    v = int(t, 16) if t.startswith('0x') else int(t)
    return -v if neg else v


class Node:
    """A pointer-valued expression with fields accessed at offsets."""
    count = 0

    def __init__(self, expr, kind, owner=None):
        Node.count += 1
        self.id = Node.count
        self.expr = expr        # C expression of the pointer
        self.kind = kind        # 'param' | 'field' | 'global'
        self.fields = {}        # off -> type or Node
        self.owner = owner

    def tname(self):
        return 'S%d' % self.id


class Val:
    def __init__(self, expr, ty='int', node=None, const=None, sym=None, hi=None):
        self.expr, self.ty, self.node, self.const, self.sym, self.hi = expr, ty, node, const, sym, hi


def translate(name, lines):
    Node.count = 0
    regs = {}
    params = {}
    fparams = {}
    stmts = []
    globals_ = {}
    gnodes = {}

    def get(r):
        if r == 'zero':
            return Val('0', const=0)
        if r in regs:
            return regs[r]
        if r in ('a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3'):
            idx = ['a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3'].index(r)
            v = Val('p%d' % idx, 'int')
            params[idx] = v
            regs[r] = v
            return v
        if r in ('f12', 'f13', 'f14', 'f15'):
            idx = int(r[1:]) - 12
            v = Val('x%d' % idx, 'float')
            fparams[idx] = v
            regs[r] = v
            return v
        raise Fail('read of ' + r)

    def as_node(v, off):
        """Value used as a base pointer."""
        if v.node is None:
            if v.expr.startswith('p') and v.expr[1:].isdigit():
                v.node = Node(v.expr, 'param')
            elif v.sym:
                if v.sym not in gnodes:
                    gnodes[v.sym] = Node('(&%s)' % v.sym, 'global')
                    gnodes[v.sym].sym = v.sym
                v.node = gnodes[v.sym]
            elif getattr(v, 'field', None):
                parent, poff = v.field
                n = Node('%s' % v.expr, 'field', owner=(parent, poff))
                parent.fields[poff] = n
                v.node = n
            else:
                raise Fail('pointer arithmetic: ' + v.expr)
        return v.node

    def field_expr(node, off):
        if node.kind == 'global':
            return '%s.f%X' % (node.sym, off) if off >= 0 else None
        return '%s->f%X' % (node.expr, off)

    ended = False
    for i, l in enumerate(lines):
        if ended:
            raise Fail('code after delay slot')
        op, _, rest = l.partition(' ')
        a = [x.strip() for x in rest.split(',')] if rest else []
        if op == 'jr' and a == ['ra']:
            if i != len(lines) - 2:
                raise Fail('early return')
            continue
        if op == 'nop':
            continue
        m = re.fullmatch(r'(-?0x[0-9A-F]+|\d+|%lo\((\w+)\))\((\w+)\)', a[1]) if len(a) == 2 else None
        if op in LT or op in ST:
            if not m:
                raise Fail('addr ' + l)
            base = get(m.group(3))
            if m.group(2):
                sym = m.group(2)
                if base.hi != sym:
                    raise Fail('lo without hi')
                ty = LT.get(op) or ST.get(op)
                globals_.setdefault(sym, ty)
                fe = sym
                fnode, foff = None, None
            else:
                off = num(m.group(1))
                if off < 0:
                    raise Fail('negative offset')
                node = as_node(base, off)
                ty = LT.get(op) or ST.get(op)
                if off in node.fields and not isinstance(node.fields[off], Node) and node.fields[off] != ty:
                    if {node.fields[off], ty} not in ({'short', 'unsigned short'}, {'unsigned char', 'signed char'}):
                        raise Fail('field type clash')
                node.fields.setdefault(off, ty)
                fe = field_expr(node, off)
                fnode, foff = node, off
            if op in LT:
                v = Val(fe, LT[op])
                if fnode is not None:
                    v.field = (fnode, foff)
                regs[a[0]] = v
            else:
                src = get(a[0]) if a[0] != 'zero' else Val('0', const=0)
                if src.node is not None and fnode is not None:
                    fnode.fields[foff] = src.node  # pointer stored
                stmts.append('%s = %s;' % (fe, src.expr))
            continue
        if op == 'lui':
            mm = re.fullmatch(r'%hi\((\w+)\)', a[1])
            if mm:
                regs[a[0]] = Val('0', hi=mm.group(1))
            else:
                mm = re.fullmatch(r'\((0x[0-9A-F]+) >> 16\)', a[1])
                c = (num(mm.group(1)) & 0xFFFF0000) if mm else (num(a[1]) << 16)
                regs[a[0]] = Val('0x%X' % c, const=c)
            continue
        if op == 'addiu':
            s = get(a[1])
            mm = re.fullmatch(r'%lo\((\w+)\)', a[2])
            if mm:
                if s.hi != mm.group(1):
                    raise Fail('addiu lo')
                sym = mm.group(1)
                globals_.setdefault(sym, None)
                regs[a[0]] = Val('(&%s)' % sym, 'ptr', sym=sym)
                continue
            k = num(a[2])
            if s.const is not None:
                c = (s.const + k) & 0xFFFFFFFF
                regs[a[0]] = Val('%d' % (c - (1 << 32) if c & 0x80000000 else c), const=c)
            elif s.sym and s.expr.startswith('(&'):
                raise Fail('global + offset')
            else:
                regs[a[0]] = Val('(%s + %d)' % (s.expr, k) if k >= 0 else '(%s - %d)' % (s.expr, -k), s.ty if s.ty != 'ptr' else 'int')
            continue
        if op in ('ori', 'andi', 'xori', 'slti', 'sltiu'):
            s = get(a[1])
            k = num(a[2]) if not a[2].startswith('(') else num(re.search(r'0x[0-9A-F]+', a[2]).group(0)) & 0xFFFF
            if op == 'ori' and s.const is not None:
                c = s.const | k
                fv = None
                regs[a[0]] = Val('0x%X' % c, const=c)
                continue
            e = {'ori': '(%s | 0x%X)', 'andi': '(%s & 0x%X)', 'xori': '(%s ^ 0x%X)', 'slti': '(%s < %d)', 'sltiu': '((unsigned int)%s < %d)'}[op] % (s.expr, k)
            regs[a[0]] = Val(e, 'int')
            continue
        if op in ('addu', 'subu', 'and', 'or', 'xor', 'nor', 'slt', 'sltu', 'sllv', 'srlv', 'srav'):
            x, y = get(a[1]), get(a[2])
            if op == 'or' and a[2] == 'zero':
                regs[a[0]] = x
                continue
            if op == 'or' and a[1] == 'zero':
                regs[a[0]] = y
                continue
            e = {'addu': '(%s + %s)', 'subu': '(%s - %s)', 'and': '(%s & %s)', 'or': '(%s | %s)', 'xor': '(%s ^ %s)',
                 'nor': '~(%s | %s)', 'slt': '(%s < %s)', 'sltu': '((unsigned int)%s < (unsigned int)%s)',
                 'sllv': '(%s << %s)', 'srlv': '((unsigned int)%s >> %s)', 'srav': '(%s >> %s)'}[op] % (x.expr, y.expr)
            if op == 'subu' and a[1] == 'zero':
                e = '(-%s)' % y.expr
            if op == 'sltu' and a[1] == 'zero':
                e = '(%s != 0)' % y.expr
            regs[a[0]] = Val(e, 'int')
            continue
        if op in ('sll', 'srl', 'sra'):
            s = get(a[1])
            k = num(a[2])
            e = {'sll': '(%s << %d)', 'srl': '((unsigned int)%s >> %d)', 'sra': '(%s >> %d)'}[op] % (s.expr, k)
            regs[a[0]] = Val(e, 'int')
            continue
        if op in ('negu', 'not'):
            s = get(a[1])
            regs[a[0]] = Val(('(-%s)' if op == 'negu' else '(~%s)') % s.expr, 'int')
            continue
        if op == 'mtc1':
            s = get(a[0])
            if s.const is not None:
                f = pystruct.unpack('<f', pystruct.pack('<I', s.const))[0]
                regs[a[1]] = Val(repr(float(f)) + 'f', 'float')
            elif a[0] == 'zero':
                regs[a[1]] = Val('0.0f', 'float')
            else:
                raise Fail('mtc1 of non-constant')
            continue
        if op in ('add.s', 'sub.s', 'mul.s', 'div.s'):
            x, y = get(a[1]), get(a[2])
            regs[a[0]] = Val('(%s %s %s)' % (x.expr, {'add.s': '+', 'sub.s': '-', 'mul.s': '*', 'div.s': '/'}[op], y.expr), 'float')
            continue
        if op in ('neg.s', 'mov.s', 'sqrt.s', 'abs.s'):
            x = get(a[1])
            e = {'neg.s': '(-%s)', 'mov.s': '%s', 'sqrt.s': 'sqrtf(%s)', 'abs.s': '__builtin_allegrex_abs_s(%s)'}[op] % x.expr
            regs[a[0]] = Val(e, 'float')
            continue
        if op == 'cvt.s.w':
            x = get(a[1])
            regs[a[0]] = Val('(float)%s' % x.expr, 'float')
            continue
        if op == 'trunc.w.s':
            x = get(a[1])
            regs[a[0]] = Val('(int)%s' % x.expr, 'int_in_f')
            continue
        if op == 'mfc1':
            x = get(a[1])
            if x.ty != 'int_in_f':
                raise Fail('mfc1 of float')
            regs[a[0]] = Val(x.expr, 'int')
            continue
        raise Fail('op ' + op)
    # result
    ret = None
    if 'v0' in regs:
        ret = regs['v0']
    elif 'f0' in regs:
        ret = regs['f0']
    return render(name, params, fparams, stmts, ret, globals_, gnodes)


def ctype(t):
    return t


def render(name, params, fparams, stmts, ret, globals_, gnodes):
    # collect struct nodes reachable from params / globals
    nodes = []

    def walk(n):
        if n in nodes:
            return
        nodes.append(n)
        for v in n.fields.values():
            if isinstance(v, Node):
                walk(v)
    pnodes = {}
    for idx, v in params.items():
        if v.node is not None:
            pnodes[idx] = v.node
            walk(v.node)
    for g in gnodes.values():
        walk(g)

    def sdef(n):
        out = []
        pos = 0
        for off in sorted(n.fields):
            t = n.fields[off]
            tn = ('%s*' % t.tname()) if isinstance(t, Node) else t
            size = 4 if isinstance(t, Node) else {'int': 4, 'float': 4, 'short': 2, 'unsigned short': 2, 'signed char': 1, 'unsigned char': 1}[t]
            if off < pos:
                raise Fail('overlap')
            if off > pos:
                out.append('char pad%X[0x%X];' % (pos, off - pos))
            out.append('%s f%X;' % (tn, off))
            pos = off + size
        return 'struct %s { %s };' % (n.tname(), ' '.join(out))
    decls = ''.join('struct %s;\n' % n.tname() for n in nodes)
    decls += ''.join(sdef(n) + '\n' for n in nodes)
    for g, ty in globals_.items():
        if g in gnodes:
            decls += X + '%s %s;\n' % (gnodes[g].tname(), g)
        elif ty is None:
            decls += X + 'char %s[];\n' % g
        else:
            decls += X + '%s %s;\n' % (ty, g)
    # parameters
    np = max(params) + 1 if params else 0
    plist = []
    for i in range(np):
        if i in pnodes:
            plist.append('%s* p%d' % (pnodes[i].tname(), i))
        else:
            plist.append('int p%d' % i)
    nf = max(fparams) + 1 if fparams else 0
    plist += ['float x%d' % i for i in range(nf)]
    if any(i % 2 for i in fparams):
        raise Fail('odd float param register')
    plist = [p for p in plist if not (p.startswith('float x') and int(p.split('x')[1]) % 2)]
    ps = ', '.join(plist) or 'void'
    body = ' '.join(stmts)
    variants = []
    if ret is None:
        variants.append(decls + X + 'void %s(%s){ %s }' % (name, ps, body))
    else:
        rts = ['float'] if ret.ty == 'float' else (['int', 'unsigned char', 'void*'] if ret.node is None else ['%s*' % ret.node.tname()])
        if ret.ty in ('unsigned char', 'unsigned short', 'short', 'signed char'):
            rts = [ret.ty, 'int']
        if ret.expr.startswith('(&'):
            rts = ['void*']
        for rt in rts:
            e = ret.expr if not (rt == 'void*' and ret.node is None and not ret.expr.startswith('(&')) else '(void*)%s' % ret.expr
            variants.append(decls + X + '%s %s(%s){ %s return %s; }' % (rt, name, ps, body, e))
    if any('sqrtf(' in v for v in variants):
        variants = [X + 'float sqrtf(float);\n' + v for v in variants]
    if any('__builtin_allegrex_abs_s' in v for v in variants):
        variants = [X + 'float __builtin_allegrex_abs_s(float);\n' + v for v in variants]
    return variants


def main():
    out = {}
    fails = {}
    maxi = int(sys.argv[2]) if len(sys.argv) > 2 else 32
    for n, sz, a in FUNCS:
        if not in_region(a) or n in DONE or sz // 4 > maxi:
            continue
        ls = [re.sub(r'\s+', ' ', l.split(' /*')[0]).strip().replace('$', '') for l in lines_of(n)]
        if any(re.match(r'(b|beq|bne|beqz|bnez|bgez|bgtz|blez|bltz|bc1t|bc1f|beql|bnel|beqzl|bnezl|jal|jalr|j)\b', l) for l in ls):
            continue
        try:
            v = translate(n, ls)
            if v:
                out[n] = v
        except Fail as e:
            fails[str(e).split(' ')[0]] = fails.get(str(e).split(' ')[0], 0) + 1
        except Exception as e:  # noqa: BLE001
            fails['crash:' + type(e).__name__] = fails.get('crash:' + type(e).__name__, 0) + 1
    with open(sys.argv[1], 'w') as fh:
        fh.write('CANDS = %r\n' % out)
    print(len(out), 'translated;', sorted(fails.items(), key=lambda x: -x[1])[:12])


if __name__ == '__main__':
    main()
