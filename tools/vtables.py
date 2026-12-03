import re
import glob
from collections import defaultdict


def vtables():
    out = {}
    for path in sorted(glob.glob('asm/data/*.s')):
        text = open(path).read()
        for name, body in re.findall(r'^dlabel (\w+)\n(.*?)^enddlabel \1', text, re.M | re.S):
            words = re.findall(r'\.word (\w+)', body)
            if len(words) < 4 or len(words) % 2:
                continue
            fns = words[1::2]
            pads = words[0::2]
            if all(p in ('func_0', '0x00000000') for p in pads) and sum(1 for f in fns if f != 'func_0') >= 2 and all(f == 'func_0' or not f.startswith('D_') for f in fns):
                out[name] = [f for f in fns]
    return out


def ctors(text, tables):
    found = defaultdict(set)
    for name, body in re.findall(r'^glabel (\w+)\n(.*?)^endlabel \1', text, re.M | re.S):
        for vt in re.findall(r'%lo\((D_\w+)\)', body):
            if vt in tables:
                found[vt].add(name)
    return found


if __name__ == '__main__':
    t = vtables()
    text = open('asm/0.s').read()
    c = ctors(text, t)
    users = defaultdict(set)
    for v, fs in t.items():
        for f in fs:
            if f != 'func_0':
                users[f].add(v)
    print(len(t), 'vtables')
    for v, fs in sorted(t.items()):
        own = [f for f in fs if f != 'func_0' and len(users[f]) == 1]
        print(v, len(fs), 'own', len(own), 'refs', ' '.join(sorted(c.get(v, ()))[:4]))
