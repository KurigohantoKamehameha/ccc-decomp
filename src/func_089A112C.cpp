/* 0x089A112C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int c;  };
extern "C" struct PMF D_089B71F0;
extern "C" struct O *func_089A112C(struct O *s){ s->p = D_089B71F0; s->q = D_089B71F0; s->c = 0;  return s; }
