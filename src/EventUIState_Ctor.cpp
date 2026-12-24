struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase; unsigned char finished, shown; };
extern "C" struct PMF D_089B533C;
extern "C" struct O *EventUIState_Ctor(struct O *s){ s->current = D_089B533C; s->previous = D_089B533C; s->phase = 0; s->finished = 0; s->shown = 0; return s; }
