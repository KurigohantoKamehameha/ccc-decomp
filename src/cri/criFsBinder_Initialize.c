#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
typedef unsigned u32;
extern int D_08AF0D30, D_08AF0D34, D_08AF0D38, D_08AF0D3C, D_08AF0D40, D_08AF0D44, D_08AF0D48, D_08AF0D4C, D_08AF0D50;
struct L { int f0; int f4, f8; REF(char) fC; };
struct N { int f0; REF(char) f4; int f8; int fC[3]; int f18, f1C, f20; REF(char) f24; int f28[5]; REF(struct L) f3C; };
extern struct N D_08AF0F84; extern struct L D_08AF0FC4;
extern const char D_08A21900[UNSIZED], D_08A21940[UNSIZED], D_08A21974[UNSIZED];
extern void func_089848EC(int, const char *); extern int func_0896F504(void), func_0896F400(int, int); extern void func_0896F450(void);
extern char *func_08973EA0(char *, int); extern void *memset(void *, int, UAddr); extern void func_0896EB90(struct N *); extern int func_0896EE4C(struct N *, int, int); extern int func_08973D34(void *, void *, int);
int criFsBinder_Initialize(int num, int size, char *work, int worksize)
{
    struct N *n; struct L *l; char *p; int r = 0;
    if (D_08AF0D30 != 0) { func_089848EC(1, D_08A21974); return D_08AF0D34; }
    if (num < 0) { func_089848EC(0, D_08A21900); return 0; }
    if (func_0896F504() != 0) return 0;
    if (num == 0) goto none;
    if (worksize < func_0896F400(num, size)) { func_089848EC(0, D_08A21940); func_0896F450(); none: return 0; }
    p = func_08973EA0(work, num);
    n = &D_08AF0F84;
    memset(n, 0, 0x40);
    l = &D_08AF0FC4;
    p = (char *)(((UAddr)p + 31) & ~31);
    D_08AF0F84.f0 = 0;
    l->f4 = 0; l->f8 = 0; l->fC = 0; D_08AF0FC4.f0 = 0;
    n->f8 = 0; n->f4 = p; n->f24 = 0;
    func_0896EB90(n);
    l->fC = p; n->f18 = 1; n->f1C = 7; n->f20 = 2;
    D_08AF0FC4.f0 = 0; l->f4 = (Addr)work; l->f8 = worksize;
    D_08AF0D3C = 0; D_08AF0D40 = 0; D_08AF0D44 = 0; D_08AF0D48 = 0; D_08AF0D4C = 0; D_08AF0D50 = 0;
    n->f3C = l;
    if (num > 0) r = func_0896EE4C(n, num, size);
    D_08AF0D30 = (Addr)n; D_08AF0D38 = size; D_08AF0D34 = r;
    func_08973D34(0, 0, 0);
    return D_08AF0D34;
}
