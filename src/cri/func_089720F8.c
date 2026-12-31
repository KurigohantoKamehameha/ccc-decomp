#include "game/ref.h"
#include "game/addr.h"

typedef long long ll; typedef unsigned u32;
typedef struct { int f0, f4; ll f8; int f10, f14, f18, f1C; } A;
typedef struct { int f0, f4; union { ll l; int i[2]; } w; } Q;
typedef struct { int f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34; } W;
typedef struct { A a; char f20[0x1D0]; REF(W) f1F0; } K;
typedef struct { int f0; int f4; A f8; REF(const char) f28; int f2C; int f30, f34; } E;
typedef struct { int n; REF(E) e; int p[6]; int f20; } L;
typedef struct N { int f0, f4, f8, fC, f10, f14; unsigned f18; int f1C, f20; REF(const char) f24; REF(const char) f28; int f2C, f30, f34, f38; REF(void) f3C; } N;
typedef struct { REF(A) f0; REF(const char) f4; int f8, fC; int f10, f14; ll f18; int f20, f24, f28; struct { REF(N) n; int c; } pr[5]; int f54; } R;
extern const char D_08A21FC0[];
extern void *memset(void *, int, UAddr); extern unsigned strlen(const char *);
extern void func_0897D7B0(char *, unsigned, const char *, const char *); extern int func_0897D740(const char *);
extern int func_08972B4C(int, const char *, int, A *, Addr, int *); extern N *func_08974404(Addr); extern void func_089848EC(int, const char *);
extern int func_08971E00(A *, const char *, const char *, A *), func_08972014(const char *), func_08975914(void *, Q *, int);
extern int func_08973068(int *, int *, int *); extern int func_08970DB4(N *), func_08976124(void *, int, int, const char *, Q *), func_08975814(void *, Q *, const char *), func_08976174(void *, int, int, int, Q *), func_08975B6C(void *, Q *, int);
typedef struct { int w[8]; } CW;
N *func_089720F8(N *s, R *q)
{
    A info; char buf[0x100]; Q o; int a, b, c; int x; char *w; char *p = buf; A *out = q->f0; int r = 0;
    memset(p, 0, 0x100);
    q->f28++;
    if (s->f20 != 2) return 0;
    if (q->f4 == 0 && s->f18 != 4) return 0; if (q->f4 != 0) { func_0897D7B0(p, 0x100, s->f28, q->f4); r = func_0897D740(p); }
    switch (s->f18) {
    case 4: {
        K *k = (K *)s->f3C; int st;
        o.f0 = 0; o.f4 = 0; o.w.i[0] = 0; o.w.i[1] = 0;
        st = s->f1C; r = 0;
        if (st == 3) {
            if (k->f1F0->f0 == 2 && func_08970DB4(s) == 0) {
                N *t = func_08974404(k->a.f1C);
                if (t != 0 && t->f1C == st) *(CW *)&k->a = *(CW *)t->f3C;
                k->f1F0->f0 = 5; k->f1F0->f34 = 2;
            }
        }
        if (q->f4 != 0) {
            int id = func_08972014(p); 
            if (id >= 0) r = func_08975914(k->f20, &o, id);
            else {
                func_08973068(&a, &b, &c);
                if (a != 0) { if (func_08976124(k->f20, b, c, p, &o) == 1) r = 1; }
                if (r != 1) r = func_08975814(k->f20, &o, p);
            }
        } else {
            func_08973068(&a, &b, &c);
            if (a != 0) { if (func_08976174(k->f20, b, c, q->f8, &o) == 1) r = 1; }
            if (r != 1) r = func_08975B6C(k->f20, &o, q->f8);
        }
        if (r == 0) return 0;
        if (out == 0) goto ret;
        out->f0 = k->a.f0; out->f18 = k->a.f18; out->f8 = o.w.l; out->f10 = o.f0; out->f14 = o.f4;
        if (k->a.f1C != 0) out->f1C = k->a.f1C; else out->f1C = s->f14;
        if (func_08970DB4(s) == 0) goto ret;
        if (s->f1C == 3) {
#define KK ((K *)s->f3C)
            q->f10 = KK->f1F0->f8; q->f14 = KK->f1F0->f20;
            q->f18 = (int)out->f8 - (int)KK->a.f8 + KK->f1F0->f10;
            q->f24 = s->f14;
            if (KK->f1F0->f24 == 0) q->f20 = s->f14; else q->f20 = out->f1C;
            if (KK->f1F0->f24 == 0) out->f1C = s->f14;
        } else {
            q->f10 = out->f0; q->f14 = out->f18; q->f18 = out->f8; q->f24 = s->f14; q->f20 = out->f1C;
        }
        goto ret;
    }
    case 3: {
        unsigned len; len = 0; x = 0;
        if (q->fC != 0) return 0;
        if (s->f28 != 0) { len = strlen(s->f28); if (len >= 0x100) return 0; }
        p[len] = 0;
        func_0897D7B0(p + len, 0x100 - len, s->f24, q->f4);
        if (((L *)s->f3C)->f20 != 0) {
            func_08972B4C(((L *)s->f3C)->f20, p, 1, &info, 0, &x);
            if (x != 0) { if (out != 0) *(CW *)out = *(CW *)&info; s = func_08974404(info.f1C); ret: return s; }
        }
        if (q->f54 < 5) { q->pr[q->f54].n = s; q->pr[q->f54].c = q->f28; q->f54++; }
        else func_089848EC(1, D_08A21FC0);
        return 0;
    }
    case 5: {
        int i; int n = ((L *)s->f3C)->n; E *e = ((L *)s->f3C)->e;
        i = 0; while (i < n) {
            if (e->f0 == 2 && e->f30 == r && func_08971E00(&e->f8, e->f28, p, &info) == 1) {
                if (out != 0) { *(CW *)out = *(CW *)&info; if (out->f1C == 0) out->f1C = s->f14; }
                break;
            } i++; e++;
        }
        if (i >= n) return 0; goto ret;
    }
    }
    none: return 0;
}
