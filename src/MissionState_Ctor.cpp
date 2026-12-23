struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int c;  };
extern "C" struct PMF D_089B7DB4;
extern "C" struct O *MissionState_Ctor(struct O *s){ s->p = D_089B7DB4; s->q = D_089B7DB4; s->c = 0;  return s; }
