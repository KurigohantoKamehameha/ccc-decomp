import os
import re
import sys
from collections import defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

WIDTH = {'lb': 1, 'lbu': 1, 'sb': 1, 'lh': 2, 'lhu': 2, 'sh': 2, 'lw': 4, 'sw': 4, 'lwc1': 4, 'swc1': 4, 'lv.s': 4, 'sv.s': 4, 'lv.q': 16, 'sv.q': 16}
STORES = {'sb', 'sh', 'sw', 'swc1', 'sv.s', 'sv.q'}
INS = re.compile(r'^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+([\w.]+)\s*(.*)$')
SAVED = {'$s%d' % i for i in range(8)} | {'$fp'}
GENERIC = {'memset', 'memcpy', 'memmove', 'strcpy', 'strcmp', 'strlen', 'sprintf', 'Mem_Free', 'Heap_Free', 'Heap_New', 'Mem_New'}


def load(path='asm/0.s'):
    funcs = {}
    for name, body in re.findall(r'^glabel (\w+)\n(.*?)^endlabel \1', open(path).read(), re.M | re.S):
        ins = []
        for line in body.split('\n'):
            m = INS.match(line)
            if m:
                args = m.group(3).split('/*')[0].strip()
                ins.append((m.group(2), [a.strip() for a in args.split(',')] if args else []))
        funcs[name] = ins
    return funcs


def walk(name, ins, regs, rets, globs, fields, calls):
    regs = dict(regs)
    pending = None
    for op, ops in ins:
        if pending is not None:
            regs.update(pending)
            pending = None
        if op == 'lw' and len(ops) == 2:
            g = re.match(r'%lo\((\w+)\)\(\$\w+\)$', ops[1])
            if g and g.group(1) in globs:
                regs[ops[0]] = 0
                continue
        mem = re.match(r'(-?0x[0-9A-F]+|0)\((\$\w+)\)$', ops[-1]) if ops else None
        if op in WIDTH and mem and mem.group(2) in regs and len(ops) == 2:
            fields[regs[mem.group(2)] + int(mem.group(1), 16)][op].add(name)
            if op not in STORES:
                regs.pop(ops[0], None)
            continue
        if op == 'jal' and ops:
            if regs.get('$a0') == 0:
                calls[ops[0]].add(name)
            pending = {r: v for r, v in regs.items() if r in SAVED}
            regs = dict(pending)
            if ops[0] in rets:
                pending['$v0'] = 0
            continue
        if op == 'addiu' and len(ops) == 3 and ops[1] in regs and re.match(r'-?0x[0-9A-F]+$', ops[2]):
            regs[ops[0]] = regs[ops[1]] + int(ops[2], 16)
            continue
        if op in ('or', 'addu') and len(ops) == 3 and ops[2] == '$zero' and ops[1] in regs:
            regs[ops[0]] = regs[ops[1]]
            continue
        if op in ('or', 'addu') and len(ops) == 3 and ops[1] == '$zero' and ops[2] in regs:
            regs[ops[0]] = regs[ops[2]]
            continue
        if ops and ops[0].startswith('$') and op not in STORES and not op.startswith('b') and op not in ('jr', 'mtc1'):
            regs.pop(ops[0], None)


def run(funcs, params, rets, globs, rounds=6):
    seeds = {f: {'$a%d' % n: 0 for n in ns} for f, ns in params.items()}
    callers = defaultdict(set)
    for name, ins in funcs.items():
        for op, ops in ins:
            if op == 'jal' and ops:
                callers[ops[0]].add(name)
    for _ in range(rounds):
        fields, calls = defaultdict(lambda: defaultdict(set)), defaultdict(set)
        for name, ins in funcs.items():
            walk(name, ins, seeds.get(name, {}), rets, globs, fields, calls)
        added = False
        for name in list(seeds):
            for op, ops in funcs.get(name, []):
                if op == 'addiu' and len(ops) == 3:
                    m = re.match(r'%lo\((func_\w+|[A-Z]\w+)\)$', ops[2])
                    if m and m.group(1) in funcs and m.group(1) not in seeds and m.group(1) not in GENERIC:
                        seeds[m.group(1)] = {'$a0': 0}
                        added = True
        for callee, srcs in calls.items():
            if callee in GENERIC or callee not in funcs or callee in seeds:
                continue
            if len(srcs) >= max(1, 0.8 * len(callers[callee])):
                seeds[callee] = {'$a0': 0}
                added = True
        if not added:
            break
    return fields, seeds


def main():
    params, rets, globs = defaultdict(set), set(), set()
    for a in sys.argv[1:]:
        if a.startswith('vt:'):
            import vtables
            for f in vtables.vtables().get(a[3:], []):
                if f != 'func_0':
                    params[f].add(0)
        elif a.startswith('@'):
            rets.add(a[1:])
        elif a.startswith('*'):
            globs.add(a[1:])
        elif ':' in a:
            f, r = a.split(':')
            params[f].add(int(r[1:]))
    fields, seeds = run(load(), params, rets, globs)
    print('functions typed by a0: %d' % len(seeds))
    for off in sorted(fields):
        if 0 <= off < 0x10000:
            users = sorted(set().union(*fields[off].values()))
            print('%6X  %-14s %4d  %s' % (off, '/'.join(sorted(fields[off])), len(users), ' '.join(users[:4])))


if __name__ == '__main__':
    main()
