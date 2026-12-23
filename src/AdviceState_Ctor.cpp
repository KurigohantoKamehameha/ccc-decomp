struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int c; unsigned char e; };
extern "C" struct PMF D_089B2C40;
extern "C" struct O *AdviceState_Ctor(struct O *s){ s->p = D_089B2C40; s->q = D_089B2C40; s->c = 0; s->e = 0; return s; }
