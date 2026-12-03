import re
import sys

TYPES = [
    ({'lwc1', 'swc1', 'lv.s', 'sv.s'}, 'float', 4),
    ({'lw', 'sw'}, 'int', 4),
    ({'lhu'}, 'unsigned short', 2),
    ({'lh'}, 'short', 2),
    ({'sh'}, 'short', 2),
    ({'lb'}, 'signed char', 1),
    ({'lbu', 'sb'}, 'unsigned char', 1),
]
SIZE = {'lb': 1, 'lbu': 1, 'sb': 1, 'lh': 2, 'lhu': 2, 'sh': 2, 'lw': 4, 'sw': 4, 'lwc1': 4, 'swc1': 4, 'lv.s': 4, 'sv.s': 4, 'lv.q': 16, 'sv.q': 16}


def pick(ops):
    size = max(SIZE[o] for o in ops)
    if size == 16:
        return 'float', 16, 4
    for keys, ty, sz in TYPES:
        if sz == size and ops & keys:
            if ty == 'int' and ops & {'lwc1', 'swc1'}:
                return 'float', 4, 1
            return ty, sz, 1
    return 'int', 4, 1


def build(name, fields, total, names=None):
    names = names or {}
    lines = ['typedef struct %s {' % name]
    pos = 0
    for off in sorted(fields):
        if off < pos or off >= total:
            continue
        ty, sz, n = pick(fields[off])
        if off % min(sz, 4):
            continue
        if off > pos:
            lines.append('    char pad%X[0x%X];' % (pos, off - pos))
        fname = names.get(off, 'f%X' % off)
        lines.append('    %s %s%s;' % (ty, fname, '[%d]' % (sz // 4) if n > 1 else ''))
        pos = off + sz
    if pos < total:
        lines.append('    char pad%X[0x%X];' % (pos, total - pos))
    lines.append('} %s;' % name)
    return '\n'.join(lines)


def parse(path):
    fields = {}
    for l in open(path):
        m = re.match(r'\s*([0-9A-F]+)\s+(\S+)\s+\d+', l)
        if m:
            fields[int(m.group(1), 16)] = set(m.group(2).split('/'))
    return fields


if __name__ == '__main__':
    print(build(sys.argv[2], parse(sys.argv[1]), int(sys.argv[3], 16)))
