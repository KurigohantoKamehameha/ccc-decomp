struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int c; unsigned char e, f; };
extern "C" struct PMF D_089B533C;
extern "C" struct O *EventUIState_Ctor(struct O *s){ s->p = D_089B533C; s->q = D_089B533C; s->c = 0; s->e = 0; s->f = 0; return s; }
