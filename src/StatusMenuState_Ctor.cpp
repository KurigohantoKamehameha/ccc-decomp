struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int c; unsigned char e; };
extern "C" struct PMF D_089BB118;
extern "C" struct O *StatusMenuState_Ctor(struct O *s){ s->p = D_089BB118; s->q = D_089BB118; s->c = 0; s->e = 0; return s; }
