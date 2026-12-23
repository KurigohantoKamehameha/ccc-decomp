struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int c; int e; };
extern "C" struct PMF D_089B7F94;
extern "C" struct O *SkillIconState_Ctor(struct O *s){ s->p = D_089B7F94; s->q = D_089B7F94; s->c = 0; s->e = 0; return s; }
