struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase;  };
extern "C" struct PMF D_089B7DB4;
extern "C" struct O *MissionState_Ctor(struct O *s){ s->current = D_089B7DB4; s->previous = D_089B7DB4; s->phase = 0;  return s; }
