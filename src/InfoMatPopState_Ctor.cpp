struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int c;  };
extern "C" struct PMF D_089B71F0;
extern "C" struct O *InfoMatPopState_Ctor(struct O *s){ s->p = D_089B71F0; s->q = D_089B71F0; s->c = 0;  return s; }
