struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int f10; int f14; int f18; int f1C; int f20; int f24; unsigned char f28; unsigned char f29; unsigned char f2A; unsigned char f2B; };
extern "C" struct PMF D_089B9B44;
extern "C" struct O *func_089A2F0C(struct O *s){ s->p = D_089B9B44; s->q = D_089B9B44; s->f10 = 0; s->f14 = 0; s->f18 = 0; s->f1C = 0; s->f20 = 0; s->f24 = -1; s->f28 = 0; s->f29 = 0; s->f2A = 0; s->f2B = 0; return s; }
