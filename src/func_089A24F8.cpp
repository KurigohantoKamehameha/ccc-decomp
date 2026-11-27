/* 0x089A24F8 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int c; unsigned char e, f; };
extern "C" struct PMF D_089B8860;
extern "C" struct O *func_089A24F8(struct O *s){ s->p = D_089B8860; s->q = D_089B8860; s->c = 0; s->e = 0; s->f = 0; return s; }
