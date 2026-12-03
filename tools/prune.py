import re
import sys

TYPEDEF = re.compile(r'^typedef\b[^;{}]*?\b(\w+)\s*(?:\[[^\]]*\])?\s*;\s*$')
TYPEDEF_FN = re.compile(r'^typedef\b[^;{}]*?\(\s*\*?\s*(\w+)\s*\)\s*\([^;{}]*\)\s*;\s*$')
DEFINE = re.compile(r'^#define\s+(\w+)')
PROTO = re.compile(r'^(?:extern\s+(?:"C"\s+)?)?(?:static\s+)?[\w\s\*]+?\b(\w+)\s*\([^;{}]*\)\s*;\s*$')
VAR = re.compile(r'^extern\s+(?:"C"\s+)?[\w\s\*]+?\b(\w+)\s*(?:\[[^\]]*\])*\s*;\s*$')


KEYWORDS = {'if', 'while', 'for', 'switch', 'return', 'do', 'else', 'sizeof', 'case', 'goto'}


def decl_name(line):
    if not line or line[0].isspace() or '=' in line:
        return None
    for r in (TYPEDEF_FN, TYPEDEF, DEFINE, PROTO, VAR):
        m = r.match(line)
        if m and m.group(1) not in KEYWORDS:
            return m.group(1)
    return None


def prune(src):
    lines = src.split('\n')
    while True:
        text = '\n'.join(lines)
        drop = set()
        for i, l in enumerate(lines):
            n = decl_name(l)
            if not n:
                continue
            if len(re.findall(r'\b%s\b' % re.escape(n), text)) == len(re.findall(r'\b%s\b' % re.escape(n), l)):
                drop.add(i)
        if not drop:
            break
        lines = [l for i, l in enumerate(lines) if i not in drop]
    out = re.sub(r'\n{3,}', '\n\n', '\n'.join(lines))
    return out.lstrip('\n')


if __name__ == '__main__':
    for p in sys.argv[1:]:
        s = open(p).read()
        t = prune(s)
        if t != s:
            open(p, 'w').write(t)
            print(p)
