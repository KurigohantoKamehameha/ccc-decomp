#include "game/addr.h"

typedef struct { int f0, f4, f8, fC, f10, f14, f18, f1C, f20; } Cfg;
typedef struct { int f0, f4, f8; } Lc;
typedef struct { int f0, f4, f8, fC; } Tc;
typedef struct { int f0, f4, f8; } Bn;
extern Bn D_08AF0D1C; extern const char D_08A21470[], D_08A2147C[];
extern int func_0897D99C(int), func_089766A8(int), func_0896DDD4(Cfg *, int *), func_08978558(int), func_0897A608(Lc *, int *); extern void func_0896E498(Cfg *, int *);
extern int criFsLoader_Initialize(Lc *, char *, int), func_089782F8(int), func_08978294(int, int), criFsGroupLoader_Initialize(int, int, char *, int);
extern int func_0896F400(int, int), func_08973D34(Addr, Addr, int), func_0897F07C(int, int *), criFsStdio_Initialize(int, char *, int), func_0898066C(int, int, int *), criFsWriter_Initialize(int, int, char *, int);
extern int criFsBinder_Initialize(int, int, char *, int); extern void criFsIo_Initialize(int, char *, int);
extern void func_08985684(Tc *); extern void func_089859AC(void (*)(void), int); extern void func_0896F874(int); extern void func_08984A78(int, const char *, int); extern void func_0896E660(void);
int func_0896E1EC(Cfg *c, char *work, int size)
{
    Lc l; Tc t; int need, s1, s2, s3, s4; int r, err; int n; char *p; const char *msg;
    int a = 1; int b = 1; if (c->f0 != 0) { a = 0; b = 0; }
    if (func_0897D99C(a) != 0) return -1;
    if (func_089766A8(b) != 0) return -1;
    err = func_0896DDD4(c, &need);
    if (err != 0) return err;
    if (size < need) { func_08984A78(0, D_08A21470, -3); return -3; }
    n = c->f20 < 0x1C ? 0x1C : c->f20;
    func_0896E498(c, &s1);
    p = (char *)(((Addr)work + 7) & ~7);
    { int sz = func_08978558(c->f1C);
    criFsIo_Initialize(c->f1C, p, sz);
    l.f0 = c->f8; l.f4 = s1; l.f8 = n; p += sz;
    } func_0897A608(&l, &s2);
    err = criFsLoader_Initialize(&l, p, s2);
    if (err != 0) return err;
    p += s2;
    { int cnt, sz; cnt = func_089782F8(c->fC);
    sz = func_08978294(c->fC, cnt);
    err = criFsGroupLoader_Initialize(c->fC, cnt, p, sz);
    if (err != 0) return err;
    p += sz; }
    { int sz = func_0896F400(c->f4 + c->f18, n);
    criFsBinder_Initialize(c->f4 + c->f18, n, p, sz);
    func_0896F874(c->f4);
    if (D_08AF0D1C.f0 != 0) func_08973D34(D_08AF0D1C.f0, D_08AF0D1C.f8, D_08AF0D1C.f4);
    p += sz; }
    func_0897F07C(c->f10, &s3);
    err = criFsStdio_Initialize(c->f10, p, s3);
    if (err != 0) return err;
    p += s3;
    { int cnt = c->f10 + c->f14;
    func_0898066C(cnt, n, &s4);
    err = criFsWriter_Initialize(cnt, n, p, s4); }
    if (err != 0) return err;
    p += s4;
    if (c->f0 == 0) t.f0 = 0; else t.f0 = 2;
    t.f4 = 2;
    func_08985684(&t);
    func_089859AC(func_0896E660, 5);
if (size < p - work) { msg = D_08A2147C; goto fail; } return 0; fail: func_08984A78(0, msg, -3); return -3;
}
