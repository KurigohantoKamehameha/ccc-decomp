struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int f10; int f14; int f18; int f1C; int f20; int f24; int f28; unsigned char f2C; };
extern "C" struct PMF D_089B74FC;
extern "C" struct O *ItemMenuState_Ctor(struct O *s){ s->p = D_089B74FC; s->q = D_089B74FC; s->f10 = 0; s->f14 = 0; s->f18 = 0; s->f1C = 0; s->f20 = 0; s->f24 = -1; s->f28 = -1; s->f2C = 0; return s; }
