struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase;  };
extern "C" struct PMF D_089BD664;
extern "C" struct O *PoemTaskState_Ctor(struct O *s){ s->current = D_089BD664; s->previous = D_089BD664; s->phase = 0;  return s; }
