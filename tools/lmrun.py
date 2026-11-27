#!/usr/bin/env python3
"""Local SNC match runner (runs where the compiler is: wibo + pspsnc.exe).

Reads a job (zlib+base64 JSON from tools/lm.py) on stdin, compiles every candidate source with
SNC, applies the object's relocations using the addresses of the target's symbols, and compares
the resulting words with the original words of the function. Prints one line per function:
`func: M<i>` for the first exact match, otherwise the best candidate's mismatch count and the
first differing instructions.

Flags starting with gcc131/gcc171 use Sony psp-gcc cc1 + psp-as from GCC_DIR instead.
Environment: SNC_DIR (folder with pspsnc.exe), WIBO (path of wibo), WORK (scratch folder).
"""
import base64
import json
import os
import re
import struct
import subprocess
import sys
import zlib

import rabbitizer
from elftools.elf.elffile import ELFFile

SNC = os.path.join(os.environ.get('SNC_DIR', '.'), 'pspsnc.exe')
WIBO = os.environ.get('WIBO', 'wibo')
WORK = os.environ.get('WORK', '/tmp/lm')
os.makedirs(WORK, exist_ok=True)


def s16(v):
    v &= 0xffff
    return v - 0x10000 if v & 0x8000 else v


GCC_DIR = os.environ.get('GCC_DIR', '/tmp/pspgcc')
GCCS = {'gcc131': '1.3.1/lib/gcc-lib/psp/3.3.3+allegrex-2.2.1-psp-1.3.1/cc1',
        'gcc171': '1.7.1/lib/gcc-lib/psp/3.3.3+allegrex-2.2.2-psp-1.7.1/cc1',
        # our own GCC 3.3.3 build (tools/gcc33/): absolute path via GCC33_CC1
        'gcc33': os.environ.get('GCC33_CC1', '/tmp/g33/build/gcc/cc1')}


REGN = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
        's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']


def fix_lwlr(s):
    """psp-as 1.3.1 refuses lwl/lwr/swl/swr for allegrex, though the CPU has them (Sony's libgu
    uses them in inline asm): encode those lines as .word."""
    ops = {'lwl': 0x22, 'lwr': 0x26, 'swl': 0x2A, 'swr': 0x2E}
    def reg(r):
        r = r.strip().lstrip('$')
        return int(r) if r.isdigit() else REGN.index(r)
    def enc(m):
        off = int(m.group(3), 0)
        return '\t.word\t0x%08X' % ((ops[m.group(1)] << 26) | (reg(m.group(4)) << 21) | (reg(m.group(2)) << 16) | (off & 0xffff))
    t = open(s).read()
    t2 = re.sub(r'^\s*(lwl|lwr|swl|swr)\s+(\$\w+)\s*,\s*(-?\w+)\s*\((\$\w+)\)', enc, t, flags=re.M)
    if t2 != t:
        open(s, 'w').write(t2)


def compile_gcc(src, flags, tag):
    """flags = 'gcc131 -O2 -G0 ...': Sony psp-gcc cc1 -> psp-as (from the 1.3.1 package)."""
    ver, rest = (flags.split(None, 1) + [''])[:2]
    cxx = 'extern "C"' in src          # C++ drafts go through cc1plus
    if cxx and ver == 'gcc33':           # our GCC 3.3 build has no cc1plus: turn the draft into C
        src = re.sub(r'extern "C"\s*\{', '', src) if re.search(r'extern "C"\s*\{', src) else src
        if 'extern "C" {' not in src and src.rstrip().endswith('}') and src.count('{') < src.count('}'):
            src = src.rstrip()[:-1]
        src = src.replace('extern "C" ', 'extern ')
        names = re.findall(r'\bstruct (\w+) \{', src)
        src = ''.join('typedef struct %s %s;\n' % (n, n) for n in dict.fromkeys(names)) + src
        src = re.sub(r'\bbool\b', 'int', src)
        cxx = False
    c = os.path.join(WORK, tag + ('.cpp' if cxx else '.c'))
    s = os.path.join(WORK, tag + '.s')
    o = os.path.join(WORK, tag + '.o')
    open(c, 'w').write(src)
    for f in (s, o):
        if os.path.exists(f):
            os.remove(f)
    cc1 = os.path.join(GCC_DIR, GCCS[ver])
    if cxx:
        cc1 += 'plus'
    p = subprocess.run([cc1, '-quiet'] + rest.split() + [c, '-o', s],
                       capture_output=True, text=True, timeout=60)
    if p.returncode != 0 or not os.path.exists(s):
        return None, (p.stdout + p.stderr)[-600:]
    fix_lwlr(s)
    q = subprocess.run([os.path.join(GCC_DIR, '1.3.1/bin/psp-as'), s, '-o', o],
                       capture_output=True, text=True, timeout=60)
    if not os.path.exists(o):
        return None, (q.stdout + q.stderr)[-600:]
    return o, p.stdout + p.stderr


def compile_src(src, flags, tag):
    if flags.startswith('gcc'):
        return compile_gcc(src, flags, tag)
    # 'CPP' in the flag set: compile as a .cpp file (full C++: bool etc.); -Xc=cp on a .c file
    # is SNC's older C++ dialect without bool
    cpp = 'CPP' in flags.split()
    flags = ' '.join(x for x in flags.split() if x != 'CPP')
    c = os.path.join(WORK, tag + ('.cpp' if cpp else '.c'))
    o = os.path.join(WORK, tag + '.o')
    open(c, 'w').write(src)
    if os.path.exists(o):
        os.remove(o)
    p = subprocess.run([WIBO, SNC] + flags.split() + ['-c', c, '-o', o],
                       capture_output=True, text=True, timeout=60)
    if not os.path.exists(o):
        return None, (p.stdout + p.stderr)[-600:]
    return o, p.stdout + p.stderr


def words_of(obj, fname, addrs, vram):
    """Words of fname with relocations resolved; unresolvable fields are masked (None mask)."""
    with open(obj, 'rb') as fh:
        e = ELFFile(fh)
        symtab = e.get_section_by_name('.symtab')
        fs = [s for s in symtab.iter_symbols() if s.name == fname]
        if not fs:
            return None, 'no symbol ' + fname
        fs = fs[0]
        sec = e.get_section(fs['st_shndx'])
        data = sec.data()[fs['st_value']:fs['st_value'] + fs['st_size']]
        ws = list(struct.unpack('<%dI' % (len(data) // 4), data))
        masks = [0xffffffff] * len(ws)
        relocs = []
        for rs in e.iter_sections():
            if rs.header['sh_type'] in ('SHT_REL', 'SHT_RELA') and rs.header['sh_info'] == fs['st_shndx']:
                st = e.get_section(rs.header['sh_link'])
                for r in rs.iter_relocations():
                    sym = st.get_symbol(r['r_info_sym'])
                    name = sym.name if sym['st_info']['type'] != 'STT_SECTION' else None
                    relocs.append((r['r_offset'], r['r_info_type'], name))
        relocs.sort()
        base = fs['st_value']
        for k, (off, typ, name) in enumerate(relocs):
            i = (off - base) // 4
            if not (0 <= i < len(ws)):
                continue
            S = addrs.get(name) if name else None
            w = ws[i]
            if typ == 4:      # R_MIPS_26
                if S is None:
                    masks[i] = 0xfc000000
                else:
                    t = S + ((w & 0x3ffffff) << 2)
                    ws[i] = (w & 0xfc000000) | ((t >> 2) & 0x3ffffff)
            elif typ == 5:    # R_MIPS_HI16, paired with the next LO16 of the same symbol
                lo = next((ws2 for (o2, t2, n2) in relocs[k + 1:] if t2 == 6 and n2 == name
                           for ws2 in [ws[(o2 - base) // 4] if 0 <= (o2 - base) // 4 < len(ws) else 0]), 0)
                if S is None:
                    masks[i] = 0xffff0000
                else:
                    v = S + ((w & 0xffff) << 16) + s16(lo)
                    ws[i] = (w & 0xffff0000) | (((v + 0x8000) >> 16) & 0xffff)
            elif typ == 6:    # R_MIPS_LO16
                if S is None:
                    masks[i] = 0xffff0000
                else:
                    ws[i] = (w & 0xffff0000) | ((S + s16(w)) & 0xffff)
            elif typ == 2:    # R_MIPS_32
                if S is None:
                    masks[i] = 0
                else:
                    ws[i] = (S + w) & 0xffffffff
            else:
                masks[i] = 0
        return (ws, masks), None


def dis(w, vram):
    try:
        return rabbitizer.Instruction(w, vram).disassemble().replace('  ', ' ')
    except Exception:
        return '%08X' % w


def run(job):
    flags = job.get('flags', '-O2 -Xc=cp')
    out = []
    for j in job['jobs']:
        want, vram, addrs = j['words'], j['vram'], j['addrs']
        best = None
        res = None
        for ci, src in enumerate(j['srcs']):
            fl = j.get('flags', flags)
            if src.startswith('//FLAGS:'):
                fl = src.split('\n', 1)[0][8:]
            obj, log = compile_src(src, fl, 'c%d' % ci)
            if not obj:
                cand = (10 ** 6, 'ERR ' + log.strip().replace('\n', ' | ')[:300])
            else:
                got, err = words_of(obj, j['f'], addrs, vram)
                if err:
                    cand = (10 ** 6, 'ERR ' + err)
                else:
                    ws, ms = got
                    diffs = []
                    for i in range(max(len(want), len(ws))):
                        a = want[i] if i < len(want) else None
                        b = ws[i] if i < len(ws) else None
                        m = ms[i] if i < len(ms) else 0xffffffff
                        if a is None or b is None or (a & m) != (b & m):
                            diffs.append('%x: want %s | got %s' % (
                                i * 4, dis(a, vram + i * 4) if a is not None else '-',
                                dis(b, vram + i * 4) if b is not None else '-'))
                    if not diffs:
                        res = 'M%d' % ci
                        break
                    cand = (len(diffs), 'v%d %d: %s' % (ci, len(diffs), ' ; '.join(diffs[:4])))
            if best is None or cand[0] < best[0]:
                best = cand
        out.append('%s: %s' % (j['f'], res or best[1]))
    return out


if __name__ == '__main__':
    job = json.loads(zlib.decompress(base64.b64decode(sys.stdin.read())))
    for line in run(job):
        print(line)
