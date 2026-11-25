#!/usr/bin/env python3
"""Assemble the split FATE_MAIN, link it at 0x08804000 and check it matches the original.

usage: build.py [--eboot OUT]     (run from the repo root, after `python3 -m splat split ccc.yaml`)

Steps: every .s under asm/ (and later src/ .c files) -> build/*.o, link with fate_main.ld,
objcopy to a flat image, compare with bin/jp_image.bin (the relocated original made by
tools/relocate.py). With --eboot, the image is turned back into a PRX using the original's
headers and relocation tables (tools/relocate.unrelocate) and written to OUT.
"""
import hashlib
import os
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from relocate import unrelocate  # noqa: E402

AS = ['mips-linux-gnu-as', '-EL', '-march=allegrex', '-mabi=eabi', '-G0', '-no-pad-sections', '-Iinclude']
LD = 'mips-linux-gnu-ld'


def run(cmd):
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode:
        sys.exit('FAILED: %s\n%s%s' % (' '.join(cmd), r.stdout, r.stderr[-4000:]))


def main():
    srcs = []
    for root, _, files in os.walk('asm'):
        srcs += [os.path.join(root, f) for f in files if f.endswith('.s')]
    objs = []
    jobs = []
    for s in srcs:
        o = os.path.join('build', s + '.o')
        os.makedirs(os.path.dirname(o), exist_ok=True)
        objs.append(o)
        if not os.path.exists(o) or os.path.getmtime(o) < os.path.getmtime(s):
            jobs.append(AS + [s, '-o', o])
    with ThreadPoolExecutor() as ex:
        list(ex.map(run, jobs))
    undef = [a for a in ('linker/undefined_syms_auto.txt', 'linker/undefined_funcs_auto.txt') if os.path.exists(a)]
    ld = [LD, '-EL', '-T', 'linker/fate_main.ld', '-Map', 'build/fate_main.map', '--no-check-sections', '-o', 'build/fate_main.elf']
    for u in undef:
        ld += ['-T', u]
    run(ld)
    run(['mips-linux-gnu-objcopy', '-O', 'binary', '-j', '.fate_main', 'build/fate_main.elf', 'build/fate_main.bin'])
    built = open('build/fate_main.bin', 'rb').read()
    want = open('bin/jp_image.bin', 'rb').read()
    if built == want:
        print('OK: build/fate_main.bin matches (sha1 %s)' % hashlib.sha1(built).hexdigest())
    else:
        n = min(len(built), len(want))
        first = next((i for i in range(n) if built[i] != want[i]), n)
        diff = sum(1 for i in range(0, n, 4) if built[i:i + 4] != want[i:i + 4])
        print('MISMATCH: size %d vs %d, first difference at 0x%08X, %d differing words' % (
            len(built), len(want), 0x08804000 + first, diff))
        sys.exit(1)
    if '--eboot' in sys.argv:
        out = sys.argv[sys.argv.index('--eboot') + 1]
        orig = open('bin/jp_dump.bin', 'rb').read()
        eboot = unrelocate(orig, built)
        open(out, 'wb').write(eboot)
        print('%s: %s' % (out, 'identical to bin/jp_dump.bin' if eboot == orig else 'differs from original'))


if __name__ == '__main__':
    main()
