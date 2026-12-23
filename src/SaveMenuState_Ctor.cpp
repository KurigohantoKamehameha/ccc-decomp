struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int f10; int f14; int f18; unsigned char f1C; unsigned char f1D; };
extern "C" struct PMF D_089B9070;
extern "C" struct O *SaveMenuState_Ctor(struct O *s){ s->p = D_089B9070; s->q = D_089B9070; s->f10 = 0; s->f14 = 0; s->f18 = 0; s->f1C = 0; s->f1D = 0; return s; }
