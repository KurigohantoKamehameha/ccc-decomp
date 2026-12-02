import re
import sys

def strip_c(s):
    out, i, n = [], 0, len(s)
    while i < n:
        c = s[i]
        if c in '"\'':
            j = i + 1
            while j < n and s[j] != c:
                j += 2 if s[j] == '\\' else 1
            out.append(s[i:j + 1]); i = j + 1
        elif s.startswith('//', i):
            j = s.find('\n', i)
            i = n if j < 0 else j
        elif s.startswith('/*', i):
            j = s.find('*/', i + 2)
            k = n if j < 0 else j + 2
            out.append('\n' * s.count('\n', i, k) if s.count('\n', i, k) else ' '); i = k
        else:
            out.append(c); i += 1
    t = ''.join(out)
    t = re.sub(r'^# \d+ "[^"\n]*"[ \d]*\n', '', t, flags=re.M)
    t = re.sub(r'[ \t]+$', '', t, flags=re.M)
    t = re.sub(r'\n{3,}', '\n\n', t).strip('\n')
    return t + '\n'

def strip_py(s):
    import ast
    import io
    import tokenize
    lines = s.split('\n')
    drop = set()
    tree = ast.parse(s)
    for node in ast.walk(tree):
        if isinstance(node, (ast.Module, ast.FunctionDef, ast.AsyncFunctionDef, ast.ClassDef)) and node.body:
            d = node.body[0]
            if isinstance(d, ast.Expr) and isinstance(getattr(d, 'value', None), ast.Constant) and isinstance(d.value.value, str):
                if len(node.body) == 1:
                    ind = lines[d.lineno - 1][:len(lines[d.lineno - 1]) - len(lines[d.lineno - 1].lstrip())]
                    lines[d.lineno - 1] = ind + 'pass'
                    drop.update(range(d.lineno, d.end_lineno))
                else:
                    drop.update(range(d.lineno - 1, d.end_lineno))
    cut = {}
    for tok in tokenize.generate_tokens(io.StringIO(s).readline):
        if tok.type == tokenize.COMMENT:
            r, c = tok.start
            if r == 1 and tok.string.startswith('#!'):
                continue
            cut[r - 1] = min(c, cut.get(r - 1, c))
    out = []
    for i, l in enumerate(lines):
        if i in drop:
            continue
        if i in cut:
            l2 = l[:cut[i]].rstrip()
            if not l2.strip():
                continue
            l = l2
        out.append(l)
    t = re.sub(r'\n{3,}', '\n\n', '\n'.join(out)).strip('\n') + '\n'
    t = re.sub(r'^(import [^\n]+\n|from [^\n]+\n)\n(?=\S)', r'\1\n', t)
    return t

def strip_sh(s):
    out, here = [], None
    for i, l in enumerate(s.split('\n')):
        if here is not None:
            out.append(l)
            if l.strip() == here:
                here = None
            continue
        m = re.search(r"<<-?\s*['\"]?(\w+)['\"]?", l)
        if i == 0 and l.startswith('#!'):
            out.append(l)
        elif l.lstrip().startswith('#'):
            continue
        else:
            out.append(l)
        if m and not l.lstrip().startswith('#'):
            here = m.group(1)
    return re.sub(r'\n{3,}', '\n\n', '\n'.join(out)).strip('\n') + '\n'

def strip_file(p):
    s = open(p).read()
    if p.endswith('.py'):
        t = strip_py(s)
    elif p.endswith(('.sh', '.bat')):
        t = strip_sh(s)
    else:
        t = strip_c(s)
    if t != s:
        open(p, 'w').write(t)

if __name__ == '__main__':
    for p in sys.argv[1:]:
        strip_file(p)
