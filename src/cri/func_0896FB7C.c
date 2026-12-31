#include "game/ref.h"
#include "game/addr.h"

typedef struct { int f0; int f4; int f8; int fC; int f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34; } H;
typedef struct { int n; REF(H) e; int ctx; int idx; } G;
typedef struct { int f0; int a[5]; int f18; int f1C; int f20[105]; int f1C4; int b[9]; int f1EC; REF(H) f1F0; } K;
typedef struct { int a[5]; int f14, f18, f1C, f20; int c[6]; union { REF(G) g; REF(K) k; } f3C; } B;
extern void func_0897109C(int, int *, int, H *); extern int func_0897AA30(int *);
extern void func_0897C2D8(void), func_08985F94(int), func_0897AC98(Addr), func_0896FA58(int), func_08974B28(int *), func_089763C0(int *);
extern int func_0896FAC4(Addr, Addr, int *); extern void func_089848EC(int, const char *); extern const char D_08A21ACC[];
void func_0896FB7C(B *b)
{
    if (b->f18 == 4) {
        K *k = b->f3C.k;
        if (k->f1F0 != 0) {
            func_089763C0(k->f20);
            if (b->f3C.k->f1F0->f8 != 0) {
                int x = 0;
                if (func_0897AA30(&x) != 0) func_089848EC(0, D_08A21ACC);
                if (x != 0) {
                    H *h = b->f3C.k->f1F0;
                    if (func_0896FAC4(x, h->f20, &h->f8) != 0) func_0896FA58(x);
                    func_0897AC98(x);
                }
            }
            b->f3C.k->f1F0 = 0;
        }
        func_08974B28(b->f3C.k->f20);
    } else if (b->f18 == 5) {
        G *g = b->f3C.g; H *e; int i; int n;
        e = g->e; if (g->ctx == 0) return;
        if (g->idx != -1) {
            e += g->idx;
            while (1) {
                func_0897109C(g->ctx, &e->f8, e->f2C, e);
                if (e->f0 == 2 || e->f0 == 6) break;
                func_0897C2D8();
                func_08985F94(1);
            }
            
        }
        e = b->f3C.g->e;
        n = g->n;
        for (i = 0; i < n; i++, e++)
            if (func_0896FAC4(g->ctx, e->f2C, &e->f8) == 1) func_0896FA58(g->ctx);
        func_0897AC98(g->ctx);
        g->ctx = 0;
    }
}
