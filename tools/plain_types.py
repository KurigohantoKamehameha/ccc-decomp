#!/usr/bin/env python3
"""Replace decompiler type names (undefined4, uint, s32, M2C_UNK, M2C_FIELD) in sources with plain C types.

Only names the file itself defines are replaced; their typedef lines go away and a file is written only when it still
compiles to the original code.

  python3 tools/plain_types.py files...
"""
import multiprocessing as mp
import os
import re
import sys
from concurrent.futures import ProcessPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import adopt_types
import adopt_vectors
import matches
from tidy import close, split_args

NAMES = set('''s8 u8 s16 u16 s32 u32 s64 u64 f32 f64 M2C_UNK undefined undefined1 undefined2 undefined3 undefined4 undefined8
byte uchar ushort uint ulong longlong ulonglong bool word dword size_t code'''.split())
TYPEDEF = re.compile(r'[ \t]*typedef\s+((?:unsigned |signed )?(?:long long|char|short|int|long|float|double|s32))\s+(\w+)(\(\))?;[ \t]*')


def fields(text):
    """M2C_FIELD(value, type *, offset) written out."""
    text = re.sub(r'^#define M2C_FIELD.*\n', '', text, flags=re.M)
    while True:
        at = text.rfind('M2C_FIELD(')
        if at < 0:
            return text
        end = close(text, at + 9)
        value, kind, off = split_args(text[at + 10:end - 1])
        value = value if re.match(r'\w+$', value) else '(%s)' % value
        text = text[:at] + '(*(%s)((char *)%s + %s))' % (kind, value, off) + text[end:]


def plain(text):
    names = {m.group(2): (m.group(1), m.group(3)) for m in TYPEDEF.finditer(text) if m.group(2) in NAMES}
    if not names:
        return text
    text = TYPEDEF.sub(lambda m: '' if m.group(2) in names else m.group(0), text)
    if 'M2C_FIELD(' in text:
        text = fields(text)
    code = names.pop('code', None)
    if code and re.search(r'\bcode\b', text):
        text = re.sub(r'(?=^(?!#|\s*$))', 'typedef int code();\n', text, count=1, flags=re.M)
    for _ in range(2):
        text = re.sub(r'"(?:\\.|[^"\\])*"|(?<!->)(?<!\.)\b(%s)\b' % '|'.join(names or ['\0']),
                      lambda m: names[m.group(1)][0] if m.group(1) else m.group(0), text)
    text = re.sub(r'\b(unsigned|signed) (?:unsigned|signed) ', r'\1 ', text)
    return re.sub(r'\n{3,}', '\n\n', text).lstrip('\n')


def work(job):
    path, flags = job
    old = open(os.path.join(ROOT, path)).read()
    new = plain(old)
    if new == old:
        return path, None, 'nothing to do'
    ok, why = adopt_types.compare(os.path.splitext(os.path.basename(path))[0], new, flags)
    return path, new if ok else None, why


def main():
    rows = matches.load()
    jobs = [(f, matches.flagset(*rows[f][1:])) for f in sys.argv[1:]]
    n = 0
    with ProcessPoolExecutor(min(8, os.cpu_count() or 1), mp_context=mp.get_context('fork'), initializer=adopt_vectors.start) as ex:
        for p, v, why in ex.map(work, jobs, chunksize=4):
            if v:
                n += 1
                open(os.path.join(ROOT, p), 'w').write(v)
            else:
                print('kept', p, why[:140])
    print('%d of %d rewritten' % (n, len(jobs)))


if __name__ == '__main__':
    main()
