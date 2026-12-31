#include "game/addr.h"

typedef struct { int f0, f4; long long f8; unsigned f10, f14; int f18, f1C; } A;
typedef struct { int f0, f4; long long f8; int f10, f14; int g[2]; } B;
typedef struct { int f0, f4; long long f8; unsigned long long f10, f18; int f20, f24, f28, f2C, f30, f34; long long f38; } O;
typedef struct { char p[0x18]; int f18; char q[12]; int f28; } N;
extern void func_0896F42C(A *); extern int func_08972B4C(N *, Addr, int, A *, B *, int *);
extern void *memset(void *, int, UAddr);
extern void func_08970F40(A *, int *); extern int func_089732C0(int, Addr, int *), func_08970FD4(A *), func_08983CD4(void), func_089702B8(int);
extern void func_089848EC(int, const char *), func_08970EB4(int, int); extern const char D_08A22214[];
extern int func_089844F0(int, int, int), func_0897D7B0(Addr, int, Addr, Addr);
static inline void set(O *o, int a, int b, long long c) { o->f30 = b; o->f2C = a; o->f38 = c; }
int func_089733A8(N *h, int path, O *o, int buf, int cap, int *id)
{
    A a; B b; int y = 0; int x = 0; int r;
    if (id) *id = 0;
    func_0896F42C(&a);
    r = func_08972B4C(h, path, 0, &a, &b, &x);
    if (x != 1 && buf != 0) {
        if (h != 0 && h->f18 == 2 && h->f28 != 0) func_0897D7B0(buf, cap, h->f28, path); else func_089844F0(buf, cap, path);
        a.f18 = buf;
    }
    if (a.f1C == 0 || r != 0) { if (o) memset(o, 0, 0x40); return r; }
    if (func_089702B8(a.f1C) == 3) {
        if (buf != 0) { func_0897D7B0(buf, cap, a.f18, path); a.f18 = buf; }
    }
    if (o) {
o->f0 = a.f0; o->f8 = a.f8; o->f20 = a.f18; o->f24 = a.f1C; o->f10 = a.f10; o->f18 = a.f14; o->f28 = 0; o->f30 = 0; o->f38 = 0; o->f2C = 0;
    }
    if (id) *id = x;
    if (x == 0 || o == 0) return -1;
    func_08970F40(&a, &x);
    if (x == 0) return 0;
    r = func_089732C0(b.f14, path, &y);
    o->f28 = y;
    if (y == 0 && o->f10 != 0 && func_08983CD4() == 1) {
        func_089848EC(1, D_08A22214);
        func_08970EB4(a.f1C, 1);
    } else { o->f30 = b.f4; o->f2C = b.f0; o->f38 = b.f8; }
    if (func_08970FD4(&a) == 2) { o->f30 = 0; o->f2C = 0; o->f38 = 0; }
    return r;
}
