struct PMF { int a; int b; };
struct O { struct PMF p; struct PMF q; int f10; int f14; float f18; };
extern "C" struct PMF D_089B7A74;
extern "C" struct O *MainMenuState_Ctor(struct O *s){ s->p = D_089B7A74; s->q = D_089B7A74; s->f10 = 0; s->f14 = -1; s->f18 = 0.0f; return s; }
