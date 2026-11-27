/* 0x089A279C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int c; unsigned char e; };
extern "C" struct PMF D_089B8A44;
extern "C" struct O *func_089A279C(struct O *s){ s->p = D_089B8A44; s->q = D_089B8A44; s->c = 0; s->e = 0; return s; }
