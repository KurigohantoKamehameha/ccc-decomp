#!/usr/bin/env python3
"""Tree translator: C drafts for small functions with forward branches and calls.

usage: translate2.py OUT_BATCH.py [MAX_INSNS]
Every path through the function is followed (forward branches only, no loops); a branch
becomes `if (cond) { taken path } fall-through path`, so each path ends in its own return,
as SNC often lays them out. Calls become C calls; their argument count is unknown, so
variants with 1-4 arguments are produced where it is ambiguous. Memory through pointers turns
into structs with offset-named fields (as in translate.py). Only exact matches are kept.
"""
import copy
import glob
import itertools
import os
import re
import struct as pystruct
import sys

sys.path.insert(0, 'tools')
from target import lines_of  # noqa: E402

# LM_REGION=cri drafts the CRI library (built with Sony psp-gcc) instead of the SNC game code.
REGIONS = {'game': [(0x08804000, 0x0896E000), (0x0899EFF8, 0x089A67AC)], 'cri': [(0x0896E000, 0x08987F38)], 'libc': [(0x08987F38, 0x089933E4)]}


# GCC code hoists argument set-up of cold calls (error reports) into branch delay slots, so a
# call may take fewer arguments than the registers assigned before it.
GCC = os.environ.get('LM_REGION') == 'cri'


def in_region(a):
    return any(lo <= a < hi for lo, hi in REGIONS[os.environ.get('LM_REGION', 'game')])

X = 'extern "C" '
TXT = open('asm/0.s').read()
FUNCS = [(n, int(sz, 16), int(a, 16)) for n, sz, a in re.findall(
    r'^nonmatching (\w+), (0x[0-9A-F]+)\n\nglabel \w+\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})', TXT, re.M)]
DONE = {os.path.basename(f)[:-4] for f in glob.glob('src/*.cpp')}
LT = {'lw': 'int', 'lh': 'short', 'lhu': 'unsigned short', 'lb': 'signed char', 'lbu': 'unsigned char', 'lwc1': 'float'}
ST = {'sw': 'int', 'sh': 'short', 'sb': 'unsigned char', 'swc1': 'float'}
ARGR = ['a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3']
SAVED = {'s0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 'fp', 'f20', 'f21', 'f22', 'f23', 'f24', 'f25', 'f26', 'f27', 'f28', 'f29', 'f30', 'f31'}
BR = {'beqz', 'bnez', 'bltz', 'bgez', 'blez', 'bgtz', 'beq', 'bne', 'beqzl', 'bnezl', 'beql', 'bnel', 'bltzl', 'bgezl', 'blezl', 'bgtzl', 'bc1t', 'bc1f', 'bc1tl', 'bc1fl', 'b'}


class Fail(Exception):
    pass


def num(s):
    s = s.strip()
    neg = s.startswith('-')
    t = s.lstrip('-')
    v = int(t, 16) if t.startswith('0x') else int(t)
    return -v if neg else v


class Node:
    def __init__(self, ctx, expr, kind):
        ctx['nid'] += 1
        self.id = ctx['nid']
        self.expr = expr
        self.kind = kind
        self.fields = {}
        self.sym = None

    def tname(self):
        return 'S%d' % self.id


class Val:
    def __init__(self, expr, ty='int', const=None, hi=None, sym=None):
        self.expr, self.ty, self.const, self.hi, self.sym = expr, ty, const, hi, sym
        self.node = None
        self.field = None
        self.callres = None
        self.scaled = None
        self.idx = None
        self.gload = None
        self.addrof = None


def parse_lines(name):
    ls = [re.sub(r'\s+', ' ', l.split(' /*')[0]).strip().replace('$', '') for l in lines_of(name)]
    # GCC (CRI) jumps inside a function with `j` to an alabel: turn those into `b offset`
    start = next((a for n, _, a in FUNCS if n == name), None)
    if start is not None:
        end = start + 4 * len(ls)
        for i, l in enumerate(ls):
            m = re.match(r'(b\w*|j) (.*?)func_([0-9A-F]{8})$', l)
            if m and start <= int(m.group(3), 16) < end:
                op = 'b' if m.group(1) == 'j' else m.group(1)
                ls[i] = '%s %s%x' % (op, m.group(2), int(m.group(3), 16) - start)
    return ls


class Ctx(dict):
    pass


def run(name, ls, nargs_choice, structured=False, swap=False, wl=False):
    ctx = Ctx(lines=ls, wl=wl, locals={}, swap=swap, structured=structured, gptr={}, nid=0, params={}, fparams={}, gnodes={}, globals={}, calls={}, temps=[], callidx=0, rettypes=set())

    def new_state():
        return {'regs': {}, 'set': set(), 'cmp': None}

    def get(st, r):
        if r == 'zero':
            return Val('0', const=0)
        if r in st['regs']:
            return st['regs'][r]
        if r in ARGR and r not in st.get('clobbered', set()):
            idx = ARGR.index(r)
            if idx not in ctx['params']:
                ctx['params'][idx] = Val('p%d' % idx)
            return ctx['params'][idx]
        if r in ('f12', 'f13', 'f14', 'f15') and r not in st.get('clobbered', set()):
            idx = int(r[1:]) - 12
            if idx not in ctx['fparams']:
                ctx['fparams'][idx] = Val('x%d' % idx, 'float')
            return ctx['fparams'][idx]
        raise Fail('read ' + r)

    def as_node(v):
        if v.node is None:
            if re.fullmatch(r'p\d', v.expr):
                v.node = Node(ctx, v.expr, 'param')
            elif v.sym:
                if v.sym not in ctx['gnodes']:
                    n = Node(ctx, '(&%s)' % v.sym, 'global')
                    n.sym = v.sym
                    ctx['gnodes'][v.sym] = n
                v.node = ctx['gnodes'][v.sym]
            elif v.field:
                parent, poff = v.field
                n = Node(ctx, v.expr, 'field')
                if isinstance(parent.fields.get(poff), Node):
                    n = parent.fields[poff]
                parent.fields[poff] = n
                v.node = n
            elif v.gload:
                if v.gload not in ctx['gptr']:
                    ctx['gptr'][v.gload] = Node(ctx, v.gload, 'gptr')
                v.node = ctx['gptr'][v.gload]
            elif getattr(v, 'lvinit', None) is not None:
                v.node = as_node(v.lvinit)
            elif v.callres is not None:
                n = Node(ctx, v.expr, 'ret')
                ctx['calls'][v.callres]['ret'] = n
                v.node = n
            else:
                raise Fail('ptr arith ' + v.expr[:60])
        return v.node

    def fexpr(node, off, base=None):
        if base is not None and getattr(base, 'lvinit', None) is not None:
            return '%s->f%X' % (base.expr, off)
        if node.kind == 'global':
            return '%s.f%X' % (node.sym, off)
        return '%s->f%X' % (node.expr, off)

    def exec1(st, l, out):
        op, _, rest = l.partition(' ')
        a = [x.strip() for x in rest.split(',')] if rest else []
        regs = st['regs']
        if op == 'nop':
            return
        if op == 'addiu' and a[0] == 'sp':
            return
        if op in ('sw', 'swc1', 'lw', 'lwc1', 'sh', 'sb', 'lh', 'lhu', 'lb', 'lbu') and a[1].endswith('(sp)'):
            r = a[0]
            if r == 'ra' or r in SAVED:
                return
            # a stack local: lNN at sp+NN
            k = num(a[1][:-4])
            ty = LT.get(op) or ST.get(op)
            if ctx['locals'].get(k, ty) != ty and {ctx['locals'][k], ty} not in ({'unsigned char', 'signed char'}, {'short', 'unsigned short'}):
                raise Fail('stack clash')
            ctx['locals'].setdefault(k, ty)
            if op in LT:
                regs[r] = Val('l%X' % k, LT[op])
            else:
                out.append('l%X = %s;' % (k, get(st, r).expr))
            return
        if (op == 'addiu' and a[1] == 'sp' and a[0] != 'sp') or (op in ('addu', 'or') and sorted(a[1:]) == ['sp', 'zero']):
            k = num(a[2]) if op == 'addiu' else 0
            ctx['locals'].setdefault(k, 'int')
            regs[a[0]] = Val('(&l%X)' % k, 'ptr')
            return
        m = re.fullmatch(r'(-?0x[0-9A-F]+|\d+|%lo\((\w+)\))\((\w+)\)', a[1]) if len(a) == 2 else None
        if op in LT or op in ST:
            if not m:
                raise Fail('addr')
            base = get(st, m.group(3))
            ty = LT.get(op) or ST.get(op)
            fnode = foff = None
            if base.idx is not None and not m.group(2):
                b, ie, scale = base.idx
                off = num(m.group(1))
                esz = {'int': 4, 'float': 4, 'short': 2, 'unsigned short': 2, 'signed char': 1, 'unsigned char': 1}[ty]
                if off < 0:
                    raise Fail('ptr scale')
                if esz != scale:
                    # array of structs with a power-of-two size: base[i].fOFF
                    if off + esz > scale:
                        raise Fail('ptr scale')
                    node = as_node(b)
                    if getattr(node, 'stride', scale) != scale:
                        raise Fail('stride clash')
                    node.stride = scale
                    old = node.fields.get(off)
                    if old is not None and old != ty and not isinstance(old, Node):
                        raise Fail('clash')
                    node.fields.setdefault(off, ty)
                    be = b.sym if b.sym else b.expr
                    fe = '%s[%s].f%X' % (be, ie, off)
                    if op in LT:
                        regs[a[0]] = Val(fe, LT[op])
                    else:
                        out.append('%s = %s;' % (fe, get(st, a[0]).expr))
                    return
                node = as_node(b)
                old = node.fields.get(off)
                if old is not None and old != ('arr', ty):
                    raise Fail('clash')
                node.fields[off] = ('arr', ty)
                fe = '%s[%s]' % (fexpr(node, off, b), ie)
                if op in LT:
                    regs[a[0]] = Val(fe, LT[op])
                else:
                    out.append('%s = %s;' % (fe, get(st, a[0]).expr))
                return
            if m.group(2):
                sym = m.group(2)
                if base.hi != sym:
                    raise Fail('lo')
                ctx['globals'].setdefault(sym, ty)
                fe = sym
            else:
                off = num(m.group(1))
                if off < 0:
                    raise Fail('negative')
                node = as_node(base)
                old = node.fields.get(off)
                if old is not None and not isinstance(old, Node) and old != ty:
                    if {old, ty} not in ({'short', 'unsigned short'}, {'unsigned char', 'signed char'}, {'int', 'unsigned int'}):
                        raise Fail('clash')
                if old is None:
                    node.fields[off] = ty
                fe = fexpr(node, off, base)
                fnode, foff = node, off
            if op in LT:
                v = Val(fe, LT[op])
                v.field = (fnode, foff) if fnode else None
                if m.group(2) and op == 'lw':
                    v.gload = m.group(2)
                regs[a[0]] = v
            else:
                src = get(st, a[0])
                if src.node is not None and fnode is not None:
                    fnode.fields[foff] = src.node
                out.append('%s = %s;' % (fe, src.expr))
            return
        if op == 'lui':
            mm = re.fullmatch(r'%hi\((\w+)\)', a[1])
            if mm:
                regs[a[0]] = Val('0', hi=mm.group(1))
            else:
                mm = re.fullmatch(r'\((0x[0-9A-F]+) >> 16\)', a[1])
                c = (num(mm.group(1)) & 0xFFFF0000) if mm else ((num(a[1]) << 16) & 0xFFFFFFFF)
                regs[a[0]] = Val('0x%X' % c, const=c)
            return
        if op == 'addiu':
            s = get(st, a[1])
            mm = re.fullmatch(r'%lo\((\w+)\)', a[2])
            if mm:
                if s.hi != mm.group(1):
                    raise Fail('lo')
                ctx['globals'].setdefault(mm.group(1), None)
                regs[a[0]] = Val('(&%s)' % mm.group(1), 'ptr', sym=mm.group(1))
                return
            k = num(a[2])
            if s.const is not None:
                c = (s.const + k) & 0xFFFFFFFF
                regs[a[0]] = Val('%d' % (c - (1 << 32) if c & 0x80000000 else c), const=c)
            elif s.sym:
                raise Fail('global+off')
            else:
                ptrish = bool(re.fullmatch(r'p\d', s.expr) or s.field or s.gload or s.callres is not None or s.node is not None)
                if ptrish and k >= 0 and not (GCC and ctx['swap']):   # (GCC swap runs: plain int arithmetic)
                    v = Val('((char*)%s + %d)' % (s.expr, k), 'ptr')
                    v.addrof = (s, k)
                    regs[a[0]] = v
                else:
                    regs[a[0]] = Val('(%s + %d)' % (s.expr, k) if k >= 0 else '(%s - %d)' % (s.expr, -k))
            return
        if op in ('ori', 'andi', 'xori', 'slti', 'sltiu'):
            s = get(st, a[1])
            k = num(a[2]) if not a[2].startswith('(') else num(re.search(r'0x[0-9A-F]+', a[2]).group(0)) & 0xFFFF
            if op == 'ori' and s.const is not None:
                regs[a[0]] = Val('0x%X' % (s.const | k), const=s.const | k)
                return
            e = {'ori': '(%s | 0x%X)', 'andi': '(%s & 0x%X)', 'xori': '(%s ^ 0x%X)', 'slti': '(%s < %d)', 'sltiu': '((unsigned int)%s < %d)'}[op] % (s.expr, k)
            regs[a[0]] = Val(e)
            return
        if op in ('addu', 'subu', 'and', 'or', 'xor', 'nor', 'slt', 'sltu', 'sllv', 'srlv', 'srav'):
            if op in ('or', 'addu') and a[2] == 'zero':   # move (SNC: or, GCC: addu)
                regs[a[0]] = get(st, a[1])
                return
            if op in ('or', 'addu') and a[1] == 'zero':
                regs[a[0]] = get(st, a[2])
                return
            x, y = get(st, a[1]), get(st, a[2])
            if op == 'addu':
                for b, i_ in ((x, y), (y, x)):
                    if i_.scaled and (re.fullmatch(r'p\d', b.expr) or b.field or b.gload or b.callres is not None or b.node is not None or b.sym):
                        v = Val('IDX')
                        v.idx = (b, i_.scaled[0].expr, i_.scaled[1])
                        regs[a[0]] = v
                        return
            e = {'addu': '(%s + %s)', 'subu': '(%s - %s)', 'and': '(%s & %s)', 'or': '(%s | %s)', 'xor': '(%s ^ %s)',
                 'nor': '~(%s | %s)', 'slt': '(%s < %s)', 'sltu': '((unsigned int)%s < (unsigned int)%s)',
                 'sllv': '(%s << %s)', 'srlv': '((unsigned int)%s >> %s)', 'srav': '(%s >> %s)'}[op] % (x.expr, y.expr)
            if op == 'addu' and ctx['swap']:
                e = '(%s + %s)' % (y.expr, x.expr)
            if op == 'subu' and a[1] == 'zero':
                e = '(-%s)' % y.expr
            if op == 'sltu' and a[1] == 'zero':
                e = '(%s != 0)' % y.expr
            regs[a[0]] = Val(e)
            return
        if op in ('sll', 'srl', 'sra'):
            s = get(st, a[1])
            k = num(a[2])
            v = Val({'sll': '(%s << %d)', 'srl': '((unsigned int)%s >> %d)', 'sra': '(%s >> %d)'}[op] % (s.expr, k))
            if op == 'sll':
                v.scaled = (s, 1 << k)
            regs[a[0]] = v
            return
        if op in ('movz', 'movn'):                # rd = (rt ==/!= 0) ? rs : rd
            s, c_ = get(st, a[1]), get(st, a[2])
            try:
                old_ = get(st, a[0]).expr
            except Fail:
                raise Fail('movz old')
            regs[a[0]] = Val('((%s %s 0) ? %s : %s)' % (c_.expr, '==' if op == 'movz' else '!=', s.expr, old_))
            return
        if op in ('max', 'min'):
            x, y = get(st, a[1]), get(st, a[2])
            regs[a[0]] = Val('((%s %s %s) ? %s : %s)' % (x.expr, '>' if op == 'max' else '<', y.expr, x.expr, y.expr))
            return
        if op in ('seb', 'seh'):
            x = get(st, a[1])
            regs[a[0]] = Val('(%s)%s' % ('signed char' if op == 'seb' else 'short', x.expr))
            return
        if op == 'ext':
            x = get(st, a[1])
            pos, size = num(a[2]), num(a[3])
            regs[a[0]] = Val('(((unsigned int)%s >> %d) & 0x%X)' % (x.expr, pos, (1 << size) - 1))
            return
        if op == 'ins':
            x = get(st, a[1])
            try:
                old_ = get(st, a[0]).expr
            except Fail:
                raise Fail('ins old')
            pos, size = num(a[2]), num(a[3])
            m_ = ((1 << size) - 1) << pos
            regs[a[0]] = Val('((%s & 0x%X) | ((%s & 0x%X) << %d))' % (old_, (~m_) & 0xFFFFFFFF, x.expr, (1 << size) - 1, pos))
            return
        if op in ('mult', 'multu', 'div', 'divu'):
            x, y = get(st, a[-2]), get(st, a[-1])
            u = '(unsigned int)' if op.endswith('u') else ''
            if op.startswith('mult'):
                st['lo'] = Val('(%s%s * %s%s)' % (u, x.expr, u, y.expr))
            else:
                st['lo'] = Val('(%s%s / %s%s)' % (u, x.expr, u, y.expr))
                st['hi'] = Val('(%s%s %% %s%s)' % (u, x.expr, u, y.expr))
            return
        if op in ('mflo', 'mfhi'):
            v = st.get('lo' if op == 'mflo' else 'hi')
            if v is None:
                raise Fail('mf')
            regs[a[0]] = v
            return
        if op == 'break':
            return
        if op in ('negu', 'not'):
            s = get(st, a[1])
            regs[a[0]] = Val(('(-%s)' if op == 'negu' else '(~%s)') % s.expr)
            return
        if op == 'mtc1':
            s = get(st, a[0])
            if s.const is not None:
                regs[a[1]] = Val(repr(pystruct.unpack('<f', pystruct.pack('<I', s.const))[0]) + 'f', 'float')
                return
            raise Fail('mtc1')
        if op in ('add.s', 'sub.s', 'mul.s', 'div.s'):
            x, y = get(st, a[1]), get(st, a[2])
            regs[a[0]] = Val('(%s %s %s)' % (x.expr, {'add.s': '+', 'sub.s': '-', 'mul.s': '*', 'div.s': '/'}[op], y.expr), 'float')
            return
        if op in ('neg.s', 'mov.s'):
            x = get(st, a[1])
            regs[a[0]] = Val(('(-%s)' if op == 'neg.s' else '%s') % x.expr, 'float')
            return
        if op in ('c.lt.s', 'c.le.s', 'c.eq.s'):
            x, y = get(st, a[0]), get(st, a[1])
            st['cmp'] = '(%s %s %s)' % (x.expr, {'c.lt.s': '<', 'c.le.s': '<=', 'c.eq.s': '=='}[op], y.expr)
            return
        raise Fail('op ' + op)

    def call(st, target, out):
        i = ctx['callidx']
        ctx['callidx'] += 1
        n = nargs_choice[i] if i < len(nargs_choice) else None
        assigned = [k for k, r in enumerate(ARGR) if r in st['regs']]
        lo = (max(assigned) + 1) if assigned else 0
        if n is None:
            n = lo
        if n < lo and not GCC:
            raise Fail('nargs')
        try:
            args = [get(st, ARGR[k]) for k in range(n)]
        except Fail:
            raise Fail('nargs')
        fargs = []
        for fr in ('f12', 'f14'):
            if fr in st['regs']:
                fargs.append(st['regs'][fr])
        ctx['calls'][i] = {'name': target, 'args': args, 'fargs': fargs, 'ret': None, 'used': False}
        expr = '%s(%s)' % (target, ', '.join([x.expr for x in args] + [x.expr for x in fargs]))
        tmp = 'r%d' % i
        ctx['temps'].append((tmp, i))
        out.append(('CALL', i, expr))
        # clobber
        for r in list(st['regs']):
            if r not in SAVED:
                del st['regs'][r]
        st['clobbered'] = set(ARGR) | {'f12', 'f13', 'f14', 'f15'}
        v = Val(tmp)
        v.callres = i
        st['regs']['v0'] = v
        fv = Val(tmp, 'float')
        fv.callres = i
        st['regs']['f0'] = fv

    def cp(st):
        return {'regs': dict(st['regs']), 'set': set(st['set']), 'cmp': st['cmp'], 'clobbered': set(st.get('clobbered', set())),
                'lo': st.get('lo'), 'hi': st.get('hi')}

    def merge(a, b):
        m = cp(a)
        m['regs'] = {r: v for r, v in a['regs'].items() if r in b['regs'] and b['regs'][r].expr == v.expr}
        m['clobbered'] = a.get('clobbered', set()) | b.get('clobbered', set())
        # a register that differs between the two paths has no single value: never read it as a param
        m['clobbered'] |= {r for r in set(a['regs']) | set(b['regs']) if r not in m['regs']}
        return m

    def cond_of(st, op, a, base):
        if base in ('bc1t', 'bc1f'):
            if not st['cmp']:
                raise Fail('fcmp')
            return st['cmp'] if base == 'bc1t' else '!%s' % st['cmp']
        x = get(st, a[0])
        if base in ('beq', 'bne'):
            y = get(st, a[1])
            return '(%s %s %s)' % (x.expr, '==' if base == 'beq' else '!=', y.expr)
        return {'beqz': '(%s == 0)', 'bnez': '(%s != 0)', 'bltz': '(%s < 0)', 'bgez': '(%s >= 0)',
                'blez': '(%s <= 0)', 'bgtz': '(%s > 0)'}[base] % x.expr

    def loop_end(h):
        """Index of the last conditional branch back to h (a do-while loop), or None."""
        e = None
        for i in range(h + 1, len(ls) - 1):
            op, _, rest = ls[i].partition(' ')
            if op in BR and op != 'b' and rest and re.fullmatch(r'-?[0-9a-f]+', rest.split(',')[-1].strip()):
                if int(rest.split(',')[-1].strip(), 16) // 4 == h and not any(x == 'jr ra' for x in ls[h:i]):
                    e = i
        return e

    def do_loop(h, e, st, depth, top=False):
        """do { body } while (cond): registers carried around the loop become variables lvN."""
        body_ls = ls[h:e + 2]
        written, read_first = set(), set()
        calls = False
        for l in body_ls:
            op, _, rest = l.partition(' ')
            args = [x.strip() for x in rest.split(',')] if rest else []
            if op in ('jal', 'jalr'):
                calls = True
            dst = None
            if args and op not in ST and op not in BR and op not in ('jal', 'jalr', 'jr', 'nop', 'j', 'sw', 'sh', 'sb', 'swc1', 'mtc1'):
                dst = args[0]
            if op == 'mtc1':
                dst = args[1]
            srcs = ', '.join(args[1:]) if dst is not None and dst == (args[0] if args else None) else ', '.join(a_ for a_ in args if a_ != dst)
            regs_in = set(re.findall(r'\b(?:[vatsk][0-9]|fp|f\d+)\b', srcs))
            for r in regs_in:
                if r not in written:
                    read_first.add(r)
            if dst:
                written.add(dst)
        if calls:
            written |= {'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7', 't8', 't9'}
        # registers written in the loop and read after it (before being rewritten) are loop outputs
        live_after = set()
        killed = set()
        for l in ls[e + 2:]:
            op_, _, rest_ = l.partition(' ')
            args_ = [x.strip() for x in rest_.split(',')] if rest_ else []
            dst_ = args_[0] if args_ and op_ not in ST and op_ not in BR and op_ not in ('jal', 'jalr', 'jr', 'nop', 'j') else None
            srcs_ = ', '.join(args_[1:]) if dst_ else rest_
            for r in set(re.findall(r'\b(?:[vatsk][0-9]|fp)\b', srcs_)) - killed:
                live_after.add(r)
            if dst_:
                killed.add(dst_)
            if l == 'jr ra':
                break
        outs_ = (written & live_after) - read_first - ({'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7', 't8', 't9'} if calls else set())
        out = []
        st = cp(st)
        lvs = []
        for r in sorted(written & read_first) + sorted(outs_):
            if r not in read_first and r not in st['regs']:
                name = 'lv%d' % ctx.get('nlv', 0)
                ctx['nlv'] = ctx.get('nlv', 0) + 1
                v = Val(name, 'int')
                out.append(('LVDECL0', name, v))
                lvs.append((r, name, v))
                continue
            init = get(st, r)
            name = 'lv%d' % ctx['nlv'] if 'nlv' in ctx else 'lv0'
            ctx['nlv'] = ctx.get('nlv', 0) + 1
            v = Val(name, init.ty)
            v.lvinit = init
            out.append(('LVDECL', name, v, init))
            st['regs'][r] = v
            lvs.append((r, name, v))
        ctx['inloop'].add(h)
        ctx.setdefault('loopstack', []).append({'exit': e + 2, 'lvs': lvs})
        try:
            body, st_end = walk(h, st, depth + 1, end=e)
        finally:
            ctx['loopstack'].pop()
            ctx['inloop'].discard(h)   # other paths reaching this loop must see it again
        op, _, rest = ls[e].partition(' ')
        a = [x.strip() for x in rest.split(',')]
        likely = op in ('beql', 'bnel', 'beqzl', 'bnezl', 'bltzl', 'bgezl', 'blezl', 'bgtzl', 'bc1fl', 'bc1tl')
        base = op[:-1] if likely else op
        cond = cond_of(st_end, op, a, base)
        if likely:
            # the delay slot only runs when the loop continues: it belongs to the next iteration
            st_cont = cp(st_end)
            extra = []
            exec1(st_cont, ls[e + 1], extra)
            if extra:
                raise Fail('likely loop store')
        else:
            exec1(st_end, ls[e + 1], body)
            st_cont = st_end
        done_ = []
        for r, name, v in lvs:
            nv = st_cont['regs'].get(r)
            if nv is None:
                raise Fail('loop var lost')
            ex = nv.expr
            for pe, pn in done_:          # sequential assignment: reuse variables already updated
                ex = ex.replace(pe, pn)
            if ex != name:
                nv2 = Val(ex, nv.ty)
                nv2.node = nv.node
                body.append(('LVSET', name, v, nv2))
                cond = cond.replace(nv.expr, name)
                done_.append((nv.expr, name))
        out.append(('WLOOP' if top else 'LOOP', cond, body))
        after = cp(st_end)
        for r in list(after['regs']):
            if r in written:
                del after['regs'][r]
        for r, name, v in lvs:
            after['regs'][r] = v
        return out, after

    def walk(pc, st, depth, end=None):
        """Returns (items, state at end) when end is reached, else (items, None) ending in RET."""
        if depth > 14:
            raise Fail('deep')
        out = []
        while True:
            if end is not None and pc == end:
                return out, st
            if pc >= len(ls) or (end is not None and pc > end):
                raise Fail('fell off')
            e = loop_end(pc)
            if e is not None and pc not in ctx.setdefault('inloop', set()):
                items, st = do_loop(pc, e, st, depth)
                out.extend(items)
                pc = e + 2
                continue
            l = ls[pc]
            op, _, rest = l.partition(' ')
            a = [x.strip() for x in rest.split(',')] if rest else []
            if op == 'jr' and a == ['ra']:
                if end is not None:
                    raise Fail('ret in region')
                exec1(st, ls[pc + 1], out)
                out.append(('RET', st['regs'].get('v0'), st['regs'].get('f0')))
                return out, None
            if op == 'jal':
                exec1(st, ls[pc + 1], out)
                call(st, a[0], out)
                pc += 2
                continue
            if op == 'jalr':                     # call through a function pointer
                fv = get(st, a[-1])
                exec1(st, ls[pc + 1], out)
                call(st, '@' + fv.expr, out)
                pc += 2
                continue
            if op in BR:
                tgt = int(a[-1], 16) // 4
                if ctx['wl'] and op != 'b' and tgt > pc and not op.endswith('l') and (pc + 2) not in ctx.setdefault('inloop', set()):
                    e2 = loop_end(pc + 2)
                    if e2 is not None and tgt == e2 + 2:
                        exec1(st, ls[pc + 1], out)
                        items, st = do_loop(pc + 2, e2, st, depth, top=True)
                        out.extend(items)
                        pc = e2 + 2
                        continue
                if tgt <= pc and op == 'b' and end is None and not ctx['structured']:
                    # GCC jumps back to a shared tail (epilogue / join): follow it, bounded
                    ctx['back'] = ctx.get('back', 0) + 1
                    if ctx['back'] > 64:
                        raise Fail('loop')
                    exec1(st, ls[pc + 1], out)
                    pc = tgt
                    continue
                if tgt <= pc and (ctx['structured'] or end is not None or loop_end(tgt) is not None):
                    raise Fail('loop')
                # (unstructured: a conditional branch back to a shared tail is just another path)
                likely = op in ('bnel', 'beql') or (op.endswith('l') and op != 'b')
                base = op[:-1] if likely else op
                if op == 'b':
                    if end is not None and tgt > end:
                        raise Fail('b out of region')
                    exec1(st, ls[pc + 1], out)
                    pc = tgt
                    continue
                cond = cond_of(st, op, a, base)
                lp = ctx.get('loopstack')
                if lp and end is not None and tgt == lp[-1]['exit'] and not likely:
                    # leaving the loop from inside: break (loop variables updated first)
                    exec1(st, ls[pc + 1], out)
                    brk = []
                    for r, name, v in lp[-1]['lvs']:
                        nv = st['regs'].get(r)
                        if nv is not None and nv.expr != name:
                            brk.append(('LVSET', name, v, nv))
                    brk.append('break;')
                    out.append(('IF', cond, brk))
                    pc += 2
                    continue
                if ctx['structured'] and (end is None or tgt <= end):
                    try:
                        st_t = cp(st)
                        pre = []
                        if likely:
                            exec1(st_t, ls[pc + 1], pre)
                            st_f = cp(st)
                        else:
                            exec1(st, ls[pc + 1], out)
                            st_t = cp(st)
                            st_f = cp(st)
                        # then-region: fall-through up to tgt; may end with `b J` (if/else)
                        k = tgt - 2
                        if k > pc + 1 and ls[k].split(' ')[0] == 'b' and int(ls[k].split(',')[-1].split()[-1], 16) // 4 > tgt:
                            J = int(ls[k].split(',')[-1].split()[-1], 16) // 4
                            if end is not None and J > end:
                                raise Fail('else out')
                            o_f, s_f = walk(pc + 2, st_f, depth + 1, k)
                            exec1(s_f, ls[k + 1], o_f)
                            o_t, s_t = walk(tgt, st_t, depth + 1, J)
                            if pre:
                                raise Fail('likely else')
                            out.append(('IFE', cond, o_t, o_f))
                            st = merge(s_t, s_f)
                            pc = J
                            continue
                        o_f, s_f = walk(pc + 2, st_f, depth + 1, tgt)
                        if pre:
                            out.append(('IFE', cond, pre, o_f))
                            st = merge(st_t, s_f)
                        else:
                            out.append(('IFN', cond, o_f))
                            st = merge(st_t, s_f)
                        pc = tgt
                        continue
                    except Fail:
                        if end is not None:
                            raise
                        ctx['structured'] = False
                        raise Fail('restructure')
                if end is not None:
                    raise Fail('branch out')
                if likely:
                    st2 = cp(st)
                    o2 = []
                    exec1(st2, ls[pc + 1], o2)
                    taken = o2 + walk(tgt, st2, depth + 1)[0]
                    rest_ = walk(pc + 2, st, depth + 1)[0]
                else:
                    exec1(st, ls[pc + 1], out)
                    st2 = cp(st)
                    taken = walk(tgt, st2, depth + 1)[0]
                    rest_ = walk(pc + 2, st, depth + 1)[0]
                out.append(('IF', cond, taken))
                out.extend(rest_)
                return out, None
            if op == 'j':
                raise Fail('jump')
            exec1(st, l, out)
            pc += 1

    tree = walk(0, new_state(), 0)[0]
    return ctx, tree


def render(name, ctx, tree, rettype, inv=0, rv=0):
    nodes = []

    def walkn(n):
        if n in nodes:
            return
        nodes.append(n)
        for v in list(n.fields.values()):
            if isinstance(v, Node):
                walkn(v)
    for v in ctx['params'].values():
        if v.node:
            walkn(v.node)
    for g in ctx['gnodes'].values():
        walkn(g)
    for g in ctx['gptr'].values():
        walkn(g)
    for c in ctx['calls'].values():
        if c['ret']:
            walkn(c['ret'])
        for x in c['args']:
            if x.node:
                walkn(x.node)

    def sz(t):
        if isinstance(t, tuple):
            return {'int': 4, 'float': 4, 'short': 2, 'unsigned short': 2, 'signed char': 1, 'unsigned char': 1}[t[1]]
        return 4 if isinstance(t, Node) else {'int': 4, 'float': 4, 'short': 2, 'unsigned short': 2, 'signed char': 1, 'unsigned char': 1}[t]

    def sdef(n):
        o, pos = [], 0
        for off in sorted(n.fields):
            t = n.fields[off]
            if off < pos:
                raise Fail('overlap')
            if off > pos:
                o.append('char pad%X[0x%X];' % (pos, off - pos))
            if isinstance(t, tuple):
                nxt = [k for k in sorted(n.fields) if k > off]
                cnt = max(1, (nxt[0] - off) // sz(t)) if nxt else 1
                o.append('%s f%X[%d];' % (t[1], off, cnt))
                pos = off + cnt * sz(t)
                continue
            o.append('%s f%X;' % (('%s*' % t.tname()) if isinstance(t, Node) else t, off))
            pos = off + sz(t)
        stride = getattr(n, 'stride', None)
        if stride:
            if pos > stride:
                raise Fail('stride overflow')
            if pos < stride:
                o.append('char pad%X[0x%X];' % (pos, stride - pos))
        return 'struct %s { %s };' % (n.tname(), ' '.join(o))
    decl = ''.join('struct %s;\n' % n.tname() for n in nodes) + ''.join(sdef(n) + '\n' for n in nodes)
    # a global read back right after being stored is volatile (the compiler would reuse the value)
    vol, stored = set(), set()
    for l_ in ctx.get('lines', []):
        mm = re.match(r'(sw|sh|sb|lw|lh|lhu|lb|lbu) \w+, %lo\((\w+)\)', l_)
        if mm:
            if mm.group(1).startswith('s'):
                stored.add(mm.group(2))
            elif mm.group(2) in stored:
                vol.add(mm.group(2))
    for g, ty in ctx['globals'].items():
        if g in ctx['gptr']:
            decl += X + '%s* %s;\n' % (ctx['gptr'][g].tname(), g)
        elif g in ctx['gnodes']:
            decl += X + '%s %s%s;\n' % (ctx['gnodes'][g].tname(), g, '[]' if getattr(ctx['gnodes'][g], 'stride', None) else '')
        else:
            decl += X + '%s%s %s;\n' % ('volatile ' if g in vol else '', ty or 'char', g + ('[]' if ty is None else ''))
    proto = {}
    ptypes = {}
    callexpr = {}

    def atype(x):
        return ('%s*' % x.node.tname()) if x.node else ('float' if x.ty == 'float' else ('void*' if x.ty == 'ptr' else 'int'))
    for i in sorted(ctx['calls']):
        c = ctx['calls'][i]
        at = [atype(x) for x in c['args']] + ['float' for _ in c['fargs']]
        rt = ('%s*' % c['ret'].tname()) if c['ret'] else c.get('rt', 'int')
        if c['name'].startswith('@'):
            callexpr[i] = '((%s (*)(%s))(%s))(%s)' % (rt, ', '.join(at) or 'void', c['name'][1:],
                                                     ', '.join(x.expr for x in list(c['args']) + list(c['fargs'])))
            continue
        if c['name'] not in proto:
            proto[c['name']] = '%s %s(%s);' % (rt, c['name'], ', '.join(at))
            ptypes[c['name']] = at
        elif len(ptypes[c['name']]) != len(at):
            raise Fail('proto clash')
        want = ptypes[c['name']]
        es = []
        for x, t, w in zip(list(c['args']) + list(c['fargs']), at, want):
            es.append(x.expr if t == w else '(%s)%s' % (w, x.expr))
        callexpr[i] = '%s(%s)' % (c['name'], ', '.join(es))
    decl += ''.join(X + p + '\n' for p in proto.values())

    def ptype(i):
        v = ctx['params'][i] if i in ctx['params'] else None
        if v is not None and v.node:
            return '%s* p%d' % (v.node.tname(), i)
        return 'int p%d' % i
    np = max(ctx['params']) + 1 if ctx['params'] else 0
    plist = [ptype(i) for i in range(np)]
    if ctx['fparams']:
        if any(i % 2 for i in ctx['fparams']):
            raise Fail('fparam')
        plist += ['float x%d' % i for i in range(0, max(ctx['fparams']) + 1, 2)]
    used = set()

    def scan(t):
        for it in t:
            if it[0] == 'RET':
                if rettype != 'void':
                    v = it[2] if rettype == 'float' else it[1]
                    if v is None:
                        raise Fail('no retval')
                    for m in re.findall(r'\br(\d+)\b', v.expr):
                        used.add(int(m))
            elif it[0] == 'IF':
                for m in re.findall(r'\br(\d+)\b', it[1]):
                    used.add(int(m))
                scan(it[2])
            elif it[0] in ('IFN', 'IFE'):
                for m in re.findall(r'\br(\d+)\b', it[1]):
                    used.add(int(m))
                for sub in it[2:]:
                    scan(sub)
            elif isinstance(it, str):
                for m in re.findall(r'\br(\d+)\b', it):
                    used.add(int(m))
            elif it[0] == 'CALL':
                for m in re.findall(r'\br(\d+)\b', it[2]):
                    used.add(int(m))
            elif it[0] in ('LVDECL', 'LVSET'):
                for m in re.findall(r'\br(\d+)\b', it[3].expr):
                    used.add(int(m))
            elif it[0] in ('LOOP', 'WLOOP'):
                for m in re.findall(r'\br(\d+)\b', it[1]):
                    used.add(int(m))
                scan(it[2])
    scan(tree)

    def ctype_of_call(i):
        c = ctx['calls'][i]
        return ('%s*' % c['ret'].tname()) if c['ret'] else c.get('rt', 'int')

    ifc = [0]

    def lvtype(v):
        if v.node is not None:
            return '%s*' % v.node.tname()
        return {'float': 'float', 'ptr': 'char*'}.get(v.ty, 'int')

    def cast_to(v, x):
        t_ = lvtype(v)
        if t_.endswith('*') and not (x.node is not None and x.node is v.node and not x.expr.startswith('((char*)')):
            return '(%s)%s' % (t_, x.expr)
        return x.expr

    def emit(t):
        o = []
        for j, it in enumerate(t):
            if not isinstance(it, str) and it[0] == 'IF':
                k = ifc[0]
                ifc[0] += 1
                if inv >> k & 1:
                    o.append('if (!%s) { %s } %s' % (it[1], emit(t[j + 1:]), emit(it[2])))
                    break
            if isinstance(it, str):
                o.append(it)
            elif it[0] == 'CALL':
                if it[1] in used:
                    o.append('%s r%d = %s;' % (ctype_of_call(it[1]), it[1], callexpr[it[1]]))
                else:
                    o.append('%s;' % callexpr[it[1]])
            elif it[0] == 'IF':
                o.append('if %s { %s }' % (it[1], emit(it[2])))
            elif it[0] == 'LVDECL':
                o.append('%s %s = %s;' % (lvtype(it[2]), it[1], cast_to(it[2], it[3])))
            elif it[0] == 'LVSET':
                o.append('%s = %s;' % (it[1], cast_to(it[2], it[3])))
            elif it[0] == 'LVDECL0':
                o.append('%s %s;' % (lvtype(it[2]), it[1]))
            elif it[0] == 'LOOP':
                o.append('do { %s } while %s;' % (emit(it[2]), it[1]))
            elif it[0] == 'WLOOP':
                o.append('while %s { %s }' % (it[1], emit(it[2])))
            elif it[0] == 'IFN':
                o.append('if (!%s) { %s }' % (it[1], emit(it[2])))
            elif it[0] == 'IFE':
                o.append('if %s { %s } else { %s }' % (it[1], emit(it[2]), emit(it[3])))
            elif it[0] == 'RET':
                if rettype == 'void':
                    o.append('return;')
                else:
                    v = it[2] if rettype == 'float' else it[1]
                    e = v.expr
                    if rettype.endswith('*') and v.node is None and not e.startswith('(&') and not re.fullmatch(r'r\d+', e):
                        e = '(%s)%s' % (rettype, e) if e != '0' else '0'
                    o.append('return %s;' % e)
        return ' '.join(o)
    def retval(it):
        v = it[2] if rettype == 'float' else it[1]
        if v is None:
            raise Fail('no retval')
        return v.expr

    def emit_rv(t, skip):
        # tree with every return turned into an assignment to `ret`
        o = []
        for j, it in enumerate(t):
            if isinstance(it, str):
                o.append(it)
            elif it[0] == 'CALL':
                o.append(('%s r%d = %s;' % (ctype_of_call(it[1]), it[1], callexpr[it[1]])) if it[1] in used else '%s;' % callexpr[it[1]])
            elif it[0] == 'IF':
                a_ = emit_rv(it[2], skip)
                b_ = emit_rv(t[j + 1:], skip)
                if a_ and b_:
                    o.append('if %s { %s } else { %s }' % (it[1], a_, b_))
                elif a_:
                    o.append('if %s { %s }' % (it[1], a_))
                elif b_:
                    o.append('if (!%s) { %s }' % (it[1], b_))
                return ' '.join(o)
            elif it[0] in ('IFN', 'IFE', 'LOOP', 'WLOOP', 'LVDECL', 'LVSET', 'LVDECL0'):
                raise Fail('rv structured')
            elif it[0] == 'RET':
                e = retval(it)
                if e != skip:
                    o.append('ret = %s;' % e)
        return ' '.join(o)

    def first_const(t):
        for it in t:
            if not isinstance(it, str) and it[0] == 'RET':
                e = retval(it)
                return e if re.fullmatch(r'-?(0x[0-9A-F]+|\d+)', e) else None
            if not isinstance(it, str) and it[0] == 'IF':
                r_ = first_const(it[2])
                if r_ is not None:
                    return r_
        return None
    if rv:
        if rettype == 'void':
            raise Fail('rv void')
        if rv == 1:
            body = '%s ret; %s return ret;' % (rettype, emit_rv(tree, None))
        else:
            k = first_const(tree)
            if k is None:
                raise Fail('rv const')
            body = ''.join('%s l%X; ' % (ty, k2) for k2, ty in sorted(ctx['locals'].items())) + '%s ret = %s; %s return ret;' % (rettype, k, emit_rv(tree, k))
        return decl + X + '%s %s(%s){ %s }' % (rettype, name, ', '.join(plist) or 'void', body)
    body = ''.join('%s l%X; ' % (ty, k) for k, ty in sorted(ctx['locals'].items())) + emit(tree)
    return decl + X + '%s %s(%s){ %s }' % (rettype, name, ', '.join(plist) or 'void', body)


def drafts(name, ls):
    ncalls = sum(1 for l in ls if l.startswith('jal ') or l.startswith('jalr '))
    if ncalls > (16 if GCC else 8):
        raise Fail('many calls')
    outs = []
    seen = set()
    choices = (list(itertools.product(*[([0] if GCC else []) + [None, 1, 2, 3, 4]] * ncalls)) if ncalls <= 3 else [tuple([None] * ncalls)]) if ncalls else [()]
    nifs = sum(1 for l in ls if l.split(' ')[0] in BR and l.split(' ')[0] != 'b')
    masks = [0, (1 << nifs) - 1] + [1 << k for k in range(min(nifs, 3))] if nifs else [0]
    masks = list(dict.fromkeys(masks))
    runs = []
    for ch in choices[:(150 if GCC else 40)]:
        for structured, swap, wl in ((True, False, False), (False, False, False), (True, True, False), (False, True, False),
                                     (True, False, True), (False, False, True)):
            if wl and not any(l.split(' ')[0] in BR and l.split(',')[-1].strip().lstrip('-').isalnum() and
                              re.fullmatch(r'-?[0-9a-f]+', l.split(',')[-1].strip()) and
                              int(l.split(',')[-1].strip(), 16) // 4 <= i for i, l in enumerate(ls)):
                continue
            if swap and not GCC and not any(l.startswith('addu ') for l in ls):
                continue
            try:
                runs.append((ch, run(name, ls, ch, structured, swap, wl)))
            except Fail as e:
                if str(e) in ('nargs', 'restructure') or structured:
                    continue
                raise
    for ch, (ctx, tree) in runs:
        for inv in masks + ['rv1', 'rv2']:
            for rt in ('int', 'void', 'unsigned char', 'float', 'void*'):
                try:
                    src = render(name, ctx, tree, rt, inv) if not isinstance(inv, str) else render(name, ctx, tree, rt, 0, int(inv[2]))
                except Fail:
                    continue
                if src not in seen:
                    seen.add(src)
                    outs.append((inv, src))
    if os.environ.get('INV_ONLY'):
        outs = [o for o in outs if o[0]]
    if os.environ.get('RV_ONLY'):
        outs = [o for o in outs if isinstance(o[0], str)]
    outs.sort(key=lambda x: 2 if isinstance(x[0], str) else (bin(x[0]).count('1') and 1))
    return [s for _, s in outs][:(int(os.environ.get('CAP', 40)) if GCC else 10)]


def main():
    out, fails = {}, {}
    maxi = int(sys.argv[2]) if len(sys.argv) > 2 else 32
    for n, sz, a in FUNCS:
        if not in_region(a) or n in DONE or sz // 4 > maxi:
            continue
        ls = parse_lines(n)
        try:
            v = drafts(n, ls)
            if v:
                out[n] = v
        except Fail as e:
            k = str(e).split(' ')[0]
            fails[k] = fails.get(k, 0) + 1
        except Exception as e:  # noqa: BLE001
            k = 'crash:' + type(e).__name__
            fails[k] = fails.get(k, 0) + 1
    with open(sys.argv[1], 'w') as fh:
        fh.write('CANDS = %r\n' % out)
    print(len(out), 'drafted;', sum(len(v) for v in out.values()), 'variants;', sorted(fails.items(), key=lambda x: -x[1])[:14])


if __name__ == '__main__':
    main()
