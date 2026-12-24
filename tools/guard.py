import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASM_OK = ('src/vfpu/', 'src/gu/guSetMatrix_internal.c', 'src/gu/sceGuBoneMatrix.c', 'src/libc/func_089933E4.c')
LIB = ('src/libc/', 'src/cri/', 'src/gu/', 'src/libm/', 'src/sas/', 'src/sdk/', 'src/vfpu/', 'src/libgcc/', 'src/libs/')
SDK_NAMES = re.compile(r'\bsceMpegMallocAvcEsBuf\b')
RULES = (
    (re.compile(r'\.(?:word|long|byte|half|hword|4byte|incbin)\b'), 'raw data directive (fake match)'),
    (re.compile(r'\b(?:__)?asm(?:__)?\s*(?:volatile\s*|__volatile__\s*)?\('), 'inline assembly outside the allowed list'),
    (re.compile(r'//|/\*'), 'comment'),
    (re.compile(r'alloc', re.I), 'the word "alloc" in a name'),
)


def problems(path, text=None):
    rel = os.path.relpath(os.path.abspath(path), ROOT).replace(os.sep, '/')
    if text is None:
        text = open(path, errors='replace').read()
    strings = ' '.join(re.findall(r'"(?:\\.|[^"\\\n])*"', text))
    code = re.sub(r'"(?:\\.|[^"\\\n])*"', '""', text)
    out = []
    for rx, why in RULES:
        src = strings if why.startswith('raw') else code
        if why.startswith('the word') and rel.startswith(LIB):
            continue
        if why.startswith('the word'):
            src = SDK_NAMES.sub('', src)
        if why.startswith('inline') and rel.startswith(ASM_OK):
            continue
        m = rx.search(src)
        if m:
            line = src.count('\n', 0, m.start()) + 1
            out.append('%s:%d: %s' % (rel, line, why))
    return out


def main():
    paths = sys.argv[1:]
    if not paths:
        for d, _, fs in os.walk(os.path.join(ROOT, 'src')):
            paths += [os.path.join(d, f) for f in fs if f.endswith(('.c', '.cpp'))]
    bad = [p for path in paths for p in problems(path)]
    for b in bad:
        print(b)
    print('%d file(s) checked, %d problem(s)' % (len(paths), len(bad)))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
