#!/usr/bin/env python3
"""Build a job for the local match runner (tools/lmrun.py).

usage: lm.py BATCH.py [FUNC...]   -> prints a base64 job on stdout
BATCH.py defines CANDS = {"func": ["src", ...]} and optional PRE (prepended to every source).
Each job carries the function's original words (from the splat comments in asm/0.s, i.e. the
image relocated to 0x08804000) and the addresses of the symbols its code references, so the
runner can resolve the compiled object's relocations and compare exact words.
"""
import base64
import json
import re
import runpy
import sys
import zlib

TXT = open('asm/0.s').read()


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
    m = re.search(r'^[gj]label %s\n(.*?)^endlabel %s' % (re.escape(name), re.escape(name)), TXT, re.M | re.S)
    if not m:
        sys.exit('no function ' + name)
    ws, vram, names = [], None, set()
    for off, va, w, ins in re.findall(r'/\* ([0-9A-F]+) ([0-9A-F]{8}) ([0-9A-F]{8}) \*/\s*(.*)', m.group(1)):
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
        # every candidate is also tried with -Xsched=1 (code from 0x08900000 on is built that way)
        if vram >= 0x08900000:
            srcs += ['//FLAGS:-O2 -Xc=cp -Xsched=1\n' + v for v in srcs if not v.startswith('//FLAGS:')]
        # symbols named in the target or the sources
        for s in srcs:
            names.update(re.findall(r'\b(?:func|D)_[0-9A-F]{8}\b|\b[A-Za-z_]\w*\b', s))
        jobs.append({'f': f, 'words': ws, 'vram': vram, 'srcs': srcs,
                     'addrs': {n: addrs[n] for n in names if n in addrs}})
    return base64.b64encode(zlib.compress(json.dumps({'flags': flags, 'jobs': jobs}).encode(), 9)).decode()


if __name__ == '__main__':
    print(build(sys.argv[1], set(sys.argv[2:]) or None))
