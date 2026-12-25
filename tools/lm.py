#!/usr/bin/env python3
import base64
import json
import os
import re
import runpy
import sys
import zlib

TXT = open('asm/0.s').read()

INCLUDE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'include')


def expand(src, seen=None):
    seen = set() if seen is None else seen

    def sub(m):
        path = os.path.join(INCLUDE, m.group(1))
        if path in seen or not os.path.exists(path):
            return m.group(0) if not os.path.exists(path) else ''
        seen.add(path)
        return expand(open(path).read(), seen)
    return re.sub(r'^#include "([\w/.]+)"\s*$', sub, src, flags=re.M)


def sym_addrs():
    m = {}
    for name, addr in re.findall(r'^[gd]label (\w+)\n\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ', TXT, re.M):
        m[name] = int(addr, 16)
    for f in ('symbols/symbol_addrs.txt', 'linker/undefined_funcs_auto.txt', 'linker/undefined_syms_auto.txt'):
        try:
            for name, addr in re.findall(r'^\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+)', open(f).read(), re.M):
                m.setdefault(name, int(addr, 16))
        except FileNotFoundError:
            pass
    return m

def merged():
    m = {}
    try:
        for l in open('symbols/merged_funcs.txt'):
            l = l.split('#')[0].strip()
            if ':' in l:
                k, v = l.split(':', 1)
                m[k.strip()] = v.split()
    except FileNotFoundError:
        pass
    return m

def func_words(name):
    ws, vram, names = func_words1(name)
    for part in merged().get(name, []):
        w2, v2, n2 = func_words1(part)
        assert v2 == vram + 4 * len(ws), (name, part)
        ws += w2
        names |= n2
    return ws, vram, names

def func_words1(name):
    starts = [i for i in (TXT.find('\n%slabel %s\n' % (k, name)) for k in 'gj') if i >= 0]
    end = TXT.find('\nendlabel ' + name, min(starts)) if starts else -1
    if end < 0:
        sys.exit('no function ' + name)
    ws, vram, names = [], None, set()
    for off, va, w, ins in re.findall(r'/\* ([0-9A-F]+) ([0-9A-F]{8}) ([0-9A-F]{8}) \*/\s*(.*)', TXT[min(starts):end]):
        if vram is None:
            vram = int(va, 16)
        b = bytes.fromhex(w)
        ws.append(int.from_bytes(b, 'little'))
        names.update(re.findall(r'[A-Za-z_]\w*', ins.split('/*')[0]))
    return ws, vram, names

def build(batch, only=None, flags='-O2 -Xc=cp'):
    b = runpy.run_path(batch)
    pre = b.get('PRE', '')
    addrs = sym_addrs()
    jobs = []
    for f, vs in b['CANDS'].items():
        if only and f not in only:
            continue
        ws, vram, names = func_words(f)
        srcs = [pre + v for v in vs]
        if vram >= 0x08900000:
            srcs += ['//FLAGS:-O2 -Xc=cp -Xsched=1\n' + v for v in srcs if not v.startswith('//FLAGS:')]
        for s in srcs:
            names.update(re.findall(r'\b(?:func|D)_[0-9A-F]{8}\b|\b[A-Za-z_]\w*\b', s))
        jobs.append({'f': f, 'words': ws, 'vram': vram, 'srcs': srcs,
                     'addrs': {n: addrs[n] for n in names if n in addrs}})
    return base64.b64encode(zlib.compress(json.dumps({'flags': flags, 'jobs': jobs}).encode(), 9)).decode()

if __name__ == '__main__':
    print(build(sys.argv[1], set(sys.argv[2:]) or None))
