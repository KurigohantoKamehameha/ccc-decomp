#!/usr/bin/env python3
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


def attempt(cmd, **kw):
    """subprocess.run, tried again when the compiler hangs (wibo does so about once in 10,000 runs)."""
    for last in (False, False, True):
        try:
            return subprocess.run(cmd, **kw)
        except subprocess.TimeoutExpired:
            if last:
                raise

def s16(v):
    v &= 0xffff
    return v - 0x10000 if v & 0x8000 else v

GCC_DIR = os.environ.get('GCC_DIR', '/tmp/pspgcc')
GCCS = {'gcc131': '1.3.1/lib/gcc-lib/psp/3.3.3+allegrex-2.2.1-psp-1.3.1/cc1',
        'gcc171': '1.7.1/lib/gcc-lib/psp/3.3.3+allegrex-2.2.2-psp-1.7.1/cc1',
        'gcc33': os.environ.get('GCC33_CC1', os.path.expanduser('~/g33/build/gcc/cc1'))}

REGN = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
        's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']

def fix_lwlr(s):
    ops = {'lwl': 0x22, 'lwr': 0x26, 'swl': 0x2A, 'swr': 0x2E}
    def reg(r):
        r = r.strip().lstrip('$')
        return int(r) if r.isdigit() else REGN.index(r)
    def enc(m):
        off = int(m.group(3), 0)
        return '\t.word\t0x%08X' % ((ops[m.group(1)] << 26) | (reg(m.group(4)) << 21) | (reg(m.group(2)) << 16) | (off & 0xffff))
    t = open(s).read()
    t2 = re.sub(r'^\s*(lwl|lwr|swl|swr)\s+(\$\w+)\s*,\s*(-?\w+)\s*\((\$\w+)\)', enc, t, flags=re.M)
    # psp-as writes madd/msub with another CPU's encoding
    t2 = re.sub(r'^[ \t]*(madd|msub)[ \t]+(\$\w+)[ \t]*,[ \t]*(\$\w+)[ \t]*$',
                lambda m: '\t.word\t0x%08X' % ((reg(m.group(2)) << 21) | (reg(m.group(3)) << 16) | {'madd': 0x1C, 'msub': 0x2E}[m.group(1)]), t2, flags=re.M)
    if t2 != t:
        open(s, 'w').write(t2)

def compile_gcc(src, flags, tag):
    ver, rest = (flags.split(None, 1) + [''])[:2]
    cxx = 'extern "C"' in src
    if cxx and ver == 'gcc33':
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
    p = attempt([cc1, '-quiet'] + rest.split() + [c, '-o', s],
                       capture_output=True, text=True, timeout=60)
    if p.returncode != 0 or not os.path.exists(s):
        return None, p.stdout + p.stderr
    fix_lwlr(s)
    q = attempt([os.path.join(GCC_DIR, '1.3.1/bin/psp-as'), s, '-o', o],
                       capture_output=True, text=True, timeout=60)
    if not os.path.exists(o) and 'unrecognized opcode' in q.stdout + q.stderr:
        # psp-as 1.3.1 lacks some VFPU instructions (vsync2); SNC's assembler has them
        q = attempt([WIBO, os.path.join(os.path.dirname(SNC), 'pspas.exe'), '--undef-as-extern', s, '-o', o],
                           capture_output=True, text=True, timeout=60, cwd=WORK, env=dict(os.environ, TMPDIR=WORK, TMP=WORK, TEMP=WORK))
    if not os.path.exists(o):
        return None, (q.stdout + q.stderr)[-600:]
    return o, p.stdout + p.stderr

def compile_src(src, flags, tag):
    if flags.startswith('gcc'):
        return compile_gcc(src, flags, tag)
    cpp = 'CPP' in flags.split()
    flags = ' '.join(x for x in flags.split() if x != 'CPP')
    c = os.path.join(WORK, tag + ('.cpp' if cpp else '.c'))
    o = os.path.join(WORK, tag + '.o')
    open(c, 'w').write(src)
    if os.path.exists(o):
        os.remove(o)
    p = attempt([WIBO, SNC] + flags.split() + ['-c', c, '-o', o],
                       capture_output=True, text=True, timeout=60, cwd=WORK, env=dict(os.environ, TMPDIR=WORK, TMP=WORK, TEMP=WORK))
    if not os.path.exists(o):
        return None, p.stdout + p.stderr
    return o, p.stdout + p.stderr

def words_of(obj, fname, addrs, vram):
    with open(obj, 'rb') as fh:
        e = ELFFile(fh)
        symtab = e.get_section_by_name('.symtab')
        fs = [s for s in symtab.iter_symbols() if s.name == fname and s['st_shndx'] != 'SHN_UNDEF']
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
            if typ == 4:
                if S is None:
                    masks[i] = 0xfc000000
                else:
                    t = S + ((w & 0x3ffffff) << 2)
                    ws[i] = (w & 0xfc000000) | ((t >> 2) & 0x3ffffff)
            elif typ == 5:
                lo = next((ws2 for (o2, t2, n2) in relocs[k + 1:] if t2 == 6 and n2 == name
                           for ws2 in [ws[(o2 - base) // 4] if 0 <= (o2 - base) // 4 < len(ws) else 0]), 0)
                if S is None:
                    masks[i] = 0xffff0000
                else:
                    v = S + ((w & 0xffff) << 16) + s16(lo)
                    ws[i] = (w & 0xffff0000) | (((v + 0x8000) >> 16) & 0xffff)
            elif typ == 6:
                if S is None:
                    masks[i] = 0xffff0000
                else:
                    ws[i] = (w & 0xffff0000) | ((S + s16(w)) & 0xffff)
            elif typ == 2:
                if S is None:
                    masks[i] = 0
                else:
                    ws[i] = (S + w) & 0xffffffff
            else:
                masks[i] = 0
        return (ws, masks), None

IMAGE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'build', 'fate_main.bin')
IMAGE_BASE = 0x08804000
LOAD_SIZE = {0x20: 1, 0x24: 1, 0x21: 2, 0x25: 2, 0x23: 4, 0x31: 4, 0x35: 8, 0x37: 8}

def data_diffs(obj, fname, want, vram, addrs):
    """Compare the jump tables and constants the compiler placed in the object with the game image."""
    if not os.path.exists(IMAGE):
        return []
    with open(IMAGE, 'rb') as fh:
        image = fh.read()
    out = []
    with open(obj, 'rb') as fh:
        e = ELFFile(fh)
        symtab = e.get_section_by_name('.symtab')
        fs = [s for s in symtab.iter_symbols() if s.name == fname][0]
        base, text = fs['st_value'], fs['st_shndx']
        code = e.get_section(text).data()[base:base + fs['st_size']]
        own = struct.unpack('<%dI' % (len(code) // 4), code[:len(code) // 4 * 4])
        rels = {}
        for rs in e.iter_sections():
            if rs.header['sh_type'] in ('SHT_REL', 'SHT_RELA'):
                rels.setdefault(rs.header['sh_info'], []).extend(rs.iter_relocations())
        his = []
        for r in sorted(rels.get(text, []), key=lambda r: r['r_offset']):
            i, typ, si = (r['r_offset'] - base) // 4, r['r_info_type'], r['r_info_sym']
            if typ not in (5, 6) or not 0 <= i < min(len(own), len(want)):
                continue
            if typ == 5:
                his.append(((own[i] >> 16) & 31, si, want[i] & 0xffff, own[i] & 0xffff))
                continue
            sym = symtab.get_symbol(si)
            if addrs.get(sym.name) is not None or isinstance(sym['st_shndx'], str):
                continue
            sec = e.get_section(sym['st_shndx'])
            same = [h for h in his if h[1] == si]
            near = [h for h in same if h[0] == (own[i] >> 21) & 31] or same
            if not near or sec.header['sh_type'] == 'SHT_NOBITS' or sec.header['sh_flags'] & 4:
                continue
            target = (near[-1][2] << 16) + s16(want[i]) - IMAGE_BASE
            off = sym['st_value'] + (near[-1][3] << 16) + s16(own[i])
            data = sec.data()
            ptrs = {q['r_offset']: symtab.get_symbol(q['r_info_sym']) for q in rels.get(sym['st_shndx'], [])}
            k = 0
            while off + 4 * k in ptrs and ptrs[off + 4 * k]['st_shndx'] == text:
                o = off + 4 * k
                got = struct.unpack_from('<I', data, o)[0] + ptrs[o]['st_value'] - base
                if k and not 0 <= got < fs['st_size']:
                    break
                exp = struct.unpack_from('<I', image, target + 4 * k)[0] - vram if 0 <= target <= len(image) - 4 * k - 4 else None
                if got != exp:
                    out.append('table %08X entry %d: want %s | got +%x' % (target + IMAGE_BASE, k, '-' if exp is None else '+%x' % exp, got))
                k += 1
            if k:
                continue
            size = LOAD_SIZE.get(own[i] >> 26, sym['st_size'])
            got = data[off:off + size]
            if not size or not 0 <= target <= len(image) - size or got.rstrip(b'\0') == fname.encode():
                continue
            if got != image[target:target + size]:
                out.append('data %08X: want %s | got %s' % (target + IMAGE_BASE, image[target:target + size][:16].hex(), got[:16].hex()))
    return list(dict.fromkeys(out))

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
                        diffs = data_diffs(obj, j['f'], want, vram, addrs)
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
