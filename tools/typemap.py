import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from collections import defaultdict

WIDTH = {'lb': 1, 'lbu': 1, 'sb': 1, 'lh': 2, 'lhu': 2, 'sh': 2, 'lw': 4, 'sw': 4, 'lwc1': 4, 'swc1': 4, 'lv.s': 4, 'sv.s': 4, 'lv.q': 16, 'sv.q': 16}
STORES = {'sb', 'sh', 'sw', 'swc1', 'sv.s', 'sv.q'}
INS = re.compile(r'^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+([\w.]+)\s*(.*)$')
SAVED = {'$s%d' % i for i in range(8)} | {'$fp', '$sp'}
GENERIC = {'memset', 'memcpy', 'memmove', 'strcpy', 'strcmp', 'strlen', 'sprintf', 'Mem_Free', 'Heap_Free', 'Heap_New', 'Mem_New'}


def load(path='asm/0.s'):
    text = open(path).read()
    funcs = {}
    for name, body in re.findall(r'^glabel (\w+)\n(.*?)^endlabel \1', text, re.M | re.S):
        ins = []
        for line in body.split('\n'):
            m = INS.match(line)
            if m:
                ops = [a.strip() for a in m.group(3).split('/*')[0].split(',')] if m.group(3).strip() else []
                ins.append((m.group(2), ops))
        funcs[name] = ins
    return funcs


def walk(name, ins, seeds, fields, calls):
    regs = dict(seeds)
    pending = None
    for op, ops in ins:
        if pending:
            regs.update(pending)
            pending = None
        mem = re.match(r'(-?0x[0-9A-F]+|0)\((\$\w+)\)$', ops[-1]) if ops else None
        if op in WIDTH and mem and mem.group(2) in regs and len(ops) == 2:
            off = regs[mem.group(2)] + int(mem.group(1), 16)
            fields[off][op].add(name)
            if op not in STORES:
                regs.pop(ops[0], None)
            continue
        if op == 'jal' and ops:
            callee = ops[0]
            if '$a0' in regs and regs['$a0'] == 0:
                calls[callee].add(name)
            keep = {r: v for r, v in regs.items() if r in SAVED}
            pending = keep
            if callee in seeds.get('@ret', ()):
                pending['$v0'] = 0
            continue
        if op == 'addiu' and len(ops) == 3 and ops[1] in regs and re.match(r'-?0x[0-9A-F]+$', ops[2]):
            regs[ops[0]] = regs[ops[1]] + int(ops[2], 16)
            continue
        if op in ('or', 'addu', 'move') and len(ops) >= 2 and ops[1] in regs and (len(ops) == 2 or ops[2] == '$zero'):
            regs[ops[0]] = regs[ops[1]]
            continue
        if op in ('or', 'addu') and len(ops) == 3 and ops[2] in regs and ops[1] == '$zero':
            regs[ops[0]] = regs[ops[2]]
            continue
        if ops and ops[0].startswith('$') and op not in STORES and not op.startswith('b') and op not in ('jr', 'mtc1', 'jalr'):
            regs.pop(ops[0], None)
        if op == 'mfc1' and ops:
            regs.pop(ops[0], None)


def run(funcs, param_seeds, ret_funcs, global_ptrs, propagate=True, rounds=6):
    fields = defaultdict(lambda: defaultdict(set))
    seeds = {f: {'$a%d' % n: 0 for n in ns} for f, ns in param_seeds.items()}
    callers = defaultdict(set)
    for name, ins in funcs.items():
        for op, ops in ins:
            if op == 'jal' and ops:
                callers[ops[0]].add(name)
    for _ in range(rounds):
        fields = defaultdict(lambda: defaultdict(set))
        calls = defaultdict(set)
        for name, ins in funcs.items():
            s = dict(seeds.get(name, {}))
            s['@ret'] = ret_funcs
            body = list(ins)
            if global_ptrs:
                body2 = []
                for i, (op, ops) in enumerate(body):
                    body2.append((op, ops))
                body = body2
            walk_global(name, body, s, fields, calls, global_ptrs)
        if not propagate:
            break
        added = False
        for callee, srcs in calls.items():
            if callee in GENERIC or callee not in funcs or callee in seeds:
                continue
            if len(srcs) >= max(1, 0.8 * len(callers[callee])):
                seeds[callee] = {'$a0': 0}
                added = True
        if not added:
            break
    return fields, seeds


def walk_global(name, ins, seeds, fields, calls, global_ptrs):
    out = []
    for op, ops in ins:
        if op == 'lw' and len(ops) == 2:
            m = re.match(r'%lo\((\w+)\)\((\$\w+)\)$', ops[1])
            if m and m.group(1) in global_ptrs:
                out.append(('@load', [ops[0]]))
                continue
        out.append((op, ops))
    regs_seed = {k: v for k, v in seeds.items() if k != '@ret'}
    regs_seed['@ret'] = seeds['@ret']
    fixed = []
    for op, ops in out:
        fixed.append((op, ops))
    walk_with_loads(name, fixed, regs_seed, fields, calls)


def walk_with_loads(name, ins, seeds, fields, calls):
    regs = {k: v for k, v in seeds.items() if k.startswith('$')}
    rets = seeds['@ret']
    pending = None
    for op, ops in ins:
        if pending is not None:
            regs.update(pending)
            pending = None
        if op == '@load':
            regs[ops[0]] = 0
            continue
        mem = re.match(r'(-?0x[0-9A-F]+|0)\((\$\w+)\)$', ops[-1]) if ops else None
        if op in WIDTH and mem and mem.group(2) in regs and len(ops) == 2:
            off = regs[mem.group(2)] + int(mem.group(1), 16)
            fields[off][op].add(name)
            if op not in STORES:
                regs.pop(ops[0], None)
            continue
        if op == 'jal' and ops:
            if regs.get('$a0') == 0:
                calls[ops[0]].add(name)
            pending = {r: v for r, v in regs.items() if r in SAVED}
            regs = {r: v for r, v in regs.items() if r not in ('$v0', '$v1') and not r.startswith('$a') and not r.startswith('$t')}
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


def main():
    args = sys.argv[1:]
    params, rets, globs = defaultdict(set), set(), set()
    for a in args:
        if a.startswith('vt:'):
            import vtables
            for f in vtables.vtables().get(a[3:], []):
                if f != 'func_0':
                    params[f].add(0)
            continue
        if a.startswith('@'):
            rets.add(a[1:])
        elif a.startswith('*'):
            globs.add(a[1:])
        elif ':' in a:
            f, r = a.split(':')
            params[f].add(int(r[1:]))
    funcs = load()
    fields, seeds = run(funcs, params, rets, globs)
    print('functions typed by a0: %d' % len(seeds))
    for off in sorted(fields):
        if off < 0 or off > 0x10000:
            continue
        ops = fields[off]
        users = sorted(set().union(*ops.values()))
        print('%6X  %-14s %4d  %s' % (off, '/'.join(sorted(ops)), len(users), ' '.join(users[:4])))


if __name__ == '__main__':
    main()
