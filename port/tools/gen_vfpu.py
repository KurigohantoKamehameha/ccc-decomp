#!/usr/bin/env python3
"""Translate the PSP vector unit instructions in a source file to portable C.

usage: gen_vfpu.py IN OUT

Handles both forms used in src/: SNC's `_asm { ... }` and GCC's `__asm__ volatile(...)`. Prefixes and register names are
resolved here, so the output only works on the 128 floats of g_Vfpu. The helpers it calls are in port/compat/vfpu.h.
"""
import re
import sys

SIZE = {'s': 1, 'p': 2, 't': 3, 'q': 4}
CONST = {'VFPU_SQRT1_2': '0.70710678118654752f', 'VFPU_SQRT_HALF': '0.70710678118654752f', '3': '0.70710678118654752f',
         'VFPU_2_PI': '0.63661977236758134f', 'VFPU_1_PI': '0.31830988618379067f', 'VFPU_PI_4': '0.78539816339744831f',
         'VFPU_PI_2': '1.5707963267948966f', 'VFPU_PI': '3.1415926535897932f'}
SAME = {'vmov': '%s', 'vneg': '-(%s)', 'vabs': 'Vfpu_Abs(%s)', 'vocp': '1.0f - (%s)', 'vrcp': '1.0f / (%s)',
        'vrsq': 'Vfpu_Rsq(%s)', 'vsqrt': 'Vfpu_Sqrt(%s)', 'vsin': 'Vfpu_SinQuarter(%s)', 'vcos': 'Vfpu_CosQuarter(%s)',
        'vasin': 'Vfpu_AsinQuarter(%s)', 'vsgn': 'Vfpu_Sign(%s)'}
PAIR = {'vadd': '+', 'vsub': '-', 'vmul': '*', 'vdiv': '/'}
XYZW = 'xyzw'


def cell(m, c, r):
    return 'g_Vfpu.v[%d]' % (m * 16 + (c & 3) * 4 + (r & 3))


def vector(reg, n):
    k, m, c, r = reg[0], int(reg[1]), int(reg[2]), int(reg[3])
    if k == 'S':
        return [cell(m, c, r)]
    if k == 'C':
        return [cell(m, c, r + i) for i in range(n)]
    if k == 'R':
        return [cell(m, c + i, r) for i in range(n)]
    raise ValueError(reg)


def matrix(reg, n):
    """[column][row] as the mathematical matrix; E is the transposed view of M."""
    k, m, c, r = reg[0], int(reg[1]), int(reg[2]), int(reg[3])
    if k == 'M':
        return [[cell(m, c + i, r + j) for j in range(n)] for i in range(n)]
    if k == 'E':
        return [[cell(m, c + j, r + i) for j in range(n)] for i in range(n)]
    raise ValueError(reg)


def swizzle(cells, prefix):
    if not prefix:
        return cells
    out = []
    for i in range(len(cells)):
        p = (prefix[i] if i < len(prefix) else XYZW[i]).lower().replace(' ', '') or XYZW[i]
        neg = p.startswith('-')
        p = p.lstrip('-')
        size = p.startswith('|')
        p = p.strip('|')
        if p in XYZW:
            j = XYZW.index(p)
            if j >= len(cells):
                raise ValueError('prefix reads past the operand')
            e = cells[j]
            if size:
                e = 'Vfpu_Abs(%s)' % e
        else:
            e = {'0': '0.0f', '1': '1.0f', '2': '2.0f', '3': '3.0f', '1/2': '0.5f'}[p]
        out.append('-(%s)' % e if neg else e)
    return out


class Block:
    def __init__(self, unique, regs, operands):
        self.u, self.regs, self.operands = unique, regs, operands
        self.pre = {}

    def gpr(self, t):
        t = t.strip()
        if t in ('$0', '$zero'):
            return '0'
        if t in self.regs:
            return self.regs[t]
        if t.startswith('$'):
            self.temps.add('r' + t[1:])
            return 'r' + t[1:]
        if t.startswith('%'):
            return self.operands[int(t[1:])]
        return t

    def value(self, t):
        g = self.gpr(t)
        return g if re.fullmatch(r'r\d+', g) else 'Vfpu_Bits(%s)' % g

    def address(self, t):
        t = t.split(', wb')[0].strip()
        m = re.fullmatch(r'(-?\w*)\((.+?)\)', t)
        if m:
            return '((char *)(%s) + %s)' % (self.gpr(m.group(2)), m.group(1) or '0')
        return '((char *)&(%s))' % self.gpr(t)

    def source(self, text, n, which):
        m = re.fullmatch(r'([SCR]\d{3})(?:\[(.*)\])?', text.strip())
        p = self.pre.pop(which, None)
        if m.group(2):
            p = m.group(2).split(',')
        return swizzle(vector(m.group(1), n), p)

    def store(self, reg, values):
        n = len(values)
        m = re.fullmatch(r'([SCR]\d{3})(?:\[(.*)\])?', reg.strip())
        cells = vector(m.group(1), n)
        p = self.pre.pop('d', None) or []
        if m.group(2):
            p = m.group(2).split(',')
        out = ['{ float d[%d];' % n]
        out += ['d[%d] = %s;' % (i, v) for i, v in enumerate(values)]
        for i in range(n):
            s = (p[i] if i < len(p) else '').strip().lower().strip('[]')
            if s == 'm':
                continue
            v = 'd[%d]' % i
            if s in ('0', '0:1'):
                v = 'Vfpu_Clamp(%s, 0.0f, 1.0f)' % v
            elif s in ('1', '-1:1'):
                v = 'Vfpu_Clamp(%s, -1.0f, 1.0f)' % v
            elif s:
                raise ValueError('destination prefix ' + s)
            out.append('%s = %s;' % (cells[i], v))
        return ' '.join(out) + ' }'

    def store_matrix(self, reg, n, get):
        d = matrix(reg, n)
        return ' '.join(['{ float d[16];'] + ['d[%d] = %s;' % (c * 4 + r, get(c, r)) for c in range(n) for r in range(n)]
                        + ['%s = d[%d];' % (d[c][r], c * 4 + r) for c in range(n) for r in range(n)] + ['}'])

    def one(self, op, a):
        """C for one instruction that is not a branch."""
        name, _, sz = op.partition('.')
        n = SIZE.get(sz, 0)
        if op in ('nop', 'sync', 'vflush', 'vsync', 'vsync2'):
            return ''
        if name in ('vpfxs', 'vpfxt', 'vpfxd'):
            self.pre[name[-1]] = a
            return ''
        if name in ('lv', 'sv'):
            cells, at = vector(a[0], n), self.address(a[1])
            if name == 'lv':
                return ' '.join('%s = Vfpu_LoadFloat(%s + %d);' % (c, at, 4 * i) for i, c in enumerate(cells))
            return ' '.join('Vfpu_StoreFloat(%s + %d, %s);' % (at, 4 * i, c) for i, c in enumerate(cells))
        if op in ('mtv', 'mfv'):
            c = vector(a[1], 1)[0]
            return '%s = Vfpu_Float(%s);' % (c, self.value(a[0])) if op == 'mtv' else '%s = Vfpu_Bits(%s);' % (self.gpr(a[0]), c)
        if op == 'mfc1':
            return '%s = Vfpu_Bits(%s);' % (self.gpr(a[0]), self.gpr(a[1]))
        if op == 'li':
            return '%s = %s;' % (self.gpr(a[0]), a[1])
        if op == 'lui':
            return '%s = (unsigned int)(%s) << 16;' % (self.gpr(a[0]), a[1])
        if op == 'ori':
            return '%s = %s | %s;' % (self.gpr(a[0]), self.gpr(a[1]), a[2])
        if op == 'sw':
            return '*(unsigned int *)%s = %s;' % (self.address(a[1]), self.gpr(a[0]))
        if name in SAME:
            return self.store(a[0], [SAME[name] % x for x in self.source(a[1], n, 's')])
        if name in PAIR:
            s, t = self.source(a[1], n, 's'), self.source(a[2], n, 't')
            return self.store(a[0], ['(%s) %s (%s)' % (x, PAIR[name], y) for x, y in zip(s, t)])
        if name in ('vzero', 'vone'):
            return self.store(a[0], ['0.0f' if name == 'vzero' else '1.0f'] * n)
        if name == 'vcst':
            return self.store(a[0], [CONST[a[1]]] * n)
        if name == 'vfim':
            return self.store(a[0], ['(float)(%s)' % a[1]] * n)
        if name == 'vidt':
            k = int(a[0][2] if a[0][0] == 'C' else a[0][3]) & (n - 1)
            return self.store(a[0], ['1.0f' if i == k else '0.0f' for i in range(n)])
        if name == 'vdot':
            s, t = self.source(a[1], n, 's'), self.source(a[2], n, 't')
            return self.store(a[0], [' + '.join('(%s) * (%s)' % x for x in zip(s, t))])
        if name == 'vfad':
            return self.store(a[0], [' + '.join('(%s)' % x for x in self.source(a[1], n, 's'))])
        if name == 'vscl':
            s, t = self.source(a[1], n, 's'), self.source(a[2], 1, 't')
            return self.store(a[0], ['(%s) * (%s)' % (x, t[0]) for x in s])
        if name == 'vsocp':
            s = self.source(a[1], n, 's')
            return self.store(a[0], [f % x for x in s for f in ('Vfpu_Clamp(1.0f - (%s), 0.0f, 1.0f)', 'Vfpu_Clamp(%s, 0.0f, 1.0f)')])
        if name == 'vbfy1':
            s = self.source(a[1], n, 's')
            return self.store(a[0], [x for i in range(0, n, 2) for x in
                                     ('(%s) + (%s)' % (s[i], s[i + 1]), '(%s) - (%s)' % (s[i], s[i + 1]))])
        if name == 'vi2f':
            return self.store(a[0], ['Vfpu_IntToFloat(%s, %s)' % (x, a[2]) for x in self.source(a[1], n, 's')])
        if name == 'vrot':
            x = vector(a[1], 1)[0]
            k = [p.strip().upper() for p in a[2].strip('[] ').split(',')]
            f = {'C': 'Vfpu_CosQuarter(%s)' % x, 'S': 'Vfpu_SinQuarter(%s)' % x, '-S': '-Vfpu_SinQuarter(%s)' % x, '0': '0.0f'}
            return self.store(a[0], [f[p] for p in k])
        if name == 'vcrsp':
            s, t = self.source(a[1], 3, 's'), self.source(a[2], 3, 't')
            return self.store(a[0], ['(%s) * (%s) - (%s) * (%s)' % (s[i], t[j], s[j], t[i]) for i, j in ((1, 2), (2, 0), (0, 1))])
        if name == 'vqmul':
            s, t = self.source(a[1], 4, 's'), self.source(a[2], 4, 't')
            rows = [((0, 3, 1), (1, 2, 1), (2, 1, -1), (3, 0, 1)), ((0, 2, -1), (1, 3, 1), (2, 0, 1), (3, 1, 1)),
                    ((0, 1, 1), (1, 0, -1), (2, 3, 1), (3, 2, 1)), ((0, 0, -1), (1, 1, -1), (2, 2, -1), (3, 3, 1))]
            return self.store(a[0], [' '.join('%s (%s) * (%s)' % ('+' if g > 0 else '-', s[i], t[j]) for i, j, g in r) for r in rows])
        if name in ('vtfm2', 'vtfm3', 'vtfm4', 'vhtfm4'):
            m = matrix(a[1], int(name[-1]))
            t = vector(a[2], 4)[:3] + ['1.0f'] if name[1] == 'h' else vector(a[2], int(name[-1]))
            return self.store(a[0], [' + '.join('(%s) * (%s)' % x for x in zip(row, t)) for row in m])
        if name in ('vmmul', 'vmscl', 'vmmov', 'vmidt', 'vmzero'):
            if name == 'vmidt':
                return self.store_matrix(a[0], n, lambda c, r: '1.0f' if c == r else '0.0f')
            if name == 'vmzero':
                return self.store_matrix(a[0], n, lambda c, r: '0.0f')
            s = matrix(a[1], n)
            if name == 'vmmov':
                return self.store_matrix(a[0], n, lambda c, r: s[c][r])
            if name == 'vmscl':
                return self.store_matrix(a[0], n, lambda c, r: '%s * %s' % (s[c][r], vector(a[2], 1)[0]))
            t = matrix(a[2], n)
            return self.store_matrix(a[0], n, lambda c, r: ' + '.join('%s * %s' % (s[k][r], t[c][k]) for k in range(n)))
        if name == 'vcmp':
            s = self.source(a[1], n, 's')
            t = self.source(a[2], n, 't') if len(a) > 2 else ['0.0f'] * n
            c = a[0].lower()
            f = {'lt': '(%s) < (%s)', 'le': '(%s) <= (%s)', 'gt': '(%s) > (%s)', 'ge': '(%s) >= (%s)', 'eq': '(%s) == (%s)',
                 'ne': '(%s) != (%s)'}
            u = {'ez': '(%s) == 0.0f', 'en': 'Vfpu_IsNan(%s)', 'ei': 'Vfpu_IsInf(%s)', 'es': '(Vfpu_IsNan(%s) || Vfpu_IsInf(%s))'}
            v = [f[c] % x for x in zip(s, t)] if c in f else [u[c].replace('%s', x) for x in s]
            out = ['g_Vfpu.cc[%d] = %s;' % (i, x) for i, x in enumerate(v)]
            out.append('g_Vfpu.cc[4] = %s;' % ' || '.join('g_Vfpu.cc[%d]' % i for i in range(n)))
            out.append('g_Vfpu.cc[5] = %s;' % ' && '.join('g_Vfpu.cc[%d]' % i for i in range(n)))
            return ' '.join(out)
        if name == 'vcmovt':
            return 'if (g_Vfpu.cc[%s]) %s' % (a[2], self.store(a[0], self.source(a[1], n, 's')))
        raise ValueError('unknown instruction ' + op)

    def label(self, t):
        return 'vfpu%s_%s' % (self.u, t)

    def target(self, t, at):
        """A numeric label such as 1f or 1b means the next or previous one."""
        m = re.fullmatch(r'(\d+)([fb])', t)
        if not m:
            return self.label(t)
        where = [i for i, l in self.labels if l == m.group(1) and (i > at if m.group(2) == 'f' else i <= at)]
        return self.label('%s_%d' % (m.group(1), where[0] if m.group(2) == 'f' else where[-1]))

    def run(self, lines):
        self.temps = set()
        items = []
        for l in lines:
            l = re.sub(r'(//|#).*', '', l).strip()
            m = re.match(r'(\w+)\s*:\s*(.*)', l)
            if m:
                items.append(('label', m.group(1)))
                l = m.group(2)
            if not l or l.startswith('.set'):
                continue
            op, _, rest = l.partition(' ')
            args = [x.strip() for x in re.split(r',(?![^\[]*\])', rest)] if rest.strip() else []
            items.append((op, args))
        self.labels = [(i, x[1]) for i, x in enumerate(items) if x[0] == 'label']
        out, i = [], 0
        while i < len(items):
            op, a = items[i]
            if op == 'label':
                out.append('%s:;' % self.label('%s_%d' % (a, i) if a.isdigit() else a))
            elif re.fullmatch(r'bv[tf]l?|b(eq|ne)(z)?l?|b|j', op):
                if op.startswith('bv'):
                    cond, to = ('' if op[2] == 't' else '!') + 'g_Vfpu.cc[%s]' % a[0], a[1]
                elif op in ('b', 'j'):
                    cond, to = '1', a[0]
                else:
                    other = '0' if 'z' in op else self.gpr(a[1])
                    cond, to = '(int)%s %s (int)%s' % (self.gpr(a[0]), '==' if op[1] == 'e' else '!=', other), a[-1]
                slot = self.one(*items[i + 1])
                goto = 'goto %s;' % self.target(to, i)
                if op.endswith('l'):
                    out.append('if (%s) { %s %s }' % (cond, slot, goto))
                else:
                    out.append('{ int taken = %s; %s if (taken) %s }' % (cond, slot, goto))
                i += 1
            else:
                out.append(self.one(op, a))
            i += 1
        if set(self.pre) - {'x'}:
            raise ValueError('unused prefix')
        head = ['unsigned int %s;' % ', '.join(sorted(self.temps))] if self.temps else []
        return '{ ' + '\n'.join(head + [o for o in out if o]) + ' }'


def arguments(text, at):
    """Names of the arguments in $4.. and $f12.. of the function around position `at`."""
    heads = [m for m in re.finditer(r'^[^\n;#]*?\b\w+\s*\(([^()]*)\)\s*\{', text[:at], re.M)]
    regs, g, f = {}, 4, 12
    for p in heads[-1].group(1).split(',') if heads else []:
        name = re.search(r'(\w+)\s*$', p)
        if not name:
            continue
        if re.match(r'\s*float\s+\w+\s*$', p):
            regs['$f%d' % f], f = name.group(1), f + 1
        else:
            regs['$%d' % g], g = name.group(1), g + 1
    return regs


def translate(text, path):
    out, at, n = [], 0, 0
    text = re.sub(r'\bregister\s+([^;=]*?)\s*__asm__\s*\("[^"]*"\)', r'\1', text)
    for m in re.finditer(r'\b_asm\s*\{(.*?)\}|\b__asm__\s*(?:volatile\s*)?\((.*?)\)\s*;', text, re.S):
        out.append(text[at:m.start()])
        at, n = m.end(), n + 1
        if m.group(1) is not None:
            out.append(Block(n, {}, []).run(m.group(1).split('\n')))
            continue
        body = m.group(2)
        parts = re.split(r'(?<!:):(?!:)(?=(?:[^"]*"[^"]*")*[^"]*$)', body)
        code = ''.join(re.findall(r'"((?:[^"\\]|\\.)*)"', parts[0])).replace('\\n', '\n').replace('\\t', ' ')
        ops = []
        for p in parts[1:3]:
            ops += re.findall(r'"[^"]*"\s*\((\w+)\)', p)
        if not code.strip():
            out.append(';')
        elif 'trunc.w.s' in code:
            out.append('%s = (int)(%s);' % (ops[0], ops[2]))
        else:
            out.append(Block(n, arguments(text, m.start()), ops).run(code.split('\n')))
    out.append(text[at:])
    return '#include "vfpu.h"\n#line 1 "%s"\n' % path + ''.join(out)


def main():
    src, dst = sys.argv[1:]
    try:
        text = translate(open(src).read(), src)
    except (ValueError, KeyError, AttributeError, IndexError) as e:
        sys.exit('%s: %s: %s' % (src, type(e).__name__, e))
    open(dst, 'w').write(text)


if __name__ == '__main__':
    main()
