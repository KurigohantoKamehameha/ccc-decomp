#!/usr/bin/env python3
"""One function header per module, for the whole game.

  scan    collect how every function is declared and defined, and pick one signature for each
  defs    give the definitions in src/ that signature, where they still match; settle on what works
  write   write include/game/<module>_funcs.h
  adopt   replace the declarations in every source by those headers, where it still matches

The state between the steps is kept in build/module_headers.json.

  python3 tools/module_headers.py scan defs write adopt [--range LO HI] [--files REGEX]
"""
import argparse
import collections
import json
import multiprocessing as mp
import os
import re
import glob
from concurrent.futures import ProcessPoolExecutor

import adopt_decls
import adopt_types
import adopt_vectors
import lm
import lmrun
import matches
import readability

ROOT = matches.ROOT
STATE = ROOT + '/build/module_headers.json'
INC = ROOT + '/include/game/'
PRIM = set('void char short int long float double unsigned signed bool AnyVec3'.split())
# callers disagree with the definition about these, so each file keeps its own declaration for now
LOCAL = ('Action_GetTargets', 'BattleHud_GetMarkerPos', 'DungeonSelect_GetFloor', 'RenderTask_ApplyCamera')
CPP_OPEN = '#ifdef __cplusplus\nextern "C" {\n#endif\n'
CPP_CLOSE = '#ifdef __cplusplus\n}\n#endif\n'
OLD = ('funcs.h', 'protos.h')
HAND = ('actor_funcs.h', 'actor_mgr_funcs.h', 'layout_funcs.h', 'psp_funcs.h', 'libc_funcs.h')
STD = '''void *memset(void *dst, int value, unsigned int size);
void *memcpy(void *dst, const void *src, unsigned int size);
void *memmove(void *dst, const void *src, unsigned int size);
int memcmp(const void *a, const void *b, unsigned int size);
unsigned int strlen(const char *s);
char *strcpy(char *dst, const char *src);
char *strncpy(char *dst, const char *src, unsigned int size);
char *strcat(char *dst, const char *src);
char *strncat(char *dst, const char *src, unsigned int size);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, unsigned int size);
char *strstr(const char *s, const char *part);
char *strchr(const char *s, int c);
char *strrchr(const char *s, int c);
int sprintf(char *dst, const char *format, ...);
int atoi(const char *s);
double atof(const char *s);
int rand(void);
void srand(unsigned int seed);
double fabs(double x);
double sqrt(double x);
double fmod(double x, double y);
float sinf(float x);
float cosf(float x);
float acosf(float x);
float asinf(float x);
float ceilf(float x);
double floor(double x);'''
HEAD = r'(?m)(?:^|(?<=[;{}]))[ \t]*((?:extern\s+)?(?:"C"\s+)?)((?!return\b|typedef\b|else\b|case\b|goto\b|delete\b|new\b)[A-Za-z_][\w \*&]*?[ \*&])(%s)\s*\(([^{};]*)\)\s*'


def snake(s):
    return re.sub(r'(?<=[a-z0-9])(?=[A-Z])|(?<=[A-Z])(?=[A-Z][a-z])', '_', s).lower()


def camel(s):
    m = re.match(r'[A-Z]+(?=[A-Z][a-z])|[A-Z][a-z0-9]*|[A-Z]+', s)
    return s[:m.end()].lower() + s[m.end():] if m else s


def split(s):
    out, depth, cur = [], 0, ''
    for c in s.replace('->', '\0'):
        depth += (c in '([<') - (c in ')]>')
        if c == ',' and depth == 0:
            out.append(cur)
            cur = ''
        else:
            cur += c
    return [x.strip().replace('\0', '->') for x in out + [cur] if x.strip()]


def squash(t):
    t = re.sub(r'\b(struct|union|enum|extern|register|class)\s+|"C"', '', t)
    t = re.sub(r'\s+', ' ', re.sub(r'\s*([*&])\s*', r' \1', t)).strip()
    t = re.sub(r'(?<=[*&]) (?=[*&])', '', t)
    t = re.sub(r'^(\w+) const\b', r'const \1', t)
    return {'unsigned': 'unsigned int', 'signed': 'int', 'signed int': 'int', 'unsigned long': 'unsigned int', 'long': 'int'}.get(t, t)


def param(p):
    """(type, name) of one parameter; function pointers and arrays keep their text."""
    if '(' in p:
        m = re.search(r'\(\s*\*\s*(\w*)\s*\)', p)
        return ('fp:' + re.sub(r'\s+', ' ', p if not m or not m[1] else p[:m.start(1)] + p[m.end(1):]), m[1] if m else '')
    m = re.match(r'(.*?)(\w*)\s*\[[^\]]*\]$', p)
    if m:
        t, n = param(m[1] + m[2])
        return (t + ('' if t.endswith('*') else ' ') + '*', n)
    m = re.match(r'(.*[\s*&])(\w+)$', p.strip(), re.S)
    if m and m[2] not in PRIM and re.search(r'\w', re.sub(r'\b(const|struct|union|enum)\b', '', m[1])):
        return squash(m[1]), m[2]
    return squash(p), ''


def params(s):
    s = s.strip()
    if s == 'void':
        return []
    if s in ('', '...'):
        return None
    return [param(p) for p in split(s)]


def join(t, n):
    if t.startswith('fp:'):
        return t[3:].replace('(*)', '(*%s)' % n, 1)
    return t + ('' if t.endswith(('*', '&')) or not n else ' ') + n


def proto(name, ret, ps):
    return '%s%s(%s)' % (ret + ('' if ret.endswith(('*', '&')) else ' '), name, ', '.join(join(t, n) for t, n in ps) or 'void')


def unsplit(text):
    """One statement per function where one declares several."""
    def sub(m):
        head = re.match(r'((?:extern\s+)?(?:"C"\s+)?)((?:const |unsigned |signed |struct )*\w+)\s*', m[0])
        items = split(m[0][head.end():].rstrip().rstrip(';'))
        if len(items) < 2 or not all(re.match(r'\**\s*\w+\s*\(', x) for x in items):
            return m[0]
        return '\n'.join('%s%s %s;' % (head[1], head[2], re.sub(r'\s+', ' ', x)) for x in items)
    return re.sub(r'(?m)^(?!typedef|return)(?:extern\s+)?(?:"C"\s+)?(?:const |unsigned |signed |struct )*\w+\s*\**\w+\([^{};]*\)\s*,[^{};=]*;', sub, text)


def tags():
    out = {}
    for h in sorted(glob.glob(INC + '*.h')):
        for m in re.finditer(r'(?m)^(?:typedef )?(struct|union)(?: __attribute__\(\(.*?\)\)\))? (\w+)[^;(]*\{', open(h).read()):
            out.setdefault(m[2], (m[1], os.path.basename(h)))
    return out


def base(t):
    return re.sub(r'\bconst\b|[*& ]', '', t)


class Scan:
    def __init__(self):
        self.rows = matches.load()
        self.tags = tags()
        self.vecs = {t for t, (k, h) in self.tags.items() if h.startswith('vec') or h == 'mat4_axes.h'}
        self.names, seen, bodies = {}, set(), collections.defaultdict(set)
        for p, r in self.rows.items():
            n = os.path.basename(p).rsplit('.', 1)[0]
            if readability.is_game(p, r[0]) and re.match(r'[A-Z]\w*_\w', n):
                self.names[n] = p
                for m in re.finditer(r'(?m)^(?:typedef )?(struct|union)(?: __attribute__\(\(.*?\)\)\))? ([A-Z]\w{3,})[^;(\n]*\n?\{', open(ROOT + '/' + p).read()):
                    if m[2] not in self.tags and re.search('[a-z]', m[2]):
                        seen.add((m[2], m[1]))
                        bodies[m[2]].add(p)
        mods = {n.split('_')[0] for n in self.names}
        both = {n for n, k in seen if k == 'struct'} & {n for n, k in seen if k == 'union'}
        seen = {(n, k) for n, k in seen if n not in both}
        seen = {(n, k) for n, k in seen if n != 'Entry'}
        self.private = {n for n, _ in seen}
        self.tags.update({n: (k, '') for n, k in sorted(seen)})
        self.libs = {os.path.basename(p).rsplit('.', 1)[0] for p, r in self.rows.items() if not readability.is_game(p, r[0])}
        self.libs = {n for n in self.libs if not n.startswith(('func_', 'D_', '__'))}

    def shared(self, t):
        return t.endswith('*') and base(t) in self.tags and base(t) not in self.private

    def known(self, t):
        if t.startswith('fp:'):
            return all(w in PRIM or w in self.tags or w in ('const',) for w in re.findall(r'[A-Za-z_]\w*', t[3:]))
        b = base(re.sub(r'\b(unsigned|signed|short|long|int|char)\b', '', t))
        return b == '' or b in PRIM or b in self.tags

    def pick(self, votes, own):
        """One type for a parameter or result, from a Counter of types and the definition's own type."""
        if own and (own.startswith('fp:') or '&' in own or own in ('float', 'double')):
            return own
        if own and not own.endswith('*') and own not in ('int', 'unsigned int'):
            return own
        ptr = collections.Counter({t: n for t, n in votes.items() if t.endswith('*')})
        named = collections.Counter()
        for t, n in ptr.items():
            if self.shared(t):
                named[base(t) + ' ' + '*' * t.count('*')] += n
        plain = {t.replace('const ', '') for t in ptr if self.known(t) and base(t) != 'void'}
        if own and not own.endswith('*'):
            if not named or sum(named.values()) <= sum(n for t, n in votes.items() if not t.endswith('*')):
                return own
        if own and own.endswith('*'):
            ptr[own] += 1
            if own.startswith('const char ') or self.shared(own):
                return own
            if not named and self.known(own) and base(own) != 'void':
                return own
        if not ptr:
            return own or (votes.most_common(1)[0][0] if votes else 'int')
        const = 'const ' if any(t.startswith('const ') for t in ptr) else ''
        if named:
            if len(named) > 1 and all(base(t) in self.vecs for t in named):
                return const + 'void *'
            return const + named.most_common(1)[0][0]
        if len(plain) == 1:
            return const + plain.pop()
        return const + 'void *'


def collect(sc):
    decl = re.compile(HEAD % r'\w+' + ';')
    votes, defs = collections.defaultdict(list), {}
    everything = set(sc.names) | sc.libs
    files = [p for p, r in sc.rows.items() if readability.is_game(p, r[0])]
    for p in files + ['include/game/' + h for h in OLD if os.path.exists(INC + h)]:
        text = unsplit(open(ROOT + '/' + p).read())
        for m in decl.finditer(text):
            if m[3] in everything:
                votes[m[3]].append((squash(m[2]), params(m[4])))
        n = os.path.basename(p).rsplit('.', 1)[0]
        m = re.search(HEAD % re.escape(n) + r'\{', text)
        if m and n in sc.names:
            defs[n] = (squash(m[2]), params(m[4]) or [])
    fixed = {}
    for h in sorted(glob.glob(INC + '*.h'), key=lambda h: (os.path.basename(h) in HAND, h)):
        if os.path.basename(h) in OLD:
            continue
        for m in decl.finditer(open(h).read()):
            if m[3] in everything:
                fixed[m[3]] = (squash(m[2]), params(m[4]) or [], os.path.basename(h))
    fixed = {n: v for n, v in fixed.items() if n not in defs or sc.known(v[0]) and all(sc.known(x[0]) for x in v[1])}
    return votes, defs, fixed


def kinds(ps):
    return ''.join('f' if (t[0] if isinstance(t, (list, tuple)) else t) in ('float', 'double') else 'i' for t in ps)


def order(have, want):
    """Where each argument of kinds want sits among those of kinds have (floats and integers use separate registers)."""
    if have == want or sorted(have) != sorted(want):
        return None
    spots = {k: [i for i, c in enumerate(have) if c == k] for k in 'fi'}
    return [spots[c].pop(0) for c in want]


FORWARD = [['int', x] for x in 'abcd']


def signature(sc, name, votes, own):
    known = [v for v in votes if v[1] is not None]
    if own and [list(x) for x in own[1]] == FORWARD:
        real = [v for v in known if [t for t, _ in v[1]] != ['int'] * 4]
        if real or votes and not known:
            own = (own[0], own[1][:max([len(v[1]) for v in real], default=0)])
            known = real
    shape = kinds(own[1]) if own else (collections.Counter(kinds(v[1]) for v in known).most_common(1)[0][0] if known else '')
    known = [(v[0], [v[1][i] for i in o]) if o else v for v in known for o in [order(kinds(v[1]), shape)]]
    n = len(own[1]) if own else (collections.Counter(len(v[1]) for v in known).most_common(1)[0][0] if known else 0)
    have = n
    if own and known:
        real = [len(v[1]) for v in known if [x for x, _ in v[1]] != ['int'] * 4]
        n = max(n, min(real, default=0))
    out, used = [], set()
    for i in range(n):
        c = collections.Counter(v[1][i][0] for v in known if i < len(v[1]))
        t = sc.pick(c, own[1][i][0] if i < have and own else None)
        names = [own[1][i][1]] if own and i < have else []
        names += [v[1][i][1] for v in known if i < len(v[1])] if not own or i >= have else []
        names = [x for x in names if len(x) > 2 and not re.match(r'(arg|param|p|a|unk|temp)_?\d+$', x)]
        nice = names[0] if names else (camel(base(t)) if sc.shared(t) and base(t) not in sc.vecs else (own[1][i][1] if own and i < have else 'arg%d' % i if own else ''))
        while nice in used:
            nice += '2'
        if nice:
            used.add(nice)
        out.append([t, nice])
    rets = collections.Counter(v[0] for v in votes)
    if own:
        ret = own[0]
        if ret in ('int', 'unsigned int') or ret.endswith('*'):
            want = sc.pick(collections.Counter({t: k for t, k in rets.items() if t.endswith('*')}), ret)
            ret = want
        void = own[0] in ('int', 'void *') and rets and set(rets) == {'void'}
    else:
        ret, void = sc.pick(rets, None), False
        if rets and rets.most_common(1)[0][0] == 'void':
            ret = 'void'
    return ret, out, void


def voidify(body):
    if len(re.findall(r'\breturn\b', body)) != 1:
        return None
    new = re.sub(r'(?s)\n( *)(?:const )?\w+[ \*]+(\w+) = ([^;]*);\n *return \2;\n\}\s*$', r'\n\1\3;\n}', body)
    if new == body:
        new = re.sub(r'\n( *)return (?:\([\w \*]+\))?(\w+\([^;]*\));\n\}\s*$', r'\n\1\2;\n}', body)
    return None if new == body else new


def body_of(text, start):
    depth = 0
    for j in range(text.index('{', start), len(text)):
        depth += (text[j] == '{') - (text[j] == '}')
        if depth == 0:
            return text.index('{', start), j + 1
    return None


def forwards(sc_tags, ps, ret, text):
    out = ''
    for t in sorted({base(x) for x in [ret] + [p[0] for p in ps] if not x.startswith('fp:')}):
        if t in sc_tags and not re.search(r'\b%s\b' % t, lm.expand(text)):
            out += '%s %s;\n' % (sc_tags[t][0], t)
    return out


def nice_name(t, old, text):
    for n in (camel(base(t)) if base(t) not in PRIM and not re.match('Vec|Pos|Mat', t) else '', old + 'Arg', old + 'Param'):
        if n and n != old and not re.search(r'\b%s\b' % n, text):
            return n
    return old + '_'


def head_of(text, m):
    return text[m.start():m.end()]


def def_job(job):
    name, path, flags, sig, own, tg = job
    ret, ps, void = sig
    if len(ps) < len(own[1]):
        own = (own[0], own[1])
    text = open(ROOT + '/' + path).read()
    m = re.search(HEAD % re.escape(name) + r'(?=\{)', text)
    if not m:
        return name, None, None
    if not void and [ret, ps] == [own[0], own[1]]:
        return name, [ret, ps], ''
    a, b = body_of(text, m.start())
    body = text[a:b]
    ownret, ownps = own
    if len(ps) < len(ownps):
        k = len(ps)
        drop = lambda m: '(' + ', '.join('abcd'[:k]) + ')'
        body = body.replace('(a, b, c, d)', drop(0))
        cut = text[:a].replace('(int, int, int, int);', '(%s);' % ', '.join(['int'] * k))
        cut = cut.replace('(int a, int b, int c, int d)', '(%s)' % (', '.join('int ' + x for x in 'abcd'[:k]) or 'void'))
        text = cut + body + text[b:]
        ownps = ownps[:k]
        m = re.search(HEAD % re.escape(name) + r'(?=\{)', text)
        a, b = body_of(text, m.start())
    plan = []
    for i, ((ot, on), (t, n)) in enumerate(zip(ownps, ps)):
        old, new = base(ot), base(t)
        if not ot.endswith('*') or old == new or not re.search(r'(?m)^(?:typedef )?(?:struct|union)\b[^;{\n]*\b%s\b[^;\n]*\n?\{' % old, text):
            continue
        if new in ('void', 'char', 'int') and i == 0:
            new = name.split('_')[0]
        for new in (new, name.split('_')[0] + 'View'):
            if new not in PRIM and not re.search(r'\b%s\b' % new, lm.expand(re.sub(r'#include "game/\w+_funcs.h"\n', '', text)).replace('struct %s;' % new, '').replace(head_of(text, m), '')):
                alt = re.sub(r'\b%s\b' % old, new, re.sub(r'(?m)^struct %s;\n' % new, '', text))
                if adopt_types.compare(name, alt, flags)[0]:
                    open(ROOT + '/' + path, 'w').write(alt)
                    fresh = lambda x: re.sub(r'\b%s\b' % old, new, x)
                    own2 = (fresh(ownret), [[fresh(a), b] for a, b in ownps])
                    ps2 = [[own2[1][k][0] if base(own2[1][k][0]) == new else q[0], q[1]] if k < len(own2[1]) else q for k, q in enumerate(ps)]
                    return def_job((name, path, flags, (own2[0] if base(ownret) == old else ret, ps2, void), own2, dict(tg, **{new: ('struct', '')})))

    def add(r, types, nice, casts, b0):
        ps2, b1, local = [], b0, ''
        for (t, n), (ot, on) in zip(types, ownps):
            new = n if nice and n and (n == on or not re.search(r'\b%s\b' % n, text)) else on
            if on and casts == 2 and t != ot:
                new = nice_name(t, on, text)
                local += '    %s = (%s)%s;\n' % (join(ot, on), ot, new)
            elif on:
                repl = '((%s)%s)' % (ot, new) if casts and t != ot else new
                b1 = re.sub(r'(?<!->)(?<!\.)\b%s\b' % re.escape(on), repl, b1)
            ps2.append([t, new or n])
        ps2 += [list(x) for x in types[len(ownps):]] if nice else []
        b1 = re.sub(r'(?<=[(,=!&] )\((\([\w *]+\)\w+)\)(?=[,;)])|(?<=[(])\((\([\w *]+\)\w+)\)(?=[,)])', lambda m: m[1] or m[2], b1)
        b1 = b1.replace('{\n', '{\n' + local, 1) if local else b1
        if r and b1:
            plan.append((r, ps2, b1))
    vb = voidify(body) if void else None
    same = [[t, on] for (t, n), (ot, on) in zip(ps, ownps)]
    for r, b0 in (('void', vb), (ret, body), (ownret, body)):
        if not b0:
            continue
        add(r, ps, True, False, b0)
        add(r, ps, True, 2, b0)
        add(r, ps, True, True, b0)
        add(r, same, False, False, b0)
        add(r, same, False, True, b0)
    add(ownret, [[o[0], p[1]] for o, p in zip(ownps, ps)], True, False, body)
    seen = set()
    for r, ps2, b1 in plan:
        head = m[1] + proto(name, r, ps2) + '\n'
        new = text[:m.start()] + ('\n' if text[m.start()] == '\n' else '') + head + b1 + text[b:]
        if new in seen:
            continue
        seen.add(new)
        fw = forwards(tg, ps2, r, text)
        if fw:
            inc = list(re.finditer(r'(?m)^#include[^\n]*\n', new))
            at = inc[-1].end() if inc else 0
            new = new[:at] + fw + new[at:]
        for _ in range(3):
            ok, why = adopt_types.compare(name, new, flags)
            if ok or not why.startswith('compile'):
                break
            log = lmrun.compile_src(lm.expand(new), flags, 'p')[1]
            f = pass_on(new, name, log) or adopt_decls.fix(new, log)
            if f is None:
                break
            new = f
        if ok:
            open(ROOT + '/' + path, 'w').write(new)
            return name, [r, ps2], ''
    return name, [ownret, ownps], 'kept'


def module_of(name, sc):
    if name in sc.names:
        return name.split('_')[0]
    if re.match(r'[A-Z][a-z]\w*_\w', name) and not name.startswith('Vfpu_'):
        return name.split('_')[0]
    if name.startswith('Vfpu_') or name.startswith('sceVfpu'):
        return 'Vfpu'
    if name.startswith('sce'):
        return 'Psp'
    return 'Libc'


def header_of(module):
    return snake(module) + '_funcs.h'


def write(sc, sigs, fixed):
    std = {re.search(r'(\w+)\(', l)[1]: l for l in STD.split('\n')}
    mods = collections.defaultdict(dict)
    for name, (ret, ps) in sigs.items():
        ps = [tuple(p) for p in ps]
        home = fixed.get(name, ('', '', ''))[2]
        if name in LOCAL or home in HAND and home != header_of(module_of(name, sc)):
            continue
        if not sc.known(ret) or not all(sc.known(t) for t, _ in ps):
            continue
        mods[module_of(name, sc)][name] = proto(name, ret, ps) + ';'
    for name, line in std.items():
        mods['Libc'][name] = line
    where = {}
    for mod, funcs in sorted(mods.items()):
        path = INC + header_of(mod)
        if mod in ('Actor', 'ActorMgr', 'Layout'):
            for n in funcs:
                if n in fixed:
                    where[n] = fixed[n][2]
                else:
                    print('not in %s: %s' % (header_of(mod), funcs[n]))
            continue
        use = set()
        for l in funcs.values():
            use |= {t for t in re.findall(r'\b[A-Z]\w*\b', re.sub(r'\w+\(', '(', l, count=1)) if t in sc.tags}
        guard = 'GAME_%s_FUNCS_H' % snake(mod).upper()
        out = '#ifndef %s\n#define %s\n\n' % (guard, guard)
        if 'ScreenStateFunc' in use:
            out += '#include "game/screen_state.h"\n\n'
            use -= {'ScreenStateFunc', 'ScreenState'}
        out += ''.join('typedef %s %s %s;\n' % (sc.tags[t][0], t, t) for t in sorted(use)) + ('\n' if use else '')
        plain = [n for n in sorted(funcs) if not re.search(r'&|\bbool\b', funcs[n])]
        cpp = [n for n in sorted(funcs) if n not in plain]
        out += CPP_OPEN + ''.join(funcs[n] + '\n' for n in plain)
        if cpp:
            out += '#ifdef __cplusplus\n' + ''.join(funcs[n] + '\n' for n in cpp) + '}\n#endif\n'
        else:
            out += CPP_CLOSE
        out += '\n#endif\n'
        open(path, 'w').write(out)
        for n in funcs:
            where[n] = header_of(mod)
    for n, (_, _, h) in fixed.items():
        if n not in LOCAL:
            where.setdefault(n, h)
    return where


def reorder(text, hit, sigs):
    """Put the arguments of calls in the header's order where the local declaration had another one."""
    for m in list(re.finditer(HEAD % hit + ';', text)):
        ps, name = params(m[4]), m[3]
        if not ps or name not in sigs:
            continue
        o = order(kinds(ps), kinds(sigs[name][1]))
        if not o:
            continue
        out, pos = '', 0
        for c in re.finditer(r'\b%s\(' % name, text):
            end, depth = c.end(), 1
            while depth:
                depth += (text[end] == '(') - (text[end] == ')')
                end += 1
            args = split(text[c.end():end - 1])
            if len(args) == len(o) and c.start() >= pos and not m.start() <= c.start() < m.end():
                out += text[pos:c.end()] + ', '.join(args[i] for i in o) + ')'
                pos = end
        text = out + text[pos:]
    return text


def pass_on(text, name, log):
    """Calls that relied on arguments already in the registers get the caller's own parameters."""
    m = re.search(HEAD % re.escape(name) + r'(?=\{)', text)
    own = [n for _, n in params(m[4]) or []] if m else []
    lines = text.split('\n')
    shift = lm.expand(text).count('\n') - text.count('\n')
    done = False
    for ln, col, code, msg in re.findall(r'\((\d+),(\d+)\): error (\d+): ([^\n]*)', log):
        i, c = int(ln) - shift - 1, int(col)
        if not 0 <= i < len(lines):
            continue
        line = lines[i]
        if line.startswith('#'):
            continue
        f = re.search(r'call to "(\w+)"', msg)
        if code == '1293' and f:
            s = line.rfind(f[1] + '(', 0, c + 1)
            if s < 0:
                continue
            s += len(f[1]) + 1
            e = adopt_decls.arg_end(line, s)
            while e < len(line) and line[e] == ',':
                e = adopt_decls.arg_end(line, e + 1)
            k = len(split(line[s:e]))
            if k >= len(own) or not own[k]:
                continue
            lines[i] = line[:e] + (', ' if k else '') + own[k] + line[e:]
            done = True
        elif code == '0121' and m and re.search(r'\breturn\b', line):
            r = squash(m[2])
            s = re.search(r'\breturn\s+', line).end()
            e = line.rfind(';')
            if r in ('void', 'float') or e < s:
                continue
            lines[i] = line[:s] + adopt_decls.cast(line[s:e], r) + line[e:]
            done = True
    return '\n'.join(lines) if done else None


def adopt_text(text, name, use, where, sigs, tg):
    text = unsplit(text)
    gone = set()
    for h in use:
        if os.path.exists(INC + h):
            gone |= set(re.findall(r'(?m)^(?:typedef )?(?:struct|union) (\w+)(?: \1)?;$', open(INC + h).read()))
    names = {n for n in where if where[n] in use}
    hit = '|'.join(sorted({n for n in re.findall(r'\b\w+(?=\s*\()', text) if n in names}, key=len, reverse=True))
    if hit:
        text = reorder(text, hit, sigs)
        text = re.sub(HEAD % hit + r';[ \t]*\n?', lambda m: '\n' if m[0].startswith('\n') else '', text)
        text = re.sub(r'(?m)^extern (?:"C" )?\w+ \**(?:%s)(?:\[\w*\])?;\n' % hit, '', text)
    if name in names and name in sigs:
        text = re.sub(r'(?m)^extern "C" (?=[^\n;={]*\b%s\()' % name, '', text)
    if 'funcs.h' in use:
        text = re.sub(r'#include "game/(?:funcs|protos)\.h"\n', '', text)
    text = re.sub(r'(?m)^(?:typedef )?(?:struct|union) (\w+)(?: \1)?;\n', lambda m: '' if m[1] in gone else m[0], text)
    text = re.sub(r'(?:extern )?extern "C" \{\s*\}\n*|extern "C" \{\s*\}\n*', '', text)
    text = re.sub(r'(extern "C" \{)\n\n+', r'\1\n', text)
    inc = ''.join('#include "game/%s"\n' % h for h in sorted(use) if h != 'funcs.h' and '"game/%s"' % h not in text)
    last = list(re.finditer(r'(?m)^#include [^\n]*\n', text))
    at = last[-1].end() if last else 0
    text = text[:at] + inc + ('\n' if not last else '') + text[at:]
    return re.sub(r'\n{3,}', '\n\n', text)


def settle(name, text, flags):
    why = ''
    for _ in range(12):
        ok, why = adopt_types.compare(name, text, flags)
        if ok or not why.startswith('compile'):
            break
        log = lmrun.compile_src(lm.expand(text), flags, 'p')[1]
        f = pass_on(text, name, log) or adopt_decls.fix(text, log)
        if f is None:
            break
        text = f
    return ok, text, why


def adopt_job(job):
    path, flags, where, sigs, tg = job
    text = open(ROOT + '/' + path).read()
    name = os.path.basename(path).rsplit('.', 1)[0]
    called = set(re.findall(r'\b[A-Za-z_]\w*\b', text))
    use = {where[n] for n in called if n in where}
    use = {h for h in use if '"game/%s"' % h not in text or re.search(HEAD % '|'.join(n for n in called if where.get(n) == h) + ';', text)}
    if re.search(r'"game/(funcs|protos)\.h"', text):
        use.add('funcs.h')
    if not use or adopt_types.compare(name, text, flags)[0] and not os.environ.get("ALL"):
        return path, 0, sorted(use), ''
    ok, new, why = settle(name, adopt_text(text, name, use, where, sigs, tg), flags)
    if ok:
        open(ROOT + '/' + path, 'w').write(new)
        return path, len(use), [], ''
    good, left, first = 0, [], why
    for h in sorted(use, key=lambda h: h == 'funcs.h'):
        ok, new, why = settle(name, adopt_text(text, name, {h}, where, sigs, tg), flags)
        if ok:
            text, good = new, good + 1
        else:
            left.append(h + ': ' + why[:90])
    if good:
        open(ROOT + '/' + path, 'w').write(text)
    return path, good, left, first


def pool(fn, jobs, chunk):
    adopt_vectors.start()
    with ProcessPoolExecutor(int(os.environ.get('JOBS', 12)), mp_context=mp.get_context('fork'), initializer=adopt_vectors.start) as ex:
        yield from ex.map(fn, jobs, chunksize=chunk)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('steps', nargs='+', choices=('scan', 'defs', 'write', 'adopt'))
    ap.add_argument('--range', nargs=2, default=('0', 'FFFFFFFF'))
    ap.add_argument('--files', default='')
    ap.add_argument('--trust', default='^$', help='functions whose definition was edited by hand and beats the header')
    a = ap.parse_args()
    lo, hi = (int(x, 16) for x in a.range)
    sc = Scan()
    st = json.load(open(STATE)) if os.path.exists(STATE) else {}
    want = lambda p: lo <= sc.rows[p][0] < hi and re.search(a.files, os.path.basename(p))
    if 'scan' in a.steps:
        votes, defs, fixed = collect(sc)
        st = {'own': defs, 'fixed': fixed, 'plan': {}, 'sigs': {}}
        for n in set(votes) | set(defs) | set(fixed):
            if n in fixed:
                mine = defs.get(n)
                names = [[q[0], q[1] or (mine[1][k][1] if mine and k < len(mine[1]) else '')] for k, q in enumerate(fixed[n][1])]
                st['sigs'][n] = [fixed[n][0], names]
                if mine and re.search(a.trust, n):
                    st['sigs'][n] = mine
                elif mine and fixed[n][2] not in HAND and [mine[0]] + [q[0] for q in mine[1]] != [fixed[n][0]] + [q[0] for q in names]:
                    st['plan'][n] = fixed[n][0], names, False
            elif n in sc.libs and n not in defs:
                st['sigs'][n] = signature(sc, n, votes[n], None)[:2]
            elif n in defs and re.search(a.trust, n):
                st['sigs'][n] = defs[n]
            elif n in defs:
                st['plan'][n] = signature(sc, n, votes[n], defs[n])
        print('scan: %d functions to settle, %d fixed by a header, %d from libraries' %
              (len(st['plan']), len(fixed), sum(n in sc.libs for n in st['sigs'])))
    if 'defs' in a.steps:
        jobs = [(n, sc.names[n], matches.flagset(*sc.rows[sc.names[n]][1:]), p, st['own'][n], sc.tags)
                for n, p in sorted(st['plan'].items()) if want(sc.names[n]) and sc.names[n].endswith('.cpp')]
        count = collections.Counter()
        for name, sig, why in pool(def_job, jobs, 8):
            count[why if sig else 'no definition'] += 1
            if sig:
                st['sigs'][name] = sig
        print('defs:', dict(count))
    if 'write' in a.steps:
        st['where'] = write(sc, st['sigs'], st['fixed'])
        print('write: %d functions in %d headers' % (len(st['where']), len(set(st['where'].values()))))
    if a.steps != ['adopt']:
        json.dump(st, open(STATE, 'w'))
    if 'adopt' in a.steps:
        jobs = [(p, matches.flagset(*r[1:]), st['where'], st['sigs'], sc.tags) for p, r in sorted(sc.rows.items())
                if readability.is_game(p, r[0]) and want(p)]
        full = part = none = 0
        for path, good, left, why in pool(adopt_job, jobs, 4):
            if left:
                print('LEFT', path, '; '.join(left), '| all:', why[:100])
            full += not left
            part += bool(left and good)
            none += bool(left and not good)
        print('adopt: %d files complete, %d in part, %d not' % (full, part, none))


if __name__ == '__main__':
    main()
