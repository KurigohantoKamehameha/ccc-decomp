struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int f10; int f14; int f18; int f1C; unsigned char f20; unsigned char f21; };
extern "C" struct PMF D_089B6A24;
extern "C" struct O *InfoMatrixState_Ctor(struct O *s){ s->p = D_089B6A24; s->q = D_089B6A24; s->f10 = 0; s->f14 = 0; s->f18 = 0; s->f1C = 0; s->f20 = 0; s->f21 = 0; return s; }
