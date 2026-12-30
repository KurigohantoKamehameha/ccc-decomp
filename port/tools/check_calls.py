#!/usr/bin/env python3
"""Find calls that only work with the PSP's argument registers.

The original code has functions that pass their arguments on without naming them, callers that leave arguments out, gaps in front of
64-bit arguments and results left in a register. Here arguments are on the stack, so each of those reads the wrong value.

usage: check_calls.py BUILD_FOLDER      (a configured and built port, e.g. build/port/linux-x86)
"""
import collections
import concurrent.futures
import glob
import json
import os
import re
import shlex
import subprocess
import sys
import tempfile

HEAD = re.compile(r'^;; Function (?:.*? )?\(?(\S+?), funcdef_no=', re.M)


# Calls through a pointer that rightly pass nothing.
BARE_CALLS = {'Crt_CallHook', 'GameFlow_SetLoadState', 'GameFlow_SetState', 'GfxCmd_RunCallback', 'func_08985A54', 'func_08996128',
              'func_08988230', 'sceGuSwapBuffers'}
LIBRARY = {'strlen': 4, 'strcmp': 8, 'strncmp': 12, 'strcpy': 8, 'strncpy': 12, 'strcat': 8, 'strchr': 8, 'strrchr': 8, 'strstr': 8,
           'memcpy': 12, 'memmove': 12, 'memset': 12, 'memcmp': 12, 'atoi': 4, 'toupper': 4, 'tolower': 4, 'strcasecmp': 8,
           'strncasecmp': 12, 'sinf': 4, 'cosf': 4, 'atan2f': 8, 'sqrtf': 4, 'fabsf': 4, 'floorf': 4, 'powf': 8, 'fmodf': 8}


def arg_bytes(text):
    """Stack bytes of a parameter list as the compiler prints it, or None if it has a structure by value."""
    text = text.strip()
    if text in ('', 'void'):
        return 0, False
    total, depth, part, parts = 0, 0, '', []
    for ch in text:
        depth += (ch in '(<[') - (ch in ')>]')
        if ch == ',' and not depth:
            parts.append(part)
            part = ''
        else:
            part += ch
    parts.append(part)
    wide = False
    for p in parts:
        if '*' in p or '&' in p or '(' in p:
            total += 4
        elif re.search(r'\blong long|\bdouble\b|\b[su]64\b', p):
            total += 8
            wide = True
        elif p.strip() == '...':
            return None, False
        elif re.match(r'\s*(const )?struct ', p):
            return None, False
        else:
            total += 4
    return total, wide


def kind(mode):
    return {'SF': 'float', 'XF': 'float', 'DF': 'double', 'DI': '64-bit', None: 'none'}.get(mode, 'int')


def result_kind(text):
    text = re.sub(r'\b(static|extern|inline|const|__attribute__\(\(.*?\)\))\b', '', text).strip()
    if '*' in text:
        return 'int'
    if re.search(r'\bfloat\b', text):
        return 'float'
    if re.search(r'\bdouble\b', text):
        return 'double'
    if re.search(r'\blong long|\b[su]64\b|\bu?int64_t\b|\bll\b', text):
        return '64-bit'
    if text.startswith('struct'):
        return 'struct'
    return 'none' if re.search(r'\bvoid$', text) else 'int'


def scan(entry):
    folder = tempfile.mkdtemp()
    args = shlex.split(entry['command'])
    args = args[:args.index('-o')] + args[args.index('-o') + 2:]
    args = [a for a in args if a not in ('-O2', '-g', '-w', '-MD') and not a.startswith('-M')]
    args = [a for i, a in enumerate(args) if not a.endswith('.d') and not a.endswith('.o')]
    dump = os.path.join(folder, 'd')
    run = subprocess.run(args + ['-O0', '-fno-defer-pop', '-mpreferred-stack-boundary=2', '-mno-sse2', '-mfpmath=387', '-Wreturn-type', '-fdump-tree-gimple=' + dump + '.g', '-fdump-rtl-expand=' + dump + '.r',
                                 '-o', dump + '.o'], cwd=entry['directory'], capture_output=True, text=True)
    name = os.path.basename(entry['file'])
    defs, calls = {}, []
    if run.returncode:
        return name, defs, calls, ['does not compile: ' + run.stderr[:200]]
    source = entry['file']
    rtl = open(dump + '.r', errors='replace').read()
    heads = [(m.start(), m.group(1)) for m in HEAD.finditer(rtl)]
    gimple = open(dump + '.g', errors='replace').read()
    signs = re.findall(r'^(?:__attribute__\(\(.*?\)\)\n)*([^\n(]*?)\b([\w.]+) \((.*)\)\n\{', gimple, re.M)
    byname = collections.defaultdict(list)
    for res, fn, params in signs:
        byname[fn.split('.')[0]].append((result_kind(res), arg_bytes(params)))
    for i, (pos, fn) in enumerate(heads):
        body = rtl[pos:heads[i + 1][0] if i + 1 < len(heads) else len(rtl)]
        plain = fn
        m = re.match(r';; Function (\S+)', body)
        if m:
            plain = re.sub(r'.*::', '', m.group(1))
        if len(byname.get(plain, [])) == 1:
            defs[fn] = (source,) + byname[plain][0]
        for c in re.finditer(r'\(call_insn.*?\n\n|\(call_insn.*?(?=\n\()', body, re.S):
            t = c.group(0)
            m = re.search(r'\(call \(mem:QI \(symbol_ref:SI \("\*?([^"]+)"\)', t)
            res = re.search(r'\(set \(reg:(\w+)', t)
            after = re.search(r'\(call \(mem.*?\n\s*\(const_int (\d+)', t, re.S)
            # The stack may be tidied up before the result is copied.
            following = re.split(r'\n(?=\()', body[c.start() + 5:c.start() + 4000])[1:4]
            used = False
            for f in following:
                if not f.startswith('(insn'):
                    break
                used = used or re.search(r'\(reg:\w+ (0 ax|8 st)\)\)', f)
            calls.append((fn, m.group(1) if m else None, int(after.group(1)) if after else -1,
                          kind(res.group(1) if res else None), bool(used)))
    notes = sorted(set(re.findall(r'(\S+?:\d+):\d+: warning: (?:no return statement|control reaches end)', run.stderr)))
    return name, defs, calls, ['no result: ' + n for n in notes]


def main():
    build = os.path.abspath(sys.argv[1])
    database = subprocess.run(['ninja', '-C', build, '-t', 'compdb'], capture_output=True, text=True, check=True).stdout
    entries = [e for e in json.loads(database[database.index('['):]) if re.search(r'\.(c|cpp)$', e['file']) and ' -c ' in e['command']]
    defs, calls, notes = {}, [], []
    with concurrent.futures.ProcessPoolExecutor(min(12, os.cpu_count())) as pool:
        for name, d, c, n in pool.map(scan, entries, chunksize=4):
            for fn, what in d.items():
                defs[(name, fn)] = what
                defs.setdefault(fn, what)
            calls += [(name,) + x for x in c]
            notes += n
    short = lambda p: os.path.relpath(p, build).replace('../', '')
    bad = collections.defaultdict(set)
    by_value = collections.defaultdict(set)
    inside = collections.defaultdict(list)
    find = lambda file, fn: defs.get((file, fn)) or defs.get(fn)
    for file, caller, callee, size, res, used in calls:
        inside[(file, caller)].append((callee, size))
    for file, caller, callee, size, res, used in calls:
        if callee is None and size == 0 and caller not in BARE_CALLS:
            bad['pointer called without arguments, check what it points to'].add('%s %s' % (file, caller))
        if callee in LIBRARY and 0 <= size < LIBRARY[callee]:
            bad['too few arguments'].add('%s %s -> %s: %d of %d bytes' % (file, caller, callee, size, LIBRARY[callee]))
        if not callee or not find(file, callee):
            continue
        source, want, (need, wide) = find(file, callee)
        where = '%s %s -> %s' % (file, caller, callee)
        if need is None and size >= 0:
            by_value[callee].add((size, where))
        if need is None or size < 0:
            continue
        if size < need:
            bad['too few arguments'].add('%s: %d of %d bytes' % (where, size, need))
        elif size > need and wide:
            bad['64-bit arguments shifted'].add('%s: %d instead of %d bytes' % (where, size, need))
        elif size > need:
            lost = []
            for x, n in inside[(os.path.basename(source), callee)]:
                other = x and find(os.path.basename(source), x)
                if n < size and (not x or (other and (other[2][0] or 0) > n)):
                    lost.append(x)
            if lost:
                bad['arguments may be passed on unnamed'].add('%s: %s calls %s' % (short(source), callee, lost[0] or 'a pointer'))
        wrong = res != want and {res, want} != {'int', '64-bit'} if used else want in ('float', 'double') and res not in ('float', 'double')
        if wrong or (used and res == '64-bit' and want == 'int'):
            bad['result'].add('%s: %s, but it returns %s' % (where, res, want))
    # The PSP passes a large structure as a pointer to it, so some callers just say pointer.
    for callee, sizes in by_value.items():
        if len({s for s, _ in sizes}) > 1 or not callee.startswith('_Z'):
            bad['structure by value, compare the sizes'] |= {'%s: %d bytes' % (w, s) for s, w in sizes}
    for n in notes:
        bad['falls off the end'].add(n.replace('no result: ', ''))
    for title in sorted(bad):
        print('== %s (%d)' % (title, len(bad[title])))
        print('\n'.join('  ' + x for x in sorted(bad[title])))
    print('%d functions, %d calls checked' % (sum(isinstance(k, tuple) for k in defs), len(calls)))


if __name__ == '__main__':
    main()
