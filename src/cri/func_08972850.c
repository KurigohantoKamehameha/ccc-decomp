#include "game/ref.h"
#include "game/addr.h"

typedef struct { char a[0x18]; int f18; } J;
typedef struct { char a[0x14]; int f14; int f18; int c[2]; REF(const char) f24; REF(const char) f28; int d[4]; REF(J) f3C; } N;
typedef struct { int f0; long long f8; int f10, f14, f18, f1C; } O;
typedef struct { REF(N) n; int lim; } E;
typedef struct { REF(O) f0; int f4; int f8; int fC; int f10; int b[4]; int f24; int f28; E ent[5]; int f54; } S;
extern int D_08AF0D54; extern const char D_08A21FF4[];
extern int criCs_Enter(Addr), criCs_Leave(Addr);
extern N *func_08972758(Addr, S *); extern int func_089727A8(N *, S *);
extern int func_0897D7B0(char *, int, const char *, Addr); extern long long func_08971EB0(char *);
extern int strlen(const char *); extern void func_08984A78(int, const char *, int);
int func_08972850(int h, S *s, REF(N) *out, int *flag)
{
    char path[0x100]; N *hit; int i; int len;
    if (flag) *flag = 0;
    if (h == 0) return -2;
    if (s->f8 == -1 && s->f4 == 0) { func_08984A78(0, D_08A21FF4, -2); return -2; }
    criCs_Enter(D_08AF0D54);
    i = 0;
    hit = func_08972758(h, s);
    criCs_Leave(D_08AF0D54);
    for (; i < s->f54; i++) {
        N *n; long long size; unsigned sz;
        E *e = &s->ent[i];
        len = 0;
        if (e->lim > s->f28) break;
        n = e->n;
        if (n == 0) continue;
        if (n->f18 != 3) continue;
        len = n->f28 != 0 ? strlen(n->f28) : 0; if (len >= 0x100u) continue;
        path[0] = 0;
        func_0897D7B0(path, 0x100, n->f28, 0);
        path[len] = 0;
        func_0897D7B0(path + len, 0x100 - len, n->f24, s->f4);
        size = func_08971EB0(path); sz = (int)size; if (!(size > 0)) continue;
        {
            O *o = s->f0; hit = n;
            if (o != 0) { int v; J *j; o->f8 = 0; o->f0 = 0; o->f14 = sz; v = n->f3C->f18; o->f10 = sz; o->f18 = v; o->f1C = n->f14; }
            s->f10 = 0; s->f24 = 0;
            break;
        }
    }
    if (hit) func_089727A8(hit, s);
    if (flag != 0 && hit != 0) *flag = 1;
    if (out) *out = hit;
    return 0;
}
