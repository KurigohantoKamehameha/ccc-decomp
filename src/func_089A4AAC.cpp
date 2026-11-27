/* 0x089A4AAC — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int c;  };
extern "C" struct PMF D_089BD664;
extern "C" struct O *func_089A4AAC(struct O *s){ s->p = D_089BD664; s->q = D_089BD664; s->c = 0;  return s; }
