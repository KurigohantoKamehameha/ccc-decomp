#!/usr/bin/env python3
"""Give one-letter pointer names (`Actor *a`) a name taken from their type or from the field they are read from.

A rename stays inside the block that declares the variable and is kept only when every function of the file still matches.
Names the tool cannot decide are listed: two pointers of one type in one block, and vectors without a source field.

  python3 tools/name_locals.py [--list] [--time 90] [--names LIST] SRC...

--names reads lines of `FUNCTION Type old new`, for the names that need a look at the code; * is any function.
"""
import argparse
import multiprocessing as mp
import re
import time

import adopt_types
import adopt_vectors
import matches

NAMES = {
    'ListNode': 'node', 'DListNode': 'node', 'FieldObjNode': 'node', 'ActorLink': 'link', 'RenderTask': 'task',
    'TextScroll': 'scroll', 'BgFieldModel': 'model', 'BgLight': 'light', 'DesignMarker': 'marker', 'AreaShape': 'area',
    'TexColorVertex': 'vertex', 'ColorVertex': 'vertex', 'Vtx': 'vertex', 'BattleUnit': 'unit', 'ModelBone': 'bone',
    'ModelData': 'data', 'ModelMaterial': 'material', 'ModelMesh': 'mesh', 'ModelTexture': 'texture',
    'ObjFileEntry': 'entry', 'EffectSlot': 'slot', 'EffectTrack': 'track', 'EffectModel': 'model',
    'BlockHeapBlock': 'block', 'ResTableEntry': 'entry', 'TreasureEntry': 'treasure', 'EffectPack': 'pack',
    'DungeonMap': 'map', 'DungeonMapGrid': 'grid', 'CollisionTriangle': 'triangle', 'GameCamera': 'camera',
    'FieldModel': 'model', 'FieldScene': 'scene', 'TexRef': 'texture', 'Rgba': 'color', 'TexBankEntry': 'entry',
    'UpdatePad': 'pad', 'FileTask': 'task', 'EmitterEntry': 'entry', 'MobPart': 'part', 'ScriptTask': 'task',
    'Ent': 'entry', 'Elem': 'element', 'Hdr': 'header', 'Obj': 'object', 'SaveCharaBits': 'bits', 'Mdl': 'model',
    'PaletteListEntry': 'entry', 'CamTrack': 'track', 'TaskWave': 'wave', 'TaskTrack': 'track', 'CamAnim': 'anim',
    'CamAnimView': 'anim', 'Rec': 'record', 'BgPartList': 'parts', 'BgAnimPartList': 'parts', 'MobHead': 'mob',
    'BattleCameraKey': 'key', 'BattleCameraData': 'data', 'Cam': 'camera', 'Tex': 'texture', 'Tri': 'triangle',
    'MaterialAnim': 'anim', 'PaletteAnim': 'anim', 'MobAnim': 'anim', 'Res': 'res', 'Cmd': 'cmd', 'Key': 'key',
    'ANode': 'node', 'Act': 'actor', 'FloatKey': 'key', 'ForceKey': 'key', 'VecKey': 'key', 'ColorKey': 'key',
    'MaterialKey': 'key', 'MobKey': 'key', 'GetMatrixKey': 'key', 'SaveDialog': 'dialog', 'MsgDialog': 'dialog',
    'FieldDialog': 'dialog', 'ModelTexRef': 'texture', 'MobLayout': 'layout', 'AList': 'list', 'AMgr': 'manager', 'Mob': 'mob', 'Mot': 'motion',
    'Mip': 'mip', 'Img': 'image', 'Pal': 'palette', 'Blk': 'block', 'Md': 'model', 'Snd': 'sound', 'Nd': 'node',
    'Src': 'source', 'Ctx': 'context', 'Arr': 'array', 'Th': 'thread', 'Hd': 'header', 'CB': 'callback', 'Em': 'emitter',
    'Vertex': 'vertex', 'ItemTab': 'table', 'ItemTbl': 'table', 'EquipTbl': 'table', 'Entry': 'entry',
    'EffectHeapBlock': 'block', 'BlockCell': 'cell', 'ModelBoneCmds': 'bone',
}
LAST = re.compile(r'(?<=[a-z0-9])(?:Ent|Entry|Vtx|Vertex|Cmd|Quad|Key|Node|Anim|Track|Tween|Cell|Group)$')
MATH = re.compile(r'(?:Vec|Mat|Pos|Quat|Any|Row)\w*$')
WORDS = {'int', 'char', 'short', 'float', 'long', 'double', 'void', 'default', 'union', 'struct', 'new', 'delete', 'this',
         'class', 'case', 'switch', 'return', 'register', 'operator', 'data_', 'signed', 'unsigned', 'template'}
DECL = re.compile(r'\b([A-Z]\w+) \*([a-z])\b(?= *[=;,)])')
FUNC = re.compile(r'(?m)^(?!#|typedef|struct|class|extern|union)[A-Za-z~][^;{}#]*?\)(?: const)?\n?(?:\s*: [^{;]*)?\s*\{')


def mask(t):
    return re.sub(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])+\'|//[^\n]*', lambda m: ' ' * len(m[0]), t)


def close(m, i, a='{', b='}'):
    d = 0
    for j in range(i, len(m)):
        if m[j] == a:
            d += 1
        elif m[j] == b:
            d -= 1
            if d == 0:
                return j + 1
    return len(m)


def statement(m, i):
    """End of the statement that starts at i."""
    while m[i].isspace():
        i += 1
    if m[i] == '{':
        end = close(m, i)
    elif re.match(r'(?:if|for|while|switch)\b', m[i:i + 7]):
        end = statement(m, close(m, m.index('(', i), '(', ')'))
    else:
        end = m.index(';', i) + 1
    e = re.match(r'\s*else\b', m[end:end + 200])
    return statement(m, end + e.end()) if e else end


def functions(m):
    pos = 0
    while True:
        f = FUNC.search(m, pos)
        if not f:
            return
        end = close(m, f.end() - 1)
        yield f.start(), f.end() - 1, end
        pos = end


def scope(m, start, body, end, pos):
    if pos < body:
        return start, end
    d = p = 0
    for j in range(pos, body - 1, -1):
        c = m[j]
        if c == ')':
            p += 1
        elif c == '(':
            p -= 1
            if p < 0:
                head = m.rfind('\n', 0, j) + 1
                return head, statement(m, close(m, j, '(', ')'))
        elif c == '}':
            d += 1
        elif c == '{':
            d -= 1
            if d < 0:
                return pos, close(m, j)
    return pos, end


def field(text):
    """A name from the initializer: `&a->position` gives position."""
    f = re.match(r'(?:\([^()]*\) ?)?&?[\w>.\[\]-]*(?:->|\.)(\w+)(?:\[\w+\])?$', text.strip())
    name = f and f[1]
    if name and len(name) > 2 and not re.match(r'f[0-9A-F]+$|(?:unk|pad|field)_?[0-9A-F]*$', name):
        return name


OWN = {}


def wanted(kind, init, func='', old=''):
    own = OWN.get((func, kind, old)) or OWN.get(('*', kind, old))
    if own:
        return [own]
    if MATH.match(kind):
        return [n for n in [field(init)] if n]
    base = NAMES.get(kind)
    if not base:
        short = re.sub(r'View$|(?<=[a-z])W$', '', kind)
        end = LAST.search(short)
        base = NAMES.get(short) or (NAMES.get(end[0], end[0].lower()) if end else None)
        if not base and len(short) > 3 and not re.search(r'[A-Z]$|\d|^[A-Z]+$', short):
            base = short[0].lower() + short[1:]
    return [n for n in [base, field(init)] if n and n not in WORDS]


def plan(t):
    """(function start, position, scope, old name, candidates, declaration) of each one-letter pointer."""
    m = mask(t)
    out = []
    for start, body, end in functions(m):
        func = re.split(r'\(', t[start:body])[0].split()[-1].lstrip('*')
        for d in DECL.finditer(m, start, end):
            found = [(d.start(2), d[2], d.end())]
            if d.start() > body:
                stop, depth = d.end(), 0
                while stop < end and not (depth == 0 and m[stop] in ';)'):
                    depth += (m[stop] in '([{') - (m[stop] in ')]}')
                    if depth == 0 and m[stop] == ',':
                        n = re.match(r', \*([a-z])\b', m[stop:stop + 9])
                        if n:
                            found.append((stop + n.start(1), n[1], stop + n.end()))
                    stop += 1
            for pos, name, after in found:
                init = re.match(r' = ([^;,]*)[;,]', t[after:after + 200])
                a, b = scope(m, start, body, end, pos)
                out.append((start, pos, a, b, name, wanted(d[1], init[1] if init else '', func, name), d[0]))
    return out


def uses(m, a, b, name):
    return [x.start() for x in re.compile(r'(?<![\w.])(?<!->)%s\b' % name).finditer(m, a, b)]


def rename(t, pos, a, b, old, new):
    m = mask(t)
    if uses(m, a, b, new):
        return None
    skip = []
    for x in re.compile(r'(?<![\w.>] )\b(?!return|else|delete|case|goto)[A-Za-z_]\w* (?:\*+|&)?%s\b(?= *[=;,)\[])' % old).finditer(m, a, b):
        at = x.end() - len(old)
        if at != pos and x[0].split()[0] not in ('return', 'else', 'delete', 'case', 'goto'):
            f = next((f for f in functions(m) if f[0] <= at < f[2]), None)
            skip.append(scope(m, *f, at) if f else (at, at))
    for i in reversed(uses(m, a, b, old)):
        if not any(s <= i < e for s, e in skip):
            t = t[:i] + new + t[i + len(old):]
    return t


def edits(t, blocked, only=None):
    """Apply every decided rename; returns the text and the keys used."""
    done, left = [], []
    seen = set()
    while True:
        for start, pos, a, b, old, names, decl in plan(t):
            f = t[start:t.index('\n', start)].split('(')[0].split()[-1].lstrip('*')
            count = sum(1 for k in seen if k[:2] == (f, decl))
            key = (f, decl, count)
            if only and f != only:
                continue
            for new in names:
                if (key, new) in blocked:
                    continue
                r = rename(t, pos, a, b, old, new)
                if r:
                    t = r
                    done.append((key, new))
                    break
            else:
                k = (f, decl, count, 'left', pos)
                if (f, decl, b) not in left:
                    left.append((f, decl, b))
                continue
            break
        else:
            return t, done


def same(name, t, flags):
    try:
        return adopt_types.compare(name, t, flags)[0]
    except Exception:
        return False


def work(job):
    src, end = job
    flags = matches.flagset(*matches.load()[src][1:])
    name = src.split('/')[-1].rsplit('.', 1)[0]
    old = open(src).read()
    t, done = edits(old, set())
    if done and not same(name, t, flags):
        funcs = list(dict.fromkeys(k[0] for k, _ in done))
        t, kept = old, []
        for f in funcs:
            blocked = set()
            for _ in range(8):
                r, d = edits(t, blocked, f)
                if not d or time.time() > end:
                    break
                if same(name, r, flags):
                    t = r
                    kept += d
                    break
                if len(d) == 1:
                    blocked.add(d[0])
                    continue
                for one in d:
                    x, dx = edits(t, blocked | {y for y in d if y != one}, f)
                    if not same(name, x, flags):
                        blocked.add(one)
        done = kept
    if t != old:
        open(src, 'w').write(t)
    return src, done, [(p[6], t[p[0]:t.index('\n', p[0])]) for p in plan(t)]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('src', nargs='+')
    ap.add_argument('--list', action='store_true', help='print the names that are left')
    ap.add_argument('--names', help='list of names to use')
    ap.add_argument('--time', type=float, default=90)
    a = ap.parse_args()
    if a.names:
        for line in open(a.names):
            if len(line.split()) == 4:
                func, kind, old, new = line.split()
                OWN[func, kind, old] = new
    known = matches.load()
    todo = [s for s in a.src if s in known and DECL.search(open(s).read())]
    end = time.time() + a.time
    n = rest = 0
    with mp.get_context('fork').Pool(10, initializer=adopt_vectors.start) as pool:
        for src, done, left in pool.imap_unordered(work, [(s, end) for s in todo], chunksize=1):
            n += len(done)
            rest += len(left)
            if a.list:
                for d, f in left:
                    print('%s: %s: %s' % (src, f[:70], d))
    print('%d files, %d named, %d left' % (len(todo), n, rest))


if __name__ == '__main__':
    main()
