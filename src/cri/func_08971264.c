#include "game/ref.h"
#include "game/addr.h"

typedef struct { int f0; int f4; int f8; int fC; int f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34; } H;
typedef struct { int n; REF(H) e; int ctx; int idx; } G;
typedef struct { int f0; int a[5]; int f18; int f1C; int f20[105]; int f1C4; int b[9]; int f1EC; REF(H) f1F0; } K;
typedef struct { int a[5]; int f14, f18, f1C, f20; int c[6]; union { REF(G) g; REF(K) k; } f3C; } B;
extern void func_0897109C(int, int *, int, H *); extern void func_0897AEAC(Addr, int, int);
extern void func_0897AF9C(int, int, Addr, long long, long long, Addr, long long);
extern int func_0897524C(int *), func_08975774(int *), func_08975F3C(int *), func_08975F98(int *), func_089711C8(K *), func_08970888(B *);
extern void func_08970EB4(int, int);
void func_08971264(B *b)
{
    if (b->f18 == 4) {
        K *k; H *h; int r;
        if (b->f20 == 5) return;
        k = b->f3C.k;
        if (k->f1F0 != 0) {
            if (func_08970888(b) != 0) return;
            if (k->f1EC & 1) { k->f1EC &= ~1; b->f20 = 2; return; }
        }
        while (func_0897524C(k->f20) != 0) ;
        r = func_08975774(k->f20);
        if (r == 0x12) {
            k->f0 = func_08975F3C(k->f20);
            r = func_08975F98(k->f20); k->f18 = r;
            b->f20 = 2; if (k->f1F0 == 0) return; h = k->f1F0;
            if (k->f1C4 == 0) { if (func_089711C8(k) == 1) return; k->f1F0->f0 = 6; func_08970EB4(b->f14, 2); } else { h->f0 = 6; if (h->f34 != 0) return; if (k->f1C4 == 2) { h->f34 = 1; return; } h->f34 = 2; }
        } else if (r == -1) b->f20 = 6;
    } else if (b->f18 == 5) {
        G *g = b->f3C.g; int i; H *e; int n;
        if (g->idx < 0) { b->f20 = 2; return; }
        e = &g->e[g->idx];
        func_0897109C(g->ctx, &e->f8, e->f2C, e);
        if (!(e->f0 == 2 || e->f0 == 6)) return;
        for (i = g->idx; i < g->n; e++, i++) { if (e->f0 != 1) continue; func_0897AF9C(g->ctx, 0, e->f2C, 0, 0, 0, 0); g->idx = i; break; }
        if (i == g->n) {
            g->idx = -1;
            b->f20 = 2;
            func_0897AEAC(g->ctx, 0, 0);
        }
    }
}
