struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase;  };
extern "C" struct PMF D_089B71F0;
extern "C" struct O *InfoMatPopState_Ctor(struct O *s){ s->current = D_089B71F0; s->previous = D_089B71F0; s->phase = 0;  return s; }
