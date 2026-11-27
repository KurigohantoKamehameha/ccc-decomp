/* 0x089A3754 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int c; int e; unsigned char f; };
extern "C" struct PMF D_089BA37C;
extern "C" struct O *func_089A3754(struct O *s){ s->p = D_089BA37C; s->q = D_089BA37C; s->c = 0; s->e = 0; s->f = 0; return s; }
