#include "game/ref.h"
#include "game/addr.h"

typedef struct { int f0; int f4; int f8; int fC; long long f10; int f18, f1C, f20; int f24[4]; int f34; } H;
typedef struct { char a[0x20]; char f20[0x1CC]; int f1EC; REF(H) f1F0; } K;
typedef struct { char a[0x1C]; int f1C; char b[0x18]; REF(void) f38; REF(K) f3C; } B;
extern void *memset(void *, int, UAddr);
extern char *func_0897063C(int, int, H *, char *);
extern int criFsBinder_BindCpk(int, int, Addr, char *, int, int *, int);
extern void func_08973C38(void *); extern B *func_08974404(Addr);
extern void func_08976310(char *, int, int, long long); extern void func_08970988(H *);
extern void func_089701E4(int, int, int, int, int *); extern char *func_08973BC0(int);
int func_08970A00(int bnd, int a1, int a2, int a3, int a4, char *work, int size0, int *id)
{
    int size = size0;
    char *own = 0; char *p; char *q; H *h; int r; B *b;
    if (work == 0) {
        func_089701E4(a1, a2, a3, a4, &size);
        work = func_08973BC0(size); if (work == 0) return -1; own = work;
    }
    p = (char *)(((Addr)work + 31) & ~31); size -= p - work;
    memset(p, 0, size);
    h = (H *)p; p += 0x38; size -= 0x38;
    { int d; q = func_0897063C(a1, a2, h, p); d = q - p; p = q; size -= d; }
    q = (char *)(((Addr)p + 31) & ~31); h->f34 = 0; size -= q - p;
    r = criFsBinder_BindCpk(bnd, a3, a4, q, size, id, 0);
    if (r) { if (own) func_08973C38(own); return r; }
    b = func_08974404(*id);
    if (own) b->f38 = own;
    switch (h->f0) { case 1: func_08970988(h); break; case 2: func_08976310(b->f3C->f20, h->f20, h->f8, h->f10); break; default: break; }
    b->f1C = 3; b->f3C->f1F0 = h; b->f3C->f1EC &= ~1;
    return 0;
}
