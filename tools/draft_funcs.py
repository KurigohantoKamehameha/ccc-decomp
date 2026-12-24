#!/usr/bin/env python3
"""Draft the shared function header of a module from the definitions in src/.

Prints one prototype per function. Under every function whose callers declare it differently
the other versions follow as "?" lines, most common first: decide which types are right,
then delete those lines. Save the result as include/game/<module>_funcs.h for adopt_decls.py.

  python3 tools/draft_funcs.py LookAt --base game/look_at.h
"""
import argparse
import collections
import re
import subprocess

import matches


def squash(s):
    s = re.sub(r'\s+', ' ', s).strip()
    s = re.sub(r'^(?:extern )?(?:"C" )?', '', s)
    return s.replace('( ', '(').replace('()', '(void)')


def shape(s):
    s = re.sub(r'(?<=[\w*&]) ?\b\w+(?=\s*[,)])', '', re.sub(r'(\*|&)\s*', r' \1', s))
    return re.sub(r'\bstruct |\s', '', s)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('module')
    ap.add_argument('--base', required=True)
    a = ap.parse_args()
    rx = re.compile(r'(?m)^(?:extern )?(?:"C" )?([A-Za-z_][\w \*]*?[ \*])(%s_\w+)\(([^{};]*?)\)\s*([;{])' % a.module)
    defs, decls = {}, collections.defaultdict(collections.Counter)
    files = subprocess.run(['git', 'grep', '-lE', r'\b%s_' % a.module, '--', 'src'], cwd=matches.ROOT,
                           capture_output=True, text=True).stdout.split()
    for f in files:
        for m in rx.finditer(open(matches.ROOT + '/' + f).read()):
            text = squash('%s%s(%s)' % (m[1], m[2], m[3]))
            if m[4] == '{':
                defs[m[2]] = text
            else:
                decls[m[2]][text] += 1
    guard = 'GAME_%s_FUNCS_H' % re.sub(r'(?<=[a-z0-9])(?=[A-Z])', '_', a.module).upper()
    print('#ifndef %s\n#define %s\n\n#include "%s"\n\n#ifdef __cplusplus\nextern "C" {\n#endif\n' % (guard, guard, a.base))
    for name in sorted(defs):
        print(defs[name] + ';')
        for text, n in decls[name].most_common():
            if shape(text) != shape(defs[name]):
                print('? %3d  %s;' % (n, text))
    print('\n#ifdef __cplusplus\n}\n#endif\n\n#endif')


if __name__ == '__main__':
    main()
