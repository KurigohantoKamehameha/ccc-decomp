/* 0x089A0088 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int c; unsigned char e; };
extern "C" struct PMF D_089B2C40;
extern "C" struct O *func_089A0088(struct O *s){ s->p = D_089B2C40; s->q = D_089B2C40; s->c = 0; s->e = 0; return s; }
