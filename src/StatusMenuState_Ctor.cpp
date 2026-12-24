struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase; unsigned char started; };
extern "C" struct PMF D_089BB118;
extern "C" struct O *StatusMenuState_Ctor(struct O *s){ s->current = D_089BB118; s->previous = D_089BB118; s->phase = 0; s->started = 0; return s; }
