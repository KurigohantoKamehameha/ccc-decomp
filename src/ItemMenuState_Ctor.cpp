struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase; int itemScroll; int itemRow; int equipScroll; int equipRow; int f10; int f14; unsigned char started; };
extern "C" struct PMF D_089B74FC;
extern "C" struct O *ItemMenuState_Ctor(struct O *s){ s->current = D_089B74FC; s->previous = D_089B74FC; s->phase = 0; s->itemScroll = 0; s->itemRow = 0; s->equipScroll = 0; s->equipRow = 0; s->f10 = -1; s->f14 = -1; s->started = 0; return s; }
