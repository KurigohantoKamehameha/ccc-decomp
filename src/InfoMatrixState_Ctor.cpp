struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase; int chara; int scroll; int slot; unsigned char finished; unsigned char fD; };
extern "C" struct PMF D_089B6A24;
extern "C" struct O *InfoMatrixState_Ctor(struct O *s){ s->current = D_089B6A24; s->previous = D_089B6A24; s->phase = 0; s->chara = 0; s->scroll = 0; s->slot = 0; s->finished = 0; s->fD = 0; return s; }
