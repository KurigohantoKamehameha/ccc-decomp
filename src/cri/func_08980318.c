#include "game/addr.h"
typedef struct { int f0, f4, f8, fC, f10, f14; long long f18, f20, f28, f30, f38, f40, f48; int f50; char f54; char g[4]; signed char f59; } S;
extern int func_08978B14(Addr, int, long long, long long, int, long long);
extern int func_08978B4C(Addr, int, int *), func_08978B84(Addr, int, long long *);
static inline long long mn(long long a, long long b) { return a > b ? b : a; }
int func_08980318(S *s)
{
    int st = s->fC;
    if (st == 0) {
        if (s->f59 == 0) {
        long long off = s->f18 + s->f38;
        s->f30 = mn(s->f28, s->f20 - s->f38);
        if (s->f30 == 0) { s->f8 = 3; return 1; }
        if (func_08978B14(s->f0, s->f4, off, s->f30, s->f50 + (int)s->f38, s->f48 - s->f38) != 0) { s->f54 = 1; s->f8 = 4; return 0; }
        s->fC = 1; st = 1;
        }
    }
    if (st == 1) {
        int done; long long got;
        func_08978B4C(s->f0, s->f4, &done);
        if (done != 0) {
            s->fC = 0;
            func_08978B84(s->f0, s->f4, &got);
            if (got < 0) { s->f54 = 1; s->f8 = 4; return 0; }
            s->f38 += got;
            if (s->f38 >= s->f20) s->f8 = 3; else if (s->f38 >= s->f48) s->f8 = 3;
        }
    }
    return 0;
}

