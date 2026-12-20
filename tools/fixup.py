#!/usr/bin/env python3
"""Fix C++ type errors in sources by inserting casts, driven by SNC's messages.

Handles errors whose fix does not change the generated code:
- `a value of type "A" cannot be used to initialize an entity of type "T"`
- `a value of type "A" cannot be assigned to an entity of type "T"`
- `argument of type "A" is incompatible with parameter (k of F) of type "T"`
by casting the value to T. Each file is recompiled after every fix (up to 30); files
that still fail are left unchanged. Verify the result (tools/verify_changed.py).

  python3 tools/fixup.py src/a.cpp src/b.c ...
"""
import os
import re
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
os.chdir(ROOT)
import bt
import lm
import lmrun
import matches

FLAGS = {p: matches.flagset(c, o) for p, (a, c, o) in matches.load().items()}
ERR = re.compile(r'\((\d+),\d+\): error \d+: (.*?)(?: \||$)', re.M)


def expand_map(text):
    out, where = [], []
    for i, line in enumerate(text.split('\n')):
        m = re.match(r'^#include "([\w/.]+)"\s*$', line)
        if m:
            exp = lm.expand(line)
            if exp != line:
                for x in exp.split('\n'):
                    out.append(x)
                    where.append(-1)
                continue
        out.append(line)
        where.append(i)
    return '\n'.join(out), where


def compile_text(text, flags):
    body, where = expand_map(text)
    wrapped = flags != '-O2' and 'extern "C"' not in body
    src = bt.wrap(body) if flags != '-O2' else body
    shift = 1 if wrapped and 'template' not in body else 0
    o, log = lmrun.compile_src(src, flags, 'fx')
    if o:
        return None
    log = log.replace('\r', '')
    m = re.search(r'\((\d+),\d+\): error \d+: ([^\n]*)', log)
    if not m:
        return ('?', -1)
    k = int(m.group(1)) - 1 - shift
    return (m.group(2), where[k] if 0 <= k < len(where) else -1)


def split_args(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '([{':
            depth += 1
        elif ch in ')]}':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur)
            cur = ''
        else:
            cur += ch
    out.append(cur)
    return out


def cast_rhs(line, t, last):
    i = line.rfind('=') if last else line.find('=')
    while i > 0 and line[i - 1] in '=!<>+-*/&|^':
        return None
    j = line.rfind(';')
    if i < 0 or j < i:
        return None
    rhs = line[i + 1:j].strip()
    if rhs.startswith('(%s)' % t):
        return None
    return line[:i + 1] + ' (%s)(%s)' % (t, rhs) + line[j:]


def cast_arg(line, fname, k, t):
    m = re.search(r'\b%s\s*\(' % re.escape(fname), line)
    if not m:
        return None
    start = m.end()
    depth, i = 1, start
    while i < len(line) and depth:
        depth += {'(': 1, ')': -1}.get(line[i], 0)
        i += 1
    if depth:
        return None
    args = split_args(line[start:i - 1])
    if k > len(args):
        return None
    a = args[k - 1]
    if a.strip().startswith('(%s)' % t):
        return None
    args[k - 1] = ' (%s)(%s)' % (t, a.strip()) if a.startswith(' ') else '(%s)(%s)' % (t, a.strip())
    return line[:start] + ','.join(args) + line[i - 1:]


def fix_once(lines, msg, ln):
    if not (0 <= ln < len(lines)):
        return False
    line = lines[ln]
    m = re.search(r'cannot be used to initialize an entity of type "([^"]+)"', msg)
    new = None
    if m:
        new = cast_rhs(line, m.group(1), False)
    m = m or None
    mm = re.search(r'cannot be assigned to an entity of type "([^"]+)"', msg)
    if mm:
        new = cast_rhs(line, mm.group(1), True)
    ma = re.search(r'argument of type "[^"]+" is incompatible with parameter \((\d+) of (\w+)\) of type "([^"]+)"', msg)
    if ma:
        new = cast_arg(line, ma.group(2), int(ma.group(1)), ma.group(3))
    if not new or new == line:
        return False
    lines[ln] = new
    return True


def fix(path):
    flags = FLAGS.get(path)
    if not flags or flags.startswith('gcc'):
        return 'skip'
    text = open(path).read()
    lines = text.split('\n')
    lmrun.WORK = tempfile.mkdtemp(prefix='fx_', dir=os.environ.get('TMPDIR'))
    for n in range(30):
        err = compile_text('\n'.join(lines), flags)
        if err is None:
            if n:
                open(path, 'w').write('\n'.join(lines))
                return 'fixed %d' % n
            return 'ok'
        if not fix_once(lines, err[0], err[1]):
            return 'stuck: %s' % err[0][:90]
    return 'too many'


def main():
    from concurrent.futures import ProcessPoolExecutor
    paths = sys.argv[1:]
    with ProcessPoolExecutor(12) as ex:
        for p, r in zip(paths, ex.map(fix, paths)):
            print(p, r)


if __name__ == '__main__':
    main()
