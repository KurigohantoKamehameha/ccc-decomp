/* 0x0890F454 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct N { struct N *next; int a; int v; };
struct H { struct N *first; };
struct L { int x; struct H *h; };
struct It { struct N *p; It(struct N *q) : p(q) {} void inc(){ p = p->next; } };
extern "C" int func_0890F454(struct L *l, int n){ It it(l->h->first); for (int i = 0; i < n; i++) it.inc(); return it.p->v; }
