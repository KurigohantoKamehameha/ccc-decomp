import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import matches

ROOT = matches.ROOT
SYM = os.path.join(ROOT, 'symbols', 'symbol_addrs.txt')


def current_names():
    out = {}
    for f in [os.path.join(ROOT, 'asm', '0.s')] + [os.path.join(ROOT, 'asm', 'data', x) for x in os.listdir(os.path.join(ROOT, 'asm', 'data'))]:
        txt = open(f).read()
        for kind, n, a in re.findall(r'^(glabel|dlabel) (\w+)\n\s*/\* (?:[0-9A-F]+ )?([0-9A-F]{8})', txt, re.M):
            out.setdefault(int(a, 16), (n, kind))
    return out


def apply(pairs):
    labels = current_names()
    a2n = {a: n for a, (n, _) in labels.items()}
    sym = open(SYM).read().split('\n')
    by_addr = {}
    for i, l in enumerate(sym):
        m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+);', l)
        if m:
            by_addr[int(m.group(2), 16)] = i
    taken = set(a2n.values())
    ren = {}
    for a, new in pairs:
        old = a2n.get(a)
        if not old or old == new:
            continue
        if new in taken:
            print('skip %08X %s: name in use' % (a, new))
            continue
        line = '%s = 0x%08X;%s' % (new, a, ' // type:func' if labels[a][1] == 'glabel' else '')
        if a in by_addr:
            sym[by_addr[a]] = re.sub(r'^\s*\w+', new, sym[by_addr[a]])
        else:
            sym.insert(len(sym) - 1 if sym and sym[-1] == '' else len(sym), line)
        ren[old] = new
        taken.add(new)
    open(SYM, 'w').write('\n'.join(sym))
    if not ren:
        return {}
    pat = re.compile(r'\b(%s)\b' % '|'.join(map(re.escape, sorted(ren, key=len, reverse=True))))
    rows = matches.load()
    for p in list(rows):
        full = os.path.join(ROOT, p)
        s = open(full).read()
        t = pat.sub(lambda m: ren[m.group(1)], s)
        stem, ext = os.path.splitext(os.path.basename(p))
        if stem in ren:
            q = os.path.join(os.path.dirname(p), ren[stem] + ext)
            subprocess.run(['git', 'mv', p, q], cwd=ROOT, check=True)
            rows[q] = rows.pop(p)
            full = os.path.join(ROOT, q)
        if t != s:
            open(full, 'w').write(t)
    matches.save(rows)
    extra = [os.path.join(ROOT, 'symbols', 'modules.tsv'), os.path.join(ROOT, 'symbols', 'merged_funcs.txt'), os.path.join(ROOT, 'symbols', 'jp.txt')]
    for d, _, fs in os.walk(os.path.join(ROOT, 'include')):
        extra += [os.path.join(d, f) for f in fs if f.endswith(('.h', '.hpp'))]
    for full in extra:
        if not os.path.exists(full):
            continue
        s = open(full).read()
        t = pat.sub(lambda m: ren[m.group(1)], s)
        if t != s:
            open(full, 'w').write(t)
    return ren


if __name__ == '__main__':
    pairs = []
    for l in open(sys.argv[1]):
        p = l.split()
        if len(p) >= 2:
            pairs.append((int(p[0], 16), p[1]))
    ren = apply(pairs)
    for o, n in ren.items():
        print(o, n)
