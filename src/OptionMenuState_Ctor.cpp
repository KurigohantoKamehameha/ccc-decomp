struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase; unsigned char started, finished; };
extern "C" struct PMF D_089B8860;
extern "C" struct O *OptionMenuState_Ctor(struct O *s){ s->current = D_089B8860; s->previous = D_089B8860; s->phase = 0; s->started = 0; s->finished = 0; return s; }
