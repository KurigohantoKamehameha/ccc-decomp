#!/usr/bin/env python3
"""Remove inline helpers and private types that nothing in their file uses.

  python3 tools/drop_unused.py --dry src/battle        list them
  python3 tools/drop_unused.py src/battle src/menu     remove them, then run verify_changed.py
"""
import argparse
import glob
import os
import re

HEAD = re.compile(r'(?m)^(?:template <[^\n]*>\s*)?(?:static )?(?:inline|struct|union|class|enum)\b')


def item_end(t, i):
    """End of the definition that starts at i, or -1 for a plain declaration."""
    j = i
    while t[j] not in '{;':
        j += 1
    if t[j] == ';':
        return -1
    depth = 0
    while True:
        if t[j] == '{':
            depth += 1
        elif t[j] == '}':
            depth -= 1
            if not depth:
                break
        j += 1
    j += 1
    if t[j] == ';':
        j += 1
    elif t[j] != '\n':
        return -1
    while t[j:j + 1] == '\n':
        j += 1
    return j


def name_of(text):
    head = text[:text.index('{')]
    if 'operator' in head:
        return None
    m = re.match(r'(?:template <[^\n]*>\s*)?(?:static )?(?:struct|union|class|enum)\b(.*)', head, re.S)
    if m and '(' not in re.sub(r'__attribute__\(\(.*?\)\)\)?', '', head):
        names = re.findall(r'\w+', re.sub(r'__attribute__\s*\(\(.*?\)\)\)?', '', m[1]).split(':')[0])
        return names[0] if names else None
    if '::' in head.split('(')[0]:
        return None
    m = re.search(r'(\w+)\s*\(', re.sub(r'__attribute__\(\(.*?\)\)\)?', '', head))
    return m[1] if m else None


def clean(t):
    gone = []
    while True:
        for m in HEAD.finditer(t):
            j = item_end(t, m.start())
            if j < 0:
                continue
            body = t[m.start():j]
            name = name_of(body)
            rest = t[:m.start()] + t[j:]
            used = [name] if name else []
            if re.match(r'enum\b', body):
                used += re.findall(r'(\w+)\s*(?:=[^,}]*)?[,}\n]', body[body.index('{'):])
            if name and not any(re.search(r'\b%s\b' % re.escape(x), rest) for x in used):
                gone.append(name)
                t = rest
                break
        else:
            return re.sub(r'\n{3,}', '\n\n', t), gone


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('paths', nargs='+')
    ap.add_argument('--dry', action='store_true')
    a = ap.parse_args()
    n = 0
    for p in a.paths:
        for f in sorted(glob.glob(p + '/*.c*')) if os.path.isdir(p) else [p]:
            t = open(f).read()
            new, gone = clean(t)
            if gone:
                n += len(gone)
                print(f, ' '.join(gone))
                if not a.dry:
                    open(f, 'w').write(new)
    print(n, 'unused')


if __name__ == '__main__':
    main()
