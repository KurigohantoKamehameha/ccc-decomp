import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PATH = os.path.join(ROOT, 'symbols', 'matches.tsv')
COMPILERS = ['SNC 1.2.7503.0', 'Sony psp-gcc 1.7.1 (GCC 3.3.3)', 'Sony psp-gcc 1.3.1 (GCC 3.3.3)',
             'GCC 3.3.3 PSP build (tools/gcc33)']
FLAGSET = {'SNC 1.2.7503.0': '', 'Sony psp-gcc 1.7.1 (GCC 3.3.3)': 'gcc171 ',
           'Sony psp-gcc 1.3.1 (GCC 3.3.3)': 'gcc131 ', 'GCC 3.3.3 PSP build (tools/gcc33)': 'gcc33 '}

class Addr(int):
    """Address of a source's first function; .all has every function of a file with a whole module."""
    all = ()


def pack(addrs):
    a = Addr(min(addrs))
    a.all = tuple(sorted(addrs))
    return a


def every(addr):
    return getattr(addr, 'all', None) or (int(addr),)


def load():
    """path -> (address, compiler, options); a source with several functions has one line for each."""
    seen = {}
    if os.path.exists(PATH):
        for line in open(PATH):
            p = line.rstrip('\n').split('\t')
            if len(p) == 4:
                seen.setdefault((p[0], p[2], p[3]), []).append(int(p[1], 16))
    return {path: (pack(addrs), comp, opts) for (path, comp, opts), addrs in seen.items()}


def save(rows):
    with open(PATH, 'w') as f:
        for k in sorted(rows):
            a, comp, opts = rows[k]
            for x in every(a):
                f.write('%s\t%08X\t%s\t%s\n' % (k, x, comp, opts))


def addresses():
    return {x for a, _, _ in load().values() for x in every(a)}


NAMES = {}


def name_at():
    """address -> name, from the symbol list."""
    if not NAMES:
        for line in open(os.path.join(ROOT, 'symbols', 'symbol_addrs.txt')):
            m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+);', line)
            if m:
                NAMES.setdefault(int(m.group(2), 16), m.group(1))
    return NAMES


MEMBERS = {}


def members(base):
    """Functions in the source called base; [base] for a source with one function."""
    if not MEMBERS:
        for path, (a, _, _) in load().items():
            if len(every(a)) > 1:
                MEMBERS[os.path.splitext(os.path.basename(path))[0]] = [name_at().get(x, 'func_%08X' % x) for x in a.all]
        MEMBERS[''] = []
    return MEMBERS.get(base, [base])


def functions():
    """name -> path of the source it is in."""
    return {name_at().get(x, 'func_%08X' % x): path for path, (a, _, _) in load().items() for x in every(a)}


def by_address():
    """address -> path of the source that has the function."""
    return {x: path for path, (a, _, _) in load().items() for x in every(a)}


def flagset(comp, opts):
    return (FLAGSET.get(comp, '') + opts).strip()
