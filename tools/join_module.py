#!/usr/bin/env python3
"""Join the one-function sources of a module into one file, in address order.

A function that only matches alone keeps its own file, in the same folder. Declarations, types and
helpers that several sources share are written once; a private type or helper whose name means
something else in another source gets the function's name in front.

  python3 tools/join_module.py --dry FieldTrigger      try it, write nothing
  python3 tools/join_module.py FieldTrigger Actor      write src/<folder>/<Module>.cpp
  python3 tools/join_module.py --again Actor           after changing a function that stayed alone

symbols/folders.tsv says which folder and file a function belongs to: REGEX, folder, file.
When the vector helpers of several flavours meet in one file, each function says which it uses.
"""
import argparse
import collections
import copy
import json
import os
import re
import subprocess

import lm
import lmrun
import adopt_vectors
import matches
import module_headers as mh
import readability

ROOT = matches.ROOT
SNC = 'SNC 1.2.7503.0'
CPP = '-O2 CPP'
CPP3 = '-O3 CPP'
OPTS = [CPP]
TYPE = re.compile(r'^(?:typedef\s+|extern\s+)?(?:const\s+)?(?:struct|class|union|enum)\b')
Chunk = collections.namedtuple('Chunk', 'kind name text c')


def end_of(t, i):
    """End of the top-level item that starts at i."""
    depth = par = 0
    body = False
    while i < len(t):
        ch = t[i]
        if t.startswith('//', i):
            i = t.index('\n', i)
            continue
        if ch in '"\'':
            j = i + 1
            while t[j] != ch:
                j += 2 if t[j] == '\\' else 1
            i = j + 1
            continue
        if ch == '(':
            par += 1
        elif ch == ')':
            par -= 1
        elif ch == '{':
            depth += 1
            body = True
        elif ch == '}':
            depth -= 1
            if not depth and not par:
                m = re.match(r'\s*;', t[i + 1:])
                if m:
                    return i + 1 + m.end()
                if not re.match(r'\s*(?:__attribute__\s*\(\([^;]*?\)\)\s*)?[\w*]*[\w\s*,\[\]]*(?:__attribute__\s*\(\([^;]*?\)\)\s*)?(?:=[^;]*)?;', t[i + 1:]) or not TYPED:
                    return i + 1
        elif ch == ';' and not depth and not par:
            return i + 1
        i += 1
    return i


TYPED = False


def name_of(text):
    """(kind, name) of a top-level item."""
    code = re.sub(r'(?m)^\s*//.*\n?', '', text).strip()
    if code.startswith('#'):
        m = re.match(r'#\s*(\w+)\s+(\w+)', code)
        return ('macro', m.group(2)) if m else ('macro', code)
    if code.startswith('using namespace'):
        return 'using', code
    head = code.split('{')[0]
    if code.startswith('typedef'):
        m = re.search(r'\(\s*(?:\w+::)?\*\s*(\w+)\s*\)', head) if '{' not in code else None
        m = m or re.match(r'typedef [\w *]+?(\w+)\([^()]*\);$', code)
        m = m or re.search(r'(\w+)\s*(?:\[[^\]]*\]\s*)*(?:__attribute__\s*\(\(.*?\)\)\s*)?;$', code)
        return 'type', m.group(1)
    code2 = re.sub(r'__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)', '', code)
    head = code2.split('{')[0]
    m = re.match(r'(?:template\s*<[^{;]*?>\s*)?(?:struct|class|union|enum)\s+(\w+)\s*(?::[^{;]*)?([{;])', code2)
    if m:
        return ('type' if m.group(2) == '{' else 'forward'), m.group(1)
    m = re.match(r'(?:extern )?(?:const )?(?:struct|union)\s*\{.*\}\s*(\w+)[^{}]*;$', code2, re.S)
    if m:
        return 'var', m.group(1)
    if re.match(r'enum\s*\{', code2):
        return 'type', 'enum ' + re.sub(r'\s', '', code2)[:40]
    if '{' in code2 and '(' in head and '=' not in re.sub(r'operator\s*[^\s\w(]+', '', head).split('(')[0]:
        m = re.search(r'(operator\s*(?:[^\s\w(]+|\w+(?:\[\])?)|(?:\w+::)*~?\w+)\s*\(', head)
        return 'func', m.group(1).replace(' ', '')
    m = re.search(r'\(\s*\*\s*(\w+)\s*(?:\[[^\]]*\])?\s*\)\s*\(', code2) or re.search(r'(\w+)\s*\(', code2)
    if m and '(' in code2.split('=')[0]:
        return 'proto', m.group(1)
    m = re.search(r'(\w+)\s*(?:\[[^;]*)?(?:=.*)?;$', code2, re.S)
    if m:
        return 'var', m.group(1)
    raise ValueError('cannot read: ' + code[:60])


def chunks(t, c=False):
    global TYPED
    out = []
    i = 0
    while True:
        m = re.compile(r'\s*').match(t, i)
        i = m.end()
        if i >= len(t):
            return out
        start = i
        while t.startswith('//', i):
            i = re.compile(r'\s*').match(t, t.index('\n', i)).end()
        m = re.compile(r'(extern "C"|namespace)\s*\{').match(t, i)
        if m:
            depth = 1
            j = m.end()
            while depth:
                depth += (t[j] == '{') - (t[j] == '}')
                j += 1
            out += chunks(t[m.end():j - 1], c or m.group(1) != 'namespace')
            i = j
            continue
        if t[i] == '#':
            j = i
            while True:
                e = t.find('\n', j)
                e = len(t) if e < 0 else e
                if t[e - 1] != '\\':
                    break
                j = e + 1
            text = t[start:e]
            if re.match(r'#\s*(?:if|else|endif|elif|pragma)', t[i:e]):
                raise ValueError('directive ' + t[i:e])
            i = e
            out.append(Chunk(*name_of(text), text, False))
            continue
        if t[i] == ';':
            i += 1
            continue
        TYPED = bool(TYPE.match(t[i:i + 40]))
        cc = c
        m = re.compile(r'extern "C"\s+').match(t, i)
        if m:
            cc = True
        e = end_of(t, i)
        text = t[start:e]
        if m:
            text = text.replace(m.group(0), 'extern ' if not re.match(r'extern\b', t[m.end():]) else '', 1)
        i = e
        kind, name = name_of(text)
        out += [Chunk(kind, name_of(x)[1], x, cc) for x in (one_each(text) if kind == 'var' else [text])]


def one_each(text):
    """extern T a[1], *b; -> extern T a[1]; and extern T *b;"""
    m = re.match(r'(extern (?:const |volatile |unsigned |signed |struct )*\w+(?: (?:int|char|short|const))*)\s*([ *][^;={(]*,[^;={(]*);$', text.strip())
    return ['%s %s;' % (m.group(1), x.strip()) for x in m.group(2).split(',')] if m else [text]


def tidy(text, file):
    """Sort the includes, the file's own header first, and put strings and state functions on shared lines."""
    incs = re.findall(r'(?m)^#include[^\n]*\n', text)
    own = '#include "game/%s.h"\n' % mh.snake(file)
    rest = text[text.rindex(incs[-1]) + len(incs[-1]):]
    text = ''.join(sorted(set(incs), key=lambda x: (x != own, x))) + rest
    m = re.search(r'extern "C" \{\n(.*?)\n\}\n', text, re.S)
    if not m:
        return text
    groups, other = {}, []
    for d in m.group(1).split('\n'):
        w = re.match(r'(extern (?:const )?(?:char(?= s_)|ScreenStateFunc(?= \w+_method;))) (\w+(?:\[\d*\])?);$', d)
        if w:
            groups.setdefault(w.group(1), []).append(w.group(2))
        else:
            other.append(d)
    lines = other + ['%s %s;' % (k, ', '.join(v)) for k, v in groups.items()]
    return text[:m.start(1)] + '\n'.join(lines) + text[m.end(1):]


def formatted(text):
    r = subprocess.run(['clang-format', '--style=file', '--assume-filename=a.cpp'], input=text, capture_output=True, text=True,
                       cwd=ROOT)
    return text if r.returncode else r.stdout


def key(text):
    return re.sub(r'\s+', ' ', re.sub(r'(?m)//.*$', '', text)).replace('extern ', '').strip()


def args_of(text):
    """Parameter types of a helper, to tell overloads from clashes."""
    m = re.search(r'\(((?:[^()]|\([^()]*\))*)\)', text[text.find(name_of(text)[1]):] if 'operator' not in text else text)
    if not m:
        return ''
    return re.sub(r'\s+', '', ','.join(re.sub(r'\b\w+\s*(?:=.*)?$', '', p.strip()) or p for p in m.group(1).split(',')))


class Source:
    def __init__(self, path, text=None, addr=0):
        self.path = path
        self.addr = addr
        self.name = os.path.splitext(os.path.basename(path))[0]
        self.read(text or open(ROOT + '/' + path).read())
        while True:
            used = [x for x in self.items if x.kind in ('func', 'using') or x.name.startswith('enum ')
                    or any(re.search(r'\b%s\b' % re.escape(x.name), y.text) for y in self.items if y is not x)]
            if len(used) == len(self.items):
                break
            self.items = used
        if not any(x.kind == 'func' and x.name == self.name for x in self.items):
            raise ValueError('function not found')

    def read(self, t):
        t = re.sub(r'#ifdef __cplusplus\s*\nextern "C" \{\s*\n#endif', 'extern "C" {', t)
        t = re.sub(r'#ifdef __cplusplus\s*\nextern "C" \{\s*\n#else\n[^#]*#endif', 'extern "C" {', t)
        t = re.sub(r'#ifdef __cplusplus\s*\n\}\s*\n#endif', '}', t)
        self.incs = re.findall(r'(?m)^#include[^\n]*', t)
        self.items = chunks(re.sub(r'(?m)^#include[^\n]*\n?', '', t))
        self.own_types = self.own_decls = True
        self.flavour = ''
        for x in list(self.items):
            m = re.match(r'using namespace (\w+);', x.text)
            if m:
                self.flavour = m.group(1)
                self.items.remove(x)


def explode(path, addr):
    """One source for every function of a joined file: the function and what stands in front of it."""
    names = {matches.name_at()[a]: a for a in matches.every(addr)}
    whole = Source.__new__(Source)
    whole.read(open(ROOT + '/' + path).read())
    out, items = [], []
    for x in whole.items:
        items.append(x)
        if x.kind == 'func' and x.name in names:
            s = copy.copy(whole)
            s.path, s.name, s.addr, s.items = path, x.name, names[x.name], items
            out.append(s)
            items = []
    if len(out) != len(names):
        raise ValueError('functions missing in ' + path)
    return out


HAVE = {}


def header_names(incs):
    """What a set of includes defines: types, macros and inline functions."""
    k = tuple(incs)
    if k not in HAVE:
        t = lm.expand('\n'.join(incs) + '\n')
        n = set(re.findall(r'(?m)^(?:typedef )?(?:struct|class|union|enum) (?:__attribute__\S+ )?(\w+)[^;\n]*(?:\{|$)', t))
        n |= set(re.findall(r'(?m)^\} ?(\w+);', t)) | set(re.findall(r'(?m)^typedef (?!(?:struct|union|class) \w+ \w+;)[^{\n]*?(\w+);', t))
        macros = set(re.findall(r'(?m)^#define (\w+)', t))
        inl = set(re.findall(r'(?m)^(?:static )?inline [\w *&<>]*?\b(\w+)\(', t))
        for a, _ in re.findall(r'(?m)^VEC3_(?:OPS|OPS_PLAIN|COPY)\((\w+), (\w+)\)', t):
            inl |= {'Add', 'Sub', 'Scale', 'Normalize', 'Length', 'LengthSquared', 'Dot', 'Normalized', 'Copy'}
        protos = set(re.findall(r'(?m)^[A-Za-z_][\w *&]*?\b(\w+)\([^{};]*\);', t))
        for names in re.findall(r'(?m)^extern (?!"C")[\w ]+?([ *]\w+(?:\[[^;\n]*\])*(?:, \**\w+(?:\[\w*\])*)*);', t):
            protos |= set(re.findall(r'\b[A-Za-z_]\w*', re.sub(r'\[[^\]]*\]', '', names)))
        HAVE[k] = n, macros, inl, protos
    return HAVE[k]


def rename_in(items, old, new, main=''):
    """main: the function whose header prototype has the shared type called old; it keeps that and casts."""
    word = re.compile(r'(?<![.>\w])%s\b' % re.escape(old))
    out = []
    for x in items:
        if x.kind == 'func' and x.name == main and word.search(x.text.split('{')[0]):
            cut = x.text.index('{') + 1
            head, body, local = x.text[:cut], word.sub(new, x.text[cut:]), ''
            for m in reversed(list(re.finditer(r'((?:const )?)(?:struct )?%s (\*+)\s*(\w+)(?=\s*[,)])' % re.escape(old), head))):
                given = m.group(3) + 'Arg'
                head = head[:m.start(3)] + given + head[m.end(3):]
                kind = m.group(1) + new + ' ' + m.group(2)
                local = '\n    %s%s = (%s)%s;' % (kind, m.group(3), kind, given) + local
            out.append(x._replace(text=head + local + body))
        else:
            out.append(Chunk(x.kind, new if x.name == old else x.name, word.sub(new, x.text), x.c))
    return out


def prefix(source, old, taken):
    tail = source.name.split('_', 1)[-1].replace('_', '')
    new = old[0].upper() + old[1:] if len(old) > 2 else 'View' if old[0] in 'STUVOPQ' else old.upper()
    new = tail + new
    while new in taken:
        new += '2'
    return new


def shared_decl(x, decls):
    """The declaration the file already has for the same thing."""
    return decls[x.name] if x.kind in ('proto', 'var') and x.name in decls else x


def scoped(x, flavour):
    """Say inside a function which flavour of the vector helpers it uses."""
    if x.kind != 'func' or not re.search(r'Vec3|Pos3', x.text):
        return x
    i = x.text.index('{') + 1
    return x._replace(text=x.text[:i] + '\n    using namespace %s;' % flavour + ('\n' if x.text[i] != '\n' else '') + x.text[i:])


STATE = {}


def join(sources, among=None):
    """The joined text, and for every line of its body the source it comes from.

    among: the names already taken in the file these sources are meant for."""
    incs = list(dict.fromkeys(i for s in sources for i in s.incs))
    types, macros, inl, protos = header_names(incs)
    seen, sigs = ({}, {}) if among is None else map(dict, among)
    decls = STATE.get('decls', {}) if among is not None else {}
    top, body = [], []
    flavours = {s.flavour for s in sources if s.flavour}
    if len(flavours) == 1:
        incs.append('\nusing namespace %s;' % list(flavours)[0])
    private = set()
    for s in sources:
        items = s.items
        if s.flavour and len(flavours) > 1:
            items = [scoped(x, s.flavour) for x in items]
        if not s.own_decls:
            items = [shared_decl(x, decls) for x in items if x.kind not in ('proto', 'var') or x.name not in protos]
        for x in list(items):
            if x.name == s.name and x.kind in ('func', 'proto'):
                continue
            clash = False
            if x.kind == 'type':
                clash = x.name in types or x.name in seen and seen[x.name] != ('type', key(x.text))
            elif x.kind == 'func' and re.match(r'\w+$', x.name) and x.name != 'operator':
                sig = (x.name, args_of(x.text))
                clash = x.name in inl or sig in sigs and sigs[sig] != key(x.text) or seen.get(x.name, ('func',))[0] != 'func'
            elif x.kind == 'macro' and x.text.lstrip().startswith('#define'):
                clash = x.name in macros or x.name in seen and seen[x.name] != ('macro', key(x.text))
            if clash and x.kind == 'type' and not s.own_types and x.name in types:
                items = [y for y in items if y is not x and not (y.kind == 'forward' and y.name == x.name)]
                continue
            if clash:
                new = prefix(s, x.name, set(seen) | types | inl)
                items = rename_in(items, x.name, new, s.name if x.kind == 'type' and x.name in types and s.name in protos else '')
        for x in items:
            k = key(x.text)
            if x.kind in ('type', 'forward') and x.name not in types:
                private.add(x.name)
            if x.kind == 'type':
                if among is None and seen.get(x.name) == ('type', k):
                    continue
                seen[x.name] = ('type', k)
            elif x.kind == 'func' and x.name != s.name:
                sig = (x.name, args_of(x.text))
                if among is None and sigs.get(sig) == k:
                    continue
                sigs[sig] = k
                seen.setdefault(x.name, ('func', k))
            elif x.kind in ('proto', 'var', 'forward', 'macro'):
                if among is None and (x.kind, k, x.c) in seen:
                    continue
                seen[(x.kind, k, x.c)] = 1
                if x.kind == 'macro':
                    seen[x.name] = ('macro', k)
                elif among is None and ',' not in re.sub(r'\(.*', '', x.text):
                    decls.setdefault(x.name, x)
                early = x.c and x.kind in ('proto', 'var') and not private & set(re.findall(r'\w+', x.text))
                if early:
                    top.append((s, x))
                    continue
            body.append((s, x))
    if among is None:
        STATE['names'] = seen, sigs
        STATE['decls'] = decls
    out = []
    if top:
        out.append((None, 'extern "C" {\n'))
        out += [(s, x.text.strip() + '\n') for s, x in top]
        out.append((None, '}\n\n'))
    opened = False
    for s, x in body:
        wrap = x.c and (x.kind in ('proto', 'var') or x.kind == 'func' and x.name == s.name and x.name not in protos)
        if wrap != opened:
            out.append((None, 'extern "C" {\n' if wrap else '}\n\n'))
            opened = wrap
        out.append((s, x.text.strip() + ('\n' if x.kind in ('proto', 'var', 'forward', 'macro') else '\n\n')))
    if opened:
        out.append((None, '}\n'))
    text, owner = '', []
    for s, t in out:
        text += t
        owner += [s] * t.count('\n')
    return '\n'.join(incs) + '\n\n', text.rstrip() + '\n', owner


def attempt(sources):
    """(text, sources that do not fit, why)"""
    head, body, owner = join(sources)
    full = lm.expand(head + body)
    skip = full.count('\n') - body.count('\n')
    obj, log = lmrun.compile_src(full, OPTS[0], 'p')
    text = head + body
    if not obj:
        bad = {}
        for line, msg in re.findall(r'(?m)^.*?\((\d+)(?:,\d+)?\)\s*:?\s*(error[^\n]*(?:\n[^\n]*)?)', log):
            k = int(line) - skip - 1
            if 0 <= k < len(owner) and owner[k]:
                bad.setdefault(owner[k].name, msg.replace('\n', ' ')[:140])
        if not bad:
            return text, None, log[-600:]
        return text, bad, ''
    bad = {}
    for s in sources:
        if not adopt_vectors.same(obj, s.name, text):
            bad[s.name] = 'code differs'
    return text, bad, ''


def settle(sources, log):
    """The largest set found that matches when joined, its text, and the reasons for the others."""
    out = {}
    text = ''
    while sources:
        text, bad, why = attempt(sources)
        if bad is None:
            # an error in the headers: leave out the sources one half at a time
            if len(sources) == 1:
                return [], '', {sources[0].name: why}
            h = len(sources) // 2
            a, ta, oa = settle(sources[:h], log)
            return a, ta, {**out, **oa, **{s.name: 'header clash ' + why[:200] for s in sources[h:]}}
        if not bad:
            break
        out.update(bad)
        sources = [s for s in sources if s.name not in bad]
    return sources, text, out


# keep private types, keep private declarations
MODES = (True, True), (True, False), (False, False)


def adapt(s, good, mode):
    """The source as it can stand in a file with the good ones: other names for private types, casts where needed."""
    join(good)
    s = Source(s.path, addr=s.addr)
    s.own_types, s.own_decls = mode
    s.incs = list(dict.fromkeys([i for x in good for i in x.incs] + s.incs))
    head, body, _ = join([s], STATE['names'])
    ok, text, why = mh.settle(s.name, head + body, OPTS[0])
    return (Source(s.path, text, s.addr) if ok else None), why


def agree(sources):
    """Where a source declares a function that another one defines, and no header has it, use the definition's prototype."""
    heads = {}
    for s in sources:
        protos = header_names(s.incs)[3]
        own = {x.name for x in s.items if x.kind in ('type', 'forward')}
        for x in s.items:
            if x.kind == 'func' and x.name == s.name and x.name not in protos:
                head = re.sub(r'^\s*(?:extern )?(?:"C" )?', '', x.text[:x.text.index('{')].strip())
                if not own & set(re.findall(r'\w+', head)) and 'static' not in head:
                    heads[x.name] = s, 'extern ' + head + ';'
    out = []
    for s in sources:
        new, incs = [], list(s.incs)
        for x in s.items:
            d, head = heads.get(x.name, (s, '')) if x.kind == 'proto' else (s, '')
            if d is not s and key(head) != key(x.text):
                x = x._replace(text=head)
                incs += [i for i in d.incs if i not in incs]
            new.append(x)
        if new != s.items:
            c = copy.copy(s)
            c.items, c.incs = new, incs
            head, body, _ = join([c])
            ok, text, _ = mh.settle(s.name, head + body, OPTS[0])
            if ok:
                try:
                    s = Source(s.path, text, s.addr)
                except ValueError:
                    pass
        out.append(s)
    return out


def grow(good, text, left, log):
    """Try the rejected ones again, one by one, with their own declarations and then with the shared ones."""
    for s in left:
        for mode in MODES:
            try:
                new, why = adapt(s, good, mode)
            except ValueError as e:
                new, why = None, str(e)
            if not new:
                if mode == MODES[1]:
                    log[s.name] = why[:120] + ' (before: %s)' % log.get(s.name, '')
                continue
            trial = sorted(good + [new], key=lambda x: x.addr)
            t, bad, why = attempt(trial)
            if bad == {}:
                good, text = trial, t
                log.pop(s.name, None)
                break
            log[s.name] = 'adapted, but ' + (why[-200:] if bad is None else '; '.join('%s: %s' % x for x in list(bad.items())[:2]))
    return good, text


def folders():
    out = []
    for line in open(ROOT + '/symbols/folders.tsv'):
        p = line.split('#')[0].split()
        if len(p) >= 2:
            out.append((re.compile(p[0] + r'(?:_|$)'), p[1], p[2] if len(p) > 2 else ''))
    return out


def place(name, table):
    """(folder, file) for a function."""
    for rx, folder, file in table:
        if rx.match(name):
            base = name.split('_')[0]
            return folder, re.sub(r'(?:Task)?(?:State|Global)$', '', base) if file == '=' else file or base
    return '', name.split('_')[0]


LIB_FOLDERS = 'libc', 'libgcc', 'gu', 'libs', 'cri', 'vfpu'


def gather(table, again=False):
    groups = collections.defaultdict(list)
    for p, r in matches.load().items():
        if readability.is_game(p, r[0]) and p.split('/')[1] not in LIB_FOLDERS and (again or len(matches.every(r[0])) == 1):
            groups[place(matches.name_at().get(int(r[0]), os.path.splitext(os.path.basename(p))[0]), table)].append((r[0], p, r[1], r[2]))
    return groups


def options(rows):
    joined = [o for a, _, _, o in rows if len(matches.every(a)) > 1]
    return joined or ((CPP, CPP3) if any(o == CPP3 for _, _, _, o in rows) else (CPP,))


def work(job):
    (folder, file), rows = job
    log, srcs, alone = {}, [], []
    for a, p, comp, opts in sorted(rows):
        if len(matches.every(a)) > 1:
            srcs += explode(p, a)
            continue
        if comp != SNC or opts not in (CPP, '-O2', '-O3 CPP'):
            alone.append(p)
            log[p] = opts
            continue
        try:
            srcs.append(Source(p, addr=a))
        except (ValueError, AttributeError, IndexError) as e:
            alone.append(p)
            log[p] = str(e)
    if len(srcs) < 2:
        return folder, file, '', [], alone + [s.path for s in srcs], log, CPP
    best = None
    # some loops need -O3, and most of what matches with -O2 matches with -O3 too
    for opts in options(rows):
        OPTS[0] = opts
        why = {}
        srcs = agree(srcs)
        good, text, bad = settle(srcs, why)
        why.update(bad)
        if good:
            good, text = grow(good, text, [s for s in srcs if s not in good], why)
        if not best or len(good) > len(best[0]):
            best = good, text, why, opts
    good, text, why, opts = best
    log.update(why)
    left = [s for s in srcs if s.name not in {g.name for g in good}]
    if len(good) < 2:
        return folder, file, '', [], [s.path for s in srcs] + alone, log, CPP
    for new in (formatted(tidy(text, file)), formatted(text), text):
        obj, _ = lmrun.compile_src(lm.expand(new), opts, 'p')
        if obj and all(adopt_vectors.same(obj, s.name, new, data=True) for s in good):
            break
    else:
        log['format'] = 'a jump table or constant differs'
    text = new
    return folder, file, text, [(int(s.addr), s.path) for s in good], alone + [s.path for s in left], log, opts


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('modules', nargs='*')
    ap.add_argument('--again', action='store_true', help='add what is still alone to the joined files')
    ap.add_argument('--dry', action='store_true')
    ap.add_argument('--save', default='', help='folder for the results, to write them later with --apply')
    ap.add_argument('--apply', nargs='*', help='write these results')
    a = ap.parse_args()
    for f in a.apply or []:
        write(json.load(open(f)))
    if a.apply:
        return
    table = folders()
    jobs = [(k, v) for k, v in sorted(gather(table, a.again).items(), key=lambda x: -len(x[1]))
            if not a.modules or k[1] in a.modules or any(re.fullmatch(m, k[1]) for m in a.modules)]
    n = alone_n = 0
    for job in mh.pool(work, jobs, 1):
        folder, file, text, good, alone, log, opts = job
        n += len(good)
        alone_n += len(alone)
        print('%s/%s: %d joined, %d alone' % (folder, file, len(good), len(alone)), flush=True)
        for k, v in log.items():
            if k == 'format' or len(alone) != len(set(alone)) or any(p.endswith('/%s.cpp' % k) or p == k for p in alone):
                print('   ', os.path.basename(k), '|', v.replace('\n', ' ')[:170], flush=True)
        if a.save:
            json.dump(job, open(os.path.join(a.save, file + '.json'), 'w'))
        if not a.dry:
            write(job)
    print(n, 'joined', alone_n, 'alone')


def write(job):
    """Put a joined file in the tree and move the functions that stay alone next to it."""
    folder, file, text, good, alone, _, opts = job
    rows = matches.load()
    fit = {x for x, _ in good}
    lost = [x for p in {p for _, p in good} | set(alone) for x in matches.every(rows[p][0])
            if len(matches.every(rows[p][0])) > 1 and x not in fit]
    if lost:
        print('    NOT WRITTEN, these no longer fit in the file they are in:', ' '.join(matches.name_at()[x] for x in sorted(lost)))
        return
    os.makedirs(ROOT + '/src/' + folder, exist_ok=True)
    if good:
        path = 'src/%s/%s.cpp' % (folder, file)
        for p in {p for _, p in good}:
            os.remove(ROOT + '/' + p)
            del rows[p]
        open(ROOT + '/' + path, 'w').write(text)
        rows[path] = (matches.pack([x for x, _ in good]), SNC, opts)
    for p in alone:
        new = 'src/%s/%s' % (folder, os.path.basename(p))
        if new != p:
            os.rename(ROOT + '/' + p, ROOT + '/' + new)
            rows[new] = rows.pop(p)
    matches.save(rows)


if __name__ == '__main__':
    main()
