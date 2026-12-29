#!/usr/bin/env python3
"""Put rewritten functions into their sources, each one on its own: what matches is written, the rest is reported.

DRAFTS has the sections and {{a|b}} choices of tryfn.py. Headers for unknown names and casts for shared parameter types
are added, so a draft only needs the code itself.

  python3 tools/rewrite.py DRAFTS [--diff 12]
"""
import argparse
import collections
import glob
import os
import re

import lm
import lmrun
import matches
import tryfn
import tweak
import use_headers

INDEX = {}


def index():
    for h in glob.glob(tweak.ROOT + '/include/game/*.h'):
        t = open(h).read()
        name = 'game/' + os.path.basename(h)
        for m in re.finditer(r'(?m)^\} (\w+);|^(?:struct|union|enum) (\w+)[^;(]*\{|^extern [^;(]*?\b(\w+)(?:\[\w*\])*;|^[A-Za-z][\w \*]*?[ \*](\w+)\([^;{}]*\);|^#define (\w+)|^    ([A-Z][A-Z0-9_]+)(?: =[^,\n]*)?,?$', t):
            INDEX.setdefault(next(x for x in m.groups() if x), name)


def hoist(code):
    """C89: the counters of for loops are declared at the start of the function."""
    m = re.search(r'(?m)^\{\n', code)
    seen = []
    for d in re.findall(r'for \(((?:unsigned )?\w+ \*?\w+) = ', code):
        if d not in seen:
            seen.append(d)
    code = re.sub(r'for \((?:unsigned )?\w+ \*?(\w+) = ', r'for (\1 = ', code)
    m = re.search(r'(?m)^\{\n', code)
    return code[:m.end()] + ''.join('    %s;\n' % d for d in seen) + code[m.end():] if seen else code


def fix(path, text, flags, name, drafted):
    """(text whose function name matches or '', best other text, message)"""
    base = os.path.basename(path).rsplit('.', 1)[0]
    err, before = '', None
    for _ in range(16):
        obj, log = tweak.compile_text(text, flags)
        if obj:
            miss = [n for n in matches.members(base) if not tweak.adopt_vectors.same(obj, n, text, True)]
            # The other drafts of the file may be waiting for the same change of a header.
            others = [n for n in miss if n not in drafted]
            if name in miss:
                return '', text, 'differs'
            return (text, '', '') if not others else ('', text, 'breaks ' + ' '.join(others[:6]))
        errs = tweak.errors(text, log)
        more = text
        for _, _, msg in errs:
            m = re.search(r'identifier "(\w+)" is undefined|incomplete class type "(?:struct )?(\w+)"', msg)
            if m and (m[1] or m[2]) in INDEX:
                more = tweak.include(more, INDEX[m[1] or m[2]])
        if more == text:
            more, err = use_headers.repair(text, errs)
        if not more or more == text:
            break
        text = more
    lines = text.split('\n')
    err += ''.join('\n    %s: %s' % (lines[n - 1].strip() if 0 < n <= len(lines) else 'in a header', m) for n, _, m in errs[:3])
    return '', text, err


def signature(draft, name):
    m = re.search(r'(?m)^([A-Za-z_][\w ]*?[ \*]+)%s\(([^;{}]*?)\)\n\{' % name, draft)
    return m and re.sub(r'\s+', ' ', m[0][:-2])


def share(name, draft):
    """Give the shared header the types of the draft; returns what to write back when the draft does not match."""
    sig, h = signature(draft, name), INDEX.get(name)
    if not sig or not h or sig.startswith(('static', 'inline')):
        return None
    path = tweak.ROOT + '/include/' + h
    t = open(path).read()
    m = re.search(r'(?m)^[A-Za-z_][\w \*]*?%s\([^;{}]*\);' % name, t)
    if not m or re.sub(r'\s+', ' ', m[0]) == sig + ';':
        return None
    new = t.replace(m[0], sig + ';')
    for ty in sorted(set(re.findall(r'\b([A-Z]\w+) \*', sig))):
        d = 'typedef struct %s %s;\n' % (ty, ty)
        if INDEX.get(ty) and d not in new and not re.search(r'(?m)^\} %s;' % ty, new) and '"%s"' % INDEX[ty] not in new:
            at = re.search(r'(?m)^typedef struct \w+ \w+;\n', new)
            if at:
                new = new[:at.start()] + d + new[at.start():]
            else:
                i = re.search(r'(?m)^#define \w+\n(?:\n?#include [^\n]*\n)*', new).end()
                new = new[:i] + '\n' + d + new[i:]
    open(path, 'w').write(new)
    return path, sig + ';', m[0]


def differs(path, text, flags, name):
    """How many words differ, and where."""
    for _ in range(6):
        obj, log = tweak.compile_text(text, flags)
        errs = tweak.errors(text, log)
        if obj or not errs:
            break
        text, _ = use_headers.repair(text, errs)
        if not text:
            return 1 << 20, ''
    if not obj:
        return 1 << 20, log[-300:]
    n, why = tryfn.work((name, flags, text))
    return n, why


def work(job):
    path, flags, sections = job
    text = open(tweak.ROOT + '/' + path).read()
    out = []
    for name, draft in sections:
        best = None
        for v in tryfn.expand(draft):
            if not flags.endswith(('CPP', 'cp')):
                v = hoist(v)
            new, left, err = fix(path, tryfn.replaced(text, name, v), flags, name, {n for n, _ in sections})
            if new:
                text = new
                best = 0, 'OK', ''
                break
            n, why = differs(path, left, flags, name) if err.startswith('differs') else (1 << 20, '')
            n = n or 1 << 18
            if best is None or n < best[0]:
                best = n, err, why or err
        out.append((name, best))
        if best[0] == 0:
            open(tweak.ROOT + '/' + path, 'w').write(text)
    return path, out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('drafts')
    ap.add_argument('--diff', type=int, default=12)
    a = ap.parse_args()
    os.chdir(tweak.ROOT)
    index()
    rows, where = matches.load(), matches.functions()
    jobs = collections.defaultdict(list)
    for s in re.split(r'(?m)^//== ', open(a.drafts).read())[1:]:
        name, draft = s.split('\n', 1)
        jobs[where[name.strip()]].append((name.strip(), draft))
    back = {n: share(n, d) for s in jobs.values() for n, d in s}
    ok = 0
    for path, out in tweak.pool(work, [(p, matches.flagset(*rows[p][1:]), s) for p, s in jobs.items()]):
        for name, (n, err, why) in out:
            if n == 0:
                ok += 1
                continue
            if back[name]:
                h, new, old = back[name]
                text = open(h).read().replace(new, old)
                open(h, 'w').write(text)
            print('MISS %s (%s): %s' % (name, path, err if n >= 1 << 19 else '%d words' % n))
            if n < 1 << 19:
                print('\n'.join(str(why).split('\n')[:a.diff]))
    print(ok, 'written')


if __name__ == '__main__':
    main()
