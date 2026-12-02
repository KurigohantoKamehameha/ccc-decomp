"""CANDS for unmatched game functions whose opcode sequence equals an already matched one:
the twin's source with symbols renamed position by position (from the two functions' asm)."""
import re, glob, sys, collections, os, pickle
sys.path.insert(0, '/home/claude/ccc-decomp/tools'); os.chdir('/home/claude/ccc-decomp')
import lm, rabbitizer
from target import lines_of
txt = lm.TXT
F = [(n, int(a, 16)) for n, s, a in re.findall(r'^nonmatching (\w+), (0x[0-9A-F]+)\n\nglabel \w+\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})', txt, re.M)]
src = {}
for f in glob.glob('src/*.cpp') + glob.glob('src/*.c') + glob.glob('src/*/*.c') + glob.glob('src/*/*.cpp'):
    m = re.search(r'0x([0-9A-F]{8})', open(f).read())
    if m: src[int(m.group(1), 16)] = f
game = lambda a: a < 0x0896E000 or 0x0899EFF8 <= a < 0x089A67AC
def sig(n):
    try: return tuple(rabbitizer.Instruction(w).getOpcodeName() for w in lm.func_words(n)[0])
    except BaseException: return None
def syms(n):
    out = []
    for l in lines_of(n):
        m = re.search(r'(?:jal\s+|j\s+|%hi\(|%lo\()([A-Za-z_][\w.]*)', l)
        out.append(m.group(1) if m else None)
    return out
groups = collections.defaultdict(list)
for n, a in F:
    if game(a):
        g = sig(n)
        if g: groups[g].append((n, a))
C = {}
for g, v in groups.items():
    done = [(n, a) for n, a in v if a in src]
    for n, a in v:
        if a in src: continue
        for tn, ta in done[:4]:
            ren = {tn: n}; ok = True
            for x, y in zip(syms(tn), syms(n)):
                if x and y and x != y:
                    x = re.sub(r'\+.*', '', x); y = re.sub(r'\+.*', '', y)
                    if ren.get(x, y) != y: ok = False; break
                    ren[x] = y
            if not ok: continue
            s = open(src[ta]).read()
            s = re.sub(r'^/\*.*?\*/\n', '', s, count=1, flags=re.S)
            s = re.sub(r'\b(%s)\b' % '|'.join(map(re.escape, sorted(ren, key=len, reverse=True))), lambda m: ren[m.group(1)], s)
            C.setdefault(n, []).append(s)
CANDS = C
print(len(C), 'candidates', file=sys.stderr)
