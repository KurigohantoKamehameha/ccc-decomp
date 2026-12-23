struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int f10; int f14; int f18; unsigned char f1C; };
extern "C" struct PMF D_089B8B88;
extern "C" struct O *OsiokiState_Ctor(struct O *s){ s->p = D_089B8B88; s->q = D_089B8B88; s->f10 = 0; s->f14 = 0; s->f18 = 0; s->f1C = 1; return s; }
