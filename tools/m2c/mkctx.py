"""Prototypes of every matched function (from src/) as an m2c context: real argument counts/types."""
import re, glob, os
os.chdir('/home/claude/ccc-decomp')
P = {}
def norm(t):
    t = t.strip()
    if '*' in t: return 'void *'
    if re.search(r'\b(float)\b', t): return 'float'
    if re.search(r'\bdouble\b', t): return 'double'
    if re.search(r'\blong long\b', t): return 's64'
    if t in ('void', ''): return 'void'
    return 'int'
for f in glob.glob('src/*.cpp') + glob.glob('src/*/*.c') + glob.glob('src/*/*.cpp'):
    s = open(f).read()
    for m in re.finditer(r'^(?:extern "C" )?(?:static )?(?:inline )?([\w\s\*]+?)\s*\b(func_[0-9A-F]{8}|[a-z_]\w*)\s*\(([^()]*)\)\s*\{', s, re.M):
        ret, name, args = m.groups()
        if not name.startswith('func_'): continue
        if ret.strip() in ('return', 'else', 'if'): continue
        a = [x for x in args.split(',') if x.strip()]
        if a == ['void']: a = []
        params = []
        for x in a:
            x = x.strip()
            if x == '...': params.append('...'); continue
            x = re.sub(r'\b\w+\s*$', '', x) if re.search(r'[\w\*]\s+\w+$', x) or '*' in x and re.search(r'\w$', x) else x
            params.append(norm(x))
        P[name] = '%s %s(%s);' % (norm(ret), name, ', '.join(params) or 'void')
# m2c's own signature for every drafted function (matched ones above take priority)
for df in glob.glob('/opt/game/d/m2c_*.py'):
    d = {}; exec(open(df).read(), d)
    for n, vs in d['CANDS'].items():
        if n in P: continue
        m = re.search(r'^([\w\s\*]+?)\s*\b%s\(([^()]*)\)\s*\{' % n, vs[0], re.M)
        if not m: continue
        ret, args = m.groups()
        a = [x.strip() for x in args.split(',') if x.strip() and x.strip() != 'void']
        P[n] = '%s %s(%s);' % (norm(ret), n, ', '.join(norm(re.sub(r'\barg\d+$', '', x)) for x in a) or 'void')
open('/opt/game/ctx.h', 'w').write('typedef int s32; typedef unsigned int u32; typedef long long s64;\n' + '\n'.join(sorted(P.values())) + '\n')
print(len(P), 'prototypes')
