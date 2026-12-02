#!/usr/bin/env python3
import os
import re
import sys

func, srcfile, outdir = sys.argv[1:4]
txt = open('asm/0.s').read()
m = re.search(r'^glabel %s\n(.*?)^endlabel %s' % (re.escape(func), re.escape(func)), txt, re.M | re.S)
if not m:
    sys.exit('no function ' + func)
body = []
for l in m.group(1).split('\n'):
    l = re.sub(r'/\*.*?\*/', '', l).rstrip()
    if not l.strip():
        continue
    if re.match(r'\s*(jlabel|alabel)\s+(\S+)', l):
        l = re.sub(r'\s*(jlabel|alabel)\s+(\S+)', r'\2:', l)
    body.append(l)
d = os.path.join(outdir, func)
os.makedirs(d, exist_ok=True)
open(os.path.join(d, 'target.s'), 'w').write(
    '.set noreorder\n.set noat\n.text\n.globl %s\n.type %s, @function\n%s:\n%s\n.size %s, . - %s\n'
    % (func, func, func, '\n'.join(body), func, func))
src = open(srcfile).read()
src = re.sub(r'/\*.*?\*/', '', src, flags=re.S)
src = src.replace('extern "C" ', 'extern ')
names = [n for n in re.findall(r'\bstruct (\w+) \{', src) if not re.search(r'typedef struct %s \{' % n, src)]
src = ''.join('typedef struct %s %s;\n' % (n, n) for n in dict.fromkeys(names)) + src
src = src.replace('bool ', 'int ').replace('true', '1').replace('false', '0')
open(os.path.join(d, 'base.c'), 'w').write(src)
open(os.path.join(d, 'settings.toml'), 'w').write(
    'func_name = "%s"\ncompiler_type = "base"\n' % func)
print(d)
