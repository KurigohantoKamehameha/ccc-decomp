/* 0x089A3F60 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int c; unsigned char e; };
extern "C" struct PMF D_089BB118;
extern "C" struct O *func_089A3F60(struct O *s){ s->p = D_089BB118; s->q = D_089BB118; s->c = 0; s->e = 0; return s; }
