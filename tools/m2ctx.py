#!/usr/bin/env python3
"""Write one context file with every shared header, for m2c and for drafting.

All headers under include/game are inlined (tools/lm.py expand) into build/ctx.h, in a
fixed order; the result is compiled with SNC as C and as C++ to make sure the headers
agree with each other. Give it to m2c (`--context build/ctx.h`), to batch_units.py and
to whoever drafts new functions, so that drafts use the shared types and names.

  python3 tools/m2ctx.py [--out build/ctx.h] [--check]
"""
import argparse
import os
import re
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
os.chdir(ROOT)
import lm
import lmrun

FIRST = ['types.h', 'stl.h', 'save.h', 'pad.h', 'layout.h', 'actor.h', 'funcs.h', 'protos.h']


def headers():
    d = os.path.join(ROOT, 'include', 'game')
    rest = sorted(f for f in os.listdir(d) if f.endswith('.h') and f not in FIRST)
    return [f for f in FIRST if os.path.exists(os.path.join(d, f))] + rest


CXX_ONLY = re.compile(r'\btemplate\b|\b[A-Z]\w*\s*<\s*\w+\s*\*?\s*>|\bclass\b|&\s*\w+\s*[,)]|\bnamespace\b|\boperator\b')


def build():
    seen, parts = set(), []
    for h in headers():
        text = lm.expand('#include "game/%s"\n' % h, seen)
        if CXX_ONLY.search(text) or ('extern "C"' in text and '__cplusplus' not in text):
            text = '#ifdef __cplusplus\n' + text + '#endif\n'
        parts.append(text)
    return ''.join(parts)


PROTO = re.compile(r'^(?:extern\s+)?([\w\s\*]+?)\s*\b([A-Za-z_]\w*)\s*\(([^;{}()]*)\)\s*;[ \t]*$', re.M)
CLASS_ARG = {'Actor_': 'Actor *', 'Chara_': 'Actor *', 'Layout_': 'Layout *'}


def nparams(args):
    a = args.strip()
    return 0 if a in ('', 'void') else a.count(',') + 1


def one_prototype_each(c):
    """Keep one declaration per function: a typed one when its parameter count agrees
    with the void* version taken from the definition, else that version; and give the
    first parameter of class functions their class type (m2c view only)."""
    found = {}
    for m in PROTO.finditer(c):
        if m.group(1).strip() in ('return', 'else', 'typedef'):
            continue
        found.setdefault(m.group(2), []).append(m)
    drop = set()
    for name, ms in found.items():
        if len(ms) < 2:
            continue
        generic = [m for m in ms if 'void *' in m.group(3) or 'void *' in m.group(1)]
        typed = [m for m in ms if m not in generic]
        ref = generic[-1] if generic else ms[-1]
        keep = next((m for m in typed if nparams(m.group(3)) == nparams(ref.group(3))), ref)
        drop |= {m.start() for m in ms if m is not keep}
    out, last = [], 0
    for m in sorted((m for ms in found.values() for m in ms), key=lambda m: m.start()):
        if m.start() in drop:
            out.append(c[last:m.start()])
            last = m.end()
    out.append(c[last:])
    c = ''.join(out)

    def upgrade(m):
        for pre, t in CLASS_ARG.items():
            if m.group(2).startswith(pre) and re.match(r'\s*void\s*\*', m.group(3)):
                return m.group(0).replace(m.group(3), re.sub(r'^\s*void\s*\*', t, m.group(3), count=1), 1)
        return m.group(0)
    return PROTO.sub(upgrade, c)


def check(text):
    lmrun.WORK = tempfile.mkdtemp(prefix='ctx_', dir=os.environ.get('TMPDIR'))
    out = []
    for flags, body in (('-O2', text), ('-O2 CPP', 'extern "C" {\n' + text + '\n}\n')):
        o, log = lmrun.compile_src(body + '\nint m2ctx_probe;\n', flags, 'ctx')
        errs = re.findall(r'error \d+: ([^\n]*)', log.replace('\r', ''))
        out.append((flags, errs))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default=os.path.join('build', 'ctx.h'))
    ap.add_argument('--check', action='store_true')
    a = ap.parse_args()
    text = build()
    os.makedirs(os.path.dirname(a.out) or '.', exist_ok=True)
    open(a.out, 'w').write(text)
    print('%s: %d headers, %d lines' % (a.out, len(headers()), text.count('\n')))
    import subprocess
    pre = subprocess.run(['cpp', '-P', '-undef', '-D__STDC__', '-'], input=text, capture_output=True, text=True)
    m2c_out = os.path.splitext(a.out)[0] + '.m2c.h'
    if pre.returncode:
        print('cpp failed:', pre.stderr[-300:])
    else:
        c = pre.stdout
        tags = set(re.findall(r'\bstruct\s+(\w+)', c)) | set(re.findall(r'\bunion\s+(\w+)', c))
        have = set(re.findall(r'\btypedef\s+(?:struct|union)\s+\w*\s*(?:\{[^}]*\})?\s*(\w+)\s*;', c, re.S))
        have |= set(re.findall(r'\}\s*(\w+)\s*;', c))
        fwd = ''.join('typedef %s %s %s;\n' % ('union' if re.search(r'\bunion\s+%s\b' % x, c) else 'struct', x, x)
                      for x in sorted(tags - have))
        open(m2c_out, 'w').write(fwd + one_prototype_each(c))
        print('%s: preprocessed C view for m2c' % m2c_out)
    if a.check:
        for flags, errs in check(text):
            print(flags, 'OK' if not errs else '%d errors' % len(errs))
            for e in errs[:20]:
                print('  ', e)


if __name__ == '__main__':
    main()
