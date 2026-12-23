struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int c;  };
extern "C" struct PMF D_089BD664;
extern "C" struct O *PoemTaskState_Ctor(struct O *s){ s->p = D_089BD664; s->q = D_089BD664; s->c = 0;  return s; }
