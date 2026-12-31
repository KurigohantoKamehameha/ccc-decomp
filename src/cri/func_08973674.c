#include "game/addr.h"

typedef struct { int f0, f4; long long f8; unsigned f10, f14; int f18, f1C; } A;
typedef struct { int f0, f4; long long f8; int f10, f14; int g[2]; } B;
typedef struct { int f0, f4; long long f8; unsigned long long f10, f18; int f20, f24, f28, f2C, f30, f34; long long f38; } O;
extern void func_0896F42C(A *); extern int func_08972CB0(int, int, A *, B *, int *, int);
extern void *memset(void *, int, UAddr);
extern void func_08970F40(A *, int *); extern int func_08973368(int, int, int *), func_08970FD4(A *), func_08983CD4(void);
extern void func_089848EC(int, const char *), func_08970EB4(int, int); extern const char D_08A2225C[];
int func_08973674(int h, int path, O *o, int *id)
{
    A a; B b; int x; int y; int r; int size; int t;
    y = 0; x = 0; if (id) *id = 0;
    func_0896F42C(&a);
    r = func_08972CB0(h, path, &a, &b, &x, 0);
    size = a.f1C;
    if (size == 0 || r != 0) { if (o) memset(o, 0, 0x40); return r; }
    if (o) {
o->f0 = a.f0; o->f8 = a.f8; o->f20 = a.f18; o->f24 = size; o->f10 = a.f10; o->f18 = a.f14; o->f28 = 0; o->f30 = 0; o->f38 = 0; o->f2C = 0;
    }
    if (id) *id = x;
    t = x; if (t == 0 || o == 0) return -1;
    func_08970F40(&a, &x);
    if (x == 0) return 0;
    r = func_08973368(b.f14, path, &y);
    o->f28 = y;
    if (y == 0 && o->f10 != 0 && func_08983CD4() == 1) {
        func_089848EC(1, D_08A2225C);
        func_08970EB4(a.f1C, 1);
    } else { o->f30 = b.f4; o->f2C = b.f0; o->f38 = b.f8; }
    if (func_08970FD4(&a) == 2) { o->f30 = 0; o->f2C = 0; o->f38 = 0; }
    return r;
}
