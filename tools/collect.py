import os
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RANK = {'-O2': 0, '-O2 CPP': 1, '-O2 -Xc=cp': 2}


def gather(dirs, out):
    best = {}
    for d in dirs:
        tsv = os.path.join(d, 'matches.tsv')
        if not os.path.exists(tsv):
            continue
        for line in open(tsv):
            p = line.rstrip('\n').split('\t')
            if len(p) < 4 or not os.path.exists(os.path.join(d, p[0])):
                continue
            k = int(p[1], 16)
            if k not in best or RANK.get(p[3], 9) < RANK.get(best[k][1][3], 9):
                best[k] = (d, p)
    with open(os.path.join(out, 'matches.tsv'), 'w') as f:
        for d, p in best.values():
            shutil.copy(os.path.join(d, p[0]), out)
            f.write('\t'.join(p) + '\n')
    return len(best)


def main():
    if len(sys.argv) < 2:
        print('usage: collect.py RESULT_DIR [RESULT_DIR...]  (folders with matches.tsv from bt.py or gccmatch)')
        sys.exit(2)
    out = tempfile.mkdtemp(prefix='collect_')
    n = gather(sys.argv[1:], out)
    r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'save.py'), out], cwd=ROOT, capture_output=True, text=True)
    new = [l for l in r.stdout.splitlines() if l.strip()]
    sys.stderr.write(r.stderr)
    print('%d candidate(s), %d new' % (n, len(new)))
    for l in new:
        print('  ' + l)
    if new:
        v = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'verify_changed.py')], cwd=ROOT)
        sys.exit(v.returncode)


if __name__ == '__main__':
    main()
