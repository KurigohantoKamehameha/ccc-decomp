"""Apply many small edits to a source and keep the ones that still compile to the original code.

Used by the tools that clean sources in bulk (use_headers.py and others); there is nothing to run here.
An edit is a function text -> new text, or None when it no longer applies.
"""
import multiprocessing as mp
import os
import re
from concurrent.futures import ProcessPoolExecutor

import adopt_vectors
import lm
import lmrun
import matches
import readability

ROOT = matches.ROOT
MINE = 'actor battle chara dungeon event layout math menu'.split()


def compile_text(text, flags):
    return lmrun.compile_src(lm.expand(text), flags, 'p')


def errors(text, log):
    """[(line in text, column, message)], leaving out errors inside headers."""
    shift = lm.expand(text).count('\n') - text.count('\n')
    out = []
    for m in re.finditer(r'p\.c(?:pp)?\((\d+),(\d+)\): error \d+: (.*)', log):
        out.append((int(m.group(1)) - shift, int(m.group(2)), m.group(3)))
    return out


def good(path, text, flags):
    obj, _ = compile_text(text, flags)
    base = os.path.splitext(os.path.basename(path))[0]
    return bool(obj) and all(adopt_vectors.same(obj, n, text, True) for n in matches.members(base))


def keep(path, text, flags, edits, budget=60):
    """(text with the edits that match, how many) by halving: all of them first, then each half."""
    spent = [0]

    def run(text, edits):
        if not edits or spent[0] >= budget:
            return text, 0
        new = text
        for e in edits:
            new = e(new) or new
        if new == text:
            return text, 0
        spent[0] += 1
        if good(path, new, flags):
            return new, len(edits)
        if len(edits) == 1:
            return text, 0
        mid = len(edits) // 2
        text, a = run(text, edits[:mid])
        text, b = run(text, edits[mid:])
        return text, a + b
    return run(text, edits)


def files(names=(), folders=MINE):
    """[(path, flags)] of the game sources in these folders, or of the given ones."""
    out = []
    for p, r in sorted(matches.load().items()):
        if p in names or not names and readability.is_game(p, r[0]) and p.split('/')[1] in folders:
            out.append((p, matches.flagset(*r[1:])))
    return out


def start():
    adopt_vectors.start()
    adopt_vectors.ADDRS = lm.sym_addrs()


def pool(work, jobs, n=0):
    with ProcessPoolExecutor(n or int(os.environ.get('JOBS', 12)), mp_context=mp.get_context('fork'), initializer=start) as ex:
        yield from ex.map(work, jobs)


def include(text, header):
    line = '#include "%s"\n' % header
    if line in text:
        return text
    i = text.find('#include')
    return line + '\n' + text if i < 0 else text[:i] + line + text[i:]
