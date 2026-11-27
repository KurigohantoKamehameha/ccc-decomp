/* 0x089A4230 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int c;  };
extern "C" struct PMF D_089BBC50;
extern "C" struct O *func_089A4230(struct O *s){ s->p = D_089BBC50; s->q = D_089BBC50; s->c = 0;  return s; }
