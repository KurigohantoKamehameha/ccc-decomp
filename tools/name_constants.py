#!/usr/bin/env python3
"""Replace numbers by the names in a header of #defines, in the places a pattern points at.

Each PATTERN is a regular expression whose first group is the number (or a mask made of
numbers joined by |, or ~number). With --bits, masks are split into single named bits; a
mask is only replaced when every bit has a name. A file is written only if it still matches.

  python3 tools/name_constants.py game/game_flags.h --bits 'g_GameState\\.flags *(?:&=|\\|=|&|=) *(~?0x[0-9A-Fa-f]+|~?\\d+)'
"""
import argparse
import multiprocessing as mp
import re
import subprocess
from concurrent.futures import ProcessPoolExecutor

import adopt_types
import adopt_vectors
import matches


def names(header):
    t = open(matches.ROOT + '/include/' + header).read()
    return {int(v, 0): n for n, v in re.findall(r'(?m)^#define (\w+) (-?\w+)$', t)}


def spell(text, table, bits):
    neg = '~' if text.startswith('~') else ''
    value = int(text.lstrip('~'), 0)
    if value in table:
        return neg + table[value]
    if not bits or value <= 0:
        return None
    parts = [table.get(1 << i) for i in range(32) if value >> i & 1]
    return neg + '(' + ' | '.join(parts) + ')' if all(parts) else None


def work(job):
    path, flags, header, patterns, table, bits = job
    src = open(matches.ROOT + '/' + path).read()
    count = 0

    def sub(m):
        nonlocal count
        new = spell(m[1], table, bits)
        if new is None:
            return m[0]
        count += 1
        a, b = m.start(1) - m.start(), m.end(1) - m.start()
        return m[0][:a] + new + m[0][b:]
    out = src
    for p in patterns:
        out = re.sub(p, sub, out)
    if not count:
        return path, 0, ''
    if '"%s"' % header not in out:
        inc = list(re.finditer(r'(?m)^#include "game/[^\n]*\n', out))
        at = inc[-1].end() if inc else 0
        out = out[:at] + '#include "%s"\n' % header + out[at:]
    ok, why = adopt_types.compare(path.split('/')[-1].split('.')[0], out, flags)
    if ok:
        open(matches.ROOT + '/' + path, 'w').write(out)
    return path, count if ok else -count, why


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('header')
    ap.add_argument('patterns', nargs='+')
    ap.add_argument('--bits', action='store_true')
    ap.add_argument('--files', default='', help='only sources whose name matches this regular expression')
    a = ap.parse_args()
    rows = matches.load()
    table = names(a.header)
    rx = [re.compile(p) for p in a.patterns]
    jobs = []
    for p in sorted(rows):
        if not p.startswith('src/') or '/libs/' in p or '/cri/' in p:
            continue
        if not re.search(a.files, p.split('/')[-1]):
            continue
        jobs.append(p)
    hit = subprocess.run(['git', 'grep', '-lP', '|'.join('(?:%s)' % p for p in a.patterns), '--', 'src'],
                         cwd=matches.ROOT, capture_output=True, text=True).stdout.split('\n')
    jobs = [(p, matches.flagset(*rows[p][1:]), a.header, a.patterns, table, a.bits) for p in jobs if p in set(hit)]
    adopt_vectors.start()
    done = 0
    with ProcessPoolExecutor(8, mp_context=mp.get_context('fork'), initializer=adopt_vectors.start) as ex:
        for path, n, why in ex.map(work, jobs, chunksize=2):
            if n < 0:
                print('MISS', path, why)
            done += max(n, 0)
    print('%d numbers named in %d candidate files' % (done, len(jobs)))


if __name__ == '__main__':
    main()
