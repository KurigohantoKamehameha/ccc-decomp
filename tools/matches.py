import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PATH = os.path.join(ROOT, 'symbols', 'matches.tsv')
COMPILERS = ['SNC 1.2.7503.0', 'Sony psp-gcc 1.7.1 (GCC 3.3.3)', 'Sony psp-gcc 1.3.1 (GCC 3.3.3)',
             'GCC 3.3.3 PSP build (tools/gcc33)']
FLAGSET = {'SNC 1.2.7503.0': '', 'Sony psp-gcc 1.7.1 (GCC 3.3.3)': 'gcc171 ',
           'Sony psp-gcc 1.3.1 (GCC 3.3.3)': 'gcc131 ', 'GCC 3.3.3 PSP build (tools/gcc33)': 'gcc33 '}

def load():
    out = {}
    if os.path.exists(PATH):
        for line in open(PATH):
            p = line.rstrip('\n').split('\t')
            if len(p) == 4:
                out[p[0]] = (int(p[1], 16), p[2], p[3])
    return out

def save(rows):
    with open(PATH, 'w') as f:
        for k in sorted(rows):
            a, comp, opts = rows[k]
            f.write('%s\t%08X\t%s\t%s\n' % (k, a, comp, opts))

def addresses():
    return {a for a, _, _ in load().values()}

def flagset(comp, opts):
    return (FLAGSET.get(comp, '') + opts).strip()
