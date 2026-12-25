#!/usr/bin/env python3
"""Replace string constants declared by address (`extern char D_08A1D950[];`) by the text itself.

The text is read from the game image. A replacement is kept only when the code still matches and the string the compiler places
is the one the game uses. Only plain ASCII text in the read-only data is touched.

  python3 tools/string_literals.py SRC...
"""
import glob
import multiprocessing as mp
import re
import sys

import adopt_vectors
import lm
import lmrun
import matches

RODATA = (0x089A76A0, 0x08A27430)
DECL = re.compile(r'(?m)^(?:extern )?(?:"C" )?(?:const )?(?:unsigned )?char \*?D_[0-9A-F]{8}[^;()=]*;\n')


def declared_in_headers():
    names = set()
    for h in glob.glob(matches.ROOT + '/include/game/*.h'):
        names.update(re.findall(r'\bD_[0-9A-F]{8}\b', ''.join(DECL.findall(open(h).read()))))
    return names


def text_at(addr):
    with open(lmrun.IMAGE, 'rb') as f:
        f.seek(addr - lmrun.IMAGE_BASE)
        raw = f.read(300)
    raw = raw[:raw.find(b'\0')]
    if len(raw) < 2 or not all(32 <= c < 127 or c in (9, 10) for c in raw):
        return None
    s = raw.decode('ascii').replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n').replace('\t', '\\t')
    return '"%s"' % s.replace('??', '?\\?')


def swap(t, name, lit):
    """Every use of the symbol becomes the text, and its declaration goes."""
    def decl(m):
        rest = [x for x in re.findall(r'\w+(?:\[\w*\])*', m[0].split('char', 1)[1]) if not x.startswith(name)]
        if name not in m[0]:
            return m[0]
        head = m[0].split('char', 1)[0] + 'char '
        return head + ', '.join(rest) + ';\n' if rest else ''
    t = DECL.sub(decl, t)
    use = r'(?:\((?:const )?(?:unsigned )?char \*\))?&?(?<![\w])%s(?:\[0\])?(?!\w|\[)' % name
    t = re.sub(use, lambda m: lit, t)
    return re.sub(r'extern "C" \{\s*\}\n\n?', '', t) if name not in t else None


def good(name, t, flags):
    try:
        obj, _ = lmrun.compile_src(lm.expand(t), flags, 'p')
        return bool(obj) and all(adopt_vectors.same(obj, n, t, True) for n in matches.members(name))
    except Exception:
        return False


SHARED = declared_in_headers()


def work(src):
    flags = matches.flagset(*matches.load()[src][1:])
    name = src.split('/')[-1].rsplit('.', 1)[0]
    old = t = open(src).read()
    todo = []
    for n in sorted(set(re.findall(r'\bD_[0-9A-F]{8}\b', ''.join(DECL.findall(t)))) | SHARED & set(re.findall(r'\w+', t))):
        lit = text_at(int(n[2:], 16)) if RODATA[0] <= int(n[2:], 16) < RODATA[1] else None
        if lit:
            todo.append((n, lit))
    kept = 0

    def attempt(group):
        nonlocal t, kept
        x = t
        for n, lit in group:
            x = x and swap(x, n, lit)
        if x and good(name, x, flags):
            t, kept = x, kept + len(group)
        elif len(group) > 1:
            attempt(group[:len(group) // 2])
            attempt(group[len(group) // 2:])

    if todo:
        attempt(todo)
    if t != old:
        open(src, 'w').write(t)
    return src, kept, len(todo)


def main():
    known = matches.load()
    n = total = 0
    with mp.get_context('fork').Pool(10, initializer=adopt_vectors.start) as pool:
        for src, kept, found in pool.imap_unordered(work, [s for s in sys.argv[1:] if s in known], chunksize=1):
            n, total = n + kept, total + found
            if kept < found:
                print('%s: %d of %d' % (src, kept, found))
    print('%d of %d strings replaced' % (n, total))


if __name__ == '__main__':
    main()
