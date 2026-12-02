#!/usr/bin/env python3
"""Write the inputs of the Ghidra pass (tools/ghidra/wsl_ghidra.sh) into OUTDIR (default ghidra_in/):

  jp_image.bin       the relocated image (copied from bin/jp_image.bin, made by tools/split.sh; never commit)
  funcs.txt          NAME ADDR for every function splat found (ImportFuncs.java creates them)
  protos.txt         NAME<TAB>prototype of every matched function in src/ (ApplyProtos.java applies them,
                     so callers of matched functions decompile with the right argument count and types)
  symbol_addrs.txt   copy of symbols/symbol_addrs.txt
  scripts/*.java     the four GhidraScripts

Run from the repo root after tools/split.sh."""
import glob, os, re, shutil, sys

out = sys.argv[1] if len(sys.argv) > 1 else 'ghidra_in'
os.makedirs(out + '/scripts', exist_ok=True)
shutil.copy('bin/jp_image.bin', out + '/jp_image.bin')
shutil.copy('symbols/symbol_addrs.txt', out + '/symbol_addrs.txt')
for f in glob.glob('tools/ghidra/scripts/*.java'):
    shutil.copy(f, out + '/scripts/')
txt = open('asm/0.s').read()
funcs = re.findall(r'^glabel (\w+)\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})', txt, re.M)
with open(out + '/funcs.txt', 'w') as f:
    for n, a in funcs:
        f.write('%s %s\n' % (n, a))
names = {n for n, _ in funcs}
DEF = re.compile(r'^(?:extern\s+"C"\s+)?(?:static\s+)?([A-Za-z_][\w\s\*]*?)\s*\b(\w+)\s*\(([^()]*)\)\s*\{', re.M)
def norm(t):
    t = re.sub(r'\b(const|volatile|struct|class|union|enum)\b', '', t).strip()
    if '*' in t: return 'void *'
    if re.search(r'\bfloat\b', t): return 'float'
    if re.search(r'\bdouble\b', t): return 'double'
    if re.search(r'\bvoid\b', t): return 'void'
    if re.search(r'\b(char|bool|u8|s8|uchar)\b', t): return 'unsigned char' if 'unsigned' in t or 'u8' in t or 'bool' in t else 'char'
    if re.search(r'\bshort\b', t): return 'unsigned short' if 'unsigned' in t else 'short'
    return 'unsigned int' if 'unsigned' in t else 'int'
protos = {}
for f in sorted(glob.glob('src/**/*.c*', recursive=True)):
    s = re.sub(r'/\*.*?\*/|//[^\n]*', '', open(f, errors='ignore').read(), flags=re.S)
    for m in DEF.finditer(s):
        ret, name, args = m.group(1), m.group(2), m.group(3).strip()
        if name not in names or name in protos or ret.strip() in ('return', 'else'): continue
        ps = []
        for i, a in enumerate([] if args in ('', 'void') else args.split(',')):
            a = re.sub(r'\s*\w+\s*$', '', a.strip()) if re.search(r'[\w\*]\s+\**\w+\s*$', a.strip()) else a.strip()
            ps.append('%s p%d' % (norm(a), i))
        protos[name] = '%s %s(%s)' % (norm(ret), name, ', '.join(ps) or 'void')
with open(out + '/protos.txt', 'w') as f:
    for n in sorted(protos):
        f.write('%s\t%s\n' % (n, protos[n]))
print('%d functions, %d prototypes -> %s/' % (len(funcs), len(protos), out))
