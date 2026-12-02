import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import matches

ROOT = matches.ROOT
img = open(os.path.join(ROOT, 'bin', 'jp_image.bin'), 'rb').read()
BASE = 0x08804000
asm = open(os.path.join(ROOT, 'asm', '0.s')).read()
funcs = sorted((int(a, 16), n, int(s, 16)) for n, s, a in re.findall(r'^nonmatching (\w+), (0x[0-9A-F]+)\n\nglabel \w+\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})', asm, re.M))


def cstr(a):
    o = a - BASE
    if not 0x1A36A0 <= o < len(img):
        return None
    e = img.find(b'\0', o, o + 256)
    if e <= o:
        return None
    try:
        s = img[o:e].decode('shift_jis')
    except UnicodeDecodeError:
        return None
    return s if all(c.isprintable() for c in s) else None


RULES = [
    (r'IePSPlib/.*/([\w]+)\.cpp$', lambda m: 'engine/' + m.group(1)),
    (r'^p:/Game2/Fate/Fate/(main)\.cpp$', lambda m: 'main'),
    (r'^(?:interface|pack)/(?:cmn/)?(\w+?)(?:_all|_mot|_\d+)?[/.]', None),
    (r'^battle/|^effect/battle|^pack/btl_|^pack/0000/btl|^pack/0001/btl|skl_name_', lambda m: 'battle'),
    (r'^chr/|chara_pack|^cmn/chr_tbl', lambda m: 'chara'),
    (r'^paramData/', lambda m: 'params'),
    (r'^field_new|field_map|dungeon_level|school_area|dungeon_resident|school_resident', lambda m: 'field'),
    (r'^event/|^ev_d_', lambda m: 'event'),
    (r'^[EW]20\d{6}', lambda m: 'cri'),
    (r'^movie/', lambda m: 'movie'),
]
UI_ALIAS = {'itemmenu': 'item', 'optionmenu': 'option', 'savemenu': 'save', 'statusmenu': 'status',
            'infomatrix_pop': 'infomatpop', 'dungeon_select': 'dungeonselect', 'mainmenu_sg': 'mainmenu'}


def key_of(s):
    for pat, fn in RULES:
        m = re.search(pat, s)
        if m:
            if fn is None:
                k = UI_ALIAS.get(m.group(1), m.group(1))
                return 'ui/' + k
            return fn(m)
    return None


ev = {}
cur = None
for line in asm.split('\n'):
    m = re.match(r'glabel (\w+)', line)
    if m:
        cur = m.group(1)
        continue
    m = re.search(r'%lo\(D_([0-9A-F]{8})(?:\+0x([0-9A-F]+))?\)', line)
    if m and cur:
        s = cstr(int(m.group(1), 16) + int(m.group(2) or '0', 16))
        k = key_of(s) if s else None
        if k:
            ev.setdefault(cur, collections.Counter())[k] += 1
tag = {}
for a, n, s in funcs:
    if n in ev:
        tag[a] = ev[n].most_common(1)[0][0]
addrs = [a for a, _, _ in funcs]
out = {}
last = None
pending = []
for a, n, s in funcs:
    if a in tag:
        if last is not None and tag[a] == tag[last]:
            for p in pending:
                out[p] = tag[a]
        pending = []
        out[a] = tag[a]
        last = a
    else:
        pending.append(a)
ranges = []
for a, n, s in funcs:
    k = out.get(a, '?')
    if ranges and ranges[-1][2] == k:
        ranges[-1][1] = a + s
        ranges[-1][3] += 1
    else:
        ranges.append([a, a + s, k, 1])
if __name__ == '__main__':
    with open(os.path.join(ROOT, 'symbols', 'modules.tsv'), 'w') as f:
        for a, n, s in funcs:
            f.write('%08X\t%s\t%s\n' % (a, n, out.get(a, '?')))
    for lo, hi, k, c in ranges:
        if c >= int(sys.argv[1]) if len(sys.argv) > 1 else 1:
            print('%08X-%08X %4d %s' % (lo, hi, c, k))
