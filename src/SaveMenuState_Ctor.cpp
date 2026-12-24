struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase; int cursor; int f4; unsigned char initialized; unsigned char f9; };
extern "C" struct PMF D_089B9070;
extern "C" struct O *SaveMenuState_Ctor(struct O *s){ s->current = D_089B9070; s->previous = D_089B9070; s->phase = 0; s->cursor = 0; s->f4 = 0; s->initialized = 0; s->f9 = 0; return s; }
