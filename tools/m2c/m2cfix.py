import re
def ptrfix(s):
    """m2c writes byte offsets on typed pointers (`p + 0xC` where p is `T *`). Make them byte adds."""
    decls = dict((n, t) for t, n in re.findall(r'\b((?:const )?(?:s8|u8|s16|u16|s32|u32|f32|f64|s64|u64|void|M2C_UNK\w*|struct \w+|\w+)\s*\*+)\s*(\w+)\s*[;,)=]', s))
    def rep(m):
        n, off = m.group(1), m.group(2)
        t = decls.get(n)
        if not t or t.replace(' ', '') in ('s8*', 'u8*'): return m.group(0)
        return '((%s)((s8 *)%s + %s))' % (t, n, off)
    s = re.sub(r'\b(\w+) \+ (0x[0-9A-Fa-f]+|\d+)\b', rep, s)
    def rep2(m):
        n, op, off = m.group(1), m.group(2), m.group(3)
        t = decls.get(n)
        if not t or t.replace(' ', '') in ('s8*', 'u8*'): return m.group(0)
        return '%s = (%s)((s8 *)%s %s %s);' % (n, t, n, op, off)
    return re.sub(r'\b(\w+) ([+-])= (0x[0-9A-Fa-f]+|\d+);', rep2, s)
