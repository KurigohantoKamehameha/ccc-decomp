import os, re, subprocess, sys, itertools

BT = os.environ.get('BT_ID', '0')
ACC = os.environ.get('BT_ACC', '/tmp/acc' + BT)
CFILE = '/tmp/bt_c%s.py' % BT
ODIR = '/tmp/bt_o%s' % BT
WORK = os.environ.get('BT_WORK', '/tmp/btw%s' % BT)
MISS = '/tmp/bt_miss%s.txt' % BT
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ENV = os.environ.get('CCC_SNCENV', '/opt/sncenv.sh')


def expand(t):
    alts = re.findall(r'<<<(.*?)>>>', t, re.S)
    if not alts:
        return [t]
    opts = [a.split('|||') for a in alts]
    out = []
    for combo in itertools.islice(itertools.product(*opts), 256):
        it = iter(combo)
        out.append(re.sub(r'<<<(.*?)>>>', lambda m: next(it), t, flags=re.S))
    return out


def wrap(x):
    return x if ('template' in x or 'extern "C"' in x) else 'extern "C" {\n' + x + '\n}\n'


path = sys.argv[1]
text = open(path).read()
parts = re.split(r'^//== (\S+)(?: (.*))?$', text, flags=re.M)
common = parts[0]
jobs = {}
for i in range(1, len(parts), 3):
    name, flags, body = parts[i], (parts[i + 1] or '').strip(), parts[i + 2]
    jobs.setdefault(flags or 'C', {}).setdefault(name, []).extend(expand(common + body))
os.makedirs(ACC, exist_ok=True)
for flags, cands in jobs.items():
    if flags == 'C':
        fl, vs = '-O2', {n: list(s) for n, s in cands.items()}
    elif flags == 'XC':
        fl, vs = '-O2 -Xc=cp', {n: [wrap(x) for x in s] for n, s in cands.items()}
    else:
        fl, vs = '-O2 CPP', {n: [wrap(x) for x in s] for n, s in cands.items()}
    open(CFILE, 'w').write('CANDS=' + repr(vs))
    subprocess.run(['rm', '-rf', ODIR])
    pre = '. %s; ' % ENV if os.path.exists(ENV) else ''
    cmd = pre + 'GCC_WORK=%s GCC_FLAGSETS="%s" GCC_MISS=%s GCC_BEST=/tmp/bt_best%s.json python3 tools/gccmatch.py %s %s' % (WORK, fl, MISS, BT, ODIR, CFILE)
    r = subprocess.run(['bash', '-c', cmd], cwd=ROOT, capture_output=True, text=True)
    print(flags, (r.stdout.strip().splitlines() or [r.stderr[-300:]])[-1])
    tsv = os.path.join(ODIR, 'matches.tsv')
    if os.path.exists(tsv):
        for l in open(tsv):
            n = l.split('\t')[0]
            subprocess.run(['cp', os.path.join(ODIR, n), ACC + '/'])
            with open(os.path.join(ACC, 'matches.tsv'), 'a') as fh:
                fh.write(l if l.endswith('\n') else l + '\n')
            print('  OK', n)
    if os.path.exists(MISS):
        for l in open(MISS):
            l = l.strip()
            if l:
                print('  MISS', l.replace(' ; ', '\n      ')[:1200])
