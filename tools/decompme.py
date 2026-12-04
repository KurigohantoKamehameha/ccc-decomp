import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import lm
import matches


def target_asm(name):
    src = open(os.path.join(ROOT, 'asm', '0.s')).read()
    m = re.search(r'^glabel %s\n.*?^endlabel %s\n' % (re.escape(name), re.escape(name)), src, re.M | re.S)
    if not m:
        sys.exit('no function %s in asm/0.s' % name)
    lines = []
    for l in m.group(0).splitlines():
        l = re.sub(r'/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s*', '', l).rstrip()
        if l:
            lines.append(l)
    return '\n'.join(lines) + '\n'


PRELUDE = '''typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
#ifndef NULL
#define NULL 0
#endif
'''


def split_source(text, name):
    m = re.search(r'^[^\n;{}]*\b%s\s*\([^;{]*\)\s*\{' % re.escape(name), text, re.M)
    if not m:
        return text, ''
    depth, i = 0, m.end() - 1
    while i < len(text):
        if text[i] == '{':
            depth += 1
        elif text[i] == '}':
            depth -= 1
            if depth == 0:
                break
        i += 1
    body = text[m.start():i + 1]
    head = text[m.start():m.end() - 1].strip()
    ctx = text[:m.start()] + head + ';' + text[i + 1:]
    return ctx, body + '\n'


def flags_for(name):
    for p, (a, comp, opts) in matches.load().items():
        if os.path.splitext(os.path.basename(p))[0] == name:
            return opts
    return None


def main():
    if len(sys.argv) < 2:
        sys.exit('usage: decompme.py FUNC [SOURCE] [OUTDIR]\n'
                 'writes FUNC.s (target asm), FUNC.ctx.c (context: types and prototypes) and FUNC.src.c (the function, for the source editor)')
    name = sys.argv[1]
    source = sys.argv[2] if len(sys.argv) > 2 else None
    if source and not os.path.exists(source):
        sys.exit('source file not found: %s (leave it out for an empty context)' % source)
    out = sys.argv[3] if len(sys.argv) > 3 else os.getcwd()
    os.makedirs(out, exist_ok=True)
    open(os.path.join(out, name + '.s'), 'w').write(target_asm(name))
    ctx, body = split_source(lm.expand(open(source).read()), name) if source else ('', '')
    open(os.path.join(out, name + '.ctx.c'), 'w').write(PRELUDE + ctx)
    if body:
        open(os.path.join(out, name + '.src.c'), 'w').write(body)
    fl = flags_for(name)
    print('wrote %s.s (Target assembly), %s.ctx.c (Context)%s in %s' % (name, name, ', %s.src.c (source editor)' % name if source else '', out))
    print('decomp.me: New scratch -> PlayStation Portable -> SN Systems SNC 1.2.7503.0, flags -O2'
          + (' (this function is already matched with: %s)' % fl if fl else '; use C++ mode/.cpp when the game code needs it'))


if __name__ == '__main__':
    main()
