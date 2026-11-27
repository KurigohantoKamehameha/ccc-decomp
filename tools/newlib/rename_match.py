# usage: NLB=<OUT of build.sh> PAIRS=tools/newlib/pairs.txt GCC_FLAGSETS='-O2|-O5' tools/gccmatch.py OUTDIR tools/newlib/rename_match.py
"""Pairs (target, obj, newlib func) -> CANDS with symbols renamed to the target's names (from relocations)."""
import re, sys, os, glob, subprocess
sys.path.insert(0, '/home/claude/ccc-decomp/tools')
from target import lines_of
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection
BASE = os.environ.get('NLB', '/opt/nl9b')
PAIRS = [l.split() for l in open(os.environ.get('PAIRS', '/opt/nlb/pairs.txt')) if l.strip() and not l.startswith('#')]
def tsyms(name):
    out = []
    for i, l in enumerate(lines_of(name)):
        m = re.search(r'(?:jal\s+|%hi\(|%lo\()([A-Za-z_][\w.]*)', l)
        out.append(m.group(1) if m else None)
    return out
def osyms(obj, fn):
    with open(obj, 'rb') as fh:
        e = ELFFile(fh); st = e.get_section_by_name('.symtab')
        f = [s for s in st.iter_symbols() if s.name == fn][0]
        start, size = f['st_value'], f['st_size']
        res = [None] * (size // 4)
        for sec in e.iter_sections():
            if isinstance(sec, RelocationSection) and sec.name in ('.rel.text', '.rela.text'):
                for r in sec.iter_relocations():
                    o = r['r_offset']
                    if start <= o < start + size:
                        s = st.get_symbol(r['r_info_sym'])
                        res[(o - start) // 4] = (s.name, s['st_info']['bind'])
        return res
C = {}
for tgt, objn, fn in PAIRS:
    obj = '%s/o/%s.o' % (BASE, objn)
    ren = {fn: tgt}
    for a, b in zip(osyms(obj, fn), tsyms(tgt)):
        if a and b and a[1] == 'STB_GLOBAL' and a[0] != b and not b.startswith('jtbl'):
            b = re.sub(r'\+.*', '', b)
            if a[0] in ren and ren[a[0]] != b: print('conflict', tgt, a[0], ren[a[0]], b, file=sys.stderr)
            ren.setdefault(a[0], b)
    s = open('%s/i/%s.c' % (BASE, objn)).read()
    # other functions defined in this file keep unique names so they can't clash with target names
    s = re.sub(r'\b(%s)\b' % '|'.join(map(re.escape, sorted(ren, key=len, reverse=True))), lambda m: ren[m.group(1)], s)
    C.setdefault(tgt, []).append(s)
    print(tgt, ren, file=sys.stderr)
CANDS = C
