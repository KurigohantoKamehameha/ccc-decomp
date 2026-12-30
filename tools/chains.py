"""Rewrite every access through one private struct to the members the shared struct has at the same offsets.

A whole chain such as menu->phase.args.kind is resolved at once, so nested private structs need no counterpart; where the
types differ the member is cast. Used by share_records.py.
"""
import re

import cparse
from cparse import K, T, record_name, size_of


class Fail(Exception):
    pass


def layout(t, cache={}):
    t = t.get_canonical()
    return {n: (off, d) for n, off, _, d in cparse.fields(t)}


def skip(c):
    """The expression below parentheses, conversions and members of unnamed unions."""
    while True:
        ch = [x for x in c.get_children() if x.kind.is_expression()]
        if c.kind == K.UNEXPOSED_EXPR and len(ch) == 1 or c.kind == K.MEMBER_REF_EXPR and not c.spelling and ch:
            c = ch[0]
        else:
            return c


def pointee(t):
    t = t.get_canonical()
    if t.kind in (T.POINTER, T.LVALUEREFERENCE):
        t = t.get_pointee().get_canonical()
    return t


def cast_name(d):
    if d[0] == 'p':
        return d[1] + ' **' if re.fullmatch(r'\w[\w ]*\**', d[1]) else None
    if d[0] == 'a':
        return cast_name(d[2]) if d[2][0] != 'a' else None
    return d[1] + ' *' if d[1] and d[0] in 'rs' else None


class Chains:
    def __init__(self, path, text, view, shared, recs, same, fits):
        self.raw, self.view, self.shared, self.recs, self.same, self.fits = text.encode(), view, shared, recs, same, fits
        self.found = []
        tu = cparse.parse(path, text)
        for x in tu.cursor.get_children():
            if x.location.file and x.location.file.name == path:
                self.walk(x, [])

    def walk(self, c, up):
        if c.kind == K.MEMBER_REF_EXPR and c.spelling and c.referenced and c.referenced.kind == K.FIELD_DECL:
            ch = [x for x in c.get_children() if x.kind.is_expression()]
            if not ch:
                if record_name(c.referenced.semantic_parent) == self.view:
                    raise Fail('a method uses ' + c.spelling)
            else:
                base = skip(ch[0])
                t = pointee(base.type)
                if t.kind == T.RECORD and record_name(t.get_declaration()) == self.view:
                    self.chain(c, base, t, up)
        for x in c.get_children():
            self.walk(x, up + [c])

    def chain(self, c, base, t, up):
        lay = layout(t)
        if c.spelling not in lay:
            raise Fail('member %s.%s' % (self.view, c.spelling))
        steps, d = [('.', lay[c.spelling][0])], lay[c.spelling][1]
        node, i = c, len(up) - 1
        while i >= 0:
            p = up[i]
            if p.kind == K.UNEXPOSED_EXPR or p.kind == K.MEMBER_REF_EXPR and not p.spelling:
                i -= 1
                continue
            ch = [x for x in p.get_children() if x.kind.is_expression()]
            if p.kind == K.MEMBER_REF_EXPR and d[0] == 'r' and p.referenced and p.referenced.kind == K.FIELD_DECL:
                lay = layout(node.type)
                if p.spelling not in lay:
                    break
                steps.append(('.', lay[p.spelling][0]))
                d = lay[p.spelling][1]
            elif p.kind == K.ARRAY_SUBSCRIPT_EXPR and d[0] == 'a' and len(ch) == 2 and ch[0].extent.start.offset == c.extent.start.offset:
                d = d[2]
                e = ch[1].extent
                steps.append(('[', size_of(d), e.start.offset, e.end.offset))
            else:
                break
            node = p
            i -= 1
        self.found.append((c.extent.start.offset, node.extent.end.offset, c.location.offset, steps, d))

    def members(self, rec, off, depth=0):
        """[(path, type)] of everything that starts at this offset, outermost first."""
        out = []
        for name, at, size, t in self.recs[rec]['fields']:
            if not at <= off < at + max(size, 1):
                continue
            rest, path = off - at, name
            pad = name.startswith('pad')
            if not rest and not pad:
                out.append((path, t))
            while t[0] == 'a' and size_of(t[2]):
                path += '[%d]' % (rest // size_of(t[2]))
                rest, t = rest % size_of(t[2]), t[2]
                if not rest and not pad:
                    out.append((path, t))
            if t[0] == 'r' and t[1] in self.recs and depth < 6:
                out += [(path + '.' + p, u) for p, u in self.members(t[1], rest, depth + 1)]
        return out

    def resolve(self, steps, d, render):
        """(text of the path, cast or '') for one chain."""
        rec, off, prefix, scalar = self.shared, 0, '', None
        for s in steps:
            if s[0] == '.':
                if scalar:
                    raise Fail('a member of a ' + str(scalar[1]))
                off += s[1]
                continue
            index = render(s[2], s[3])
            hit = None
            if not scalar:
                for p, t in self.members(rec, off):
                    if t[0] == 'a' and size_of(t[2]) == s[1]:
                        hit = p, t[2]
                        break
            if hit:
                prefix += ('.' if prefix else '') + '%s[%s]' % (hit[0], index)
                if hit[1][0] == 'r':
                    rec, off = hit[1][1], 0
                    if rec not in self.recs:
                        raise Fail('unnamed record in ' + hit[0])
                else:
                    scalar = hit[1]
            elif re.fullmatch(r'\d+|0[xX][0-9a-fA-F]+', index) and not scalar:
                off += int(index, 0) * s[1]
            else:
                raise Fail('no array of %d bytes at %s+0x%X' % (s[1], rec, off))
        if scalar:
            return prefix, '' if self.ok(d, scalar) else cast_name(d)
        hits = self.members(rec, off)
        if not off and prefix and d[0] == 'r':
            hits.insert(0, ('', ('r', rec, d[2])))
        if not hits:
            raise Fail('%s has nothing at 0x%X' % (rec, off))
        best = next((h for h in hits if self.ok(d, h[1])), None)
        path, t = best or hits[0]
        whole = prefix + ('.' if prefix and path else '') + path
        if best:
            return whole, ''
        to = cast_name(d)
        if not to:
            raise Fail('no cast to %s at %s+0x%X' % (d, rec, off))
        return whole, to

    def ok(self, d, t):
        if d[0] == 'r' or t[0] == 'r':
            return d[0] == t[0] and (d[1] == t[1] and d[1] != '' or self.same.get(d[1]) == t[1])
        if d[0] == 'a':
            return t[0] == 'a' and d[2][0] != 'a' and self.ok(d[2], t[2]) and size_of(d[2]) == size_of(t[2])
        return self.fits(d, t, [])

    def text(self):
        todo = sorted(self.found, key=lambda x: (x[0], -x[1]))

        def render(a, b, inside=None):
            out, at = b'', a
            for c in todo:
                if c[0] < at or c[1] > b or c is inside or inside and c[1] > inside[2]:
                    continue
                out += self.raw[at:c[0]] + one(c).encode()
                at = c[1]
            return (out + self.raw[at:b]).decode()

        def one(c):
            start, end, name, steps, d = c
            path, to = self.resolve(steps, d, render)
            base = render(start, name, c)
            if not to:
                return base + path
            if d[0] == 'a':
                return '((%s)&%s%s)' % (to, base, path)
            return '(*(%s)&%s%s)' % (to, base, path)
        new = render(0, len(self.raw))
        return re.sub(r'&\(\*\(([\w ]+\*+)\)&([\w.\->\[\]]+)\)', r'(\1)&\2', new)
