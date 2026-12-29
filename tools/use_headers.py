#!/usr/bin/env python3
"""Replace the prototypes a source declares itself by the shared headers, with casts where the types differ.

The casts come from the compiler's own error messages. A prototype stays when the result no longer matches; the
reason is printed, and usually means that the header is wrong (argument order, signedness, return type).

  python3 tools/use_headers.py [files...]
"""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tweak

PROTO = re.compile(r'(?m)^[ \t]*(?:extern )?(?:"C" )?(?!return\b|typedef\b|else\b)[A-Za-z_][\w \*]*?[ \*]([A-Za-z_]\w*)\([^{}=;]*\);[ \t]*(?://.*)?\n')


def headers():
    out = {}
    d = tweak.ROOT + '/include/game'
    for h in sorted(os.listdir(d)):
        for m in PROTO.finditer(open(d + '/' + h).read()):
            if m.group(1) not in out or h.endswith('_funcs.h'):
                out[m.group(1)] = 'game/' + h
    return out


def argument_end(s, i):
    depth = 0
    quote = ''
    for j in range(i, len(s)):
        c = s[j]
        if quote:
            if c == quote and s[j - 1] != '\\':
                quote = ''
        elif c in '"\'':
            quote = c
        elif c in '([{':
            depth += 1
        elif c in ')]}':
            if depth == 0:
                return j
            depth -= 1
        elif c in ',;' and depth == 0:
            return j
    return len(s)


def cast(expr, t):
    """expr with a cast to t, in place of a cast it already has."""
    e = expr.strip()
    while True:
        m = re.match(r'\((?:const )?(?:unsigned |struct )?\w+(?: \**)?\)(?=[\w(&*])', e)
        if not m or not re.search(r'\*\)|\((?:unsigned )?(?:int|short|char|void)\)', m.group(0)):
            break
        rest = e[m.end():]
        simple = re.fullmatch(r'[&*]?[\w.\->]+(?:\[[^\[\]]*\])*|\((?:[^()]|\([^()]*\))*\)', rest)
        if not simple:
            break
        e = rest
    if re.fullmatch(r'\((?:[^()]|\([^()]*\))*\)', e):
        inner = e[1:-1]
        if re.fullmatch(r'[&*]?[\w.\->]+(?:\[[^\[\]]*\])*', inner):
            e = inner
    if re.fullmatch(r'[&*]?[\w.\->]+(?:\[[^\[\]]*\])*(?:\([^()]*\))?|\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)', e):
        return '(%s)%s' % (t, e)
    return '(%s)(%s)' % (t, e)


def repair(text, errs):
    """text with casts for the type errors, or None when another kind of error is left."""
    starts = [0]
    for l in text.split('\n'):
        starts.append(starts[-1] + len(l) + 1)
    fixes = {}
    for line, col, msg in errs:
        if line < 1 or line >= len(starts):
            return None, msg
        at = starts[line - 1] + col
        m = re.match(r'argument of type ".*" is incompatible with parameter \(\d+ of \w+\) of type "(.*)"$', msg)
        n = re.match(r'a value of type ".*" cannot be (used to initialize|assigned to) an entity of type "(.*)"$', msg)
        amp = re.match(r'no suitable conversion function from "(\w+)" to "(?:const )?(?:\1|void) \*" exists$', msg)
        if amp:
            fixes[at] = '&'
        elif m:
            fixes[at] = m.group(1)
        elif n:
            if n.group(1) == 'assigned to':
                while at < len(text) and not (text[at] == '=' and text[at + 1] != '='):
                    at += 1
                at += 1
                while text[at] in ' \n':
                    at += 1
            fixes[at] = n.group(2)
        else:
            return None, msg
    for at in sorted(fixes, reverse=True):
        t = fixes[at]
        if t == '&':
            text = text[:at] + '&' + text[at:]
            continue
        if '(' in t or '<' in t or '[' in t:
            return None, 'cast to ' + t
        end = argument_end(text, at)
        text = text[:at] + cast(text[at:end], t) + text[end:]
    return text, ''


def settle(path, text, flags, rounds=6):
    """text after casts until it compiles and matches, or (None, why)."""
    base = os.path.splitext(os.path.basename(path))[0]
    for _ in range(rounds):
        obj, log = tweak.compile_text(text, flags)
        if obj:
            miss = [n for n in tweak.matches.members(base) if not tweak.adopt_vectors.same(obj, n, text, True)]
            return (text, '') if not miss else (None, 'differs: ' + ' '.join(miss[:6]))
        errs = tweak.errors(text, log)
        if not errs:
            return None, log[-160:]
        new, why = repair(text, errs)
        if not new or new == text:
            return None, why
        text = new
    return None, 'too many rounds'


HOME = headers()
REACH = {}


def reach(header):
    """Functions declared by a header and the headers it includes."""
    if header not in REACH:
        REACH[header] = set()
        s = open(tweak.ROOT + '/include/' + header).read()
        REACH[header] = {m.group(1) for m in PROTO.finditer(s)}
        for h in re.findall(r'(?m)^#include "(game/[\w.]+)"', s):
            REACH[header] |= reach(h)
    return REACH[header]


def work(job):
    path, flags = job
    text = open(tweak.ROOT + '/' + path).read()
    names = [m.group(1) for m in PROTO.finditer(text)]
    log, n, seen = [], 0, set()
    for name in dict.fromkeys(names):
        if name not in HOME or name in seen or not re.match(r'[A-Z_]', name):
            continue
        # A header clashes with every private prototype of its functions, so they go together.
        group = {x for x in names if x in reach(HOME[name])} | {name}
        new = PROTO.sub(lambda m: '' if m.group(1) in group else m.group(0), text)
        new = re.sub(r'extern "C" \{\s*\}\n*', '', new)
        new, why = settle(path, tweak.include(new, HOME[name]), flags)
        if new:
            text, n = new, n + len(group)
            seen |= group
        else:
            log.append((name, why))
    if n:
        open(tweak.ROOT + '/' + path, 'w').write(text)
    return path, n, log


if __name__ == '__main__':
    done = left = 0
    why = collections.Counter()
    for path, n, log in tweak.pool(work, tweak.files(sys.argv[1:])):
        done += n
        left += len(log)
        for name, w in log:
            print(path, name, '|', w[:170])
    print(done, 'replaced,', left, 'left')
