struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int f10; int f14; int f18; int f1C; int f20; int f24; int f28; int f2C; unsigned char f30; unsigned char f31; };
extern "C" struct PMF D_089B6298;
extern "C" struct O *GalleryState_Ctor(struct O *s){ s->p = D_089B6298; s->q = D_089B6298; s->f10 = 0; s->f14 = 0; s->f18 = 0; s->f1C = 0; s->f20 = 0; s->f24 = 0; s->f28 = 0; s->f2C = -1; s->f30 = 1; s->f31 = 0; return s; }
