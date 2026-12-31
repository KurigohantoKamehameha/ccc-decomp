#include "game/ref.h"
#include "game/addr.h"

struct Val { unsigned char type; char pad[7]; union { unsigned char uc; signed char sc; unsigned short us; short ss; unsigned u; int i; long long ll; float f; double d; REF(char) s; int w[4]; } u; char pad2[8]; };
extern int D_08AF2A7C, D_08AF2A80;
extern void func_08986264(Addr, int, int, struct Val *);
extern char *func_0898681C(Addr, int, int);
int strcmp(const char *, const char *);
#define CMP(a, b) ((a) < (b) ? 1 : ((a) > (b) ? -1 : 0))
#define CMP_INT(a, b) { int less = (a) < (b); int greater = (a) > (b); r = less ? 1 : (greater ? -1 : 0); break; }

int func_089878A8(int *a, int *b)
{
    struct Val x, y;
    int i = *a, j = *b;
    char *s, *t;
    int r;

    func_08986264(D_08AF2A7C, i, D_08AF2A80, &x);
    func_08986264(D_08AF2A7C, j, D_08AF2A80, &y);
    switch (x.type) {
    case 0:
        CMP_INT(x.u.uc, y.u.uc)
    case 1:
        CMP_INT(x.u.sc, y.u.sc)
    case 2:
        CMP_INT(x.u.us, y.u.us)
    case 3:
        CMP_INT(x.u.ss, y.u.ss)
    case 4:
        CMP_INT(x.u.u, y.u.u)
    case 5:
        CMP_INT(x.u.i, y.u.i)
    case 6:
    case 7:
        return CMP(x.u.ll, y.u.ll);
    case 8: {
        int k = 1;
        if (x.u.f >= y.u.f) {
            k = -1;
            if (!(x.u.f > y.u.f)) k = 0;
        }
        return k;
    }
    case 9:
        return CMP(x.u.d, y.u.d);
    case 10:
        s = func_0898681C(D_08AF2A7C, i, D_08AF2A80);
        t = func_0898681C(D_08AF2A7C, j, D_08AF2A80);
        if (s == 0 || t == 0) {
            if (s == 0 && t == 0) return 0;
            if (s == 0) return 1;
            return -1;
        }
        return strcmp(s, t);
    default:
        return 0;
    }
    return r;
}
