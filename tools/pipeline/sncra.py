import os, re, sys, subprocess, tempfile

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import bt, lm, sdiff

SNC_DIR = os.environ.get('SNC_DIR', '.')
WIBO = os.environ.get('WIBO', 'wibo')
REG = {str(i): n for i, n in enumerate('zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split())}
DEFS = ['-D__CONTROL__', '-D__SNC__', '-Dunix', '-Dmips', '-Dhost_mips', '-DMIPSEL', '-DLANGUAGE_C', '-D_R4000', '-D__R4000',
        '-D__R4000__', '-D__PSP__', '-D__psp__', '-D__SCE_LIB_DECLARE_BY_C', '-DSCE_ALLEGREX_USE_BUILTIN', '-D_mips=2',
        '-D__mips=2', '-D_MIPSEL', '-D__MIPSEL', '-D__MIPSEL__']


def frontend_args(cpp):
    inc = os.path.join(SNC_DIR, '..')
    if cpp:
        lang = ['-I' + os.path.join(inc, 'include/STLport-4.6.2/stlport'),
                '-XYc=cp-rtti-exceptions+bool+array_nd+wchar_t+tmplname+gnu_ext']
        extra = ['-I' + os.path.join(inc, 'include/CPLUS')]
    else:
        lang = ['-XYc=mixed+gnu_ext']
        extra = []
    return lang, extra, ['-I' + os.path.join(inc, 'include_snc'), '-I' + os.path.join(inc, 'include'),
                         '-J' + os.path.join(inc, 'include_snc'), '-J' + os.path.join(inc, 'include')]


def trace(name, path, flags, opts='-O2', extra=('-tt14,0xffffffff', '-tr14')):
    src, fl = sdiff.pick(name, path, flags)
    cpp = fl != 'C'
    if cpp:
        src = bt.wrap(src)
    d = tempfile.mkdtemp(prefix='sncra_', dir=os.environ.get('TMPDIR'))
    f = os.path.join(d, 'x.cpp' if cpp else 'x.c')
    open(f, 'w').write(lm.expand(src))
    lang, extra_inc, inc = frontend_args(cpp)
    env = dict(os.environ, TMPDIR=d, TMP=d, TEMP=d)
    o = opts.split()
    fe = [WIBO, os.path.join(SNC_DIR, 'pspcfe.exe')] + lang + o + ['--display_error_number'] + DEFS + extra_inc + inc + \
         ['-f', f, '-b', os.path.join(d, 'x.B'), '-i', os.path.join(d, 'x.I'), '-d', os.path.join(d, 'x.D'),
          '-s', os.path.join(d, 'x.s'), f]
    subprocess.run(fe, cwd=d, env=env, capture_output=True, timeout=900)
    be = [WIBO, os.path.join(SNC_DIR, 'pspcor.exe')] + o + ['-b', os.path.join(d, 'x.B'), '-d', os.path.join(d, 'x.D'),
                                                           '-j', os.path.join(d, 'x.J'), '-s', os.path.join(d, 'x.s')] + list(extra)
    p = subprocess.run(be, cwd=d, env=env, capture_output=True, text=True, errors='replace', timeout=1800)
    return p.stdout + p.stderr


def parse(text):
    secs = text.split('* * * * Global Register Allocation Interference Graph')
    sec = max(secs, key=len)
    out = {}
    for blk in re.split(r'\n(?=\* \* \* LR:)', sec):
        m = re.match(r'\* \* \* LR:(\d+) for global (\d+), TN(\d+) \((\d+) bytes\), priority=([-\d.]+) \((\w+) CALL\)', blk)
        if not m:
            continue
        lr, g, tn, sz, pr, call = m.groups()
        var = re.search(r'The global TN is for the variable "([^"]*)"', blk)
        col = re.search(r'LR is colored with CREG\[\d+\] => "([^"]+)"', blk)
        defl = blk.split('\n')[1] if '\n' in blk else ''
        expr = re.sub(r'^TN\d+:[^ ]*\s+', '', defl).strip()
        nb = re.search(r'LR has (\d+) neighbors', blk)
        bbs = re.search(r'(\d+) BBs in LR', blk)
        reg = REG.get(col.group(1), col.group(1)) if col else ('SPILL' if 'LR is NOT colored' in blk else '?')
        out[int(lr)] = dict(tn=int(tn), pr=float(pr), call=call == 'has', var=var.group(1) if var else '', reg=reg,
                            expr=expr, nb=int(nb.group(1)) if nb else 0, bbs=int(bbs.group(1)) if bbs else 0)
    return out


def main():
    if len(sys.argv) < 3:
        sys.exit('usage: sncra.py NAME FILE [C|CPP|XC] [--opts "-O2"] [--grep TEXT]')
    name, path = sys.argv[1], sys.argv[2]
    flags = sys.argv[3] if len(sys.argv) > 3 and not sys.argv[3].startswith('--') else None
    opts = sys.argv[sys.argv.index('--opts') + 1] if '--opts' in sys.argv else '-O2'
    pat = sys.argv[sys.argv.index('--grep') + 1] if '--grep' in sys.argv else None
    lrs = parse(trace(name, path, flags, opts))
    for lr, r in sorted(lrs.items(), key=lambda x: -x[1]['pr']):
        line = 'LR%-4d TN%-5d %-6s pr=%7.3f %s nb=%-3d bbs=%-3d %-14s %s' % (
            lr, r['tn'], r['reg'], r['pr'], 'C' if r['call'] else ' ', r['nb'], r['bbs'], r['var'][:14], r['expr'][:100])
        if not pat or pat in line:
            print(line)


if __name__ == '__main__':
    main()
