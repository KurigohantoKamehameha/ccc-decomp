#!/usr/bin/env python3
"""List what the compiled objects still need from outside: usually `cmake --build --preset NAME -t report`."""
import collections
import os
import subprocess
import sys


def main():
    args = sys.argv[1:]
    nm = args[args.index('--nm') + 1] if '--nm' in args else 'nm'
    objects = [a for a in args if a.endswith(('.o', '.obj'))]
    defined, wanted = collections.defaultdict(set), collections.defaultdict(set)
    for i in range(0, len(objects), 200):
        r = subprocess.run([nm, '-A'] + objects[i:i + 200], capture_output=True, text=True, check=True)
        for l in r.stdout.splitlines():
            path, _, rest = l.rpartition(':') if '::' not in l else l.partition(':')
            f = rest.split()
            kind, name = f[-2], f[-1]
            (wanted if kind in 'Uw' else defined)[name].add((os.path.basename(path), kind))
    twice = sorted(n for n in defined if sum(k in 'TDBR' for _, k in defined[n]) > 1)
    open_names = sorted(n for n in wanted if n not in defined)
    print('%d objects, %d names wanted from outside, %d defined twice' % (len(objects), len(open_names), len(twice)))
    for n in twice:
        print('twice  %s  %s' % (n, ' '.join(sorted(p for p, k in defined[n] if k in 'TDBR'))))
    for n in open_names:
        print('open   %s  %s' % (n, ' '.join(sorted(p for p, _ in wanted[n])[:3])))


if __name__ == '__main__':
    main()
