struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase; int page; float f4; };
extern "C" struct PMF D_089B7A74;
extern "C" struct O *MainMenuState_Ctor(struct O *s){ s->current = D_089B7A74; s->previous = D_089B7A74; s->phase = 0; s->page = -1; s->f4 = 0.0f; return s; }
