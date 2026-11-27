"""Run m2c over unmatched game functions -> CANDS (C/C++-compilable drafts).
   m2c: git clone https://github.com/matt-kempster/m2c /opt/m2c ; context: M2C_CTX=<tools/m2c/mkctx.py output>
usage: m2cdraft.py OUT.py MIN_INSNS MAX_INSNS [JOBS]"""
import re, sys, os, glob, subprocess, multiprocessing as mp
sys.path.insert(0, '/home/claude/ccc-decomp/tools'); os.chdir('/home/claude/ccc-decomp')
import lm
HDR = '''#define NULL 0
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;
''' + open('/opt/m2c/m2c_macros.h').read().split('#ifndef M2C_MACROS_H')[1].rsplit('#endif', 1)[0].replace('#define M2C_MACROS_H', '')
def unmatched(lo, hi):
    done = set()
    for f in glob.glob('src/*.cpp') + glob.glob('src/*/*.c') + glob.glob('src/*/*.cpp'):
        m = re.search(r'0x([0-9A-F]{8})', open(f).read())
        if m: done.add(int(m.group(1), 16))
    out = []
    for n, s, a in re.findall(r'^nonmatching (\w+), (0x[0-9A-F]+)\n\nglabel \w+\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})', lm.TXT, re.M):
        a = int(a, 16); s = int(s, 16) // 4
        if (a < 0x0896E000 or 0x0899EFF8 <= a < 0x089A67AC) and a not in done and lo <= s <= hi:
            out.append(n)
    return out
def run(n):
    m = re.search(r'^(glabel %s\n.*?^endlabel %s\n)' % (n, n), lm.TXT, re.M | re.S)
    path = '/opt/game/m2c_in/%s.s' % n
    open(path, 'w').write('.set noat\n.set noreorder\n.section .text\n' + m.group(1))
    try:
        r = subprocess.run(['python3', '/opt/m2c/m2c.py', '--target', 'mipsel-gcc-c', '--valid-syntax', '--globals', 'used'] + (['--context', os.environ['M2C_CTX']] if os.environ.get('M2C_CTX') else []) + [path],
                           capture_output=True, text=True, timeout=60)
    except subprocess.TimeoutExpired:
        return n, None
    out = r.stdout
    if r.returncode or not out.strip() or 'M2C_ERROR' in out or 'goto' in out:
        return n, None
    if os.environ.get('M2C_CTX'):
        # m2c leaves out declarations it took from the context: add the ones this draft uses
        ctx = dict((m.group(1), l) for l in open(os.environ['M2C_CTX']) for m in [re.search(r'\b(func_[0-9A-F]{8})\(', l)] if m)
        used = set(re.findall(r'\bfunc_[0-9A-F]{8}\b', out)) - {n}
        declared = set(re.findall(r'^[A-Za-z_][\w ]*[\s\*](func_[0-9A-F]{8})\(', out, re.M))
        out = ''.join(ctx[u] for u in sorted(used - declared) if u in ctx) + out
    return n, out
if __name__ == '__main__':
    os.makedirs('/opt/game/m2c_in', exist_ok=True)
    names = unmatched(int(sys.argv[2]), int(sys.argv[3]))
    with mp.Pool(int(sys.argv[4]) if len(sys.argv) > 4 else 4) as p:
        res = p.map(run, names, chunksize=4)
    C = {}
    for n, out in res:
        if out:
            s = HDR + '#ifdef __cplusplus\nextern "C" {\n#endif\n' + out + '\n#ifdef __cplusplus\n}\n#endif\n'
            # SNC scales void* arithmetic by 4, so m2c's `void *p; p + 0xC` needs char pointers
            sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
            from m2cfix import ptrfix
            v = ptrfix(s)
            C[n] = list(dict.fromkeys([s, v, re.sub(r'\bvoid \*', 's8 *', v)]))
    open(sys.argv[1], 'w').write('CANDS = %r\n' % C)
    print(len(names), 'functions;', len(C), 'clean m2c drafts')
