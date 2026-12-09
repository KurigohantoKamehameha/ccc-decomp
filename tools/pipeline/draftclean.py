#!/usr/bin/env python3
"""Turn a matching m2c or Ghidra draft into plainer C, for a final hand polish.

usage: python3 tools/pipeline/draftclean.py IN.c NAME > OUT.c

- field accesses through a pointer variable or parameter (`M2C_FIELD(p, s32 *, 0x4C)`,
  `*(int *)(param_1 + 0x4c)`, `*(int *)((int)param_1 + 0x4c)`) become `p->f4C`, with one generated struct per
  base and the variable retyped as a pointer to it;
- m2c/Ghidra type names become C types, comments and the typedef/macro boilerplate are dropped.
The output must be re-verified (tools/bt.py); keep the original when it no longer matches."""
import re
import sys

CT = {'s8': 'signed char', 'u8': 'unsigned char', 's16': 'short', 'u16': 'unsigned short', 's32': 'int',
      'u32': 'unsigned int', 'f32': 'float', 'f64': 'double', 's64': 'long long', 'u64': 'unsigned long long',
      'M2C_UNK': 'int', 'undefined': 'unsigned char', 'undefined1': 'unsigned char', 'undefined2': 'unsigned short',
      'undefined4': 'int', 'undefined8': 'long long', 'byte': 'unsigned char', 'uchar': 'unsigned char',
      'ushort': 'unsigned short', 'uint': 'unsigned int', 'ulong': 'unsigned int', 'bool': 'unsigned char',
      'dword': 'unsigned int', 'word': 'unsigned short', 'longlong': 'long long', 'ulonglong': 'unsigned long long'}
SIZE = {'signed char': 1, 'unsigned char': 1, 'char': 1, 'short': 2, 'unsigned short': 2, 'int': 4,
        'unsigned int': 4, 'float': 4, 'double': 8, 'long long': 8, 'unsigned long long': 8}


def strip_noise(s):
    s = re.sub(r'/\*.*?\*/', '', s, flags=re.S)
    s = re.sub(r'//[^\n]*', '', s)
    out = []
    for l in s.split('\n'):
        if re.match(r'\s*(typedef\s+(unsigned|signed|int|long|short|char|float|double|struct\s+\w+\s+\w+;)|#define|#ifndef|#endif|#include)', l):
            continue
        if re.match(r'\s*typedef [^;{]*;\s*$', l) and 'struct' not in l:
            continue
        out.append(l)
    s = '\n'.join(out)
    for k, v in CT.items():
        s = re.sub(r'\b%s\b' % k, v, s)
    return s


def field_type(t):
    t = t.strip().rstrip('*').strip()
    return t if t in SIZE else ('void *' if t.endswith('*') or t not in SIZE else t)


def collect(s):
    acc = {}
    for m in re.finditer(r'M2C_FIELD\((\w+), ([\w ]+?\*+), (0x[0-9A-Fa-f]+|\d+)\)', s):
        base, ty, off = m.group(1), m.group(2), int(m.group(3), 0)
        inner = ty[:-1].strip()
        acc.setdefault(base, {})[off] = inner if inner in SIZE else 'void *'
    for m in re.finditer(r'\*\s*\(([\w ]+?\*+)\)\s*\(\s*(?:\(int\))?\s*(param_\d+|p\d+|arg\d+)\s*\+\s*(0x[0-9A-Fa-f]+|\d+)\s*\)', s):
        ty, base, off = m.group(1), m.group(2), int(m.group(3), 0)
        inner = ty[:-1].strip()
        acc.setdefault(base, {})[off] = inner if inner in SIZE else 'void *'
    for m in re.finditer(r'\(\(void \*\)\(\((?:signed |unsigned )?char \*\)(\w+) \+ (0x[0-9A-Fa-f]+|\d+)\)\)', s):
        acc.setdefault(m.group(1), {}).setdefault(int(m.group(2), 0), 'char[]')
    return acc


def struct_def(name, fields):
    parts, pos = [], 0
    offs = sorted(fields)
    for k, off in enumerate(offs):
        ty = fields[off]
        if ty == 'char[]':
            nxt = offs[k + 1] if k + 1 < len(offs) else off + 4
            if off < pos:
                return None
            if off > pos:
                parts.append('char pad%X[0x%X];' % (pos, off - pos))
            parts.append('char f%X[0x%X];' % (off, nxt - off))
            pos = nxt
            continue
        sz = SIZE.get(ty, 4)
        if off < pos:
            return None
        if off > pos:
            parts.append('char pad%X[0x%X];' % (pos, off - pos))
        parts.append('%s f%X;' % (ty, off) if not ty.endswith('*') else '%sf%X;' % (ty, off))
        pos = off + sz
    return 'struct %s { %s };' % (name, ' '.join(parts))


def clean(s, name):
    s = strip_noise(s)
    acc = collect(s)
    defs = []
    for k, (base, fields) in enumerate(sorted(acc.items())):
        sn = 'S%d' % k
        d = struct_def(sn, fields)
        if not d:
            continue
        s2 = s
        s2 = re.sub(r'M2C_FIELD\(%s, ([\w ]+?\*+), (0x[0-9A-Fa-f]+|\d+)\)' % base,
                    lambda m: '%s->f%X' % (base, int(m.group(2), 0)), s2)
        s2 = re.sub(r'\*\s*\(([\w ]+?\*+)\)\s*\(\s*(?:\(int\))?\s*%s\s*\+\s*(0x[0-9A-Fa-f]+|\d+)\s*\)' % base,
                    lambda m: '%s->f%X' % (base, int(m.group(2), 0)), s2)
        s2 = re.sub(r'\(\(void \*\)\(\((?:signed |unsigned )?char \*\)%s \+ (0x[0-9A-Fa-f]+|\d+)\)\)' % base,
                    lambda m: '%s->f%X' % (base, int(m.group(1), 0)), s2)
        s2 = re.sub(r'(\(|,\s*|^\s*|;\s*)((?:const )?(?:void|int|unsigned int|signed char|unsigned char|short|unsigned short|char)\s*\**\s*)(%s)\b(?=\s*[,);=])' % base,
                    lambda m: '%sstruct %s *%s' % (m.group(1), sn, m.group(3)), s2, flags=re.M)
        if s2 != s:
            s = s2
            defs.append(d)
    s = re.sub(r'\n\s*return;\s*\n(\s*\})', r'\n\1', s)
    s = re.sub(r'\bNULL\b', '0', s)
    for k, sn in enumerate(sorted(set(re.findall(r'\bS_\w+?_p\d+\b', s)), key=lambda x: (not x.startswith('S_' + name), x))):
        s = re.sub(r'\b%s\b' % sn, 'T%d' % k, s)
    fake = set(x for x in re.findall(r'\bD_([0-9A-F]+)\b', s) if int(x, 16) < 0x08800000)
    for x in fake:
        s = re.sub(r'\n\s*extern [^;\n]*\bD_%s\b[^;\n]*;' % x, '', s)
        s = re.sub(r'\(\w+\)\s*&D_%s\b|&D_%s\b|\bD_%s\b' % (x, x, x), '0x%s' % x.lstrip('0') if x.lstrip('0') else '0', s)
    s = re.sub(r'\n{3,}', '\n\n', s).strip() + '\n'
    return '\n'.join(defs) + ('\n' if defs else '') + s


if __name__ == '__main__':
    print(clean(open(sys.argv[1]).read(), sys.argv[2]), end='')
