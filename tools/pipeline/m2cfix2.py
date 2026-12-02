import re
SZ = {'s32': 4, 'u32': 4, 'f32': 4, 'M2C_UNK': 4, 's16': 2, 'u16': 2, 's8': 1, 'u8': 1}
def fix_args(s, fn):
    m = re.search(r'(\b%s\s*\()([^)]*)\)\s*\{' % fn, s)
    if not m: return s
    ps = m.group(2)
    nums = [int(x) for x in re.findall(r'\barg(\d+)\b', ps)]
    if not nums or min(nums) == 0: return s
    add = ''.join('M2C_UNK arg%d, ' % i for i in range(min(nums)))
    return s[:m.start(2)] + add + s[m.start(2):]
def fix_steps(s):
    for ty, name in re.findall(r'^\s*(s32|u32|f32|M2C_UNK|s16|u16)\s*\*\s*(\w+);', s, re.M):
        sz = SZ[ty]
        def rep(m):
            k = int(m.group(2), 0)
            return '%s %s %d' % (name, m.group(1), k // sz) if k % sz == 0 else m.group(0)
        s = re.sub(r'\b%s\s*(\+=|-=)\s*(0x[0-9A-Fa-f]+|\d+)' % re.escape(name), rep, s)
    return s
def variants(s, fn):
    out = [s, fix_args(s, fn), fix_steps(s), fix_steps(fix_args(s, fn))]
    return list(dict.fromkeys(out))
import sys as _s
_s.path.insert(0, '/opt/game')
from m2cfix import ptrfix
def fix_addr(s):
    # (expr) + &D_x  /  &D_x + expr : byte offsets on a typed global
    s = re.sub(r'\+ &(D_[0-9A-F]{8})\)', r'+ (s8 *)&\1)', s)
    s = re.sub(r'\(&(D_[0-9A-F]{8}) \+', r'((s8 *)&\1 +', s)
    return s
def variants2(s, fn):
    out = []
    for v in variants(s, fn):
        out += [v, ptrfix(v), fix_addr(v), ptrfix(fix_addr(v)), re.sub(r'\bvoid \*', 's8 *', ptrfix(v))]
    return list(dict.fromkeys(out))

def _match_brace(s, i):
    d = 0
    for j in range(i, len(s)):
        if s[j] == '{': d += 1
        elif s[j] == '}':
            d -= 1
            if d == 0: return j
    return -1

def loopguard(s):
    """if (0 < E) { do { ... } while (V < E); }  ->  guard uses V (a for-loop's first test)."""
    out = s; pos = 0
    while True:
        m = re.compile(r'if \(0 < ([^{};]+?)\) \{\s*do \{').search(out, pos)
        if not m: break
        E = m.group(1)
        j = _match_brace(out, out.index('{', m.end() - 1))
        w = re.compile(r'\s*while \((\w+) < ' + re.escape(E) + r'\);').match(out, j + 1)
        if w:
            V = w.group(1)
            out = out[:m.start()] + 'if (%s < %s) {' % (V, E) + out[m.end() - len('do {') - (m.end() - m.start() - len('if (0 < %s) {' % E) - len('do {')):]
            # re-insert the do
            k = out.index('{', m.start()) + 1
            pos = k
        else:
            pos = m.end()
    return out

def loopguard2(s):
    # simpler form: keep everything, only rewrite the guard text
    def rep(m):
        E = m.group(1); start = m.end()
        k = s.find('do {', start)
        j = _match_brace(s, s.index('{', k))
        w = re.compile(r'\s*while \((\w+) < ' + re.escape(E) + r'\);').match(s, j + 1)
        return 'if (%s < %s) {' % (w.group(1), E) if w else m.group(0)
    return re.sub(r'if \(0 < ([^{};]+?)\) \{(?=(?:[^{};]*;)*\s*do \{)', rep, s)

def loopguard3(s):
    s = loopguard2(s)
    def rep(m):
        E = m.group(1); k = s.find('do {', m.end())
        if k < 0: return m.group(0)
        j = _match_brace(s, s.index('{', k))
        w = re.compile(r'\s*while \((\w+) < ' + re.escape(E) + r'\);').match(s, j + 1)
        return 'if (%s < %s) {' % (w.group(1), E) if w else m.group(0)
    return re.sub(r'if \(([^{};]+?) > 0\) \{(?=(?:[^{};]*;)*\s*do \{)', rep, s)
