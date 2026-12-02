"""Ghidra decompiler output -> compilable C drafts for gccmatch.

usage (as a CANDS module): GH_DIR=dir_with_c_files GH_SIGS=sigs.txt GH_NAMES=names.json python3 -c ...
Functions: gh_to_c(name, text, sigs, addr2name) -> C source.
"""
import json, os, re, glob, sys

HDR = r'''typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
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
    for f in glob.glob('/home/claude/ccc-decomp/asm/*.s') + glob.glob('/home/claude/ccc-decomp/asm/*/*.s'):
        for m in re.finditer(r'^(?:glabel|dlabel)\s+(\w+)\s*\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})', open(f, errors='ignore').read(), re.M):
            a2n.setdefault(int(m.group(2), 16), m.group(1))
    for l in open('/home/claude/ccc-decomp/symbols/symbol_addrs.txt'):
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
    p = re.sub(r'\b__\w+\b', '', p)   # calling-convention keywords
    return p

UNPROTO_ALL = False
_ASIG = None
def addr_sigs():
    global _ASIG
    if _ASIG is None:
        _ASIG = {}
        for path in ['/opt/ghidra_out2/sigs.txt', '/opt/ghidra_out/sigs.txt']:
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
        tys.append('float' if 'float' in x else ('double' if 'double' in x else ('void *' if '*' in x else 'int')))
    ret = 'float' if sg.strip().startswith('float') else ('void' if sg.strip().startswith(('void', 'undefined ')) else 'int')
    return '%s %s(%s);' % (ret, name, ', '.join(tys) or 'void')
_N2A = None
LIBP = {k: v + ';' for k, v in json.load(open('/opt/game/libprotos.json')).items()} if os.path.exists('/opt/game/libprotos.json') else {}
def gh_to_c(name, text, sigs, a2n):
    s = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
    s = re.sub(r'\(\s*\w+\s*\(\*\)\s*\[\s*\w*\s*\]\s*\)', '(void *)', s)   # array-pointer casts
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
    # address-like constants -> symbol addresses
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
    return HDR + '\n'.join(decl) + '\n' + s

if __name__ == '__main__':
    a2n = load_names()
    sigs = load_sigs(os.environ.get('GH_SIGS'))
    d = os.environ.get('GH_DIR')
    for f in sorted(glob.glob(d + '/*.c'))[:2]:
        n = os.path.basename(f)[:-2]
        print(gh_to_c(n, open(f).read(), sigs, a2n)[-900:])
