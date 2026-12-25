#!/usr/bin/env python3
"""Replace local function declarations with a shared header, file by file, keeping only exact matches.

For each source in src/ that declares, defines or calls a function of HEADER: local declarations of these functions are
removed, HEADER is included (in place of the type header given with --base), definitions take the header's parameter types,
and `extern "C"` is dropped where the header already gives it. Where a call then has the wrong pointer type, a needless `(int)` is
removed or the parameter's type is cast; surplus arguments are dropped. A file is written only if it still compiles to the original code.

  python3 tools/adopt_decls.py game/actor_funcs.h --base game/actor.h [--range LO HI] [--dry] [files...]
"""
import argparse
import os
import re
import sys
from multiprocessing import Pool

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import adopt_types
import adopt_vectors
import lm
import lmrun
import matches
import readability

ROWS = matches.load()


def header_decls(header):
    text = open(os.path.join(ROOT, 'include', header)).read()
    out = {}
    for m in re.finditer(r'^([\w ]+?[ *]+)(\w+)\(([^()]*)\);$', text, re.M):
        out[m.group(2)] = (m.group(1), [p.strip() for p in m.group(3).split(',')] if m.group(3) != 'void' else [])
    return out


def pname(param):
    m = re.search(r'(\w+)\s*(?:\[\w*\])?$', param)
    return m.group(1) if m and re.search(r'[\s*]' + m.group(1) + r'\s*(\[\w*\])?$', param) else None


def convert(text, name, decls, header, base):
    names = '|'.join(sorted(decls, key=len, reverse=True))
    decl = re.compile(r'(?:(?<=[;{}\n])|^)[ \t]*(?:extern\s+(?:"C"\s+)?)?(?!return\b|else\b|case\b)(?:(?:const|unsigned|signed|struct)\s+)*\w+(?:\s+\**|\s*\*+\s*)(?:%s)\s*\([^;{}()]*\)[ \t]*;[ \t]*(\n(?=\n*))?' % names)
    if not re.search(r'\b(%s)\b' % names, text):
        return text
    while True:
        new = decl.sub(lambda m: '' if m.group(0).endswith('\n') and (m.start() == 0 or text[m.start() - 1] == '\n') else ('\n' if m.group(0).endswith('\n') else ''), text)
        if new == text:
            break
        text = new
    if name in decls:
        ret, params = decls[name]
        m = re.search(r'^((?:extern "C" )?)[\w ]+?[ *]+%s\(([^()]*)\)(?=\s*\{)' % name, text, re.M)
        if m:
            old = [p.strip() for p in m.group(2).split(',')] if m.group(2).strip() not in ('', 'void') else []
            new = []
            for i, p in enumerate(params):
                o = pname(old[i]) if i < len(old) else None
                new.append(re.sub(r'\w+$', o, p) if o else p)
            text = text[:m.start()] + '%s%s(%s)' % (ret, name, ', '.join(new) or 'void') + text[m.end():]
    text = re.sub(r'(?m)^(.*\bextern "C" \{|[\w "*]+\([^()]*\);)(?=\w)', r'\1 ', text)
    text = re.sub(r'^typedef struct Actor Actor;\n|^struct Actor;\n', '', text, flags=re.M)
    text = re.sub(r'extern "C" \{\s*\}\n*', '', text)
    text = re.sub(r'(extern "C" \{)\n\n+', r'\1\n', text)
    inc = '#include "%s"\n' % header
    if inc not in text:
        old = '#include "%s"\n' % base if base else None
        if old and old in text:
            text = text.replace(old, inc)
        else:
            last = list(re.finditer(r'^#include .*\n', text, re.M))
            text = text[:last[-1].end()] + inc + text[last[-1].end():] if last else inc + '\n' + text
    return re.sub(r'\n{3,}', '\n\n', text)


def arg_end(line, i):
    depth = 0
    for j in range(i, len(line)):
        if line[j] in '([{':
            depth += 1
        elif line[j] in ')]}':
            if depth == 0:
                return j
            depth -= 1
        elif line[j] in ',;' and depth == 0:
            return j
    return len(line)


def cast(expr, want):
    m = re.fullmatch(r'\((\((?:int|char \*|void \*|unsigned int)\).*)\)', expr)
    if m:
        expr = m.group(1)
    m = re.fullmatch(r'\((?:int|char \*|void \*|unsigned int)\)\s*(\(*&?[\w>.\[\]()-]+)', expr)
    if m and '*' in want:
        inner = m.group(1)
        return inner[1:-1] if re.fullmatch(r'\([\w>.&-]+\)', inner) else inner
    simple = re.fullmatch(r'[&*]?[\w>.\[\]-]+(\(.*\))?|\(.*\)', expr) and not re.search(r'\w-(?!>)', expr)
    return '(%s)%s' % (want, expr if simple else '(%s)' % expr)


def fix(text, log):
    """Edit the calls the compiler rejects; None when there is nothing it knows how to fix."""
    lines = text.split('\n')
    shift = lm.expand(text).count('\n') - text.count('\n')
    done = set()
    errors = re.findall(r'\((\d+),(\d+)\): error (\d+): ([^\n]*)', log)
    for ln, col, code, msg in sorted(errors, key=lambda e: (-int(e[0]), -int(e[1]))):
        i, c = int(ln) - shift - 1, int(col)
        if not 0 <= i < len(lines) or (i, c) in done or c >= len(lines[i]):
            continue
        done.add((i, c))
        line = lines[i]
        if line.startswith('#'):
            continue
        m = re.search(r'(?:of type|entity of type) "([^"]+)"$', msg.strip())
        if code in ('1297', '0145', '0515') and m:
            c += len(re.match(r'\s*(?:=(?!=)\s*)?', line[c:]).group(0))
            end = arg_end(line, c)
            want = re.sub(r' C$', '', m.group(1))
            if line[c:].startswith('(%s)' % want):
                continue
            if want in ('void',) or '(*)' in want and not re.fullmatch(r'&?\w+', line[c:end].strip()):
                continue
            lines[i] = line[:c] + cast(line[c:end], want) + line[end:]
        elif code == '0415' and re.search(r'from "LayoutColor" to "(?:unsigned )?int"', msg):
            c += len(re.match(r'\s*(?:=(?!=)\s*)?', line[c:]).group(0))
            end = arg_end(line, c)
            if re.fullmatch(r'[\w.>\[\]-]+(?:\(.*\))?', line[c:end].strip()):
                lines[i] = line[:end] + '.word' + line[end:]
        elif code == '0417' and re.search(r'from "(?:unsigned )?int" to "LayoutColor"', msg):
            c += len(re.match(r'\s*(?:=(?!=)\s*)?', line[c:]).group(0))
            end = arg_end(line, c)
            new = re.sub(r'^\*\((?:unsigned )?int \*\)&(\w+)$|^(\w+)\.word$', lambda k: k.group(1) or k.group(2), line[c:end].strip())
            if new != line[c:end].strip():
                lines[i] = line[:c] + new + line[end:]
        elif code == '1292':
            start = line.rfind(',', 0, c)
            if line[:c].rstrip().endswith('('):
                start = len(line[:c].rstrip())
            depth, j = 0, c
            while j < len(line) and not (line[j] == ')' and depth == 0):
                depth += (line[j] == '(') - (line[j] == ')')
                j += 1
            lines[i] = line[:start] + line[j:]
    new = '\n'.join(lines)
    return new if new != text else None


def job(a):
    path, header, base, dry = a
    full = os.path.join(ROOT, path)
    text = open(full).read()
    name = os.path.splitext(os.path.basename(path))[0]
    new = convert(text, name, header_decls(header), header, base)
    if new == text:
        return path, None, ''
    flags = matches.flagset(*ROWS[path][1:])
    for _ in range(6):
        ok, msg = adopt_types.compare(name, new, flags)
        if ok or not msg.startswith('compile'):
            break
        fixed = fix(new, lmrun.compile_src(lm.expand(new), flags, 'p')[1])
        if fixed is None:
            break
        new = fixed
    if ok and not dry:
        open(full, 'w').write(new)
    return path, ok, msg


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('header')
    ap.add_argument('--base')
    ap.add_argument('--range', nargs=2)
    ap.add_argument('--dry', action='store_true')
    ap.add_argument('files', nargs='*')
    a = ap.parse_args()
    lo, hi = [int(x, 16) for x in a.range] if a.range else (0, 1 << 32)
    names = re.compile(r'\b(%s)\b' % '|'.join(header_decls(a.header)))
    files = a.files or [f for f, r in ROWS.items() if readability.is_game(f, r[0]) and lo <= r[0] < hi and names.search(open(os.path.join(ROOT, f)).read())]
    good = 0
    with Pool(12, initializer=adopt_vectors.start) as pool:
        for path, ok, msg in pool.imap_unordered(job, [(f, a.header, a.base, a.dry) for f in sorted(files)], chunksize=2):
            if ok:
                good += 1
            elif ok is not None:
                print(path, msg[:150])
    print(good, 'of', len(files), 'files converted')


if __name__ == '__main__':
    main()
