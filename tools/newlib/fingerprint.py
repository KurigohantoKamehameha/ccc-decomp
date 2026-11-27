# usage: fingerprint.py '<OUT>/o/*.o'  -- best opcode-sequence match of each unmatched libc function
import sys, glob, os, re, difflib, struct
sys.path.insert(0, '/home/claude/ccc-decomp/tools'); os.chdir('/home/claude/ccc-decomp')
import lm, rabbitizer
from elftools.elf.elffile import ELFFile
def ops(ws):
    return [rabbitizer.Instruction(w).getOpcodeName() for w in ws]
# targets: remaining libc funcs
rem = [l.split('|')[1].strip() for l in open('/tmp/gu/remaining.md') if l.startswith('| ') and '0x089' in l or '0x0898' in l]
done = {os.path.basename(f).split('.')[0] for f in glob.glob('src/libc/*')}
T = {}
for l in open('/tmp/gu/remaining.md').read().split('## libc')[1].split('## libgcc')[0].splitlines():
    m = re.match(r'\| (\w+) \| 0x', l)
    if m and m.group(1) not in done:
        try: T[m.group(1)] = ops(lm.func_words(m.group(1))[0])
        except BaseException: pass
C = {}
for o in glob.glob(sys.argv[1]):
    with open(o, 'rb') as fh:
        e = ELFFile(fh); st = e.get_section_by_name('.symtab')
        for s in st.iter_symbols():
            if s['st_info']['type'] == 'STT_FUNC' and s['st_size'] > 0:
                sec = e.get_section(s['st_shndx']); d = sec.data()[s['st_value']:s['st_value']+s['st_size']]
                C[(os.path.basename(o), s.name)] = ops(struct.unpack('<%dI' % (len(d)//4), d))
res = []
for t, to in T.items():
    best = max(((difflib.SequenceMatcher(None, to, co, autojunk=False).ratio(), k) for k, co in C.items() if 0.6 < len(co)/max(1,len(to)) < 1.6), default=(0, None))
    res.append((best[0], t, len(to), best[1], len(C[best[1]]) if best[1] else 0))
for r in sorted(res, reverse=True): print('%.2f %-16s %4d  %s %d' % r)
