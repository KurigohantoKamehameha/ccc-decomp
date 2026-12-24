struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase;  };
extern "C" struct PMF D_089BBC50;
extern "C" struct O *DayEndState_Ctor(struct O *s){ s->current = D_089BBC50; s->previous = D_089BBC50; s->phase = 0;  return s; }
