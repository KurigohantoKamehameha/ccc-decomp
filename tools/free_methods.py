"""Turn the methods of a struct that a source defines for itself into free inline functions; used by share_records.py."""
import re

import cparse
from cparse import K, record_name


def top(tu, path):
    """Declarations written in this file, going into extern "C" blocks."""
    todo = [tu.cursor]
    while todo:
        for x in todo.pop().get_children():
            if x.location.file and x.location.file.name == path:
                yield x
                if x.kind in (K.LINKAGE_SPEC, K.UNEXPOSED_DECL):
                    todo.append(x)


def edited(raw, start, end, edits):
    out, at = b'', start
    for a, b, new in sorted(set(edits)):
        if a < at:
            return None
        out += raw[at:a] + new.encode()
        at = b
    return (out + raw[at:end]).decode()


def member(x):
    """The method this call names, and whether it is called on another object than this."""
    ch = list(x.get_children())
    if x.kind != K.CALL_EXPR or not ch or ch[0].kind != K.MEMBER_REF_EXPR:
        return None, None
    return ch[0], [k for k in ch[0].get_children() if k.kind.is_expression()]


def free(path, text, view):
    """The new text, or None when there is nothing to do; constructors, operators and virtual functions stay."""
    for _ in range(300):
        tu, raw = cparse.parse(path, text), text.encode()
        best = None

        def walk(c):
            nonlocal best
            for x in c.get_children():
                m, on = member(x)
                r = m.referenced if m else None
                if m and on and r is not None and r.kind == K.CXX_METHOD and record_name(r.semantic_parent) == view:
                    if best is None or m.location.offset > best[0]:
                        best = m.location.offset, x, m, r
                walk(x)
        for x in top(tu, path):
            walk(x)
        if not best:
            break
        at, call, m, r = best
        a, b = call.extent.start.offset, call.extent.end.offset
        recv = raw[m.extent.start.offset:at].decode().rstrip()
        recv = recv[:-2] if recv.endswith('->') else '&' + recv[:-1]
        if recv.startswith('('):
            inner = recv[1:-1]
            if recv.endswith(')') and re.fullmatch(r'\([\w ]+\*\)[^()]*(?:\([^()]*\))?', inner):
                recv = inner
        args = raw[at + len(r.spelling):b].decode()
        rest = args[args.index('(') + 1:]
        text = (raw[:a] + ('%s(%s%s%s' % (r.spelling, recv, '' if rest.strip() == ')' else ', ', rest)).encode() + raw[b:]).decode()
    else:
        return None
    raw = text.encode()
    bodies, cuts, last = {}, [], 0
    for d in top(cparse.parse(path, text), path):
        if d.kind in cparse.RECORDS and d.is_definition() and record_name(d) == view:
            last = max(last, d.extent.end.offset)
            for x in d.get_children():
                if x.kind == K.CXX_METHOD and not x.spelling.startswith('operator') and not x.is_static_method():
                    cuts.append((x.extent.start.offset, x.extent.end.offset))
                    if x.is_definition():
                        bodies.setdefault(x.spelling, []).append(x)
        elif d.kind == K.CXX_METHOD and d.is_definition() and record_name(d.semantic_parent) == view:
            last = max(last, d.extent.end.offset)
            cuts.append((d.extent.start.offset, d.extent.end.offset))
            bodies.setdefault(d.spelling, []).append(d)
    if not bodies:
        return None
    out, done = [], set()

    def convert(name):
        if name in done:
            return
        done.add(name)
        for x in bodies.get(name, []):
            body = next(c for c in x.get_children() if c.kind == K.COMPOUND_STMT)
            edits = []

            def walk(c):
                for y in c.get_children():
                    if y.kind == K.MEMBER_REF_EXPR and not [k for k in y.get_children() if k.kind.is_expression()]:
                        r, at = y.referenced, y.location.offset
                        if r is not None and r.kind == K.CXX_METHOD:
                            convert(r.spelling)
                            n = at + len(r.spelling) + 1
                            edits.append((at, n, r.spelling + '(self' + ('' if raw[n:n + 1] == b')' else ', ')))
                        elif r is not None and record_name(r.semantic_parent) in (view, ''):
                            edits.append((at, at, 'self->'))
                    elif y.kind == K.CXX_THIS_EXPR and raw[y.extent.start.offset:y.extent.start.offset + 4] == b'this':
                        edits.append((y.extent.start.offset, y.extent.start.offset + 4, 'self'))
                    walk(y)
            walk(body)
            code = edited(raw, body.extent.start.offset, body.extent.end.offset, edits)
            args = [raw[a.extent.start.offset:a.extent.end.offset].decode() for a in x.get_arguments()]
            kind = re.sub(r'\b(?:virtual|inline|FORCE_INLINE|static)\s+', '', raw[x.extent.start.offset:x.location.offset].decode()).replace(view + '::', '')
            const = 'const ' if x.is_const_method() else ''
            out.append('inline %s%s(%s)\n%s\n' % (kind, name, ', '.join(['%s%s *self' % (const, view)] + args), code))
    for n in bodies:
        convert(n)
    if any('None' == o for o in out):
        return None
    while raw[last:last + 1] and raw[last:last + 1] != b'\n':
        last += 1
    text = edited(raw, 0, len(raw), [(a, b, '') for a, b in cuts] + [(last, last, '\n\n' + '\n'.join(out))])
    return text and re.sub(r'\n{3,}', '\n\n', re.sub(r'(?m)^[ \t]*;?[ \t]*\n(?=\};)', '', re.sub(r'(?m)^[ \t]+$', '', text)))
