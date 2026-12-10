#!/usr/bin/env python3
"""Readable variants of near-miss sources, tested with tools/bt.py (C and C++).

usage: BT_ID=7 BT_ACC=DIR python3 tools/pipeline/variants.py FILE [--climb N] [--loose] [--max 250]

FILE is a bt batch file (`//== NAME [CPP|XC]` sections, no <<<>>> markers; text before the first section
is shared by all sections, as in bt.py; C and C++ sections of one function climb separately). For every section the tool
makes small source edits that keep the code natural (statement order, operand order, comparison forms,
explicit truth tests, braces, a memory load moved into a local `k`, ++/+= forms, ternary vs if/else, signedness of struct fields and locals),
tests them all in one bt run, and with --climb repeats from the best variant until nothing improves or the
function matches. --loose also tries `if (f())` -> `if (f() == 1)` (only right when f returns 0/1).
The best source per function is written to FILE.best.c."""
import itertools
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
KEYWORDS = ('if', 'for', 'while', 'return', 'switch', 'case', 'default', 'break', 'continue', 'else', 'do',
            'goto', 'struct', 'typedef', 'extern', 'static', 'inline', 'union', 'enum')
ATOM = r'(?:[A-Za-z_][\w]*(?:(?:->|\.)[A-Za-z_]\w*|\[[^\[\]]*\])*|0x[0-9A-Fa-f]+|\d+(?:\.\d+)?f?)'


def statements(text):
    out = []
    depth_p = 0
    start = None
    i = 0
    while i < len(text):
        c = text[i]
        if c in '{}':
            if depth_p == 0:
                start = None
        elif c == '(':
            depth_p += 1
        elif c == ')':
            depth_p -= 1
        elif c == ';' and depth_p == 0:
            if start is not None:
                out.append((start, i + 1))
            start = None
            i += 1
            continue
        if start is None and not c.isspace() and c not in '{};':
            start = i
        i += 1
    return out


def simple(s):
    s = s.strip()
    if not s.endswith(';') or '{' in s or '}' in s:
        return False
    w = re.match(r'[A-Za-z_]\w*', s)
    if w and w.group(0) in KEYWORDS:
        return False
    if re.match(r'^(unsigned |signed |const )*(int|char|short|float|long|void|struct \w+|\w+)\s*\**\s*\w+\s*(\[|;|=)', s) \
            and not re.match(r'^\w+\s*(=|\+=|-=|\|=|&=|\+\+|--)', s):
        return False
    return True


def body_start(text):
    m = None
    for m in re.finditer(r'^(?:extern "C" )?[\w \*]+?\b(\w+)\s*\([^;{]*\)\s*\{', text, re.M):
        pass
    return m.start() if m else 0


def t_reorder(text):
    out = []
    b = body_start(text)
    sts = [s for s in statements(text) if s[0] >= b]
    runs, cur = [], []
    for st in sts:
        if simple(text[st[0]:st[1]]) and (not cur or text[cur[-1][1]:st[0]].strip() == ''):
            cur.append(st)
        else:
            if len(cur) > 1:
                runs.append(cur)
            cur = [st] if simple(text[st[0]:st[1]]) else []
    if len(cur) > 1:
        runs.append(cur)
    for run in runs:
        parts = [text[a:b2] for a, b2 in run]
        lo, hi = run[0][0], run[-1][1]
        seps = [text[run[k][1]:run[k + 1][0]] for k in range(len(run) - 1)]
        perms = itertools.permutations(range(len(parts))) if len(parts) <= 4 else \
            [tuple(range(k)) + (k + 1, k) + tuple(range(k + 2, len(parts))) for k in range(len(parts) - 1)]
        for p in perms:
            if list(p) == list(range(len(parts))):
                continue
            s = parts[p[0]]
            for k in range(1, len(p)):
                s += seps[k - 1] + parts[p[k]]
            out.append(text[:lo] + s + text[hi:])
    return out


def t_regex(text, pat, repl, start=0):
    out = []
    for m in re.finditer(pat, text[start:]):
        a, b = m.start() + start, m.end() + start
        new = m.expand(repl) if isinstance(repl, str) else repl(m)
        if new is not None and new != m.group(0):
            out.append(text[:a] + new + text[b:])
    return out


def t_operands(text):
    b = body_start(text)
    out = []
    for op in (r'\+', r'\*', '==', '!=', r'\|', '&'):
        out += t_regex(text, r'(?<![\w\])>.])(%s) (%s) (%s)(?![\w(\[.>])' % (ATOM, op, ATOM),
                       lambda m: None if m.group(1) == m.group(3) else '%s %s %s' % (m.group(3), m.group(2), m.group(1)), b)
    return out


def t_compare(text):
    b = body_start(text)
    out = []
    out += t_regex(text, r'(%s) >= 0\b' % ATOM, r'\1 > -1', b)
    out += t_regex(text, r'(%s) > -1\b' % ATOM, r'\1 >= 0', b)
    out += t_regex(text, r'(%s) < 0\b' % ATOM, r'\1 <= -1', b)
    out += t_regex(text, r'(%s) <= 0\b' % ATOM, r'\1 < 1', b)
    out += t_regex(text, r'(%s) > 0\b' % ATOM, r'\1 >= 1', b)
    out += t_regex(text, r'\b(%s) (<|>|<=|>=) (%s)(?![\w(\[.>])' % (ATOM, ATOM),
                   lambda m: '%s %s %s' % (m.group(3), {'<': '>', '>': '<', '<=': '>=', '>=': '<='}[m.group(2)], m.group(1)), b)
    return out


def call_end(text, i):
    depth = 0
    while i < len(text):
        if text[i] == '(':
            depth += 1
        elif text[i] == ')':
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    return -1


def t_truth(text, loose):
    b = body_start(text)
    out = []
    for m in re.finditer(r'\b(if|while) \((!?)(\w+)\(', text[b:]):
        s = m.start(3) + b
        e = call_end(text, s + len(m.group(3)))
        if e < 0 or text[e:e + 1] not in (')', ' '):
            continue
        call = text[s:e]
        neg = m.group(2) == '!'
        a = m.start(2) + b
        if text[e:e + 1] == ')':
            if neg:
                out.append(text[:a] + call + ' == 0' + text[e:])
            else:
                out.append(text[:a] + call + ' != 0' + text[e:])
                if loose:
                    out.append(text[:a] + call + ' == 1' + text[e:])
    if loose:
        out += t_regex(text, r'(\w+\([^()]*\)) != 0\b', r'\1 == 1', b)
    return out


def t_braces(text):
    b = body_start(text)
    out = []
    for m in re.finditer(r'\b(if|else if|while) \(', text[b:]):
        e = call_end(text, m.end() - 1 + b)
        if e < 0:
            continue
        rest = text[e:]
        if rest.lstrip().startswith('{'):
            mm = re.match(r'\s*\{\s*([^{};]*;)\s*\}', rest)
            if mm and simple(mm.group(1)):
                out.append(text[:e] + ' ' + mm.group(1) + text[e + mm.end():])
        else:
            mm = re.match(r'\s*([^{};]*;)', rest)
            if mm and (simple(mm.group(1)) or mm.group(1).strip().startswith('return')):
                out.append(text[:e] + ' { ' + mm.group(1).strip() + ' }' + text[e + mm.end():])
    mm = re.finditer(r'\belse\s+([^{};]*;)', text[b:])
    for m in mm:
        if simple(m.group(1)) or m.group(1).strip().startswith('return'):
            out.append(text[:m.start() + b] + 'else { ' + m.group(1).strip() + ' }' + text[m.end() + b:])
    return out


def t_incr(text):
    b = body_start(text)
    out = []
    out += t_regex(text, r'(?<![\w+])(%s)\+\+' % ATOM, r'\1 += 1', b)
    out += t_regex(text, r'(?<![\w-])(%s)--' % ATOM, r'\1 -= 1', b)
    out += t_regex(text, r'(%s) \+= 1\b' % ATOM, r'\1++', b)
    out += t_regex(text, r'(?<![\w+])(%s)\+\+' % ATOM, r'++\1', b)
    return out


def t_ternary(text):
    b = body_start(text)
    return t_regex(text, r'(?<=[;{}] )(%s) = ([^;?:]+) \? ([^;?:]+) : ([^;?:]+);' % ATOM,
                   r'if (\2) \1 = \3; else \1 = \4;', b)


def t_sign(text):
    out = []
    out += t_regex(text, r'(?<![\w ])(?<!unsigned )\b(char|short) (\w+)(?=[;,\[ ])', r'unsigned \1 \2')
    out += t_regex(text, r'\bunsigned (char|short) (\w+)(?=[;,\[ ])', r'\1 \2')
    b = body_start(text)
    out += t_regex(text, r'(?<=[{;] )int (\w+)(?=( =|;|,))', r'unsigned int \1', b)
    out += t_regex(text, r'(?<=[{;] )unsigned int (\w+)(?=( =|;|,))', r'int \1', b)
    return out


def stmt_end(text, i):
    if text[i:i + 3] == 'if ' or text[i:i + 6] == 'while ':
        j = call_end(text, text.index('(', i))
        k = j
        while k < len(text) and text[k].isspace():
            k += 1
        if k < len(text) and text[k] == '{':
            depth = 0
            while k < len(text):
                if text[k] == '{':
                    depth += 1
                elif text[k] == '}':
                    depth -= 1
                    if depth == 0:
                        k += 1
                        break
                k += 1
        else:
            k = text.index(';', k) + 1
        if re.match(r'\s*else\b', text[k:]):
            return -1
        return k
    return text.index(';', i) + 1


def t_hoist(text):
    b = body_start(text)
    out = []
    starts = set()
    for m in re.finditer(r'(?<=[;{}] )(if \(|while \(|return |[A-Za-z_][\w>.\[\]-]* (?:=|\+=|-=|\|=|&=) |\w+\()', text[b:]):
        starts.add(m.start() + b)
    seen = set()
    for s in sorted(starts):
        try:
            e = stmt_end(text, s)
        except ValueError:
            continue
        if e < 0:
            continue
        head_end = call_end(text, text.index('(', s)) if text[s:s + 3] == 'if ' or text[s:s + 6] == 'while ' else e
        head = text[s:head_end]
        if text[s:s + 6] == 'while ':
            continue
        for m in re.finditer(r'(?<![\w>.])(%s(?:->|\[)[^,;()]*?)(?=[ ,;)])' % r'[A-Za-z_]\w*', head):
            expr = m.group(1)
            if expr.count('[') != expr.count(']') or ('->' not in expr and '[' not in expr) or expr in seen:
                continue
            if re.match(r'^[A-Za-z_]\w*$', expr):
                continue
            seen.add((s, expr))
            stmt = text[s:e]
            if stmt.startswith(expr + ' ='):
                continue
            new = '{ int k = %s; %s }' % (expr, stmt.replace(expr, 'k'))
            out.append(text[:s] + new + text[e:])
    return out


def variants(text, loose):
    out = []
    for f in (t_reorder, t_hoist, t_operands, t_compare, lambda t: t_truth(t, loose), t_braces, t_incr, t_ternary, t_sign):
        try:
            out += f(text)
        except Exception:
            pass
    seen, res = {text}, []
    for v in out:
        if v not in seen:
            seen.add(v)
            res.append(v)
    return res


def run_bt(sections, env):
    parts = []
    for name, flags, base, vs in sections:
        alts = [base] + vs
        parts.append('//== %s%s\n<<<%s>>>\n' % (name[0], (' ' + flags) if flags else '', '|||'.join(alts)))
    path = os.path.join(env['WORKDIR'], 'variants_batch.c')
    open(path, 'w').write(env.get('VARIANTS_PRE', '') + ''.join(parts))
    r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'bt.py'), path], cwd=ROOT, env=env,
                       capture_output=True, text=True)
    ok, scores, best, fl = set(), {}, {}, 'C'
    for line in r.stdout.splitlines():
        m = re.match(r'^(C|CPP|XC) ', line)
        if m:
            fl = m.group(1)
            continue
        m = re.match(r'^\s+OK (\w+)\.', line)
        if m:
            ok.add((m.group(1), fl))
            continue
        m = re.match(r'^\s+MISS (\w+): v\d+ (\d+):', line)
        if m:
            scores[(m.group(1), fl)] = int(m.group(2))
    for f in ('C', 'CPP', 'XC'):
        bp = '/tmp/bt_best%s_%s.json' % (env.get('BT_ID', '0'), f)
        if os.path.exists(bp):
            for k, v in json.load(open(bp)).items():
                best[(k, f)] = (v[0], v[1])
    return ok, scores, best, r.stdout


def strip_wrap(src, pre=''):
    if src.startswith('extern "C" {\n') and src.rstrip().endswith('}'):
        src = src[len('extern "C" {\n'):src.rstrip().rfind('}')].rstrip('\n') + '\n'
    if pre:
        if src.startswith(pre):
            return src[len(pre):]
        p2 = re.sub(r'\b(D_[0-9A-F]{8})\[\]', r'\1[1]', pre)
        if src.startswith(p2):
            return src[len(p2):]
        return ''
    return src


def main():
    args = sys.argv[1:]
    if not args:
        sys.exit(__doc__)
    path = args[0]
    climb = int(args[args.index('--climb') + 1]) if '--climb' in args else 1
    cap = int(args[args.index('--max') + 1]) if '--max' in args else 250
    loose = '--loose' in args
    text = open(path).read()
    secs = re.split(r'^//== (\S+)(?: (.*))?$', text, flags=re.M)
    pre = secs[0]
    cur = {}
    order = []
    for i in range(1, len(secs), 3):
        name, flags, body = secs[i], (secs[i + 1] or '').strip(), secs[i + 2]
        key = (name, flags or 'C')
        cur[key] = [flags, body.strip('\n') + '\n', None]
        order.append(key)
    env = dict(os.environ)
    env['VARIANTS_PRE'] = pre
    env.setdefault('BT_ID', '7')
    env['WORKDIR'] = os.environ.get('VARIANTS_WORK', '/tmp/variants%s' % env['BT_ID'])
    os.makedirs(env['WORKDIR'], exist_ok=True)
    done = set()
    for rnd in range(climb):
        todo = [n for n in order if n not in done]
        if not todo:
            break
        sections = []
        for n in todo:
            flags, base, _ = cur[n]
            vs = variants(base, loose)[:cap - 1]
            sections.append((n, flags, base, vs))
        label = {n: n[0] + (' ' + n[1] if n[1] != 'C' else '') for n in todo}
        ok, scores, best, outp = run_bt(sections, env)
        improved = False
        for n, flags, base, vs in sections:
            if n in ok:
                print('round %d: %s MATCHES' % (rnd + 1, label[n]))
                done.add(n)
                continue
            sc = scores.get(n)
            prev = cur[n][2]
            if sc is None:
                print('round %d: %s no result' % (rnd + 1, label[n]))
                done.add(n)
                continue
            if prev is None or sc < prev:
                if n in best and best[n][0] == sc:
                    newsrc = strip_wrap(best[n][1], pre)
                    cur[n][1] = newsrc if newsrc.strip() else cur[n][1]
                cur[n][2] = sc
                improved = improved or prev is not None
                print('round %d: %s %d off (%d variants)' % (rnd + 1, label[n], sc, len(vs)))
            else:
                print('round %d: %s stays %d off' % (rnd + 1, label[n], prev))
                done.add(n)
        if not improved and rnd > 0:
            break
    out = pre + ''.join('//== %s%s\n%s' % (n[0], (' ' + cur[n][0]) if cur[n][0] else '', cur[n][1]) for n in order)
    open(path + '.best.c', 'w').write(out)
    print('best sources -> %s.best.c' % path)


if __name__ == '__main__':
    main()
