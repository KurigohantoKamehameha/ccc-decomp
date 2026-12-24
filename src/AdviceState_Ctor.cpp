struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase; unsigned char finished; };
extern "C" struct PMF D_089B2C40;
extern "C" struct O *AdviceState_Ctor(struct O *s){ s->current = D_089B2C40; s->previous = D_089B2C40; s->phase = 0; s->finished = 0; return s; }
