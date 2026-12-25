import multiprocessing as mp
import os
import re
import sys
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import adopt_types
import adopt_vectors
import matches

ROOT = matches.ROOT


def declared(field, text):
    text = re.sub(r'(?:->|\.)\s*%s\b' % field, '', re.sub(r'"[^"\n]*"', '""', text))
    return len(re.findall(r'(?<![\w.>&(!=+\-])\s*[*]*\b%s\b(?=\s*(?:\[[^\]]*\]\s*)*[;,])' % field, text))


def rename(text, names):
    done = {}
    for a, b in names.items():
        if not re.search(r'(?:->|\.)\s*%s\b' % a, text) or not re.search(r'(?<![\w.>])%s\b' % a, text):
            continue
        if re.search(r'\b%s\b' % b, text) or int(a[1:], 16) < 0x48 and declared(a, text) != 1:
            continue
        text = re.sub(r'\b%s\b' % a, b, text)
        done[a] = b
    return text, done


def work(job):
    path, flags, names = job
    old = open(os.path.join(ROOT, path)).read()
    new, done = rename(old, names)
    if not done:
        return path, None, ''
    name = os.path.splitext(os.path.basename(path))[0]
    ok, why = adopt_types.compare(name, new, flags)
    return path, new if ok else None, ' '.join('%s=%s' % x for x in done.items()) if ok else why


def main():
    rows = matches.load()
    jobs = []
    for line in open(sys.argv[1]):
        p = line.split()
        if len(p) < 2:
            continue
        names = dict(x.split('=') for x in p[1:])
        for f in sorted(rows):
            if re.match(r'src/(?:\w+/)?%s\.\w+$' % p[0], f):
                jobs.append((f, matches.flagset(*rows[f][1:]), names))
    n = 0
    with ProcessPoolExecutor(min(8, os.cpu_count() or 1), mp_context=mp.get_context('fork'), initializer=adopt_vectors.start) as ex:
        for p, t, why in ex.map(work, jobs, chunksize=2):
            if t:
                open(os.path.join(ROOT, p), 'w').write(t)
                n += 1
            if why:
                print('ok' if t else 'kept', p, why[:200])
    print('%d of %d sources renamed' % (n, len(jobs)))


if __name__ == '__main__':
    main()
