#include "game/ref.h"
#include "game/addr.h"

struct Path { unsigned short f0; int f4, f8, fC; };
struct Node { REF(char) name; int next, value; };
struct Dec { int f0, f4, f8, fC, f10, f14, f18; REF(void) f1C; int f20, f24; short f28, f2A; struct Path f2C; struct Node f3C; };
struct Pos { int f0, f4, f8; };
struct Out { REF(char) f0; REF(char) f4; int f8; unsigned fC, f10; int f14; };
struct Res { REF(struct Out) f0; int f4, f8; };
struct In { int f0; REF(char) f4; int f8; REF(struct Out) fC; int f10; };
extern int D_08AF2550;
extern int func_08982A80(struct Dec *, char *, int *, int *);
extern int func_08982CB4(struct Dec *, struct Node *, Addr);
extern int func_08983070(struct Dec *, int, int *);
extern int func_08983184(struct Path *, int);
extern int func_08982978(struct Dec *, struct Node *, int);
extern int func_089829F4(struct Dec *, struct Path *, int);
extern int func_08982DF8(struct Dec *, struct Pos *, struct Out *, int, struct In *, struct Res *, int, int, int);

static inline int max(int a, int b)
{
    return a < b ? b : a;
}

int func_089831A4(struct Dec *s, struct Pos *pos, struct In *in, int one)
{
    struct Res res;
    int kind, al, right;
    int i, n = 0;
    struct Out *prev = 0;
    int before = 0;
    int big = -1;

    D_08AF2550 = 0;
    if (s->f4 == 0) return -1;
    if (func_08982A80(s, in->f4, &kind, &al) == 0) return -1;
    i = func_08982CB4(s, &s->f3C, in->f0);
    if (i < 0) return -1;
    s->f24 = i;
    s->f20 = i;
    func_08982978(s, &s->f3C, i);
    s->f2A = (unsigned)s->f3C.value >> 31;
    pos->f0 = pos->f4;
    do {
        i = func_08983070(s, i, &right);
        if (i < -1) break;
        if (right >= 0) {
            int j = right;
            int len, next;
            do {
                func_089829F4(s, &s->f2C, j);
                len = s->f2C.f4;
                next = -s->f2C.f8;
                do {
                    func_089829F4(s, &s->f2C, next);
                    if (func_08983184(&s->f2C, kind) == 1) {
                        int r;
                        if (in->fC != 0) {
                            if (n >= in->f10) return -1;
                            res.f0 = &in->fC[n];
                            res.f4 = -1;
                            r = func_08982DF8(s, pos, prev, before, in, &res, s->f2C.f0, al, one);
                            if (r == 2) return 1;
                            prev = &in->fC[n];
                            before = s->f2C.f8;
                        } else {
                            res.f0 = 0;
                            res.f4 = -1;
                            r = func_08982DF8(s, pos, 0, 0, in, &res, s->f2C.f0, al, one);
                            if (r == 2) return 1;
                        }
                        big = max(big, res.f4);
                        if (r) n++;
                    }
                    next = s->f2C.f4;
                } while (next > 0);
                if (len <= 0) break;
                j++;
            } while (1);
        }
    } while (i > 0 && s->f24 != i);
    if (big > 0) pos->f0 += big;
    return n;
}
