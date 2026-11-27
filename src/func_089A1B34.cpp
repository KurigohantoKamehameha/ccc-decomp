/* 0x089A1B34 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int c; int e; };
extern "C" struct PMF D_089B7F94;
extern "C" struct O *func_089A1B34(struct O *s){ s->p = D_089B7F94; s->q = D_089B7F94; s->c = 0; s->e = 0; return s; }
