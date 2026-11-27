/* 0x089A2354 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int c; };
extern "C" void func_089A2354(struct O *s){ struct PMF t = s->p; s->p = s->q; s->q = t; s->c = 0; }
