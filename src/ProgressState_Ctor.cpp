struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase; unsigned char e; };
extern "C" struct PMF D_089B8A44;
extern "C" struct O *ProgressState_Ctor(struct O *s){ s->current = D_089B8A44; s->previous = D_089B8A44; s->phase = 0; s->e = 0; return s; }
