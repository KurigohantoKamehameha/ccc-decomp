import difflib
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import matches

SRC = open(os.path.join(ROOT, 'asm', '0.s')).read()
LABELS = {}
for l in open(os.path.join(ROOT, 'symbols', 'symbol_addrs.txt')):
    m = re.match(r'(\w+) = 0x([0-9A-Fa-f]+);', l)
    if m:
        LABELS[m.group(1)] = int(m.group(2), 16)


def insns(name):
    m = re.search(r'^glabel %s\n(.*?)^endlabel' % re.escape(name), SRC, re.M | re.S)
    out = []
    for line in (m.group(1) if m else '').splitlines():
        m2 = re.match(r'\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+([a-z0-9.]+)\s*(.*)', line)
        if m2:
            out.append((m2.group(1), m2.group(2)))
    return out


def operands(args):
    return re.findall(r'%(?:hi|lo)\((\w+)\)|\b(func_[0-9A-F]{8}|D_[0-9A-F]{8}|[A-Za-z_]\w*_\w+)\b|(-?0x[0-9A-Fa-f]+|-?\b\d+\b)', args)


def value(tok):
    try:
        return int(tok, 0)
    except ValueError:
        return None


def pairs(tmpl, target):
    a, b = insns(tmpl), insns(target)
    sm = difflib.SequenceMatcher(None, [x[0] for x in a], [x[0] for x in b], autojunk=False)
    syms, nums = {}, {}
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag not in ('equal', 'replace') or (i2 - i1) != (j2 - j1):
            continue
        for (ao, aa), (bo, ba) in zip(a[i1:i2], b[j1:j2]):
            if ao != bo or ao.startswith('b') and not ao.startswith('bal'):
                continue
            for x, y in zip(operands(aa), operands(ba)):
                xs = x[0] or x[1]
                ys = y[0] or y[1]
                if xs and ys and xs != ys and not xs.startswith('.L'):
                    syms.setdefault(xs, ys)
                elif x[2] and y[2] and x[2] != y[2] and ao not in ('addiu',) or (x[2] and y[2] and x[2] != y[2] and '$sp' not in aa):
                    xv, yv = value(x[2]), value(y[2])
                    if xv is not None and yv is not None and xv != yv:
                        nums.setdefault(xv, yv)
    return syms, nums


def render(v, like):
    if like.lower().startswith('0x') or like.lower().startswith('-0x'):
        return ('-0x%X' % -v) if v < 0 else ('0x%X' % v)
    return str(v)


def adapt(text, tmpl, target):
    syms, nums = pairs(tmpl, target)
    out = re.sub(r'\b%s\b' % re.escape(tmpl), target, text)
    for x, y in syms.items():
        out = re.sub(r'\b%s\b' % re.escape(x), y, out)
    def num(m):
        v = value(m.group(0))
        if v is None:
            return m.group(0)
        for x, y in nums.items():
            if v == x:
                return render(y, m.group(0))
            if v == x & 0xFFFF and x > 0xFFFF:
                return render(y & 0xFFFF, m.group(0))
        return m.group(0)
    def comp(m):
        v = ~int(m.group(1), 0)
        if v in nums:
            return '~' + render(~nums[v], m.group(1))
        return m.group(0)
    out = re.sub(r'~\s*(0x[0-9A-Fa-f]+|\d+)(?![\w.])', comp, out)
    out = re.sub(r'(?<![\w.~])-?(?:0x[0-9A-Fa-f]+|\d+)(?![\w.])', num, out)
    return out, syms, nums


def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument('similar', help='docs/SIMILAR.md style list')
    ap.add_argument('out', help='batch file to write for tools/bt.py')
    ap.add_argument('--min', type=float, default=0.9)
    ap.add_argument('--relayout', action='store_true', help='also move struct fields to the target offsets (variant)')
    args = ap.parse_args()
    flags = {os.path.normpath(p): v[2] for p, v in matches.load().items()}
    parts = []
    for line in open(args.similar):
        m = re.match(r'([01]\.\d\d)\s+\d+\s+(\w+)\s+(\w+)\s+(\S+)', line)
        if not m or float(m.group(1)) < args.min:
            continue
        target, tmpl, path = m.group(2), m.group(3), m.group(4)
        p = os.path.join(ROOT, path)
        if not os.path.exists(p):
            continue
        text, syms, nums = adapt(open(p).read(), tmpl, target)
        fl = flags.get(os.path.normpath(path), '-O2')
        tag = {'-O2': '', '-O2 CPP': ' CPP', '-O2 -Xc=cp': ' XC'}.get(fl, '')
        if 'extern "C"' in text or path.endswith('.cpp'):
            tag = tag or ' CPP'
        if args.relayout:
            sys.path.insert(0, os.path.join(ROOT, 'tools', 'pipeline'))
            import relayout
            moved = relayout.relayout(open(p).read(), relayout.offset_pairs(insns(tmpl), insns(target)))
            if moved:
                moved = adapt(moved, tmpl, target)[0]
            if moved and moved != text and '<<<' not in text and '>>>' not in text and '|||' not in text:
                text = '<<<%s|||%s>>>' % (text, moved)
        parts.append('//== %s%s\n%s\n' % (target, tag, text))
    open(args.out, 'w').write(''.join(parts))
    print('%d candidates -> %s' % (len(parts), args.out))


if __name__ == '__main__':
    main()
