#include "game/ref.h"

typedef long long ll;
typedef struct S { int f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24; ll f28; int a[4]; ll f40; int f48, f4C, f50, f54, f58, f5C; REF(char) f60; char f64, f65, f66; signed char f67; char f68, f69; signed char f6A; char f6B; int f6C, f70; REF_FUNCTION(void, f74, (int, struct S *, int, int, ll, int)); int f78; } S;
extern int D_08AF1504;
extern int func_0897D474(S *, int, int, int), func_0897D34C(S *, int, int, ll, ll, char *, ll), func_0897D40C(S *, int, int, int *), func_0897D450(S *, int, int, ll *);
static inline int mi(int a, int b) { return a < b ? a : b; }
static inline void fail(S *s, int e) { s->fC = 3; s->f64 = 1; s->f18 = e; }
int func_0897CBD0(S *s)
{
    int st = s->f10; int r;
    if (st == 0) {
        if (s->f67 == 0) {
            ll off = s->f40 + s->f54;
            ll rem = s->f28 - off;
            int n = rem < 0x7FFFFFFF ? rem : 0x7FFFFFFF;
            s->f50 = s->f48 - s->f54;
            if (s->f6A == 0) s->f50 = mi(s->f50, s->f4C);
            s->f50 = mi(s->f50, n);
            n = s->f50;
            if (n == 0) { s->fC = 3; return 1; }
            if (D_08AF1504 != 0) return 0;
            if (s->f74 != 0) s->f74(s->f78, s, 3, s->f20, off, n);
            func_0897D474(s, s->f0, s->f4, s->f70);
            r = func_0897D34C(s, s->f0, s->f4, off, s->f50, s->f60 + s->f54, s->f5C - s->f54);
            if (r != 0) { fail(s, r); return 0; }
            s->f10 = 1; st = 1;
        }
    }
    if (st == 1) {
        int done; ll got;
        r = func_0897D40C(s, s->f0, s->f4, &done);
        if (r != 0) { fail(s, r); return 0; }
        if (done != 0) {
            s->f10 = 0;
            r = func_0897D450(s, s->f0, s->f4, &got);
            if (r != 0) { fail(s, r); return 0; }
            if (s->f74 != 0) s->f74(s->f78, s, 4, s->f20, s->f40 + s->f54, got);
            if (got < 0) { fail(s, -1); return 0; }
            s->f54 += got;
            if (s->f54 >= s->f48) s->fC = 3;
            else if (s->f54 >= s->f5C) s->fC = 3;
            else if (s->f40 + s->f54 >= s->f28) s->fC = 3;
        }
    }
    return 0;
}

