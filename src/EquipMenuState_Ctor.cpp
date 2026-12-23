struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int f10; int f14; int f18; int f1C; int f20; int f24; int f28; unsigned char f2C; unsigned char f2D; };
extern "C" struct PMF D_089B50FC;
extern "C" struct O *EquipMenuState_Ctor(struct O *s){ s->p = D_089B50FC; s->q = D_089B50FC; s->f10 = 0; s->f14 = 0; s->f18 = 0; s->f1C = -1; s->f20 = -1; s->f24 = 0; s->f28 = 0; s->f2C = 0; s->f2D = 0; return s; }
