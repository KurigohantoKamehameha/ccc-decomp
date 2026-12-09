import json, os, re, glob, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
GH_SIGS_ALL = os.environ.get('GH_SIGS_ALL', '/mnt/d/CCC/ghidra_out3/sigs.txt:/mnt/d/CCC/ghidra_out2/sigs.txt').split(':')

HDR = r'''typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
typedef int int3; typedef unsigned int uint3; typedef long long int5; typedef long long int6; typedef long long int7; typedef unsigned long long uint5; typedef unsigned long long uint6; typedef unsigned long long uint7; typedef unsigned long long undefined5; typedef unsigned long long undefined6; typedef unsigned long long undefined7;
#define true 1
#define false 0
#define CONCAT11(a,b) ((unsigned short)(((unsigned)(a)<<8)|(unsigned char)(b)))
#define CONCAT22(a,b) ((unsigned)(((unsigned)(a)<<16)|(unsigned short)(b)))
#define CONCAT44(a,b) ((((unsigned long long)(a))<<32)|(unsigned)(b))
#define SUB41(x,n) ((unsigned char)((x)>>((n)*8)))
#define SUB42(x,n) ((unsigned short)((x)>>((n)*8)))
#define SUB84(x,n) ((unsigned)((x)>>((n)*8)))
#define ZEXT14(x) ((unsigned)(unsigned char)(x))
#define ZEXT24(x) ((unsigned)(unsigned short)(x))
#define SEXT14(x) ((int)(signed char)(x))
#define SEXT24(x) ((int)(short)(x))
#define ZEXT48(x) ((unsigned long long)(unsigned)(x))
#define SEXT48(x) ((long long)(int)(x))
#define CONCAT31(a,b) ((unsigned)(((unsigned)(a)<<8)|(unsigned char)(b)))
#define CONCAT13(a,b) ((unsigned)(((unsigned)(a)<<24)|((unsigned)(b)&0xffffff)))
#define CONCAT21(a,b) ((unsigned)(((unsigned)(a)<<8)|(unsigned char)(b)))
#define CONCAT12(a,b) ((unsigned)(((unsigned)(a)<<16)|(unsigned short)(b)))
#define CONCAT211(a,b,c) ((unsigned)(((unsigned)(a)<<16)|((unsigned)(unsigned char)(b)<<8)|(unsigned char)(c)))
#define SUB21(x,n) ((unsigned char)((x)>>((n)*8)))
#define ZEXT12(x) ((unsigned short)(unsigned char)(x))
#define SEXT12(x) ((short)(signed char)(x))
#define CARRY4(a,b) ((unsigned)(a) + (unsigned)(b) < (unsigned)(a))
'''

PFX = {'pi': 'int *', 'pu': 'unsigned int *', 'ps': 'short *', 'pus': 'unsigned short *', 'pc': 'char *', 'pb': 'unsigned char *',
       'pf': 'float *', 'pp': 'void **', 'pv': 'void *', 'ppi': 'int **', 'ppc': 'char **', 'ppu': 'unsigned int **',
       'i': 'int', 'u': 'unsigned int', 's': 'short', 'us': 'unsigned short', 'c': 'char', 'b': 'unsigned char',
       'f': 'float', 'p': 'void *', 'uc': 'unsigned char', 'l': 'long long', 'ul': 'unsigned long long', 'd': 'double',
       'pcVar': 'char *', 'pa': 'void *', '': 'int'}

def load_names():
    a2n = {}
    for f in glob.glob(os.path.join(ROOT, 'asm', '*.s')) + glob.glob(os.path.join(ROOT, 'asm', '*', '*.s')):
        for m in re.finditer(r'^(?:glabel|dlabel)\s+(\w+)\s*\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})', open(f, errors='ignore').read(), re.M):
            a2n.setdefault(int(m.group(2), 16), m.group(1))
    for l in open(os.path.join(ROOT, 'symbols', 'symbol_addrs.txt')):
        m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)', l)
        if m: a2n[int(m.group(2), 16)] = m.group(1)
    return a2n

def load_sigs(path):
    S = {}
    if path and os.path.exists(path):
        for l in open(path):
            p = l.rstrip('\n').split('\t')
            if len(p) >= 4: S[p[0]] = p[3]
    return S

def fix_proto(proto, name):
    p = re.sub(r'\b(\w+)\s*\(', name + '(', proto, count=1) if name else proto
    p = p.replace('undefined ', 'void ', 1) if p.startswith('undefined ') else p
    p = re.sub(r'\b__\w+\b', '', p)
    return p

UNPROTO_ALL = False
_ASIG = None
def addr_sigs():
    global _ASIG
    if _ASIG is None:
        _ASIG = {}
        for path in GH_SIGS_ALL:
            if not os.path.exists(path): continue
            for l in open(path):
                p = l.rstrip('\n').split('\t')
                if len(p) >= 4:
                    try: _ASIG.setdefault(int(p[1], 16), p[3])
                    except ValueError: pass
    return _ASIG
def float_proto(name, n2a):
    a = n2a.get(name)
    sg = addr_sigs().get(a) if a is not None else None
    if not sg or not re.search(r'\b(float|double)\b', sg): return None
    m = re.search(r'\(([^)]*)\)', sg); args = m.group(1).strip() if m else ''
    tys = []
    for x in ([] if args in ('', 'void') else args.split(',')):
        tys.append('void *' if '*' in x else ('float' if 'float' in x else ('double' if 'double' in x else 'int')))
    head = sg.strip().split('(')[0]
    ret = 'void *' if '*' in head else ('float' if head.startswith('float') else ('void' if head.startswith(('void', 'undefined ')) else 'int'))
    return '%s %s(%s);' % (ret, name, ', '.join(tys) or 'void')
_N2A = None
LIBP = {k: v + ';' for k, v in json.load(open(os.path.join(ROOT, 'symbols', 'libprotos.json'))).items()} if os.path.exists(os.path.join(ROOT, 'symbols', 'libprotos.json')) else {}
LOCAL_SIZES = {'undefined4': 4, 'uint': 4, 'int': 4, 'float': 4, 'undefined2': 2, 'ushort': 2, 'short': 2,
               'undefined1': 1, 'uchar': 1, 'byte': 1, 'char': 1, 'undefined8': 8}


def merge_split_arrays(s):
    decls = list(re.finditer(r'^(\s*)(\w+)\s+local_([0-9a-f]+);\n', s, re.M))
    runs, cur = [], []
    for m in decls:
        ty, off = m.group(2), int(m.group(3), 16)
        sz = LOCAL_SIZES.get(ty)
        if sz and cur and cur[-1].group(2) == ty and int(cur[-1].group(3), 16) - off == sz and cur[-1].end() == m.start():
            cur.append(m)
            continue
        if len(cur) > 1:
            runs.append(cur)
        cur = [m] if sz else []
    if len(cur) > 1:
        runs.append(cur)
    for run in reversed(runs):
        first = 'local_' + run[0].group(3)
        if not re.search(r'&%s\b' % first, s):
            continue
        names = ['local_' + m.group(3) for m in run]
        decl = '%s%s %s[%d];\n' % (run[0].group(1), run[0].group(2), first, len(run))
        head, body = s[:run[0].start()], s[run[-1].end():]
        body = re.sub(r'&%s\b' % first, '\x01ADDR0\x01', body)
        for k, nm in enumerate(names[1:], 1):
            body = re.sub(r'&%s\b' % nm, '\x01ADDR%d\x01' % k, body)
            body = re.sub(r'\b%s\b' % nm, '\x01ELEM%d\x01' % k, body)
        body = re.sub(r'\b%s\b(?!\s*\[)' % first, '%s[0]' % first, body)
        body = re.sub('\x01ADDR0\x01', first, body)
        body = re.sub('\x01ADDR(\\d+)\x01', lambda m: '(%s + %s)' % (first, m.group(1)), body)
        body = re.sub('\x01ELEM(\\d+)\x01', lambda m: '%s[%s]' % (first, m.group(1)), body)
        s = head + decl + body
    return s


def extend_partial_arrays(s):
    for m in list(re.finditer(r'^\s*(\w+)\s+local_([0-9a-f]+) \[(\d+)\];\n', s, re.M)):
        ty, base, n = m.group(1), int(m.group(2), 16), int(m.group(3))
        sz = LOCAL_SIZES.get(ty)
        if not sz:
            continue
        first = 'local_%x' % base
        extra = {}
        for d in re.finditer(r'^\s*%s\s+local_([0-9a-f]+);\n' % re.escape(ty), s, re.M):
            off = int(d.group(1), 16)
            k, r = divmod(base - off, sz)
            if r == 0 and n <= k < 64:
                extra['local_' + d.group(1)] = k
        if not extra:
            continue
        size = max(extra.values()) + 1
        s = re.sub(r'^(\s*)%s\s+%s \[%d\];\n' % (re.escape(ty), first, n), r'\g<1>%s %s[%d];\n' % (ty, first, size), s, count=1, flags=re.M)
        for nm, k in extra.items():
            s = re.sub(r'^\s*%s\s+%s;\n' % (re.escape(ty), nm), '', s, count=1, flags=re.M)
            s = re.sub(r'&%s\b' % nm, '(%s + %d)' % (first, k), s)
            s = re.sub(r'\b%s\b' % nm, '%s[%d]' % (first, k), s)
    return s


_STRUCTS = None
CT = {'char': 'char', 'uchar': 'unsigned char', 'short': 'short', 'ushort': 'unsigned short', 'int': 'int', 'float': 'float'}
CS = {'char': 1, 'uchar': 1, 'short': 2, 'ushort': 2, 'int': 4, 'float': 4}


def struct_defs(text):
    global _STRUCTS
    if _STRUCTS is None:
        _STRUCTS = {}
        path = os.environ.get('GH_STRUCTS', '/mnt/d/CCC/ghidra_in5/structs.tsv')
        if os.path.exists(path):
            for l in open(path):
                kv = l.rstrip('\n').split('\t')
                if len(kv) == 3:
                    _STRUCTS['S_%s_p%s' % (kv[0], kv[1])] = [(int(o, 16), ty) for o, ty in (x.split(':') for x in kv[2].split(','))]
    out = []
    extra = sorted(set(int(x, 16) for x in re.findall(r'->field_0x([0-9a-fA-F]+)\b', text)))
    for name in sorted(set(re.findall(r'\bS_\w+?_p\d+\b', text))):
        fl = _STRUCTS.get(name)
        if not fl:
            continue
        have = [(o, CS[ty]) for o, ty in fl]
        fl = list(fl) + [(o, 'field') for o in extra if not any(a <= o < a + s for a, s in have)]
        parts, pos = [], 0
        for off, ty in sorted(fl):
            if ty == 'field':
                if off < pos:
                    continue
                if off > pos:
                    parts.append('char pad%X[0x%X];' % (pos, off - pos))
                parts.append('undefined1 field_0x%x;' % off)
                pos = off + 1
                continue
            if off < pos:
                continue
            if off > pos:
                parts.append('char pad%X[0x%X];' % (pos, off - pos))
            parts.append('%s f%X;' % (CT[ty], off))
            pos = off + CS[ty]
        end = (pos + 3) & ~3
        if end > pos:
            parts.append('char pad%X[0x%X];' % (pos, end - pos))
        out.append('typedef struct %s { %s } %s;' % (name, ' '.join(parts), name))
    return '\n'.join(out) + ('\n' if out else '')


def gh_to_c(name, text, sigs, a2n, merge=True):
    s = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
    if merge:
        s = extend_partial_arrays(merge_split_arrays(s))
    s = re.sub(r'\(\s*\w+\s*\(\*\)\s*\[\s*\w*\s*\]\s*\)', '(void *)', s)
    s = re.sub(r'\bcase\s*\(\s*\w+\s*\*+\s*\)\s*(0x[0-9a-fA-F]+|\d+)\s*:', r'case \1:', s)
    s = re.sub(r'\b(\w+)\._(\d+)_(\d+)_\b', lambda m: '(*(%s *)((char *)&%s + %s))' % ({'1': 'unsigned char', '2': 'unsigned short', '4': 'unsigned int'}.get(m.group(3), 'unsigned char'), m.group(1), m.group(2)), s)
    externs = {}
    calls = set()
    def ram(m):
        pre, addr = m.group(1), int(m.group(2), 16)
        nm = a2n.get(addr, 'D_%08X' % addr)
        ty = PFX.get(pre, 'int')
        externs[nm] = ty
        return nm
    s = re.sub(r'\b_?([a-z]*)Ram([0-9a-f]{8})\b', ram, s)
    def dat(m):
        addr = int(m.group(2), 16); nm = a2n.get(addr, 'D_%08X' % addr)
        externs.setdefault(nm, 'int'); return nm
    s = re.sub(r'\b(_?DAT|PTR_\w*?)_([0-9a-fA-F]{8})\b', dat, s)
    def strl(m):
        addr = int(m.group(1), 16); nm = a2n.get(addr, 'D_%08X' % addr)
        externs[nm] = 'char[]'; return nm
    s = re.sub(r'\b(?:s|u|PTR_s)_\w*?_([0-9a-fA-F]{8})\b', strl, s)
    def fcall(m):
        addr = int(m.group(1), 16); nm = a2n.get(addr, 'func_%08X' % addr)
        calls.add(nm); return nm
    s = re.sub(r'\bfunc_0x([0-9a-f]{8})\b', fcall, s)
    s = re.sub(r'\bFUN_([0-9a-f]{8})\b', fcall, s)
    for m in re.finditer(r'\b(func_[0-9A-F]{8}|[A-Za-z_]\w*)\s*\(', s):
        if m.group(1) in sigs and m.group(1) != name: calls.add(m.group(1))
    for m in re.finditer(r'\b(func_[0-9A-F]{8})\s*\(', s):
        if m.group(1) != name: calls.add(m.group(1))
    def addrc(m):
        v = int(m.group(0), 16)
        if 0x08800000 <= v < 0x08C00000:
            nm = a2n.get(v)
            if nm:
                externs.setdefault(nm, 'char[]' if not nm.startswith('func_') else 'fn')
                return '(int)%s' % nm if not nm.startswith('func_') else '(int)%s' % nm
        return m.group(0)
    s = re.sub(r'\b0x8[89ab][0-9a-f]{5}\b', addrc, s)
    for nm in list(externs):
        if externs[nm] in ('int', 'unsigned int') and (re.search(r'(?:^|[=(,;!&|<>+\-?:{}]|return)\s*\*\s*%s\b' % re.escape(nm), s, re.M) or re.search(r'\b%s\s*\[' % re.escape(nm), s)):
            externs[nm] = externs[nm] + ' *'
    for nm in list(externs):
        if externs[nm] == 'int' and re.search(r'\b%s\s*[!=]= \'' % re.escape(nm), s): externs[nm] = 'char'
    decl = []
    for nm, ty in sorted(externs.items()):
        if ty == 'fn': calls.add(nm); continue
        if ty == 'char[]': decl.append('extern char %s[];' % nm)
        else: decl.append('extern %s %s;' % (ty, nm))
    for m in re.finditer(r'\b(func_[0-9A-F]{8})\b', s):
        if m.group(1) != name: calls.add(m.group(1))
    TYPES = {'undefined', 'undefined1', 'undefined2', 'undefined3', 'undefined4', 'undefined8', 'byte', 'uchar', 'ushort', 'uint', 'ulong', 'longlong', 'ulonglong', 'bool', 'code', 'size_t', 'word', 'dword', 'int', 'char', 'short', 'float', 'double', 'void', 'unsigned', 'long'}
    KW = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'do', 'else', 'case', 'code'}
    declared = set(externs) | calls | {name}
    for m in re.finditer(r'(?<![\w.>])([A-Za-z_]\w*)\s*\(', s):
        w = m.group(1)
        if w in TYPES: continue
        if w in KW or w in declared or w.isupper() or w.startswith(('CONCAT', 'SUB', 'ZEXT', 'SEXT', 'CARRY')): continue
        if re.search(r'\b(int|void|char|uint|undefined\d?|short|float|ushort|byte|bool|uchar|ulonglong|longlong|ulong)\s+\**\s*%s\s*\(' % re.escape(w), s): continue
        calls.add(w); declared.add(w)
    for c in sorted(calls):
        if c == name: continue
        global _N2A
        if _N2A is None: _N2A = {v: k for k, v in a2n.items()}
        fp = LIBP.get(c) or float_proto(c, _N2A)
        if fp and not UNPROTO_ALL: decl.append(fp)
        elif c in sigs and re.search(r'\b(float|double)\b', sigs[c]) and not UNPROTO_ALL: decl.append(fix_proto(sigs[c], c) + ';')
        else: decl.append('int %s();' % c)
    if name in sigs:
        pass
    return HDR + struct_defs(s + '\n'.join(decl)) + '\n'.join(decl) + '\n' + s

if __name__ == '__main__':
    a2n = load_names()
    sigs = load_sigs(os.environ.get('GH_SIGS'))
    d = os.environ.get('GH_DIR')
    for f in sorted(glob.glob(d + '/*.c'))[:2]:
        n = os.path.basename(f)[:-2]
        print(gh_to_c(n, open(f).read(), sigs, a2n)[-900:])
