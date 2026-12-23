#!/usr/bin/env python3
"""Move private battle structs onto the shared Battle, BattleUnit and BattleSide in one step.

The three types refer to each other, so a source is converted for all of them before it is
compiled. Evidence for a type: the result of Battle_Get() and the type of g_Battle (Battle), the
array at 0xF4 of a Battle (BattleUnit) and at 0x104 (BattleSide), and the first parameter of a
function that an already converted source declares with the shared type. Private list structs with
accessor methods stay in the source and are reached through a cast, or through Battle_UnitAt when
that gives the same code. Only exact matches are kept.

  python3 tools/adopt_battle.py [--from 08804000] [--to 088BD700] [--dry] [--seconds 90] [files...]
"""
import argparse
import os
import re
import time
from concurrent.futures import ThreadPoolExecutor

import adopt_types as T
import adopt_vectors
import matches
from adopt_header import Layout

ROOT = T.ROOT
HEAD = {'Battle': 'game/battle.h', 'BattleSide': 'game/battle.h', 'BattleUnit': 'game/battle_unit.h', 'BattleHud': 'game/battle_hud.h'}
METHOD = re.compile(r'(?:\bconst\s+|\bunsigned\s+|\binline\s+)*\b\w+\s*[*&]?\s*\w+\s*\([^(){}]*\)\s*(?:const\s*)?\{')


def methods_out(body):
    """Body without its inline member functions, and their names."""
    names = []
    while True:
        m = METHOD.search(body)
        if not m:
            return body, names
        names.append(re.search(r'(\w+)\s*\(', m.group(0)).group(1))
        i, depth = m.end(), 1
        while depth and i < len(body):
            depth += {'{': 1, '}': -1}.get(body[i], 0)
            i += 1
        body = body[:m.start()] + body[i:].lstrip(';')


def methods_text(body):
    """The inline member functions of a body, one per line."""
    out = []
    while True:
        m = METHOD.search(body)
        if not m:
            return ''.join('    %s\n' % x for x in out)
        i, depth = m.end(), 1
        while depth and i < len(body):
            depth += {'{': 1, '}': -1}.get(body[i], 0)
            i += 1
        out.append(body[m.start():i].strip())
        body = body[:m.start()] + body[i:]


def rename_clashes(text, types):
    """Give a private helper type another name when a shared header already uses its name."""
    shared = set(Layout(T.header_ctx()).bodies) | set(re.findall(r'\}\s*(\w+)\s*;', T.header_ctx()))
    for n in set(Layout(text).bodies) | set(re.findall(r'\bunion\s+(\w+)\s*\{', text)) | set(re.findall(r'\}\s*(\w+)\s*;', text)):
        if n in shared and n not in types.values() and n not in HEAD:
            text = re.sub(r'\b%s\b' % n, 'Local' + n, text)
    return text


def plain(text):
    """Text for layout: every struct body without inline methods."""
    for n, b in sorted(Layout(text).bodies.items(), key=lambda x: -x[1][1]):
        clean, names = methods_out(b[0])
        if names:
            text = text.replace(b[0], clean, 1)
    return text


def known_functions(texts):
    out = {k: set() for k in HEAD}
    for t in texts:
        if 'game/battle' in t:
            for k in HEAD:
                out[k] |= set(re.findall(r'\b(\w+)\s*\(\s*(?:const\s+)?%s\s*\*' % k, t))
    return out


def private_types(text, known, name):
    lay = Layout(T.header_ctx() + plain(text))
    own = Layout(text).bodies
    found = {}
    m = re.search(r'\b(\w+)\s*\*\s*(?:Battle_Get\s*\(|g_Battle\b)', text)
    if m and m.group(1) in own:
        found['Battle'] = m.group(1)
    for k in HEAD:
        if k in own:
            found.setdefault(k, k)
        fns = '|'.join(sorted(known[k] | {name} if name in known[k] else known[k])) or '0'
        for m in re.finditer(r'\b(?:%s)\s*\(\s*(?:const\s+)?(?:struct\s+)?(\w+)\s*\*' % fns, text):
            if m.group(1) in own:
                found.setdefault(k, m.group(1))
    for m in re.finditer(r'\(\(?(\w+)\s*\*\)\s*\(?\w+(?:->|\.)hud\b', text):
        if m.group(1) in own:
            found.setdefault('BattleHud', m.group(1))
    b = found.get('Battle')
    if b:
        for f, off, s, kind, dims in lay.layout(b)[0]:
            decl = re.search(r'\b(\w+)\s*\*?\s*%s\b' % f, own[b][0])
            t = decl.group(1) if decl else None
            if off == 0xF4 and t in own:
                if kind[0] == 'struct':
                    inner = re.search(r'\b(\w+)\s*\*\s*\w+\s*\[4\]', own[t][0])
                    t = inner.group(1) if inner else None
                if t in own:
                    found.setdefault('BattleUnit', t)
            if off == 0x104 and t in own and dims:
                found.setdefault('BattleSide', t)
    return found


def lift_members(text, ptype, tname):
    """Reach members of private struct type through a cast; they become padding in ptype."""
    lay = Layout(T.header_ctx() + plain(text))
    own = Layout(text).bodies
    top = {off: (f, kind, dims) for f, off, s, kind, dims in Layout(T.header_ctx()).layout(tname)[0] if not f.startswith('pad')}
    casts = []
    for f, off, s, kind, dims in lay.layout(ptype)[0]:
        if kind[0] != 'struct' or kind[1] not in own or kind[1] in HEAD or off not in top:
            continue
        n = 1
        for d in dims:
            n *= d
        body, at, _ = Layout(text).bodies[ptype]
        new = re.sub(r'\b(?:struct\s+)?%s\s+%s\s*(?:\[[^\]]*\])*\s*;' % (kind[1], f), 'char pad%X[0x%X];' % (off, s * n), body)
        if new == body:
            raise KeyError('declaration of %s' % f)
        i = text.index(body, at)
        text = text[:i] + new + text[i + len(body):]
        casts.append((f, kind[1], top[off][0], bool(dims), bool(top[off][2])))
    return text, casts


BASE = r'(\w+(?:\([^()]*\))?)(->|\.)'


def apply_casts(text, casts, direct):
    for f, t, h, arr, harr in casts:
        amp = '' if harr else '&'
        own = Layout(text).bodies.get(t)
        if direct and h == 'units' and own and re.search(r'At\(int \w+\)(?: const)? \{ if \(\w+ < 0 \|\| \w+ >= 4\) return 0;', own[0]):
            text = re.sub(BASE + r'%s\.At\(' % f, r'Battle_UnitAt(\1\2units, ', text)
        if arr:
            text = re.sub(r'&' + BASE + r'%s\b(?!\s*\[)' % f, r'(%s *)%s\1\2%s' % (t, amp, h), text)
            text = re.sub(BASE + r'%s\b' % f, r'((%s *)%s\1\2%s)' % (t, amp, h), text)
        else:
            text = re.sub(BASE + r'%s\s*\.' % f, r'((%s *)%s\1\2%s)->' % (t, amp, h), text)
            text = re.sub(r'&' + BASE + r'%s\b' % f, r'((%s *)%s\1\2%s)' % (t, amp, h), text)
            text = re.sub(BASE + r'%s\b' % f, r'(*(%s *)%s\1\2%s)' % (t, amp, h), text)
    return text


def ctypes(body):
    out = {}
    for d in body.split(';'):
        m = re.match(r'\s*((?:const\s+|struct\s+|unsigned\s+|signed\s+)*\w+)\s*(.*)$', d.strip(), re.S)
        for it in (m.group(2).split(',') if m else []):
            k = re.match(r'\s*(\**)\s*(\w+)\s*((?:\[[^\]]*\])*)\s*$', it)
            if k:
                out[k.group(2)] = m.group(1) + (' ' + k.group(1) if k.group(1) else '') + (' []' if k.group(3) else '')
    return out


def cast_fields(text, pbody, hbody, ren):
    """Cast between the private and the shared type of a field where one of them is a pointer."""
    a, b = ctypes(pbody), ctypes(hbody)
    for f, h in ren.items():
        p, q = a.get(f), b.get(h)
        if not p or not q or p.endswith('[]') or q.endswith('[]') or '*' not in p + q:
            continue
        if p.replace('struct ', '') == q.replace('struct ', ''):
            continue
        text = re.sub(r'((?:->|\.)%s\s*=\s*)(?!=)([^;=]+);' % h, lambda m: '%s(%s)(%s);' % (m.group(1), q, m.group(2)) if not re.fullmatch(r'\(?\w+\)?', m.group(2)) else '%s(%s)%s;' % (m.group(1), q, m.group(2)), text)
        text = re.sub(r'(?<![\w>.&])((?:\w+(?:\([^()]*\))?(?:\[[^\]]*\])?(?:->|\.))+%s)\b(?!\s*=[^=])' % h, r'((%s)\1)' % p, text)
    return text


def convert(path, flags, known, dry):
    name = os.path.splitext(os.path.basename(path))[0]
    text = open(path).read()
    try:
        types = private_types(text, known, name)
    except (KeyError, SyntaxError, NameError, AttributeError) as e:
        return 'skip: layout %s' % (e.args[0] if e.args else e)
    if not types:
        return 'no candidate'
    text = rename_clashes(text, types)
    hold = {h: open(os.path.join(ROOT, 'include', h)).read() for h in set(HEAD.values())}
    ctx = T.header_ctx()
    outs = []
    try:
        for direct in (True, False):
            t, wraps, adds = text, [], []
            for k in ('BattleSide', 'BattleUnit', 'BattleHud', 'Battle'):
                p = types.get(k)
                if not p or p not in Layout(t).bodies:
                    continue
                names = methods_out(Layout(t).bodies[p][0])[1]
                view = methods_text(Layout(t).bodies[p][0]) if names and any(re.search(r'(?:->|\.)%s\s*\(' % n, t) for n in names) else ''
                b = Layout(t).bodies[p]
                t = t.replace(b[0], methods_out(b[0])[0], 1)
                t, casts = lift_members(t, p, k)
                t = apply_casts(t, casts, direct)
                body = Layout(t).bodies[p][0]
                keep = {}
                for n, bb in sorted(Layout(t).bodies.items(), key=lambda x: -x[1][1]):
                    if methods_out(bb[0])[1]:
                        tag = 'struct KEEP%d;' % len(keep)
                        keep[tag] = t[bb[1]:bb[2]]
                        t = t[:bb[1]] + tag + t[bb[2]:]
                if view:
                    v = k + 'View'
                    t = re.sub(r'\bstruct\s+%s\s*;[ \t]*\n?' % p, '', t)
                    at = Layout(t).bodies[p]
                    t = t[:at[2]] + '\nstruct %s;\n' % v + t[at[2]:]
                    at = Layout(t).bodies[p]
                    t = t[:at[2]] + re.sub(r'\b%s\b(?=\s*[*&])' % p, v, t[at[2]:])
                    if k == 'Battle':
                        t = re.sub(r'(?<![*\w] )(?<!\*)\bBattle_Get\(\)', '(%s *)Battle_Get()' % v, t)
                        t = re.sub(r'\bg_Battle\b(?!\s*;)', '((%s *)g_Battle)' % v, t)
                    methods = re.compile(r'\b(%s)\b' % '|'.join(re.escape(f[0]) for f in Layout(ctx + plain(t)).layout(p)[0]))
                marker = '\nMETHOD_USES '
                if view:
                    t += marker + ' '.join('x->%s;' % f for f in set(methods.findall(view)))
                t, ren, add = T.rewrite(t, p, k, HEAD[k], ctx)
                t = t.split(marker)[0]
                if view:
                    fields = methods.sub(lambda m: ren.get(m.group(1), m.group(1)), re.sub(r'\b%s\b' % p, v, view))
                    t = t.replace('struct %s;\n' % v, 'struct %s : %s {\n%s};\n' % (v, k, fields), 1)
                for tag, src in keep.items():
                    t = t.replace(tag, re.sub(r'\b%s\b' % p, k, src))
                wraps.append((body, Layout(ctx).bodies[k][0], ren))
                adds.append((k, add))
            t = re.sub(r'(?:extern\s+(?:"C"\s+)?)?(?:struct\s+)?\w+\s*\*\s*(?:Battle_Get\s*\(\s*(?:void)?\s*\)|g_Battle)\s*;[ \t]*\n?', '', t) if 'game/battle.h' in t else t
            c = t
            for w in wraps:
                c = cast_fields(c, *w)
            outs += [(t, adds), (c, adds)]
            if 'View : ' in t:
                for x in (t, c):
                    x = re.sub(r'(BattleUnitView \*\s*\w+ = )(?!\()', r'\1(BattleUnitView *)', x)
                    outs.append((re.sub(r'(BattleSideView \*\s*\w+ = )(?!\()', r'\1(BattleSideView *)', x), adds))
            for x in (t, c):
                if 'Actor' not in Layout(x).bodies and '"game/actor.h"' not in x:
                    outs.append((re.sub(r'(#include "game/battle(?:_unit)?\.h"\n)', r'#include "game/actor.h"\n\1', x, count=1), adds))
    except (KeyError, SyntaxError, NameError, ZeroDivisionError, AttributeError) as e:
        return 'skip: %s' % (e.args[0] if e.args else e)
    why, seen, first = '', set(), ''
    for t, adds in outs:
        if t in seen:
            continue
        seen.add(t)
        cur = dict(hold)
        try:
            for k, add in adds:
                if add:
                    cur[HEAD[k]] = T.insert_fields(cur[HEAD[k]], k, add)
        except KeyError as e:
            return 'skip: %s' % e.args[0]
        for h, s in cur.items():
            if s != hold[h]:
                open(os.path.join(ROOT, 'include', h), 'w').write(s)
        ok, why = T.compare(name, t, flags)
        if ok and not dry:
            open(path, 'w').write(t)
            if cur != hold:
                T.HEADERS.clear()
            return 'changed %s (%d new fields)' % (' '.join('%s->%s' % (v, k) for k, v in types.items()), sum(len(a) for _, a in adds))
        for h, s in cur.items():
            if s != hold[h]:
                open(os.path.join(ROOT, 'include', h), 'w').write(hold[h])
        if ok:
            return 'would change'
        first = why
    return 'skip: %s' % first


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='*')
    ap.add_argument('--from', dest='lo', default='08804000')
    ap.add_argument('--to', dest='hi', default='088BD700')
    ap.add_argument('--dry', action='store_true')
    ap.add_argument('--seconds', type=float, default=90)
    a = ap.parse_args()
    adopt_vectors.start()
    rows, t0 = matches.load(), time.time()
    files = [p for p, (x, _, _) in sorted(rows.items(), key=lambda r: r[1][0]) if p.count('/') == 1 and int(a.lo, 16) <= x < int(a.hi, 16)]
    with ThreadPoolExecutor(8) as ex:
        texts = dict(zip(files, ex.map(lambda p: open(os.path.join(ROOT, p)).read(), files)))
    done, last = {}, None
    while last != len([r for r in done.values() if r.startswith('changed')]):
        last = len([r for r in done.values() if r.startswith('changed')])
        known = known_functions(texts.values())
        for p in a.files or files:
            if done.get(p, '').startswith('changed') or not re.search(r'\bstruct\b', texts[p]):
                continue
            if time.time() - t0 > a.seconds:
                print('stopped after %d s; run again to continue' % a.seconds)
                break
            before = done.get(p)
            if before and before != 'no candidate':
                continue
            done[p] = convert(os.path.join(ROOT, p), matches.flagset(*rows[p][1:]), known, a.dry)
            texts[p] = open(os.path.join(ROOT, p)).read()
        else:
            continue
        break
    for p, r in done.items():
        if r != 'no candidate':
            print(p, r)


if __name__ == '__main__':
    main()
