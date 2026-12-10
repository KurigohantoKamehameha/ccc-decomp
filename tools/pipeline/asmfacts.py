#!/usr/bin/env python3
"""Facts about one target function, read from asm/0.s, to write or fix a draft quickly.

usage: python3 tools/pipeline/asmfacts.py FUNC [FUNC...]   (run from the repo root)
       python3 tools/pipeline/asmfacts.py --check DRAFTS.json FUNC...   (drafts: {name: [score, source]})
       python3 tools/pipeline/asmfacts.py --check FILE.c FUNC...
       python3 tools/pipeline/asmfacts.py --protos [KNOWN_PROTOS.txt] OUT.txt   (Ghidra ApplyProtos lines
       for every function not in KNOWN: argument counts and return kind from the asm)
       python3 tools/pipeline/asmfacts.py --structs OUT.tsv   (per unmatched function and parameter: the field
       offsets and types it accesses, for Ghidra's ApplyStructs.java)

Prints: signature (live-in argument registers, return kind), frame and saved registers, every call with
the argument registers set for it (finds arguments Ghidra dropped) plus prototype guesses, field
accesses per base pointer with load/store types, globals used as struct bases, jump table case order,
and C++ shape hints (new, local objects with destructors, virtual calls, stack temporaries).
All of it is a linear scan over the instructions, so treat it as hints."""
import glob
import os
import re
import sys
from collections import OrderedDict, defaultdict

INT_ARGS = ['a0', 'a1', 'a2', 'a3', 'a4', 'a5', 'a6', 'a7']
FLT_ARGS = ['f12', 'f13', 'f14', 'f15', 'f16', 'f17', 'f18', 'f19']
LOADS = {'lb': 'char', 'lbu': 'unsigned char', 'lh': 'short', 'lhu': 'unsigned short', 'lw': 'int',
         'lwc1': 'float', 'lwl': 'int', 'lwr': 'int', 'lv.s': 'float', 'lv.q': 'vec4'}
STORES = {'sb': '8-bit', 'sh': '16-bit', 'sw': 'int', 'swc1': 'float', 'swl': 'int', 'swr': 'int',
          'sv.s': 'float', 'sv.q': 'vec4'}
BRANCH = re.compile(r'^(b|beq|bne|beqz|bnez|blez|bgtz|bltz|bgez|beql|bnel|beqzl|bnezl|blezl|bgtzl|bltzl|bgezl|bc1t|bc1f|bc1tl|bc1fl)$')

_ASM = None


def asm_text():
    global _ASM
    if _ASM is None:
        _ASM = open('asm/0.s').read()
    return _ASM


_BODIES = None


def bodies():
    global _BODIES
    if _BODIES is None:
        _BODIES = {m.group(1): m.group(2) for m in re.finditer(r'^glabel (\w+)\n(.*?)^endlabel \1', asm_text(), re.M | re.S)}
    return _BODIES


def parse(name):
    body = bodies().get(name)
    if body is None:
        sys.exit('no function ' + name)
    ins = []
    label = None
    for l in body.split('\n'):
        lm = re.match(r'\s*(?:jlabel |alabel )?(\.L[0-9A-F]+):?\s*$', l)
        if lm:
            label = lm.group(1)
            continue
        c = re.match(r'\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]+ \*/\s*(\S+)\s*(.*)$', l)
        if c:
            args = [a.strip().replace('$', '') for a in split_args(c.group(3))]
            ins.append({'addr': int(c.group(1), 16), 'op': c.group(2), 'args': args, 'label': label,
                        'text': c.group(2) + ' ' + c.group(3).replace('$', '')})
            label = None
    return ins


def split_args(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur)
            cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur)
    return out


def mem(arg):
    m = re.match(r'^(.*)\((\w+)\)$', arg)
    if not m:
        return None
    off = m.group(1).strip()
    sym = None
    lo = re.match(r'%lo\((\w+)(?:\s*\+\s*(0x[0-9A-Fa-f]+|\d+))?\)', off)
    if lo:
        sym = lo.group(1)
        off = int(lo.group(2), 0) if lo.group(2) else 0
    else:
        try:
            off = int(off, 0) if off else 0
        except ValueError:
            return None
    return off, m.group(2), sym


def regs_rw(i):
    op, a = i['op'], i['args']
    if op in ('jal', 'jalr'):
        reads = [] if op == 'jal' else [a[-1]]
        return reads, ['v0', 'v1', 'f0', 'ra']
    if op in LOADS or op in STORES:
        mm = mem(a[1]) if len(a) > 1 else None
        base = [mm[1]] if mm else []
        if op in STORES:
            return [a[0]] + base, []
        return base, [a[0]]
    if op in ('jr',):
        return [a[0]], []
    if BRANCH.match(op):
        return [x for x in a if not x.startswith('.') and not x.startswith('.L') and re.match(r'^[a-z]', x) and x not in ('zero',)], []
    if op in ('c.eq.s', 'c.lt.s', 'c.le.s', 'c.olt.s', 'c.ole.s', 'c.un.s', 'c.ult.s', 'c.ule.s', 'c.ueq.s'):
        return a, []
    if op in ('mtc1',):
        return [a[0]], [a[1]]
    if op in ('mfc1',):
        return [a[1]], [a[0]]
    if op in ('mult', 'multu', 'div', 'divu', 'madd', 'maddu'):
        return a[-2:], ['hi', 'lo']
    if op in ('mflo', 'mfhi'):
        return ['lo' if op == 'mflo' else 'hi'], [a[0]]
    if op in ('nop',) or not a:
        return [], []
    reg = re.compile(r'^(zero|at|v[01]|a[0-7]|t[0-9]|s[0-8]|fp|gp|sp|ra|f\d+)$')
    regs = [x for x in a if reg.match(x)]
    return regs[1:], regs[:1]


def live_in(ins):
    seen, live = set(), []
    for i in ins:
        r, w = regs_rw(i)
        for x in r:
            if x not in seen:
                seen.add(x)
                if x in INT_ARGS or x in FLT_ARGS:
                    live.append(x)
        for x in w:
            seen.add(x)
    return live


def signature(ins):
    live = live_in(ins)
    ni = max([INT_ARGS.index(x) + 1 for x in live if x in INT_ARGS] or [0])
    nf = max([FLT_ARGS.index(x) + 1 for x in live if x in FLT_ARGS] or [0])
    ret = 'void'
    for k, i in enumerate(ins):
        if i['op'] == 'jr' and i['args'] == ['ra']:
            cand = [ins[k + 1]] if k + 1 < len(ins) else []
            j = k - 1
            while j >= 0 and len(cand) < 12:
                c = ins[j]
                if c['op'] in ('jal', 'jalr') or BRANCH.match(c['op']):
                    break
                cand.append(c)
                j -= 1
            for c in cand:
                _, w = regs_rw(c)
                if 'v0' in w:
                    ret = 'int'
                if 'f0' in w:
                    ret = 'float'
    return ni, nf, ret


def frame(ins):
    size, saved = 0, []
    for i in ins[:40]:
        if i['op'] == 'addiu' and i['args'][:2] == ['sp', 'sp'] and i['args'][2].startswith('-'):
            size = int(i['args'][2][1:], 0)
        if i['op'] in ('sw', 'swc1') and i['args'][1].endswith('(sp)'):
            r = i['args'][0]
            if re.match(r'^(s[0-8]|fp|ra|f2[0-9]|f3[01])$', r) and r not in saved:
                saved.append(r)
    return size, saved


CALLER_SAVED = set(INT_ARGS) | set(FLT_ARGS) | {'v0', 'v1', 'at', 'ra', 'hi', 'lo'} | {'t%d' % n for n in range(10)} | {
    'f%d' % n for n in range(20)}


def calls(ins, params=()):
    out = []
    setr = OrderedDict()
    block = set()
    dirty = set()
    skip = -1
    for k, i in enumerate(ins):
        if i['label'] is not None:
            block = set()
        if k == skip:
            continue
        if BRANCH.match(i['op']):
            block = set()
            continue
        if i['op'] in ('jal', 'jalr'):
            d = ins[k + 1] if k + 1 < len(ins) else None
            regs = OrderedDict(setr)
            sure = set(block)
            if d:
                _, w = regs_rw(d)
                for x in w:
                    regs[x] = d['text']
                    sure.add(x)
            target = i['args'][0] if i['op'] == 'jal' else 'jalr ' + i['args'][-1]
            for x in list(regs):
                if x in INT_ARGS and regs[x].startswith('lui ') and '%hi(' not in regs[x]:
                    last = max(j for j in range(k + 2) if x in regs_rw(ins[j])[1])
                    if any(ins[j]['op'] == 'mtc1' and ins[j]['args'][0] == x for j in range(last + 1, k + 2)):
                        del regs[x]
                        sure.discard(x)
            ia = [x for x in INT_ARGS if x in regs]
            fa = [x for x in FLT_ARGS if x in regs]
            uses_ret = None
            for j in ins[k + 2:k + 8]:
                r, w = regs_rw(j)
                if 'v0' in r or 'f0' in r:
                    uses_ret = 'f0' if 'f0' in r else 'v0'
                    break
                if 'v0' in w or j['op'] in ('jal', 'jalr'):
                    break
            if d:
                dirty |= set(regs_rw(d)[1])
            kept = []
            for group in (INT_ARGS, FLT_ARGS):
                for x in group:
                    if x in params and x not in dirty and x not in regs:
                        kept.append(x)
                    else:
                        break
            out.append((i['addr'], target, ia, fa, uses_ret, {x: regs[x] for x in ia + fa}, sure, kept))
            dirty |= CALLER_SAVED
            setr = OrderedDict()
            block = set()
            skip = k + 1
            continue
        _, w = regs_rw(i)
        dirty |= set(w)
        for x in w:
            if x in INT_ARGS or x in FLT_ARGS:
                setr[x] = i['text']
                block.add(x)
    return out


def stack_layout(ins, size, saved):
    soff = {mem(i['args'][1])[0] for i in ins[:40] if i['op'] in ('sw', 'swc1') and i['args'][1].endswith('(sp)')
            and i['args'][0] in saved}
    top = min(soff) if soff else size
    slots = {}
    for i in ins:
        op, a = i['op'], i['args']
        if op == 'addiu' and len(a) == 3 and a[1] == 'sp' and a[0] != 'sp':
            try:
                slots.setdefault(int(a[2], 0), set()).add('&')
            except ValueError:
                pass
        elif op in ('or', 'addu', 'move') and len(a) == 3 and a[1] == 'sp' and a[2] == 'zero':
            slots.setdefault(0, set()).add('&')
        elif (op in LOADS or op in STORES) and len(a) > 1 and a[1].endswith('(sp)'):
            mm = mem(a[1])
            if mm and mm[0] not in soff and mm[0] < top:
                slots.setdefault(mm[0], set()).add(LOADS.get(op) or STORES.get(op))
    offs = sorted(o for o in slots if o < top)
    merged = []
    for o in offs:
        if (merged and '&' not in slots[o] and '&' not in slots[merged[-1][0]] and slots[o] == slots[merged[-1][0]]
                and o == merged[-1][1] + 4):
            merged[-1][1] = o
            merged[-1][2] += 1
        else:
            merged.append([o, o, 1])
    out = []
    for n, (o, last, cnt) in enumerate(merged):
        end = merged[n + 1][0] if n + 1 < len(merged) else top
        if cnt > 1:
            out.append('0x%X-0x%X %s x%d' % (o, last, '/'.join(sorted(slots[o])), cnt))
            continue
        kind = ('address taken' if '&' in slots[o] else '') + (
            (', ' if '&' in slots[o] and len(slots[o]) > 1 else '') + '/'.join(sorted(x for x in slots[o] if x != '&')))
        out.append('0x%X %s (%d bytes to 0x%X%s)' % (o, kind, end - o, end,
                                                  ', 16-aligned' if o % 16 == 0 and o and '&' in slots[o] else ''))
    return out, top


def describe(text):
    op, _, rest = text.partition(' ')
    a = [x.strip() for x in split_args(rest)]
    if op in ('or', 'addu', 'move') and len(a) == 3 and a[2] == 'zero':
        return a[1]
    if op in ('ori', 'addiu') and len(a) == 3 and a[1] == 'zero':
        return a[2]
    if op in ('mov.s',) and len(a) == 2:
        return a[1]
    if op in ('addiu',) and len(a) == 3:
        return '%s+%s' % (a[1], a[2])
    if op in LOADS and len(a) == 2:
        return '%s[%s]' % (op, a[1])
    return text


def fields(ins):
    alias = {r: 'arg%d' % n for n, r in enumerate(INT_ARGS)}
    hi = {}
    acc = defaultdict(dict)
    for i in ins:
        op, a = i['op'], i['args']
        if i['label'] is not None:
            pass
        if op == 'lui' and len(a) == 2 and a[1].startswith('%hi('):
            hi[a[0]] = re.match(r'%hi\((\w+)', a[1]).group(1)
            alias[a[0]] = None
            continue
        if op == 'addiu' and len(a) == 3 and a[2].startswith('%lo('):
            s = re.match(r'%lo\((\w+)(?:\s*\+\s*(\S+))?\)', a[2])
            alias[a[0]] = '&' + s.group(1) + ('+' + s.group(2) if s.group(2) else '')
            continue
        if op in ('or', 'addu', 'move') and len(a) == 3 and a[2] == 'zero':
            alias[a[0]] = alias.get(a[1])
            continue
        if op in LOADS or op in STORES:
            mm = mem(a[1])
            if mm:
                off, base, sym = mm
                if sym:
                    bname = '&' + sym
                else:
                    bname = alias.get(base)
                if base == 'sp':
                    bname = 'sp'
                if bname:
                    kind = LOADS.get(op) or STORES.get(op)
                    prev = acc[bname].get(off)
                    acc[bname][off] = kind if not prev or prev == kind else prev + '/' + kind
                if op in LOADS:
                    alias[a[0]] = ('%s->%X' % (bname, off)) if bname and op == 'lw' else None
            continue
        _, w = regs_rw(i)
        for x in w:
            alias[x] = None
    return acc


def jumptables(ins, name):
    out = []
    for i in ins:
        if i['op'] == 'lui' and len(i['args']) == 2 and '%hi(jtbl_' in i['args'][1]:
            jt = re.search(r'(jtbl_\w+)', i['args'][1]).group(1)
            data = ''.join(open(f).read() for f in glob.glob('asm/data/*.s'))
            t = re.search(r'dlabel %s\n(.*?)enddlabel' % jt, data, re.S)
            if not t:
                continue
            labs = re.findall(r'\.word (\S+)', t.group(1))
            bound = [int(j['args'][2], 0) for j in ins if j['op'] == 'sltiu' and j['addr'] < i['addr']]
            if bound:
                labs = labs[:bound[-1]]
            base = None
            sl = [j for j in ins if j['op'] == 'sltiu' and j['addr'] < i['addr']]
            if sl:
                src = sl[-1]['args'][1]
                for j in reversed([j for j in ins if j['addr'] < sl[-1]['addr']]):
                    _, w = regs_rw(j)
                    if src in w:
                        if j['op'] == 'addiu' and j['args'][2].startswith('-'):
                            base = int(j['args'][2][1:], 0)
                        break
            base = base or 0
            seen = OrderedDict()
            for n, lb in enumerate(labs):
                seen.setdefault(lb, []).append(n + base)
            order = sorted(seen, key=lambda lb: int(lb[2:], 16) if lb.startswith('.L') else 0)
            out.append((jt, base, [(lb, seen[lb]) for lb in order]))
    return out


def cpp_hints(ins, cl):
    h = []
    for k, (addr, tgt, ia, fa, ur, regs, sure, _) in enumerate(cl):
        if tgt == 'Mem_New':
            nxt = cl[k + 1][1] if k + 1 < len(cl) else None
            size = regs.get('a0', '')
            h.append('Mem_New(%s) at %08X then %s: `new T` (null check + ctor call => T has a ctor; no ctor call '
                     'but null check => empty inline ctor)' % (size.split()[-1] if size else '?', addr, nxt))
        if 'a1' in regs and re.search(r'ori a1, zero, 0x2$', regs['a1']) and 'a0' in regs and \
                re.search(r'(or|addiu) a0, sp', regs['a0']):
            h.append('%s(local, 2) at %08X: destructor of a local object (write C++ with a class whose ~T() is %s)'
                     % (tgt, addr, tgt))
        if tgt.startswith('jalr'):
            h.append('indirect call at %08X: if preceded by `lw vt, OFF(obj); lh; lw 4` it is a virtual call; '
                     'the vptr offset is OFF (EDG puts the vptr after the class\'s own members)' % addr)
    sp_st = set()
    for i in ins:
        if i['op'] in ('sw', 'swc1') and i['args'][1].endswith('(sp)'):
            mm = mem(i['args'][1])
            if mm and i['args'][0] not in ('ra',) and not re.match(r'^(s[0-8]|fp|f2[0-9])$', i['args'][0]):
                sp_st.add(mm[0])
    if sp_st:
        h.append('stack stores at sp+%s: locals/temps (address-taken locals, holder objects, by-value '
                 'struct args at sp+0)' % ','.join('0x%X' % x for x in sorted(sp_st)))
    return h


CTYPES = {'char': 'char', 'undefined1': 'char', 'byte': 'unsigned char', 'uchar': 'unsigned char', 'bool': 'unsigned char',
          'short': 'short', 'undefined2': 'short', 'ushort': 'unsigned short', 'word': 'unsigned short',
          'float': 'float', 'int': 'int', 'uint': 'int', 'undefined4': 'int'}


def top_args(s):
    n, depth, cur = [], 0, ''
    for ch in s:
        if ch in '([':
            depth += 1
        elif ch in ')]':
            depth -= 1
        if ch == ',' and depth == 0:
            n.append(cur)
            cur = ''
        else:
            cur += ch
    if cur.strip():
        n.append(cur)
    return n


def check(name, src):
    ins = parse(name)
    ni, nf, ret = signature(ins)
    out = []
    m = re.search(r'([\w \*]+?)\s*\b%s\s*\(([^)]*)\)\s*\{' % re.escape(name), src)
    if m:
        params = [x.strip() for x in m.group(2).split(',') if x.strip() and x.strip() != 'void']
        dfl = [k for k, x in enumerate(params) if re.match(r'^(float|double)\b', x) and '*' not in x]
        dint = len(params) - len(dfl)
        if dint != ni or len(dfl) != nf:
            out.append('signature: draft has %d int + %d float params, asm reads %d int + %d float (%s)'
                       % (dint, len(dfl), ni, nf, ', '.join(live_in(ins))))
        dret = m.group(1).strip()
        if (ret == 'void') != (dret == 'void'):
            out.append('return: draft %s, asm %s' % (dret, ret))
        if ret == 'float' and 'float' not in dret:
            out.append('return: asm returns a float in f0')
        body = src[m.end():]
    else:
        body = src
    seen = set()
    for addr, tgt, ia, fa, ur, regs, sure, _ in calls(ins):
        if tgt.startswith('jalr') or tgt in seen:
            continue
        seen.add(tgt)
        n_i = max([INT_ARGS.index(x) + 1 for x in ia if x in sure] or [0])
        n_f = max([FLT_ARGS.index(x) + 1 for x in fa if x in sure] or [0])
        for cm in re.finditer(r'\b%s\s*\(' % re.escape(tgt), body):
            depth, j = 1, cm.end()
            while j < len(body) and depth:
                depth += {'(': 1, ')': -1}.get(body[j], 0)
                j += 1
            got = len(top_args(body[cm.end():j - 1]))
            if got < n_i + n_f:
                out.append('call %s: draft passes %d args, asm sets %s' % (tgt, got, ', '.join(
                    '%s=%s' % (x, describe(regs[x])) for x in ia + fa if x in sure)))
            break
    acc = fields(ins)
    for fm in re.finditer(r'\*\s*\((\w+)\s*\*\)\s*\(\s*\(?\s*(?:int|uint|void \*|char \*)?\)?\s*(param_\d+)\s*\+\s*(0x[0-9a-fA-F]+|\d+)\s*\)', body):
        ty, pn, off = fm.group(1), int(fm.group(2).split('_')[1]) - 1, int(fm.group(3), 0)
        want = acc.get('arg%d' % pn, {}).get(off)
        have = CTYPES.get(ty)
        if want and have and have not in want.split('/') and not (have in ('char', 'unsigned char') and want == '8-bit') \
                and not (have in ('short', 'unsigned short') and want == '16-bit'):
            key = (pn, off)
            if key not in seen:
                seen.add(key)
                out.append('field param_%d+0x%X: draft %s, asm %s' % (pn + 1, off, ty, want))
    return out


def run_check(path, names):
    import json
    if path.endswith('.json'):
        drafts = {n: v[1] for n, v in json.load(open(path)).items()}
    else:
        src = open(path).read()
        drafts = {n: src for n in names}
    for n in names:
        if n not in drafts:
            print('== %s: no draft' % n)
            continue
        res = check(n, drafts[n])
        print('== %s: %s' % (n, 'no disagreements found' if not res else ''))
        for r in res:
            print('  ' + r)


def passthrough(ins, ni, nf, counts):
    written = set()
    for k, i in enumerate(ins):
        if i['op'] in ('jal', 'jalr'):
            d = ins[k + 1] if k + 1 < len(ins) else None
            w = set(written)
            if d:
                w |= set(regs_rw(d)[1])
            if i['op'] == 'jal' and i['args'][0] in counts:
                ci, cf = counts[i['args'][0]]
                for r in INT_ARGS[:ci]:
                    if r not in w:
                        ni = max(ni, INT_ARGS.index(r) + 1)
                for r in FLT_ARGS[:cf]:
                    if r not in w:
                        nf = max(nf, FLT_ARGS.index(r) + 1)
            break
        if BRANCH.match(i['op']) or i['op'] == 'jr':
            break
        written |= set(regs_rw(i)[1])
    return ni, nf


def run_protos(known_path, out_path):
    known = set()
    if known_path and os.path.exists(known_path):
        known = {l.split('\t')[0] for l in open(known_path) if '\t' in l}
    counts = {}
    if known_path and os.path.exists(known_path):
        for l in open(known_path):
            if '\t' not in l:
                continue
            nm, sig = l.rstrip('\n').split('\t', 1)
            ps = sig[sig.find('(') + 1:sig.rfind(')')].strip()
            ps = [] if ps in ('', 'void') else [x.strip() for x in ps.split(',')]
            counts[nm] = (sum(1 for x in ps if not re.match(r'^(float|double)\b', x) or '*' in x),
                          sum(1 for x in ps if re.match(r'^(float|double)\b', x) and '*' not in x))
    n = 0
    with open(out_path, 'w') as f:
        for name in bodies():
            if name in known or name.startswith('jtbl_'):
                continue
            try:
                ins = parse(name)
                ni, nf, ret = signature(ins)
                ni, nf = passthrough(ins, ni, nf, counts)
            except Exception:
                continue
            params = ['int p%d' % k for k in range(ni)] + ['float f%d' % k for k in range(nf)]
            f.write('%s\t%s %s(%s)\n' % (name, ret, name, ', '.join(params) or 'void'))
            n += 1
    print('%d prototypes -> %s' % (n, out_path))


TYPEMAP = {'char': 'char', 'unsigned char': 'uchar', '8-bit': 'uchar', 'short': 'short', 'unsigned short': 'ushort',
           '16-bit': 'ushort', 'int': 'int', 'float': 'float'}


def run_structs(out_path, game_end=0x0896E000):
    import sys as _s
    _s.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
    import matches
    done = matches.addresses()
    n = 0
    with open(out_path, 'w') as f:
        for name, body in bodies().items():
            m = re.search(r'/\* [0-9A-F]+ ([0-9A-F]{8})', body)
            if not m:
                continue
            addr = int(m.group(1), 16)
            if addr in done or addr >= game_end:
                continue
            try:
                ins = parse(name)
                ni, nf, ret = signature(ins)
                acc = fields(ins)
            except Exception:
                continue
            for k in range(ni):
                fl = acc.get('arg%d' % k)
                if not fl or len(fl) < 2:
                    continue
                items = []
                for off, kind in sorted(fl.items()):
                    if off < 0 or off > 0x4000:
                        continue
                    ty = TYPEMAP.get(kind.split('/')[0])
                    if ty:
                        items.append('%X:%s' % (off, ty))
                if len(items) >= 2:
                    f.write('%s\t%d\t%s\n' % (name, k, ','.join(items)))
                    n += 1
    print('%d parameter structs -> %s' % (n, out_path))


def main():
    names = sys.argv[1:]
    if not names:
        sys.exit(__doc__)
    if names[0] == '--structs':
        run_structs(names[1])
        return
    if names[0] == '--protos':
        run_protos(names[1] if len(names) > 2 else None, names[-1])
        return
    if names[0] == '--check':
        run_check(names[1], names[2:])
        return
    for name in names:
        ins = parse(name)
        ni, nf, ret = signature(ins)
        size, saved = frame(ins)
        print('== %s  (%d instructions, frame 0x%X, saves %s)' % (name, len(ins), size, ' '.join(saved) or '-'))
        print('signature: %s %s(%s)' % (ret, name, ', '.join(['int p%d' % n for n in range(ni)] +
                                                               ['float f%d' % n for n in range(nf)]) or 'void'))
        if nf:
            print('  floats travel in f12.. independently of a0..: the source order of int and float params '
                  'is free; match the call sites')
        params = INT_ARGS[:ni] + FLT_ARGS[:nf]
        cl = calls(ins, params)
        protos = OrderedDict()
        print('calls:')
        for addr, tgt, ia, fa, ur, regs, sure, kept in cl:
            pname = {x: ('p%d' % INT_ARGS.index(x)) if x in INT_ARGS else ('f%d' % FLT_ARGS.index(x)) for x in kept}
            print('  %08X %s(%s)%s%s' % (addr, tgt, ', '.join('%s%s=%s' % (x, '' if x in sure else '?', describe(regs[x])) for x in ia + fa),
                                       '  -> uses ' + ur if ur else '',
                                       ('  [%s still hold%s %s from entry: maybe passed on]' % (
                                           ', '.join(kept), 's' if len(kept) == 1 else '', ', '.join(pname[x] for x in kept))) if kept else ''))
            if not tgt.startswith('jalr'):
                r = 'float' if ur == 'f0' else ('int' if ur else 'void')
                n_i = max([INT_ARGS.index(x) + 1 for x in ia if x in sure] or [0])
                n_f = max([FLT_ARGS.index(x) + 1 for x in fa if x in sure] or [0])
                old = protos.get(tgt)
                if old:
                    r = old[0] if old[0] != 'void' else r
                    n_i, n_f = max(n_i, old[1]), max(n_f, old[2])
                protos[tgt] = (r, n_i, n_f)
        print('prototypes (from registers set in the call\'s own block; `?` above = set earlier, maybe an argument):')
        for t, (r, n_i, n_f) in protos.items():
            print('  %s %s(%s);' % (r, t, ', '.join(['int'] * n_i + ['float'] * n_f) or 'void'))
        lay, top = stack_layout(ins, size, saved)
        if lay:
            print('stack locals (below the saved registers at 0x%X):' % top)
            for l in lay:
                print('  ' + l)
        acc = fields(ins)
        if 'sp' in acc:
            soff = [mem(i['args'][1])[0] for i in ins[:40] if i['op'] in ('sw', 'swc1') and i['args'][1].endswith('(sp)')
                    and i['args'][0] in saved]
            acc['sp'] = {o: v for o, v in acc['sp'].items() if o not in soff}
            if not acc['sp']:
                del acc['sp']
        if acc:
            print('fields (offset: access type):')
            for b in sorted(acc, key=lambda x: (x != 'sp', x)):
                print('  %s: %s' % (b, ', '.join('%X %s' % (o, t) for o, t in sorted(acc[b].items()))))
        for jt, base, order in jumptables(ins, name):
            print('jump table %s (cases from %d), bodies in address order -> write the cases in this order:' % (jt, base))
            print('  ' + ' | '.join('%s: %s' % (lb, ','.join(hex(c) for c in cs[:8]) + ('...' if len(cs) > 8 else '')) for lb, cs in order))
        for h in cpp_hints(ins, cl):
            print('hint: ' + h)
        print()


if __name__ == '__main__':
    main()
