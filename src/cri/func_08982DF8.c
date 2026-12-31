#include "game/ref.h"

typedef long long ll; typedef unsigned u32;
struct Entry { REF(char) dir; REF(char) name; int size, extract; ll offset; int id, user, crc, pad[3]; };
struct Dec { int f0, f4, f8, fC, f10, f14, f18; REF(void) f1C; int f20, f24, f28; int f2C, f30, f34; };
struct Pos { int f0, f4, f8; };
struct Out { REF(char) f0; REF(char) f4; int f8; u32 fC, f10; int f14; };
struct Res { REF(struct Out) f0; int f4; int f8; };
struct Find { REF(char) f0; REF(char) f4; REF(char) f8; };
struct In { int f0, f4; REF(char) f8; int fC, f10; int f14; unsigned short f18; };
extern int func_0898118C(void *, struct Entry *, int);
extern int func_08982BB4(struct Dec *, int *, int *, int);
extern int func_08980DCC(char *, char *, char *);
static inline int ab(int a) { return a < -a ? -a : a; }
int func_08982DF8(struct Dec *s, struct Pos *pos, struct Out *prev, int before, struct In *in, struct Res *res, int group, int al, int one)
{
    struct Entry e, p; int skip; int found = 0, last = 0; struct Out *o; u32 off;
    int id = s->f34;
    o = res->f0;
    if (func_0898118C(s->f1C, &e, ab(id)) == 0) return 0;
    if (in->f18 == 0x4650) {
        if (in->f8 != 0) { if (func_08980DCC(in->f8, e.dir, e.name) != 0) return 0; found = 1; }
    } else {
        if (in->f14 != e.id) return 0;
        found = 1;
    }
    if (pos->f8 > 0) al = pos->f8;
    if (al == -1) func_08982BB4(s, &skip, &al, group);
    res->f4 = al;
    al--;
    off = (pos->f0 + al) & ~al;
    if (prev != 0 && e.size == e.extract) { if (~al) last = 1; }
    if (o != 0) {
        { int x; o->f0 = e.dir; o->f4 = e.name; x = e.extract; o->f10 = ab(id); o->f8 = x; o->f14 = e.id; }
        if (one == 0) o->fC = off; else o->fC = pos->f4 + e.offset;
        if (last != 0) {
            func_0898118C(s->f1C, &p, ab(before));
            if (p.size == p.extract && e.offset >= p.offset) { int d = (int)(e.offset - p.offset); if (o->fC >= prev->fC && (int)(o->fC - prev->fC) == d) prev->f10 |= 0x80000000; }
        }
    }
    pos->f0 = off + e.extract;
    return found + 1;
}
