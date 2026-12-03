import re
import sys
from collections import defaultdict

WIDTH = {'lb': 1, 'lbu': 1, 'sb': 1, 'lh': 2, 'lhu': 2, 'sh': 2, 'lw': 4, 'sw': 4, 'lwc1': 4, 'swc1': 4}
INS = re.compile(r'^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(\w+(?:\.\w+)?)\s*(.*)$')


def scan(symbol, text):
    fields = defaultdict(lambda: defaultdict(set))
    for name, body in re.findall(r'^glabel (\w+)\n(.*?)^endlabel \1', text, re.M | re.S):
        base = {}
        for line in body.split('\n'):
            m = INS.match(line)
            if not m:
                continue
            op, args = m.group(2), m.group(3).split('/*')[0].strip()
            ops = [a.strip() for a in args.split(',')]
            lo = re.match(r'%%lo\(%s(?: \+ (0x[0-9A-F]+))?\)\((\$\w+)\)$' % re.escape(symbol), ops[-1]) if ops else None
            if op in WIDTH and lo:
                fields[int(lo.group(1) or '0', 16)][op].add(name)
            elif op in WIDTH and len(ops) == 2:
                mm = re.match(r'(-?0x[0-9A-F]+|0)\((\$\w+)\)$', ops[1])
                if mm and mm.group(2) in base:
                    fields[base[mm.group(2)] + int(mm.group(1), 16)][op].add(name)
            if op == 'addiu' and len(ops) == 3 and ops[2] == '%%lo(%s)' % symbol:
                base[ops[0]] = 0
                continue
            if op == 'addiu' and len(ops) == 3 and ops[1] in base and re.match(r'-?0x[0-9A-F]+$', ops[2]):
                base[ops[0]] = base[ops[1]] + int(ops[2], 16)
                continue
            if ops and ops[0].startswith('$') and op not in ('sw', 'sh', 'sb', 'swc1') and not op.startswith('b') and op != 'jr':
                base.pop(ops[0], None)
            if op in ('jal', 'jalr'):
                for r in [r for r in base if r not in ('$s0', '$s1', '$s2', '$s3', '$s4', '$s5', '$s6', '$s7')]:
                    base.pop(r)
    return fields


def main():
    text = open('asm/0.s').read()
    for sym in sys.argv[1:]:
        f = scan(sym, text)
        print('%s: %d offsets' % (sym, len(f)))
        for off in sorted(f):
            ops = f[off]
            users = sorted(set().union(*ops.values()))
            print('  %5X  %-12s %3d  %s' % (off, '/'.join(sorted(ops)), len(users), ' '.join(users[:3])))


if __name__ == '__main__':
    main()
