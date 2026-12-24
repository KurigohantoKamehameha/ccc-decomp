struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase; int scroll; int row; int startScroll; int startRow; int slot; int f14; unsigned char started; unsigned char initialized; };
extern "C" struct PMF D_089B50FC;
extern "C" struct O *EquipMenuState_Ctor(struct O *s){ s->current = D_089B50FC; s->previous = D_089B50FC; s->phase = 0; s->scroll = 0; s->row = 0; s->startScroll = -1; s->startRow = -1; s->slot = 0; s->f14 = 0; s->started = 0; s->initialized = 0; return s; }
