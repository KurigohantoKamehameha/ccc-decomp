struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase; int f0; };
extern "C" struct PMF D_089B7F94;
extern "C" struct O *SkillIconState_Ctor(struct O *s){ s->current = D_089B7F94; s->previous = D_089B7F94; s->phase = 0; s->f0 = 0; return s; }
