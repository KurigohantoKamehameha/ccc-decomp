#include "game/ref.h"
#include "game/addr.h"

typedef long long ll;
typedef struct { int f0, f4; ll f8; unsigned f10, f14; int f18, f1C; } A;
typedef struct { int f0, f4; ll f8; unsigned long long f10, f18; int f20, f24, f28, f2C, f30, f34; ll f38; } O;
typedef struct { A a; int f20[112]; REF(char) f1E0; REF(char) f1E4; int f1E8; int f1EC; int f1F0; int f1F4; char f1F8[1]; } K;
typedef struct { int a[5]; int f14, f18, f1C, f20, f24; int c[5]; REF(K) f3C; } B;
extern int D_08AF0D5C, D_08AF0D54; extern const char D_08A21C38[], D_08A21C44[];
extern int func_0896EB50(void); extern void *memset(void *, int, UAddr); extern unsigned strlen(const char *);
extern void criCs_Enter(Addr), criCs_Leave(Addr);
extern B *func_0896FF9C(Addr, const char *, char *, char *, int, int);
extern int func_089733A8(Addr, int, O *, int, int, int *), func_08970240(Addr, const char *, A *, int, char *, int), func_089702B8(int);
extern int func_08974914(int *, char *, int), func_08974BD8(int *, char *, K *), func_0896ED08(B *), func_08973C38(char *), func_08970180(int, const char *, unsigned *);
extern char *func_08973BC0(unsigned); extern void func_089848EC(int, const char *), func_08984A78(int, const char *, int);
int criFsBinder_BindCpk(int bnd, int src, const char *path, char *work, unsigned size, int *id, int flag)
{
    char *own = 0; B *b; K *k; char *p; char *q; char *w; A a; O o; int x; int enc;
    if (id) *id = 0;
    if (func_0896EB50() != 0) return -1;
    if (path == 0 || id == 0) { func_08984A78(0, D_08A21C38, -2); return -2; }
    if (work == 0) {
        func_08970180(src, path, &size);
        work = func_08973BC0(size);
        if (work == 0) return -1;
        own = work;
    } else if (size < 0x338) { func_089848EC(0, D_08A21C44); return -2; }
    memset(work, 0, size);
    criCs_Enter(D_08AF0D5C);
    criCs_Enter(D_08AF0D54);
    b = func_0896FF9C(bnd, path, work, own, 4, 2);
    criCs_Leave(D_08AF0D54);
    criCs_Leave(D_08AF0D5C);
    if (b == 0) { if (own) func_08973C38(own); return -1; }
    func_089733A8(src, b->f24, &o, 0, 0, &x);
    a.f1C = o.f24; a.f10 = o.f10; a.f14 = o.f18;
    if (flag != 0 && o.f2C != 0) { a.f0 = o.f2C; enc = 1; a.f18 = o.f30; a.f8 = o.f38; }
    else { a.f0 = o.f0; a.f18 = o.f20; a.f8 = o.f8; enc = 0; }
    p = (char *)(((Addr)b->f3C->f1F8 + 31) & ~31);
    func_08970240(src, path, &a, x, p, 0x100);
    q = p + strlen(p) + 1;
    k = b->f3C;
    k->f1E0 = p;
    q = (char *)(((Addr)q + 31) & ~31);
    w = work + 0x338;
    if (w < q) w = q;
    k->a = a;
    k->f1F0 = 0;
    k->f1EC = 0;
    if (enc) k->f1EC = 2;
    if (func_089702B8(a.f1C) == 3) k->a.f1C = 0;
    k->f1E4 = w;
    k->f1E8 = size - (w - work);
    criCs_Enter(D_08AF0D54);
    func_08974914(k->f20, k->f1E4, k->f1E8);
    criCs_Leave(D_08AF0D54);
    if (func_08974BD8(k->f20, k->f1E0, k) == 0) {
        criCs_Enter(D_08AF0D54);
        func_0896ED08(b);
        criCs_Leave(D_08AF0D54);
        if (own) func_08973C38(own);
        return -1;
    }
    *id = b->f14;
    return 0;
}
